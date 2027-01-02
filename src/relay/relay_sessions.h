#ifndef RELAY_SESSIONS_H
#define RELAY_SESSIONS_H

#include "relay_protocol.h"
#include "relay_socket.h"

/* The relay itself: each session has its own port, and joins one host with one
 * client. It knows nothing about rooms or codes. */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct RelaySessions RelaySessions;

/* What a session was, without anything of its contents. */
typedef struct RelaySessionEnd {
	uint32_t session;
	uint16_t port;
	uint32_t seconds;
	/* What crossed from the host and from the client. */
	uint64_t host_bytes;
	uint64_t client_bytes;
	/* What did not, for going too fast. */
	uint32_t dropped;
} RelaySessionEnd;

/* What the two sides need to use a session. */
typedef struct RelaySessionKeys {
	uint32_t session;
	uint16_t port;
	uint8_t host_permit[RELAY_KEY_SIZE];
	uint8_t client_permit[RELAY_KEY_SIZE];
} RelaySessionKeys;

/* Opens the ports. Those that another program uses stay out. NULL if all do. */
RelaySessions *relay_sessions_create(uint16_t first_port, uint32_t count);
void relay_sessions_destroy(RelaySessions *sessions);
uint32_t relay_sessions_ports(const RelaySessions *sessions);
uint32_t relay_sessions_active(const RelaySessions *sessions);

/* Times are milliseconds of any clock that only goes forward. */
int relay_sessions_open(RelaySessions *sessions, uint64_t now, RelaySessionKeys *keys);
/* Whether that session goes on. */
int relay_sessions_has(const RelaySessions *sessions, const RelaySessionKeys *keys);
/* Move the packets that wait, and close what ended. It waits up to this long
 * for a packet of a session or of the other socket, which can be RELAY_NO_SOCKET
 * and which the caller reads. */
void relay_sessions_run(RelaySessions *sessions, RelaySocket other, uint32_t wait_ms,
						uint64_t (*clock)(void));
/* Take one session that ended since the last call. Returns zero if there is none. */
int relay_sessions_take_end(RelaySessions *sessions, RelaySessionEnd *end);

/* The usual clock for all this. */
uint64_t relay_clock(void);

#ifdef __cplusplus
}
#endif

#endif
