#ifndef RELAY_CLIENT_H
#define RELAY_CLIENT_H

#include "relay_protocol.h"

/* What a game needs to use the relay: RelayHost for the room of this computer,
 * and RelayJoin to enter the room of another one.
 *
 * Neither opens a port. The game gives them a function that sends from the port
 * of its own connection, passes them the packets for which relay_is_message() is
 * true, and calls their update often. With ENet, that is the "intercept" callback
 * and enet_socket_send(). Nothing here waits or reserves memory. Times are
 * milliseconds of any clock that only goes forward. */

#ifdef __cplusplus
extern "C" {
#endif

#define RELAY_HOST_LINKS 32U

/* One side of a session of the relay. */
typedef struct RelayLink {
	uint8_t role;
	uint32_t session;
	uint8_t permit[RELAY_KEY_SIZE];
	/* What ENet sees as the address of the other player. */
	RelayAddress address;
	uint64_t opened_at;
	uint64_t sent_at;
	/* Greetings without an answer since the last one. */
	uint32_t unanswered;
	/* Both sides are there. */
	int ready;
	int lost;
} RelayLink;

/* What a room needs to keep its code after closing and opening the program. Who has
 * it can take the place of the host, so keep it as a secret. */
typedef struct RelayRoomKey {
	uint8_t code[RELAY_CODE_SIZE];
	uint8_t key[RELAY_KEY_SIZE];
} RelayRoomKey;

/* A guest that came through the relay. */
typedef struct RelayGuest {
	int used;
	RelayLink link;
	uint64_t attempt;
	/* The real address of that player, to ban it. Do not show it to the others. */
	uint8_t player[RELAY_IP_SIZE];
	/* It left. For a while, what still arrives from there is not a new player. */
	uint64_t released_at;
} RelayGuest;

typedef struct RelayHost {
	int open;
	RelaySend send;
	void *user;
	RelayAddress master;
	uint8_t game;
	uint16_t version;
	uint8_t flags;
	int has_code;
	/* The code is that of another time, and the server has not accepted it yet. */
	int resuming;
	uint8_t code[RELAY_CODE_SIZE];
	uint8_t key[RELAY_KEY_SIZE];
	uint64_t token;
	uint32_t nonce;
	/* The master server knows the present flags. */
	int known;
	uint64_t asked_at;
	uint32_t unanswered;
	uint8_t error;
	RelayGuest guests[RELAY_HOST_LINKS];
} RelayHost;

/* Flags: which connections the host accepts. */
void relay_host_open(RelayHost *host, RelaySend send, void *user, const RelayAddress *master,
					 uint8_t game, uint16_t version, uint8_t flags);
/* Say goodbye. */
void relay_host_close(RelayHost *host);
/* Close this program to open it again soon: the room stays, and those who want to
 * enter wait as if it loaded something. Save the key before. */
void relay_host_pause(RelayHost *host, uint64_t now);
/* Returns zero if the room has no code yet. */
int relay_host_save(const RelayHost *host, RelayRoomKey *saved);
/* Call it just after opening, to have the same code as before. If the server does
 * not know it, the room gets a new one. */
void relay_host_resume(RelayHost *host, const RelayRoomKey *saved);
/* The same in a file. They return zero if it is not possible. */
int relay_room_key_write(const char *path, const RelayRoomKey *saved);
int relay_room_key_read(const char *path, RelayRoomKey *saved);
/* A packet of the game arrived from there. If that is the relay, it still works,
 * even if an answer got lost. */
void relay_host_heard(RelayHost *host, const RelayAddress *from);
void relay_host_set_flags(RelayHost *host, uint8_t flags, uint64_t now);
/* Call it just before the game stops reading the network to load something, and
 * again when it goes on. Otherwise a guest takes the silence for a closed port. */
void relay_host_set_loading(RelayHost *host, int loading, uint64_t now);
void relay_host_update(RelayHost *host, uint64_t now);
void relay_host_receive(RelayHost *host, const RelayAddress *from, const uint8_t *data, size_t size,
						uint64_t now);
/* Zero while the master server does not answer, even if the room has a code. */
int relay_host_listed(const RelayHost *host);
/* The guest with this address, also one that left a moment ago, or NULL. */
const RelayGuest *relay_host_guest(const RelayHost *host, const RelayAddress *address);
/* That guest left the room. */
void relay_host_release(RelayHost *host, const RelayAddress *address, uint64_t now);
/* Take one guest whose session was lost, for example because the relay started
 * again. Returns zero if there is none. The game must take that player out. */
int relay_host_take_lost(RelayHost *host, RelayAddress *address, uint64_t now);

enum RELAY_JOIN_STATE {
	RELAY_JOIN_CLOSED,
	/* Asking the master server about the room. */
	RELAY_JOIN_ASKING,
	/* The host loads something. Nothing to do but wait. */
	RELAY_JOIN_HOST_LOADING,
	/* Nobody hears the host. It goes on asking. */
	RELAY_JOIN_HOST_SILENT,
	/* The game can try the address of the host now. */
	RELAY_JOIN_DIRECT,
	/* The two sides are entering the session. */
	RELAY_JOIN_OPENING,
	/* The game can connect to the address of the relay, or already has. */
	RELAY_JOIN_READY,
	/* The relay stopped answering. */
	RELAY_JOIN_LOST,
	/* See the reason. Zero means that the master server does not answer. */
	RELAY_JOIN_FAILED,
};

typedef struct RelayJoin {
	uint8_t state;
	RelaySend send;
	void *user;
	RelayAddress master;
	uint8_t code[RELAY_CODE_SIZE];
	uint8_t game;
	uint16_t version;
	/* Which connections this player wants. */
	uint8_t flags;
	uint8_t room_flags;
	uint8_t wants;
	uint64_t attempt;
	uint64_t token;
	uint32_t nonce;
	uint64_t asked_at;
	uint32_t unanswered;
	uint8_t reason;
	/* If the reason is the version: that of the host, to say which one is newer. */
	uint16_t host_version;
	/* Entering again, through the relay as the last time. */
	int again;
	/* The host loads something while the game tries its address. */
	int host_loading;
	RelayAddress direct;
	RelayLink link;
} RelayJoin;

/* Returns zero if the system has no random numbers. */
int relay_join_open(RelayJoin *join, RelaySend send, void *user, const RelayAddress *master,
					const uint8_t *code, uint8_t game, uint16_t version, uint8_t flags);
/* After losing the connection: leave the session, and keep what is needed to return. */
void relay_join_leave(RelayJoin *join);
/* Enter again after leaving, as the same attempt: the server does not count it as
 * a new player. It does not try the address of the host if the last time it was
 * the relay that worked. Returns zero if it was never open. */
int relay_join_again(RelayJoin *join);
/* See relay_host_heard. */
void relay_join_heard(RelayJoin *join, const RelayAddress *from);
/* Leave the session, or stop asking, and forget everything. */
void relay_join_close(RelayJoin *join);
void relay_join_update(RelayJoin *join, uint64_t now);
void relay_join_receive(RelayJoin *join, const RelayAddress *from, const uint8_t *data, size_t size,
						uint64_t now);
/* The address of the host did not answer. Call it after cancelling that
 * connection completely. Returns zero if the relay is not allowed here. */
int relay_join_use_relay(RelayJoin *join);

#ifdef __cplusplus
}
#endif

#endif
