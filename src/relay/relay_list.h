#ifndef RELAY_LIST_H
#define RELAY_LIST_H

#include "relay_client.h"

/* The public list of rooms, for any game. A room is private until its host sends
 * what the list shows of it, and the server does not read those bytes: each game
 * decides what they mean. The list gives codes, and never an address.
 *
 * Messages, with the header of relay_protocol.h (numbers in little-endian):
 * 13 ROOM_INFO     host to server: nonce 4, code 8, key 16, size 1, info.
 *                  Size zero takes the room out of the list.
 * 14 LIST_REQUEST  guest to server: nonce 4, token 8, game 1, first 2, zeros up to
 *                  RELAY_LIST_PACKET, so that no answer is longer than its question.
 * 15 LIST          server to guest: nonce 4, rooms in all 2, first 2, count 1, and
 *                  for each one: code 8, flags 1, state 1, version 2, size 1, info.
 * 16 ROOM_INFO_OK  server to host: nonce 4.
 * The server answers LIST_REQUEST with CHALLENGE if the token is not right. An old
 * server ignores all of them. */

#ifdef __cplusplus
extern "C" {
#endif

#define RELAY_LIST_PACKET 1200U
#define RELAY_INFO_MAX 120U
#define RELAY_LIST_ROOMS 512U

enum RELAY_LIST_TYPE {
	RELAY_ROOM_INFO = 13,
	RELAY_LIST_REQUEST = 14,
	RELAY_LIST = 15,
	RELAY_ROOM_INFO_OK = 16,
};

/* One of those four, with any size. */
int relay_is_list_message(const uint8_t *data, size_t size);

/* Numbers as they travel. */
void relay_put(uint8_t *data, uint64_t value, size_t width);
uint64_t relay_get(const uint8_t *data, size_t width);

/* For the host, next to its RelayHost. */
typedef struct RelayPublic {
	/* What the list shows. Size zero is a private room. */
	uint8_t info[RELAY_INFO_MAX];
	uint8_t size;
	/* The room was in the list at some moment, so the server has to hear that it left. */
	int told;
	/* The server has the present info. */
	int known;
	uint32_t nonce;
	uint32_t unanswered;
	uint64_t asked_at;
	uint8_t code[RELAY_CODE_SIZE];
} RelayPublic;

/* Say what the list shows, or that the room is private with size zero. It can be
 * called all the time: only a change is sent. */
void relay_public_set(RelayPublic *room, const uint8_t *info, size_t size);
void relay_public_update(RelayPublic *room, const RelayHost *host, uint64_t now);
void relay_public_receive(RelayPublic *room, const RelayHost *host, const RelayAddress *from,
						  const uint8_t *data, size_t size);
/* Whether the server has the room in its list. */
int relay_public_listed(const RelayPublic *room);

/* For those who look for a room. */
typedef struct RelayListRoom {
	uint8_t code[RELAY_CODE_SIZE];
	uint8_t flags;
	uint8_t state;
	uint16_t version;
	uint8_t size;
	uint8_t info[RELAY_INFO_MAX];
} RelayListRoom;

enum RELAY_LIST_STATE {
	RELAY_LIST_CLOSED,
	RELAY_LIST_ASKING,
	RELAY_LIST_DONE,
	/* The server does not answer, or is an old one without list. */
	RELAY_LIST_SILENT,
};

typedef struct RelayListQuery {
	uint8_t state;
	RelaySend send;
	void *user;
	RelayAddress master;
	uint8_t game;
	uint64_t token;
	uint32_t nonce;
	uint32_t unanswered;
	uint64_t asked_at;
	/* How long the server takes to answer, in milliseconds. */
	uint32_t trip;
	uint32_t total;
	uint32_t count;
	RelayListRoom rooms[RELAY_LIST_ROOMS];
} RelayListQuery;

/* Start to ask for the list, from its beginning. */
void relay_list_open(RelayListQuery *query, RelaySend send, void *user, const RelayAddress *master,
					 uint8_t game);
/* The same again. The token stays. */
void relay_list_again(RelayListQuery *query);
void relay_list_update(RelayListQuery *query, uint64_t now);
void relay_list_receive(RelayListQuery *query, const RelayAddress *from, const uint8_t *data,
						size_t size, uint64_t now);

#ifdef __cplusplus
}
#endif

#endif
