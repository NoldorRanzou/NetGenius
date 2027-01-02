#include "relay_socket.h"
#include <string.h>

#ifdef _WIN32
#include <mswsock.h>
typedef int RelayLength;
#ifndef SIO_UDP_CONNRESET
#define SIO_UDP_CONNRESET _WSAIOW(IOC_VENDOR, 12)
#endif
#else
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
typedef socklen_t RelayLength;
#endif

#define RECEIVE_BUFFER (256 * 1024)

int relay_socket_start(void)
{
#ifdef _WIN32
	WSADATA data;
	return WSAStartup(MAKEWORD(2, 2), &data) == 0;
#else
	return 1;
#endif
}

static struct sockaddr_in to_system(const RelayAddress *address)
{
	struct sockaddr_in result;
	memset(&result, 0, sizeof(result));
	result.sin_family = AF_INET;
	result.sin_port = htons(address->port);
	memcpy(&result.sin_addr, address->ip, sizeof(address->ip));
	return result;
}

RelaySocket relay_socket_open(uint16_t port)
{
	RelaySocket result = socket(AF_INET, SOCK_DGRAM, 0);
	if (result == RELAY_NO_SOCKET) {
		return result;
	}
	RelayAddress any = {{0}, port};
	struct sockaddr_in address = to_system(&any);
	int buffer = RECEIVE_BUFFER;
#ifdef _WIN32
	u_long nonblocking = 1;
	BOOL report = FALSE;
	BOOL exclusive = TRUE;
	DWORD returned = 0;
	int failed = ioctlsocket(result, FIONBIO, &nonblocking) != 0;
	/* Without this, a player who closes the game makes the next read fail. */
	WSAIoctl(result, SIO_UDP_CONNRESET, &report, sizeof(report), NULL, 0, &returned, NULL, NULL);
	setsockopt(result, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, (const char *)&exclusive,
			   sizeof(exclusive));
#else
	int failed = fcntl(result, F_SETFL, O_NONBLOCK) != 0;
#endif
	setsockopt(result, SOL_SOCKET, SO_RCVBUF, (const char *)&buffer, sizeof(buffer));
	if (failed || bind(result, (struct sockaddr *)&address, sizeof(address)) != 0) {
		relay_socket_close(result);
		return RELAY_NO_SOCKET;
	}
	return result;
}

void relay_socket_close(RelaySocket socket)
{
#ifdef _WIN32
	closesocket(socket);
#else
	close(socket);
#endif
}

void relay_socket_send(RelaySocket socket, const RelayAddress *to, const uint8_t *data, size_t size)
{
	struct sockaddr_in address = to_system(to);
	/* A lost packet is normal here: the games repeat what matters. */
#ifdef _WIN32
	sendto(socket, (const char *)data, (int)size, 0, (struct sockaddr *)&address, sizeof(address));
#else
	(void)!sendto(socket, data, size, 0, (struct sockaddr *)&address, sizeof(address));
#endif
}

int relay_socket_receive(RelaySocket socket, RelayAddress *from, uint8_t *data, size_t capacity)
{
	struct sockaddr_in address;
	RelayLength length = sizeof(address);
#ifdef _WIN32
	int size =
		recvfrom(socket, (char *)data, (int)capacity, 0, (struct sockaddr *)&address, &length);
	if (size == SOCKET_ERROR) {
		return WSAGetLastError() == WSAEWOULDBLOCK ? 0 : -1;
	}
#else
	int size = (int)recvfrom(socket, data, capacity, 0, (struct sockaddr *)&address, &length);
	if (size < 0) {
		return errno == EAGAIN || errno == EWOULDBLOCK ? 0 : -1;
	}
#endif
	memcpy(from->ip, &address.sin_addr, sizeof(from->ip));
	from->port = ntohs(address.sin_port);
	/* An empty packet is not the end. */
	return size != 0 ? size : -1;
}

int relay_socket_wait(RelayPoll *sockets, size_t count, uint32_t milliseconds)
{
#ifdef _WIN32
	return WSAPoll(sockets, (ULONG)count, (INT)milliseconds);
#else
	return poll(sockets, (nfds_t)count, (int)milliseconds);
#endif
}
