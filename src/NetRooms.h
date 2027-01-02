// Paso SALA1: rooms with a code, the public list, and the ways to connect (Direct, UPnP, Relay).
// The messages are those of the relay that NetStunts, NetBOR, NetGenius and NetPoP share (see src/relay).
// This file only knows ENet and the relay: nothing about Keen.
#ifndef NET_ROOMS_H
#define NET_ROOMS_H

#include <enet/enet.h>
#include <cstdint>
#include <string>
#include <vector>

// How the players reach a room
enum NetConnection
{
    NET_CONN_IP = 0,      // As always: no room and no code, they write the IP
    NET_CONN_AUTO = 1,    // Direct, with UPnP. If it does not work, the relay
    NET_CONN_DIRECT = 2,  // Only direct: the host opened the port by hand
    NET_CONN_UPNP = 3,    // Only direct: the router opens the port by itself
    NET_CONN_RELAY = 4    // Only through the relay: nobody sees the IP of the host
};
bool NetRooms_ReadConnection(const std::string& text, int& connection);  // "auto", "relay"... false = unknown
const char* NetRooms_ConnectionName(int connection);

// What the public list shows of a room
struct NetRoomInfo
{
    std::string name;      // Name of the room
    std::string folder;    // Game folder, like "keen1dm"
    std::string version;   // Version of NetGenius
    int episode = 0;       // 0 = the host has not chosen a game yet
    int level = 0;
    int players = 0;
    int maxPlayers = 8;
    int spectators = 0;
    bool deathmatch = false;
    bool teams = false;
    bool dedicated = false;
    bool playing = false;
    int pingToServer = 0;  // From the host to the server of the rooms, in ms
};

// One row of the public list
struct NetRoomRow
{
    std::string code;
    NetRoomInfo info;
    uint16_t netVersion = 0;
    int ping = 0;            // Estimated, through the relay
    bool relay = false;
    bool direct = false;
    bool loading = false;
};

// The server of the rooms ("name" or "name:port"). Only changed for tests
void NetRooms_SetMaster(const std::string& address);

// ---- Host ----
// keyFile: keeps the same code after closing and opening ("" = a new code each time)
void NetRooms_OpenHost(ENetHost* host, int connection, uint16_t netVersion, const std::string& keyFile);
void NetRooms_CloseHost(bool comesBack);  // comesBack = the program opens again at once (update): the room waits
bool NetRooms_IsHostOpen();
int NetRooms_GetHostConnection();
void NetRooms_UpdateHost();                // Every frame
void NetRooms_SetPublic(bool isPublic, const NetRoomInfo& info);  // Every frame: private = not in the list
bool NetRooms_IsListed();                  // The server says that the room is in the list
std::string NetRooms_GetCode();            // "" = no code (yet)
std::string NetRooms_TakeNews();           // What the router answered to UPnP ("" = nothing new)
// The real address of a player that came through the relay. False = not through the relay
bool NetRooms_RealAddress(const ENetAddress& seen, ENetAddress& real);
bool NetRooms_IsRelayAddress(const ENetAddress& seen);
void NetRooms_Release(const ENetAddress& seen);    // That player left
bool NetRooms_TakeLost(ENetAddress& seen);         // The relay lost this player

// ---- Player that enters with a code ----
enum NetJoinState
{
    NET_JOIN_NONE,
    NET_JOIN_ASKING,       // Asking the server of the rooms
    NET_JOIN_LOADING,      // The host is loading a level
    NET_JOIN_SILENT,       // Nobody hears the host
    NET_JOIN_DIRECT,       // Try this address now
    NET_JOIN_OPENING,      // The relay is preparing the way
    NET_JOIN_RELAY,        // Connect to this address of the relay
    NET_JOIN_LOST,         // The relay stopped answering
    NET_JOIN_FAILED
};
bool NetRooms_ReadCode(const std::string& text, std::string& code);  // Any case, with or without dash -> XXXX-XXXX
void NetRooms_OpenJoin(ENetHost* host, const std::string& code, int connection, uint16_t netVersion);
NetJoinState NetRooms_UpdateJoin(ENetAddress& address);  // Every frame
bool NetRooms_JoinHostLoading();
bool NetRooms_JoinUseRelay();              // The direct way did not work. False = the relay is not allowed
std::string NetRooms_GetJoinError(uint16_t& hostVersion);  // hostVersion = 0 if that was not the problem
bool NetRooms_JoinRoomUnknown();
void NetRooms_LeaveJoin();                 // Hang up, but remember who we are to come back
void NetRooms_ForgetJoin();

// ---- Public list ----
void NetRooms_StartList();                 // Open it, if it is not open yet
void NetRooms_OpenList();                  // Open it, or ask again now
void NetRooms_CloseList();
void NetRooms_UpdateList();
std::string NetRooms_ListText();           // "Looking for rooms...", "3 rooms"...
int NetRooms_ListSerial();                 // Changes when the rows change
const std::vector<NetRoomRow>& NetRooms_GetList();

// Only for tests
size_t NetRooms_WriteInfo(const NetRoomInfo& info, uint8_t* out, size_t size);
bool NetRooms_ReadInfo(const uint8_t* data, size_t size, NetRoomInfo& info);

#endif
