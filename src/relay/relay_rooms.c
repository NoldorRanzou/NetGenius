#include "relay_rooms.h"
#include "relay_list.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 512U
#define MAX_ROOMS_PER_IP 16U
#define MAX_OFFERS 1024U
#define MAX_VISITORS 4096U
#define MAX_SESSIONS_PER_ROOM 24U
#define MAX_SESSIONS_PER_IP 16U
#define NEW_SESSIONS 10U
#define NEW_SESSIONS_MS 60000U
/* Those who return with the same attempt after losing their session. */
#define AGAIN_SESSIONS 30U
#define WRONG_CODES 10U
#define WRONG_CODES_MS 600000U
/* After the silence, its guests can still learn what happens. */
#define ROOM_FORGET_MS 300000U
#define TOKEN_MS 3600000U
#define CODE_ATTEMPTS 100U
#define BYTE_BITS 8U
#define HALF_KEY (RELAY_KEY_SIZE / 2U)
/* The same secret never calculates the same thing for two uses. */
#define USE_TOKEN 1U
#define USE_KEY 2U

typedef struct RelayRoom {
	int used;
	uint8_t code[RELAY_CODE_SIZE];
	RelayAddress address;
	uint8_t game;
	uint16_t version;
	uint8_t flags;
	uint64_t heard_at;
	uint64_t loading_since;
	/* What the public list shows. Size zero is a private room, as all are at first. */
	uint8_t info_size;
	uint64_t info_at;
	uint8_t info[RELAY_INFO_MAX];
} RelayRoom;

/* A session that a client has, to repeat the same offer. */
typedef struct RelayGiven {
	int used;
	uint8_t code[RELAY_CODE_SIZE];
	RelayAddress client;
	uint64_t attempt;
	RelaySessionKeys keys;
	/* Zero while the session goes on. Later, only to know those who return. */
	uint64_t ended_at;
} RelayGiven;

/* What an address did lately. */
typedef struct RelayVisitor {
	int used;
	uint8_t ip[RELAY_IP_SIZE];
	uint64_t seen_at;
	uint64_t sessions_since;
	uint32_t sessions;
	uint32_t again;
	uint64_t wrong_since;
	uint32_t wrong;
	uint8_t last_wrong[RELAY_CODE_SIZE];
} RelayVisitor;

struct RelayRooms {
	uint8_t secret[RELAY_SECRET_SIZE];
	RelayAddress relay;
	RelaySessions *sessions;
	RelaySend send;
	void *user;
	RelayRoom rooms[MAX_ROOMS];
	RelayGiven given[MAX_OFFERS];
	RelayVisitor visitors[MAX_VISITORS];
};

RelayRooms *relay_rooms_create(const uint8_t *secret, const RelayAddress *relay,
							   RelaySessions *sessions, RelaySend send, void *user)
{
	RelayRooms *rooms = (RelayRooms *)calloc(1U, sizeof(*rooms));
	if (rooms != NULL) {
		memcpy(rooms->secret, secret, sizeof(rooms->secret));
		rooms->relay = *relay;
		rooms->sessions = sessions;
		rooms->send = send;
		rooms->user = user;
	}
	return rooms;
}

void relay_rooms_destroy(RelayRooms *rooms)
{
	free(rooms);
}

uint32_t relay_rooms_count(const RelayRooms *rooms)
{
	uint32_t count = 0;
	for (size_t index = 0; index < MAX_ROOMS; ++index) {
		count += rooms->rooms[index].used ? 1U : 0U;
	}
	return count;
}

int relay_secret_load(const char *path, uint8_t *secret)
{
	FILE *file = fopen(path, "rb");
	if (file != NULL) {
		size_t size = fread(secret, 1U, RELAY_SECRET_SIZE, file);
		fclose(file);
		return size == RELAY_SECRET_SIZE;
	}
	if (!relay_random(secret, RELAY_SECRET_SIZE)) {
		return 0;
	}
	file = fopen(path, "wb");
	if (file == NULL) {
		return 0;
	}
	size_t size = fwrite(secret, 1U, RELAY_SECRET_SIZE, file);
	return fclose(file) == 0 && size == RELAY_SECRET_SIZE;
}

static uint64_t token_of(const RelayRooms *rooms, const RelayAddress *from, uint64_t period)
{
	uint8_t data[1U + RELAY_IP_SIZE + sizeof(from->port) + sizeof(period)] = {USE_TOKEN};
	size_t size = 1U;
	memcpy(data + size, from->ip, sizeof(from->ip));
	size += sizeof(from->ip);
	memcpy(data + size, &from->port, sizeof(from->port));
	size += sizeof(from->port);
	memcpy(data + size, &period, sizeof(period));
	uint64_t token = relay_hash(rooms->secret, data, sizeof(data));
	/* Zero is for those who do not have one yet. */
	return token != 0 ? token : 1U;
}

static int has_token(const RelayRooms *rooms, const RelayAddress *from, const RelayMessage *message,
					 uint64_t now)
{
	uint64_t period = now / TOKEN_MS + 1U;
	return message->token == token_of(rooms, from, period) ||
		   message->token == token_of(rooms, from, period - 1U);
}

static void key_of(const RelayRooms *rooms, const uint8_t *code, uint8_t game, uint8_t *key)
{
	uint8_t data[3U + RELAY_CODE_SIZE] = {USE_KEY, game};
	memcpy(data + 3U, code, RELAY_CODE_SIZE);
	for (uint8_t half = 0; half < 2U; ++half) {
		data[2] = half;
		uint64_t value = relay_hash(rooms->secret, data, sizeof(data));
		for (size_t index = 0; index < HALF_KEY; ++index) {
			key[half * HALF_KEY + index] = (uint8_t)(value >> (index * BYTE_BITS));
		}
	}
}

static void answer(RelayRooms *rooms, const RelayAddress *to, RelayMessage *message, uint8_t type,
				   uint32_t nonce)
{
	message->type = type;
	message->nonce = nonce;
	relay_send_message(rooms->send, rooms->user, to, message);
}

static void answer_challenge(RelayRooms *rooms, const RelayAddress *to, uint32_t nonce,
							 uint64_t now)
{
	RelayMessage message;
	memset(&message, 0, sizeof(message));
	message.token = token_of(rooms, to, now / TOKEN_MS + 1U);
	answer(rooms, to, &message, RELAY_CHALLENGE, nonce);
}

static void answer_error_of(RelayRooms *rooms, const RelayAddress *to, uint32_t nonce,
							uint8_t reason, uint16_t version)
{
	RelayMessage message;
	memset(&message, 0, sizeof(message));
	message.reason = reason;
	message.version = version;
	answer(rooms, to, &message, RELAY_ERROR, nonce);
}

static void answer_error(RelayRooms *rooms, const RelayAddress *to, uint32_t nonce, uint8_t reason)
{
	answer_error_of(rooms, to, nonce, reason, 0);
}

static RelayRoom *find_code(RelayRooms *rooms, const uint8_t *code)
{
	for (size_t index = 0; index < MAX_ROOMS; ++index) {
		RelayRoom *room = &rooms->rooms[index];
		if (room->used && memcmp(room->code, code, sizeof(room->code)) == 0) {
			return room;
		}
	}
	return NULL;
}

static const RelayRoom *find_address(const RelayRooms *rooms, const RelayAddress *address,
									 uint8_t game)
{
	for (size_t index = 0; index < MAX_ROOMS; ++index) {
		const RelayRoom *room = &rooms->rooms[index];
		if (room->used && room->game == game && relay_same_address(&room->address, address)) {
			return room;
		}
	}
	return NULL;
}

int relay_rooms_find(const RelayRooms *rooms, const RelayAddress *address, uint8_t game,
					 RelayRoomView *view)
{
	const RelayRoom *room = find_address(rooms, address, game);
	if (room == NULL) {
		return 0;
	}
	memcpy(view->code, room->code, sizeof(view->code));
	view->flags = room->flags;
	return 1;
}

static int make_code(RelayRooms *rooms, uint8_t *code)
{
	/* Higher bytes would make some letters more frequent than others. */
	const uint8_t limit = (uint8_t)(256U / RELAY_CODE_LETTER_COUNT * RELAY_CODE_LETTER_COUNT);
	for (uint32_t attempt = 0; attempt < CODE_ATTEMPTS; ++attempt) {
		size_t count = 0;
		while (count < RELAY_CODE_SIZE) {
			uint8_t byte;
			if (!relay_random(&byte, sizeof(byte))) {
				return 0;
			}
			if (byte < limit) {
				code[count++] = (uint8_t)RELAY_CODE_LETTERS[byte % RELAY_CODE_LETTER_COUNT];
			}
		}
		if (find_code(rooms, code) == NULL) {
			return 1;
		}
	}
	return 0;
}

static RelayRoom *add_room(RelayRooms *rooms, const RelayAddress *from)
{
	RelayRoom *room = NULL;
	uint32_t neighbors = 0;
	for (size_t index = 0; index < MAX_ROOMS; ++index) {
		RelayRoom *other = &rooms->rooms[index];
		if (!other->used) {
			room = other;
		} else if (memcmp(other->address.ip, from->ip, sizeof(from->ip)) == 0) {
			++neighbors;
		}
	}
	if (room == NULL || neighbors >= MAX_ROOMS_PER_IP) {
		return NULL;
	}
	memset(room, 0, sizeof(*room));
	return room;
}

static void update_room(RelayRooms *rooms, RelayRoom *room, const RelayAddress *from,
						const RelayMessage *message, uint64_t now)
{
	int was_loading = room->used && (room->flags & RELAY_FLAG_LOADING) != 0;
	room->used = 1;
	room->address = *from;
	room->game = message->game;
	room->version = message->version;
	room->flags = message->flags;
	room->heard_at = now;
	if (!was_loading) {
		room->loading_since = now;
	}
	RelayMessage reply;
	memset(&reply, 0, sizeof(reply));
	memcpy(reply.code, room->code, sizeof(reply.code));
	key_of(rooms, room->code, room->game, reply.key);
	answer(rooms, from, &reply, RELAY_ROOM_CODE, message->nonce);
}

static void receive_register(RelayRooms *rooms, const RelayAddress *from,
							 const RelayMessage *message, uint64_t now)
{
	if (!has_token(rooms, from, message, now)) {
		answer_challenge(rooms, from, message->nonce, now);
		return;
	}
	/* The answer got lost, and this is a repetition. */
	RelayRoom *room = (RelayRoom *)find_address(rooms, from, message->game);
	if (room == NULL) {
		room = add_room(rooms, from);
		if (room == NULL || !make_code(rooms, room->code)) {
			answer_error(rooms, from, message->nonce, RELAY_REASON_FULL);
			return;
		}
	}
	update_room(rooms, room, from, message, now);
}

static int has_key(const RelayRooms *rooms, const RelayMessage *message, uint8_t game)
{
	uint8_t key[RELAY_KEY_SIZE];
	key_of(rooms, message->code, game, key);
	return relay_same_secret(key, message->key, sizeof(key));
}

static void receive_keepalive(RelayRooms *rooms, const RelayAddress *from,
							  const RelayMessage *message, uint64_t now)
{
	if (!has_key(rooms, message, message->game)) {
		/* A code of a server with another secret. The host needs a new one. */
		answer_error(rooms, from, message->nonce, RELAY_REASON_UNKNOWN_ROOM);
		return;
	}
	RelayRoom *room = find_code(rooms, message->code);
	if (room == NULL) {
		/* This server started again, and the key proves that the code was its own. */
		room = add_room(rooms, from);
		if (room == NULL) {
			answer_error(rooms, from, message->nonce, RELAY_REASON_FULL);
			return;
		}
		memcpy(room->code, message->code, sizeof(room->code));
	}
	update_room(rooms, room, from, message, now);
}

static void receive_room_close(RelayRooms *rooms, const RelayMessage *message)
{
	RelayRoom *room = find_code(rooms, message->code);
	if (room != NULL && has_key(rooms, message, room->game)) {
		room->used = 0;
	}
}

static uint8_t state_of(const RelayRoom *room, uint64_t now)
{
	if ((room->flags & RELAY_FLAG_LOADING) != 0) {
		return now - room->loading_since < RELAY_ROOM_LOADING_MS ? RELAY_HOST_LOADING
																 : RELAY_HOST_SILENT;
	}
	return now - room->heard_at < RELAY_ROOM_SILENCE_MS ? RELAY_HOST_ATTENTIVE : RELAY_HOST_SILENT;
}

static RelayVisitor *visitor_of(RelayRooms *rooms, const RelayAddress *from, uint64_t now)
{
	RelayVisitor *result = &rooms->visitors[0];
	for (size_t index = 0; index < MAX_VISITORS; ++index) {
		RelayVisitor *visitor = &rooms->visitors[index];
		if (visitor->used && memcmp(visitor->ip, from->ip, sizeof(from->ip)) == 0) {
			visitor->seen_at = now;
			return visitor;
		}
		/* Without room for all, the one that came last a longer time ago leaves. */
		if (result->used && (!visitor->used || visitor->seen_at < result->seen_at)) {
			result = visitor;
		}
	}
	memset(result, 0, sizeof(*result));
	result->used = 1;
	memcpy(result->ip, from->ip, sizeof(from->ip));
	result->seen_at = now;
	return result;
}

/* True once this address has tried too many codes. */
static int is_guessing(RelayVisitor *visitor, uint64_t now)
{
	if (visitor->wrong != 0 && now - visitor->wrong_since >= WRONG_CODES_MS) {
		visitor->wrong = 0;
	}
	return visitor->wrong >= WRONG_CODES;
}

static void count_wrong(RelayVisitor *visitor, const uint8_t *code, uint64_t now)
{
	if (visitor->wrong != 0 &&
		memcmp(visitor->last_wrong, code, sizeof(visitor->last_wrong)) == 0) {
		return;
	}
	memcpy(visitor->last_wrong, code, sizeof(visitor->last_wrong));
	++visitor->wrong;
	/* The wait starts with the last one of them. */
	if (visitor->wrong == 1U || visitor->wrong == WRONG_CODES) {
		visitor->wrong_since = now;
	}
}

static void send_offer(RelayRooms *rooms, const RelayRoom *room, const RelayGiven *given)
{
	RelayMessage message;
	memset(&message, 0, sizeof(message));
	message.attempt = given->attempt;
	message.session = given->keys.session;
	message.address = rooms->relay;
	message.address.port = given->keys.port;
	message.role = RELAY_ROLE_CLIENT;
	memcpy(message.permit, given->keys.client_permit, sizeof(message.permit));
	answer(rooms, &given->client, &message, RELAY_OFFER, 0);
	message.role = RELAY_ROLE_HOST;
	key_of(rooms, room->code, room->game, message.key);
	memcpy(message.permit, given->keys.host_permit, sizeof(message.permit));
	memcpy(message.player, given->client.ip, sizeof(message.player));
	answer(rooms, &room->address, &message, RELAY_OFFER, 0);
}

static void give_session(RelayRooms *rooms, const RelayRoom *room, RelayVisitor *visitor,
						 const RelayAddress *from, const RelayMessage *message, uint64_t now)
{
	RelayGiven *place = NULL;
	RelayGiven *again = NULL;
	uint32_t in_room = 0;
	uint32_t of_client = 0;
	for (size_t index = 0; index < MAX_OFFERS; ++index) {
		RelayGiven *given = &rooms->given[index];
		if (!given->used) {
			if (place == NULL || place->used) {
				place = given;
			}
			continue;
		}
		if (given->ended_at == 0 && !relay_sessions_has(rooms->sessions, &given->keys)) {
			given->ended_at = now + 1U;
		}
		int same_room = memcmp(given->code, room->code, sizeof(given->code)) == 0;
		int same_client = memcmp(given->client.ip, from->ip, sizeof(from->ip)) == 0;
		int same_attempt = same_room && same_client && given->attempt == message->attempt;
		if (given->ended_at != 0) {
			/* The place of this attempt, or of the one that ended first. */
			if (same_attempt) {
				again = given;
			} else if (place == NULL || (place->used && given->ended_at < place->ended_at)) {
				place = given;
			}
			continue;
		}
		if (same_attempt) {
			given->client = *from;
			send_offer(rooms, room, given);
			return;
		}
		in_room += same_room ? 1U : 0U;
		of_client += same_client ? 1U : 0U;
	}
	if (now - visitor->sessions_since >= NEW_SESSIONS_MS) {
		visitor->sessions_since = now;
		visitor->sessions = 0;
		visitor->again = 0;
	}
	int too_many =
		again != NULL ? visitor->again >= AGAIN_SESSIONS : visitor->sessions >= NEW_SESSIONS;
	place = again != NULL ? again : place;
	if (too_many || of_client >= MAX_SESSIONS_PER_IP) {
		answer_error(rooms, from, message->nonce, RELAY_REASON_TOO_MANY);
		return;
	}
	if (place == NULL || in_room >= MAX_SESSIONS_PER_ROOM ||
		!relay_sessions_open(rooms->sessions, now, &place->keys)) {
		answer_error(rooms, from, message->nonce, RELAY_REASON_FULL);
		return;
	}
	if (again != NULL) {
		++visitor->again;
	} else {
		++visitor->sessions;
	}
	place->ended_at = 0;
	place->used = 1;
	memcpy(place->code, room->code, sizeof(place->code));
	place->client = *from;
	place->attempt = message->attempt;
	send_offer(rooms, room, place);
}

static void receive_join(RelayRooms *rooms, const RelayAddress *from, const RelayMessage *message,
						 uint64_t now)
{
	if (!has_token(rooms, from, message, now)) {
		answer_challenge(rooms, from, message->nonce, now);
		return;
	}
	RelayVisitor *visitor = visitor_of(rooms, from, now);
	if (is_guessing(visitor, now)) {
		answer_error(rooms, from, message->nonce, RELAY_REASON_TOO_MANY);
		return;
	}
	const RelayRoom *room = find_code(rooms, message->code);
	if (room == NULL || room->game != message->game) {
		count_wrong(visitor, message->code, now);
		answer_error(rooms, from, message->nonce, RELAY_REASON_UNKNOWN_ROOM);
		return;
	}
	if (room->version != message->version) {
		answer_error_of(rooms, from, message->nonce, RELAY_REASON_VERSION, room->version);
		return;
	}
	uint8_t state = state_of(room, now);
	/* Nobody gets a port for a host that cannot answer yet. */
	if (message->wants == RELAY_WANTS_SESSION && state == RELAY_HOST_ATTENTIVE) {
		if ((room->flags & RELAY_FLAG_RELAY) != 0) {
			give_session(rooms, room, visitor, from, message, now);
		} else {
			answer_error(rooms, from, message->nonce, RELAY_REASON_NOT_ALLOWED);
		}
		return;
	}
	RelayMessage reply;
	memset(&reply, 0, sizeof(reply));
	reply.state = state;
	reply.flags = room->flags;
	if ((room->flags & RELAY_FLAG_DIRECT) != 0) {
		reply.address = room->address;
	}
	answer(rooms, from, &reply, RELAY_ROOM_STATE, message->nonce);
}

/* The public list. */

#define INFO_START (8U + RELAY_CODE_SIZE + RELAY_KEY_SIZE)
#define LIST_START 13U
#define LIST_ROOM (RELAY_CODE_SIZE + 5U)

static void list_header(uint8_t *data, uint8_t type, const uint8_t *question)
{
	/* The mark, the version, and the nonce of the question. */
	memcpy(data, question, 8U);
	data[3] = type;
}

/* If the goodbye of the list gets lost, the room still has to leave it. */
static int is_public(const RelayRoom *room, uint64_t now)
{
	uint64_t limit =
		(room->flags & RELAY_FLAG_LOADING) != 0 ? RELAY_ROOM_LOADING_MS : RELAY_ROOM_SILENCE_MS;
	return room->used && room->info_size != 0 && now - room->info_at < limit &&
		   state_of(room, now) != RELAY_HOST_SILENT;
}

static void receive_info(RelayRooms *rooms, const RelayAddress *from, const uint8_t *data,
						 size_t size, uint64_t now)
{
	if (size <= INFO_START || data[INFO_START] > RELAY_INFO_MAX ||
		size != INFO_START + 1U + data[INFO_START]) {
		return;
	}
	RelayRoom *room = find_code(rooms, data + 8U);
	if (room == NULL || !relay_same_address(&room->address, from)) {
		return;
	}
	uint8_t key[RELAY_KEY_SIZE];
	key_of(rooms, room->code, room->game, key);
	if (!relay_same_secret(key, data + 8U + RELAY_CODE_SIZE, sizeof(key))) {
		return;
	}
	room->info_size = data[INFO_START];
	room->info_at = now;
	memcpy(room->info, data + INFO_START + 1U, room->info_size);
	uint8_t reply[8];
	list_header(reply, RELAY_ROOM_INFO_OK, data);
	rooms->send(rooms->user, from, reply, sizeof(reply));
}

static void receive_list_request(RelayRooms *rooms, const RelayAddress *from, const uint8_t *data,
								 size_t size, uint64_t now)
{
	if (size != RELAY_LIST_PACKET) {
		return;
	}
	RelayMessage question;
	memset(&question, 0, sizeof(question));
	question.token = relay_get(data + 8U, 8U);
	if (!has_token(rooms, from, &question, now)) {
		answer_challenge(rooms, from, (uint32_t)relay_get(data + 4U, 4U), now);
		return;
	}
	uint8_t game = data[16];
	uint32_t first = (uint32_t)relay_get(data + 17U, 2U);
	uint8_t reply[RELAY_LIST_PACKET];
	size_t position = LIST_START;
	uint32_t total = 0;
	uint32_t count = 0;
	int full = 0;
	for (size_t index = 0; index < MAX_ROOMS; ++index) {
		const RelayRoom *room = &rooms->rooms[index];
		if (!is_public(room, now) || room->game != game) {
			continue;
		}
		if (total++ < first || full) {
			continue;
		}
		if (position + LIST_ROOM + room->info_size > sizeof(reply)) {
			full = 1;
			continue;
		}
		memcpy(reply + position, room->code, RELAY_CODE_SIZE);
		reply[position + RELAY_CODE_SIZE] = room->flags;
		reply[position + RELAY_CODE_SIZE + 1U] = state_of(room, now);
		relay_put(reply + position + RELAY_CODE_SIZE + 2U, room->version, 2U);
		reply[position + LIST_ROOM - 1U] = room->info_size;
		memcpy(reply + position + LIST_ROOM, room->info, room->info_size);
		position += LIST_ROOM + (size_t)room->info_size;
		++count;
	}
	list_header(reply, RELAY_LIST, data);
	relay_put(reply + 8U, total, 2U);
	relay_put(reply + 10U, first, 2U);
	reply[12] = (uint8_t)count;
	rooms->send(rooms->user, from, reply, position);
}

int relay_rooms_receive(RelayRooms *rooms, const RelayAddress *from, const uint8_t *data,
						size_t size, uint64_t now)
{
	if (!relay_is_message(data, size)) {
		return 0;
	}
	if (relay_is_list_message(data, size)) {
		if (data[3] == RELAY_ROOM_INFO) {
			receive_info(rooms, from, data, size, now);
		} else if (data[3] == RELAY_LIST_REQUEST) {
			receive_list_request(rooms, from, data, size, now);
		}
		return 1;
	}
	RelayMessage message;
	if (!relay_decode(data, size, &message)) {
		return 1;
	}
	switch (message.type) {
		case RELAY_ROOM_REGISTER:
			receive_register(rooms, from, &message, now);
			break;
		case RELAY_ROOM_KEEPALIVE:
			receive_keepalive(rooms, from, &message, now);
			break;
		case RELAY_ROOM_CLOSE:
			receive_room_close(rooms, &message);
			break;
		case RELAY_JOIN_REQUEST:
			receive_join(rooms, from, &message, now);
			break;
		default:
			break;
	}
	return 1;
}

void relay_rooms_update(RelayRooms *rooms, uint64_t now)
{
	for (size_t index = 0; index < MAX_ROOMS; ++index) {
		RelayRoom *room = &rooms->rooms[index];
		if (room->used && now - room->heard_at >= ROOM_FORGET_MS) {
			room->used = 0;
		}
	}
}
