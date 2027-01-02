#include "relay_list.h"
#include <string.h>

#define MARK 0xFFU
#define HEADER 4U
#define BYTE_BITS 8U
#define INFO_HEADER (HEADER + 4U + RELAY_CODE_SIZE + RELAY_KEY_SIZE + 1U)
#define ANSWER_SIZE (HEADER + 4U)
#define LIST_HEADER (HEADER + 9U)
#define ROOM_HEADER (RELAY_CODE_SIZE + 5U)
#define ASK_MS 500U
#define ASK_ATTEMPTS 6U
/* A change waits this long after the one before. */
#define CHANGE_MS 1000U
#define REPEAT_MS 15000U
/* A server without list never answers, so the host asks it less and less. */
#define PATIENCE 5U

void relay_put(uint8_t *data, uint64_t value, size_t width)
{
	for (size_t index = 0; index < width; ++index) {
		data[index] = (uint8_t)(value >> (index * BYTE_BITS));
	}
}

uint64_t relay_get(const uint8_t *data, size_t width)
{
	uint64_t value = 0;
	for (size_t index = 0; index < width; ++index) {
		value |= (uint64_t)data[index] << (index * BYTE_BITS);
	}
	return value;
}

static void put_header(uint8_t *data, uint8_t type, uint32_t nonce)
{
	data[0] = MARK;
	data[1] = MARK;
	data[2] = RELAY_VERSION;
	data[3] = type;
	relay_put(data + HEADER, nonce, 4U);
}

int relay_is_list_message(const uint8_t *data, size_t size)
{
	return size >= ANSWER_SIZE && relay_is_message(data, size) && data[2] == RELAY_VERSION &&
		   data[3] >= RELAY_ROOM_INFO && data[3] <= RELAY_ROOM_INFO_OK;
}

/* The host. */

void relay_public_set(RelayPublic *room, const uint8_t *info, size_t size)
{
	size = size <= RELAY_INFO_MAX ? size : RELAY_INFO_MAX;
	if (room->size == size && (size == 0 || memcmp(room->info, info, size) == 0)) {
		return;
	}
	if (size != 0) {
		memcpy(room->info, info, size);
	}
	room->size = (uint8_t)size;
	room->known = 0;
	room->unanswered = 0;
	++room->nonce;
}

void relay_public_update(RelayPublic *room, const RelayHost *host, uint64_t now)
{
	if (!relay_host_listed(host)) {
		return;
	}
	if (memcmp(room->code, host->code, sizeof(room->code)) != 0) {
		/* Another code is another room, and that one starts private. */
		memcpy(room->code, host->code, sizeof(room->code));
		room->known = 0;
		room->told = 0;
		room->unanswered = 0;
	}
	if (room->size == 0 && (room->known || !room->told)) {
		return;
	}
	/* The server could have started again, so it hears it from time to time. */
	uint64_t wait = room->known || room->unanswered >= PATIENCE ? REPEAT_MS : CHANGE_MS;
	if (room->asked_at != 0 && now - room->asked_at < wait) {
		return;
	}
	uint8_t data[INFO_HEADER + RELAY_INFO_MAX];
	put_header(data, RELAY_ROOM_INFO, room->nonce);
	memcpy(data + HEADER + 4U, host->code, RELAY_CODE_SIZE);
	memcpy(data + HEADER + 4U + RELAY_CODE_SIZE, host->key, RELAY_KEY_SIZE);
	data[INFO_HEADER - 1U] = room->size;
	memcpy(data + INFO_HEADER, room->info, room->size);
	host->send(host->user, &host->master, data, INFO_HEADER + (size_t)room->size);
	room->asked_at = now;
	room->told = 1;
	if (++room->unanswered >= PATIENCE) {
		room->known = 0;
	}
}

void relay_public_receive(RelayPublic *room, const RelayHost *host, const RelayAddress *from,
						  const uint8_t *data, size_t size)
{
	if (host->open && size == ANSWER_SIZE && relay_is_list_message(data, size) &&
		data[3] == RELAY_ROOM_INFO_OK && relay_same_address(from, &host->master) &&
		relay_get(data + HEADER, 4U) == room->nonce) {
		room->known = 1;
		room->unanswered = 0;
		if (room->size == 0) {
			room->told = 0;
		}
	}
}

int relay_public_listed(const RelayPublic *room)
{
	return room->size != 0 && room->known;
}

/* The list. */

static void ask(RelayListQuery *query, uint64_t now)
{
	uint8_t data[RELAY_LIST_PACKET] = {0};
	put_header(data, RELAY_LIST_REQUEST, query->nonce);
	relay_put(data + HEADER + 4U, query->token, 8U);
	data[HEADER + 12U] = query->game;
	relay_put(data + HEADER + 13U, query->count, 2U);
	query->send(query->user, &query->master, data, sizeof(data));
	query->asked_at = now;
}

void relay_list_open(RelayListQuery *query, RelaySend send, void *user, const RelayAddress *master,
					 uint8_t game)
{
	memset(query, 0, sizeof(*query));
	query->send = send;
	query->user = user;
	query->master = *master;
	query->game = game;
	query->nonce = 1U;
	query->state = RELAY_LIST_ASKING;
}

void relay_list_again(RelayListQuery *query)
{
	if (query->state == RELAY_LIST_CLOSED) {
		return;
	}
	++query->nonce;
	query->state = RELAY_LIST_ASKING;
	query->unanswered = 0;
	query->asked_at = 0;
	query->total = 0;
	query->count = 0;
}

void relay_list_update(RelayListQuery *query, uint64_t now)
{
	if (query->state != RELAY_LIST_ASKING ||
		(query->asked_at != 0 && now - query->asked_at < ASK_MS)) {
		return;
	}
	if (query->unanswered >= ASK_ATTEMPTS) {
		query->state = RELAY_LIST_SILENT;
		return;
	}
	++query->unanswered;
	ask(query, now);
}

static int has_code(const RelayListQuery *query, const uint8_t *code)
{
	for (uint32_t index = 0; index < query->count; ++index) {
		if (memcmp(query->rooms[index].code, code, RELAY_CODE_SIZE) == 0) {
			return 1;
		}
	}
	return 0;
}

static void read_rooms(RelayListQuery *query, const uint8_t *data, size_t size, uint64_t now)
{
	uint32_t total = (uint32_t)relay_get(data + HEADER + 4U, 2U);
	uint32_t first = (uint32_t)relay_get(data + HEADER + 6U, 2U);
	uint32_t count = data[HEADER + 8U];
	size_t position = LIST_HEADER;
	if (first != query->count) {
		return;
	}
	query->trip = (uint32_t)(now - query->asked_at);
	query->unanswered = 0;
	query->total = total;
	uint32_t received = 0;
	for (; received < count && query->count < RELAY_LIST_ROOMS; ++received) {
		if (size - position < ROOM_HEADER ||
			size - position - ROOM_HEADER < data[position + ROOM_HEADER - 1U] ||
			data[position + ROOM_HEADER - 1U] > RELAY_INFO_MAX) {
			break;
		}
		RelayListRoom room;
		memset(&room, 0, sizeof(room));
		memcpy(room.code, data + position, sizeof(room.code));
		room.flags = data[position + RELAY_CODE_SIZE];
		room.state = data[position + RELAY_CODE_SIZE + 1U];
		room.version = (uint16_t)relay_get(data + position + RELAY_CODE_SIZE + 2U, 2U);
		room.size = data[position + ROOM_HEADER - 1U];
		memcpy(room.info, data + position + ROOM_HEADER, room.size);
		position += ROOM_HEADER + (size_t)room.size;
		/* A room that closed meanwhile moves the others, and one can come twice. It
		 * still counts as one, so that the next question goes on. */
		if (has_code(query, room.code)) {
			room.size = 0;
		}
		query->rooms[query->count++] = room;
	}
	if (received == 0 || query->count >= total || query->count == RELAY_LIST_ROOMS) {
		query->state = RELAY_LIST_DONE;
	} else {
		++query->nonce;
		ask(query, now);
		++query->unanswered;
	}
}

void relay_list_receive(RelayListQuery *query, const RelayAddress *from, const uint8_t *data,
						size_t size, uint64_t now)
{
	if (query->state != RELAY_LIST_ASKING || !relay_same_address(from, &query->master)) {
		return;
	}
	RelayMessage message;
	if (relay_decode(data, size, &message)) {
		if (message.type == RELAY_CHALLENGE && message.nonce == query->nonce &&
			message.token != query->token) {
			query->token = message.token;
			ask(query, now);
		}
		return;
	}
	if (relay_is_list_message(data, size) && data[3] == RELAY_LIST && size >= LIST_HEADER &&
		relay_get(data + HEADER, 4U) == query->nonce) {
		read_rooms(query, data, size, now);
	}
}
