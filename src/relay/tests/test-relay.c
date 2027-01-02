#include "relay_client.h"
#include "relay_list.h"
#include "relay_rooms.h"
#include <stdio.h>
#include <string.h>

/* The relay with real packets inside this computer, and a clock that the test moves. */

#define TEST_MASTER_PORT 27480U
#define TEST_FIRST_PORT 27500U
#define TEST_SESSIONS 4U
#define TEST_VERSION 7U
#define STEP_MS 100U
#define STEPS 200U
#define BOTH (RELAY_FLAG_DIRECT | RELAY_FLAG_RELAY)

static int failures;
static uint64_t test_now;

#define CHECK(condition)                                                                           \
	do {                                                                                           \
		if (!(condition)) {                                                                        \
			printf("FAILED line %d: %s\n", __LINE__, #condition);                                  \
			++failures;                                                                            \
		}                                                                                          \
	} while (0)

static uint64_t test_clock(void)
{
	return test_now;
}

static void send_from(void *user, const RelayAddress *to, const uint8_t *data, size_t size)
{
	relay_socket_send(*(RelaySocket *)user, to, data, size);
}

static RelayAddress local(uint16_t port)
{
	RelayAddress address = {{127, 0, 0, 1}, port};
	return address;
}

/* The master server and the relay, which can stop and start again. */
typedef struct Server {
	RelaySocket socket;
	RelaySessions *sessions;
	RelayRooms *rooms;
	uint8_t secret[RELAY_SECRET_SIZE];
} Server;

static void server_start(Server *server, uint32_t sessions)
{
	RelayAddress same = {{0}, 0};
	server->socket = relay_socket_open(TEST_MASTER_PORT);
	server->sessions = relay_sessions_create(TEST_FIRST_PORT, sessions);
	CHECK(server->socket != RELAY_NO_SOCKET && server->sessions != NULL);
	server->rooms =
		relay_rooms_create(server->secret, &same, server->sessions, send_from, &server->socket);
}

static void server_stop(Server *server)
{
	relay_rooms_destroy(server->rooms);
	relay_sessions_destroy(server->sessions);
	relay_socket_close(server->socket);
}

static void server_run(Server *server)
{
	uint8_t data[RELAY_PACKET_MAX];
	RelayAddress from;
	int size;
	relay_sessions_run(server->sessions, server->socket, 1U, test_clock);
	while ((size = relay_socket_receive(server->socket, &from, data, sizeof(data))) != 0) {
		if (size > 0) {
			relay_rooms_receive(server->rooms, &from, data, (size_t)size, test_now);
		}
	}
	relay_rooms_update(server->rooms, test_now);
}

/* A game: one port, a host or a guest, and the last packet that was not of the relay. */
typedef struct Player {
	RelaySocket socket;
	RelayHost host;
	RelayJoin join;
	uint8_t game[RELAY_PACKET_MAX];
	int game_size;
	uint32_t game_count;
	RelayAddress game_from;
} Player;

static void player_start(Player *player)
{
	memset(player, 0, sizeof(*player));
	player->socket = relay_socket_open(0);
	CHECK(player->socket != RELAY_NO_SOCKET);
}

static void player_run(Player *player)
{
	uint8_t data[RELAY_PACKET_MAX];
	RelayAddress from;
	int size;
	while ((size = relay_socket_receive(player->socket, &from, data, sizeof(data))) != 0) {
		if (size < 0) {
			continue;
		}
		if (relay_is_message(data, (size_t)size)) {
			relay_host_receive(&player->host, &from, data, (size_t)size, test_now);
			relay_join_receive(&player->join, &from, data, (size_t)size, test_now);
		} else {
			memcpy(player->game, data, (size_t)size);
			player->game_size = size;
			player->game_from = from;
			++player->game_count;
		}
	}
	relay_host_update(&player->host, test_now);
	relay_join_update(&player->join, test_now);
}

static void open_host(Player *player, uint8_t flags)
{
	RelayAddress master = local(TEST_MASTER_PORT);
	relay_host_open(&player->host, send_from, &player->socket, &master, RELAY_GAME_NETSTUNTS,
					TEST_VERSION, flags);
}

static void open_join(Player *player, const uint8_t *code, uint8_t flags)
{
	RelayAddress master = local(TEST_MASTER_PORT);
	CHECK(relay_join_open(&player->join, send_from, &player->socket, &master, code,
						  RELAY_GAME_NETSTUNTS, TEST_VERSION, flags));
}

static void run_all(Server *server, Player *first, Player *second, uint32_t steps)
{
	for (uint32_t step = 0; step < steps; ++step) {
		test_now += STEP_MS;
		player_run(first);
		if (second != NULL) {
			player_run(second);
		}
		if (server != NULL) {
			server_run(server);
		}
	}
}

/* Both sides inside one session. */
static void open_pair(Server *server, Player *host, Player *guest)
{
	player_start(host);
	player_start(guest);
	open_host(host, BOTH);
	run_all(server, host, NULL, 5U);
	CHECK(relay_host_listed(&host->host));
	open_join(guest, host->host.code, RELAY_FLAG_RELAY);
	run_all(server, host, guest, 10U);
	CHECK(guest->join.state == RELAY_JOIN_READY);
}

static void close_pair(Player *host, Player *guest)
{
	relay_join_close(&guest->join);
	relay_host_close(&host->host);
	relay_socket_close(host->socket);
	relay_socket_close(guest->socket);
}

static void test_messages(void)
{
	static const size_t sizes[] = {0, 64, 16, 32, 36, 28, 64, 16, 59, 25, 9, 25, 11};
	for (uint8_t type = 0; type <= RELAY_ERROR + 1U; ++type) {
		RelayMessage message;
		memset(&message, 0, sizeof(message));
		message.type = type;
		message.nonce = 0x01020304U;
		message.session = 0xA1B2C3D4U;
		message.attempt = 0x1122334455667788U;
		message.permit[15] = 9U;
		uint8_t data[RELAY_MESSAGE_MAX + 1U] = {0};
		size_t size = relay_encode(&message, data);
		CHECK(size == (type <= RELAY_ERROR ? sizes[type] : 0));
		RelayMessage read;
		for (size_t part = 0; part <= RELAY_MESSAGE_MAX + 1U; ++part) {
			CHECK((relay_decode(data, part, &read) != 0) == (size != 0 && part == size));
		}
		if (size == 0) {
			continue;
		}
		CHECK(relay_decode(data, size, &read));
		uint8_t again[RELAY_MESSAGE_MAX];
		CHECK(relay_encode(&read, again) == size && memcmp(data, again, size) == 0);
		data[2] = RELAY_VERSION + 1U;
		CHECK(!relay_decode(data, size, &read));
		data[2] = RELAY_VERSION;
		data[1] = 0xFEU;
		CHECK(!relay_decode(data, size, &read) && !relay_is_message(data, size));
	}
	/* The bytes of one message, as the other games must write them. */
	RelayMessage close;
	memset(&close, 0, sizeof(close));
	close.type = RELAY_OK;
	close.session = 0xA1B2C3D4U;
	close.ready = 1U;
	static const uint8_t expected[] = {0xFF, 0xFF, 1, 10, 0xD4, 0xC3, 0xB2, 0xA1, 1};
	uint8_t data[RELAY_MESSAGE_MAX];
	CHECK(relay_encode(&close, data) == sizeof(expected) &&
		  memcmp(data, expected, sizeof(expected)) == 0);
}

static void test_codes(void)
{
	uint8_t code[RELAY_CODE_SIZE];
	char text[RELAY_CODE_TEXT_SIZE];
	CHECK(strlen(RELAY_CODE_LETTERS) == RELAY_CODE_LETTER_COUNT);
	CHECK(relay_code_read(" k7mq-x4rt", code));
	relay_code_write(code, text);
	CHECK(strcmp(text, "K7MQ-X4RT") == 0);
	CHECK(!relay_code_read("K7MQ-X4R", code) && !relay_code_read("K7MQ-X4RTT", code));
	/* A zero looks like an O, so neither is in a code. */
	CHECK(!relay_code_read("K7MQ-X4R0", code) && !relay_code_read("192.168.1.1:27001", code));
	/* From the article that describes SipHash. */
	uint8_t secret[RELAY_SECRET_SIZE];
	uint8_t data[15];
	for (uint8_t index = 0; index < sizeof(secret); ++index) {
		secret[index] = index;
	}
	for (uint8_t index = 0; index < sizeof(data); ++index) {
		data[index] = index;
	}
	CHECK(relay_hash(secret, data, sizeof(data)) == 0xA129CA6149BE45E5U);
}

static void test_session(Server *server)
{
	Player host;
	Player guest;
	Player thief;
	open_pair(server, &host, &guest);
	player_start(&thief);
	const RelayAddress door = guest.join.link.address;
	const RelayGuest *known = relay_host_guest(&host.host, &door);
	CHECK(known != NULL && known->player[0] == 127U && known->link.ready);
	static const uint8_t none[RELAY_IP_SIZE];
	CHECK(memcmp(guest.join.link.permit, known->link.permit, RELAY_KEY_SIZE) != 0);

	static const uint8_t hello[] = {0x8F, 0xFF, 1, 2, 3};
	relay_socket_send(guest.socket, &door, hello, sizeof(hello));
	run_all(server, &host, &guest, 2U);
	CHECK(host.game_size == (int)sizeof(hello) && memcmp(host.game, hello, sizeof(hello)) == 0);
	CHECK(relay_same_address(&host.game_from, &door));
	relay_socket_send(host.socket, &door, hello, 3U);
	run_all(server, &host, &guest, 2U);
	CHECK(guest.game_size == 3);

	/* Somebody without a permit: nothing crosses, and nothing is answered. */
	host.game_count = 0;
	guest.game_count = 0;
	relay_socket_send(thief.socket, &door, hello, sizeof(hello));
	RelayLink stolen = guest.join.link;
	stolen.permit[0] ^= 1U;
	RelayMessage message;
	memset(&message, 0, sizeof(message));
	message.type = RELAY_HELLO;
	message.session = stolen.session;
	message.role = RELAY_ROLE_CLIENT;
	memcpy(message.permit, stolen.permit, sizeof(message.permit));
	relay_send_message(send_from, &thief.socket, &door, &message);
	message.type = RELAY_CLOSE;
	relay_send_message(send_from, &thief.socket, &door, &message);
	/* The permit of the client does not open the place of the host. */
	message.type = RELAY_HELLO;
	message.role = RELAY_ROLE_HOST;
	memcpy(message.permit, guest.join.link.permit, sizeof(message.permit));
	relay_send_message(send_from, &thief.socket, &door, &message);
	run_all(server, &host, &guest, 2U);
	uint8_t data[RELAY_MESSAGE_MAX];
	RelayAddress from;
	CHECK(relay_socket_receive(thief.socket, &from, data, sizeof(data)) == 0);
	CHECK(host.game_count == 0 && guest.game_count == 0);
	CHECK(relay_sessions_active(server->sessions) == 1U);

	/* An offer without the key of the room is false. */
	memset(&message, 0, sizeof(message));
	message.type = RELAY_OFFER;
	message.role = RELAY_ROLE_HOST;
	message.session = 5U;
	message.address = local(9U);
	uint8_t offer[RELAY_MESSAGE_MAX];
	size_t size = relay_encode(&message, offer);
	relay_host_receive(&host.host, &host.host.master, offer, size, test_now);
	CHECK(relay_host_guest(&host.host, &message.address) == NULL);

	/* The client has no reason to know who the host sees. */
	CHECK(memcmp(none, guest.join.direct.ip, sizeof(none)) == 0);

	/* More than the limit in one moment: some gets lost, the rest crosses. */
	static uint8_t block[RELAY_PACKET_MAX];
	const uint32_t burst = RELAY_BURST_BYTES / sizeof(block);
	for (uint32_t packet = 0; packet < burst + 20U; ++packet) {
		relay_socket_send(host.socket, &door, block, sizeof(block));
	}
	for (uint32_t turn = 0; turn < 5U; ++turn) {
		server_run(server);
		player_run(&guest);
	}
	CHECK(guest.game_count >= burst - 1U && guest.game_count <= burst + 1U);
	run_all(server, &host, &guest, 15U);
	/* A file that the game paces crosses whole: 15 packets each 200 ms are 110 KB/s. */
	guest.game_count = 0;
	for (uint32_t turn = 0; turn < 20U; ++turn) {
		for (uint32_t packet = 0; packet < 15U; ++packet) {
			relay_socket_send(host.socket, &door, block, sizeof(block));
		}
		run_all(server, &host, &guest, 2U);
	}
	CHECK(guest.game_count == 300U);

	close_pair(&host, &guest);
	relay_socket_close(thief.socket);
	test_now += STEP_MS;
	server_run(server);
	CHECK(relay_sessions_active(server->sessions) == 0 && relay_rooms_count(server->rooms) == 0);
	RelaySessionEnd end;
	CHECK(relay_sessions_take_end(server->sessions, &end) && end.client_bytes == sizeof(hello) &&
		  end.dropped != 0);
	CHECK(!relay_sessions_take_end(server->sessions, &end));
}

static void test_expiry(Server *server)
{
	RelaySessionKeys keys;
	CHECK(relay_sessions_open(server->sessions, test_now, &keys));
	test_now += RELAY_PERMIT_MS - 1U;
	server_run(server);
	CHECK(relay_sessions_has(server->sessions, &keys));
	test_now += 1U;
	server_run(server);
	CHECK(!relay_sessions_has(server->sessions, &keys));
	RelaySessionEnd end;
	CHECK(relay_sessions_take_end(server->sessions, &end) && end.seconds == 60U);

	/* Greetings alone do not keep a session: the players have to talk. */
	Player host;
	Player guest;
	open_pair(server, &host, &guest);
	run_all(server, &host, &guest, 590U);
	CHECK(guest.join.state == RELAY_JOIN_READY);
	run_all(server, &host, &guest, 120U);
	CHECK(guest.join.state == RELAY_JOIN_LOST);
	close_pair(&host, &guest);
	server_run(server);
	while (relay_sessions_take_end(server->sessions, &end)) {
	}
}

static void test_loading(Server *server)
{
	Player host;
	Player guest;
	player_start(&host);
	player_start(&guest);
	open_host(&host, BOTH);
	run_all(server, &host, NULL, 5U);
	/* The host loads a track: nobody runs it, and its guest waits without a port. */
	relay_host_set_loading(&host.host, 1, test_now);
	open_join(&guest, host.host.code, BOTH);
	run_all(server, &guest, NULL, 500U);
	CHECK(guest.join.state == RELAY_JOIN_HOST_LOADING);
	CHECK(relay_sessions_active(server->sessions) == 0);
	relay_host_set_loading(&host.host, 0, test_now);
	run_all(server, &host, &guest, 30U);
	CHECK(guest.join.state == RELAY_JOIN_DIRECT && !guest.join.host_loading);
	CHECK(guest.join.direct.port != 0);
	/* It loads again while the game tries its address. */
	relay_host_set_loading(&host.host, 1, test_now);
	run_all(server, &guest, NULL, 20U);
	CHECK(guest.join.state == RELAY_JOIN_DIRECT && guest.join.host_loading);
	CHECK(relay_join_use_relay(&guest.join));
	run_all(server, &guest, NULL, 20U);
	CHECK(guest.join.state == RELAY_JOIN_HOST_LOADING);
	relay_host_set_loading(&host.host, 0, test_now);
	run_all(server, &host, &guest, 40U);
	CHECK(guest.join.state == RELAY_JOIN_READY);
	relay_join_close(&guest.join);
	/* It never returns. */
	relay_host_set_loading(&host.host, 1, test_now);
	open_join(&guest, host.host.code, BOTH);
	run_all(server, &guest, NULL, 950U);
	CHECK(guest.join.state == RELAY_JOIN_HOST_SILENT);
	close_pair(&host, &guest);
	server_run(server);
}

static uint8_t join_reason(Server *server, Player *host, const uint8_t *code, uint16_t version)
{
	Player guest;
	player_start(&guest);
	open_join(&guest, code, RELAY_FLAG_RELAY);
	guest.join.version = version;
	run_all(server, host, &guest, 8U);
	uint8_t reason = guest.join.state == RELAY_JOIN_FAILED ? guest.join.reason : UINT8_MAX;
	CHECK(guest.join.host_version == (reason == RELAY_REASON_VERSION ? TEST_VERSION : 0));
	relay_join_close(&guest.join);
	relay_socket_close(guest.socket);
	return reason;
}

static void test_refusals(Server *server)
{
	Player host;
	player_start(&host);
	open_host(&host, RELAY_FLAG_DIRECT);
	run_all(server, &host, NULL, 5U);
	const uint8_t *code = host.host.code;
	CHECK(join_reason(server, &host, code, TEST_VERSION) == RELAY_REASON_NOT_ALLOWED);
	CHECK(join_reason(server, &host, code, TEST_VERSION + 1U) == RELAY_REASON_VERSION);
	relay_host_set_flags(&host.host, BOTH, test_now);
	/* New sessions in a minute. The ports are fewer than those, but they close. */
	test_now += RELAY_PERMIT_MS;
	for (uint32_t count = 0; count < 10U; ++count) {
		CHECK(join_reason(server, &host, code, TEST_VERSION) == UINT8_MAX);
	}
	CHECK(join_reason(server, &host, code, TEST_VERSION) == RELAY_REASON_TOO_MANY);
	run_all(server, &host, NULL, 600U);
	CHECK(join_reason(server, &host, code, TEST_VERSION) == UINT8_MAX);
	/* Wrong codes. The same one again is not another attempt. */
	uint8_t wrong[RELAY_CODE_SIZE];
	memcpy(wrong, code, sizeof(wrong));
	for (uint32_t count = 0; count < 12U; ++count) {
		/* The first three are equal, so these are ten codes. */
		wrong[0] = (uint8_t)(code[0] == '3' ? '4' : '3');
		wrong[1] = (uint8_t)RELAY_CODE_LETTERS[count < 3U ? 0 : count];
		CHECK(join_reason(server, &host, wrong, TEST_VERSION) == RELAY_REASON_UNKNOWN_ROOM);
	}
	CHECK(join_reason(server, &host, code, TEST_VERSION) == RELAY_REASON_TOO_MANY);
	run_all(server, &host, NULL, 6000U);
	CHECK(join_reason(server, &host, code, TEST_VERSION) == UINT8_MAX);
	relay_host_close(&host.host);
	relay_socket_close(host.socket);
	server_run(server);
}

/* The answers to the greetings get lost, but the game still hears the other side. */
static void test_lost_answers(Server *server)
{
	Player host;
	Player guest;
	open_pair(server, &host, &guest);
	const RelayAddress door = guest.join.link.address;
	for (uint32_t turn = 0; turn < 150U; ++turn) {
		test_now += STEP_MS;
		relay_join_heard(&guest.join, &door);
		relay_join_update(&guest.join, test_now);
	}
	CHECK(guest.join.state == RELAY_JOIN_READY);
	relay_join_heard(&guest.join, &host.host.master);
	for (uint32_t turn = 0; turn < 72U; ++turn) {
		test_now += STEP_MS;
		relay_join_update(&guest.join, test_now);
	}
	CHECK(guest.join.state == RELAY_JOIN_LOST);
	close_pair(&host, &guest);
	server_run(server);
}

/* The host closes its program and opens it again, with the code in a file. */
static void test_reopen(Server *server)
{
	static const char file[] = "test-room.key";
	Player host;
	Player guest;
	open_pair(server, &host, &guest);
	RelayRoomKey saved;
	RelayRoomKey read;
	CHECK(relay_host_save(&host.host, &saved) && relay_room_key_write(file, &saved));
	relay_host_pause(&host.host, test_now);
	relay_socket_close(host.socket);
	CHECK(!relay_host_save(&host.host, &read));
	run_all(server, &guest, NULL, 75U);
	CHECK(guest.join.state == RELAY_JOIN_LOST);
	/* Whoever wants to enter now waits. */
	CHECK(relay_join_again(&guest.join));
	run_all(server, &guest, NULL, 300U);
	CHECK(guest.join.state == RELAY_JOIN_HOST_LOADING);
	player_start(&host);
	open_host(&host, BOTH);
	CHECK(relay_room_key_read(file, &read) && memcmp(&read, &saved, sizeof(read)) == 0);
	relay_host_resume(&host.host, &read);
	CHECK(!relay_host_listed(&host.host));
	run_all(server, &host, &guest, 40U);
	CHECK(relay_host_listed(&host.host) &&
		  memcmp(host.host.code, saved.code, sizeof(saved.code)) == 0);
	CHECK(guest.join.state == RELAY_JOIN_READY && relay_rooms_count(server->rooms) == 1U);
	close_pair(&host, &guest);

	/* A server with another secret does not know that code, and gives a new one. */
	saved.key[0] ^= 1U;
	player_start(&host);
	open_host(&host, BOTH);
	relay_host_resume(&host.host, &saved);
	run_all(server, &host, NULL, 20U);
	CHECK(relay_host_listed(&host.host) &&
		  memcmp(host.host.code, saved.code, sizeof(saved.code)) != 0);
	relay_host_close(&host.host);
	relay_socket_close(host.socket);
	server_run(server);
	FILE *broken = fopen(file, "wb");
	fputs("short", broken);
	fclose(broken);
	CHECK(!relay_room_key_read(file, &read));
	remove(file);
	CHECK(!relay_room_key_read(file, &read));
}

/* A game that returns each few seconds is always the same attempt. */
static void test_again(Server *server)
{
	Player host;
	Player guest;
	test_now += 2U * RELAY_PERMIT_MS;
	open_pair(server, &host, &guest);
	const uint64_t attempt = guest.join.attempt;
	for (uint32_t count = 0; count < 20U; ++count) {
		relay_join_leave(&guest.join);
		CHECK(guest.join.state == RELAY_JOIN_CLOSED);
		server_run(server);
		CHECK(relay_join_again(&guest.join));
		run_all(server, &host, &guest, 8U);
		CHECK(guest.join.state == RELAY_JOIN_READY && guest.join.attempt == attempt);
		CHECK(relay_sessions_active(server->sessions) == 1U);
	}
	/* Without a goodbye, the session is the same one. */
	const uint32_t session = guest.join.link.session;
	guest.join.state = RELAY_JOIN_LOST;
	CHECK(relay_join_again(&guest.join));
	run_all(server, &host, &guest, 8U);
	CHECK(guest.join.state == RELAY_JOIN_READY && guest.join.link.session == session);
	/* Now the host only accepts its own address. */
	guest.join.flags = BOTH;
	relay_host_set_flags(&host.host, RELAY_FLAG_DIRECT, test_now);
	run_all(server, &host, &guest, 5U);
	CHECK(relay_join_again(&guest.join));
	run_all(server, &host, &guest, 20U);
	CHECK(guest.join.state == RELAY_JOIN_DIRECT);
	RelayJoin never;
	memset(&never, 0, sizeof(never));
	CHECK(!relay_join_again(&never));
	close_pair(&host, &guest);
	server_run(server);
}

static void test_restart(Server *server)
{
	Player host;
	Player guest;
	open_pair(server, &host, &guest);
	uint8_t code[RELAY_CODE_SIZE];
	memcpy(code, host.host.code, sizeof(code));
	const RelayAddress door = guest.join.link.address;
	server_stop(server);
	server_start(server, TEST_SESSIONS);
	/* Both notice it in five to seven seconds. */
	run_all(server, &host, &guest, 45U);
	CHECK(guest.join.state == RELAY_JOIN_READY);
	run_all(server, &host, &guest, 27U);
	CHECK(guest.join.state == RELAY_JOIN_LOST);
	RelayAddress lost;
	CHECK(relay_host_take_lost(&host.host, &lost, test_now) && relay_same_address(&lost, &door));
	CHECK(!relay_host_take_lost(&host.host, &lost, test_now));
	/* The room returns with its code, and its guest too. */
	run_all(server, &host, &guest, 100U);
	CHECK(relay_host_listed(&host.host) && memcmp(code, host.host.code, sizeof(code)) == 0);
	open_join(&guest, code, RELAY_FLAG_RELAY);
	run_all(server, &host, &guest, 10U);
	CHECK(guest.join.state == RELAY_JOIN_READY);
	close_pair(&host, &guest);
	server_run(server);
}

/* Another network, for example from Wi-Fi to mobile data: the same permit, and the
 * same key of the room, are valid from the new address. */
static void test_new_address(Server *server)
{
	static const uint8_t text[] = {1, 2, 3, 4};
	Player host;
	Player guest;
	open_pair(server, &host, &guest);
	const RelayAddress door = guest.join.link.address;
	RelaySocket old = guest.socket;
	guest.socket = relay_socket_open(0);
	run_all(server, &host, &guest, (RELAY_HELLO_MS + 1000U) / STEP_MS);
	relay_socket_send(guest.socket, &door, text, sizeof(text));
	relay_socket_send(host.socket, &door, text, 3U);
	run_all(server, &host, &guest, 3U);
	CHECK(host.game_count == 1U && relay_same_address(&host.game_from, &door));
	CHECK(guest.game_count == 1U && guest.join.state == RELAY_JOIN_READY);
	relay_socket_close(old);

	old = host.socket;
	host.socket = relay_socket_open(0);
	run_all(server, &host, &guest, (RELAY_KEEPALIVE_MS + 1000U) / STEP_MS);
	CHECK(relay_host_listed(&host.host) && guest.join.state == RELAY_JOIN_READY);
	relay_socket_send(guest.socket, &door, text, sizeof(text));
	run_all(server, &host, &guest, 3U);
	CHECK(host.game_count == 2U);
	Player second;
	player_start(&second);
	open_join(&second, host.host.code, RELAY_FLAG_RELAY);
	run_all(server, &host, &second, 10U);
	CHECK(second.join.state == RELAY_JOIN_READY);
	relay_join_close(&second.join);
	relay_socket_close(second.socket);
	relay_socket_close(old);
	close_pair(&host, &guest);
	server_run(server);
}

/* All the ports at once, and one more. */
static void test_all_ports(void)
{
	Server server;
	static RelaySessionKeys keys[RELAY_PORT_COUNT];
	static const uint8_t text[] = {1, 2, 3, 4};
	memset(&server, 0, sizeof(server));
	server_start(&server, RELAY_PORT_COUNT);
	CHECK(relay_sessions_ports(server.sessions) == RELAY_PORT_COUNT);
	Player host;
	Player guest;
	player_start(&host);
	player_start(&guest);
	for (uint32_t index = 0; index < RELAY_PORT_COUNT; ++index) {
		CHECK(relay_sessions_open(server.sessions, test_now, &keys[index]));
		RelayAddress door = local(keys[index].port);
		RelayMessage hello;
		memset(&hello, 0, sizeof(hello));
		hello.type = RELAY_HELLO;
		hello.session = keys[index].session;
		hello.role = RELAY_ROLE_HOST;
		memcpy(hello.permit, keys[index].host_permit, sizeof(hello.permit));
		relay_send_message(send_from, &host.socket, &door, &hello);
		hello.role = RELAY_ROLE_CLIENT;
		memcpy(hello.permit, keys[index].client_permit, sizeof(hello.permit));
		relay_send_message(send_from, &guest.socket, &door, &hello);
		/* The answers to all of them do not fit in the memory of a socket. */
		if (index % 16U == 0) {
			server_run(&server);
			player_run(&host);
			player_run(&guest);
		}
	}
	RelaySessionKeys extra;
	CHECK(!relay_sessions_open(server.sessions, test_now, &extra));
	server_run(&server);
	server_run(&server);
	player_run(&host);
	for (uint32_t index = 0; index < RELAY_PORT_COUNT; ++index) {
		RelayAddress door = local(keys[index].port);
		relay_socket_send(guest.socket, &door, text, sizeof(text));
		if (index % 16U == 0) {
			server_run(&server);
			player_run(&host);
		}
	}
	for (uint32_t turn = 0; turn < 10U; ++turn) {
		server_run(&server);
		player_run(&host);
	}
	CHECK(host.game_count == RELAY_PORT_COUNT);
	relay_socket_close(host.socket);
	relay_socket_close(guest.socket);
	server_stop(&server);
}

/* The list, with more rooms than fit in one packet. */
#define LIST_TEST_ROOMS 16U

static RelayPublic test_public[LIST_TEST_ROOMS];
static RelayListQuery test_query;

static void list_step(Server *server, Player *hosts, Player *looker)
{
	uint8_t data[RELAY_PACKET_MAX];
	RelayAddress from;
	int size;
	test_now += STEP_MS;
	for (uint32_t index = 0; index < LIST_TEST_ROOMS; ++index) {
		while ((size = relay_socket_receive(hosts[index].socket, &from, data, sizeof(data))) > 0) {
			relay_public_receive(&test_public[index], &hosts[index].host, &from, data,
								 (size_t)size);
			relay_host_receive(&hosts[index].host, &from, data, (size_t)size, test_now);
		}
		relay_host_update(&hosts[index].host, test_now);
		relay_public_update(&test_public[index], &hosts[index].host, test_now);
	}
	while ((size = relay_socket_receive(looker->socket, &from, data, sizeof(data))) > 0) {
		relay_list_receive(&test_query, &from, data, (size_t)size, test_now);
	}
	relay_list_update(&test_query, test_now);
	server_run(server);
}

static void list_steps(Server *server, Player *hosts, Player *looker, uint32_t steps)
{
	for (uint32_t step = 0; step < steps; ++step) {
		list_step(server, hosts, looker);
	}
}

static void test_list(Server *server)
{
	static Player hosts[LIST_TEST_ROOMS];
	Player looker;
	RelayAddress master = local(TEST_MASTER_PORT);
	uint8_t info[RELAY_INFO_MAX];
	memset(info, 'x', sizeof(info));
	memset(test_public, 0, sizeof(test_public));
	test_now += 1000000U;
	server_run(server);
	player_start(&looker);
	for (uint32_t index = 0; index < LIST_TEST_ROOMS; ++index) {
		player_start(&hosts[index]);
		open_host(&hosts[index], BOTH);
	}
	/* Every room starts private. */
	relay_list_open(&test_query, send_from, &looker.socket, &master, RELAY_GAME_NETSTUNTS);
	list_steps(server, hosts, &looker, 20U);
	CHECK(relay_host_listed(&hosts[0].host) && !relay_public_listed(&test_public[0]));
	CHECK(test_query.state == RELAY_LIST_DONE && test_query.count == 0);
	/* All but one become public. */
	for (uint32_t index = 1U; index < LIST_TEST_ROOMS; ++index) {
		info[0] = (uint8_t)index;
		relay_public_set(&test_public[index], info, sizeof(info));
	}
	list_steps(server, hosts, &looker, 20U);
	CHECK(relay_public_listed(&test_public[1]));
	relay_list_again(&test_query);
	list_steps(server, hosts, &looker, 20U);
	CHECK(test_query.state == RELAY_LIST_DONE && test_query.count == LIST_TEST_ROOMS - 1U);
	for (uint32_t index = 0; index < test_query.count; ++index) {
		CHECK(test_query.rooms[index].size == RELAY_INFO_MAX &&
			  test_query.rooms[index].version == TEST_VERSION &&
			  memcmp(test_query.rooms[index].code, hosts[0].host.code, RELAY_CODE_SIZE) != 0);
	}
	/* Another game sees nothing of this one. */
	relay_list_open(&test_query, send_from, &looker.socket, &master, RELAY_GAME_NETGENIUS);
	list_steps(server, hosts, &looker, 10U);
	CHECK(test_query.state == RELAY_LIST_DONE && test_query.count == 0);
	/* Nobody else can announce a room, even with its code. */
	uint8_t forged[38] = {0xFF, 0xFF, RELAY_VERSION, RELAY_ROOM_INFO};
	memcpy(forged + 8U, hosts[0].host.code, RELAY_CODE_SIZE);
	forged[32] = sizeof(forged) - 33U;
	relay_socket_send(hosts[0].socket, &master, forged, sizeof(forged));
	relay_list_open(&test_query, send_from, &looker.socket, &master, RELAY_GAME_NETSTUNTS);
	list_steps(server, hosts, &looker, 20U);
	CHECK(test_query.count == LIST_TEST_ROOMS - 1U);
	/* One goes back to private, and another one closes. */
	relay_public_set(&test_public[1], NULL, 0);
	relay_host_close(&hosts[2].host);
	list_steps(server, hosts, &looker, 20U);
	relay_list_again(&test_query);
	list_steps(server, hosts, &looker, 20U);
	CHECK(test_query.count == LIST_TEST_ROOMS - 3U);
	/* A room that no longer says it is public leaves, even if its goodbye got lost. */
	for (uint32_t step = 0; step < RELAY_ROOM_SILENCE_MS / STEP_MS + 10U; ++step) {
		memset(&test_public[3], 0, sizeof(test_public[3]));
		list_step(server, hosts, &looker);
	}
	relay_list_again(&test_query);
	list_steps(server, hosts, &looker, 20U);
	CHECK(test_query.count == LIST_TEST_ROOMS - 4U);
	/* A server without list, or none. */
	relay_list_again(&test_query);
	for (uint32_t step = 0; step < 50U; ++step) {
		test_now += STEP_MS;
		relay_list_update(&test_query, test_now);
	}
	CHECK(test_query.state == RELAY_LIST_SILENT);
	for (uint32_t index = 0; index < LIST_TEST_ROOMS; ++index) {
		relay_host_close(&hosts[index].host);
		relay_socket_close(hosts[index].socket);
	}
	relay_socket_close(looker.socket);
	server_run(server);
}

int main(void)
{
	Server server;
	memset(&server, 0, sizeof(server));
	CHECK(relay_socket_start() && relay_random(server.secret, sizeof(server.secret)));
	test_now = 1000U;
	test_messages();
	test_codes();
	server_start(&server, TEST_SESSIONS);
	test_session(&server);
	test_expiry(&server);
	test_new_address(&server);
	test_loading(&server);
	test_refusals(&server);
	test_lost_answers(&server);
	test_reopen(&server);
	test_again(&server);
	test_restart(&server);
	test_list(&server);
	server_stop(&server);
	test_all_ports();
	printf(failures == 0 ? "All relay tests passed\n" : "Relay tests failed\n");
	return failures == 0 ? 0 : 1;
}
