# Relay

Lets people play when the host cannot open a port. Both sides send their packets to
a server, which passes them on. NetStunts, NetBOR, NetGenius and NetPoP share it. It
is C99, depends on no game and on no library, and copies as one directory.

| File | Contents | Who needs it |
| --- | --- | --- |
| `relay_protocol.*` | The messages as bytes, and the codes of the rooms | Both |
| `relay_crypto.*` | Random numbers, and SipHash for the keys | Both |
| `relay_client.*` | `RelayHost` for a room, `RelayJoin` to enter one | The game |
| `relay_list.*` | The public list of rooms: `RelayPublic` for a host, `RelayListQuery` to look | The game |
| `relay_rooms.*` | Codes, permits and limits | The server |
| `relay_sessions.*` | Passes the packets, one port for each session | The server |
| `relay_socket.*` | UDP in Windows, Linux and macOS | The server |
| `main.c` | `NetRelay`, a server without the list of any game | The server |
| `tests/test-relay.c` | All of it, in this computer | |

```sh
cmake -S relay -B out/relay && cmake --build out/relay
ctest --test-dir out/relay --output-on-failure
```

## In a game

Link `relay_client`. The game gives it a function that sends from its own UDP port,
and the packets for which `relay_is_message()` is true. ENet never sends a packet
that starts with two bytes FF, so both can share the port. `src/net/net_relay.cpp`
of NetStunts is an example with the `intercept` callback of ENet.

- **Host**: `relay_host_open`, and `relay_host_update` many times per second. A packet
  from the address of a guest (`relay_host_guest`) belongs to that guest, and its
  `player` is the real address, to ban it. Never send that address to the others.
- **Host that loads**: `relay_host_set_loading` just before it stops reading the
  network, and after it.
- **Guest**: `relay_join_open`, and follow `state`. `RELAY_JOIN_DIRECT` has the address
  of the host. If it does not answer, cancel that connection completely and call
  `relay_join_use_relay`. With `RELAY_JOIN_READY`, connect to `link.address`.
- After `RELAY_JOIN_LOST`, or a guest in `relay_host_take_lost`, the session is over.
  Both notice it 5 to 7 seconds after the relay stops. Call `relay_join_leave`, and
  `relay_join_again` to return as the same attempt, which the limits do not count as a
  new player.
- Call `relay_host_heard` or `relay_join_heard` with each packet of the game. An answer
  that gets lost is then not taken for a relay that stopped.
- **Host that opens again**: `relay_host_save` and `relay_room_key_write` while the room
  is open, and `relay_host_pause` instead of `relay_host_close`. Then
  `relay_room_key_read`, `relay_host_open` and `relay_host_resume`. The code is the same,
  and those who enter meanwhile wait up to 90 seconds. That file is a secret, and only
  one open room can use it.
- **Direct connection**: count the 3 seconds from the moment ENet starts to connect, and
  not while `host_loading`.
- **Version**: that of the network of the game, and not of the program or of the build.
  After `RELAY_REASON_VERSION`, `host_version` has the one of the host.
- **Files**: the relay drops what goes too fast, so the game has to send them slower
  than the limit. NetStunts uses three quarters of it.
- A player that changes its network goes on with the same permit, after the next
  greeting. The host has the address of when that player entered.

A new game needs a number in `RELAY_GAME`. The server does not have to change.

## In a server

`NetRelay` uses the UDP port 27200, and 27300 to 27555 for the sessions. `-port` and
`-first` change them. A master server can have it inside instead, as
`src/net/net_master.cpp` of NetStunts does. Only one of them can use those ports.

`relay.key` is the secret of the codes, and appears in the current directory the
first time. Keep it and do not share it: with it, the rooms keep their codes after a
restart.

## Messages

Each one starts with `FF FF`, the version (1) and the type. Numbers go in
little-endian. Any other size than the one of the table is ignored.

| Type | Name | From, to | Bytes |
| --- | --- | --- | --- |
| 1 | `ROOM_REGISTER` | Host, server | 64 |
| 2 | `CHALLENGE` | Server, both | 16 |
| 3 | `ROOM_CODE` | Server, host | 32 |
| 4 | `ROOM_KEEPALIVE` | Host, server | 36 |
| 5 | `ROOM_CLOSE` | Host, server | 28 |
| 6 | `JOIN_REQUEST` | Guest, server | 64 |
| 7 | `ROOM_STATE` | Server, guest | 16 |
| 8 | `RELAY_OFFER` | Server, both | 59 |
| 9 | `HELLO` | Both, session | 25 |
| 10 | `OK` | Session, both | 9 |
| 11 | `CLOSE` | Both, session | 25 |
| 12 | `ERROR` | Server, both | 11 |

| 13 | `ROOM_INFO` | Host, server | 33 to 153 |
| 14 | `LIST_REQUEST` | Guest, server | 1200 |
| 15 | `LIST` | Server, guest | 13 to 1200 |
| 16 | `ROOM_INFO_OK` | Server, host | 8 |

The last four are the public list, and `relay_list.h` has their contents. A room is
private until its host sends `ROOM_INFO`, and again 35 seconds after the last one. What
it says is up to each game, and a stranger writes it: check it before showing it. Who
has the code of a room that accepts direct connections can learn the address of its host.

The server gives nothing to an address that has not repeated its `CHALLENGE`, and its
answers to a stranger are shorter than the question, so nobody can use it to attack
others.

## Limits

| What | Limit |
| --- | --- |
| Speed of each side of a session | 128 KB per second, and 64 KB at once. The rest is dropped |
| Permit that nobody uses, or session in silence | 60 seconds |
| Sessions for each room, and for each address | 24 and 16 |
| New sessions for each address | 10 per minute, and 30 of those who return |
| Wrong codes for each address | 10 in 10 minutes |
| Rooms, and rooms for each address | 512 and 16 |
| Size of a packet | 1500 bytes |

The server only writes how long a session was and how many bytes crossed, and never
their contents. Only IPv4 works.
