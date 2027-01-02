#ifndef RELAY_SOCKET_H
#define RELAY_SOCKET_H

#include "relay_protocol.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
typedef SOCKET RelaySocket;
typedef WSAPOLLFD RelayPoll;
#define RELAY_NO_SOCKET INVALID_SOCKET
#else
#include <poll.h>
typedef int RelaySocket;
typedef struct pollfd RelayPoll;
#define RELAY_NO_SOCKET (-1)
#endif

/* UDP sockets of the server. The games use those of ENet instead. */

#ifdef __cplusplus
extern "C" {
#endif

/* Call it once before the others. Returns zero if there is no network. */
int relay_socket_start(void);
/* A socket that never waits, in all the addresses of this computer. */
RelaySocket relay_socket_open(uint16_t port);
void relay_socket_close(RelaySocket socket);
void relay_socket_send(RelaySocket socket, const RelayAddress *to, const uint8_t *data,
					   size_t size);
/* Returns the size of a packet, zero if there are no more, or a negative number
 * if one has to be skipped, for example because its receiver has gone. */
int relay_socket_receive(RelaySocket socket, RelayAddress *from, uint8_t *data, size_t capacity);
/* Wait until one can be read. Unlike select, it has no limit of sockets. */
int relay_socket_wait(RelayPoll *sockets, size_t count, uint32_t milliseconds);

#ifdef __cplusplus
}
#endif

#endif
