#include "relay_protocol.h"
#include <string.h>

#define RELAY_MARK 0xFFU
#define RELAY_HEADER_SIZE 4U
#define BYTE_BITS 8U
#define CODE_HALF (RELAY_CODE_SIZE / 2U)

const char RELAY_CODE_LETTERS[] = "34679ACDEFGHJKMNPQRTVWXY";

/* The same walk over the fields writes a message and reads it. */
typedef struct RelayCursor {
	uint8_t *output;
	const uint8_t *input;
	size_t position;
} RelayCursor;

static uint64_t walk_number(RelayCursor *cursor, uint64_t value, size_t width)
{
	uint64_t result = 0;
	for (size_t index = 0; index < width; ++index) {
		if (cursor->output != NULL) {
			cursor->output[cursor->position] = (uint8_t)(value >> (index * BYTE_BITS));
		} else {
			result |= (uint64_t)cursor->input[cursor->position] << (index * BYTE_BITS);
		}
		++cursor->position;
	}
	return cursor->output != NULL ? value : result;
}

static void walk_u8(RelayCursor *cursor, uint8_t *value)
{
	*value = (uint8_t)walk_number(cursor, *value, sizeof(*value));
}

static void walk_u16(RelayCursor *cursor, uint16_t *value)
{
	*value = (uint16_t)walk_number(cursor, *value, sizeof(*value));
}

static void walk_u32(RelayCursor *cursor, uint32_t *value)
{
	*value = (uint32_t)walk_number(cursor, *value, sizeof(*value));
}

static void walk_u64(RelayCursor *cursor, uint64_t *value)
{
	*value = walk_number(cursor, *value, sizeof(*value));
}

static void walk_bytes(RelayCursor *cursor, uint8_t *bytes, size_t size)
{
	for (size_t index = 0; index < size; ++index) {
		walk_u8(cursor, &bytes[index]);
	}
}

static void walk_address(RelayCursor *cursor, RelayAddress *address)
{
	walk_bytes(cursor, address->ip, sizeof(address->ip));
	walk_u16(cursor, &address->port);
}

static void walk_message(RelayCursor *cursor, RelayMessage *message)
{
	switch (message->type) {
		case RELAY_ROOM_REGISTER:
			walk_u32(cursor, &message->nonce);
			walk_u64(cursor, &message->token);
			walk_u8(cursor, &message->game);
			walk_u16(cursor, &message->version);
			walk_u8(cursor, &message->flags);
			break;
		case RELAY_CHALLENGE:
			walk_u32(cursor, &message->nonce);
			walk_u64(cursor, &message->token);
			break;
		case RELAY_ROOM_CODE:
			walk_u32(cursor, &message->nonce);
			walk_bytes(cursor, message->code, sizeof(message->code));
			walk_bytes(cursor, message->key, sizeof(message->key));
			break;
		case RELAY_ROOM_KEEPALIVE:
			walk_u32(cursor, &message->nonce);
			walk_bytes(cursor, message->code, sizeof(message->code));
			walk_bytes(cursor, message->key, sizeof(message->key));
			walk_u8(cursor, &message->game);
			walk_u16(cursor, &message->version);
			walk_u8(cursor, &message->flags);
			break;
		case RELAY_ROOM_CLOSE:
			walk_bytes(cursor, message->code, sizeof(message->code));
			walk_bytes(cursor, message->key, sizeof(message->key));
			break;
		case RELAY_JOIN_REQUEST:
			walk_u32(cursor, &message->nonce);
			walk_u64(cursor, &message->token);
			walk_u64(cursor, &message->attempt);
			walk_bytes(cursor, message->code, sizeof(message->code));
			walk_u8(cursor, &message->game);
			walk_u16(cursor, &message->version);
			walk_u8(cursor, &message->wants);
			break;
		case RELAY_ROOM_STATE:
			walk_u32(cursor, &message->nonce);
			walk_u8(cursor, &message->state);
			walk_u8(cursor, &message->flags);
			walk_address(cursor, &message->address);
			break;
		case RELAY_OFFER:
			walk_u8(cursor, &message->role);
			walk_u64(cursor, &message->attempt);
			walk_bytes(cursor, message->key, sizeof(message->key));
			walk_u32(cursor, &message->session);
			walk_address(cursor, &message->address);
			walk_bytes(cursor, message->permit, sizeof(message->permit));
			walk_bytes(cursor, message->player, sizeof(message->player));
			break;
		case RELAY_HELLO:
		case RELAY_CLOSE:
			walk_u32(cursor, &message->session);
			walk_u8(cursor, &message->role);
			walk_bytes(cursor, message->permit, sizeof(message->permit));
			break;
		case RELAY_OK:
			walk_u32(cursor, &message->session);
			walk_u8(cursor, &message->ready);
			break;
		case RELAY_ERROR:
			walk_u32(cursor, &message->nonce);
			walk_u8(cursor, &message->reason);
			walk_u16(cursor, &message->version);
			break;
		default:
			break;
	}
}

/* Questions are at least as long as their answers, so that nobody can use the
 * master server to multiply the traffic against somebody else. */
static size_t padded_size(uint8_t type, size_t size)
{
	return type == RELAY_ROOM_REGISTER || type == RELAY_JOIN_REQUEST ? RELAY_MESSAGE_MAX : size;
}

int relay_is_message(const uint8_t *data, size_t size)
{
	return size >= 2U && data[0] == RELAY_MARK && data[1] == RELAY_MARK;
}

size_t relay_encode(const RelayMessage *message, uint8_t *data)
{
	RelayMessage copy = *message;
	RelayCursor cursor = {data, NULL, RELAY_HEADER_SIZE};
	memset(data, 0, RELAY_MESSAGE_MAX);
	data[0] = RELAY_MARK;
	data[1] = RELAY_MARK;
	data[2] = RELAY_VERSION;
	data[3] = message->type;
	walk_message(&cursor, &copy);
	return cursor.position != RELAY_HEADER_SIZE ? padded_size(message->type, cursor.position) : 0;
}

int relay_decode(const uint8_t *data, size_t size, RelayMessage *message)
{
	memset(message, 0, sizeof(*message));
	if (size < RELAY_HEADER_SIZE || size > RELAY_MESSAGE_MAX || !relay_is_message(data, size) ||
		data[2] != RELAY_VERSION) {
		return 0;
	}
	uint8_t complete[RELAY_MESSAGE_MAX] = {0};
	memcpy(complete, data, size);
	RelayCursor cursor = {NULL, complete, RELAY_HEADER_SIZE};
	message->type = data[3];
	walk_message(&cursor, message);
	return cursor.position != RELAY_HEADER_SIZE &&
		   padded_size(message->type, cursor.position) == size;
}

void relay_send_message(RelaySend send, void *user, const RelayAddress *to,
						const RelayMessage *message)
{
	uint8_t data[RELAY_MESSAGE_MAX];
	size_t size = relay_encode(message, data);
	if (size != 0) {
		send(user, to, data, size);
	}
}

int relay_same_address(const RelayAddress *left, const RelayAddress *right)
{
	return memcmp(left->ip, right->ip, sizeof(left->ip)) == 0 && left->port == right->port;
}

int relay_has_ip(const RelayAddress *address)
{
	static const uint8_t none[RELAY_IP_SIZE];
	return memcmp(address->ip, none, sizeof(none)) != 0;
}

int relay_same_secret(const uint8_t *left, const uint8_t *right, size_t size)
{
	uint8_t difference = 0;
	for (size_t index = 0; index < size; ++index) {
		difference |= (uint8_t)(left[index] ^ right[index]);
	}
	return difference == 0;
}

int relay_code_read(const char *text, uint8_t *code)
{
	size_t count = 0;
	for (; *text != 0; ++text) {
		char letter = *text;
		if (letter == '-' || letter == ' ') {
			continue;
		}
		if (letter >= 'a' && letter <= 'z') {
			letter = (char)(letter - 'a' + 'A');
		}
		if (count == RELAY_CODE_SIZE || strchr(RELAY_CODE_LETTERS, letter) == NULL) {
			return 0;
		}
		code[count++] = (uint8_t)letter;
	}
	return count == RELAY_CODE_SIZE;
}

void relay_code_write(const uint8_t *code, char *text)
{
	for (size_t index = 0; index < RELAY_CODE_SIZE; ++index) {
		if (index == CODE_HALF) {
			*text++ = '-';
		}
		*text++ = (char)code[index];
	}
	*text = 0;
}
