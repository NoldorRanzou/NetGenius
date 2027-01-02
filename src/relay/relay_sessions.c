#include "relay_sessions.h"
#include "relay_crypto.h"
#include <stdlib.h>
#include <string.h>
#ifndef _WIN32
#include <time.h>
#endif

/* Of each session and direction. The same amount can go at once. */
#define MS_PER_SECOND 1000U
#define PACKETS_PER_TURN 64U
#define DRAIN_PACKETS 1024U
#define KEPT_ENDS 256U
#define SIDE_COUNT 2U

typedef struct RelaySide {
	uint8_t permit[RELAY_KEY_SIZE];
	RelayAddress address;
	int known;
	/* Bytes that it can send now, in thousandths. */
	uint64_t allowance;
	uint64_t allowance_at;
	uint64_t bytes;
} RelaySide;

typedef struct RelaySession {
	RelaySocket socket;
	uint16_t port;
	int active;
	uint32_t id;
	uint64_t opened_at;
	uint64_t traffic_at;
	/* Zero until the port has been used. */
	uint64_t free_since;
	uint32_t dropped;
	/* The host and the client. */
	RelaySide sides[SIDE_COUNT];
} RelaySession;

struct RelaySessions {
	RelaySession *list;
	uint32_t count;
	uint32_t active;
	RelayPoll *polls;
	uint32_t *polled;
	RelaySessionEnd ends[KEPT_ENDS];
	uint32_t end_first;
	uint32_t end_count;
};

uint64_t relay_clock(void)
{
#ifdef _WIN32
	return GetTickCount64();
#else
	struct timespec now;
	clock_gettime(CLOCK_MONOTONIC, &now);
	return (uint64_t)now.tv_sec * MS_PER_SECOND + (uint64_t)now.tv_nsec / 1000000U;
#endif
}

RelaySessions *relay_sessions_create(uint16_t first_port, uint32_t count)
{
	RelaySessions *sessions = (RelaySessions *)calloc(1U, sizeof(*sessions));
	if (sessions == NULL) {
		return NULL;
	}
	sessions->list = (RelaySession *)calloc(count, sizeof(*sessions->list));
	sessions->polls = (RelayPoll *)calloc(count + 1U, sizeof(*sessions->polls));
	sessions->polled = (uint32_t *)calloc(count + 1U, sizeof(*sessions->polled));
	if (sessions->list != NULL && sessions->polls != NULL && sessions->polled != NULL) {
		for (uint32_t index = 0; index < count && first_port + index <= UINT16_MAX; ++index) {
			RelaySession *session = &sessions->list[sessions->count];
			session->port = (uint16_t)(first_port + index);
			session->socket = relay_socket_open(session->port);
			sessions->count += session->socket != RELAY_NO_SOCKET ? 1U : 0U;
		}
	}
	if (sessions->count == 0) {
		relay_sessions_destroy(sessions);
		return NULL;
	}
	return sessions;
}

void relay_sessions_destroy(RelaySessions *sessions)
{
	if (sessions == NULL) {
		return;
	}
	for (uint32_t index = 0; index < sessions->count; ++index) {
		relay_socket_close(sessions->list[index].socket);
	}
	free(sessions->list);
	free(sessions->polls);
	free(sessions->polled);
	free(sessions);
}

uint32_t relay_sessions_ports(const RelaySessions *sessions)
{
	return sessions->count;
}

uint32_t relay_sessions_active(const RelaySessions *sessions)
{
	return sessions->active;
}

/* The port that has been free for longer. One that still rests is better than none. */
static RelaySession *find_free(RelaySessions *sessions)
{
	RelaySession *best = NULL;
	for (uint32_t index = 0; index < sessions->count; ++index) {
		RelaySession *session = &sessions->list[index];
		if (!session->active && (best == NULL || session->free_since < best->free_since)) {
			best = session;
		}
	}
	return best;
}

int relay_sessions_open(RelaySessions *sessions, uint64_t now, RelaySessionKeys *keys)
{
	RelaySession *session = find_free(sessions);
	if (session == NULL || !relay_random(&keys->session, sizeof(keys->session)) ||
		!relay_random(keys->host_permit, sizeof(keys->host_permit)) ||
		!relay_random(keys->client_permit, sizeof(keys->client_permit))) {
		return 0;
	}
	/* What arrived while nobody used the port is for nobody. */
	uint8_t data[RELAY_PACKET_MAX];
	RelayAddress from;
	for (uint32_t count = 0; count < DRAIN_PACKETS; ++count) {
		if (relay_socket_receive(session->socket, &from, data, sizeof(data)) == 0) {
			break;
		}
	}
	keys->port = session->port;
	session->active = 1;
	session->id = keys->session;
	session->opened_at = now;
	session->traffic_at = now;
	session->dropped = 0;
	memset(session->sides, 0, sizeof(session->sides));
	memcpy(session->sides[0].permit, keys->host_permit, sizeof(keys->host_permit));
	memcpy(session->sides[1].permit, keys->client_permit, sizeof(keys->client_permit));
	for (uint32_t side = 0; side < SIDE_COUNT; ++side) {
		session->sides[side].allowance = (uint64_t)RELAY_BURST_BYTES * MS_PER_SECOND;
		session->sides[side].allowance_at = now;
	}
	++sessions->active;
	return 1;
}

int relay_sessions_has(const RelaySessions *sessions, const RelaySessionKeys *keys)
{
	for (uint32_t index = 0; index < sessions->count; ++index) {
		const RelaySession *session = &sessions->list[index];
		if (session->port == keys->port) {
			return session->active && session->id == keys->session;
		}
	}
	return 0;
}

static void end_session(RelaySessions *sessions, RelaySession *session, uint64_t now)
{
	if (sessions->end_count < KEPT_ENDS) {
		RelaySessionEnd *end =
			&sessions->ends[(sessions->end_first + sessions->end_count) % KEPT_ENDS];
		++sessions->end_count;
		end->session = session->id;
		end->port = session->port;
		end->seconds = (uint32_t)((now - session->opened_at) / MS_PER_SECOND);
		end->host_bytes = session->sides[0].bytes;
		end->client_bytes = session->sides[1].bytes;
		end->dropped = session->dropped;
	}
	session->active = 0;
	/* A clock can start at zero, and zero is for a port without use. */
	session->free_since = now + 1U;
	memset(session->sides, 0, sizeof(session->sides));
	--sessions->active;
}

int relay_sessions_take_end(RelaySessions *sessions, RelaySessionEnd *end)
{
	if (sessions->end_count == 0) {
		return 0;
	}
	*end = sessions->ends[sessions->end_first];
	sessions->end_first = (sessions->end_first + 1U) % KEPT_ENDS;
	--sessions->end_count;
	return 1;
}

static int both_known(const RelaySession *session)
{
	return session->sides[0].known && session->sides[1].known;
}

/* Whoever lacks the permit receives no answer, so it learns nothing and cannot
 * use this port against somebody else. */
static void receive_message(RelaySessions *sessions, RelaySession *session,
							const RelayAddress *from, const uint8_t *data, size_t size,
							uint64_t now)
{
	RelayMessage message;
	if (!relay_decode(data, size, &message) ||
		(message.type != RELAY_HELLO && message.type != RELAY_CLOSE) ||
		message.session != session->id ||
		(message.role != RELAY_ROLE_HOST && message.role != RELAY_ROLE_CLIENT)) {
		return;
	}
	RelaySide *side = &session->sides[message.role == RELAY_ROLE_HOST ? 0 : 1];
	if (!relay_same_secret(side->permit, message.permit, sizeof(side->permit))) {
		return;
	}
	if (message.type == RELAY_CLOSE) {
		end_session(sessions, session, now);
		return;
	}
	/* A router can give another port to somebody who is already inside. */
	int was_ready = both_known(session);
	side->address = *from;
	side->known = 1;
	if (!was_ready && both_known(session)) {
		session->traffic_at = now;
	}
	RelayMessage answer;
	memset(&answer, 0, sizeof(answer));
	answer.type = RELAY_OK;
	answer.session = session->id;
	answer.ready = both_known(session) ? 1U : 0U;
	uint8_t output[RELAY_MESSAGE_MAX];
	relay_socket_send(session->socket, from, output, relay_encode(&answer, output));
}

static int take_allowance(RelaySide *side, size_t size, uint64_t now)
{
	const uint64_t most = (uint64_t)RELAY_BURST_BYTES * MS_PER_SECOND;
	uint64_t elapsed = now - side->allowance_at;
	elapsed = elapsed < MS_PER_SECOND ? elapsed : MS_PER_SECOND;
	side->allowance += elapsed * RELAY_BYTES_PER_SECOND;
	side->allowance = side->allowance < most ? side->allowance : most;
	side->allowance_at = now;
	if (side->allowance < (uint64_t)size * MS_PER_SECOND) {
		return 0;
	}
	side->allowance -= (uint64_t)size * MS_PER_SECOND;
	return 1;
}

static void forward(RelaySession *session, const RelayAddress *from, const uint8_t *data,
					size_t size, uint64_t now)
{
	if (!both_known(session) || size > RELAY_PACKET_MAX) {
		return;
	}
	for (uint32_t index = 0; index < SIDE_COUNT; ++index) {
		RelaySide *side = &session->sides[index];
		if (!relay_same_address(&side->address, from)) {
			continue;
		}
		session->traffic_at = now;
		if (take_allowance(side, size, now)) {
			side->bytes += size;
			relay_socket_send(session->socket, &session->sides[1U - index].address, data, size);
		} else {
			++session->dropped;
		}
		return;
	}
}

static void read_session(RelaySessions *sessions, RelaySession *session, uint64_t now)
{
	/* One more byte, to notice those that are too long. */
	uint8_t data[RELAY_PACKET_MAX + 1U];
	for (uint32_t count = 0; count < PACKETS_PER_TURN && session->active; ++count) {
		RelayAddress from;
		int size = relay_socket_receive(session->socket, &from, data, sizeof(data));
		if (size == 0) {
			return;
		}
		if (size < 0) {
			continue;
		}
		if (relay_is_message(data, (size_t)size)) {
			receive_message(sessions, session, &from, data, (size_t)size, now);
		} else {
			forward(session, &from, data, (size_t)size, now);
		}
	}
}

static void close_old(RelaySessions *sessions, uint64_t now)
{
	for (uint32_t index = 0; index < sessions->count; ++index) {
		RelaySession *session = &sessions->list[index];
		if (!session->active) {
			continue;
		}
		uint64_t quiet = now - session->traffic_at;
		uint64_t limit = both_known(session) ? RELAY_SESSION_SILENCE_MS : RELAY_PERMIT_MS;
		if (quiet >= limit) {
			end_session(sessions, session, now);
		}
	}
}

void relay_sessions_run(RelaySessions *sessions, RelaySocket other, uint32_t wait_ms,
						uint64_t (*clock)(void))
{
	uint32_t count = 0;
	for (uint32_t index = 0; index < sessions->count; ++index) {
		if (sessions->list[index].active) {
			sessions->polls[count].fd = sessions->list[index].socket;
			sessions->polls[count].events = POLLIN;
			sessions->polls[count].revents = 0;
			sessions->polled[count++] = index;
		}
	}
	uint32_t watched = count;
	if (other != RELAY_NO_SOCKET) {
		sessions->polls[watched].fd = other;
		sessions->polls[watched].events = POLLIN;
		sessions->polls[watched++].revents = 0;
	}
	int found = relay_socket_wait(sessions->polls, watched, wait_ms);
	uint64_t now = clock();
	for (uint32_t index = 0; found > 0 && index < count; ++index) {
		if (sessions->polls[index].revents != 0) {
			read_session(sessions, &sessions->list[sessions->polled[index]], now);
		}
	}
	close_old(sessions, now);
}
