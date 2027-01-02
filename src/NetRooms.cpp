// Paso SALA1: rooms with a code, the public list, and the ways to connect. See NetRooms.h
#include "NetRooms.h"
#include "NetUpnp.h"
#include "relay/relay_client.h"
#include "relay/relay_list.h"
#include <atomic>
#include <chrono>
#include <cstring>
#include <memory>
#include <thread>

static std::string gMasterName = "bdbros.ddns.net";

void NetRooms_SetMaster(const std::string& address)
{
    if (!address.empty())
        gMasterName = address;
}

static uint64_t Now()
{
    return (uint64_t)std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}

bool NetRooms_ReadConnection(const std::string& text, int& connection)
{
    std::string low;
    for (char c : text)
        low.push_back((char)tolower((unsigned char)c));
    for (int i = NET_CONN_IP; i <= NET_CONN_RELAY; i++)
    {
        std::string name = NetRooms_ConnectionName(i);
        for (char& c : name)
            c = (char)tolower((unsigned char)c);
        if (low == name || (i == NET_CONN_AUTO && low == "auto"))
        {
            connection = i;
            return true;
        }
    }
    return false;
}

const char* NetRooms_ConnectionName(int connection)
{
    static const char* names[] = { "IP", "AUTOMATIC", "DIRECT", "UPNP", "RELAY" };
    return (connection >= NET_CONN_IP && connection <= NET_CONN_RELAY) ? names[connection] : "?";
}

// ---------- Address of the server of the rooms ----------
// Looking for a name can take seconds, so another thread does it. It can end after we stopped waiting.
struct Lookup
{
    std::string host;
    ENetAddress address;
    std::atomic<int> state{0};  // 0 = looking, 1 = found, 2 = failed
};
typedef std::shared_ptr<Lookup> LookupPtr;

static LookupPtr StartLookup()
{
    LookupPtr look = std::make_shared<Lookup>();
    look->host = gMasterName;
    look->address.host = 0;
    look->address.port = RELAY_MASTER_PORT;
    const size_t colon = look->host.find(':');
    if (colon != std::string::npos)
    {
        look->address.port = (enet_uint16)std::atoi(look->host.c_str() + colon + 1);
        look->host.resize(colon);
    }
    std::thread([look]()
    {
        look->state = (enet_address_set_host(&look->address, look->host.c_str()) == 0) ? 1 : 2;
    }).detach();
    return look;
}

// ENet keeps the numbers of an address as they travel, and the relay too
static RelayAddress ToRelay(const ENetAddress& a)
{
    RelayAddress r;
    memcpy(r.ip, &a.host, sizeof(r.ip));
    r.port = a.port;
    return r;
}
static ENetAddress ToENet(const RelayAddress& a)
{
    ENetAddress r;
    memcpy(&r.host, a.ip, sizeof(a.ip));
    r.port = a.port;
    return r;
}
static void SendFrom(ENetSocket socket, const RelayAddress* to, const uint8_t* data, size_t size)
{
    ENetAddress address = ToENet(*to);
    ENetBuffer buffer;
    buffer.data = (void*)data;
    buffer.dataLength = size;
    enet_socket_send(socket, &address, &buffer, 1);
}
static void SendFromHost(void* user, const RelayAddress* to, const uint8_t* data, size_t size)
{
    SendFrom(((ENetHost*)user)->socket, to, data, size);
}

static std::string CodeText(const uint8_t* code)
{
    char text[RELAY_CODE_TEXT_SIZE];
    relay_code_write(code, text);
    return text;
}

bool NetRooms_ReadCode(const std::string& text, std::string& code)
{
    uint8_t letters[RELAY_CODE_SIZE];
    if (!relay_code_read(text.c_str(), letters))
        return false;
    code = CodeText(letters);
    return true;
}

// ---------- What travels in the list ----------
// Format 1: format, episode, flags, level, players, max, spectators, ping (2), and 3 texts (length + letters)
static const uint8_t INFO_FORMAT = 1;
static const size_t INFO_NUMBERS = 9;

static void PutText(std::vector<uint8_t>& out, const std::string& text, size_t most)
{
    const size_t size = text.size() < most ? text.size() : most;
    out.push_back((uint8_t)size);
    out.insert(out.end(), text.begin(), text.begin() + size);
}

size_t NetRooms_WriteInfo(const NetRoomInfo& info, uint8_t* out, size_t size)
{
    std::vector<uint8_t> bytes;
    const int ping = info.pingToServer < 0 ? 0 : (info.pingToServer > 9999 ? 9999 : info.pingToServer);
    bytes.push_back(INFO_FORMAT);
    bytes.push_back((uint8_t)info.episode);
    bytes.push_back((uint8_t)((info.deathmatch ? 1 : 0) | (info.teams ? 2 : 0) |
                              (info.dedicated ? 4 : 0) | (info.playing ? 8 : 0)));
    bytes.push_back((uint8_t)info.level);
    bytes.push_back((uint8_t)info.players);
    bytes.push_back((uint8_t)info.maxPlayers);
    bytes.push_back((uint8_t)info.spectators);
    bytes.push_back((uint8_t)(ping & 255));
    bytes.push_back((uint8_t)(ping >> 8));
    PutText(bytes, info.name, 32);
    PutText(bytes, info.folder, 40);
    PutText(bytes, info.version, 12);
    if (bytes.size() > size)
        return 0;
    memcpy(out, bytes.data(), bytes.size());
    return bytes.size();
}

// A stranger wrote this: check every size, and keep only normal letters
static bool TakeText(const uint8_t* data, size_t size, size_t& pos, std::string& text)
{
    if (pos >= size || data[pos] > size - pos - 1)
        return false;
    const size_t length = data[pos++];
    text.clear();
    for (size_t i = 0; i < length; i++)
    {
        const char c = (char)data[pos + i];
        text.push_back((c >= 32 && c < 127) ? c : '?');
    }
    pos += length;
    return true;
}

bool NetRooms_ReadInfo(const uint8_t* data, size_t size, NetRoomInfo& info)
{
    if (size < INFO_NUMBERS || data[0] != INFO_FORMAT || data[1] > 9)
        return false;
    info.episode = data[1];
    info.deathmatch = (data[2] & 1) != 0;
    info.teams = (data[2] & 2) != 0;
    info.dedicated = (data[2] & 4) != 0;
    info.playing = (data[2] & 8) != 0;
    info.level = data[3];
    info.players = data[4];
    info.maxPlayers = data[5];
    info.spectators = data[6];
    info.pingToServer = data[7] | (data[8] << 8);
    size_t pos = INFO_NUMBERS;
    return TakeText(data, size, pos, info.name) && TakeText(data, size, pos, info.folder) &&
           TakeText(data, size, pos, info.version) && !info.name.empty();
}

// ---------- Host ----------
static ENetHost* gHost = nullptr;
static int gHostConnection = NET_CONN_IP;
static uint16_t gHostVersion = 0;
static uint8_t gHostFlags = 0;
static RelayHost gRoom;
static RelayPublic gPublic;
static LookupPtr gHostLook;
static uint64_t gHostLookAt = 0;     // When the last search of the server started
static std::string gKeyFile;
static RelayRoomKey gSavedKey;
static NetPortOpener gPort;
static int gHostPing = 0;            // From here to the server of the rooms

// ---------- Player ----------
static ENetHost* gJoinHost = nullptr;
static RelayJoin gJoin;
static LookupPtr gJoinLook;
static std::string gJoinCode;
static uint16_t gJoinVersion = 0;
static uint8_t gJoinFlags = 0;

// ENet asks here with every packet that arrives, before reading it. 1 = it was ours
static int ENET_CALLBACK Intercept(ENetHost* host, ENetEvent*)
{
    const uint8_t* data = host->receivedData;
    const size_t size = host->receivedDataLength;
    const RelayAddress from = ToRelay(host->receivedAddress);
    const bool ours = relay_is_message(data, size) != 0;
    if (host == gHost)
    {
        if (!ours)
            relay_host_heard(&gRoom, &from);
        else if (gRoom.open)
        {
            const uint64_t now = Now();
            const bool waiting = !gRoom.known && gRoom.unanswered == 1;  // One question, so one answer
            relay_host_receive(&gRoom, &from, data, size, now);
            if (waiting && gRoom.known)
                gHostPing = (int)(now - gRoom.asked_at);
            relay_public_receive(&gPublic, &gRoom, &from, data, size);
        }
    }
    else if (host == gJoinHost)
    {
        if (!ours)
            relay_join_heard(&gJoin, &from);
        else
            relay_join_receive(&gJoin, &from, data, size, Now());
    }
    return ours ? 1 : 0;
}

static uint8_t FlagsOf(int connection)
{
    if (connection == NET_CONN_RELAY)
        return RELAY_FLAG_RELAY;
    if (connection == NET_CONN_AUTO)
        return RELAY_FLAG_DIRECT | RELAY_FLAG_RELAY;
    return RELAY_FLAG_DIRECT;
}

void NetRooms_OpenHost(ENetHost* host, int connection, uint16_t netVersion, const std::string& keyFile)
{
    NetRooms_CloseHost(false);
    if (host == nullptr || connection == NET_CONN_IP)
        return;
    gHost = host;
    gHost->intercept = Intercept;
    gHostConnection = connection;
    gHostVersion = netVersion;
    gHostFlags = FlagsOf(connection);
    gKeyFile = keyFile;
    memset(&gSavedKey, 0, sizeof(gSavedKey));
    if (!gKeyFile.empty())
        relay_room_key_read(gKeyFile.c_str(), &gSavedKey);
    memset(&gRoom, 0, sizeof(gRoom));
    memset(&gPublic, 0, sizeof(gPublic));
    gHostPing = 0;
    gHostLook = StartLookup();
    gHostLookAt = Now();
    if (connection == NET_CONN_AUTO || connection == NET_CONN_UPNP)
        gPort.open(host->address.port);
}

void NetRooms_CloseHost(bool comesBack)
{
    if (gHost == nullptr)
        return;
    if (comesBack && !gKeyFile.empty())
        relay_host_pause(&gRoom, Now());
    else
        relay_host_close(&gRoom);
    gHost->intercept = nullptr;
    gHost = nullptr;
    gHostLook.reset();
    gHostConnection = NET_CONN_IP;
    gPort.close();
}

bool NetRooms_IsHostOpen()
{
    return gHost != nullptr;
}

int NetRooms_GetHostConnection()
{
    return gHostConnection;
}

void NetRooms_UpdateHost()
{
    if (gHost == nullptr)
        return;
    const uint64_t now = Now();
    if (gHostLook)
    {
        if (gHostLook->state == 1)
        {
            const RelayAddress master = ToRelay(gHostLook->address);
            gHostLook.reset();
            relay_host_open(&gRoom, SendFromHost, gHost, &master, RELAY_GAME_NETGENIUS, gHostVersion, gHostFlags);
            if (gSavedKey.code[0] != 0)
                relay_host_resume(&gRoom, &gSavedKey);
        }
        else if (gHostLook->state == 2 && now - gHostLookAt > 15000)
        {
            gHostLook = StartLookup();  // Without internet for a moment: try again
            gHostLookAt = now;
        }
    }
    if (!gRoom.open)
        return;
    relay_host_update(&gRoom, now);
    relay_public_update(&gPublic, &gRoom, now);
    if (!gKeyFile.empty() && relay_host_listed(&gRoom) &&
        memcmp(gRoom.code, gSavedKey.code, sizeof(gSavedKey.code)) != 0 && relay_host_save(&gRoom, &gSavedKey))
        relay_room_key_write(gKeyFile.c_str(), &gSavedKey);
}

void NetRooms_SetPublic(bool isPublic, const NetRoomInfo& info)
{
    if (gHost == nullptr)
        return;
    uint8_t bytes[RELAY_INFO_MAX];
    NetRoomInfo copy = info;
    copy.pingToServer = (gHostPing + 5) / 10 * 10;  // Small changes are not news
    relay_public_set(&gPublic, bytes, isPublic ? NetRooms_WriteInfo(copy, bytes, sizeof(bytes)) : 0);
}

bool NetRooms_IsListed()
{
    return gHost != nullptr && relay_public_listed(&gPublic) != 0;
}

std::string NetRooms_GetCode()
{
    return (gHost != nullptr && relay_host_listed(&gRoom)) ? CodeText(gRoom.code) : std::string();
}

std::string NetRooms_TakeNews()
{
    return gPort.take_news();
}

bool NetRooms_RealAddress(const ENetAddress& seen, ENetAddress& real)
{
    if (gHost == nullptr)
        return false;
    const RelayAddress address = ToRelay(seen);
    const RelayGuest* guest = relay_host_guest(&gRoom, &address);
    if (guest == nullptr)
        return false;
    memcpy(&real.host, guest->player, sizeof(guest->player));
    real.port = 0;
    return true;
}

bool NetRooms_IsRelayAddress(const ENetAddress& seen)
{
    if (gHost == nullptr || !gRoom.open)
        return false;
    const RelayAddress address = ToRelay(seen);
    if (relay_host_guest(&gRoom, &address) != nullptr)
        return true;
    return memcmp(address.ip, gRoom.master.ip, sizeof(address.ip)) == 0 && address.port >= RELAY_FIRST_PORT &&
           address.port < RELAY_FIRST_PORT + RELAY_PORT_COUNT;
}

void NetRooms_Release(const ENetAddress& seen)
{
    if (gHost == nullptr || !gRoom.open)
        return;
    const RelayAddress address = ToRelay(seen);
    relay_host_release(&gRoom, &address, Now());
}

bool NetRooms_TakeLost(ENetAddress& seen)
{
    RelayAddress lost;
    if (gHost == nullptr || !gRoom.open || !relay_host_take_lost(&gRoom, &lost, Now()))
        return false;
    seen = ToENet(lost);
    return true;
}

// ---------- Player ----------
void NetRooms_OpenJoin(ENetHost* host, const std::string& code, int connection, uint16_t netVersion)
{
    NetRooms_LeaveJoin();
    if (code != gJoinCode || FlagsOf(connection) != gJoinFlags)
        memset(&gJoin, 0, sizeof(gJoin));  // Another room: nothing to remember
    gJoinHost = host;
    gJoinHost->intercept = Intercept;
    gJoinCode = code;
    gJoinFlags = FlagsOf(connection);
    gJoinVersion = netVersion;
    gJoin.state = RELAY_JOIN_ASKING;
    gJoinLook = StartLookup();
}

NetJoinState NetRooms_UpdateJoin(ENetAddress& address)
{
    if (gJoinHost == nullptr)
        return NET_JOIN_NONE;
    if (gJoinLook)
    {
        if (gJoinLook->state == 0)
            return NET_JOIN_ASKING;
        if (gJoinLook->state == 2)
        {
            gJoinLook.reset();
            gJoin.state = RELAY_JOIN_FAILED;
            gJoin.reason = 0;
            return NET_JOIN_FAILED;
        }
        const RelayAddress master = ToRelay(gJoinLook->address);
        gJoinLook.reset();
        uint8_t letters[RELAY_CODE_SIZE];
        bool ok = true;
        if (gJoin.attempt != 0)
        {
            gJoin.master = master;
            gJoin.user = gJoinHost;  // The old connection is gone
            relay_join_again(&gJoin);
        }
        else
            ok = relay_code_read(gJoinCode.c_str(), letters) &&
                 relay_join_open(&gJoin, SendFromHost, gJoinHost, &master, letters, RELAY_GAME_NETGENIUS,
                                 gJoinVersion, gJoinFlags);
        if (!ok)
        {
            gJoin.state = RELAY_JOIN_FAILED;
            gJoin.reason = RELAY_REASON_UNKNOWN_ROOM;
        }
    }
    relay_join_update(&gJoin, Now());
    switch (gJoin.state)
    {
        case RELAY_JOIN_ASKING:       return NET_JOIN_ASKING;
        case RELAY_JOIN_HOST_LOADING: return NET_JOIN_LOADING;
        case RELAY_JOIN_HOST_SILENT:  return NET_JOIN_SILENT;
        case RELAY_JOIN_DIRECT:       address = ToENet(gJoin.direct); return NET_JOIN_DIRECT;
        case RELAY_JOIN_OPENING:      return NET_JOIN_OPENING;
        case RELAY_JOIN_READY:        address = ToENet(gJoin.link.address); return NET_JOIN_RELAY;
        case RELAY_JOIN_LOST:         return NET_JOIN_LOST;
        case RELAY_JOIN_FAILED:       return NET_JOIN_FAILED;
        default:                      return NET_JOIN_NONE;
    }
}

bool NetRooms_JoinHostLoading()
{
    return gJoin.host_loading != 0;
}

bool NetRooms_JoinUseRelay()
{
    return gJoin.state == RELAY_JOIN_DIRECT && relay_join_use_relay(&gJoin) != 0;
}

bool NetRooms_JoinRoomUnknown()
{
    return gJoin.state == RELAY_JOIN_FAILED && gJoin.reason == RELAY_REASON_UNKNOWN_ROOM;
}

std::string NetRooms_GetJoinError(uint16_t& hostVersion)
{
    hostVersion = 0;
    switch (gJoin.reason)
    {
        case RELAY_REASON_FULL:         return "THE RELAY IS FULL";
        case RELAY_REASON_UNKNOWN_ROOM: return "THAT ROOM DOES NOT EXIST";
        case RELAY_REASON_NOT_ALLOWED:
            return (gJoinFlags & RELAY_FLAG_DIRECT) ? "THE ROOM ONLY ACCEPTS RELAY" : "THE ROOM ONLY ACCEPTS DIRECT";
        case RELAY_REASON_VERSION:
            hostVersion = gJoin.host_version;
            return "DIFFERENT VERSION";
        case RELAY_REASON_TOO_MANY:     return "TOO MANY TRIES: WAIT 10 MINUTES";
        default:                        return "THE ROOM SERVER DOES NOT ANSWER";
    }
}

void NetRooms_LeaveJoin()
{
    if (gJoinHost == nullptr)
        return;
    relay_join_leave(&gJoin);
    gJoinHost->intercept = nullptr;
    gJoinHost = nullptr;
    gJoinLook.reset();
}

void NetRooms_ForgetJoin()
{
    NetRooms_LeaveJoin();
    memset(&gJoin, 0, sizeof(gJoin));
    gJoinCode.clear();
}

// ---------- Public list ----------
// It has its own socket, because nobody is connected yet
static ENetSocket gListSocket = ENET_SOCKET_NULL;
static LookupPtr gListLook;
static RelayListQuery gQuery;
static bool gListFailed = false;
static std::vector<NetRoomRow> gRows;
static int gListSerial = 0;
static uint64_t gListAt = 0;  // When the last answer was complete

static void SendFromList(void*, const RelayAddress* to, const uint8_t* data, size_t size)
{
    SendFrom(gListSocket, to, data, size);
}

void NetRooms_StartList()
{
    if (gListSocket == ENET_SOCKET_NULL)
        NetRooms_OpenList();
}

void NetRooms_OpenList()
{
    gListFailed = false;
    if (gListSocket == ENET_SOCKET_NULL)
    {
        ENetAddress any;
        any.host = ENET_HOST_ANY;
        any.port = 0;
        gListSocket = enet_socket_create(ENET_SOCKET_TYPE_DATAGRAM);
        if (gListSocket == ENET_SOCKET_NULL || enet_socket_bind(gListSocket, &any) != 0)
        {
            NetRooms_CloseList();
            gListFailed = true;
            return;
        }
        enet_socket_set_option(gListSocket, ENET_SOCKOPT_NONBLOCK, 1);
        memset(&gQuery, 0, sizeof(gQuery));
        gListLook = StartLookup();
    }
    else if (gQuery.state == RELAY_LIST_CLOSED)
    {
        if (!gListLook)
            gListLook = StartLookup();
    }
    else if (gQuery.state != RELAY_LIST_ASKING)
        relay_list_again(&gQuery);
}

void NetRooms_CloseList()
{
    if (gListSocket != ENET_SOCKET_NULL)
        enet_socket_destroy(gListSocket);
    gListSocket = ENET_SOCKET_NULL;
    gListLook.reset();
    gQuery.state = RELAY_LIST_CLOSED;
    gRows.clear();
    gListSerial++;
}

static void ReadRows()
{
    gRows.clear();
    for (uint32_t i = 0; i < gQuery.count; i++)
    {
        const RelayListRoom& room = gQuery.rooms[i];
        NetRoomRow row;
        if (!NetRooms_ReadInfo(room.info, room.size, row.info))
            continue;
        row.code = CodeText(room.code);
        row.netVersion = room.version;
        row.relay = (room.flags & RELAY_FLAG_RELAY) != 0;
        row.direct = (room.flags & RELAY_FLAG_DIRECT) != 0;
        row.loading = room.state == RELAY_HOST_LOADING;
        row.ping = ((int)gQuery.trip + row.info.pingToServer + 5) / 10 * 10;  // An estimate: no need for more detail
        gRows.push_back(row);
    }
    gListSerial++;
}

void NetRooms_UpdateList()
{
    if (gListSocket == ENET_SOCKET_NULL)
        return;
    const uint64_t now = Now();
    if (gListLook && gListLook->state != 0)
    {
        if (gListLook->state == 1)
        {
            const RelayAddress master = ToRelay(gListLook->address);
            relay_list_open(&gQuery, SendFromList, nullptr, &master, RELAY_GAME_NETGENIUS);
        }
        else
            gListFailed = true;
        gListLook.reset();
    }
    const uint8_t before = gQuery.state;
    for (int i = 0; i < 64; i++)
    {
        uint8_t data[RELAY_PACKET_MAX];
        ENetAddress from;
        ENetBuffer buffer;
        buffer.data = data;
        buffer.dataLength = sizeof(data);
        const int size = enet_socket_receive(gListSocket, &from, &buffer, 1);
        if (size == 0)
            break;
        if (size < 0)
            continue;  // For example, a port that does not exist answered
        const RelayAddress address = ToRelay(from);
        relay_list_receive(&gQuery, &address, data, (size_t)size, now);
    }
    relay_list_update(&gQuery, now);
    if (before == RELAY_LIST_ASKING && gQuery.state != RELAY_LIST_ASKING)
    {
        gListAt = now;
        if (gQuery.state == RELAY_LIST_DONE)
            ReadRows();
    }
    if ((gQuery.state == RELAY_LIST_DONE || gQuery.state == RELAY_LIST_SILENT) && now - gListAt > 10000)
        relay_list_again(&gQuery);  // Every 10 seconds by itself
}

std::string NetRooms_ListText()
{
    if (gListFailed || gQuery.state == RELAY_LIST_SILENT)
        return "The list of rooms is not available now. You can still enter with a code.";
    if (gQuery.state == RELAY_LIST_DONE || !gRows.empty())
    {
        if (gRows.empty())
            return "There are no public rooms now.";
        return std::to_string(gRows.size()) + (gRows.size() == 1 ? " public room" : " public rooms");
    }
    return "Looking for rooms...";
}

int NetRooms_ListSerial()
{
    return gListSerial;
}

const std::vector<NetRoomRow>& NetRooms_GetList()
{
    return gRows;
}
