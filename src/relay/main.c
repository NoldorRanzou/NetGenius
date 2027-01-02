#include "relay_rooms.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* NetRelay: the codes of the rooms and the relay, without the list of rooms of
 * any game. */

#define WAIT_MS 1000U
#define PACKETS_PER_TURN 256U
#define DEFAULT_SECRET "relay.key"
#define TIME_SIZE 32U

static void write_log(const char *text)
{
	char moment[TIME_SIZE];
	time_t now = time(NULL);
	strftime(moment, sizeof(moment), "%Y-%m-%d %H:%M:%S", localtime(&now));
	printf("%s %s\n", moment, text);
	fflush(stdout);
}

static void send_packet(void *user, const RelayAddress *to, const uint8_t *data, size_t size)
{
	relay_socket_send(*(RelaySocket *)user, to, data, size);
}

static int read_port(const char *text, uint16_t *port)
{
	char *end;
	unsigned long value = strtoul(text, &end, 10);
	if (*text == 0 || *end != 0 || value == 0 || value > UINT16_MAX) {
		return 0;
	}
	*port = (uint16_t)value;
	return 1;
}

int main(int argc, char **argv)
{
	uint16_t port = RELAY_MASTER_PORT;
	uint16_t first = RELAY_FIRST_PORT;
	for (int index = 1; index < argc; index += 2) {
		int valid = index + 1 < argc;
		if (valid && strcmp(argv[index], "-port") == 0) {
			valid = read_port(argv[index + 1], &port);
		} else if (valid && strcmp(argv[index], "-first") == 0) {
			valid = read_port(argv[index + 1], &first);
		} else {
			valid = 0;
		}
		if (!valid) {
			fprintf(stderr, "Usage: NetRelay [-port PORT] [-first FIRST_PORT_OF_THE_SESSIONS]\n");
			return 1;
		}
	}
	uint8_t secret[RELAY_SECRET_SIZE];
	if (!relay_socket_start() || !relay_secret_load(DEFAULT_SECRET, secret)) {
		fprintf(stderr, "Cannot start the network, or read " DEFAULT_SECRET ".\n");
		return 1;
	}
	RelaySocket socket = relay_socket_open(port);
	RelaySessions *sessions = relay_sessions_create(first, RELAY_PORT_COUNT);
	if (socket == RELAY_NO_SOCKET || sessions == NULL) {
		fprintf(stderr, "Cannot open the UDP ports %u and %u. Another program may be using them.\n",
				(unsigned)port, (unsigned)first);
		return 1;
	}
	RelayAddress same = {{0}, 0};
	RelayRooms *rooms = relay_rooms_create(secret, &same, sessions, send_packet, &socket);
	if (rooms == NULL) {
		return 1;
	}
	char line[200];
	snprintf(line, sizeof(line), "Relay on UDP port %u, with %u ports for sessions from %u.",
			 (unsigned)port, (unsigned)relay_sessions_ports(sessions), (unsigned)first);
	write_log(line);
	for (;;) {
		relay_sessions_run(sessions, socket, WAIT_MS, relay_clock);
		for (uint32_t count = 0; count < PACKETS_PER_TURN; ++count) {
			uint8_t data[RELAY_PACKET_MAX];
			RelayAddress from;
			int size = relay_socket_receive(socket, &from, data, sizeof(data));
			if (size == 0) {
				break;
			}
			if (size > 0) {
				relay_rooms_receive(rooms, &from, data, (size_t)size, relay_clock());
			}
		}
		relay_rooms_update(rooms, relay_clock());
		RelaySessionEnd end;
		while (relay_sessions_take_end(sessions, &end)) {
			snprintf(
				line, sizeof(line),
				"Session %08lx ended: %lu s, %llu bytes from the host and %llu from the client, "
				"%lu packets dropped.",
				(unsigned long)end.session, (unsigned long)end.seconds,
				(unsigned long long)end.host_bytes, (unsigned long long)end.client_bytes,
				(unsigned long)end.dropped);
			write_log(line);
		}
	}
}
