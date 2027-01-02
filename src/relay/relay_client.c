#include "relay_client.h"
#include "relay_crypto.h"
#include <stdio.h>
#include <string.h>

/* While something is pending, and then each time slower. */
#define ASK_MS 500U
#define ASK_SLOW_MS 2000U
#define ASK_FAST_COUNT 6U
/* Unanswered questions until the master server counts as silent. */
#define MASTER_ATTEMPTS 8U
/* To enter a session, and to wait for the answer to the last greeting. */
#define OPENING_HELLO_MS 250U
#define LAST_HELLO_MS 1000U
#define LOST_HELLOS 3U
#define RELEASED_MS 60000U
/* Nobody hears the host again until it has finished, so it says it twice. */
#define LOADING_COPIES 2U

static uint32_t next_nonce(uint32_t nonce)
{
	return nonce + 1U != 0 ? nonce + 1U : 1U;
}

static uint32_t ask_wait(uint32_t unanswered)
{
	return unanswered < ASK_FAST_COUNT ? ASK_MS : ASK_SLOW_MS;
}

/* Sessions. */

static void link_send(const RelayLink *link, RelaySend send, void *user, uint8_t type)
{
	RelayMessage message;
	memset(&message, 0, sizeof(message));
	message.type = type;
	message.session = link->session;
	message.role = link->role;
	memcpy(message.permit, link->permit, sizeof(message.permit));
	relay_send_message(send, user, &link->address, &message);
}

static void link_open(RelayLink *link, const RelayMessage *offer, const RelayAddress *master,
					  uint64_t now)
{
	memset(link, 0, sizeof(*link));
	link->role = offer->role;
	link->session = offer->session;
	memcpy(link->permit, offer->permit, sizeof(link->permit));
	link->address = offer->address;
	if (!relay_has_ip(&link->address)) {
		memcpy(link->address.ip, master->ip, sizeof(link->address.ip));
	}
	link->opened_at = now;
}

static void link_update(RelayLink *link, RelaySend send, void *user, uint64_t now)
{
	if (link->lost) {
		return;
	}
	if (!link->ready && now - link->opened_at >= RELAY_PERMIT_MS) {
		link->lost = 1;
		return;
	}
	uint32_t wait = OPENING_HELLO_MS;
	if (link->ready) {
		wait = link->unanswered < LOST_HELLOS ? RELAY_HELLO_MS : LAST_HELLO_MS;
	}
	if (link->sent_at != 0 && now - link->sent_at < wait) {
		return;
	}
	if (link->ready && link->unanswered >= LOST_HELLOS) {
		link->lost = 1;
		return;
	}
	++link->unanswered;
	link->sent_at = now;
	link_send(link, send, user, RELAY_HELLO);
}

static void link_receive(RelayLink *link, const RelayAddress *from, const RelayMessage *message)
{
	if (message->type == RELAY_OK && message->session == link->session &&
		relay_same_address(from, &link->address)) {
		link->unanswered = 0;
		link->ready = link->ready || message->ready != 0;
	}
}

static void link_heard(RelayLink *link, const RelayAddress *from)
{
	if (link->ready && relay_same_address(from, &link->address)) {
		link->unanswered = 0;
	}
}

/* The host. */

void relay_host_open(RelayHost *host, RelaySend send, void *user, const RelayAddress *master,
					 uint8_t game, uint16_t version, uint8_t flags)
{
	memset(host, 0, sizeof(*host));
	host->open = 1;
	host->send = send;
	host->user = user;
	host->master = *master;
	host->game = game;
	host->version = version;
	host->flags = flags;
	host->nonce = 1U;
}

static void close_guests(RelayHost *host)
{
	for (size_t index = 0; index < RELAY_HOST_LINKS; ++index) {
		RelayGuest *guest = &host->guests[index];
		if (guest->used && guest->released_at == 0) {
			link_send(&guest->link, host->send, host->user, RELAY_CLOSE);
		}
	}
}

void relay_host_close(RelayHost *host)
{
	if (!host->open) {
		return;
	}
	close_guests(host);
	if (host->has_code) {
		RelayMessage message;
		memset(&message, 0, sizeof(message));
		message.type = RELAY_ROOM_CLOSE;
		memcpy(message.code, host->code, sizeof(message.code));
		memcpy(message.key, host->key, sizeof(message.key));
		relay_send_message(host->send, host->user, &host->master, &message);
	}
	memset(host, 0, sizeof(*host));
}

static void host_ask(RelayHost *host, uint64_t now)
{
	RelayMessage message;
	memset(&message, 0, sizeof(message));
	message.type = host->has_code ? RELAY_ROOM_KEEPALIVE : RELAY_ROOM_REGISTER;
	message.nonce = host->nonce;
	message.token = host->token;
	memcpy(message.code, host->code, sizeof(message.code));
	memcpy(message.key, host->key, sizeof(message.key));
	message.game = host->game;
	message.version = host->version;
	message.flags = host->flags;
	relay_send_message(host->send, host->user, &host->master, &message);
	host->asked_at = now;
}

void relay_host_set_flags(RelayHost *host, uint8_t flags, uint64_t now)
{
	if (!host->open || host->flags == flags) {
		return;
	}
	host->flags = flags;
	host->known = 0;
	host->nonce = next_nonce(host->nonce);
	host->unanswered = 0;
	host_ask(host, now);
}

void relay_host_set_loading(RelayHost *host, int loading, uint64_t now)
{
	uint8_t flags = (uint8_t)(host->flags & ~RELAY_FLAG_LOADING);
	relay_host_set_flags(host, loading ? (uint8_t)(flags | RELAY_FLAG_LOADING) : flags, now);
	for (uint32_t copy = 1U; host->open && loading && copy < LOADING_COPIES; ++copy) {
		host_ask(host, now);
	}
}

void relay_host_pause(RelayHost *host, uint64_t now)
{
	if (!host->open) {
		return;
	}
	close_guests(host);
	relay_host_set_loading(host, 1, now);
	memset(host, 0, sizeof(*host));
}

int relay_host_save(const RelayHost *host, RelayRoomKey *saved)
{
	if (!host->open || !host->has_code) {
		return 0;
	}
	memcpy(saved->code, host->code, sizeof(saved->code));
	memcpy(saved->key, host->key, sizeof(saved->key));
	return 1;
}

void relay_host_resume(RelayHost *host, const RelayRoomKey *saved)
{
	memcpy(host->code, saved->code, sizeof(host->code));
	memcpy(host->key, saved->key, sizeof(host->key));
	host->has_code = 1;
	/* Until the server answers, nobody can use that code. */
	host->resuming = 1;
}

int relay_room_key_write(const char *path, const RelayRoomKey *saved)
{
	FILE *file = fopen(path, "wb");
	if (file == NULL) {
		return 0;
	}
	size_t count = fwrite(saved->code, sizeof(saved->code), 1U, file);
	count += fwrite(saved->key, sizeof(saved->key), 1U, file);
	return fclose(file) == 0 && count == 2U;
}

int relay_room_key_read(const char *path, RelayRoomKey *saved)
{
	RelayRoomKey read;
	char text[RELAY_CODE_SIZE + 1U] = {0};
	FILE *file = fopen(path, "rb");
	if (file == NULL) {
		return 0;
	}
	size_t count = fread(text, RELAY_CODE_SIZE, 1U, file);
	count += fread(read.key, sizeof(read.key), 1U, file);
	fclose(file);
	if (count != 2U || !relay_code_read(text, read.code)) {
		return 0;
	}
	*saved = read;
	return 1;
}

void relay_host_heard(RelayHost *host, const RelayAddress *from)
{
	for (size_t index = 0; index < RELAY_HOST_LINKS; ++index) {
		if (host->guests[index].used) {
			link_heard(&host->guests[index].link, from);
		}
	}
}

void relay_host_update(RelayHost *host, uint64_t now)
{
	if (!host->open) {
		return;
	}
	uint32_t wait = host->known ? RELAY_KEEPALIVE_MS : ask_wait(host->unanswered);
	if (host->asked_at == 0 || now - host->asked_at >= wait) {
		if (host->known) {
			host->known = 0;
			host->unanswered = 0;
			host->nonce = next_nonce(host->nonce);
		}
		++host->unanswered;
		host_ask(host, now);
	}
	for (size_t index = 0; index < RELAY_HOST_LINKS; ++index) {
		RelayGuest *guest = &host->guests[index];
		if (!guest->used) {
			continue;
		}
		if (guest->released_at == 0) {
			int was_lost = guest->link.lost;
			link_update(&guest->link, host->send, host->user, now);
			if (guest->link.lost && !was_lost && guest->link.ready && host->known) {
				/* The master server may have started again too, without the room. */
				host->known = 0;
				host->unanswered = 0;
				host->nonce = next_nonce(host->nonce);
				host_ask(host, now);
			}
		} else if (now - guest->released_at >= RELEASED_MS) {
			guest->used = 0;
		}
	}
}

static void host_receive_offer(RelayHost *host, const RelayMessage *message, uint64_t now)
{
	if (message->role != RELAY_ROLE_HOST || !host->has_code ||
		!relay_same_secret(message->key, host->key, sizeof(host->key))) {
		return;
	}
	RelayGuest *place = NULL;
	for (size_t index = 0; index < RELAY_HOST_LINKS; ++index) {
		RelayGuest *guest = &host->guests[index];
		if (guest->used && guest->link.session == message->session) {
			if (guest->released_at != 0) {
				/* The goodbye got lost. Without it, that player would wait in vain. */
				link_send(&guest->link, host->send, host->user, RELAY_CLOSE);
			}
			return;
		}
		/* Better an empty one, and then the one that left first. */
		int better = place == NULL ||
					 (place->used && (!guest->used || guest->released_at < place->released_at));
		if ((!guest->used || guest->released_at != 0) && better) {
			place = guest;
		}
	}
	if (place == NULL) {
		return;
	}
	memset(place, 0, sizeof(*place));
	place->used = 1;
	place->attempt = message->attempt;
	memcpy(place->player, message->player, sizeof(place->player));
	link_open(&place->link, message, &host->master, now);
	/* The port is for this session now, and not for one that left. */
	for (size_t index = 0; index < RELAY_HOST_LINKS; ++index) {
		RelayGuest *guest = &host->guests[index];
		if (guest != place && guest->used && guest->released_at != 0 &&
			relay_same_address(&guest->link.address, &place->link.address)) {
			guest->used = 0;
		}
	}
	link_update(&place->link, host->send, host->user, now);
}

void relay_host_receive(RelayHost *host, const RelayAddress *from, const uint8_t *data, size_t size,
						uint64_t now)
{
	RelayMessage message;
	if (!host->open || !relay_decode(data, size, &message)) {
		return;
	}
	if (message.type == RELAY_OK) {
		for (size_t index = 0; index < RELAY_HOST_LINKS; ++index) {
			if (host->guests[index].used) {
				link_receive(&host->guests[index].link, from, &message);
			}
		}
		return;
	}
	if (!relay_same_address(from, &host->master)) {
		return;
	}
	if (message.type == RELAY_OFFER) {
		host_receive_offer(host, &message, now);
		return;
	}
	if (message.nonce != host->nonce) {
		return;
	}
	if (message.type == RELAY_CHALLENGE && !host->has_code && host->token != message.token) {
		host->token = message.token;
		host_ask(host, now);
	} else if (message.type == RELAY_ROOM_CODE) {
		memcpy(host->code, message.code, sizeof(host->code));
		memcpy(host->key, message.key, sizeof(host->key));
		host->has_code = 1;
		host->resuming = 0;
		host->known = 1;
		host->unanswered = 0;
		host->error = 0;
	} else if (message.type == RELAY_ERROR) {
		host->error = message.reason;
		if (host->has_code && message.reason == RELAY_REASON_UNKNOWN_ROOM) {
			host->has_code = 0;
			host->resuming = 0;
			host->nonce = next_nonce(host->nonce);
			host_ask(host, now);
		}
	}
}

int relay_host_listed(const RelayHost *host)
{
	return host->open && host->has_code && !host->resuming && host->unanswered < MASTER_ATTEMPTS;
}

static RelayGuest *find_guest(RelayHost *host, const RelayAddress *address)
{
	for (size_t index = 0; index < RELAY_HOST_LINKS; ++index) {
		RelayGuest *guest = &host->guests[index];
		if (guest->used && relay_same_address(&guest->link.address, address)) {
			return guest;
		}
	}
	return NULL;
}

const RelayGuest *relay_host_guest(const RelayHost *host, const RelayAddress *address)
{
	return find_guest((RelayHost *)host, address);
}

void relay_host_release(RelayHost *host, const RelayAddress *address, uint64_t now)
{
	RelayGuest *guest = find_guest(host, address);
	if (guest != NULL && guest->released_at == 0) {
		link_send(&guest->link, host->send, host->user, RELAY_CLOSE);
		guest->released_at = now != 0 ? now : 1U;
	}
}

int relay_host_take_lost(RelayHost *host, RelayAddress *address, uint64_t now)
{
	for (size_t index = 0; index < RELAY_HOST_LINKS; ++index) {
		RelayGuest *guest = &host->guests[index];
		if (!guest->used || guest->released_at != 0 || !guest->link.lost) {
			continue;
		}
		guest->released_at = now != 0 ? now : 1U;
		/* An offer that nobody used was not a guest. */
		if (guest->link.ready) {
			*address = guest->link.address;
			return 1;
		}
	}
	return 0;
}

/* The guest. */

int relay_join_open(RelayJoin *join, RelaySend send, void *user, const RelayAddress *master,
					const uint8_t *code, uint8_t game, uint16_t version, uint8_t flags)
{
	memset(join, 0, sizeof(*join));
	join->send = send;
	join->user = user;
	join->master = *master;
	memcpy(join->code, code, sizeof(join->code));
	join->game = game;
	join->version = version;
	join->flags = flags;
	join->nonce = 1U;
	join->state = RELAY_JOIN_ASKING;
	join->wants = (flags & RELAY_FLAG_DIRECT) != 0 ? RELAY_WANTS_STATE : RELAY_WANTS_SESSION;
	do {
		if (!relay_random(&join->attempt, sizeof(join->attempt))) {
			return 0;
		}
	} while (join->attempt == 0);
	return 1;
}

void relay_join_leave(RelayJoin *join)
{
	if (join->state == RELAY_JOIN_OPENING || join->state == RELAY_JOIN_READY) {
		link_send(&join->link, join->send, join->user, RELAY_CLOSE);
	}
	join->state = RELAY_JOIN_CLOSED;
}

void relay_join_close(RelayJoin *join)
{
	relay_join_leave(join);
	memset(join, 0, sizeof(*join));
}

static void join_restart(RelayJoin *join, uint8_t wants)
{
	join->wants = wants;
	join->state = RELAY_JOIN_ASKING;
	join->nonce = next_nonce(join->nonce);
	join->asked_at = 0;
	join->unanswered = 0;
}

int relay_join_again(RelayJoin *join)
{
	if (join->attempt == 0) {
		return 0;
	}
	relay_join_leave(join);
	join->again = join->wants == RELAY_WANTS_SESSION;
	join->reason = 0;
	join->host_loading = 0;
	join_restart(join, join->wants);
	return 1;
}

void relay_join_heard(RelayJoin *join, const RelayAddress *from)
{
	if (join->state == RELAY_JOIN_READY) {
		link_heard(&join->link, from);
	}
}

int relay_join_use_relay(RelayJoin *join)
{
	if ((join->flags & RELAY_FLAG_RELAY) == 0 || (join->room_flags & RELAY_FLAG_RELAY) == 0) {
		return 0;
	}
	join_restart(join, RELAY_WANTS_SESSION);
	return 1;
}

static void join_ask(RelayJoin *join, uint64_t now)
{
	RelayMessage message;
	memset(&message, 0, sizeof(message));
	message.type = RELAY_JOIN_REQUEST;
	message.nonce = join->nonce;
	message.token = join->token;
	message.attempt = join->attempt;
	memcpy(message.code, join->code, sizeof(message.code));
	message.game = join->game;
	message.version = join->version;
	message.wants = join->wants;
	relay_send_message(join->send, join->user, &join->master, &message);
	join->asked_at = now;
}

static uint32_t join_wait(const RelayJoin *join)
{
	int waiting = join->state == RELAY_JOIN_HOST_LOADING || join->state == RELAY_JOIN_HOST_SILENT;
	return waiting ? ASK_SLOW_MS : ask_wait(join->unanswered);
}

void relay_join_update(RelayJoin *join, uint64_t now)
{
	switch (join->state) {
		case RELAY_JOIN_ASKING:
		case RELAY_JOIN_HOST_LOADING:
		case RELAY_JOIN_HOST_SILENT:
		case RELAY_JOIN_DIRECT:
			if (join->asked_at != 0 && now - join->asked_at < join_wait(join)) {
				return;
			}
			if (join->unanswered >= MASTER_ATTEMPTS && join->state != RELAY_JOIN_DIRECT) {
				join->state = RELAY_JOIN_FAILED;
				join->reason = 0;
				return;
			}
			++join->unanswered;
			join_ask(join, now);
			return;
		case RELAY_JOIN_OPENING:
		case RELAY_JOIN_READY:
			link_update(&join->link, join->send, join->user, now);
			if (join->link.lost) {
				join->state = RELAY_JOIN_LOST;
			}
			return;
		default:
			return;
	}
}

static void join_receive_state(RelayJoin *join, const RelayMessage *message)
{
	join->unanswered = 0;
	join->room_flags = message->flags;
	join->host_loading = message->state == RELAY_HOST_LOADING;
	if (join->state == RELAY_JOIN_DIRECT) {
		/* The game decides when it has tried enough. */
		return;
	}
	if (message->state == RELAY_HOST_LOADING) {
		join->state = RELAY_JOIN_HOST_LOADING;
	} else if (message->state != RELAY_HOST_ATTENTIVE) {
		join->state = RELAY_JOIN_HOST_SILENT;
	} else if (join->wants == RELAY_WANTS_STATE) {
		if ((message->flags & RELAY_FLAG_DIRECT) != 0) {
			join->direct = message->address;
			join->state = RELAY_JOIN_DIRECT;
		} else if (!relay_join_use_relay(join)) {
			join->state = RELAY_JOIN_FAILED;
			join->reason = RELAY_REASON_NOT_ALLOWED;
		}
	}
}

void relay_join_receive(RelayJoin *join, const RelayAddress *from, const uint8_t *data, size_t size,
						uint64_t now)
{
	RelayMessage message;
	if (join->state == RELAY_JOIN_CLOSED || !relay_decode(data, size, &message)) {
		return;
	}
	if (join->state == RELAY_JOIN_OPENING || join->state == RELAY_JOIN_READY) {
		link_receive(&join->link, from, &message);
		join->state = join->link.ready ? RELAY_JOIN_READY : RELAY_JOIN_OPENING;
		return;
	}
	if (join->state == RELAY_JOIN_LOST || join->state == RELAY_JOIN_FAILED ||
		!relay_same_address(from, &join->master)) {
		return;
	}
	if (message.type == RELAY_OFFER) {
		if (message.role == RELAY_ROLE_CLIENT && message.attempt == join->attempt &&
			join->wants == RELAY_WANTS_SESSION) {
			link_open(&join->link, &message, &join->master, now);
			join->state = RELAY_JOIN_OPENING;
			link_update(&join->link, join->send, join->user, now);
		}
		return;
	}
	if (message.nonce != join->nonce) {
		return;
	}
	if (message.type == RELAY_CHALLENGE && join->token != message.token) {
		join->token = message.token;
		join_ask(join, now);
	} else if (message.type == RELAY_ROOM_STATE) {
		join_receive_state(join, &message);
	} else if (message.type == RELAY_ERROR && join->state != RELAY_JOIN_DIRECT) {
		if (join->again && message.reason == RELAY_REASON_NOT_ALLOWED &&
			(join->flags & RELAY_FLAG_DIRECT) != 0) {
			/* The host changed the connection meanwhile. */
			join->again = 0;
			join_restart(join, RELAY_WANTS_STATE);
			return;
		}
		join->state = RELAY_JOIN_FAILED;
		join->reason = message.reason;
		join->host_version = message.version;
	}
}
