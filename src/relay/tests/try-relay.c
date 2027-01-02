#include "relay_client.h"
#include "relay_socket.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifndef _WIN32
#include <netdb.h>
#include <netinet/in.h>
#else
#include <ws2tcpip.h>
#endif

/* Tries a relay that is already running, from another network: opens a room, enters
 * it as several guests, and sends packets like those of a race in both directions.
 * The room is not in any public list, and closes at the end.
 *     try-relay <name or address of the server> [port] */

#define USUAL_PORT 27200U
/* The relay lets one address open ten sessions per minute. */
#define GUESTS 7U
#define TRY_VERSION 7U
#define OPENING_MS 15000U
#define RACE_MS 20000U
#define LAST_MS 1000U
#define PACKET_MS 50U
#define PACKET_SIZE 200U
#define ROUND_TRIPS (RACE_MS / PACKET_MS + 1U)

typedef struct Guest {
	RelaySocket socket;
	RelayJoin join;
	uint32_t sent;
	uint32_t returned;
	uint64_t total_ms;
	uint64_t worst_ms;
} Guest;

static RelaySocket host_socket;
static RelayHost host;
static Guest guests[GUESTS];

static uint64_t now_ms(void)
{
	struct timespec now;
#ifdef _WIN32
	timespec_get(&now, TIME_UTC);
#else
	clock_gettime(CLOCK_MONOTONIC, &now);
#endif
	return (uint64_t)now.tv_sec * 1000U + (uint64_t)now.tv_nsec / 1000000U;
}

static void send_from(void *user, const RelayAddress *to, const uint8_t *data, size_t size)
{
	relay_socket_send(*(RelaySocket *)user, to, data, size);
}

static int find_server(const char *name, uint16_t port, RelayAddress *address)
{
	struct addrinfo wanted;
	struct addrinfo *found = NULL;
	memset(&wanted, 0, sizeof(wanted));
	wanted.ai_family = AF_INET;
	wanted.ai_socktype = SOCK_DGRAM;
	if (getaddrinfo(name, NULL, &wanted, &found) != 0 || found == NULL) {
		return 0;
	}
	memcpy(address->ip, &((struct sockaddr_in *)(void *)found->ai_addr)->sin_addr, RELAY_IP_SIZE);
	address->port = port;
	freeaddrinfo(found);
	return 1;
}

/* The host returns each packet to the guest that sent it. */
static void run_host(uint64_t now)
{
	uint8_t data[RELAY_PACKET_MAX];
	RelayAddress from;
	int size;
	while ((size = relay_socket_receive(host_socket, &from, data, sizeof(data))) != 0) {
		if (size > 0 && relay_is_message(data, (size_t)size)) {
			relay_host_receive(&host, &from, data, (size_t)size, now);
		} else if (size > 0 && relay_host_guest(&host, &from) != NULL) {
			relay_host_heard(&host, &from);
			relay_socket_send(host_socket, &from, data, (size_t)size);
		}
	}
	relay_host_update(&host, now);
}

static void run_guest(Guest *guest, uint64_t now)
{
	uint8_t data[RELAY_PACKET_MAX];
	RelayAddress from;
	int size;
	while ((size = relay_socket_receive(guest->socket, &from, data, sizeof(data))) != 0) {
		if (size > 0 && relay_is_message(data, (size_t)size)) {
			relay_join_receive(&guest->join, &from, data, (size_t)size, now);
		} else if (size == (int)PACKET_SIZE) {
			uint64_t sent_at;
			memcpy(&sent_at, data + 8, sizeof(sent_at));
			const uint64_t trip = now - sent_at;
			relay_join_heard(&guest->join, &from);
			++guest->returned;
			guest->total_ms += trip;
			if (trip > guest->worst_ms) {
				guest->worst_ms = trip;
			}
		}
	}
	relay_join_update(&guest->join, now);
}

static void run_all(void)
{
	RelayPoll waiting[GUESTS + 1U];
	memset(waiting, 0, sizeof(waiting));
	waiting[GUESTS].fd = host_socket;
	waiting[GUESTS].events = POLLIN;
	for (uint32_t index = 0; index < GUESTS; ++index) {
		waiting[index].fd = guests[index].socket;
		waiting[index].events = POLLIN;
	}
	relay_socket_wait(waiting, GUESTS + 1U, 2U);
	const uint64_t now = now_ms();
	run_host(now);
	for (uint32_t index = 0; index < GUESTS; ++index) {
		run_guest(&guests[index], now);
	}
}

static uint32_t count_ready(void)
{
	uint32_t count = 0;
	for (uint32_t index = 0; index < GUESTS; ++index) {
		count += guests[index].join.state == RELAY_JOIN_READY;
	}
	return count;
}

static void send_packets(uint64_t now)
{
	uint8_t data[PACKET_SIZE];
	memset(data, 1, sizeof(data));
	memcpy(data + 8, &now, sizeof(now));
	for (uint32_t index = 0; index < GUESTS; ++index) {
		if (guests[index].join.state == RELAY_JOIN_READY) {
			relay_socket_send(guests[index].socket, &guests[index].join.link.address, data,
							  sizeof(data));
			++guests[index].sent;
		}
	}
}

static int try_server(const RelayAddress *master)
{
	uint64_t start = now_ms();
	relay_host_open(&host, send_from, &host_socket, master, RELAY_GAME_NETSTUNTS, TRY_VERSION,
					RELAY_FLAG_RELAY);
	while (!relay_host_listed(&host) && now_ms() - start < OPENING_MS) {
		run_all();
	}
	if (!relay_host_listed(&host)) {
		printf("FAILED: the server does not give a code to the room (error %u)\n", host.error);
		return 0;
	}
	printf("The room has a code after %u ms\n", (unsigned)(now_ms() - start));
	start = now_ms();
	for (uint32_t index = 0; index < GUESTS; ++index) {
		if (!relay_join_open(&guests[index].join, send_from, &guests[index].socket, master,
							 host.code, RELAY_GAME_NETSTUNTS, TRY_VERSION, RELAY_FLAG_RELAY)) {
			return 0;
		}
	}
	while (count_ready() < GUESTS && now_ms() - start < OPENING_MS) {
		run_all();
	}
	printf("%u of %u guests entered after %u ms\n", (unsigned)count_ready(), GUESTS,
		   (unsigned)(now_ms() - start));
	int good = count_ready() == GUESTS;
	start = now_ms();
	for (uint32_t packet = 0; packet < ROUND_TRIPS; ++packet) {
		send_packets(now_ms());
		while (now_ms() - start < (uint64_t)(packet + 1U) * PACKET_MS) {
			run_all();
		}
	}
	start = now_ms();
	while (now_ms() - start < LAST_MS) {
		run_all();
	}
	for (uint32_t index = 0; index < GUESTS; ++index) {
		const Guest *guest = &guests[index];
		printf("Guest %u: state %u, port %u, %u of %u packets returned, trip of %u ms, worst %u\n",
			   (unsigned)index + 1U, guest->join.state, guest->join.link.address.port,
			   (unsigned)guest->returned, (unsigned)guest->sent,
			   guest->returned ? (unsigned)(guest->total_ms / guest->returned) : 0U,
			   (unsigned)guest->worst_ms);
		good = good && guest->join.state == RELAY_JOIN_READY &&
			   guest->returned * 100U >= guest->sent * 95U;
	}
	return good;
}

int main(int count, char **words)
{
	RelayAddress master;
	if (count < 2) {
		printf("try-relay <name or address of the server> [port]\n");
		return 1;
	}
	if (!relay_socket_start() ||
		!find_server(words[1], (uint16_t)(count > 2 ? atoi(words[2]) : (int)USUAL_PORT), &master)) {
		printf("FAILED: cannot find that server\n");
		return 1;
	}
	host_socket = relay_socket_open(0);
	for (uint32_t index = 0; index < GUESTS; ++index) {
		guests[index].socket = relay_socket_open(0);
	}
	const int good = try_server(&master);
	for (uint32_t index = 0; index < GUESTS; ++index) {
		relay_join_close(&guests[index].join);
		relay_socket_close(guests[index].socket);
	}
	relay_host_close(&host);
	relay_socket_close(host_socket);
	printf(good ? "The relay works\n" : "FAILED\n");
	return !good;
}
