#ifndef RELAY_PROTOCOL_H
#define RELAY_PROTOCOL_H

#include <stddef.h>
#include <stdint.h>

/* Messages of the relay that NetStunts, NetBOR, NetGenius and NetPoP share. They
 * travel in the same UDP port as the packets of ENet, which never start with two
 * bytes FF. Numbers go in little-endian. An IPv4 address goes as it is read.
 *
 * This directory depends on no game and on no other library. */

#ifdef __cplusplus
extern "C" {
#endif

#define RELAY_VERSION 1U
#define RELAY_MASTER_PORT 27200U
#define RELAY_FIRST_PORT 27300U
#define RELAY_PORT_COUNT 256U

#define RELAY_CODE_SIZE 8U
/* With a dash in the middle and its end mark. */
#define RELAY_CODE_TEXT_SIZE 10U
#define RELAY_KEY_SIZE 16U
#define RELAY_IP_SIZE 4U
/* The longest message. */
#define RELAY_MESSAGE_MAX 64U

/* The longest packet of a game that crosses the relay. */
#define RELAY_PACKET_MAX 1500U

/* Timings of the protocol, in milliseconds. */
#define RELAY_KEEPALIVE_MS 15000U
#define RELAY_ROOM_SILENCE_MS 35000U
#define RELAY_ROOM_LOADING_MS 90000U
#define RELAY_PERMIT_MS 60000U
#define RELAY_SESSION_SILENCE_MS 60000U
#define RELAY_HELLO_MS 2000U

/* What each side of a session can send, and how much of it at once. The relay
 * drops the rest and keeps nothing for later, so each game paces its files. */
#define RELAY_BYTES_PER_SECOND (128U * 1024U)
#define RELAY_BURST_BYTES (64U * 1024U)

enum RELAY_GAME {
	RELAY_GAME_NETSTUNTS = 1,
	RELAY_GAME_NETBOR = 2,
	RELAY_GAME_NETGENIUS = 3,
	RELAY_GAME_NETPOP = 4,
};

enum RELAY_MESSAGE_TYPE {
	RELAY_ROOM_REGISTER = 1,
	RELAY_CHALLENGE = 2,
	RELAY_ROOM_CODE = 3,
	RELAY_ROOM_KEEPALIVE = 4,
	RELAY_ROOM_CLOSE = 5,
	RELAY_JOIN_REQUEST = 6,
	RELAY_ROOM_STATE = 7,
	RELAY_OFFER = 8,
	RELAY_HELLO = 9,
	RELAY_OK = 10,
	RELAY_CLOSE = 11,
	RELAY_ERROR = 12,
};

/* What a host accepts, and what it is doing. They add up. */
enum RELAY_FLAG {
	RELAY_FLAG_DIRECT = 1,
	RELAY_FLAG_RELAY = 2,
	RELAY_FLAG_LOADING = 4,
};

enum RELAY_WANTS { RELAY_WANTS_STATE = 0, RELAY_WANTS_SESSION = 1 };

enum RELAY_HOST_STATE {
	RELAY_HOST_ATTENTIVE = 1,
	RELAY_HOST_LOADING = 2,
	RELAY_HOST_SILENT = 3,
};

enum RELAY_ROLE { RELAY_ROLE_HOST = 1, RELAY_ROLE_CLIENT = 2 };

enum RELAY_REASON {
	RELAY_REASON_FULL = 1,
	RELAY_REASON_UNKNOWN_ROOM = 2,
	RELAY_REASON_NOT_ALLOWED = 3,
	RELAY_REASON_VERSION = 4,
	RELAY_REASON_TOO_MANY = 5,
};

typedef struct RelayAddress {
	uint8_t ip[RELAY_IP_SIZE];
	uint16_t port;
} RelayAddress;

/* One structure for all messages; each type uses the fields it needs. */
typedef struct RelayMessage {
	uint8_t type;
	/* To recognize the answer to a question. */
	uint32_t nonce;
	/* Proves that whoever asks receives packets at its address. */
	uint64_t token;
	uint8_t game;
	/* That of the network of the game, the same in all the programs that can play
	 * together. In an error, that of the host if it is known. */
	uint16_t version;
	uint8_t flags;
	uint8_t code[RELAY_CODE_SIZE];
	/* Only the master server and the host of the room know it. */
	uint8_t key[RELAY_KEY_SIZE];
	/* The same number in all the repetitions of one entrance. */
	uint64_t attempt;
	uint8_t wants;
	uint8_t state;
	RelayAddress address;
	uint8_t role;
	uint32_t session;
	uint8_t permit[RELAY_KEY_SIZE];
	/* Only the host receives it. */
	uint8_t player[RELAY_IP_SIZE];
	uint8_t ready;
	uint8_t reason;
} RelayMessage;

/* Sends one datagram from the port of the game, without waiting. */
typedef void (*RelaySend)(void *user, const RelayAddress *to, const uint8_t *data, size_t size);

/* Nonzero if it starts as the messages of the relay do. */
int relay_is_message(const uint8_t *data, size_t size);
/* Write into RELAY_MESSAGE_MAX bytes. Returns the size, or zero for an unknown type. */
size_t relay_encode(const RelayMessage *message, uint8_t *data);
/* Returns zero unless the version, the type and the exact size are right. */
int relay_decode(const uint8_t *data, size_t size, RelayMessage *message);
void relay_send_message(RelaySend send, void *user, const RelayAddress *to,
						const RelayMessage *message);

int relay_same_address(const RelayAddress *left, const RelayAddress *right);
/* Zeros mean that there is no address. */
int relay_has_ip(const RelayAddress *address);
/* Takes the same time for any difference, so it tells nothing about a secret. */
int relay_same_secret(const uint8_t *left, const uint8_t *right, size_t size);

/* Read what somebody wrote: any case, with or without dashes and spaces.
 * Returns zero if it cannot be a code. */
int relay_code_read(const char *text, uint8_t *code);
/* Write it as XXXX-XXXX into RELAY_CODE_TEXT_SIZE bytes. */
void relay_code_write(const uint8_t *code, char *text);
/* The characters of the codes: none of them looks like another. */
extern const char RELAY_CODE_LETTERS[];
#define RELAY_CODE_LETTER_COUNT 24U

#ifdef __cplusplus
}
#endif

#endif
