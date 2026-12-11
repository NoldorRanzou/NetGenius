// NetTest.cpp - Network tests with ENet (Commander Genius Online)
#include <enet/enet.h>
#include <SDL.h>
#include <base/GsLogging.h>
#include <string>
#include <cstring>
#include <cstdint>
#include <base/CInput.h>

static ENetHost* gServer = nullptr;  // Server host (empty = none yet)
static ENetHost* gClient = nullptr;  // Our side as a player
static ENetPeer* gPeer   = nullptr;  // Connection to the server
static uint16_t gLastInput = 0xFFFF;  // Last keys sent (0xFFFF = none yet)
static uint16_t gRemoteInput[8] = {0};  // Keys of each remote player (slot 1-7)
static int gNextSlot = 1;               // Next free slot for a new player
static int32_t gNetPosX[8] = {0};  // Positions received from the server
static int32_t gNetPosY[8] = {0};
static int gNetPosCount = 0;       // How many players the server sent
static int gNetLevel = -1;  // Level the server is playing (-1 = unknown)

// Starts ENet. Returns true on success.
bool NetTest_Init()
{
    if (enet_initialize() != 0)
    {
        gLogging.textOut(FONTCOLORS::RED, "[NET] Error: could not initialize ENet\n");
        return false;
    }
    gLogging.textOut(FONTCOLORS::GREEN, "[NET] ENet initialized\n");
    return true;
}

// Shuts down ENet when the game closes.
void NetTest_Shutdown()
{
    enet_deinitialize();
    gLogging.textOut(FONTCOLORS::GREEN, "[NET] ENet shut down\n");
}

// Creates the server on port 7777, for up to 8 players.
bool NetTest_StartServer()
{
    ENetAddress address;
    address.host = ENET_HOST_ANY;  // Accept connections from any PC
    address.port = 7777;           // The "door" players come in through

    gServer = enet_host_create(&address, 8, 2, 0, 0);
    if (gServer == nullptr)
    {
        gLogging.textOut(FONTCOLORS::RED, "[NET] Could not create server\n");
        return false;
    }
    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Server created on port 7777\n");
    return true;
}

// Closes the server if it exists.
void NetTest_StopServer()
{
    if (gServer != nullptr)
    {
        enet_host_destroy(gServer);
        gServer = nullptr;
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Server closed\n");
    }
}

// Tries to connect to a server (ip example: "127.0.0.1")
bool NetTest_Connect(const char* ip)
{
    gClient = enet_host_create(nullptr, 1, 2, 0, 0);
    if (gClient == nullptr)
    {
        gLogging.textOut(FONTCOLORS::RED, "[NET] Could not create client\n");
        return false;
    }

    ENetAddress address;
    enet_address_set_host(&address, ip);
    address.port = 7777;

    gPeer = enet_host_connect(gClient, &address, 2, 0);
    if (gPeer == nullptr)
    {
        gLogging.textOut(FONTCOLORS::RED, "[NET] Could not start connection\n");
        return false;
    }
    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Calling server...\n");
    return true;
}

// Closes the client if it exists.
void NetTest_StopClient()
{
    if (gClient != nullptr)
    {
        enet_host_destroy(gClient);
        gClient = nullptr;
        gPeer = nullptr;
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Client closed\n");
    }
}

// Checks one host's "mailbox" for network events. Never blocks.
static void NetTest_ServiceHost(ENetHost* host, const char* who)
{
    if (host == nullptr)
        return;

    ENetEvent event;
    while (enet_host_service(host, &event, 0) > 0)
    {
        switch (event.type)
        {
        case ENET_EVENT_TYPE_CONNECT:
            gLogging.textOut(FONTCOLORS::GREEN,
                std::string("[NET] ") + who + ": connection established!\n");
            if (host == gServer)  // Only the server greets new players
            {
                // Give this player a slot and remember it on its connection
                event.peer->data = (void*)(intptr_t)gNextSlot;
                gNextSlot++;
                const char* text = "Welcome!";
                ENetPacket* packet = enet_packet_create(text, strlen(text) + 1,
                                                        ENET_PACKET_FLAG_RELIABLE);
                enet_peer_send(event.peer, 0, packet);
            }
            break;

        case ENET_EVENT_TYPE_RECEIVE:
            if (event.channelID == 1 && event.packet->dataLength == sizeof(uint16_t))
            {
                uint16_t bits = 0;
                memcpy(&bits, event.packet->data, sizeof(bits));
                int slot = (int)(intptr_t)event.peer->data;
                if (slot >= 1 && slot < 8)
                {
                    gRemoteInput[slot] = bits;  // Store in this player's slot

                    // Press/release each key virtually for that player
                    const int cmds[8] = { IC_LEFT, IC_RIGHT, IC_UP, IC_DOWN,
                                          IC_JUMP, IC_POGO, IC_FIRE, IC_RUN };
                    for (int i = 0; i < 8; i++)
                        gInput.setRemoteCommand(slot, cmds[i], (bits & (1 << i)) != 0);
                }
                gLogging.textOut(FONTCOLORS::GREEN,
                    std::string("[NET] ") + who + ": input bits = "
                    + std::to_string(bits) + "\n");
            }
            else if (event.packet->dataLength >= 3 && event.packet->data[0] == 'P')
            {
                // Positions packet: 'P', level, count, then (x, y) for each player
                int count = event.packet->data[2];
                if (count > 8) count = 8;
                if (event.packet->dataLength >= (size_t)(3 + count * 8))
                {
                    gNetLevel = event.packet->data[1];
                    for (int i = 0; i < count; i++)
                    {
                        memcpy(&gNetPosX[i], event.packet->data + 3 + i * 8, 4);
                        memcpy(&gNetPosY[i], event.packet->data + 7 + i * 8, 4);
                    }
                    gNetPosCount = count;
                }
            }
            else
            {
                gLogging.textOut(FONTCOLORS::GREEN,
                    std::string("[NET] ") + who + ": message received: "
                    + (const char*)event.packet->data + "\n");
            }
            enet_packet_destroy(event.packet);  // Free the message memory
            break;

        case ENET_EVENT_TYPE_DISCONNECT:
            gLogging.textOut(FONTCOLORS::GREEN,
                std::string("[NET] ") + who + ": disconnected\n");
                if (host == gServer)
            {
                int slot = (int)(intptr_t)event.peer->data;
                if (slot >= 1 && slot < 8)
                {
                    gRemoteInput[slot] = 0;
                    for (int c = 0; c < MAX_COMMANDS; c++)
                        gInput.setRemoteCommand(slot, c, false);
                }
            }
            break;

        default:
            break;
        }
    }
}

// Client: packs player 1's keys into bits and sends them if they changed.
static void NetTest_SendInput()
{
    if (gPeer == nullptr || gPeer->state != ENET_PEER_STATE_CONNECTED)
        return;

    const int cmds[8] = { IC_LEFT, IC_RIGHT, IC_UP, IC_DOWN,
                          IC_JUMP, IC_POGO, IC_FIRE, IC_RUN };
    uint16_t bits = 0;
    for (int i = 0; i < 8; i++)
    {
        if (gInput.getRawKeyCommand(0, cmds[i]))
            bits |= (1 << i);  // Turn on the "light" for this key
    }

    if (bits == gLastInput)
        return;  // Nothing changed, send nothing
    gLastInput = bits;

    ENetPacket* packet = enet_packet_create(&bits, sizeof(bits),
                                            ENET_PACKET_FLAG_RELIABLE);
    enet_peer_send(gPeer, 1, packet);  // Channel 1 = input
}

// Call this every frame: checks both server and client.
void NetTest_Update()
{
    NetTest_ServiceHost(gServer, "Server");
    NetTest_ServiceHost(gClient, "Client");
    NetTest_SendInput();
}

// Returns true if remote player "slot" is holding key number "bit" (0-7).
bool NetTest_GetRemoteKey(int slot, int bit)
{
    if (slot < 1 || slot >= 8)
        return false;
    return (gRemoteInput[slot] & (1 << bit)) != 0;
}

// Server: sends the level and all player positions to every client.
void NetTest_SendPositions(int level, const int* xs, const int* ys, int count)
{
    if (gServer == nullptr || gServer->connectedPeers == 0)
        return;  // Not a server, or nobody connected
    if (count > 8) count = 8;

    uint8_t buf[3 + 8 * 8];
    buf[0] = 'P';
    buf[1] = (uint8_t)level;
    buf[2] = (uint8_t)count;
    for (int i = 0; i < count; i++)
    {
        int32_t x = xs[i], y = ys[i];
        memcpy(buf + 3 + i * 8, &x, 4);
        memcpy(buf + 7 + i * 8, &y, 4);
    }
    ENetPacket* packet = enet_packet_create(buf, 3 + count * 8, 0);
    enet_host_broadcast(gServer, 0, packet);
}

// Client: gets player i's position, only if we are on the server's level.
bool NetTest_GetPosition(int myLevel, int i, int& x, int& y)
{
    if (gClient == nullptr || myLevel != gNetLevel || i < 0 || i >= gNetPosCount)
        return false;
    x = gNetPosX[i];
    y = gNetPosY[i];
    return true;
}

// Client: tells which level the server is on (-1 if unknown).
int NetTest_GetServerLevel()
{
    return (gClient != nullptr) ? gNetLevel : -1;
}