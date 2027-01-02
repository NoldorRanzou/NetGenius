#ifndef RELAY_ROOMS_H
#define RELAY_ROOMS_H

#include "relay_crypto.h"
#include "relay_protocol.h"
#include "relay_sessions.h"

/* The part of the master server that gives codes to the rooms, and sessions of
 * the relay to those who enter. It opens no port: the program gives it the
 * messages that arrive, and sends what it answers. */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct RelayRooms RelayRooms;

typedef struct RelayRoomView {
	uint8_t code[RELAY_CODE_SIZE];
	uint8_t flags;
} RelayRoomView;

/* The secret has RELAY_SECRET_SIZE bytes. With the same one after a restart, the
 * hosts keep their codes. The address is that of the relay; zeros mean the same
 * as the master server. */
RelayRooms *relay_rooms_create(const uint8_t *secret, const RelayAddress *relay,
							   RelaySessions *sessions, RelaySend send, void *user);
void relay_rooms_destroy(RelayRooms *rooms);
/* Returns nonzero if the packet was a message of the relay. */
int relay_rooms_receive(RelayRooms *rooms, const RelayAddress *from, const uint8_t *data,
						size_t size, uint64_t now);
/* Call it now and then to forget the rooms that are gone. */
void relay_rooms_update(RelayRooms *rooms, uint64_t now);
uint32_t relay_rooms_count(const RelayRooms *rooms);
/* The room of a game that talks from this address. Returns zero if there is none. */
int relay_rooms_find(const RelayRooms *rooms, const RelayAddress *address, uint8_t game,
					 RelayRoomView *view);

/* Read the secret of this file, or create it. Returns zero if that is impossible. */
int relay_secret_load(const char *path, uint8_t *secret);

#ifdef __cplusplus
}
#endif

#endif
