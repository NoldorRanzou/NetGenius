// NetTest.cpp - Network tests with ENet (Commander Genius Online)
#include <enet/enet.h>
#include <SDL.h>
#include <base/GsLogging.h>
#include <string>
#include <cstring>
#include <cstdint>
#include <fstream>  // Paso 113a: to write server_log.txt
#include <ctime>    // Paso 113a: date and time
#include <cstdio>   // Paso 119a: printf for the console
#include <cctype>   // Paso 119c: toupper (capital letters)
#include <cstdlib>  // Paso 119d: atoi (text to number)
#include <sstream>  // Paso 114a: read a list of numbers
#include <algorithm>  // Paso 115a: std::find
#include <filesystem>  // Paso 402a: create the downloads folder
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX    // Paso 119a: keeps std::min working
#endif
#include <windows.h>  // Paso 119a: AllocConsole (text window for the dedicated server)
#endif
#include <base/CInput.h>
#include <widgets/GsMenuController.h>   // Paso K4-54c: to know if a menu is open
#include <fileio/KeenFiles.h>
#include "NetCrc.h"
#include "NetPace.h"   // Paso DL1: how fast files are sent
#include "NetRooms.h"  // Paso SALA1: rooms with a code, public list, UPnP and relay
#include "engine/core/CBehaviorEngine.h"
#include "../version.h"
#include "engine/updatecheck.h"     // Paso UPD5
#include "engine/updateinstall.h"   // Paso UPD5
#include <fstream>
#include <vector>
#include <base/interface/FindFile.h>
#include "fileio/ResourceMgmt.h"
#include <base/audio/Audio.h>  // Paso 509a: SOUND ON/OFF in the dedicated console
#include <base/audio/music/CMusic.h>  // Paso K4-70a: the music comes back with SOUND ON

static ENetHost* gServer = nullptr;  // Server host (empty = none yet)
static ENetHost* gClient = nullptr;  // Our side as a player
static ENetPeer* gPeer   = nullptr;  // Connection to the server
static uint16_t gRemoteInput[8] = {0};  // Keys of each remote player (slot 1-7)
static int gNextSlot = 1;               // Next free slot for a new player
static bool gSlotUsed[8] = { true };    // Which players are connected (0 = host, always)
static const int NET_SPECTATOR_SLOT = 255;  // Paso 171: numero especial = espectador (sin lugar, sin Keen)
static const int NET_NO_SLOT = 254;  // Paso 111b: rejected connection (no slot, not player 1)
static int32_t gNetPosX[8] = {0};  // Positions received from the server
static int32_t gNetPosY[8] = {0};
static int gNetPosCount = 0;       // How many players the server sent
static Uint32 gNetPosTime = 0;      // Paso K4-68d: when the last positions arrived
static Uint32 gLastServerMsg = 0;   // Paso K4-68e: when the last message of any kind arrived from the server
static int gNetLevel = -1;  // Level the server is playing (-1 = unknown)
static int16_t gNetSprite[8] = {0};  // Sprite (drawing) of each player
static int8_t  gNetDir[8]    = {0};  // Looking direction of each player
static uint8_t gNetFlags[8]  = {0};  // Paso 159: 1 = dying, 2 = invisible (blink)
static const int NET_STRIDE  = 17;   // Bytes per player: x(4) y(4) sprite(2) dir(1) flags(1) + Paso K4-75b: platform(1) offset x(2) y(2)
// Paso K4-75b: moving platforms: which platform a Keen rides (-1 = none) and where he stands on it
struct NetRide
{
    int8_t plat = -1;
    int16_t offX = 0, offY = 0;
};
static NetRide gMyRide;       // Client: our own Keen
static NetRide gCliRide[8];   // Server: what each client says
static NetRide gOutRide[8];   // Server: what we send to everybody
static NetRide gNetRide[8];   // Client: what the server says
static void Ride_Write(uint8_t* p, const NetRide& r)
{
    memcpy(p + 0, &r.plat, 1);
    memcpy(p + 1, &r.offX, 2);
    memcpy(p + 3, &r.offY, 2);
}
static void Ride_Read(const uint8_t* p, NetRide& r)
{
    memcpy(&r.plat, p + 0, 1);
    memcpy(&r.offX, p + 1, 2);
    memcpy(&r.offY, p + 3, 2);
}
static const int NET_MAX_RAYS = 32;     // Max shots sent per message
static int32_t gRayX[NET_MAX_RAYS] = {0};  // Shots received from the server
static int32_t gRayY[NET_MAX_RAYS] = {0};
static int16_t gRaySprite[NET_MAX_RAYS] = {0};
static int8_t  gRayOwner[NET_MAX_RAYS] = {0};  // Paso 160: player who fired it (-1 = not a player)
static int gRayCount = 0;
static int gRayLevel = -1;
static const int NET_MAX_ENEMIES = 128;  // Max enemies sent per message
static int32_t gEnemyX[NET_MAX_ENEMIES] = {0};
static int32_t gEnemyY[NET_MAX_ENEMIES] = {0};
static int16_t gEnemySprite[NET_MAX_ENEMIES] = {0};
static uint8_t gEnemyFlags[NET_MAX_ENEMIES] = {0};  // bit 0 = exists, bit 1 = dead
static int gEnemyCount = 0;
static int gEnemyLevel = -1;

// Paso K5-5: Client: sounds of the level (monsters, turrets, shots of others) that the server told us about
struct WorldSound { int level, snd, owner, x, y; Uint32 time; };
static std::vector<WorldSound> gWorldSounds;
static uint8_t gInvBuf[8 * 256] = {0};  // Inventories received from the server
static int gInvSize = 0;                // Size of one inventory
static int gInvCount = 0;               // How many players
// Paso K4-22: tiles changed in the level (items taken, doors, bridges), received from the server
static const int NET_MAX_TILES = 400;
static uint8_t gTileBuf[NET_MAX_TILES * 7] = {0};  // per tile: x(2), y(2), plane(1), tile(2)
static int gTileCount = 0;
static int gTileLevel = -1;
static int gTileSerial = 0;   // grows each time a new list arrives
// Paso K4-27g: Server: gems that clients placed in a holder, waiting to be done by the server
static int gGemSlot[16] = {0};
static int gGemX[16] = {0};
static int gGemY[16] = {0};
static int gGemCount = 0;
// Paso K4-28b: Server: players who joined in the middle of a level and moved next to a friend
static int gJoinSlot[8] = {0};
static int gJoinFriend[8] = {0};
static int gJoinCount = 0;
static int gMySlot = -1;  // Client: my player number (-1 = unknown)
// Game settings received from the server ('G' packet). -1 = not received yet
static int gGameDeathmatch = -1;
static int gGameFragLimit  = 0;
static int gGameTimeLimit  = 0;
static int gGamePlayers    = 0;
static int gGameLevel      = 0;
static int gGameDifficulty = -1;  // Step 98: host's difficulty (-1 = unknown)
static bool gServerRun = false;        // Paso RUN1: Client: the server lets us run
static int gServerFriendlyFire = -1;  // Paso FF1: Client: the server's Friendly Fire option (-1 = unknown)
static uint8_t gActiveMask = 0xFF; // Client: connected players from the server (1 bit each)
static Uint32 gConnectStart = 0;   // When the client started calling the server
static bool gWasConnected = false; // True once the server answered
bool gNetBlockInput = false;       // Client: true while joining (send no keys)
static bool gNetMsgBoxOpen = false;  // Paso K4-44k: a message box is on screen (God on/off, etc.)
void NetTest_SetMessageBoxOpen(bool open) { gNetMsgBoxOpen = open; }
bool gWaitNextLevel = false;       // Paso 116g: CO-OP: joined during a level, only watching until the next one
bool gOutOfLives = false;          // Paso 116o: Deathmatch with lives: no lives left, watching until the next round
static std::string gServerIp;      // IP the client is calling (for the screen)
static std::string gNetNames[8];   // Name of each player (empty = unknown)
int gMyTeam = 0;                // Paso 142: my team (0 = RED, 1 = BLUE). The menu will change it.
static int gNetTeams[8] = {0};  // Paso 142: team of each player (server)
int NetTest_GetPlayerTeam(int slot);  // Paso 305: lives at the end of this file
static int gServerMaxPlayers = 8;  // Server: max players allowed (4 CO-OP, 8 DM)
static int gServerKeens = 8;  // Paso 184b: how many Keens exist in the current map
static Uint32 gServerKeensTime = 0;  // Paso 185c: when we last knew it (0 = no game running)
static int gServerMaxSpectators = 4;  // Paso 173b: max spectators (they do not use player slots)
static bool gAutoUpdate = true;       // Paso UPD5: dedicated: install the new versions by itself (AUTOUPDATE in the console)
static bool gVotesOn = true;          // Paso K4-75c: false = nobody can vote ("votes 0" in server.cfg, VOTES OFF in the console)
static bool gSpecChatPublic = true;   // Paso 197: false = players do not read spectators ("-specchat 0")

// Paso 187: "-maxspec 2" = how many spectators may watch (0 to 4, 0 = none)
void NetTest_SetMaxSpectators(int n)
{
    if (n < 0) n = 0;
    if (n > 4) n = 4;  // 12 connection seats: 8 players + 4 spectators
    gServerMaxSpectators = n;
    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Max spectators: " + std::to_string(n) + "\n");
}

// Paso 197: "-specchat 0" = spectators only talk among themselves
void NetTest_SetSpecChat(int on)
{
    gSpecChatPublic = (on != 0);
    if (!gSpecChatPublic)
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Spectator chat: spectators only\n");
}

// Paso 111a: true = dedicated server (no player of its own, slots 0-7 for clients)
static bool gDedicated = false;

// Paso 111a: "-dedicated" turns this on (before starting the server)
void NetTest_SetDedicated(bool on)
{
    gDedicated = on;
}

// Paso 111a: other files can ask if this is a dedicated server
bool NetTest_IsDedicated()
{
    return gDedicated;
}

// Paso 111c: first slot a client may get (0 if dedicated, 1 if the host plays)
static int NetTest_FirstClientSlot()
{
    return gDedicated ? 0 : 1;
}

// Paso OPT1: Client: is this key of ours held? With Two Button Fire on, jump + pogo together is "fire"
static bool Opt_MyKey(int command)
{
    const bool held = gInput.getRawKeyCommand(0, command);
    if (!gInput.getTwoButtonFiring(0) ||
        (command != IC_JUMP && command != IC_POGO && command != IC_FIRE))
        return held;

    static bool sShot = false;   // he fired: no jump and no pogo until he releases both buttons
    const bool jump = gInput.getRawKeyCommand(0, IC_JUMP);
    const bool pogo = gInput.getRawKeyCommand(0, IC_POGO);
    if (jump && pogo)
        sShot = true;
    else if (!jump && !pogo)
        sShot = false;
    if (command == IC_FIRE)
        return held || (jump && pogo);
    return held && !sShot;
}

// Paso 113a: dedicated: write one line, with date and time, at the end of server_log.txt
static void NetTest_ServerLog(const std::string& text)
{
    if (!gDedicated)
        return;
        // Paso 113c: always the folder of cgenius.exe (the game changes its working folder later)
    static std::string logPath;
    if (logPath.empty())
    {
        char* base = SDL_GetBasePath();
        logPath = std::string(base ? base : "") + "server_log.txt";
        if (base)
            SDL_free(base);
    }
    std::ofstream file(logPath, std::ios::app);  // app = add at the end, never erase
    if (!file)
        return;  // Could not open it: just skip (never stop the server for this)
    const std::time_t now = std::time(nullptr);
    char stamp[32] = {0};
    std::strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    file << stamp << "  " << text << "\n";
}
// Paso CON1: dedicated: show in the server's console what the players do, with the time
static void NetTest_ConsoleEvent(const std::string& text)
{
    if (!gDedicated)
        return;
    const std::time_t now = std::time(nullptr);
    char stamp[16] = {0};
    std::strftime(stamp, sizeof(stamp), "%H:%M:%S", std::localtime(&now));
    printf("[%s] %s\n", stamp, text.c_str());
    fflush(stdout);
}
static bool NetTest_IsBanned(const std::string& ip);  // Paso 120b: lives further down
static bool NetTest_IsOwnAddress(const ENetAddress& address);  // Paso BAN1: lives further down
static ENetAddress NetTest_RealAddress(const ENetAddress& seen);  // Paso SALA5: lives further down
static bool NetTest_IsUnknownRelay(const ENetAddress& seen);      // Paso SALA5: lives further down
static std::string gPeerNames[12];  // Paso 180a: Server: spectator names, by connection seat (0-11)
static std::string gSpecListNames[12];  // Paso 180c: list of spectators (names) for the TAB board
static int gSpecListPing[12] = {0};     // Paso 180c: their pings
static int gSpecListCount = 0;          // Paso 180c: how many
static bool gServerFull = false;   // Client: true if the server said "full"
static int gNetPing[8] = {0};      // Ping of each player in milliseconds (host = 0)
static int gMaxPing = 0;           // Server: ping limit in ms (0 = no limit)
static Uint32 gJoinTime[8] = {0};      // Server: when each player joined
static Uint32 gHighPingSince[8] = {0}; // Server: since when the ping is too high (0 = fine)
static bool gPingKicked = false;       // Client: true if the server kicked us for high ping
static int gServerGameEpisode = 0;     // Paso 80: Client: game of the server (1-3 Keen 1-3, 4-6 Keen 4-6, 7 Dreams, 0 = unknown)
static std::string gServerGameFolder;  // Paso 85: Client: game folder of the server, like "keen1dm"
static std::string gLastServerGameKey;  // Paso 90: Client: last real server game we heard of, like "1|keen1dm"
static int gServerGameChanges = 0;      // Paso 90: Client: how many times the server switched to another game
static std::string gRejectReason;      // Step 93: Client: why the server rejected us (empty = not rejected)
std::string GetMyPlayerName();     // lives in MainMenu.cpp
extern int gK4Skin[8];             // Paso K4-66c: character of each player (0-11); lives in CEGAGraphicsGalaxy.cpp
extern const int gK4SkinCount;     // Paso K4-75d: how many characters there are; lives in CEGAGraphicsGalaxy.cpp
int NetKeen_GetMySkin();           // Paso K4-66c: lives in CEGAGraphicsGalaxy.cpp
void NetKeen_UpdateSkins();        // Paso K4-66c: lives in CEGAGraphicsGalaxy.cpp
int NetKeen_GetLocalSkin(const int player);   // Paso SKN2: lives in CEGAGraphicsGalaxy.cpp

// Paso K4-66c: Client: the message that says who I am: 'N', name, "|", character, "|", team
static std::string NetTest_NameMessage()
{
    // Paso K4-75d: the character is always ONE sign: 0-9, then A, B...
    const int skin = NetKeen_GetMySkin();
    const char sign = (skin < 10) ? char('0' + skin) : char('A' + skin - 10);
    return "N" + GetMyPlayerName() + "|" + sign + "|" +
           (gMyTeam == 1 ? "B" : "R");
}
bool Chat_IsTyping();              // Paso 205: lives in CInput.cpp

// Paso 148: Client: numbered keys of the last 8 frames
static uint32_t gInputSeq = 0;          // Number of the current frame
static uint8_t  gInputHist[8] = {0};    // Keys of the last 8 frames (0 = this one)
// Paso 148: Server: numbered keys received from each player
static uint8_t  gInBuf[8][64] = {{0}};     // Keys of frame "s", stored at place s % 64
static uint32_t gInBufSeq[8][64] = {{0}};  // Which frame number is stored in each place
static uint32_t gInNext[8] = {0};          // Next frame number to use (0 = nothing yet)
static uint32_t gInLatest[8] = {0};        // Highest frame number received
// Paso 157: Client: where our own Keen is (we send it to the server)
static int32_t gMyPosX = 0, gMyPosY = 0;
static int16_t gMySprite = 0;
static int8_t  gMyDir = 0;
static bool    gMyPosValid = false;
static Uint32  gMyPosTime = 0;   // Paso K4-28m: when our game last told us where our Keen is
// Paso 157: Server: where each client says its Keen is
static int32_t gCliPosX[8] = {0}, gCliPosY[8] = {0};
static int16_t gCliSprite[8] = {0};
static int8_t  gCliDir[8] = {0};
static bool    gCliPosValid[8] = {false};
static Uint32  gCliPosTime[8] = {0};   // Paso K4-28l: when the last position of each client arrived
static Uint32  gCliInGameTime[8] = {0};  // Paso K4-28p: server: when each client last said "I am inside a game"
static Uint32  gMyInGameTime = 0;        // Paso K4-28p: client: when our game last said it is running
static int     gSpecCamX[16] = {0};      // Paso K4-30a: server: where each spectator camera looks (by connection)
static int     gSpecCamY[16] = {0};
static Uint32  gSpecCamTime[16] = {0};   // Paso K4-30a: when that camera position arrived
static int     gMyCamX = 0, gMyCamY = 0; // Paso K4-30a: client: where our spectator camera looks
static Uint32  gMyCamTime = 0;           // Paso K4-30a: when our game last told us
static bool    gNetPaused = false;       // Paso K4-39a: the host paused the game for everybody
static int     gClockSec = -1;           // Paso K4-58b: seconds left in the round (-1 = no clock)
static Uint32  gClockAt = 0;             // Paso K4-58b: when we got that number
static Uint32  gMatchOverUntil = 0;      // Paso K4-40a: end of the match: final scores show until this time
static int     gMatchScores[8] = {0};    // Paso K4-40a: final score of each player
static Uint32  gLobbySince = 0;          // Paso K4-40c: Server: when the host went back to its menu
static bool    gHostToLobby = false;     // Paso K4-40c: Client: the host went back to its menu
static bool    gIgnoreGameInfo = false;  // Paso K4-40c3: Client: the old game is over: ignore its settings until a new game starts
static bool    gServerCheats = false;    // Paso K4-43a: Client: the server allows cheats
static uint8_t gGameId = 0;              // Paso K4-44g: Server: counts new games. Client: the last number heard
static uint32_t gLevelsDone = 0;  // Paso K4-46a: one bit per finished level (Keen 1 world map)
static std::vector<std::pair<std::string, int>> gAchvIn;  // Paso K4-47a: trophy news waiting to be applied
static uint8_t gCliCheatBits[8] = {0};   // Paso K4-44a: Server: cheats each client has on (1 god, 2 jump, 4 noclip)
static bool    gCliWantsItems[8] = {false};  // Paso K4-44a: Server: this client asked for free items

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

// Port used by server and client (can be changed with "-port")
static uint16_t gNetPort = 7777;
static bool gPortFromArg = false;  // true = "-port" was given: it wins over server.cfg

// Changes the port. Only accepts valid numbers (1 to 65535).
void NetTest_SetPort(int port)
{
    if (port >= 1 && port <= 65535)
    {
        gNetPort = (uint16_t)port;
        gPortFromArg = true;
    }
}
// Sets the ping limit ("-maxping"). 0 = no limit. Minimum 50 for safety.
void NetTest_SetMaxPing(int ms)
{
    if (ms <= 0)
    {
        gMaxPing = 0;
        return;
    }
    if (ms < 50)
        ms = 50;
    if (ms > 9999)
        ms = 9999;
    gMaxPing = ms;
    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Ping limit: " + std::to_string(gMaxPing) + " ms\n");
}

// Paso 172a: true = this player wants to watch (spectator) instead of playing
static bool gWantSpectate = false;
static bool gInLine = false;  // Paso 185a: client: I asked to play but the game was full

// Paso 172a: marks or unmarks "I want to be a spectator" ("-spectate")
void NetTest_SetSpectate(bool on)
{
    gWantSpectate = on;
    if (on)
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] I will join as a spectator\n");
}

// Tells other files which port we use
int NetTest_GetPort()
{
    return gNetPort;
}

// Paso SALA2: ---------- rooms: how this PC opens them and enters them ----------
static int gRoomConnection = NET_CONN_IP;  // How this server is reached now. IP = as always, without room
static bool gRoomPublic = false;           // Every room starts private: only those who have the code enter
static std::string gRoomName;              // "" = "(my name)'s room"
static std::vector<std::string> gRoomFromArgs;  // Settings given as launch arguments: they win over server.cfg
static std::string gRoomNews;              // What the router said the last time
static int gJoinConnection = NET_CONN_AUTO;     // How we enter the rooms of others
std::string GetMyPlayerName();             // lives in MainMenu.cpp

// One setting of the room. Returns false if the name is not one of them.
static bool NetTest_SetRoomOption(const std::string& name, const std::string& value)
{
    if (name == "connection")
    {
        int c = 0;
        if (NetRooms_ReadConnection(value, c))
            gRoomConnection = c;
        else
            printf("connection: use ip, auto, direct, upnp or relay\n");
    }
    else if (name == "public")
        gRoomPublic = (value == "1" || value == "on" || value == "ON");
    else if (name == "roomname")
    {
        gRoomName.clear();
        for (char c : value)
            if (c >= 32 && c < 127 && gRoomName.size() < 32)
                gRoomName.push_back(c);
    }
    else if (name == "roomserver")
        NetRooms_SetMaster(value);
    else
        return false;
    return true;
}

// CGeniusEntry.cpp: "-connection relay", "-public 1", "-roomname X", "-roomserver X"
void NetTest_SetRoomArg(const char* name, const char* value)
{
    if (!NetTest_SetRoomOption(name, value))
        return;
    gRoomFromArgs.push_back(name);
    if (std::string(name) == "connection" && gRoomConnection != NET_CONN_IP)
        gJoinConnection = gRoomConnection;
}

static std::string NetTest_RoomName()
{
    if (!gRoomName.empty())
        return gRoomName;
    return gDedicated ? std::string("NetGenius server") : GetMyPlayerName() + "'s room";
}
// Paso SALA2: ---------- end ----------

// Result of starting the server: 0 = not tried, 1 = OK, 2 = failed
static int gServerStartResult = 0;
// Paso 119b: lines typed in the console wait here until the game reads them
static SDL_mutex* gConsoleMutex = nullptr;
static std::vector<std::string> gConsoleLines;

// Paso 119b: runs on its own (another thread): waits for the operator to press Enter
static int NetTest_ConsoleThread(void*)
{
    char buf[256];
    while (fgets(buf, sizeof(buf), stdin) != nullptr)
    {
        std::string line(buf);
        while (!line.empty() && (line.back() == '\n' || line.back() == '\r'))
            line.pop_back();
        SDL_LockMutex(gConsoleMutex);
        gConsoleLines.push_back(line);
        SDL_UnlockMutex(gConsoleMutex);
    }
    return 0;  // The console was closed
}

// Paso 119a: dedicated: open a text window (console) where the operator will type commands
static bool gConsoleOpen = false;
static void NetTest_OpenConsole()
{
    if (!gDedicated || gConsoleOpen)
        return;
#ifdef _WIN32
    AllocConsole();  // If there is one already, this just fails and we use that one
    SetConsoleTitleA("NETGENIUS DEDICATED SERVER - CONSOLE");  // Paso 505c
    freopen("CONOUT$", "w", stdout);  // printf goes to the console
    freopen("CONIN$", "r", stdin);    // typing comes from the console
        {   // Paso 117d: turn off "click to select" (it pauses the whole server while something is selected)
        HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
        DWORD mode = 0;
        if (GetConsoleMode(hIn, &mode))
            SetConsoleMode(hIn, (mode | ENABLE_EXTENDED_FLAGS) & ~ENABLE_QUICK_EDIT_MODE);
    }
#endif
    gConsoleOpen = true;
    gConsoleMutex = SDL_CreateMutex();  // Paso 119b
    if (gConsoleMutex != nullptr)
    {
        SDL_Thread* t = SDL_CreateThread(NetTest_ConsoleThread, "DedicatedConsole", nullptr);
        if (t != nullptr)
            SDL_DetachThread(t);  // It ends by itself when the game closes
    }
    printf("NetGenius dedicated server, port %d\n", (int)gNetPort);  // Paso 505c
    printf("Type HELP and press Enter to see the commands.\n");
    fflush(stdout);
}
// Paso 114a: settings from server.cfg for the map cycle (used from paso 115)
static std::string gCfgMode = "dm";          // "dm" = Deathmatch, "coop" = campaign
static std::vector<int> gCfgLevels;          // Levels of the cycle, in order
static int gCfgFragLimit = 10;               // Paso 115e: same default as the menu
static int gCfgTimeLimit = 0;                // 0 = no time limit
static int gCfgPlayers = -1;
static std::string gCfgGame;                 // Paso 115d: game folder to open, like "keen1dm" ("" = none)
// Paso 115e: the other Deathmatch options (same values and defaults as the menu)
static int gCfgMonsters = 0;    // 0 = OFF, 1 = ON
static int gCfgSuicide = 1;     // 1 = suicide penalty ON
static int gCfgItems = 20000;   // Item respawn in ms: 10000 fast, 20000 normal, 0 off
static int gCfgAmmo = 5;        // 5, 10 or 99
static int gCfgShield = 3;      // Seconds: 0, 2, 3 or 5
static int gCfgLives = 0;       // 0 = OFF, 1, 3 or 5
static int gCfgTeams = 0;       // 0 = OFF, 1 = ON
static int gCfgCoopLives = 4;   // Paso 116n: CO-OP lives: 1, 2, 3, 4, 5 or 9
static int gCfgRun = 0;         // Paso RUN1: the RUN key: 0 = does nothing, 1 = works
static int gCfgCheats = 0;      // Paso K4-43a: CO-OP cheats (F10 and codes): 0 = blocked, 1 = allowed

// Paso 115e: checks and stores one Deathmatch option. Returns false if the name is not one of them.
static bool NetTest_SetDMOption(const std::string& name, const std::string& valueIn)
{
    std::string value = valueIn;
    for (char& c : value)
        c = (char)tolower((unsigned char)c);
    const int n = std::atoi(value.c_str());
    const bool isNumber = !value.empty() && isdigit((unsigned char)value[0]);
    bool ok = true;
    if (name == "fraglimit")      { ok = isNumber && n >= 0 && n <= 100; if (ok) gCfgFragLimit = n; }
    else if (name == "timelimit") { ok = isNumber && n >= 0 && n <= 60;  if (ok) gCfgTimeLimit = n; }
    else if (name == "monsters")  { ok = (value == "0" || value == "1"); if (ok) gCfgMonsters = n; }
    else if (name == "suicide")   { ok = (value == "0" || value == "1"); if (ok) gCfgSuicide = n; }
    else if (name == "teams")     { ok = (value == "0" || value == "1"); if (ok) gCfgTeams = n; }
    else if (name == "items")
    {
        ok = (value == "fast" || value == "normal" || value == "off");
        if (ok) gCfgItems = (value == "fast") ? 10000 : (value == "off") ? 0 : 20000;
    }
    else if (name == "ammo")   { ok = (value == "5" || value == "10" || value == "99"); if (ok) gCfgAmmo = n; }
    else if (name == "shield") { ok = (value == "0" || value == "2" || value == "3" || value == "5"); if (ok) gCfgShield = n; }
    else if (name == "lives")  { ok = (value == "0" || value == "1" || value == "3" || value == "5" || value == "9"); if (ok) gCfgLives = n; }  // + 116u
    else if (name == "cooplives") { ok = (value == "1" || value == "2" || value == "3" || value == "4" || value == "5" || value == "9"); if (ok) gCfgCoopLives = n; }  // Paso 116n
    else if (name == "run")    { ok = (value == "0" || value == "1"); if (ok) gCfgRun = n; }     // Paso RUN1
    else if (name == "cheats") { ok = (value == "0" || value == "1"); if (ok) gCfgCheats = n; }  // Paso K4-43a
    else
        return false;  // Not a Deathmatch option
    if (!ok)
    {
        printf("Bad value '%s' for %s (not changed)\n", valueIn.c_str(), name.c_str());
        fflush(stdout);
    }
    return true;
}

// Paso UPD5: "0" and "off" = no, anything else = yes
static bool NetTest_IsOn(std::string value)
{
    for (char& c : value)
        c = (char)tolower((unsigned char)c);
    return value != "0" && value != "off";
}

// Paso UPD5: dedicated: writes one setting in server.cfg, and leaves everything else there as it is
static bool NetTest_SaveCfgSetting(const std::string& name, const std::string& value)
{
    char* base = SDL_GetBasePath();
    const std::string path = std::string(base ? base : "") + "server.cfg";
    if (base)
        SDL_free(base);

    std::string text;
    {
        std::ifstream file(path);
        if (!file)
            return false;
        bool found = false;
        std::string line;
        while (std::getline(file, line))
        {
            std::string first = line.substr(0, line.find_first_of(" \r"));
            for (char& c : first)
                c = (char)tolower((unsigned char)c);
            if (first == name)
            {
                if (found)
                    continue;   // written twice: one is enough
                line = name + " " + value;
                found = true;
            }
            text += line + "\n";
        }
        if (!found)
            text += name + " " + value + "\n";
    }
    std::ofstream file(path);
    file << text;
    return (bool)file.flush();
}

// Paso 114a: dedicated: read server.cfg (next to cgenius.exe). If missing, write an example.
static void NetTest_LoadServerConfig()
{
    if (!gDedicated)
        return;
    char* base = SDL_GetBasePath();
    const std::string path = std::string(base ? base : "") + "server.cfg";
    if (base)
        SDL_free(base);

    std::ifstream file(path);
    if (!file)
    {
        std::ofstream out(path);
        out << "# NetGenius dedicated server settings\n"  // Paso 505c
               "# One setting per line: name value. Lines starting with # are notes.\n"
               "port 7777\n"
               "mode dm\n"
               "game keen1\n"
               "levels 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16\n"
               "players 8\n"
               "fraglimit 10\n"
               "timelimit 5\n"
               "monsters 0\n"
               "suicide 1\n"
               "items normal\n"
               "ammo 5\n"
               "shield 3\n"
               "lives 0\n"
               "teams 0\n"
               "run 0\n"
                "cooplives 4\n"
               "maxping 0\n"
               "maxspec 4\n"
               "specchat 1\n"
               "votes 1\n"    // Paso K4-75c
               "autoupdate 1\n"   // Paso UPD5
               "# Room: connection ip = as always, no code. auto, direct, upnp or relay = a room with a code.\n"  // Paso SALA2
               "# public 1 = the room is also in the list that everybody sees.\n"
               "connection ip\n"
               "public 0\n"
               "roomname NetGenius server\n";
        printf("server.cfg not found: an example was written. Using the defaults.\n");
        fflush(stdout);
        return;
    }
    std::string line;
    while (std::getline(file, line))
    {
        while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
            line.pop_back();
        if (line.empty() || line[0] == '#')
            continue;  // Empty line or note
        const size_t space = line.find(' ');
        std::string name = line.substr(0, space);
        const std::string value = (space == std::string::npos) ? "" : line.substr(space + 1);
        for (char& c : name)
            c = (char)tolower((unsigned char)c);
        const int number = std::atoi(value.c_str());
        if (name == "port" && number > 0)
        {
            if (!gPortFromArg)
                gNetPort = (uint16_t)number;
        }
        else if (name == "maxping")   NetTest_SetMaxPing(number);
        else if (name == "maxspec")   NetTest_SetMaxSpectators(number);
        else if (name == "specchat")  NetTest_SetSpecChat(number);
        else if (name == "votes")     gVotesOn = (value != "0" && value != "off" && value != "OFF");  // Paso K4-75c
        else if (name == "autoupdate") gAutoUpdate = NetTest_IsOn(value);   // Paso UPD5
        else if (name == "mode")      gCfgMode = value;
        else if (name == "players")   gCfgPlayers = number;
        else if (name == "game")      gCfgGame = value;  // Paso 115d
        else if (name == "levels")
        {
            gCfgLevels.clear();
            std::istringstream nums(value);
            int lv;
            while (nums >> lv)
                gCfgLevels.push_back(lv);
        }
        else if (std::find(gRoomFromArgs.begin(), gRoomFromArgs.end(), name) != gRoomFromArgs.end()) {}  // Paso SALA2
        else if (NetTest_SetRoomOption(name, value)) {}  // Paso SALA2
        else if (NetTest_SetDMOption(name, value)) {}  // Paso 115e: fraglimit, timelimit, monsters...
        else
            printf("server.cfg: unknown setting '%s' (ignored)\n", name.c_str());
    }
    printf("server.cfg loaded: port %d, mode %s, %d levels in the cycle\n",
           (int)gNetPort, gCfgMode.c_str(), (int)gCfgLevels.size());
    fflush(stdout);
    NetTest_ServerLog("CONFIG loaded: mode " + gCfgMode + ", " + std::to_string(gCfgLevels.size()) + " levels");
}

// Paso 501a: settings given as launch arguments ("-fraglimit 20"). They win over server.cfg.
static std::vector<std::pair<std::string, std::string>> gArgSettings;
static bool gArgAutoStart = false;  // Paso 504a: "-game" was given: the -server host also starts by itself

// Paso 501a: CGeniusEntry.cpp writes each launch setting here
void NetTest_AddArgSetting(const char* name, const char* value)
{
    gArgSettings.push_back(std::make_pair(std::string(name), std::string(value)));
}

// Paso 501a: puts the launch settings on top of server.cfg
static void NetTest_ApplyArgSettings()
{
    for (const auto& s : gArgSettings)
    {
        const std::string& name = s.first;
        const std::string& value = s.second;
        printf("Launch setting: %s %s\n", name.c_str(), value.c_str());
        if (name == "mode")         gCfgMode = value;
        else if (name == "players") gCfgPlayers = std::atoi(value.c_str());
        else if (name == "game")    { gCfgGame = value; gArgAutoStart = !value.empty(); }  // Paso 504a
        else if (name == "levels")  // Written with commas: "-levels 1,3,5"
        {
            std::string list = value;
            for (char& c : list)
                if (c == ',')
                    c = ' ';
            gCfgLevels.clear();
            std::istringstream nums(list);
            int lv;
            while (nums >> lv)
                gCfgLevels.push_back(lv);
        }
        else if (name == "votes")  // Paso 510b: "-votes 0" = nobody can vote
            gVotesOn = (value != "0" && value != "off" && value != "OFF");
        else if (name == "autoupdate")  // Paso UPD5
            gAutoUpdate = NetTest_IsOn(value);
        else
            NetTest_SetDMOption(name, value);  // fraglimit, items, lives... (it checks the value)
    }
    fflush(stdout);
}

// Paso 115d: the game folder from server.cfg ("" if not dedicated or not set)
std::string NetTest_GetCfgGame()
{
    return (gDedicated || gArgAutoStart) ? gCfgGame : std::string();  // Paso 504b
}

// Paso K4-78a: true = this game folder only has Deathmatch maps, CO-OP can't be played there:
// a NetKeen pack, a folder with a file called dmonly.txt, or a Keen 1-3 without world map
static bool NetTest_LevelData(int level, std::string& data);  // lives further down
static void NetTest_ConsolePrint(const std::string& text);    // lives further down
bool NetTest_OnlyDeathmatch()
{
    static std::string lastDir;
    static Uint32 lastLook = 0;
    static bool lastAnswer = false;
    if (gKeenFiles.gameDir.empty())
        return false;
    const Uint32 now = SDL_GetTicks();
    if (lastLook != 0 && lastDir == gKeenFiles.gameDir && now - lastLook < 2000)
        return lastAnswer;   // do not open the files all the time
    lastDir = gKeenFiles.gameDir;
    lastLook = now + (now == 0 ? 1 : 0);

    const int ep = gKeenFiles.exeFile.getEpisode();
    std::ifstream mark, blocks;
    lastAnswer = OpenGameFileR(mark, getResourceFilename("dmonly.txt", gKeenFiles.gameDir, false, false), std::ios::binary);
    if (!lastAnswer && ep == 4)
        lastAnswer = OpenGameFileR(blocks, getResourceFilename("NKTILES.CK4", gKeenFiles.gameDir, false, false), std::ios::binary);
    if (!lastAnswer && ep >= 1 && ep <= 3)
    {
        std::string data;
        lastAnswer = !NetTest_LevelData(80, data);   // 80 = world map
    }
    return lastAnswer;
}

// Paso K4-78a: server.cfg asks for CO-OP but these maps are only for Deathmatch: play Deathmatch
static void NetTest_FixCfgMode()
{
    if (gCfgMode != "coop" || !NetTest_OnlyDeathmatch())
        return;
    gCfgMode = "dm";   // only in memory: server.cfg is not changed
    NetTest_ConsolePrint("These maps are only for Deathmatch: the server starts in Deathmatch, not in CO-OP");
    NetTest_ServerLog("MODE: these maps are only for Deathmatch: coop changed to dm");
}

// Paso 115d: dedicated: the Deathmatch to start by itself (false = don't start one)
bool NetTest_GetCfgStart(int& level, int& fragLimit, int& timeLimit, int& players)
{
    if ((gDedicated || gArgAutoStart) && !gCfgGame.empty())
        NetTest_FixCfgMode();   // Paso K4-78a
    if ((!gDedicated && !gArgAutoStart) || gCfgGame.empty() || gCfgMode != "dm")  // Paso 504b
        return false;
    level     = gCfgLevels.empty() ? -1 : gCfgLevels[0];                 // First map of the cycle
    fragLimit = (gCfgFragLimit >= 0) ? gCfgFragLimit : 10;
    timeLimit = (gCfgTimeLimit >= 0) ? gCfgTimeLimit : 0;
    players   = (gCfgPlayers >= 1 && gCfgPlayers <= 8) ? gCfgPlayers : 8;
    return true;
    
}

// Paso 116a: dedicated: a CO-OP campaign to start by itself (false = don't start one)
bool NetTest_GetCfgCoop(int& players)
{
    if ((!gDedicated && !gArgAutoStart) || gCfgGame.empty() || gCfgMode != "coop")  // Paso 504b
        return false;
    players = (gCfgPlayers >= 1 && gCfgPlayers <= 4) ? gCfgPlayers : 4;  // CO-OP is max 4
    extern int gCoopLives;        // Paso 116n: lives in CPlayGameVorticon.cpp
    gCoopLives = gCfgCoopLives;   // The next campaign starts with these lives
    return true;
}

// Paso 115e: the other Deathmatch options from server.cfg
void NetTest_GetCfgDMOptions(bool& monsters, bool& suicide, int& itemsMs, int& ammo,
                             int& shieldSec, int& lives, bool& teams)
{
    monsters  = (gCfgMonsters != 0);
    suicide   = (gCfgSuicide != 0);
    itemsMs   = gCfgItems;
    ammo      = gCfgAmmo;
    shieldSec = gCfgShield;
    lives     = gCfgLives;
    teams     = (gCfgTeams != 0);
}

// Paso 115e: dedicated: copy the saved options into the game (called before loading the next map)
extern int FRAG_LIMIT;          // lives in CPlayGameLevel.cpp
extern int gTimeLimitMin;       // lives in CPlayGameLevel.cpp
extern bool gMonsters;          // lives in CVorticonMapLoader.cpp
extern bool gSuicidePenalty;    // lives in CPlayGameLevel.cpp
extern int gItemRespawnMs;      // lives in CPlayerItems.cpp
extern int gStartAmmo;          // lives in CPlayGameLevel.cpp
extern Uint32 PROTECT_TIME_MS;  // lives in CPlayGameLevel.cpp
extern int gDMLives;            // lives in CPlayGameLevel.cpp
extern bool gTeams;             // lives in CPlayGameLevel.cpp
void NetTest_ApplyCfgDMOptions()
{
    if (!gDedicated)
        return;
    FRAG_LIMIT      = gCfgFragLimit;
    gTimeLimitMin   = gCfgTimeLimit;
    gMonsters       = (gCfgMonsters != 0);
    gSuicidePenalty = (gCfgSuicide != 0);
    gItemRespawnMs  = gCfgItems;
    gStartAmmo      = gCfgAmmo;
    PROTECT_TIME_MS = (Uint32)gCfgShield * 1000;
    gDMLives        = gCfgLives;
    gTeams          = (gCfgTeams != 0);
}

// Paso 502a: host that also plays (-server): the launch settings change the game's values,
// so the Deathmatch menu opens already showing them
extern int gDMLevel;  // lives in CPlayGameVorticon.cpp: map the menu starts on
static void NetTest_ApplyArgsToGame()
{
    if (gDedicated)
        return;  // The dedicated server already uses them through server.cfg
    for (const auto& s : gArgSettings)
    {
        const std::string& name = s.first;
        if (name == "fraglimit")      FRAG_LIMIT      = gCfgFragLimit;
        else if (name == "timelimit") gTimeLimitMin   = gCfgTimeLimit;
        else if (name == "monsters")  gMonsters       = (gCfgMonsters != 0);
        else if (name == "suicide")   gSuicidePenalty = (gCfgSuicide != 0);
        else if (name == "items")     gItemRespawnMs  = gCfgItems;
        else if (name == "ammo")      gStartAmmo      = gCfgAmmo;
        else if (name == "shield")    PROTECT_TIME_MS = (Uint32)gCfgShield * 1000;
        else if (name == "lives")     gDMLives        = gCfgLives;
        else if (name == "teams")     gTeams          = (gCfgTeams != 0);
        else if (name == "levels" && !gCfgLevels.empty()) gDMLevel = gCfgLevels[0];
    }
}

std::vector<int> NetTest_ListLevels();  // Paso 115a: lives further down in this file

// Paso 115a: dedicated map cycle: which level comes after "current" (-1 = no cycle)
int NetTest_NextCycleLevel(int current)
{
    if ((!gDedicated && !gArgAutoStart) || gCfgLevels.empty() || gCfgMode != "dm")  // Paso 504c: -server host with -game too
        return -1;
    const std::vector<int> found = NetTest_ListLevels();  // Levels that really exist in this game
    size_t start = 0;
    for (size_t i = 0; i < gCfgLevels.size(); i++)
        if (gCfgLevels[i] == current)
            start = i + 1;  // Start looking right after the current one
    for (size_t k = 0; k < gCfgLevels.size(); k++)
    {
        const int lv = gCfgLevels[(start + k) % gCfgLevels.size()];  // After the last: the first again
        if (std::find(found.begin(), found.end(), lv) != found.end())
            return lv;
        NetTest_ServerLog("CYCLE: level " + std::to_string(lv) + " not found, skipped");
    }
    return -1;  // None of the levels exists
}
// Creates the server on port 7777, for up to 8 players.
static const uint16_t NET_PROTOCOL_VERSION = 9;  // (6 = Paso K4-75b, 8 = Paso K5-5, 9 = Paso RUN1) Step 92: raise this number every time the network code changes (Paso 413: file transfer)

// Paso SALA2: opens the room of this server, if it has one
static void NetTest_OpenRoom()
{
    gRoomNews.clear();
    if (gServer == nullptr || gRoomConnection == NET_CONN_IP)
        return;
    std::string keyFile;
    if (gDedicated)   // A dedicated server keeps its code after closing and opening
    {
        char* base = SDL_GetBasePath();
        keyFile = std::string(base ? base : "") + "room_" + std::to_string(gNetPort) + ".key";
        if (base)
            SDL_free(base);
    }
    NetRooms_OpenHost(gServer, gRoomConnection, NET_PROTOCOL_VERSION, keyFile);
    NetTest_ServerLog(std::string("ROOM: connection ") + NetRooms_ConnectionName(gRoomConnection)
        + (gRoomPublic ? ", public" : ", private"));
}

bool NetTest_StartServer()
{
    NetTest_OpenConsole();        // Paso 114a: console first, so it can show the config messages
    NetTest_LoadServerConfig();   // Paso 114a: before creating the server (it may change the port)
    NetTest_ApplyArgSettings();   // Paso 501b: launch arguments win over server.cfg
    NetTest_ApplyArgsToGame();    // Paso 502a: -server host: the menu will show them
    ENetAddress address;
    address.host = ENET_HOST_ANY;  // Accept connections from any PC
    address.port = gNetPort;       // The "door" players come in through

    gServer = enet_host_create(&address, 12, 3, 0, 0);  // Paso 142: 3 channels
    if (gServer == nullptr)
    {
        gServerStartResult = 2;  // Failed (for example, the port is already in use)
        gLogging.textOut(FONTCOLORS::RED, "[NET] Could not create server\n");
        return false;
    }
    gServerStartResult = 1;  // It worked
    gSlotUsed[0] = !gDedicated;  // Paso 111c: dedicated = slot 0 free for a client
    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Server created on port " + std::to_string(gNetPort) + "\n");
    NetTest_ServerLog("SERVER STARTED on port " + std::to_string(gNetPort));  // Paso 113a
    NetTest_OpenConsole();  // Paso 119a
    NetTest_OpenRoom();     // Paso SALA2
    return true;
}

// Tells the screen how starting the server went (0, 1 or 2)
int NetTest_GetServerStartResult()
{
    return gServerStartResult;
}

// true = this window hosts a game or is a client (saving and loading are off)
bool NetTest_IsOnline()
{
    return gServer != nullptr || gClient != nullptr;
}

// Paso SND1: true = the Keen of this PC (without network, all of them)
bool NetTest_IsMyKeen(int slot)
{
    if (gClient != nullptr)
        return slot == gMySlot;
    return gServer == nullptr || slot < NetTest_FirstClientSlot();
}

void NetTest_StopServer()
{
    if (gServer != nullptr)
    {
        // Tell every client "goodbye" right away
        for (size_t p = 0; p < gServer->peerCount; p++)
            enet_peer_disconnect_now(&gServer->peers[p], 0);
        NetRooms_CloseHost(gDedicated && Update_IsReady());   // Paso SALA2: an update opens again: the room waits
        enet_host_destroy(gServer);
        gServer = nullptr;
        gInput.releaseRemoteControl();   // Paso OFF1
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Server closed\n");
    }
}

// Paso SALA4: ---------- entering a room with its code ----------
// First the code is asked to the server of the rooms. It says how to reach the host: then we call with ENet
// to the host itself, or to the relay, and from there everything is the same as with an IP.
static bool gRoomJoin = false;        // We are entering (or already entered) with a code
static bool gRoomFailed = false;      // It did not work
static bool gRoomAgain = false;       // We were inside: this is a reconnection
static bool gRoomIn = false;          // ENet reached the host
static Uint32 gRoomSince = 0;         // When this try started
static NetJoinState gRoomState = NET_JOIN_NONE;
static bool gRoomRejected = false;    // gRejectReason is ours, not of the host

static bool NetTest_CallAddress(const ENetAddress& address)
{
    gPeer = enet_host_connect(gClient, &address, 3, gWantSpectate ? 1 : 0);
    gConnectStart = SDL_GetTicks();
    return gPeer != nullptr;
}

static bool NetTest_ConnectRoom(const std::string& code)
{
    ENetAddress any;   // Our own door: it must be open before asking
    any.host = ENET_HOST_ANY;
    any.port = 0;
    gClient = enet_host_create(&any, 1, 3, 0, 0);
    if (gClient == nullptr)
    {
        gLogging.textOut(FONTCOLORS::RED, "[NET] Could not create client\n");
        return false;
    }
    gRoomJoin = true;
    gRoomFailed = false;
    gRoomIn = false;
    gRoomState = NET_JOIN_ASKING;
    gRoomSince = SDL_GetTicks();
    gConnectStart = gRoomSince;
    gServerRun = false;
    gServerFriendlyFire = -1;
    gServerIp = code;
    NetRooms_OpenJoin(gClient, code, gJoinConnection, NET_PROTOCOL_VERSION);
    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Entering the room with the code...\n");   // The code is not written: logs are shared
    return true;
}

// The room cannot be entered: say why. While we come back after losing the connection we only try again
static void NetTest_RoomFail(const std::string& why)
{
    gRoomFailed = true;
    gLogging.textOut(FONTCOLORS::RED, "[NET] Room: " + why + "\n");
    if (!gRoomAgain)
    {
        gRejectReason = why;
        gRoomRejected = true;
    }
}

// Every frame
static void NetTest_RoomTick()
{
    if (!gRoomJoin || gClient == nullptr || gRoomFailed)
        return;
    if (gPeer != nullptr && gPeer->state == ENET_PEER_STATE_CONNECTED)
        gRoomIn = true;
    if (gRoomIn && gRoomState == NET_JOIN_DIRECT)
        return;   // Direct and inside: the server of the rooms has nothing else to do
    ENetAddress address;
    const NetJoinState before = gRoomState;
    gRoomState = NetRooms_UpdateJoin(address);
    if (gRoomState != before)
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Room: step " + std::to_string((int)gRoomState) + "\n");
    switch (gRoomState)
    {
    case NET_JOIN_DIRECT:
        if (gPeer == nullptr)
            NetTest_CallAddress(address);
        else if (NetRooms_JoinHostLoading())
            gConnectStart = SDL_GetTicks();   // It can't answer now: the time does not count
        else if (SDL_GetTicks() - gConnectStart > 3000 && NetRooms_JoinUseRelay())
        {
            enet_peer_disconnect_now(gPeer, 0);   // Never two tries at once
            gPeer = nullptr;
            gRoomState = NET_JOIN_ASKING;
            gLogging.textOut(FONTCOLORS::GREEN, "[NET] Room: direct did not work, now through the relay\n");
        }
        else if (SDL_GetTicks() - gConnectStart > 10000)
            NetTest_RoomFail("THE HOST CANNOT BE REACHED. TRY RELAY");
        break;
    case NET_JOIN_RELAY:
        if (gPeer == nullptr)
            NetTest_CallAddress(address);
        else if (!gRoomIn && SDL_GetTicks() - gConnectStart > 10000)
            NetTest_RoomFail("THE HOST DOES NOT ANSWER");
        break;
    case NET_JOIN_LOST:
        gLogging.textOut(FONTCOLORS::RED, "[NET] Room: the relay stopped answering\n");
        if (gPeer != nullptr)
            enet_peer_disconnect_now(gPeer, 0);   // The screen says "connection lost" and tries again
        if (!gRoomIn)
            NetTest_RoomFail("THE RELAY DOES NOT ANSWER");
        gRoomFailed = true;
        break;
    case NET_JOIN_FAILED:
    {
        uint16_t hostVersion = 0;
        std::string why = NetRooms_GetJoinError(hostVersion);
        if (hostVersion != 0)   // The same words as the host itself, so the automatic update also works here
        {
            why = "MOD VERSION " + std::to_string(NET_PROTOCOL_VERSION) + ", SERVER USES " + std::to_string(hostVersion);
            gRoomAgain = false;
        }
        NetTest_RoomFail(why);
        break;
    }
    default:
        break;
    }
}

// What the game list shows while we connect
std::string NetTest_GetConnectText()
{
    if (gRoomJoin && gPeer == nullptr)
    {
        if (gRoomState == NET_JOIN_LOADING)
            return "THE HOST IS LOADING A LEVEL...";
        if (gRoomState == NET_JOIN_SILENT)
            return "THE HOST DOES NOT ANSWER, WAITING...";
        return "ENTERING ROOM " + gServerIp + "...";
    }
    if (gRoomJoin)
        return (gRoomState == NET_JOIN_RELAY ? "CONNECTING BY RELAY TO " : "CONNECTING TO ") + gServerIp + "...";
    return "CONNECTING TO SERVER...";
}

// true = what NetTest_GetRejectReason says happened before reaching the host
bool NetTest_IsRoomError()
{
    return gRoomRejected;
}

// Tries to connect to a server (ip example: "127.0.0.1", or the code of a room: "K7MN-4QRT")
bool NetTest_Connect(const char* ip)
{
    gServerFull = false;  // New attempt: forget any old "server full"
    gPingKicked = false;  // New attempt: forget any old kick
    gRejectReason.clear();  // Step 93: new attempt: forget any old rejection
    gRoomRejected = false;
    gRoomJoin = false;      // Paso SALA4
    std::string code;
    if (std::string(ip).find('-') == 4 && NetRooms_ReadCode(ip, code))
        return NetTest_ConnectRoom(code);
    const std::string typed = ip;
    if (typed.size() == 9 && typed.find('-') == 4 && typed.find('.') == std::string::npos)
    {
        // It looks like a code, but it has a letter that codes never use: say it, do not call an address that does not exist
        gClient = enet_host_create(nullptr, 1, 3, 0, 0);
        if (gClient == nullptr)
            return false;
        gRoomJoin = true;
        gServerIp = typed;
        NetTest_RoomFail("THAT CODE IS NOT WELL WRITTEN");
        return true;
    }
    gClient = enet_host_create(nullptr, 1, 3, 0, 0);  // Paso 142: 3 channels
    if (gClient == nullptr)
    {
        gLogging.textOut(FONTCOLORS::RED, "[NET] Could not create client\n");
        return false;
    }

    ENetAddress address;
    enet_address_set_host(&address, ip);
    address.port = gNetPort;

    gPeer = enet_host_connect(gClient, &address, 3, gWantSpectate ? 1 : 0);  // Paso 142: 3 channels. Paso 172c: 1 = spectator
    if (gPeer == nullptr)
    {
        gLogging.textOut(FONTCOLORS::RED, "[NET] Could not start connection\n");
        return false;
    }
    gConnectStart = SDL_GetTicks();  // Start counting, to detect "cannot connect"
    gServerRun = false;              // Paso RUN1
    gServerFriendlyFire = -1;        // Paso FF1: another server, maybe another option
    gServerIp = ip;
    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Calling server...\n");
    return true;
}

// Closes the client if it exists.
void NetTest_StopClient()
{
    if (gClient != nullptr)
    {
        if (gPeer != nullptr)
            enet_peer_disconnect_now(gPeer, 0);  // Tell the server "goodbye" right away
        NetRooms_LeaveJoin();   // Paso SALA4
        gRoomJoin = false;
        enet_host_destroy(gClient);
        gClient = nullptr;
        gPeer = nullptr;
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Client closed\n");
        gIgnoreGameInfo = false;   // Paso K4-40c3: a new connection starts clean
        // Paso OFF1: nothing of the server stays in a game without network. As player 1 of a dedicated server
        // our keys were moved by the network, and they never came back: Keen did not move until closing NetGenius
        gInput.releaseRemoteControl();
        gNetBlockInput = false;
        gWaitNextLevel = false;
        gOutOfLives = false;
        gNetPaused = false;
        gMatchOverUntil = 0;
    }
}

// Paso 200: Client: sends a chat phrase to the server: 'T', then the letters
void NetTest_SendChat(const std::string& text)
{
    if (gPeer == nullptr || gPeer->state != ENET_PEER_STATE_CONNECTED)
        return;  // Not connected: nobody to send it to
    if (text.empty())
        return;  // Nothing to say
    std::string msg = "T" + text;
    if (msg.size() > 61)
        msg.resize(61);  // 'T' + 60 letters at most
    ENetPacket* packet = enet_packet_create(msg.data(), msg.size(),
                                            ENET_PACKET_FLAG_RELIABLE);
    enet_peer_send(gPeer, 0, packet);
}

// Paso 300: Client: tells the server my team right away: 'J', then 0 (RED) or 1 (BLUE)
static void NetTest_ServerNotice(const std::string& text);  // Paso 308: lives further down
std::string NetTest_GetPlayerName(int slot);                 // Paso 308: lives at the end
void NetTest_SendMyTeam()
{
    // Paso 308: if I am the host, say it directly (no packet needed)
    if (gServer != nullptr)
    {
        NetTest_ServerNotice(NetTest_GetPlayerName(0) + " JOINED " +
                             (gMyTeam == 1 ? "BLUE" : "RED") + " TEAM");
        return;
    }
    if (gPeer == nullptr || gPeer->state != ENET_PEER_STATE_CONNECTED)
        return;  // Not connected: the name packet will carry it later
    uint8_t msg[2] = { 'J', (uint8_t)(gMyTeam == 1 ? 1 : 0) };
    ENetPacket* packet = enet_packet_create(msg, 2, ENET_PACKET_FLAG_RELIABLE);
    enet_peer_send(gPeer, 0, packet);
}

// Paso 201: Server: cleans a chat phrase.
// Accents and ñ become plain letters, strange signs are removed, max 60 letters.
static std::string NetTest_CleanChat(const uint8_t* data, size_t len)
{
    std::string text;
    for (size_t i = 0; i < len && text.size() < 60; i++)
    {
        const uint8_t c = data[i];
        if (c == 0xC3 && i + 1 < len)  // Letter with accent (uses 2 bytes)
        {
            const uint8_t n = data[i + 1];
            i++;  // We used the second byte too
            char plain = 0;
            switch (n)
            {
            case 0xA1: plain = 'a'; break;
            case 0xA9: plain = 'e'; break;
            case 0xAD: plain = 'i'; break;
            case 0xB3: plain = 'o'; break;
            case 0xBA: case 0xBC: plain = 'u'; break;
            case 0xB1: plain = 'n'; break;
            case 0x81: plain = 'A'; break;
            case 0x89: plain = 'E'; break;
            case 0x8D: plain = 'I'; break;
            case 0x93: plain = 'O'; break;
            case 0x9A: case 0x9C: plain = 'U'; break;
            case 0x91: plain = 'N'; break;
            default: break;
            }
            if (plain != 0)
                text.push_back(plain);
            continue;
        }
        if (c == 0xC2 && i + 1 < len)  // Spanish opening signs (use 2 bytes)
        {
            const uint8_t n = data[i + 1];
            i++;
            if (n == 0xA1) text.push_back('!');
            if (n == 0xBF) text.push_back('?');
            continue;
        }
        const bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')
                     || (c >= '0' && c <= '9') || c == ' '
                     || c == '.' || c == ',' || c == '!' || c == '?'
                     || c == ':' || c == '-' || c == '(' || c == ')';
        if (ok)
            text.push_back((char)c);
    }
    // Remove spaces at the end and at the start
    while (!text.empty() && text.back() == ' ')
        text.pop_back();
    size_t start = 0;
    while (start < text.size() && text[start] == ' ')
        start++;
    return text.substr(start);
}
// Paso 203: the last 8 chat lines (0 = oldest) and when each one arrived
static const int CHAT_LINES = 8;
static std::string gChatText[CHAT_LINES];
static Uint32 gChatTime[CHAT_LINES] = {0};
static int gChatCount = 0;
static int gChatTotal = 0;  // Paso 212: how many lines arrived since the game started

// Paso 203: adds a line; if the list is full, the oldest one is removed
static void NetTest_AddChatLine(const std::string& line)
{
    if (gChatCount == CHAT_LINES)
    {
        for (int i = 1; i < CHAT_LINES; i++)  // Move everything one place up
        {
            gChatText[i - 1] = gChatText[i];
            gChatTime[i - 1] = gChatTime[i];
        }
        gChatCount--;
    }
    gChatText[gChatCount] = line;
    gChatTime[gChatCount] = SDL_GetTicks();
    gChatCount++;
    gChatTotal++;  // Paso 212
}
// Paso K4-56a: obituaries (who killed whom): the last 3 lines (0 = oldest) and when each one arrived
static const int OBIT_LINES = 3;
static std::string gObitText[OBIT_LINES];
static Uint32 gObitTime[OBIT_LINES] = {0};
static int gObitCount = 0;
static void NetTest_AddObituary(const std::string& line)
{
    if (gObitCount == OBIT_LINES)   // full: the oldest one goes away
    {
        for (int i = 1; i < OBIT_LINES; i++)
        {
            gObitText[i - 1] = gObitText[i];
            gObitTime[i - 1] = gObitTime[i];
        }
        gObitCount--;
    }
    gObitText[gObitCount] = line;
    gObitTime[gObitCount] = SDL_GetTicks();
    gObitCount++;
}

// Paso K4-56a: gives line i. False if it does not exist or is older than 5 seconds.
bool NetTest_GetObituary(int i, std::string& text)
{
    if (i < 0 || i >= gObitCount || SDL_GetTicks() - gObitTime[i] > 5000)
        return false;
    text = gObitText[i];
    return true;
}

// Paso K4-56a: Server: remember who shot this player (just before NetTest_TrackDeath sees him dead)
static int gObitKiller[8] = {-1, -1, -1, -1, -1, -1, -1, -1};
void NetTest_SetKiller(int victim, int killer)
{
    if (victim >= 0 && victim < 8)
        gObitKiller[victim] = killer;
}

// Paso K4-57a: who shot this player just now (-1 = nobody)
int NetTest_GetKiller(int victim)
{
    return (victim >= 0 && victim < 8) ? gObitKiller[victim] : -1;
}

// Paso K4-56a: Server: call it every frame for each Keen. When he dies, everybody gets the obituary.
extern bool DEATHMATCH;
void NetTest_TrackDeath(int slot, bool dead)
{
    static bool wasDead[8] = {false};
    if (gServer == nullptr || slot < 0 || slot >= 8)
        return;
    if (DEATHMATCH && dead && !wasDead[slot])
    {
        const int killer = gObitKiller[slot];
        const std::string text = (killer >= 0 && killer < 8 && killer != slot)
            ? NetTest_GetPlayerName(killer) + " KILLED " + NetTest_GetPlayerName(slot)
            : NetTest_GetPlayerName(slot) + " SUICIDED";
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Obituary: " + text + "\n");
        NetTest_AddObituary(text);
        const std::string msg = "b" + text;   // 'b', then the letters
        enet_host_broadcast(gServer, 0,
            enet_packet_create(msg.data(), msg.size(), ENET_PACKET_FLAG_RELIABLE));
    }
    wasDead[slot] = dead;
    gObitKiller[slot] = -1;
}

// Paso 212: total lines since the game started (when it goes up, a new message arrived)
int NetTest_GetChatTotal()
{
    return gChatTotal;
}

// Paso 203: how many chat lines are saved (0 to 8)
int NetTest_GetChatCount()
{
    return gChatCount;
}

// Paso 203: gives line i (0 = oldest) and how many milliseconds ago it arrived
bool NetTest_GetChatLine(int i, std::string& text, Uint32& ageMs)
{
    if (i < 0 || i >= gChatCount)
        return false;
    text = gChatText[i];
    ageMs = SDL_GetTicks() - gChatTime[i];
    return true;
}

// Paso CHA1: the only chat line on the screen, at the bottom. If several arrive together they take turns,
// so "RANZOU WINS THE ROUND" can be read before "NEXT MAP". False = nothing to show now.
bool NetTest_GetChatNow(std::string& text)
{
    if (gServer == nullptr && gClient == nullptr)
        return false;             // Paso OFF1: the last words of the server do not follow us to a local game
    static int shown = -1;        // which line (counted since the game started)
    static Uint32 shownAt = 0;
    const size_t WIDTH = 38;      // letters that fit on the screen
    const Uint32 now = SDL_GetTicks();
    const int first = gChatTotal - gChatCount;   // the oldest one that we still have

    // A long line slides to its end: it needs more time
    auto extraTime = [&](const std::string& line)
    {
        return (line.size() > WIDTH) ? Uint32(line.size() - WIDTH) * 100 + 1000 : 0;
    };

    bool valid = (shown >= first && shown < gChatTotal);
    const int waiting = gChatTotal - 1 - std::max(shown, first - 1);
    if (waiting > 0)
    {
        const Uint32 least = (waiting > 3) ? 1000 : 2500;
        if (!valid || now - shownAt >= least + extraTime(gChatText[shown - first]))
        {
            shown = std::max(shown + 1, first);
            while (shown < gChatTotal - 1 && now - gChatTime[shown - first] > 15000)
                shown++;          // too old: it arrived while there was a menu or a loading screen
            shownAt = now;
            valid = true;
        }
    }
    if (!valid || now - gChatTime[shown - first] > 60000)
        return false;

    const std::string& line = gChatText[shown - first];
    const Uint32 age = now - shownAt;
    if (age >= 7000 + extraTime(line))
        return false;
    size_t start = 0;
    if (line.size() > WIDTH && age > 1000)
        start = std::min(line.size() - WIDTH, size_t((age - 1000) / 100));
    text = line.substr(start, WIDTH);
    return true;
}

std::string NetTest_GetPlayerName(int slot);  // lives at the end of this file

// Paso 202: Server: sends a chat phrase to everyone: 'M', who spoke, then the letters
static void NetTest_BroadcastChat(int slot, const std::string& text)
{
    gLogging.textOut(FONTCOLORS::GREEN,
        "[NET] Chat: " + NetTest_GetPlayerName(slot) + ": " + text + "\n");
    NetTest_ServerLog("CHAT " + NetTest_GetPlayerName(slot) + ": " + text);  // Paso 113b
    NetTest_ConsoleEvent("CHAT " + NetTest_GetPlayerName(slot) + ": " + text);  // Paso CON1
    NetTest_AddChatLine(NetTest_GetPlayerName(slot) + ": " + text);  // Paso 203
    if (gServer == nullptr || gServer->connectedPeers == 0)
        return;  // Nobody else to tell
    std::string msg = "M";
    msg.push_back((char)slot);
    msg += text;
    ENetPacket* packet = enet_packet_create(msg.data(), msg.size(),
                                            ENET_PACKET_FLAG_RELIABLE);
    enet_host_broadcast(gServer, 0, packet);
}

// Paso 208: Server: true while a player is being kicked (so we don't also say LEFT)
static bool gKickedNow[8] = {false};

// Paso 208: Server: an automatic notice for everyone, like "PLEPLE JOINED"
// It travels as 'M' with the special number 255 = "the server says it"
static void NetTest_ServerNotice(const std::string& text)
{
    if (gServer == nullptr)
        return;  // Only the server gives notices
    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Notice: " + text + "\n");
    NetTest_ServerLog("NOTICE: " + text);  // Paso 113b
    NetTest_ConsoleEvent(text);  // Paso CON1: joined, left, new name, kicked, banned, votes, who won...
    NetTest_AddChatLine("* " + text);
    if (gServer->connectedPeers == 0)
        return;  // Nobody else to tell
    std::string msg = "M";
    msg.push_back((char)255);
    msg += text;
    ENetPacket* packet = enet_packet_create(msg.data(), msg.size(),
                                            ENET_PACKET_FLAG_RELIABLE);
    enet_host_broadcast(gServer, 0, packet);
}

// Paso 209: other files (like CHUD.cpp) can give a server notice through this
void NetTest_Notice(const std::string& text)
{
    NetTest_ServerNotice(text);  // Does nothing if we are not the server
}
// Paso 210-211: Server: anti-spam memory for each player
static Uint32 gChatTimes[8][3] = {{0}};  // When the last 3 accepted messages were sent (0 = oldest)
static std::string gChatLast[8];          // Last phrase of each player
static int gChatRepeats[8] = {0};         // How many times in a row that phrase was sent

// Paso 210-211: returns "" if the phrase is OK, or the warning for that player
static std::string NetTest_CheckSpam(int slot, const std::string& text)
{
    if (slot < 0 || slot >= 8)
        return "";
    if (!text.empty() && text[0] == '!')
        return "";  // Paso 425g: "!" commands are not chat (votes have their own 1 minute limit)
    const Uint32 now = SDL_GetTicks();
    if (gChatTimes[slot][0] != 0 && now - gChatTimes[slot][0] < 5000)
        return "WAIT A MOMENT";   // Paso 210: already 3 messages in less than 5 seconds
    if (text == gChatLast[slot] && gChatRepeats[slot] >= 2)
        return "STOP REPEATING";  // Paso 211: same phrase a third time in a row
    // Accepted: remember it
    gChatTimes[slot][0] = gChatTimes[slot][1];
    gChatTimes[slot][1] = gChatTimes[slot][2];
    gChatTimes[slot][2] = now;
    if (text == gChatLast[slot])
        gChatRepeats[slot]++;
    else
    {
        gChatLast[slot] = text;
        gChatRepeats[slot] = 1;
    }
    return "";
}

// Paso 210: Server: a notice for one player only (the host just sees it on its own screen)
static void NetTest_PrivateNotice(int slot, ENetPeer* peer, const std::string& text)
{
    gLogging.textOut(FONTCOLORS::GREEN,
    "[NET] Warning to " + NetTest_GetPlayerName(slot) + ": " + text + "\n");  // Paso 213
    if ((slot == 0 && !gDedicated) || peer == nullptr)  // Paso 111h
    {
        NetTest_AddChatLine("* " + text);  // The host: show it here
        return;
    }
    std::string msg = "M";
    msg.push_back((char)255);
    msg += text;
    ENetPacket* packet = enet_packet_create(msg.data(), msg.size(),
                                            ENET_PACKET_FLAG_RELIABLE);
    enet_peer_send(peer, 0, packet);
}

// Paso 421a: Server: the map vote that is running now
extern bool DEATHMATCH;        // lives in CPlayGameLevel.cpp
extern int gDMLevel;           // lives in CPlayGameVorticon.cpp (current Deathmatch map)
extern int gCycleNextLevel;    // lives in CPlayGameLevel.cpp
extern Uint32 gCycleAt;        // lives in CPlayGameLevel.cpp
static int    gVoteLevel = 0;          // Level being voted (0 = no vote now)
static Uint32 gVoteEnd = 0;            // When the vote ends
static int    gVoteCaller = -1;        // Player who started it
static int8_t gVoteChoice[8] = {0};    // Each player: 0 = has not voted, 1 = YES, 2 = NO
static Uint32 gVoteLastStart[8] = {0}; // Paso 423a: when each player last started a vote
static int gServerGameLevel = 0;  // Paso 425a: level the server is on now (80 = world map)
bool gCoopRestart = false;        // Paso 425a: CO-OP: true = everyone back to the world map (CPlayGameLevel.cpp reads it)

// Paso 424a: Server: what a settings vote changes ("" = it is a map vote)
static std::string gVoteSetting;  // "fraglimit", "timelimit" or "lives"
static std::string gVoteValue;    // Like "20"

static Uint32 gUpdateAskAt = 0;   // Paso UPD5: dedicated: when to ask GitHub for a new version

// Paso K4-74a: dedicated: change between Deathmatch and CO-OP (vote or MODE command)
static std::string gModeChangeTo;    // "dm" or "coop" ("" = no change waiting)
static Uint32      gModeChangeAt = 0;
static void NetTest_ConsolePrint(const std::string& text);  // lives further down
static bool NetTest_LevelData(int level, std::string& data);  // Paso K4-74b: lives further down

// Paso K4-74a: Server: the mode in "dm"/"coop" form ("" = unknown word). "text" comes in capitals
static std::string NetTest_ModeFromText(const std::string& text)
{
    if (text == "DM" || text == "DEATHMATCH")
        return "dm";
    if (text == "COOP" || text == "CO-OP")
        return "coop";
    return "";
}

// Paso K4-74a: Server: why we cannot change to that mode now ("" = we can)
static std::string NetTest_ModeProblem(const std::string& mode)
{
    if (!gDedicated)
        return "MODE VOTES ONLY WORK ON DEDICATED SERVERS";
    if ((mode == "dm") == DEATHMATCH)
        return "THE SERVER IS ALREADY IN THAT MODE";
    if (mode == "coop")
        for (int s = 4; s < 8; s++)
            if (gSlotUsed[s])
                return "CO-OP IS ONLY FOR PLAYERS 1 TO 4";
    // Paso K4-74b + K4-78a: a folder with only Deathmatch maps can't play CO-OP
    if (mode == "coop" && NetTest_OnlyDeathmatch())
        return "THESE MAPS ARE ONLY FOR DEATHMATCH";
    return "";
}

// Paso K4-74a: asked by GalaxyEngine.cpp and VorticonEngine.cpp: true once, when it is time to start the other mode
bool NetTest_TakeModeChange()
{
    if (gModeChangeTo.empty() || SDL_GetTicks() < gModeChangeAt)
        return false;
    const std::string mode = gModeChangeTo;
    gModeChangeTo.clear();
    const std::string problem = NetTest_ModeProblem(mode);   // somebody may have joined meanwhile
    if (!problem.empty())
    {
        NetTest_ServerNotice("MODE CHANGE CANCELLED: " + problem);
        return false;
    }
    gCfgMode = mode;   // only in memory: server.cfg is not changed
    NetTest_ServerLog("MODE: now " + mode);
    return true;
}

// Paso K4-73a: Server: the player that a kick vote wants out (-1 = none), and its connection
static int      gVoteTarget = -1;
static uint32_t gVoteTargetId = 0;   // So we never kick someone else who took that place later
static void NetTest_KickPeer(ENetPeer* peer, const std::string& reason);  // lives further down

// Paso K4-73a: Server: the connection of player "slot" (nullptr = not here, or it is the host)
static ENetPeer* NetTest_PeerOfSlot(int slot)
{
    if (gServer == nullptr || slot < 0 || slot >= 8 || !gSlotUsed[slot])
        return nullptr;
    for (size_t p = 0; p < gServer->peerCount; p++)
        if (gServer->peers[p].state == ENET_PEER_STATE_CONNECTED && (int)(intptr_t)gServer->peers[p].data == slot)
            return &gServer->peers[p];
    return nullptr;
}

// Paso K4-73a: Server: finds a player by name (or by its first letters). "who" comes in capitals.
// Returns -1 = nobody has that name, -2 = more than one player fits
static int NetTest_FindPlayerByName(const std::string& who)
{
    if (who.empty())
        return -1;
    int found = -1, fits = 0;
    int same = -1, sameCount = 0;
    for (int s = 0; s < 8; s++)
    {
        if (!gSlotUsed[s])
            continue;
        std::string name = NetTest_GetPlayerName(s);
        for (char& c : name)
            c = (char)toupper((unsigned char)c);
        if (name == who)
        {
            same = s;
            sameCount++;
        }
        if (name.rfind(who, 0) == 0)
        {
            found = s;
            fits++;
        }
    }
    if (sameCount == 1)
        return same;  // The whole name wins over the first letters
    if (fits > 1)
        return -2;
    return found;
}

// Paso 603a: Server: true if another player or spectator already uses this name.
// mySlot / mySeat = who is asking, so nobody clashes with its own name (-1 = nobody)
static bool NetTest_NameIsUsed(const std::string& name, int mySlot, int mySeat)
{
    for (int s = 0; s < 8; s++)
        if (s != mySlot && gSlotUsed[s] && gNetNames[s] == name)
            return true;
    if (gServer == nullptr)
        return false;
    for (int p = 0; p < (int)gServer->peerCount && p < 12; p++)
        if (p != mySeat && gServer->peers[p].state == ENET_PEER_STATE_CONNECTED &&
            (int)(intptr_t)gServer->peers[p].data == NET_SPECTATOR_SLOT && gPeerNames[p] == name)
            return true;
    return false;
}

// Paso 603a: Server: no two equal names: the second PLAYER becomes PLAYER2, then PLAYER3...
// Without this, a player could copy a name to be safe from "!vote kick"
static std::string NetTest_UniqueName(const std::string& name, int mySlot, int mySeat)
{
    if (name.empty() || !NetTest_NameIsUsed(name, mySlot, mySeat))
        return name;
    for (int n = 2; n < 100; n++)  // Never more than 20 people here: a free number always exists
    {
        const std::string number = std::to_string(n);
        const std::string tryName = name.substr(0, 12 - number.size()) + number;  // 12 letters at most
        if (!NetTest_NameIsUsed(tryName, mySlot, mySeat))
            return tryName;
    }
    return name;
}

// Paso 424a: true if this value is allowed for this setting (same limits as server.cfg and the menu)
static bool NetTest_VoteValueOk(const std::string& name, const std::string& v)
{
    const bool isNumber = !v.empty() && v.find_first_not_of("0123456789") == std::string::npos;
    const int n = isNumber ? std::atoi(v.c_str()) : -1;
    if (name == "fraglimit")
        return isNumber && n >= 0 && n <= 100;
    if (name == "timelimit")
        return isNumber && n >= 0 && n <= 60;
    if (name == "lives")
        return v == "0" || v == "1" || v == "3" || v == "5" || v == "9";
    return false;
}

// Paso 421a + 424b + 425c: Server: a player wrote "!vote ..." (arg = what comes after VOTE, in capitals)
// Deathmatch maps: "MAP 5", "NEXT". Settings (dedicated only, used from the next map): "FRAGLIMIT 20", "TIMELIMIT 10", "LIVES 3"
// CO-OP: "RESTART" = everyone goes back to the world map (nobody loses a life)
static void NetTest_StartVote(int slot, ENetPeer* peer, std::string arg)
{
    while (!arg.empty() && arg[0] == ' ')
        arg.erase(0, 1);
    while (!arg.empty() && arg.back() == ' ')
        arg.pop_back();
    const bool gameRunning = gServerKeensTime != 0 && SDL_GetTicks() - gServerKeensTime < 3000;
    if (!gameRunning)
    {
        NetTest_PrivateNotice(slot, peer, "VOTES WORK DURING A GAME");  // Paso 425c
        return;
    }
    if (gVoteLevel != 0)
    {
        NetTest_PrivateNotice(slot, peer, "A VOTE IS ALREADY RUNNING");
        return;
    }
    // Paso 423b: each player may start a vote only once per minute (no vote spam)
    if (slot >= 0 && slot < 8 && gVoteLastStart[slot] != 0 && SDL_GetTicks() - gVoteLastStart[slot] < 60000)
    {
        const Uint32 left = (60000 - (SDL_GetTicks() - gVoteLastStart[slot])) / 1000 + 1;
        NetTest_PrivateNotice(slot, peer, "WAIT " + std::to_string(left) + " SEC TO START ANOTHER VOTE");
        return;
    }
    int level = -1;                // Map vote: the level (-1 = not a map vote)
    std::string setting, value;    // Settings vote
    int target = -1;               // Paso K4-73a: kick vote: who
    std::string mode;              // Paso K4-74a: mode vote: "dm" or "coop"
    if (arg == "KICK" || arg.rfind("KICK ", 0) == 0)
    {
        // Paso K4-73a: works in Deathmatch and in CO-OP
        std::string who = arg.substr(4);
        while (!who.empty() && who[0] == ' ')
            who.erase(0, 1);
        if (who.empty())
        {
            NetTest_PrivateNotice(slot, peer, "USE !VOTE KICK NAME");
            return;
        }
        target = NetTest_FindPlayerByName(who);
        if (target == -2)
        {
            NetTest_PrivateNotice(slot, peer, "MORE THAN ONE PLAYER FITS THAT NAME");
            return;
        }
        if (target < 0)
        {
            NetTest_PrivateNotice(slot, peer, "NO PLAYER HAS THAT NAME");
            return;
        }
        if (target == slot)
        {
            NetTest_PrivateNotice(slot, peer, "YOU CANNOT KICK YOURSELF");
            return;
        }
        ENetPeer* targetPeer = NetTest_PeerOfSlot(target);
        if (targetPeer == nullptr)
        {
            NetTest_PrivateNotice(slot, peer, "THE HOST CANNOT BE KICKED");
            return;
        }
        int players = 0;
        for (int s = 0; s < 8; s++)
            if (gSlotUsed[s])
                players++;
        if (players < 3)  // With two players, one alone could throw out the other
        {
            NetTest_PrivateNotice(slot, peer, "KICK VOTES NEED 3 PLAYERS");
            return;
        }
        gVoteTargetId = targetPeer->connectID;
        setting = "kick";
        value = NetTest_GetPlayerName(target);
    }
    else if (arg == "MODE" || arg.rfind("MODE ", 0) == 0)
    {
        // Paso K4-74a: works in Deathmatch and in CO-OP
        std::string wanted = arg.substr(4);
        while (!wanted.empty() && wanted[0] == ' ')
            wanted.erase(0, 1);
        mode = NetTest_ModeFromText(wanted);
        const std::string problem = mode.empty() ? std::string("USE !VOTE MODE DM OR !VOTE MODE COOP")
                                                 : NetTest_ModeProblem(mode);
        if (!problem.empty())
        {
            NetTest_PrivateNotice(slot, peer, problem);
            return;
        }
        setting = "mode";
        value = mode;
    }
    else if (!DEATHMATCH)
    {
        // Paso 425c: CO-OP only has "!vote restart", and only inside a level
        if (arg != "RESTART")
        {
            NetTest_PrivateNotice(slot, peer, "IN CO-OP: !VOTE RESTART, KICK NAME, MODE DM");
            return;
        }
        if (gServerGameLevel <= 0 || gServerGameLevel == 80)  // 80 = world map
        {
            NetTest_PrivateNotice(slot, peer, "RESTART WORKS INSIDE A LEVEL");
            return;
        }
        setting = "restart";
    }
    else if (arg == "RESTART")
    {
        NetTest_PrivateNotice(slot, peer, "RESTART IS ONLY FOR CO-OP");  // Paso 425c
        return;
    }
    else if (arg == "NEXT")
    {
        level = NetTest_NextCycleLevel(gDMLevel);
        if (level <= 0)
        {
            NetTest_PrivateNotice(slot, peer, "THIS SERVER HAS NO MAP CYCLE");
            return;
        }
    }
    else if (arg.rfind("MAP", 0) == 0)
    {
        const int wanted = std::atoi(arg.substr(3).c_str());
        const std::vector<int> found = NetTest_ListLevels();  // Only levels this game really has
        if (std::find(found.begin(), found.end(), wanted) != found.end())
            level = wanted;
        if (level <= 0)
        {
            NetTest_PrivateNotice(slot, peer, "THAT MAP DOES NOT EXIST HERE");
            return;
        }
    }
    else
    {
        // Paso 424b: a setting, like "FRAGLIMIT 20"
        const size_t space = arg.find(' ');
        setting = arg.substr(0, space);
        value = (space == std::string::npos) ? "" : arg.substr(space + 1);
        for (char& c : setting)
            c = (char)tolower((unsigned char)c);
        if (setting == "liveslimit")
            setting = "lives";
        if (!NetTest_VoteValueOk(setting, value))
        {
            NetTest_PrivateNotice(slot, peer, "WRONG VOTE. TYPE !HELP");
            return;
        }
        if (!gDedicated)
        {
            NetTest_PrivateNotice(slot, peer, "SETTING VOTES ONLY WORK ON DEDICATED SERVERS");
            return;
        }
    }
    gVoteLevel = (level > 0) ? level : -1;  // -1 = settings vote (still "a vote is running")
    if (setting == "restart")
        gVoteLevel = -2;                    // Paso 425c: -2 = CO-OP restart vote
    if (target >= 0)
        gVoteLevel = -3;                    // Paso K4-73a: -3 = kick vote
    if (!mode.empty())
        gVoteLevel = -4;                    // Paso K4-74a: -4 = mode vote
    gVoteTarget = target;
    gVoteSetting = (level > 0) ? "" : setting;
    gVoteValue = value;
    gVoteEnd = SDL_GetTicks() + 30000;  // 30 seconds to vote
    gVoteCaller = slot;
    gVoteLastStart[slot] = SDL_GetTicks();  // Paso 423c
    for (int i = 0; i < 8; i++)
        gVoteChoice[i] = 0;
    gVoteChoice[slot] = 1;  // The one who asked votes YES
    std::string what = "MAP " + std::to_string(level);
    if (gVoteLevel == -2)
        what = "TO RESTART LEVEL " + std::to_string(gServerGameLevel);  // Paso 425c
    else if (gVoteLevel == -3)
        what = "TO KICK " + value;  // Paso K4-73a
    else if (gVoteLevel == -4)
        what = (value == "dm") ? "DEATHMATCH" : "CO-OP";  // Paso K4-74a
    else if (level <= 0)
    {
        what = setting + " " + value;
        for (char& c : what)
            c = (char)toupper((unsigned char)c);
    }
    NetTest_ServerNotice(NetTest_GetPlayerName(slot) + " WANTS " + what + ": !YES OR !NO (30 SEC)");
}

// Paso 421b + 422a + 424c + 425d: Server: counts the running vote (called every frame)
// Only connected players count. More than half say YES = it passes.
static void NetTest_VoteTick()
{
    if (gVoteLevel == 0)
        return;  // No vote now
    int players = 0, yes = 0, no = 0;
    for (int s = 0; s < 8; s++)
    {
        if (!gSlotUsed[s])
        {
            gVoteChoice[s] = 0;  // Not connected (or left): no vote
            continue;
        }
        if (gVoteLevel == -3 && s == gVoteTarget)
            continue;  // Paso K4-73a: the player to kick does not vote
        players++;
        if (gVoteChoice[s] == 1)
            yes++;
        else if (gVoteChoice[s] == 2)
            no++;
    }
    const bool gameRunning = gServerKeensTime != 0 && SDL_GetTicks() - gServerKeensTime < 3000;
    const bool restartVote = (gVoteLevel == -2);  // Paso 425d
    const bool kickVote = (gVoteLevel == -3);     // Paso K4-73a
    ENetPeer* targetPeer = kickVote ? NetTest_PeerOfSlot(gVoteTarget) : nullptr;
    if (kickVote && (targetPeer == nullptr || targetPeer->connectID != gVoteTargetId))
    {
        NetTest_ServerNotice("VOTE CANCELLED: " + gVoteValue + " IS NOT HERE");  // Paso K4-73a
        gVoteLevel = 0;
    }
    else if (!gameRunning || (restartVote && (DEATHMATCH || gServerGameLevel == 80 || gServerGameLevel <= 0))
        || (!restartVote && !kickVote && gVoteLevel != -4 && !DEATHMATCH))
    {
        NetTest_ServerNotice("VOTE CANCELLED");  // The game ended, or the players already left the level
        gVoteLevel = 0;
    }
    else if (players > 0 && yes * 2 > players)
    {
        if (kickVote)  // Paso K4-73a
        {
            NetTest_ConsoleEvent("VOTE PASSED: KICK " + gVoteValue);   // Paso CON1
            NetTest_ServerLog("VOTE PASSED: kick " + gVoteValue
                + " (" + std::to_string(yes) + " yes of " + std::to_string(players) + ")");
            NetTest_KickPeer(targetPeer, "KICKED BY VOTE");
        }
        else if (gVoteLevel == -4)  // Paso K4-74a: GalaxyEngine.cpp starts the other mode
        {
            gModeChangeTo = gVoteValue;
            gModeChangeAt = SDL_GetTicks() + 3000;
            NetTest_ServerNotice(std::string("VOTE PASSED: ") + (gVoteValue == "dm" ? "DEATHMATCH" : "CO-OP") + " IN 3 SECONDS");
            NetTest_ServerLog("VOTE PASSED: mode " + gVoteValue
                + " (" + std::to_string(yes) + " yes of " + std::to_string(players) + ")");
        }
        else if (restartVote)  // Paso 425d: CO-OP: CPlayGameLevel.cpp sends everyone back to the world map
        {
            gCoopRestart = true;
            NetTest_ServerNotice("VOTE PASSED: BACK TO THE WORLD MAP");
            NetTest_ServerLog("VOTE PASSED: restart level " + std::to_string(gServerGameLevel)
                + " (" + std::to_string(yes) + " yes of " + std::to_string(players) + ")");
        }
        else if (gVoteLevel > 0)  // Map vote
        {
            NetTest_ServerNotice("VOTE PASSED: MAP " + std::to_string(gVoteLevel) + " IN 3 SECONDS");
            NetTest_ServerLog("VOTE PASSED: map " + std::to_string(gVoteLevel)
                + " (" + std::to_string(yes) + " yes of " + std::to_string(players) + ")");
            gCycleNextLevel = gVoteLevel;          // Same as the MAP command of the console
            gCycleAt = SDL_GetTicks() + 3000;
        }
        else  // Paso 424c: settings vote: saved, used from the next map (like the console commands)
        {
            NetTest_SetDMOption(gVoteSetting, gVoteValue);
            std::string what = gVoteSetting + " " + gVoteValue;
            for (char& c : what)
                c = (char)toupper((unsigned char)c);
            NetTest_ServerNotice("VOTE PASSED: " + what + " FROM THE NEXT MAP");
            NetTest_ServerLog("VOTE PASSED: " + gVoteSetting + " " + gVoteValue
                + " (" + std::to_string(yes) + " yes of " + std::to_string(players) + ")");
        }
        gVoteLevel = 0;
    }
    else if (no * 2 >= players)
    {
        NetTest_ServerNotice("VOTE FAILED: " + std::to_string(no) + " SAID NO");  // YES cannot win anymore
        gVoteLevel = 0;
    }
    else if ((int32_t)(SDL_GetTicks() - gVoteEnd) >= 0)
    {
        NetTest_ServerNotice("VOTE FAILED: TIME IS UP");
        gVoteLevel = 0;
    }
}

// Paso 420a: Server: chat phrases that start with "!" are commands, like "!vote map 5".
// Returns true if it was a command (then it is NOT shown to everyone as normal chat).
static bool NetTest_ChatCommand(int slot, ENetPeer* peer, const std::string& text)
{
    if (text.empty() || text[0] != '!')
        return false;  // Normal chat
    std::string cmd = text.substr(1);
    for (char& c : cmd)
        c = (char)toupper((unsigned char)c);
    // Paso K4-75c: the server has the votes turned off
    if (!gVotesOn && (cmd == "HELP" || cmd == "YES" || cmd == "NO" || cmd.rfind("VOTE", 0) == 0))
    {
        NetTest_PrivateNotice(slot, peer, "VOTES ARE OFF ON THIS SERVER");
        return true;
    }
    if (cmd == "HELP")
    {
        if (!DEATHMATCH)  // Paso 425e: CO-OP has its own help
        {
            NetTest_PrivateNotice(slot, peer, "!VOTE RESTART   !VOTE KICK NAME   !YES   !NO");
            NetTest_PrivateNotice(slot, peer, "!VOTE MODE DM");  // Paso K4-74a
        }
        else
        {
            NetTest_PrivateNotice(slot, peer, "!VOTE MAP N   !VOTE NEXT   !YES   !NO");
            NetTest_PrivateNotice(slot, peer, "!VOTE FRAGLIMIT N / TIMELIMIT N / LIVES N");  // Paso 424d
            NetTest_PrivateNotice(slot, peer, NetTest_OnlyDeathmatch() ? "!VOTE KICK NAME"   // Paso K4-78a
                                              : "!VOTE KICK NAME   !VOTE MODE COOP");  // Paso K4-73a
        }
    }
    else if (cmd.rfind("VOTE", 0) == 0)
        NetTest_StartVote(slot, peer, cmd.substr(4));  // Paso 421c
    else if (cmd == "YES" || cmd == "NO")  // Paso 422b
    {
        if (gVoteLevel == 0)
            NetTest_PrivateNotice(slot, peer, "NO VOTE IS RUNNING");
        else if (gVoteLevel == -3 && slot == gVoteTarget)
            NetTest_PrivateNotice(slot, peer, "YOU CANNOT VOTE ABOUT YOURSELF");  // Paso K4-73a
        else if (slot >= 0 && slot < 8)
        {
            gVoteChoice[slot] = (cmd == "YES") ? 1 : 2;
            NetTest_PrivateNotice(slot, peer, "YOU VOTED " + cmd);
            int yes = 0, no = 0;
            for (int s = 0; s < 8; s++)
                if (gSlotUsed[s])
                {
                    yes += (gVoteChoice[s] == 1);
                    no += (gVoteChoice[s] == 2);
                }
            const std::string voted = NetTest_GetPlayerName(slot) + " VOTED " + cmd + " ("
                + std::to_string(yes) + " YES, " + std::to_string(no) + " NO)";
            NetTest_ServerLog(voted);
            NetTest_ConsoleEvent(voted);   // Paso CON1: only the server sees who voted what
        }
    }
    else
        NetTest_PrivateNotice(slot, peer, "UNKNOWN COMMAND. TYPE !HELP");
    return true;
}

// Paso 194-196: Server: a spectator's phrase, for everyone or only for spectators
// It travels as 'M', 254 (everyone) or 253 (spectators only), name length, name, then the letters
static void NetTest_SpectatorChat(ENetPeer* peer, const std::string& text, bool onlySpecs = false)
{
    if (gServer == nullptr || peer == nullptr)
        return;
    const size_t seat = peer - gServer->peers;
    if (seat >= 12)
        return;
    // Simple anti-spam: one message every 2 seconds per spectator
    static Uint32 lastTime[12] = {0};
    const Uint32 now = SDL_GetTicks();
    if (lastTime[seat] != 0 && now - lastTime[seat] < 2000)
    {
        NetTest_PrivateNotice(NET_SPECTATOR_SLOT, peer, "WAIT A MOMENT");
        return;
    }
    lastTime[seat] = now;
    std::string name = gPeerNames[seat].empty() ? "SPECTATOR" : gPeerNames[seat];
    if (name.size() > 12)
        name.resize(12);
    const std::string line = (onlySpecs ? "(SPEC ONLY) " : "(SPEC) ") + name + ": " + text;
    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Chat: " + line + "\n");
    NetTest_ServerLog("CHAT " + line);  // Paso 113b
    NetTest_ConsoleEvent("CHAT " + line);  // Paso CON1
    if (!onlySpecs)
        NetTest_AddChatLine(line);  // The host sees it here (not the spectators-only ones)
    std::string msg = "M";
    msg.push_back((char)(onlySpecs ? 253 : 254));
    msg.push_back((char)name.size());
    msg += name;
    msg += text;
    for (size_t p = 0; p < gServer->peerCount; p++)
    {
        ENetPeer* other = &gServer->peers[p];
        if (other->state != ENET_PEER_STATE_CONNECTED)
            continue;  // Empty seat
        if (onlySpecs && (int)(intptr_t)other->data != NET_SPECTATOR_SLOT)
            continue;  // Spectators only: players do not get it
        ENetPacket* packet = enet_packet_create(msg.data(), msg.size(),
                                                ENET_PACKET_FLAG_RELIABLE);
        enet_peer_send(other, 0, packet);
    }
}

// Paso 202: Host: its own phrase does not travel, it is shared directly
void NetTest_HostChat(const std::string& raw)
{
    if (gServer == nullptr)
        return;  // Only the host uses this
    const std::string text = NetTest_CleanChat((const uint8_t*)raw.data(), raw.size());
        // Paso 111h: dedicated: the operator speaks as "SERVER", not as player 1
    if (gDedicated)
    {
        if (!text.empty())
            NetTest_ServerNotice("SERVER: " + text);
        return;
    }
    if (!text.empty())
    {
        const std::string warn = NetTest_CheckSpam(0, text);  // Paso 210-211
        if (!warn.empty())
            NetTest_PrivateNotice(0, nullptr, warn);
        else if (!NetTest_ChatCommand(0, nullptr, text))  // Paso 420b: "!" = command, not chat
            NetTest_BroadcastChat(0, text);  // The host is always player 1 (slot 0)
    }
}

// Paso 206: sends what the player wrote; the host shares it directly, a client sends it
void NetTest_Say(const std::string& raw)
{
    if (gServer != nullptr)
        NetTest_HostChat(raw);
    else
        NetTest_SendChat(raw);
}
// Paso 219: Server: a team phrase, only for players of the same team
// It travels as 'M' with 16 + who spoke (16 or more = "team only")
extern bool gTeams;  // lives in CPlayGameLevel.cpp
static void NetTest_TeamChat(int slot, const std::string& text)
{
    if (!gTeams)
    {
        NetTest_BroadcastChat(slot, text);  // No teams: normal chat for everyone
        return;
    }
    const int team = NetTest_GetPlayerTeam(slot);
    const std::string line = "(TEAM) " + NetTest_GetPlayerName(slot) + ": " + text;
    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Team chat: " + line + "\n");
    NetTest_ServerLog("CHAT " + line);  // Paso 113b
    NetTest_ConsoleEvent("CHAT " + line);  // Paso CON1
    if (gDedicated || NetTest_GetPlayerTeam(0) == team)  // Paso 111h: dedicated sees every team
        NetTest_AddChatLine(line);  // The host is on that team: show it here
    if (gServer == nullptr)
        return;
    std::string msg = "M";
    msg.push_back((char)(16 + slot));
    msg += text;
    for (size_t i = 0; i < gServer->peerCount; i++)
    {
        ENetPeer* p = &gServer->peers[i];
        if (p->state != ENET_PEER_STATE_CONNECTED)
            continue;  // Empty seat
        const int s = (int)(intptr_t)p->data;
        if (s < NetTest_FirstClientSlot() || s >= 8 || NetTest_GetPlayerTeam(s) != team)  // Paso 111h
            continue;  // Other team: they don't get it
        ENetPacket* packet = enet_packet_create(msg.data(), msg.size(),
                                                ENET_PACKET_FLAG_RELIABLE);
        enet_peer_send(p, 0, packet);
    }
}

// Paso 219: sends a team phrase; the host shares it directly, a client sends 'Y'
void NetTest_SayTeam(const std::string& raw)
{
    if (gServer != nullptr && gDedicated)
    {
        NetTest_HostChat(raw);  // Paso 111h: the operator has no team: say it as "SERVER"
        return;
    }
    const std::string text = NetTest_CleanChat((const uint8_t*)raw.data(), raw.size());
    if (text.empty())
        return;
    if (gServer != nullptr)
    {
        const std::string warn = NetTest_CheckSpam(0, text);  // Same anti-spam as normal chat
        if (warn.empty())
            NetTest_TeamChat(0, text);
        else
            NetTest_PrivateNotice(0, nullptr, warn);
    }
    else if (gPeer != nullptr && gPeer->state == ENET_PEER_STATE_CONNECTED)
    {
        const std::string msg = "Y" + text;  // 'Y' = team chat, then the letters
        ENetPacket* packet = enet_packet_create(msg.data(), msg.size(),
                                                ENET_PACKET_FLAG_RELIABLE);
        enet_peer_send(gPeer, 0, packet);
    }
}

// Paso 206: cleans a few typed letters but keeps spaces (used while writing)
std::string NetTest_CleanTyped(const std::string& raw)
{
    // An 'x' on each side stops the cleaner from removing spaces at the ends
    const std::string wrapped = "x" + raw + "x";
    const std::string t = NetTest_CleanChat((const uint8_t*)wrapped.data(), wrapped.size());
    if (t.size() < 2)
        return "";
    return t.substr(1, t.size() - 2);
}

// Checks one host's "mailbox" for network events. Never blocks.

// Step 94: adds one game file to a fingerprint (a missing file simply does not count)
static uint32_t NetTest_FileCrc(const std::string& name, uint32_t crc)
{
    std::ifstream file;
    if (!OpenGameFileR(file, getResourceFilename(name, gKeenFiles.gameDir, false, false), std::ios::binary))
        return crc;
    char buf[4096];
    while (file.read(buf, sizeof(buf)) || file.gcount() > 0)
        crc = NetCrc_FromBytes((const unsigned char*)buf, (size_t)file.gcount(), crc);
    return crc;
}

// Paso K4-2a: Galaxy (Keen 4-6): where one level starts inside GAMEMAPS (0 = the level does not exist).
// The table that says it ("MAPHEAD") is a file in mods, or hidden inside the EXE in the original games.
static uint32_t NetTest_GalaxyLevelOffset(int level, unsigned char* magic = nullptr)   // Paso K4-72a: magic = its first 2 bytes
{
    if (level < 0 || level > 99)
        return 0;

    std::vector<unsigned char> head;

    std::ifstream file;
    if (OpenGameFileR(file, getResourceFilename(gKeenFiles.mapheadFilename, gKeenFiles.gameDir, false, false), std::ios::binary))
    {
        // 1) A MAPHEAD file in the game folder (mods)
        head.assign(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
    }
    else
    {
        // 2) Inside the EXE, at the same place the game itself reads it
        CExeFile& exe = gKeenFiles.exeFile;
        const int ep = exe.getEpisode();
        size_t offset = 0;
        if (ep == 4)      offset = 0x24830;
        else if (ep == 5) offset = 0x25990;
        else if (ep == 6) offset = (exe.getEXEVersion() == 150) ? 0x29AE0 : (exe.isDemo() ? 0x1F560 : 0x25080);

        const size_t tableSize = 2 + 4 * 100;  // magic word + 100 level positions
        if (offset == 0 || offset + tableSize > exe.getRawDataSize())
            return 0;
        const unsigned char* p = exe.getRawData() + offset;
        head.assign(p, p + tableSize);
    }

    const size_t pos = 2 + 4 * (size_t)level;  // skip the 2-byte "magic word"
    if (pos + 4 > head.size())
        return 0;
    if (magic != nullptr)
    {
        magic[0] = head[0];
        magic[1] = head[1];
    }
    return (uint32_t)head[pos] | ((uint32_t)head[pos + 1] << 8)
         | ((uint32_t)head[pos + 2] << 16) | ((uint32_t)head[pos + 3] << 24);
}

// Paso K4-72a: Galaxy: one level taken out of GAMEMAPS, as a small file of its own that can travel to a player:
// key of the compression (2 bytes), level card (38), "!ID!" (4), then its 3 planes.
// The positions in the card are changed to positions inside this small file, so the same level always
// gives the same bytes, no matter where it is inside each GAMEMAPS. False = we don't have that level.
static bool NetTest_GalaxyLevelData(int level, std::string& out)
{
    // The last level we prepared is remembered for 10 seconds (it is asked for many times while it is sent)
    static std::string lastKey, lastData;
    static Uint32 lastAt = 0;
    const std::string key = gKeenFiles.gameDir + "|" + std::to_string(level);
    if (key == lastKey && SDL_GetTicks() - lastAt < 10000)
    {
        out = lastData;
        return true;
    }

    unsigned char magic[2] = {0xCD, 0xAB};
    const uint32_t start = NetTest_GalaxyLevelOffset(level, magic);
    if (start == 0)
        return false;
    std::ifstream file;
    if (!OpenGameFileR(file, getResourceFilename(gKeenFiles.gamemapsFilename, gKeenFiles.gameDir, false, false), std::ios::binary))
        return false;

    // Level card: 3 plane positions (4 bytes each), 3 plane sizes (2 bytes each), width, height, name (16)
    unsigned char card[38];
    file.seekg(start, std::ios::beg);
    if (!file.read((char*)card, sizeof(card)))
        return false;

    std::string planes;
    for (int p = 0; p < 3; p++)
    {
        const uint32_t off = (uint32_t)card[p*4] | ((uint32_t)card[p*4 + 1] << 8)
                           | ((uint32_t)card[p*4 + 2] << 16) | ((uint32_t)card[p*4 + 3] << 24);
        const uint16_t len = (uint16_t)(card[12 + p*2] | (card[13 + p*2] << 8));
        if (off == 0 || len == 0)
            return false;   // The game needs the 3 planes
        std::vector<char> buf(len);
        file.clear();
        file.seekg(off, std::ios::beg);
        if (!file.read(buf.data(), len))
            return false;
        const uint32_t newOff = (uint32_t)(2 + sizeof(card) + 4 + planes.size());
        for (int b = 0; b < 4; b++)
            card[p*4 + b] = (unsigned char)(newOff >> (8 * b));
        planes.append(buf.data(), len);
    }
    out.assign((const char*)magic, 2);
    out.append((const char*)card, sizeof(card));
    out += "!ID!";
    out += planes;
    lastKey = key;
    lastData = out;
    lastAt = SDL_GetTicks();
    return true;
}

// Paso K4-3a: Galaxy: fingerprint of one level inside GAMEMAPS (0 = we don't have it)
static uint32_t NetTest_GalaxyLevelCrc(int level)
{
    std::string data;
    if (!NetTest_GalaxyLevelData(level, data))
        return 0;
    const uint32_t crc = NetCrc_FromBytes((const unsigned char*)data.data(), data.size());
    return (crc == 0) ? 1 : crc;  // never 0, because 0 means "we don't have it"
}

// Step 95: level numbers that exist in the current game folder (1-79: not the world map 80 or the title 90)
// Paso K4-50a: Galaxy: true = an original special level (water, ship, high scores), not for Deathmatch.
// Uses the level name stored in GAMEMAPS, so a map pack that renames the level can still use it.
static bool NetTest_GalaxySpecialLevel(int level)
{
    const uint32_t start = NetTest_GalaxyLevelOffset(level);
    if (start == 0)
        return false;
    std::ifstream file;
    if (!OpenGameFileR(file, getResourceFilename(gKeenFiles.gamemapsFilename, gKeenFiles.gameDir, false, false), std::ios::binary))
        return false;
    char card[38] = {};
    file.seekg(start, std::ios::beg);
    if (!file.read(card, sizeof(card)))
        return false;
    std::string name(card + 22, 16);  // the level name: 16 letters after the sizes
    name = name.c_str();              // cut at the first empty letter
        std::string plain;   // Paso K56-1
    for (char c : name)
        if (c != ' ')
            plain += (char)tolower((unsigned char)c);
    return plain == "wellofwishes" || plain == "bwbmegarocket" || plain == "highscores";
}
std::vector<int> NetTest_ListLevels()
{
    std::vector<int> levels;
    
 // Paso K4-2b: Galaxy (Keen 4-6): all levels live inside GAMEMAPS (level 0 is the world map)
    if (gKeenFiles.exeFile.getEpisode() >= 4)
    {
        for (int i = 1; i < 100; i++)
        {
            if (NetTest_GalaxyLevelOffset(i) != 0 && !NetTest_GalaxySpecialLevel(i))  // Paso K4-50a
                levels.push_back(i);
        }

        static bool logged = false;  // write the list only once
        if (!logged)
        {
            logged = true;
            std::string text = "[NET] Galaxy levels found:";
            for (int lv : levels)
                text += " " + std::to_string(lv);
            gLogging.textOut(FONTCOLORS::GREEN, text + "\n");
            char crcText[16];  // Paso K4-3a: test - fingerprint of level 1
            snprintf(crcText, sizeof(crcText), "%08X", (unsigned)NetTest_GalaxyLevelCrc(1));
            gLogging.textOut(FONTCOLORS::GREEN, std::string("[NET] Galaxy level 1 fingerprint: ") + crcText + "\n");
        }
        return levels;
    }
    const std::string ext = ".ck" + std::to_string(gKeenFiles.exeFile.getEpisode());
    for (int i = 1; i < 80; i++)
    {
        const std::string name = std::string("level") + (i < 10 ? "0" : "") + std::to_string(i) + ext;
        std::ifstream file;
        if (OpenGameFileR(file, getResourceFilename(name, gKeenFiles.gameDir, false, false), std::ios::binary))
            levels.push_back(i);
    }
    return levels;
}

// Step 97: fingerprint of one level file (0 = we don't have it)
static uint32_t NetTest_DownloadedCrc(int level);   // Paso K4-72a: lives further down in this file
static uint32_t NetTest_LevelCrc(int level)
{
    if (level <= 0 || level > 99)
        return 0;
    const uint32_t downloaded = NetTest_DownloadedCrc(level);   // Paso K4-72a: client: we play the server's version
    if (downloaded != 0)
        return downloaded;
    if (gKeenFiles.exeFile.getEpisode() >= 4)  // Paso K4-3b: Galaxy keeps its levels inside GAMEMAPS
        return NetTest_GalaxyLevelCrc(level);
    const std::string name = std::string("level") + (level < 10 ? "0" : "") + std::to_string(level)
                           + ".ck" + std::to_string(gKeenFiles.exeFile.getEpisode());
    return NetTest_FileCrc(name, 0);
}
// Paso 123a: file name of one level, like "level05.ck1"
static std::string NetTest_LevelFileName(int level)
{
    return std::string("level") + (level < 10 ? "0" : "") + std::to_string(level)
         + ".ck" + std::to_string(gKeenFiles.exeFile.getEpisode());
}

// Paso K4-72a: the bytes of one level, ready to send or to compare. False = we don't have it.
// Keen 1-3: its level file. Keen 4-6: taken out of GAMEMAPS.
static bool NetTest_LevelData(int level, std::string& data)
{
    data.clear();
    if (gKeenFiles.exeFile.getEpisode() >= 4)
        return NetTest_GalaxyLevelData(level, data);
    std::ifstream file;
    if (!OpenGameFileR(file, getResourceFilename(NetTest_LevelFileName(level), gKeenFiles.gameDir, false, false), std::ios::binary))
        return false;
    data.assign(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
    return true;
}

// Paso 407a: one file of the game folder that a player could download
struct NetFolderFile
{
    std::string name;  // Only the name, like "EGALATCH.CK1"
    uint32_t size;
    uint32_t crc;
};

// Paso 408a: true if this file may travel in a folder download (server and player use the same rule)
static bool NetTest_FolderFileAllowed(const std::string& name)
{
    if (name.empty() || name.size() > 40 || name[0] == '.')
        return false;
    for (char c : name)
        if (!isalnum((unsigned char)c) && c != '.' && c != '_' && c != '-')
            return false;  // Only simple names: no folders, no ".."
    std::string up = name;
    for (char& c : up)
        c = (char)toupper((unsigned char)c);
    if (up.rfind("SAVED", 0) == 0 || up.rfind("SCORES.", 0) == 0 || up.rfind("CTLPANEL.", 0) == 0)
        return false;  // Personal files: saved games, high scores, control settings
    const size_t dot = up.find_last_of('.');
    const std::string ext = (dot == std::string::npos) ? "" : up.substr(dot);
    if (ext == ".BAT" || ext == ".COM" || ext == ".CMD" || ext == ".DLL" || ext == ".SCR" ||
        ext == ".VBS" || ext == ".PS1" || ext == ".LNK")
        return false;  // Programs or shortcuts that Windows could run: never
    if (ext == ".EXE" && up != "KEEN1.EXE" && up != "KEEN4E.EXE")
        return false;  // The only .exe allowed is the game's own data file
    if (ext == ".DOC" || ext == ".FRM" || ext == ".DIZ")
        return false;  // Paso 408c: DOS documents (ordering form, vendor info): the engine never reads them
    return true;
}

// Paso 407a + 408b: Server: the files of our game folder (only the folder itself, no sub-folders).
// Only Keen 1 and Keen 4 (the shareware episodes, free to share). At most 4 MB each and 64 files.
static std::vector<NetFolderFile> NetTest_ListFolderFiles()
{
    std::vector<NetFolderFile> files;
    const int episode = gKeenFiles.exeFile.getEpisode();
    if (episode != 1 && episode != 4)
        return files;  // Paso 408b: Keen 2, 3, 5 and 6 are commercial: never offered
    const std::string folder = GetFullFileName(gKeenFiles.gameDir);
    std::error_code ec;
    for (const auto& entry : std::filesystem::directory_iterator(std::filesystem::u8path(folder), ec))
    {
        if (files.size() >= 64)
            break;
        if (!entry.is_regular_file(ec))
            continue;  // Sub-folders and other things: skip
        const std::string name = entry.path().filename().u8string();
        const uintmax_t size = entry.file_size(ec);
        if (!NetTest_FolderFileAllowed(name) || ec || size == 0 || size > 4000000)
            continue;  // Not allowed, empty or too big: never offer it
        files.push_back({ name, (uint32_t)size, NetCrc_FromFile(entry.path().string()) });
    }
    return files;
}

// Step 92: our own "ID card": mod version, episode, game version and EXE fingerprint
static void NetTest_GetMyIdCard(uint16_t& proto, uint8_t& episode, uint16_t& version, uint32_t& exeCrc)
{
    CExeFile& exe = gKeenFiles.exeFile;
    proto   = NET_PROTOCOL_VERSION;
    episode = (uint8_t)exe.getEpisode();
    version = (uint16_t)exe.getEXEVersion();
    exeCrc  = NetCrc_FromBytes(exe.getRawData(), exe.getRawDataSize());

// Step 94: add the graphics files (they also decide the size of every sprite)
    const std::string ext = ".ck" + std::to_string(episode);
    if (episode >= 4)
    {
        // Paso K4-1: Galaxy (Keen 4-6) keeps all graphics in one file
        exeCrc = NetTest_FileCrc("egagraph" + ext, exeCrc);
    }
    else
    {
        // Vorticon (Keen 1-3): three graphics files
        exeCrc = NetTest_FileCrc("egahead" + ext, exeCrc);
        exeCrc = NetTest_FileCrc("egalatch" + ext, exeCrc);
        exeCrc = NetTest_FileCrc("egasprit" + ext, exeCrc);
    }
}

// Paso 84: name of the game folder, like "keen1dm" (only the last part of the path)
static std::string NetTest_GameFolderName()
{
    std::string dir = gKeenFiles.gameDir;
    while (!dir.empty() && (dir.back() == '/' || dir.back() == '\\'))
        dir.pop_back();
    const size_t pos = dir.find_last_of("/\\");
    if (pos != std::string::npos)
        dir = dir.substr(pos + 1);
    if (dir.size() > 40)
        dir = dir.substr(0, 40);
    return dir;
}

// Step 92: turns an ID card into text for the log, like "proto=1 ep=1 ver=131 exe=1A2B3C4D"
static std::string NetTest_IdCardText(uint16_t proto, uint8_t episode, uint16_t version, uint32_t exeCrc)
{
    char crcText[16];
    snprintf(crcText, sizeof(crcText), "%08X", (unsigned)exeCrc);
    return "proto=" + std::to_string(proto) + " ep=" + std::to_string(episode)
         + " ver=" + std::to_string(version) + " exe=" + crcText;
}

static bool gIdCardSent = false;  // Step 92b: client already sent its ID card
bool gNetGameReady = false;  // Step 94: true once the game finished loading (set in VorticonEngine.cpp)

// Paso 124a: Server: sends the list of its level files: 'A', how many, then for each: level(1), size(4), fingerprint(4)
// peer = one player, or nullptr = everybody
static void NetTest_SendFileList(ENetPeer* peer)
{
    if (gServer == nullptr || !gNetGameReady)
        return;  // No game loaded yet: nothing to list
    std::string msg = "A";
    msg.push_back((char)0);  // How many: filled in at the end
    int count = 0;
    for (int level = 1; level <= 99; level++)
    {
        std::string data;   // Paso K4-72a: works for Keen 4 too
        if (!NetTest_LevelData(level, data))
            continue;  // This game does not have that level
        const uint32_t size32 = (uint32_t)data.size();
        const uint32_t crc = NetCrc_FromBytes((const unsigned char*)data.data(), data.size());
        msg.push_back((char)level);
        msg.append((const char*)&size32, 4);
        msg.append((const char*)&crc, 4);
        count++;
    }
    msg[1] = (char)count;
    ENetPacket* packet = enet_packet_create(msg.data(), msg.size(), ENET_PACKET_FLAG_RELIABLE);
    if (peer != nullptr)
        enet_peer_send(peer, 0, packet);
    else
        enet_host_broadcast(gServer, 0, packet);
}

// Paso 124c: Client: the level files the server has (from its 'A' list)
static int      gSrvFileCount = 0;
static uint8_t  gSrvFileLevel[99] = {0};
static uint32_t gSrvFileSize[99]  = {0};
static uint32_t gSrvFileCrc[99]   = {0};

// Paso 125a: Client: the levels we must download (missing or different from the server)
static bool    gSrvFileListNew = false;  // A new list arrived and was not compared yet
static int     gNeedCount = 0;           // How many levels we need
static uint8_t gNeedLevel[99] = {0};     // Which ones

// Paso 401f: Client: write one line in client_log.txt (next to the exe), only for downloads.
// (CGLog.html is shared when the server runs on the same PC, so lines can get lost there)
static void NetTest_ClientLog(const std::string& text)
{
    static std::string logPath;
    if (logPath.empty())
    {
        char* base = SDL_GetBasePath();
        logPath = std::string(base ? base : "") + "client_log.txt";
        if (base)
            SDL_free(base);
    }
    std::ofstream file(logPath, std::ios::app);
    if (!file)
        return;
    const std::time_t now = std::time(nullptr);
    char stamp[32] = {0};
    std::strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    file << stamp << "  " << text << "\n";
}
// Paso 402a: Client: the folder for downloaded levels: "downloads", next to the exe
static std::string NetTest_CacheFolder()
{
    char* base = SDL_GetBasePath();
    const std::string folder = std::string(base ? base : "") + "downloads";
    if (base)
        SDL_free(base);
    return folder;
}

// Paso 402a: Client: where one downloaded level is kept, like downloads/level05_1A2B3C4D.ck1
// The fingerprint is part of the name, so different versions never overwrite each other.
static std::string NetTest_CachePath(int level, uint32_t crc)
{
    char name[64];
    snprintf(name, sizeof(name), "/level%02d_%08X.ck%d", level, (unsigned)crc,
             (int)gKeenFiles.exeFile.getEpisode());
    return NetTest_CacheFolder() + name;
}

// Paso 401a: Client: the level being downloaded right now
static int         gNeedNext = 0;  // Which one of gNeedLevel comes next
static int         gGetLevel = 0;  // Level being downloaded (0 = none)
static uint32_t    gGetSize  = 0;  // Its size, from the server's list
static uint32_t    gGetCrc   = 0;  // Its fingerprint, from the server's list
static std::string gGetData;       // Bytes received so far

// Paso 401a: Client: asks the server for the next level we need
static void NetTest_RequestNextFile()
{
    while (gNeedNext < gNeedCount)
    {
        const int level = gNeedLevel[gNeedNext++];
        for (int i = 0; i < gSrvFileCount; i++)
        {
            if (gSrvFileLevel[i] != level)
                continue;
            if (gSrvFileSize[i] == 0 || gSrvFileSize[i] > 1000000)
                break;  // Empty or too big (more than 1 MB): skip it, for safety
            gGetLevel = level;
            gGetSize  = gSrvFileSize[i];
            gGetCrc   = gSrvFileCrc[i];
            gGetData.clear();
            uint8_t msg[2] = { 'C', (uint8_t)level };  // 'C' = "send me this level"
            ENetPacket* packet = enet_packet_create(msg, sizeof(msg), ENET_PACKET_FLAG_RELIABLE);
            enet_peer_send(gPeer, 0, packet);
            gLogging.textOut(FONTCOLORS::GREEN, "[NET] Downloading level " + std::to_string(level)
                + " (" + std::to_string(gGetSize) + " bytes)\n");
            NetTest_ClientLog("DOWNLOADING level " + std::to_string(level)
                + " (" + std::to_string(gGetSize) + " bytes)");  // Paso 401f
            return;
        }
    }
}

// Paso 402a: Client: saves the downloaded level in the downloads folder. true = it worked.
// It writes a ".part" file first and renames it at the end, so a half-written file is never used.
static bool NetTest_SaveDownload()
{
    std::error_code ec;
    std::filesystem::create_directories(NetTest_CacheFolder(), ec);  // Does nothing if it already exists
    const std::string path = NetTest_CachePath(gGetLevel, gGetCrc);
    const std::string temp = path + ".part";
    {
        std::ofstream file(temp, std::ios::binary | std::ios::trunc);
        if (!file)
            return false;
        file.write(gGetData.data(), (std::streamsize)gGetData.size());
        if (!file)
            return false;
    }  // The file is closed here
    std::filesystem::remove(path, ec);
    std::filesystem::rename(temp, path, ec);
    return !ec;
}

// Paso 403a: Client: if we downloaded the server's version of this level, its full path
// ("" = not online as a client, or not downloaded: use our own file as always)
std::string NetTest_GetDownloadedLevel(int level)
{
    if (gClient == nullptr || gPeer == nullptr)
        return "";  // Not playing online as a client
    for (int i = 0; i < gSrvFileCount; i++)
    {
        if (gSrvFileLevel[i] != level)
            continue;
        const std::string path = NetTest_CachePath(level, gSrvFileCrc[i]);
        std::ifstream cached(path, std::ios::binary);
        if (!cached)
            return "";
        NetTest_ClientLog("USING downloaded " + path);  // Paso 403c
        return path;
    }
    return "";  // The server does not have this level
}
// Paso K4-72a: Client: fingerprint of the server's version of this level, if we downloaded it (0 = no)
static uint32_t NetTest_DownloadedCrc(int level)
{
    if (gClient == nullptr || gPeer == nullptr)
        return 0;
    for (int i = 0; i < gSrvFileCount; i++)
    {
        if (gSrvFileLevel[i] != level)
            continue;
        std::ifstream cached(NetTest_CachePath(level, gSrvFileCrc[i]), std::ios::binary);
        return cached ? gSrvFileCrc[i] : 0;
    }
    return 0;
}

// Paso 405a: Client: true while there are levels still to download (the game waits for them)
bool NetTest_IsDownloading()
{
    if (gClient == nullptr || gPeer == nullptr || gPeer->state != ENET_PEER_STATE_CONNECTED)
        return false;  // Not connected: nothing will arrive, don't wait
    return gGetLevel != 0 || gNeedNext < gNeedCount || (gSrvFileListNew && gNetGameReady);
}

// Paso 405a: Client: text for the screen, like "DOWNLOADING LEVEL 5 (1 OF 3) 45%"
std::string NetTest_GetDownloadText()
{
    if (gGetLevel == 0 || gGetSize == 0)
        return "PREPARING DOWNLOAD...";
    const int percent = (int)((uint64_t)gGetData.size() * 100 / gGetSize);
    return "DOWNLOADING LEVEL " + std::to_string(gGetLevel) + " (" + std::to_string(gNeedNext)
         + " OF " + std::to_string(gNeedCount) + ") " + std::to_string(percent) + "%";
}

// Paso 401a: Client: the whole level arrived: check its fingerprint
static void NetTest_FinishDownload()
{
    const uint32_t crc = NetCrc_FromBytes((const unsigned char*)gGetData.data(), gGetData.size());
    NetTest_ClientLog("FINISHED level " + std::to_string(gGetLevel) + ": got " + std::to_string(gGetData.size())
        + " of " + std::to_string(gGetSize) + " bytes, fingerprint " + (crc == gGetCrc ? "OK" : "BAD"));  // Paso 401f
    if (gGetData.size() == gGetSize && crc == gGetCrc)
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Level " + std::to_string(gGetLevel)
            + " downloaded OK (" + std::to_string(gGetData.size()) + " bytes)\n");
    else
        gLogging.textOut(FONTCOLORS::RED, "[NET] Level " + std::to_string(gGetLevel)
            + " arrived damaged: ignored\n");
// Paso 402b: a good download is kept in the downloads folder
    if (gGetData.size() == gGetSize && crc == gGetCrc)
        NetTest_ClientLog(NetTest_SaveDownload() ? "SAVED " + NetTest_CachePath(gGetLevel, gGetCrc)
                                                 : "COULD NOT SAVE level " + std::to_string(gGetLevel));
    gGetLevel = 0;
    gGetData.clear();
}

// Paso 125a: Client: compares the server's list with our own level files
static void NetTest_CompareFileList()
{
    gNeedCount = 0;
    NetTest_ClientLog("COMPARING the server's list");  // Paso 401f
    gNeedNext = 0;     // Paso 401b: new list: start again from the first one
    gGetLevel = 0;     // Paso 401b: forget any download that was half done
    gGetData.clear();
    std::string which;
    for (int i = 0; i < gSrvFileCount; i++)
    {
        const int level = gSrvFileLevel[i];
        std::ifstream cached(NetTest_CachePath(level, gSrvFileCrc[i]), std::ios::binary);
        if (cached)
            continue;  // Paso 402c: we downloaded this exact version before
        std::string mine;   // Paso K4-72a: works for Keen 4 too
        if (NetTest_LevelData(level, mine) && mine.size() == gSrvFileSize[i]
            && NetCrc_FromBytes((const unsigned char*)mine.data(), mine.size()) == gSrvFileCrc[i])
            continue;  // Same file as the server: nothing to do
        gNeedLevel[gNeedCount++] = (uint8_t)level;
        which += " " + std::to_string(level);
    }
    if (gNeedCount == 0)
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] All levels match the server\n");
    else
        gLogging.textOut(FONTCOLORS::RED, "[NET] Levels to download: " + std::to_string(gNeedCount)
            + " (" + which.substr(1) + ")\n");
}

// Paso 400a: Server: the level file being sent to each connection seat (0 = none)
static int      gSendLevel[12]  = {0};
static uint32_t gSendOffset[12] = {0};

// Paso DL1: Server: how many pieces of a file this player can take now (see NetPace.h)
static int NetTest_PiecesNow(const ENetPeer* peer, size_t seat, int most)
{
    static NetPace pace[12];
    const int n = pace[seat].piecesNow(peer->connectID, peer->reliableDataInTransit, peer->packetsLost,
                                       peer->roundTripTime, SDL_GetTicks());
    return std::min(n, most);
}

// Paso 400a: Server: sends a few pieces of each requested file (called every frame)
// Piece: 'D', level(1), where it starts(4), then up to 1000 bytes. A piece shorter than 1000 = the last one.
static void NetTest_SendFileChunks()
{
    if (gServer == nullptr)
        return;
    for (size_t seat = 0; seat < gServer->peerCount && seat < 12; seat++)
    {
        if (gSendLevel[seat] == 0)
            continue;  // Nothing to send to this one
        ENetPeer* peer = &gServer->peers[seat];
        std::string data;   // Paso K4-72a: the whole level (Keen 4 takes it out of GAMEMAPS)
        const std::string name = NetTest_LevelFileName(gSendLevel[seat]);
        if (peer->state != ENET_PEER_STATE_CONNECTED || !NetTest_LevelData(gSendLevel[seat], data) ||
            gSendOffset[seat] > data.size())
        {
            gSendLevel[seat] = 0;  // Player gone, or file gone: stop
            continue;
        }
        const int pieces = NetTest_PiecesNow(peer, seat, 4);   // Paso DL1
        for (int k = 0; k < pieces; k++)  // At most 4 pieces per frame, so the game does not slow down
        {
            const size_t n = std::min<size_t>(1000, data.size() - gSendOffset[seat]);
            std::string msg = "D";
            msg.push_back((char)gSendLevel[seat]);
            msg.append((const char*)&gSendOffset[seat], 4);
            msg.append(data, gSendOffset[seat], n);
            ENetPacket* packet = enet_packet_create(msg.data(), msg.size(), ENET_PACKET_FLAG_RELIABLE);
            enet_peer_send(peer, 0, packet);
            gSendOffset[seat] += (uint32_t)n;
            if (n < 1000)
            {
                gLogging.textOut(FONTCOLORS::GREEN, "[NET] Sent " + name + " ("
                    + std::to_string(gSendOffset[seat]) + " bytes)\n");
                NetTest_ServerLog("SENT " + name + " (" + std::to_string(gSendOffset[seat]) + " bytes)");  // Paso 401e
                gSendLevel[seat] = 0;  // That was the last piece
                break;
            }
        }
    }
}

// Paso 409a: Server: the folder files we offered (same order as in the list we sent)
static std::vector<NetFolderFile> gFolderFiles;
static int      gSendFolderIdx[12]    = {0};  // File being sent to each connection seat: number + 1 (0 = none)
static uint32_t gSendFolderOffset[12] = {0};

// Paso 409a: Server: sends a few pieces of each requested folder file (called every frame)
// Piece: 'd', file number(1), where it starts(4), then up to 1000 bytes. Shorter than 1000 = the last one.
static void NetTest_SendFolderChunks()
{
    if (gServer == nullptr)
        return;
    for (size_t seat = 0; seat < gServer->peerCount && seat < 12; seat++)
    {
        const int idx = gSendFolderIdx[seat] - 1;
        if (idx < 0)
            continue;  // Nothing to send to this one
        ENetPeer* peer = &gServer->peers[seat];
        if (peer->state != ENET_PEER_STATE_CONNECTED || idx >= (int)gFolderFiles.size())
        {
            gSendFolderIdx[seat] = 0;  // Player gone, or the list changed: stop
            continue;
        }
        const int pieces = NetTest_PiecesNow(peer, seat, 8);   // Paso DL1
        if (pieces <= 0)
            continue;  // This player's connection is busy: try again in the next frame
        const std::string name = gFolderFiles[idx].name;
        const std::string path = GetFullFileName(gKeenFiles.gameDir) + "/" + name;
        std::ifstream file(std::filesystem::u8path(path), std::ios::binary);
        if (!file)
        {
            gSendFolderIdx[seat] = 0;  // File gone: stop (the player will notice and skip it)
            continue;
        }
        file.seekg(gSendFolderOffset[seat]);
        for (int k = 0; k < pieces; k++)  // At most 8 pieces per frame
        {
            char buf[1000];
            file.read(buf, sizeof(buf));
            const size_t n = (size_t)file.gcount();
            std::string msg = "d";
            msg.push_back((char)idx);
            msg.append((const char*)&gSendFolderOffset[seat], 4);
            msg.append(buf, n);
            ENetPacket* packet = enet_packet_create(msg.data(), msg.size(), ENET_PACKET_FLAG_RELIABLE);
            enet_peer_send(peer, 0, packet);
            gSendFolderOffset[seat] += (uint32_t)n;
            if (n < sizeof(buf))
            {
                NetTest_ServerLog("SENT folder file " + name + " (" + std::to_string(gSendFolderOffset[seat]) + " bytes)");
                gSendFolderIdx[seat] = 0;  // That was the last piece
                break;
            }
        }
    }
}

// Paso 410a: Client: downloading the server's whole game folder
static int gFolderState = 0;  // 0 = nothing, 1 = list asked, 2 = downloading, 3 = done, 4 = failed
static std::string gFolderTarget;               // Folder name we save into, like "keen1dm2"
static std::vector<NetFolderFile> gFolderList;  // The server's files (from its 'a' list)

// Paso 410a: Client: asks the server for the list of its folder. folder = name we will save it under
static void NetTest_StartFolderDownload(const std::string& folder)
{
    if (gPeer == nullptr || gPeer->state != ENET_PEER_STATE_CONNECTED)
        return;
    if (!NetTest_FolderFileAllowed(folder))  // Same safety rule as for files: no slashes, no ".."
    {
        NetTest_ClientLog("FOLDER name not allowed: " + folder);
        gFolderState = 4;
        return;
    }
    gFolderTarget = folder;
    gFolderList.clear();
    gFolderState = 1;
    uint8_t msg[1] = { 'z' };  // 'z' = "send me the list of your folder"
    ENetPacket* packet = enet_packet_create(msg, sizeof(msg), ENET_PACKET_FLAG_RELIABLE);
    enet_peer_send(gPeer, 0, packet);
    NetTest_ClientLog("ASKING for the folder list (it will be saved in games/" + folder + ")");
}

// Paso 411a: Client: the folder file being downloaded now
static int         gFolderNext = 0;      // Which file of gFolderList comes next
static int         gFolderGetIdx = -1;   // File being downloaded (-1 = none)
static std::string gFolderGetData;       // Its bytes received so far
static Uint32      gFolderLastPiece = 0; // When the last piece arrived

// Paso 411a: Client: full path of the folder we download into.
// temp = true: "games/keen1dm2_part" while downloading. It gets its real name only when complete.
static std::string NetTest_FolderPath(bool temp)
{
    return GetWriteFullFileName("games/" + gFolderTarget + (temp ? "_part" : ""), true);
}

// Paso 411a: Client: official game exe files we accept (by fingerprint). Any other exe is refused,
// so a bad server can never put a program on your PC with the game's name.
static bool NetTest_ExeAllowed(uint32_t crc)
{
    const uint32_t allowed[] = {
        0x14C4FF5F,  // KEEN1.EXE v1.31 shareware (51190 bytes)
        0x6646B983,  // Paso K4-72b: KEEN4E.EXE shareware (105108 bytes)
    };
    for (uint32_t a : allowed)
        if (a == crc)
            return true;
    return false;
}

// Paso 411a: Client: something went wrong: stop and throw away the half-downloaded folder
static void NetTest_FolderFailed(const std::string& why)
{
    NetTest_ClientLog("FOLDER FAILED: " + why);
    gFolderState = 4;
    gFolderGetIdx = -1;
    gFolderGetData.clear();
    std::error_code ec;
    std::filesystem::remove_all(std::filesystem::u8path(NetTest_FolderPath(true)), ec);
}

// Paso 411a: Client: all files arrived: give the folder its real name
static void NetTest_FolderDone()
{
    std::error_code ec;
    const std::filesystem::path temp = std::filesystem::u8path(NetTest_FolderPath(true));
    const std::filesystem::path real = std::filesystem::u8path(NetTest_FolderPath(false));
    if (std::filesystem::exists(real, ec))
    {
        NetTest_FolderFailed("games/" + gFolderTarget + " already exists");  // Never overwrite your folders
        return;
    }
    std::filesystem::rename(temp, real, ec);
    if (ec)
    {
        NetTest_FolderFailed("could not rename the folder");
        return;
    }
    gFolderState = 3;
    NetTest_ClientLog("FOLDER DONE: games/" + gFolderTarget);
}

// Paso 411a: Client: asks for the next folder file (or finishes when there are no more)
static void NetTest_RequestNextFolderFile()
{
    if (gFolderNext == 0)
    {
        // First file: start with an empty "_part" folder (removes leftovers of an old try)
        std::error_code ec;
        std::filesystem::remove_all(std::filesystem::u8path(NetTest_FolderPath(true)), ec);
        std::filesystem::create_directories(std::filesystem::u8path(NetTest_FolderPath(true)), ec);
    }
    if (gFolderNext >= (int)gFolderList.size())
    {
        NetTest_FolderDone();
        return;
    }
    gFolderGetIdx = gFolderNext++;
    gFolderGetData.clear();
    gFolderLastPiece = SDL_GetTicks();
    uint8_t msg[2] = { 'c', (uint8_t)gFolderGetIdx };  // 'c' = "send me file number N of your list"
    ENetPacket* packet = enet_packet_create(msg, sizeof(msg), ENET_PACKET_FLAG_RELIABLE);
    enet_peer_send(gPeer, 0, packet);
}

// Paso 411a: Client: one folder file arrived complete: check it and save it in the "_part" folder
static void NetTest_FinishFolderFile()
{
    const NetFolderFile f = gFolderList[gFolderGetIdx];
    const uint32_t crc = NetCrc_FromBytes((const unsigned char*)gFolderGetData.data(), gFolderGetData.size());
    std::string up = f.name;
    for (char& c : up)
        c = (char)toupper((unsigned char)c);
    const bool isExe = up.size() > 4 && up.substr(up.size() - 4) == ".EXE";
    if (gFolderGetData.size() != f.size || crc != f.crc)
    {
        NetTest_FolderFailed(f.name + " arrived damaged");
        return;
    }
    if (isExe && !NetTest_ExeAllowed(crc))
    {
        NetTest_FolderFailed(f.name + " is not an official Keen exe");
        return;
    }
    const std::string path = NetTest_FolderPath(true) + "/" + f.name;
    {
        std::ofstream file(std::filesystem::u8path(path), std::ios::binary | std::ios::trunc);
        file.write(gFolderGetData.data(), (std::streamsize)gFolderGetData.size());
        if (!file)
        {
            NetTest_FolderFailed("could not save " + f.name);
            return;
        }
    }  // The file is closed here
    NetTest_ClientLog("SAVED " + f.name + " (" + std::to_string(f.size) + " bytes)");
    gFolderGetIdx = -1;
    gFolderGetData.clear();
}
// Paso 412a: the game selector asks to download the server's folder.
void NetTest_DownloadServerFolder()
{
    if (gFolderState == 1 || gFolderState == 2)
        return;  // Already downloading
    gFolderNext = 0;
    gFolderGetIdx = -1;
    gFolderGetData.clear();
    gFolderTarget = gServerGameFolder;
    std::error_code ec;
    if (std::filesystem::exists(std::filesystem::u8path(NetTest_FolderPath(false)), ec))
    {
        gFolderState = 3;  // Paso 412f: we already downloaded it before: just use it
        NetTest_ClientLog("FOLDER already here: games/" + gFolderTarget);
        return;
    }
    NetTest_StartFolderDownload(gFolderTarget);
}

// Paso 412e: the player pressed ESC in the game selector: stop and throw away the half folder
void NetTest_CancelFolderDownload()
{
    if (gFolderState == 1 || gFolderState == 2)
        NetTest_FolderFailed("cancelled by the player");
}

// Paso 412a: for the game selector: 0 = nothing, 1 = asking, 2 = downloading, 3 = done, 4 = failed
int NetTest_GetFolderState()
{
    return gFolderState;
}

// Paso 412a: for the game selector: the folder name we save into, like "keen1dm2"
std::string NetTest_GetFolderTarget()
{
    return gFolderTarget;
}

// Paso 412a: for the game selector: text like "DOWNLOADING KEEN1DM2 45%"
std::string NetTest_GetFolderText()
{
    std::string name = gFolderTarget;
    for (char& c : name)
        c = (char)toupper((unsigned char)c);
    if (gFolderState == 1)
        return "ASKING THE SERVER FOR " + name + "...";
    uint32_t total = 0, got = 0;
    for (const NetFolderFile& f : gFolderList)
        total += f.size;
    const int doneFiles = (gFolderGetIdx >= 0) ? gFolderGetIdx : gFolderNext;
    for (int i = 0; i < doneFiles && i < (int)gFolderList.size(); i++)
        got += gFolderList[i].size;
    got += (uint32_t)gFolderGetData.size();
    const int percent = total ? (int)((uint64_t)got * 100 / total) : 0;
    return "DOWNLOADING " + name + " " + std::to_string(percent) + "%";
}

// Paso 88: Server: if our game changed (for example it finished loading), tell everybody: 'H', episode, folder
static void NetTest_SendServerGame()
{
    static std::string lastGameMsg = "H";  // Same as "still loading", so we don't send that at the start
    if (gServer == nullptr)
        return;
    std::string gameMsg = "H";
    gameMsg.push_back((char)(gNetGameReady ? gKeenFiles.exeFile.getEpisode() : 0));
    if (gNetGameReady)
        gameMsg += NetTest_GameFolderName();
    if (gameMsg.size() == 2 && gameMsg[1] == 0)
        gameMsg = "H";  // "Still loading" without a folder name
    if (gameMsg == lastGameMsg)
        return;  // Nothing changed
    lastGameMsg = gameMsg;
    if (gameMsg.size() < 2)
        gameMsg.push_back((char)0);  // Real message is always at least 2 bytes
    ENetPacket* packet = enet_packet_create(gameMsg.data(), gameMsg.size(),
                                            ENET_PACKET_FLAG_RELIABLE);
    enet_host_broadcast(gServer, 0, packet);
    NetTest_SendFileList(nullptr);  // Paso 124b: the game changed: send everybody the new list
}
static int gMapCheckLevel = -1;  // Step 97: Client: last level whose fingerprint we sent (-1 = none)

// Step 92b: Client: sends our ID card: 'V', proto(2), episode(1), version(2), exe fingerprint(4)
static void NetTest_SendIdCard(ENetPeer* peer)
{
    uint16_t proto = 0, version = 0;
    uint8_t episode = 0;
    uint32_t exeCrc = 0;
    NetTest_GetMyIdCard(proto, episode, version, exeCrc);
    uint8_t idMsg[10];
    idMsg[0] = 'V';
    memcpy(idMsg + 1, &proto, 2);
    idMsg[3] = episode;
    memcpy(idMsg + 4, &version, 2);
    memcpy(idMsg + 6, &exeCrc, 4);
    ENetPacket* idPacket = enet_packet_create(idMsg, sizeof(idMsg),
                                              ENET_PACKET_FLAG_RELIABLE);
    enet_peer_send(peer, 0, idPacket);
}
// Step 93c: Server: ID cards received from clients, waiting to be checked
static bool     gCardPending[8] = {false};
static uint16_t gCardProto[8]   = {0};
static uint8_t  gCardEpisode[8] = {0};
static uint16_t gCardVersion[8] = {0};
static uint32_t gCardExe[8]     = {0};

// Step 93c: Server: checks waiting ID cards, but only once our own game is loaded
static void NetTest_CheckIdCards()
{
    if (gServer == nullptr)
        return;  // Only the server checks
    if (!gNetGameReady)
        return;  // Our game is not loaded yet: check later
    bool anyPending = false;
    for (int slot = NetTest_FirstClientSlot(); slot < 8; slot++)
        if (gCardPending[slot])
            anyPending = true;
    if (!anyPending)
        return;  // Nothing to check: do not read the files every frame

    uint16_t myProto = 0, myVersion = 0;
    uint8_t myEpisode = 0;
    uint32_t myExeCrc = 0;
    NetTest_GetMyIdCard(myProto, myEpisode, myVersion, myExeCrc);

    auto verText = [](uint16_t v) {
        return "v" + std::to_string(v / 100) + "." + (v % 100 < 10 ? "0" : "") + std::to_string(v % 100);
    };

    for (int slot = NetTest_FirstClientSlot(); slot < 8; slot++)
    {
        if (!gCardPending[slot])
            continue;
        gCardPending[slot] = false;

        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Player " + std::to_string(slot + 1) + " ID card: "
            + NetTest_IdCardText(gCardProto[slot], gCardEpisode[slot], gCardVersion[slot], gCardExe[slot]) + "\n");
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Host ID card:     "
            + NetTest_IdCardText(myProto, myEpisode, myVersion, myExeCrc) + "\n");

        // Compare with ours. Empty reason = everything matches.
        std::string reason;
        if (gCardProto[slot] != myProto)
            reason = "MOD VERSION " + std::to_string(gCardProto[slot]) + ", SERVER USES " + std::to_string(myProto);
        else if (gCardEpisode[slot] != myEpisode)
            reason = "YOU HAVE KEEN " + std::to_string(gCardEpisode[slot]) + ", SERVER USES KEEN " + std::to_string(myEpisode);
        else if (gCardVersion[slot] != myVersion)
            reason = "GAME VERSION " + verText(gCardVersion[slot]) + ", SERVER USES " + verText(myVersion);
        else if (gCardExe[slot] != myExeCrc)
            reason = "GAME FILES DIFFERENT FROM SERVER";
        if (reason.empty())
            continue;  // All fine: the player stays

        // Find this player's connection
        ENetPeer* peer = nullptr;
        for (size_t i = 0; i < gServer->peerCount; i++)
            if (gServer->peers[i].state == ENET_PEER_STATE_CONNECTED &&
                (int)(intptr_t)gServer->peers[i].data == slot)
                peer = &gServer->peers[i];
        if (peer == nullptr)
            continue;  // Already gone

        const std::string msg = "X" + reason;  // 'X' = "rejected", then the reason
        ENetPacket* packet = enet_packet_create(msg.data(), msg.size(),
                                                ENET_PACKET_FLAG_RELIABLE);
        enet_peer_send(peer, 0, packet);
        enet_peer_disconnect_later(peer, 0);  // Close after sending the note
        gKickedNow[slot] = true;  // So it does not also say LEFT
        NetTest_ServerNotice(NetTest_GetPlayerName(slot) + " REJECTED (DIFFERENT GAME)");
        gLogging.textOut(FONTCOLORS::RED, "[NET] Player " + std::to_string(slot + 1)
            + " rejected: " + reason + "\n");
    }
}
// Paso 184: Server: waiting line of spectators who want to play (connection seats, first = next)
static int gJoinQueue[12] = {0};
static int gJoinQueueCount = 0;

// Paso 183: Server: a spectator pressed Join/Watch: give it a free player slot
static void NetTest_SpectatorWantsToPlay(ENetPeer* peer)
{
    if (gServer == nullptr || peer == nullptr)
        return;
    const size_t seat = peer - gServer->peers;
    if (seat >= 12)
        return;
    // Count players already in the game (slot 0 = host, always counts)
    int playersNow = 0;
    for (int i = 0; i < 8; i++)
        if (gSlotUsed[i])
            playersNow++;
    int slot = NetTest_FirstClientSlot();  // Paso 111c
    while (slot < 8 && gSlotUsed[slot])
        slot++;
    if (playersNow >= gServerMaxPlayers || slot >= 8 || slot >= gServerKeens)  // Paso 184b
    {
        // Paso 184: already in line? Then pressing J again leaves the line
        for (int i = 0; i < gJoinQueueCount; i++)
            if (gJoinQueue[i] == (int)seat)
            {
                for (int k = i; k + 1 < gJoinQueueCount; k++)
                    gJoinQueue[k] = gJoinQueue[k + 1];
                gJoinQueueCount--;
                NetTest_PrivateNotice(NET_SPECTATOR_SLOT, peer, "YOU LEFT THE LINE");
                return;
            }
        // Paso 184: not in line yet: get in line
        if (gJoinQueueCount < 12)
            gJoinQueue[gJoinQueueCount++] = (int)seat;
        NetTest_PrivateNotice(NET_SPECTATOR_SLOT, peer,
            "GAME IS FULL - IN LINE: " + std::to_string(gJoinQueueCount));
        return;
    }
    // Take the slot, like a new player does when it connects
    gSlotUsed[slot] = true;
    gJoinTime[slot] = SDL_GetTicks();  // 10 seconds of grace for the ping
    gHighPingSince[slot] = 0;
    gCardPending[slot] = false;
    gNetTeams[slot] = 0;               // RED, can change it later
    gK4Skin[slot] = 0;                 // Paso K4-66c: it tells us its character in a moment
    gNetNames[slot] = NetTest_UniqueName(gPeerNames[seat].empty() ? "PLAYER" : gPeerNames[seat], slot, (int)seat);  // Paso 603a
    peer->data = (void*)(intptr_t)slot;
    // Tell it its new player number: 'S', slot
    uint8_t slotMsg[2] = { 'S', (uint8_t)slot };
    ENetPacket* slotPacket = enet_packet_create(slotMsg, 2, ENET_PACKET_FLAG_RELIABLE);
    enet_peer_send(peer, 0, slotPacket);
    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Spectator " + gNetNames[slot]
        + " is now player " + std::to_string(slot + 1) + "\n");
    NetTest_ServerNotice(gNetNames[slot] + " JOINED THE GAME");

} 
// Paso 186: Server: a player pressed Join/Watch: it becomes a spectator and frees its slot
static void NetTest_PlayerWantsToWatch(ENetPeer* peer, int slot)
{
    if (gServer == nullptr || peer == nullptr || slot < NetTest_FirstClientSlot() || slot >= 8)
        return;
    const size_t seat = peer - gServer->peers;
    if (seat >= 12)
        return;
    // Is there room for one more spectator?
    int specsNow = 0;
    for (size_t p = 0; p < gServer->peerCount; p++)
        if (gServer->peers[p].state == ENET_PEER_STATE_CONNECTED &&
            (int)(intptr_t)gServer->peers[p].data == NET_SPECTATOR_SLOT)
            specsNow++;
    if (specsNow >= gServerMaxSpectators)
    {
        NetTest_PrivateNotice(slot, peer, "SPECTATORS FULL");
        return;
    }
    const std::string name = NetTest_GetPlayerName(slot);
    gPeerNames[seat] = name;  // For the TAB board and the spectator chat
    // Free the slot, the same way as when a player leaves
    gChatTimes[slot][0] = gChatTimes[slot][1] = gChatTimes[slot][2] = 0;
    gChatLast[slot].clear();
    gChatRepeats[slot] = 0;
    gInNext[slot] = 0;
    gInLatest[slot] = 0;
    gCliPosValid[slot] = false;
    memset(gInBufSeq[slot], 0, sizeof(gInBufSeq[slot]));
    gRemoteInput[slot] = 0;
    gSlotUsed[slot] = false;
    gNetNames[slot].clear();
    gNetTeams[slot] = 0;
    gK4Skin[slot] = 0;   // Paso K4-66c
    for (int c = 0; c < MAX_COMMANDS; c++)
        gInput.setRemoteCommand(slot, c, false);
    // Now it is a spectator: tell it its new number
    peer->data = (void*)(intptr_t)NET_SPECTATOR_SLOT;
    uint8_t slotMsg[2] = { 'S', (uint8_t)NET_SPECTATOR_SLOT };
    ENetPacket* slotPacket = enet_packet_create(slotMsg, 2, ENET_PACKET_FLAG_RELIABLE);
    enet_peer_send(peer, 0, slotPacket);
    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Player " + std::to_string(slot + 1)
        + " (" + name + ") is now a spectator\n");
    NetTest_ServerNotice(name + " IS NOW WATCHING");    
}

// Paso 184: Server: if there is a free place, the first spectator in line joins
static void NetTest_ProcessJoinQueue()
{
    if (gServer == nullptr || gJoinQueueCount == 0)
        return;
    // Forget the ones who left or are not spectators anymore
    int kept = 0;
    for (int i = 0; i < gJoinQueueCount; i++)
    {
        const int seat = gJoinQueue[i];
        if (seat < 0 || seat >= (int)gServer->peerCount)
            continue;
        ENetPeer* p = &gServer->peers[seat];
        if (p->state == ENET_PEER_STATE_CONNECTED &&
            (int)(intptr_t)p->data == NET_SPECTATOR_SLOT)
            gJoinQueue[kept++] = seat;
    }
    gJoinQueueCount = kept;
    if (gJoinQueueCount == 0)
        return;
    // Is there a free place now?
    int playersNow = 0;
    for (int i = 0; i < 8; i++)
        if (gSlotUsed[i])
            playersNow++;
    int slot = NetTest_FirstClientSlot();  // Paso 111c
    while (slot < 8 && gSlotUsed[slot])
        slot++;
    if (playersNow >= gServerMaxPlayers || slot >= 8 || slot >= gServerKeens)  // Paso 184b
        return;  // Still full: keep waiting
    // Take the first one out of the line and let it in
    ENetPeer* first = &gServer->peers[gJoinQueue[0]];
    for (int k = 0; k + 1 < gJoinQueueCount; k++)
        gJoinQueue[k] = gJoinQueue[k + 1];
    gJoinQueueCount--;
    NetTest_SpectatorWantsToPlay(first);
}

// Paso K4-42c: Server: a connection is gone: free its player slot (or its spectator seat) and say LEFT.
// Used when ENet says "disconnected", and when the same PC comes back while its old connection hangs.
static void NetTest_ServerForgetPeer(ENetPeer* peer)
{
    int slot = (int)(intptr_t)peer->data;
    if (slot >= NetTest_FirstClientSlot() && slot < 8)
    {
        if (!gKickedNow[slot])  // Paso 208: a kicked player already had its notice
            NetTest_ServerNotice(NetTest_GetPlayerName(slot) + " LEFT");
        gKickedNow[slot] = false;
        gChatTimes[slot][0] = gChatTimes[slot][1] = gChatTimes[slot][2] = 0;  // Paso 210
        gChatLast[slot].clear();                                               // Paso 211
        gChatRepeats[slot] = 0;
        gInNext[slot] = 0;    // Paso 149: forget this player's numbered keys
        gInLatest[slot] = 0;
        gCliPosValid[slot] = false;  // Paso 157
        memset(gInBufSeq[slot], 0, sizeof(gInBufSeq[slot]));
        gRemoteInput[slot] = 0;
        gSlotUsed[slot] = false;  // This player left: slot is free again
        gNetNames[slot].clear();  // Forget this player's name
        gNetTeams[slot] = 0;      // Paso 142: and its team
        gK4Skin[slot] = 0;        // Paso K4-66c: and its character
        gCliCheatBits[slot] = 0;      // Paso K4-44a: and its cheats
        gCliWantsItems[slot] = false;
        for (int c = 0; c < MAX_COMMANDS; c++)
            gInput.setRemoteCommand(slot, c, false);
    }
    else if (slot == NET_SPECTATOR_SLOT)
    {
        // Paso 184c: a spectator left: tell everyone and forget its name
        const size_t seat = peer - gServer->peers;
        std::string name = (seat < 12 && !gPeerNames[seat].empty())
                           ? gPeerNames[seat] : "SPECTATOR";
        NetTest_ServerNotice(name + " STOPPED WATCHING");
        if (seat < 12)
            gPeerNames[seat].clear();
    }
    peer->data = (void*)(intptr_t)NET_NO_SLOT;  // Already forgotten: a later "disconnected" does nothing
}

static void NetTest_ServiceHost(ENetHost* host, const char* who)
{
    if (host == nullptr)
        return;
        
    // Step 92b: Client: send our ID card once, as soon as the game files are loaded
    if (host == gClient && !gIdCardSent && gPeer != nullptr
        && gPeer->state == ENET_PEER_STATE_CONNECTED
        && gNetGameReady)
    {
        NetTest_SendIdCard(gPeer);
        gIdCardSent = true;
    }
    
    // Paso 125c: Client: compare the server's level list once our game is loaded
    if (host == gClient && gSrvFileListNew && gNetGameReady)
    {
        gSrvFileListNew = false;
        NetTest_CompareFileList();
    }

    // Paso 401c: Client: download the levels we need, one at a time
    if (host == gClient && gGetLevel == 0 && gNeedNext < gNeedCount
        && gPeer != nullptr && gPeer->state == ENET_PEER_STATE_CONNECTED)
        NetTest_RequestNextFile();
    // Paso 411c: Client: download the folder files one by one (15 seconds without news = give up)
    if (host == gClient && gFolderState == 2 && gFolderGetIdx < 0
        && gPeer != nullptr && gPeer->state == ENET_PEER_STATE_CONNECTED)
        NetTest_RequestNextFolderFile();
    if (host == gClient && gFolderState == 2 && gFolderGetIdx >= 0 && SDL_GetTicks() - gFolderLastPiece > 15000)
        NetTest_FolderFailed("download timed out");

    // Step 97: Client: tell the server the fingerprint of the level it plays (once per level)
    if (host == gClient && gIdCardSent && gGameDeathmatch >= 0 && gGameLevel != gMapCheckLevel
        && !NetTest_IsDownloading()   // Paso K4-72a: first download the levels that are different
        && gPeer != nullptr && gPeer->state == ENET_PEER_STATE_CONNECTED)
    {
        gMapCheckLevel = gGameLevel;
        const uint32_t crc = NetTest_LevelCrc(gGameLevel);
        uint8_t msg[6];
        msg[0] = 'W';  // 'W' = "my map", then level(1), fingerprint(4)
        msg[1] = (uint8_t)gGameLevel;
        memcpy(msg + 2, &crc, 4);
        ENetPacket* packet = enet_packet_create(msg, sizeof(msg), ENET_PACKET_FLAG_RELIABLE);
        enet_peer_send(gPeer, 0, packet);
    }

    // Step 93c: Server: check waiting ID cards (only once our game is loaded)
    if (host == gServer)
        NetTest_CheckIdCards();
    // Paso 400b: Server: keep sending the files players asked for
    if (host == gServer)
        NetTest_SendFileChunks();
    // Paso 409b: Server: and the folder files players asked for
    if (host == gServer)
        NetTest_SendFolderChunks();
    // Paso 421d: Server: check the running map vote
    if (host == gServer)
        NetTest_VoteTick();

    ENetEvent event;
    while (enet_host_service(host, &event, 0) > 0)
    {
        if (host == gClient)
            gLastServerMsg = SDL_GetTicks();   // Paso K4-68e
        switch (event.type)
        {
        case ENET_EVENT_TYPE_CONNECT:
            gLogging.textOut(FONTCOLORS::GREEN,
                std::string("[NET] ") + who + ": connection established!\n");
            if (host == gServer)  // Only the server greets new players
            {
                // Paso SALA5: through the relay everybody has its address: use the real one of the player
                const ENetAddress realAddress = NetTest_RealAddress(event.peer->address);
                char ipText[64] = {0};
                enet_address_get_host_ip(&realAddress, ipText, sizeof(ipText));
                const std::string way = NetRooms_IsRelayAddress(event.peer->address) ? " (relay)" : "";
                NetTest_ServerLog(std::string("CONNECTION from ") + ipText + way);  // Paso 113b
                NetTest_ConsoleEvent(std::string("CONNECTION from ") + ipText + way);  // Paso CON1
                                // Paso K4-42a: a player that stops answering is dropped after ~8 s (ENet waits up to 30 s by default)
                enet_peer_timeout(event.peer, 0, 3000, 8000);
                // Paso K4-42b: the same PC connects again while its old connection still hangs (crash, failed join):
                // an old connection from the same address, silent for 3+ seconds, is dropped right away
                // Paso BAN1: not for players of a relay: they all share our own address and are different people
                const bool ownAddress = NetTest_IsOwnAddress(realAddress) || NetTest_IsUnknownRelay(event.peer->address);
                for (size_t p = 0; p < gServer->peerCount && !ownAddress; p++)
                {
                    ENetPeer* old = &gServer->peers[p];
                    if (old == event.peer || old->state != ENET_PEER_STATE_CONNECTED)
                        continue;
                    if (NetTest_RealAddress(old->address).host != realAddress.host)
                        continue;   // Another PC
		                    // How long this old connection has been silent (0 if it just spoke)
                    const enet_uint32 nowMs = gServer->serviceTime;
                    const enet_uint32 lastMs = old->lastReceiveTime;
                    const enet_uint32 silentMs = (nowMs >= lastMs) ? nowMs - lastMs : 0;
                    if (silentMs < 3000)
                        continue;   // Still answering: a real player from the same PC or housegCycleAt = SDL_GetTicks() + 1000;  // Paso K4-40d: the 8 s of final scores are added on top: the map changes 1 s after the board closes
                    enet_peer_timeout(old, 1, 1, 1);   // Give up on it at once...
                    enet_peer_disconnect(old, 0);      // ...the usual "LEFT" cleanup runs by itself
                    gLogging.textOut(FONTCOLORS::RED, std::string("[NET] Dropped an old silent connection from ") + ipText + "\n");
                }
                if (gDedicated && !ownAddress && NetTest_IsBanned(ipText))  // Paso 120b + BAN1
                {
                    event.peer->data = (void*)(intptr_t)NET_NO_SLOT;  // No slot, not player 1
                    const std::string banMsg = "XBANNED BY SERVER";  // 'X' = "rejected", then the reason
                    ENetPacket* banPacket = enet_packet_create(banMsg.data(), banMsg.size(),
                                                               ENET_PACKET_FLAG_RELIABLE);
                    enet_peer_send(event.peer, 0, banPacket);
                    enet_peer_disconnect_later(event.peer, 0);  // Close after sending the note
                    NetTest_ServerLog(std::string("BANNED IP rejected: ") + ipText);
                    NetTest_ConsoleEvent(std::string("BANNED IP rejected: ") + ipText);  // Paso CON1
                    gLogging.textOut(FONTCOLORS::RED, std::string("[NET] Banned IP rejected: ") + ipText + "\n");
                    break;
                }
                // Paso 173b: event.data = 1 means "I want to watch" (sent by -spectate)
                if (event.data == 1)
                {
                    // Count spectators already watching (not counting this new one)
                    int specsNow = 0;
                    for (size_t p = 0; p < gServer->peerCount; p++)
                        if (&gServer->peers[p] != event.peer &&
                            gServer->peers[p].state == ENET_PEER_STATE_CONNECTED &&
                            (int)(intptr_t)gServer->peers[p].data == NET_SPECTATOR_SLOT)
                            specsNow++;
                    if (specsNow >= gServerMaxSpectators)
                    {
                        event.peer->data = (void*)(intptr_t)NET_NO_SLOT;  // Paso 111b
                        const std::string msg = "XSPECTATORS FULL";  // 'X' = "rejected", then the reason
                        ENetPacket* specFull = enet_packet_create(msg.data(), msg.size(),
                                                                  ENET_PACKET_FLAG_RELIABLE);
                        enet_peer_send(event.peer, 0, specFull);
                        enet_peer_disconnect_later(event.peer, 0);  // Close after sending the note
                        gLogging.textOut(FONTCOLORS::RED, "[NET] Spectators full: rejected\n");
                        break;
                    }
                    event.peer->data = (void*)(intptr_t)NET_SPECTATOR_SLOT;  // No player slot
                    gPeerNames[event.peer - gServer->peers].clear();  // Paso 180a: name arrives later
                    gLogging.textOut(FONTCOLORS::GREEN, "[NET] A spectator joined\n");
                }
                else
                {
                    // Count players already in the game (slot 0 = host, always counts)
                    int playersNow = 0;
                    for (int i = 0; i < 8; i++)
                        if (gSlotUsed[i])
                            playersNow++;
                    // Paso 507a: all seats taken -> rejected only if there is no spectator room either
                    int specsRoom = 0;
                    for (size_t p = 0; p < gServer->peerCount; p++)
                        if (&gServer->peers[p] != event.peer &&
                            gServer->peers[p].state == ENET_PEER_STATE_CONNECTED &&
                            (int)(intptr_t)gServer->peers[p].data == NET_SPECTATOR_SLOT)
                            specsRoom++;
                    if (playersNow >= gServerMaxPlayers && specsRoom >= gServerMaxSpectators)
                    {
                        // Server full: no slot for this player
                        event.peer->data = (void*)(intptr_t)NET_NO_SLOT;  // Paso 111b
                        uint8_t fullMsg[2] = { 'F', 0 };  // 'F' = "server full"
                        ENetPacket* fullPacket = enet_packet_create(fullMsg, 2,
                                                                    ENET_PACKET_FLAG_RELIABLE);
                        enet_peer_send(event.peer, 0, fullPacket);
                        enet_peer_disconnect_later(event.peer, 0);  // Close after sending the note
                        gLogging.textOut(FONTCOLORS::RED, "[NET] Server full: player rejected\n");
                        break;
                    }

                    // Give this player a slot and remember it on its connection
                    // Use the first free slot (so a player who leaves frees it)
                    gNextSlot = NetTest_FirstClientSlot();  // Paso 111c
                    while (gNextSlot < 8 && gSlotUsed[gNextSlot])
                        gNextSlot++;
                    if (playersNow >= gServerMaxPlayers)
                        gNextSlot = 8;  // Paso 507b: no player seat left: goes to the line (below)
                    // Paso 185c: a game is running and has no Keen for this slot: watch from the line
                    const size_t newSeat = event.peer - gServer->peers;
                    if (gNextSlot < 8 && gNextSlot >= gServerKeens &&
                        gServerKeensTime != 0 && SDL_GetTicks() - gServerKeensTime < 3000 && newSeat < 12)
                    {
                                                // Paso 187c: no room for more spectators either -> "server full", like before
                        int specsNow = 0;
                        for (size_t p = 0; p < gServer->peerCount; p++)
                            if (&gServer->peers[p] != event.peer &&
                                gServer->peers[p].state == ENET_PEER_STATE_CONNECTED &&
                                (int)(intptr_t)gServer->peers[p].data == NET_SPECTATOR_SLOT)
                                specsNow++;
                        if (specsNow >= gServerMaxSpectators)
                        {
                            event.peer->data = (void*)(intptr_t)NET_NO_SLOT;  // Paso 111b
                            uint8_t fullMsg[2] = { 'F', 0 };  // 'F' = "server full"
                            ENetPacket* fullPacket = enet_packet_create(fullMsg, 2, ENET_PACKET_FLAG_RELIABLE);
                            enet_peer_send(event.peer, 0, fullPacket);
                            enet_peer_disconnect_later(event.peer, 0);
                            gLogging.textOut(FONTCOLORS::RED, "[NET] No free Keen and no spectator room: rejected\n");
                            break;
                        }
                        gNextSlot = NET_SPECTATOR_SLOT;  // No player slot: it is a spectator
                        gPeerNames[newSeat].clear();
                        if (gJoinQueueCount < 12)
                            gJoinQueue[gJoinQueueCount++] = (int)newSeat;  // Plays from the next map
                        gLogging.textOut(FONTCOLORS::GREEN, "[NET] No free Keen: new player watches from the line\n");
                    }
                    else if (gNextSlot < 8)
                    {
                        gSlotUsed[gNextSlot] = true;
                        gJoinTime[gNextSlot] = SDL_GetTicks();  // Start the 10 seconds of grace
                        gHighPingSince[gNextSlot] = 0;
                        gCardPending[gNextSlot] = false;  // Step 93c: new player, no old ID card
                    }
                    else
                    {
                        // Paso 507b: all seats taken: watch from the line, play when a seat frees up
                        gNextSlot = NET_SPECTATOR_SLOT;
                        if (newSeat < 12)
                        {
                            gPeerNames[newSeat].clear();
                            if (gJoinQueueCount < 12)
                                gJoinQueue[gJoinQueueCount++] = (int)newSeat;
                        }
                        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Server full: new player watches from the line\n");
                    }
                    event.peer->data = (void*)(intptr_t)gNextSlot;
                }
                const char* text = "Welcome!";
                ENetPacket* packet = enet_packet_create(text, strlen(text) + 1,
                                                        ENET_PACKET_FLAG_RELIABLE);
                enet_peer_send(event.peer, 0, packet);
                
                // Tell the client which player number it is: 'S', slot
                uint8_t slotMsg[2] = { 'S', (uint8_t)(intptr_t)event.peer->data };
                ENetPacket* slotPacket = enet_packet_create(slotMsg, 2,
                                                            ENET_PACKET_FLAG_RELIABLE);
                 enet_peer_send(event.peer, 0, slotPacket);
                 
                // Paso 81/84: Tell the client which game we play: 'H', episode (0 = still loading), folder name
                std::string gameMsg = "H";
                gameMsg.push_back((char)(gNetGameReady ? gKeenFiles.exeFile.getEpisode() : 0));
                if (gNetGameReady)
                    gameMsg += NetTest_GameFolderName();
                ENetPacket* gamePacket = enet_packet_create(gameMsg.data(), gameMsg.size(),
                                                            ENET_PACKET_FLAG_RELIABLE);
                enet_peer_send(event.peer, 0, gamePacket);
                NetTest_SendFileList(event.peer);  // Paso 124b: and the list of our level files
            }
            else if (host == gClient)  // We are a client: tell the server our name
            {
                const std::string msg = NetTest_NameMessage();  // Paso 142: name + team; Paso K4-66c: + character
                ENetPacket* namePacket = enet_packet_create(msg.data(), msg.size(),
                                                            ENET_PACKET_FLAG_RELIABLE);
                enet_peer_send(event.peer, 0, namePacket);
                
                gIdCardSent = false;  // Step 92b: send it later, once the game is loaded
                gMapCheckLevel = -1;  // Step 97: new connection: send the map fingerprint again
            }
            break;

        case ENET_EVENT_TYPE_RECEIVE:
            if (event.channelID == 1 && event.packet->dataLength == sizeof(uint16_t))
            {
                uint16_t bits = 0;
                memcpy(&bits, event.packet->data, sizeof(bits));
                int slot = (int)(intptr_t)event.peer->data;
                if (slot >= NetTest_FirstClientSlot() && slot < 8 && gInNext[slot] == 0)  // Paso 149: only if no numbered keys
                {
                    gRemoteInput[slot] = bits;  // Store in this player's slot

                    // Press/release each key virtually for that player
                    const int cmds[8] = { IC_LEFT, IC_RIGHT, IC_UP, IC_DOWN,
                                          IC_JUMP, IC_POGO, IC_FIRE, IC_RUN };
                    for (int i = 0; i < 8; i++)
                        gInput.setRemoteCommand(slot, cmds[i], (bits & (1 << i)) != 0);
                }
                    // Step K2: UP+DOWN together = the bomb key
                    const bool bomb = (bits & 3) == 3;  // Step K3: LEFT+RIGHT together = bomb key
                    gInput.setRemoteCommand(slot, IC_BOMB, bomb);
                    if (bomb)
                    {
                        gInput.setRemoteCommand(slot, IC_UP, false);
                        gInput.setRemoteCommand(slot, IC_DOWN, false);
                    }
                gLogging.textOut(FONTCOLORS::GREEN,
                    std::string("[NET] ") + who + ": input bits = "
                    + std::to_string(bits) + "\n");
            }
                    else if (host == gServer && (event.packet->dataLength == 13 || event.packet->dataLength == 29)   // Paso K4-75b: 29, it was 24
                     && event.packet->data[0] == 'U')
            {
                // Paso 148: numbered keys: 'U', frame number, keys of the last 8 frames
                int slot = (int)(intptr_t)event.peer->data;
                if (slot >= NetTest_FirstClientSlot() && slot < 8)
                {
                    uint32_t seq = 0;
                    memcpy(&seq, event.packet->data + 1, 4);
                    if (gInNext[slot] == 0)
                        gInNext[slot] = seq;  // First packet: start here
                    for (int k = 0; k < 8; k++)
                    {
                        const uint32_t s = seq - k;
                        if (s == 0 || s < gInNext[slot])
                            continue;  // Already used, or too old
                        gInBuf[slot][s % 64] = event.packet->data[5 + k];
                        gInBufSeq[slot][s % 64] = s;
                    }
                    if (seq > gInLatest[slot])
                        gInLatest[slot] = seq;
                    if (event.packet->dataLength == 29 && seq == gInLatest[slot])  // Paso 157: newest position
                    {
                        memcpy(&gCliPosX[slot],   event.packet->data + 13, 4);
                        memcpy(&gCliPosY[slot],   event.packet->data + 17, 4);
                        memcpy(&gCliSprite[slot], event.packet->data + 21, 2);
                        memcpy(&gCliDir[slot],    event.packet->data + 23, 1);
                        Ride_Read(event.packet->data + 24, gCliRide[slot]);   // Paso K4-75b
                        gCliPosValid[slot] = true;
                        gCliPosTime[slot] = SDL_GetTicks();   // Paso K4-28l
                    }
                }
            }
            else if (host == gClient && event.packet->dataLength == 2 && event.packet->data[0] == 'F')
            {
                // The server says it is full: remember it
                gServerFull = true;
                gLogging.textOut(FONTCOLORS::RED, "[NET] Server is full\n");
            }
            else if (event.packet->dataLength >= 6 && event.packet->dataLength <= 65 && event.packet->data[0] == 'q')
            {
                // Paso K4-47a: trophy news
                int count = 0;
                memcpy(&count, event.packet->data + 1, 4);
                const std::string name((const char*)event.packet->data + 5, event.packet->dataLength - 5);
                if (host == gServer && count > 0 && count <= 100000)
                    gAchvIn.push_back({name, count});   // A client advanced it: the team counts it
                else if (host == gClient && count == 0)
                    gAchvIn.push_back({name, 0});       // The team completed it: ours too
            }
            else if (host == gClient && event.packet->dataLength == 5 && event.packet->data[0] == 'r')
            {
                // Paso K4-46a: the levels the server already finished
                memcpy(&gLevelsDone, event.packet->data + 1, 4);
            }
            else if (gIgnoreGameInfo && event.packet->dataLength == 8 && event.packet->data[0] == 'G')
            {
                // Paso K4-40c3: settings of the old game: ignored, we wait for the host's new game
            }
            else if (event.packet->dataLength == 8 && event.packet->data[0] == 'G')
            {
                // Game settings: 'G', deathmatch, kills, minutes, players, level
                const bool firstTime = (gGameDeathmatch < 0);
                gGameDeathmatch = event.packet->data[1];
                gGameFragLimit  = event.packet->data[2];
                gGameTimeLimit  = event.packet->data[3];
                gGamePlayers    = event.packet->data[4];
                gGameLevel      = event.packet->data[5];
                gGameDifficulty = event.packet->data[7];  // Step 98
                gActiveMask     = event.packet->data[6];
                if (firstTime)
                    gLogging.textOut(FONTCOLORS::GREEN,
                        "[NET] Game info: DM=" + std::to_string(gGameDeathmatch)
                        + " kills=" + std::to_string(gGameFragLimit)
                        + " min=" + std::to_string(gGameTimeLimit)
                        + " players=" + std::to_string(gGamePlayers)
                        + " level=" + std::to_string(gGameLevel) + "\n");
            }
                        else if (event.packet->dataLength == 2 && event.packet->data[0] == 'S')
            {
                const int oldSlot = gMySlot;      // Paso 185d: what we were before this message
                gMySlot = event.packet->data[1];  // The server told us our number
                // Paso 185d: we came to play but the server made us watch (no free Keen):
                // we are in its line, so come back as a player on the next map
                if (oldSlot == -1 && gMySlot == NET_SPECTATOR_SLOT && !gWantSpectate)
                    gInLine = true;
                if (gMySlot == NET_SPECTATOR_SLOT)  // Paso 173a
                    gLogging.textOut(FONTCOLORS::GREEN, "[NET] I am a spectator\n");
                else
                    gLogging.textOut(FONTCOLORS::GREEN,
                        std::string("[NET] I am player ") + std::to_string(gMySlot + 1) + "\n");
            }
                        else if (event.packet->dataLength >= 3 && event.packet->data[0] == 'I')
            {
                // Inventory packet: 'I', size of one, count, then the inventories
                int size  = event.packet->data[1];
                int count = event.packet->data[2];
                if (count > 8) count = 8;
                if (size > 0 && event.packet->dataLength >= (size_t)(3 + size * count))
                {
                    memcpy(gInvBuf, event.packet->data + 3, size * count);
                    gInvSize = size;
                    gInvCount = count;
                }
            }
            else if (host == gServer && event.packet->dataLength == 2 && event.packet->data[0] == 'j')
            {
                // Paso K4-28b: a client joined in the middle of a level and stands next to player data[1]
                const int slot = (int)(intptr_t)event.peer->data;
                const int buddy = event.packet->data[1];
                if (slot >= NetTest_FirstClientSlot() && slot < 8 && buddy < 8 && buddy != slot && gJoinCount < 8)
                {
                    gJoinSlot[gJoinCount] = slot;
                    gJoinFriend[gJoinCount] = buddy;
                    gJoinCount++;
                    gLogging.textOut(FONTCOLORS::GREEN, "[NET] K4 player " + std::to_string(slot + 1)
                        + " joined next to player " + std::to_string(buddy + 1) + "\n");
                }
            }
            else if (host == gServer && event.packet->dataLength == 5 && event.packet->data[0] == 'g')
            {
                // Paso K4-27g: a client placed a gem: 'g', tile x (2), tile y (2)
                const int slot = (int)(intptr_t)event.peer->data;
                if (slot >= NetTest_FirstClientSlot() && slot < 8 && gGemCount < 16)
                {
                    gGemSlot[gGemCount] = slot;
                    gGemX[gGemCount] = event.packet->data[1] | (event.packet->data[2] << 8);
                    gGemY[gGemCount] = event.packet->data[3] | (event.packet->data[4] << 8);
                    gGemCount++;
                    gLogging.textOut(FONTCOLORS::GREEN, "[NET] K4 gem from player " + std::to_string(slot + 1) + "\n");
                }
            }
            else if (host == gClient && event.packet->dataLength >= 4 && event.packet->data[0] == 'm')
            {
                // Paso K4-22: changed tiles: 'm', level, count (2 bytes), then per tile: x(2), y(2), plane(1), tile(2)
                int count = event.packet->data[2] | (event.packet->data[3] << 8);
                if (count > NET_MAX_TILES) count = NET_MAX_TILES;
                if (event.packet->dataLength >= (size_t)(4 + count * 7))
                {
                    memcpy(gTileBuf, event.packet->data + 4, count * 7);
                    gTileCount = count;
                    gTileLevel = event.packet->data[1];
                    gTileSerial++;
                }
            }
            else if (host == gClient && event.packet->dataLength == 13 && event.packet->data[0] == 's')
            {
                // Paso K5-5: sound packet: 's', level, sound, owner, x, y
                const uint8_t* p = event.packet->data;
                int16_t snd = 0;
                int32_t x = 0, y = 0;
                memcpy(&snd, p + 2, 2);
                memcpy(&x, p + 5, 4);
                memcpy(&y, p + 9, 4);
                if (gWorldSounds.size() < 64)   // Safety
                    gWorldSounds.push_back({ p[1], snd, (int8_t)p[4], x, y, SDL_GetTicks() });
            }
                        else if (event.packet->dataLength >= 3 && event.packet->data[0] == 'E')
            {
                // Enemies packet: 'E', level, count, then per enemy: x, y, sprite, flags
                int count = event.packet->data[2];
                if (count > NET_MAX_ENEMIES) count = NET_MAX_ENEMIES;
                if (event.packet->dataLength >= (size_t)(3 + count * 11))
                {
                    gEnemyLevel = event.packet->data[1];
                    for (int i = 0; i < count; i++)
                    {
                        const uint8_t* p = event.packet->data + 3 + i * 11;
                        memcpy(&gEnemyX[i],      p + 0, 4);
                        memcpy(&gEnemyY[i],      p + 4, 4);
                        memcpy(&gEnemySprite[i], p + 8, 2);
                        gEnemyFlags[i] = p[10];
                    }
                    gEnemyCount = count;
                }
            }
                        else if (host == gClient && event.packet->dataLength >= 9 && event.packet->data[0] == 'L')
            {
                // Names list: 'L', then for each player: length, letters
                size_t pos = 1;
                std::string all;
                for (int i = 0; i < 8 && pos < event.packet->dataLength; i++)
                {
                    const size_t len = event.packet->data[pos];
                    pos++;
                    if (len > 12 || pos + len > event.packet->dataLength)
                        break;  // Broken message: stop reading, keep what we have
                    gNetNames[i].assign((const char*)event.packet->data + pos, len);
                    pos += len;
                    all += gNetNames[i] + " ";
                }
                // Paso 305: after the names, the team of each player
                if (pos + 8 <= event.packet->dataLength)
                    for (int i = 0; i < 8; i++)
                        gNetTeams[i] = (event.packet->data[pos + i] == 1) ? 1 : 0;
                // Paso K4-66c: and after the teams, the character of each player
                if (pos + 16 <= event.packet->dataLength)
                    for (int i = 0; i < 8; i++)
                    {
                        const int skin = event.packet->data[pos + 8 + i];
                        gK4Skin[i] = (skin < gK4SkinCount) ? skin : 0;   // Paso K4-75d
                    }
                // Write to the log only when the list changes
                static std::string lastAll;
                if (all != lastAll)
                {
                    lastAll = all;
                    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Names: " + all + "\n");
                }
            }
                        else if (host == gServer && event.packet->dataLength >= 2 && event.packet->data[0] == 'N')
            {
                // Name packet: 'N', then the letters of the name
                int slot = (int)(intptr_t)event.peer->data;
                // Paso 180a: a spectator: keep its name by connection seat
                if (slot == NET_SPECTATOR_SLOT)
                {
                    std::string name;
                    for (size_t i = 1; i < event.packet->dataLength && name.size() < 12; i++)
                    {
                        const char c = (char)event.packet->data[i];
                        if (c == '|')
                            break;  // The team comes after this (spectators have none)
                        if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))
                            name.push_back(c);
                    }
                    if (name.empty())
                        name = "SPECTATOR";
                    name = NetTest_UniqueName(name, -1, (int)(event.peer - gServer->peers));   // Paso 603a
                    const std::string oldSpecName = gPeerNames[event.peer - gServer->peers];   // Paso K4-35e
                    gPeerNames[event.peer - gServer->peers] = name;
                    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Spectator is called " + name + "\n");
                    if (oldSpecName.empty())
                        NetTest_ServerNotice(name + " IS WATCHING");   // a new spectator
                    else if (oldSpecName != name)
                        NetTest_ServerNotice(oldSpecName + " IS NOW " + name);   // Paso K4-35e: a spectator changed its name
                }
                if (slot >= NetTest_FirstClientSlot() && slot < 8)
                {
                    std::string name;
                    for (size_t i = 1; i < event.packet->dataLength && name.size() < 12; i++)
                    {
                        const char c = (char)event.packet->data[i];
                        if (c == '|')
                            break;  // Paso 142: the team comes after this
                        if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))
                            name.push_back(c);
                    }
                    name = NetTest_UniqueName(name, slot, -1);   // Paso 603a: no two equal names
                    const std::string oldName = gNetNames[slot];   // Paso K4-35a: to see if it is a new name
                    gNetNames[slot] = name;
                    // Paso 142: team letter at the end ("|B" = BLUE, anything else = RED)
                    const size_t len = event.packet->dataLength;
                    gNetTeams[slot] = (len >= 3 && event.packet->data[len - 2] == '|' &&
                                       event.packet->data[len - 1] == 'B') ? 1 : 0;
                    // Paso K4-66c: the character comes just before the team: "|3|R"
                    if (len >= 5 && event.packet->data[len - 4] == '|' && event.packet->data[len - 2] == '|')
                    {
                        const char sign = (char)event.packet->data[len - 3];   // Paso K4-75d: 0-9, then A, B...
                        const int skin = (sign >= '0' && sign <= '9') ? sign - '0'
                                       : (sign >= 'A' && sign <= 'Z') ? sign - 'A' + 10 : 0;
                        gK4Skin[slot] = (skin < gK4SkinCount) ? skin : 0;
                    }
                    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Player " + std::to_string(slot + 1)
                        + " team: " + (gNetTeams[slot] == 1 ? "BLUE" : "RED") + "\n");
                    gLogging.textOut(FONTCOLORS::GREEN,
                        "[NET] Player " + std::to_string(slot + 1) + " is called " + name + "\n");
                    if (oldName.empty())
                        NetTest_ServerNotice(NetTest_GetPlayerName(slot) + " JOINED");  // Paso 208
                    else if (oldName != name)
                        NetTest_ServerNotice(oldName + " IS NOW " + name);   // Paso K4-35a
                }
            }
            else if (host == gServer && event.packet->dataLength == 10 && event.packet->data[0] == 'V')
            {
                // Step 93c: a client's ID card: keep it, it is checked in NetTest_CheckIdCards()
                const int slot = (int)(intptr_t)event.peer->data;
                if (slot >= NetTest_FirstClientSlot() && slot < 8)
                {
                    memcpy(&gCardProto[slot],   event.packet->data + 1, 2);
                    gCardEpisode[slot] = event.packet->data[3];
                    memcpy(&gCardVersion[slot], event.packet->data + 4, 2);
                    memcpy(&gCardExe[slot],     event.packet->data + 6, 4);
                    gCardPending[slot] = true;
                }
            }
            else if (host == gServer && event.packet->dataLength == 6 && event.packet->data[0] == 'W')
            {
                // Step 97: a client's map fingerprint: compare with our file of the same level
                const int slot = (int)(intptr_t)event.peer->data;
                const int level = event.packet->data[1];
                uint32_t crc = 0;
                memcpy(&crc, event.packet->data + 2, 4);
                const uint32_t myCrc = NetTest_LevelCrc(level);
                if (slot >= NetTest_FirstClientSlot() && slot < 8 && myCrc != 0 && crc != myCrc)
                {
                    const std::string reason = (crc == 0)
                        ? "YOU DON'T HAVE MAP " + std::to_string(level)
                        : "MAP " + std::to_string(level) + " DIFFERENT FROM SERVER";
                    const std::string msg = "X" + reason;  // 'X' = "rejected", then the reason
                    ENetPacket* packet = enet_packet_create(msg.data(), msg.size(),
                                                            ENET_PACKET_FLAG_RELIABLE);
                    enet_peer_send(event.peer, 0, packet);
                    enet_peer_disconnect_later(event.peer, 0);
                    gKickedNow[slot] = true;
                    NetTest_ServerNotice(NetTest_GetPlayerName(slot) + " REJECTED (DIFFERENT MAP)");
                    gLogging.textOut(FONTCOLORS::RED, "[NET] Player " + std::to_string(slot + 1)
                        + " rejected: " + reason + "\n");
                }
                else if (slot >= NetTest_FirstClientSlot() && slot < 8)
                {
                    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Player " + std::to_string(slot + 1)
                        + " map " + std::to_string(level) + " OK\n");
                }
            }
            else if (host == gServer && event.packet->dataLength == 2 && event.packet->data[0] == 'y')
            {
                // Paso K4-44a: a player says which cheats it has on
                int slot = (int)(intptr_t)event.peer->data;
                if (slot >= 0 && slot < 8)
                    gCliCheatBits[slot] = event.packet->data[1] & 7;
            }
            else if (host == gServer && event.packet->dataLength == 1 && event.packet->data[0] == 'v')
            {
                // Paso K4-44a: a player asks for free items
                int slot = (int)(intptr_t)event.peer->data;
                if (slot >= 0 && slot < 8)
                    gCliWantsItems[slot] = true;
            }
            else if (host == gServer && event.packet->dataLength == 1 && event.packet->data[0] == 'h')
            {
                // Paso K4-28p: a player says "I am inside a game" (once per second)
                int slot = (int)(intptr_t)event.peer->data;
                if (slot >= NetTest_FirstClientSlot() && slot < 8)
                    gCliInGameTime[slot] = SDL_GetTicks();
            }
            else if (host == gServer && event.packet->dataLength == 9 && event.packet->data[0] == 'w')
            {
                // Paso K4-30a: a spectator says where its camera looks: 'w', x(4), y(4)
                const int p = (int)(event.peer - gServer->peers);
                if (p >= 0 && p < 16)
                {
                    int32_t x = 0, y = 0;
                    memcpy(&x, event.packet->data + 1, 4);
                    memcpy(&y, event.packet->data + 5, 4);
                    gSpecCamX[p] = x;
                    gSpecCamY[p] = y;
                    gSpecCamTime[p] = SDL_GetTicks();
                }
            }
            else if (host == gServer && event.packet->dataLength == 1 && event.packet->data[0] == 'z')
            {
                // Paso 409c: a player asks for the list of our folder files.
                // Answer: 'a', how many, then for each: size(4), fingerprint(4), name length(1), name
                gFolderFiles = NetTest_ListFolderFiles();  // Empty if this is not Keen 1 or Keen 4
                std::string msg = "a";
                msg.push_back((char)gFolderFiles.size());
                for (const NetFolderFile& f : gFolderFiles)
                {
                    msg.append((const char*)&f.size, 4);
                    msg.append((const char*)&f.crc, 4);
                    msg.push_back((char)f.name.size());
                    msg += f.name;
                }
                ENetPacket* packet = enet_packet_create(msg.data(), msg.size(), ENET_PACKET_FLAG_RELIABLE);
                enet_peer_send(event.peer, 0, packet);
                NetTest_ServerLog("FOLDER LIST sent: " + std::to_string(gFolderFiles.size()) + " files");
            }
            else if (host == gServer && event.packet->dataLength == 2 && event.packet->data[0] == 'c')
            {
                // Paso 409d: a player asks for one folder file: 'c', its number in the list
                const int seat = (int)(event.peer - gServer->peers);
                const int idx = event.packet->data[1];
                if (seat >= 0 && seat < 12 && idx < (int)gFolderFiles.size())
                {
                    gSendFolderIdx[seat] = idx + 1;
                    gSendFolderOffset[seat] = 0;
                    NetTest_ServerLog("SENDING folder file " + gFolderFiles[idx].name
                        + " to connection " + std::to_string(seat));
                }
            }
            else if (host == gServer && event.packet->dataLength == 2 && event.packet->data[0] == 'C')
            {
                // Paso 400c: a player asks for one of our level files: 'C', level
                const int seat = (int)(event.peer - gServer->peers);
                const int level = event.packet->data[1];
                std::string data;   // Paso K4-72a
                if (seat >= 0 && seat < 12 && level >= 1 && level <= 99
                    && NetTest_LevelData(level, data) && !data.empty())
                {
                    gSendLevel[seat] = level;
                    gSendOffset[seat] = 0;
                    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Sending level " + std::to_string(level)
                        + " to connection " + std::to_string(seat) + "\n");
                        NetTest_ServerLog("SENDING level " + std::to_string(level)
                        + " to connection " + std::to_string(seat));  // Paso 401e
                }
            }
            else if (host == gServer && event.packet->dataLength == 2 && event.packet->data[0] == 'J')
            {
                // Paso 300: a player changed team in the menu
                int slot = (int)(intptr_t)event.peer->data;
                if (slot >= NetTest_FirstClientSlot() && slot < 8)
                {
                    gNetTeams[slot] = (event.packet->data[1] == 1) ? 1 : 0;
                    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Player " + std::to_string(slot + 1)
                        + " team: " + (gNetTeams[slot] == 1 ? "BLUE" : "RED") + "\n");
                // Paso 308: tell everyone about the team change
                        NetTest_ServerNotice(NetTest_GetPlayerName(slot) + " JOINED " +
                                             (gNetTeams[slot] == 1 ? "BLUE" : "RED") + " TEAM");
                }
            }
            else if (host == gServer && event.packet->dataLength == 1 && event.packet->data[0] == 'B')
            {
                // Paso 183: Join/Watch: 'B'
                const int slot = (int)(intptr_t)event.peer->data;
                if (slot == NET_SPECTATOR_SLOT)
                    NetTest_SpectatorWantsToPlay(event.peer);
                else if (slot >= NetTest_FirstClientSlot() && slot < 8)
                    NetTest_PlayerWantsToWatch(event.peer, slot);  // Paso 186
            }
            else if (host == gServer && event.packet->dataLength >= 2 && event.packet->data[0] == 'T')
            {
                // Paso 200-201: chat packet: 'T', then the letters of the phrase
                int slot = (int)(intptr_t)event.peer->data;
                if (slot == NET_SPECTATOR_SLOT)  // Paso 194: a spectator speaks
                {
                    const std::string text = NetTest_CleanChat(event.packet->data + 1,
                                                               event.packet->dataLength - 1);
                    if (!text.empty())
                        NetTest_SpectatorChat(event.peer, text, !gSpecChatPublic);  // Paso 197
                }
                if (slot >= NetTest_FirstClientSlot() && slot < 8)
                {
                    const std::string text = NetTest_CleanChat(event.packet->data + 1,
                                                               event.packet->dataLength - 1);
                    if (!text.empty())  // Nothing left after cleaning: ignore it
                    {
                        const std::string warn = NetTest_CheckSpam(slot, text);  // Paso 210-211
                        if (!warn.empty())
                            NetTest_PrivateNotice(slot, event.peer, warn);
                        else if (!NetTest_ChatCommand(slot, event.peer, text))  // Paso 420b: "!" = command, not chat
                            NetTest_BroadcastChat(slot, text);  // Paso 202: share it with everyone
                    }
                }
            }
            else if (host == gServer && event.packet->dataLength >= 2 && event.packet->data[0] == 'Y')
            {
                // Paso 220: team chat packet: 'Y', then the letters
                int slot = (int)(intptr_t)event.peer->data;
                if (slot == NET_SPECTATOR_SLOT)  // Paso 196: spectators-only chat
                {
                    const std::string text = NetTest_CleanChat(event.packet->data + 1,
                                                               event.packet->dataLength - 1);
                    if (!text.empty())
                        NetTest_SpectatorChat(event.peer, text, true);
                }
                if (slot >= NetTest_FirstClientSlot() && slot < 8)
                {
                    const std::string text = NetTest_CleanChat(event.packet->data + 1,
                                                               event.packet->dataLength - 1);
                    if (!text.empty())
                    {
                        const std::string warn = NetTest_CheckSpam(slot, text);  // Same anti-spam
                        if (warn.empty())
                            NetTest_TeamChat(slot, text);  // Paso 219: only for that team
                        else
                            NetTest_PrivateNotice(slot, event.peer, warn);
                    }
                }
            }
            else if (host == gClient && event.packet->dataLength >= 3 && event.packet->data[0] == 'M')           
            {
                // Paso 202/208: chat from the server: 'M', who spoke (255 = notice), then the letters
                const int slot = event.packet->data[1];
                const std::string text = NetTest_CleanChat(event.packet->data + 2,
                                                           event.packet->dataLength - 2);
                if (!text.empty() && slot == 255)  // Paso 208: server notice, no name
                {
                    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Notice: " + text + "\n");
                    NetTest_AddChatLine("* " + text);
                }
                else if (!text.empty() && slot >= 0 && slot < 8)
                {
                    gLogging.textOut(FONTCOLORS::GREEN,
                        "[NET] Chat: " + NetTest_GetPlayerName(slot) + ": " + text + "\n");
                    NetTest_AddChatLine(NetTest_GetPlayerName(slot) + ": " + text);  // Paso 203
                }
                else if ((slot == 254 || slot == 253) && event.packet->dataLength >= 4)  // Paso 195-196: a spectator speaks
                {
                    const size_t n = event.packet->data[2];  // Length of the name
                    if (3 + n < event.packet->dataLength)
                    {
                        const std::string name((const char*)event.packet->data + 3, n);
                        const std::string said = NetTest_CleanChat(event.packet->data + 3 + n,
                                                                   event.packet->dataLength - 3 - n);
                        if (!said.empty())
                        {
                            const std::string line = (slot == 253 ? "(SPEC ONLY) " : "(SPEC) ") + name + ": " + said;
                            gLogging.textOut(FONTCOLORS::GREEN, "[NET] Chat: " + line + "\n");
                            NetTest_AddChatLine(line);
                        }
                    }
                }
                else if (!text.empty() && slot >= 16 && slot < 24)  // Paso 220: team phrase
                {
                    const std::string line = "(TEAM) " + NetTest_GetPlayerName(slot - 16) + ": " + text;
                    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Team chat: " + line + "\n");
                    NetTest_AddChatLine(line);
                }
            }
                        else if (host == gClient && event.packet->dataLength >= 2 && event.packet->data[0] == 'X')
            {
                // Step 93: the server rejected us: 'X', then the reason
                gRejectReason.clear();
                for (size_t i = 1; i < event.packet->dataLength && gRejectReason.size() < 60; i++)
                {
                    const char c = (char)event.packet->data[i];
                    if (c >= 32 && c <= 126)  // Only normal letters, numbers and signs
                        gRejectReason.push_back(c);
                }
                if (gRejectReason.empty())
                    gRejectReason = "DIFFERENT GAME FILES";
                gLogging.textOut(FONTCOLORS::RED, "[NET] Rejected by server: " + gRejectReason + "\n");
            }
            else if (host == gClient && event.packet->dataLength >= 2 && event.packet->data[0] == 'H')
            {
                // Paso 82/85: the server told us its game: 'H', episode (0 = still loading), folder name
                const int ep = event.packet->data[1];
                if (ep >= 0 && ep <= 7)
                {
                    gServerGameEpisode = ep;
                    if (ep == 0)
                        gGameDeathmatch = -1;  // Paso 91c: host is in its game selector: forget the old game settings
                    gServerGameFolder.clear();
                    for (size_t i = 2; i < event.packet->dataLength && gServerGameFolder.size() < 40; i++)
                    {
                        const char c = (char)event.packet->data[i];
                        if (c >= 32 && c <= 126)  // Only normal letters, numbers and signs
                            gServerGameFolder.push_back(c);
                    }
                    // Paso 90: count it when the server switches to another real game (0 = loading: ignore)
                    const std::string key = std::to_string(ep) + "|" + gServerGameFolder;
                    if (ep > 0 && key != gLastServerGameKey)
                    {
                        gLastServerGameKey = key;
                        gServerGameChanges++;
                    }
                    gLogging.textOut(FONTCOLORS::GREEN,
                        "[NET] Server game: episode " + std::to_string(ep) + " folder " + gServerGameFolder + "\n");
                }
            }
            else if (host == gClient && event.packet->dataLength >= 2 && event.packet->data[0] == 'a'
                     && gFolderState == 1)
            {
                // Paso 410b: the server's folder list: 'a', how many, then for each:
                // size(4), fingerprint(4), name length(1), name. We check every name again: never trust the server.
                gFolderList.clear();
                const size_t len = event.packet->dataLength;
                const uint8_t* data = event.packet->data;
                const int count = data[1];
                size_t pos = 2;
                bool ok = (count <= 64);
                for (int i = 0; i < count && ok; i++)
                {
                    if (pos + 9 > len) { ok = false; break; }
                    NetFolderFile f;
                    memcpy(&f.size, data + pos, 4);
                    memcpy(&f.crc, data + pos + 4, 4);
                    const size_t nameLen = data[pos + 8];
                    pos += 9;
                    if (pos + nameLen > len) { ok = false; break; }
                    f.name.assign((const char*)data + pos, nameLen);
                    pos += nameLen;
                    if (!NetTest_FolderFileAllowed(f.name) || f.size == 0 || f.size > 4000000)
                        ok = false;  // A name or size we don't accept: refuse the whole folder
                    else
                        gFolderList.push_back(f);
                }
                if (!ok || gFolderList.empty())
                {
                    gFolderState = 4;
                    NetTest_ClientLog("FOLDER LIST refused (empty, damaged or not safe)");
                }
                else
                {
                    gFolderState = 2;
                    uint32_t total = 0;
                    for (const NetFolderFile& f : gFolderList)
                        total += f.size;
                    NetTest_ClientLog("FOLDER LIST: " + std::to_string(gFolderList.size()) + " files, "
                        + std::to_string(total) + " bytes");
                }
            }
            else if (host == gClient && event.packet->dataLength >= 6 && event.packet->data[0] == 'd')
            {
                // Paso 411b: a piece of the folder file we are downloading: 'd', number(1), where it starts(4), bytes
                const int idx = event.packet->data[1];
                uint32_t offset = 0;
                memcpy(&offset, event.packet->data + 2, 4);
                const size_t n = event.packet->dataLength - 6;
                if (gFolderState != 2 || idx != gFolderGetIdx)
                {
                    // Not the file we are waiting for: ignore it
                }
                else if (offset == gFolderGetData.size() && gFolderGetData.size() + n <= gFolderList[idx].size)
                {
                    gFolderGetData.append((const char*)event.packet->data + 6, n);
                    gFolderLastPiece = SDL_GetTicks();
                    if (gFolderGetData.size() == gFolderList[idx].size || n < 1000)
                        NetTest_FinishFolderFile();
                }
                else
                    NetTest_FolderFailed("wrong piece of " + gFolderList[idx].name);
            }
            else if (host == gClient && event.packet->dataLength >= 6 && event.packet->data[0] == 'D')
            {
                // Paso 401d: a piece of the level we are downloading: 'D', level(1), where it starts(4), bytes
                const int level = event.packet->data[1];
                uint32_t offset = 0;
                memcpy(&offset, event.packet->data + 2, 4);
                const size_t n = event.packet->dataLength - 6;
                NetTest_ClientLog("PIECE of level " + std::to_string(level) + " at " + std::to_string(offset)
                    + ", " + std::to_string(n) + " bytes (waiting for level " + std::to_string(gGetLevel) + ")");  // Paso 401f
                if (level != gGetLevel || gGetLevel == 0)
                {
                    // Not the level we are waiting for: ignore it
                }
                else if (offset == gGetData.size() && gGetData.size() + n <= gGetSize)
                {
                    gGetData.append((const char*)event.packet->data + 6, n);
                    if (gGetData.size() == gGetSize || n < 1000)
                        NetTest_FinishDownload();  // Complete (or the server says it ended)
                }
                else
                {
                    gLogging.textOut(FONTCOLORS::RED, "[NET] Level " + std::to_string(level)
                        + ": wrong piece, download cancelled\n");
                    gGetLevel = 0;
                    gGetData.clear();
                }
            }
            else if (host == gClient && event.packet->dataLength >= 2 && event.packet->data[0] == 'A')
            {
                // Paso 124c: the server's level files: 'A', how many, then for each: level(1), size(4), fingerprint(4)
                int count = event.packet->data[1];
                if (count > 99)
                    count = 99;
                if (2 + (size_t)count * 9 > event.packet->dataLength)
                    count = (int)((event.packet->dataLength - 2) / 9);  // Message too short: use only complete ones
                gSrvFileCount = count;
                gSrvFileListNew = true;  // Paso 125b: compare it once our game is loaded
                uint32_t total = 0;
                for (int i = 0; i < count; i++)
                {
                    const uint8_t* p = event.packet->data + 2 + i * 9;
                    gSrvFileLevel[i] = p[0];
                    memcpy(&gSrvFileSize[i], p + 1, 4);
                    memcpy(&gSrvFileCrc[i], p + 5, 4);
                    total += gSrvFileSize[i];
                }
                gLogging.textOut(FONTCOLORS::GREEN, "[NET] Server file list: " + std::to_string(count)
                    + " levels, " + std::to_string(total) + " bytes\n");
            }
            else if (host == gClient && event.packet->dataLength >= 2 && event.packet->dataLength <= 65 &&
                     event.packet->data[0] == 'b')
            {
                // Paso K4-56a: obituary from the server: 'b', then the letters
                NetTest_AddObituary(std::string((const char*)event.packet->data + 1, event.packet->dataLength - 1));
            }
            else if (host == gClient && event.packet->dataLength == 2 && event.packet->data[0] == 'K')
            {
                // The server kicked us because our ping was too high
                gPingKicked = true;
                gLogging.textOut(FONTCOLORS::RED, "[NET] Kicked: ping too high\n");
            }
                        else if (host == gClient && event.packet->dataLength >= 2 && event.packet->data[0] == 'O')
            {
                // Paso 180c: spectators list: 'O', how many, then for each: ping (2), length, letters
                const uint8_t* d = event.packet->data;
                const size_t len = event.packet->dataLength;
                size_t pos = 2;
                int count = 0;
                for (int k = 0; k < d[1] && count < 12; k++)
                {
                    if (pos + 3 > len)
                        break;  // Broken packet: stop here
                    uint16_t ping = 0;
                    memcpy(&ping, d + pos, 2);
                    const size_t n = d[pos + 2];
                    pos += 3;
                    if (pos + n > len)
                        break;
                    gSpecListNames[count].assign((const char*)d + pos, n);
                    gSpecListPing[count] = ping;
                    pos += n;
                    count++;
                }
                gSpecListCount = count;
            }
            else if (host == gClient && event.packet->dataLength == 3 && event.packet->data[0] == 'i')
            {
                gServerFriendlyFire = (event.packet->data[1] != 0) ? 1 : 0;   // Paso FF1
                gServerRun = (event.packet->data[2] != 0);                    // Paso RUN1
            }
            else if (host == gClient && event.packet->dataLength == 3 && event.packet->data[0] == 'x')
            {
                // Paso K4-43a + K4-44g: 'x', 1 = the server allows cheats, then the server's game number
                gServerCheats = (event.packet->data[1] != 0);
                gGameId = event.packet->data[2];
            }
            else if (host == gClient && event.packet->dataLength == 1 && event.packet->data[0] == 'l')
            {
                // Paso K4-40c: the host went back to its menu: forget the old game and wait for a new one
                gGameDeathmatch = -1;
                gHostToLobby = true;
                gIgnoreGameInfo = true;   // Paso K4-40c3
                gLogging.textOut(FONTCOLORS::GREEN, "[NET] Host went back to the menu: waiting\n");
            }
            else if (host == gClient && event.packet->dataLength == 1 && event.packet->data[0] == 'k')
            {
                // Paso K4-40c3: the host started a new game: its settings count again
                gIgnoreGameInfo = false;
                gLogging.textOut(FONTCOLORS::GREEN, "[NET] Host started a new game\n");
            }
            else if (host == gClient && event.packet->dataLength == 10 && event.packet->data[0] == 'e')
            {
                // Paso K4-40a: the match is over: 'e', seconds, then the final score of the 8 players
                for (int i = 0; i < 8; i++)
                    gMatchScores[i] = event.packet->data[2 + i];
                gMatchOverUntil = SDL_GetTicks() + (Uint32)event.packet->data[1] * 1000;
                if (event.packet->data[1] == 0)
                    gMatchOverUntil = 0;   // Paso K4-70a: 0 seconds = the final scores are over, play again now
            }
            else if (host == gClient && event.packet->dataLength == 17 && event.packet->data[0] == 'n')
            {
                // 1.0.1: right after 'e': the same final scores, but they can be below 0 (2 bytes each one)
                for (int i = 0; i < 8; i++)
                {
                    int16_t value = 0;
                    memcpy(&value, event.packet->data + 1 + i*2, 2);
                    gMatchScores[i] = value;
                }
            }
            else if (host == gClient && event.packet->dataLength == 3 && event.packet->data[0] == 't')
            {
                // Paso K4-58b: the round clock from the server: 't', seconds (2 bytes)
                int16_t value = -1;
                memcpy(&value, event.packet->data + 1, 2);
                gClockSec = value;
                gClockAt = SDL_GetTicks();
            }
            else if (host == gClient && event.packet->dataLength == 2 && event.packet->data[0] == 'p')
            {
                gNetPaused = (event.packet->data[1] != 0);   // Paso K4-39a: the host paused or resumed the game
            }
            else if (host == gClient && event.packet->dataLength == 17 && event.packet->data[0] == 'Q')
            {
                // Pings packet: 'Q', then 2 bytes per player (8 players)
                for (int i = 0; i < 8; i++)
                {
                    uint16_t v = 0;
                    memcpy(&v, event.packet->data + 1 + i * 2, 2);
                    gNetPing[i] = v;
                }
            }
            else if (event.packet->dataLength >= 3 && event.packet->data[0] == 'R')
            {
                // Shots packet: 'R', level, count, then per shot: x, y, sprite
                int count = event.packet->data[2];
                if (count > NET_MAX_RAYS) count = NET_MAX_RAYS;
                if (event.packet->dataLength >= (size_t)(3 + count * 11))
                {
                    gRayLevel = event.packet->data[1];
                    for (int i = 0; i < count; i++)
                    {
                        const uint8_t* p = event.packet->data + 3 + i * 11;
                        memcpy(&gRayX[i],      p + 0, 4);
                        memcpy(&gRayY[i],      p + 4, 4);
                        memcpy(&gRaySprite[i], p + 8, 2);
                        gRayOwner[i] = (int8_t)p[10];  // Paso 160
                    }
                    gRayCount = count;
                }
            }
            else if (event.packet->dataLength >= 3 && event.packet->data[0] == 'P')
            {
                // Positions packet: 'P', level, count, then per player: x, y, sprite, dir
                int count = event.packet->data[2];
                if (count > 8) count = 8;
                if (event.packet->dataLength >= (size_t)(3 + count * NET_STRIDE))
                {
                    gNetLevel = event.packet->data[1];
                    for (int i = 0; i < count; i++)
                    {
                        const uint8_t* p = event.packet->data + 3 + i * NET_STRIDE;
                        memcpy(&gNetPosX[i],   p + 0, 4);
                        memcpy(&gNetPosY[i],   p + 4, 4);
                        memcpy(&gNetSprite[i], p + 8, 2);
                        memcpy(&gNetDir[i],    p + 10, 1);
                        gNetFlags[i] = p[11];  // Paso 159
                        Ride_Read(p + 12, gNetRide[i]);   // Paso K4-75b
                    }
                    gNetPosCount = count;
                    gNetPosTime = SDL_GetTicks();   // Paso K4-68d
                }
            }
            else
            {
                gLogging.textOut(FONTCOLORS::GREEN,
                    std::string("[NET] ") + who + ": message received: "
                    + std::string((const char*)event.packet->data, std::min<size_t>(event.packet->dataLength, 40)) + "\n");
            }
            enet_packet_destroy(event.packet);  // Free the message memory
            break;

            case ENET_EVENT_TYPE_DISCONNECT:
            gLogging.textOut(FONTCOLORS::GREEN,
                std::string("[NET] ") + who + ": disconnected\n");
            if (host == gServer)
            {
                NetTest_ServerForgetPeer(event.peer);   // Paso K4-42c
                NetRooms_Release(event.peer->address);  // Paso SALA5: its place in the relay is free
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
    // Paso K4-44a: tell the server which cheats I have on (when they change, and once per second)
    {
        static uint8_t lastBits = 255;
        static Uint32 lastTime = 0;
        const auto &c = gBehaviorEngine.mCheatmode;
        const uint8_t bits = (c.god ? 1 : 0) | (c.jump ? 2 : 0) | (c.noclipping ? 4 : 0);
        if (bits != lastBits || SDL_GetTicks() - lastTime > 1000)
        {
            lastBits = bits;
            lastTime = SDL_GetTicks();
            const uint8_t msg[2] = { 'y', bits };
            enet_peer_send(gPeer, 0, enet_packet_create(msg, 2, ENET_PACKET_FLAG_RELIABLE));
        }
    }

    // Paso K4-28p: once per second, while our game runs, say "I am inside a game"
    {
        static Uint32 lastInGameMsg = 0;
        if (gMyInGameTime != 0 && SDL_GetTicks() - gMyInGameTime < 2000 &&   // Paso K4-29c: level loads pause us
            SDL_GetTicks() - lastInGameMsg > 300)                            // Paso K4-29c: ~3 per second
        {
            lastInGameMsg = SDL_GetTicks();
            const uint8_t h = 'h';
            ENetPacket* p = enet_packet_create(&h, 1, 0);   // Paso K4-29c: fast packet, the next one covers a loss
            enet_peer_send(gPeer, 1, p);
        }
    }
    // Paso K4-35a: if we changed our name (or team) in the menu, tell the server again
    {
        static std::string lastNameMsg;
        static Uint32 lastNameCheck = 0;
        if (SDL_GetTicks() - lastNameCheck > 1000)
        {
            lastNameCheck = SDL_GetTicks();
            const std::string msg = NetTest_NameMessage();   // Paso K4-66c: + character
            static int lastNameSlot = -1;   // Paso K4-66c: a spectator that gets a Keen says it again
            if (lastNameMsg.empty())
            {
                lastNameMsg = msg;   // first check: the connect message already sent it
                lastNameSlot = gMySlot;
            }
            else if (msg != lastNameMsg || gMySlot != lastNameSlot)
            {
                lastNameMsg = msg;
                lastNameSlot = gMySlot;
                ENetPacket* p = enet_packet_create(msg.data(), msg.size(), ENET_PACKET_FLAG_RELIABLE);
                enet_peer_send(gPeer, 0, p);
            }
        }
    }

    // Paso K4-30a: while we watch as a spectator, tell the server where our camera looks (~3 per second)
    {
        static Uint32 lastCamMsg = 0;
        if (gMyCamTime != 0 && SDL_GetTicks() - gMyCamTime < 1000 &&
            SDL_GetTicks() - lastCamMsg > 300)
        {
            lastCamMsg = SDL_GetTicks();
            uint8_t msg[9];
            msg[0] = 'w';
            const int32_t x = gMyCamX, y = gMyCamY;
            memcpy(msg + 1, &x, 4);
            memcpy(msg + 5, &y, 4);
            ENetPacket* p = enet_packet_create(msg, 9, 0);  // Fast packet, the next one covers a loss
            enet_peer_send(gPeer, 1, p);
        }
    }

    const int cmds[8] = { IC_LEFT, IC_RIGHT, IC_UP, IC_DOWN,
                          IC_JUMP, IC_POGO, IC_FIRE, IC_RUN };
    uint16_t bits = 0;
    for (int i = 0; i < 8; i++)
    {
        if (Opt_MyKey(cmds[i]))
            bits |= (1 << i);  // Turn on the "light" for this key
    }
    // Step K2: all 8 key bits are used, so the bomb key travels as UP+DOWN together
    // (nobody holds both at once, and they do nothing inside Keen 1 levels)
    if (gInput.getRawKeyCommand(0, IC_BOMB))
        bits |= (1 << 0) | (1 << 1);  // Step K3: LEFT+RIGHT, so UP and DOWN stay free to aim the bomb
            else if ((bits & 3) == 3)
        bits &= ~(1 << 1);  // Paso K4-60d: both arrows by accident: send only LEFT, so it is never taken for a bomb
    if (Chat_IsTyping() || gNetBlockInput || gMenuController.active() || gNetMsgBoxOpen || gWaitNextLevel || gOutOfLives)  // Paso 116g + 116o + K4-44k: watching or a message = no keys
    bits = 0;  // Paso 205: while writing or joining, our Keen holds no keys
        
    // Paso 148: every frame, send a numbered copy of the keys of the last 8 frames
    {
        for (int k = 7; k > 0; k--)
            gInputHist[k] = gInputHist[k - 1];  // Move older frames one place back
        gInputHist[0] = (uint8_t)bits;          // This frame
        gInputSeq++;
        uint8_t buf[29];   // Paso K4-75b: it was 24
        buf[0] = 'U';
        memcpy(buf + 1, &gInputSeq, 4);
        memcpy(buf + 5, gInputHist, 8);
        size_t len = 13;
        if (gMyPosValid && SDL_GetTicks() - gMyPosTime < 1000)  // Paso 157 + K4-28m: only while we really play
        {
            memcpy(buf + 13, &gMyPosX, 4);
            memcpy(buf + 17, &gMyPosY, 4);
            memcpy(buf + 21, &gMySprite, 2);
            memcpy(buf + 23, &gMyDir, 1);
            Ride_Write(buf + 24, gMyRide);   // Paso K4-75b
            len = 29;
        }
        ENetPacket* up = enet_packet_create(buf, len, 0);  // 0 = not reliable (the copies cover losses)
        enet_peer_send(gPeer, 1, up);
        enet_host_flush(gClient);
    }
}

// Server: sends everyone's name to every client, once per second.
static void NetTest_SendNames()
{
    if (gServer == nullptr || gServer->connectedPeers == 0)
        return;  // Not a server, or nobody connected
    if (gLobbySince != 0)
        return;   // Paso K4-40c2: the host is in its menu: no game is announced until a new one starts
    static Uint32 lastSent = 0;
    if (SDL_GetTicks() - lastSent < 1000)
        return;  // Once per second is enough
    lastSent = SDL_GetTicks();
    {   // Paso K4-43a: tell everybody if cheats are allowed
        const uint8_t cheatMsg[3] = { 'x', (uint8_t)(gCfgCheats ? 1 : 0), gGameId };   // Paso K4-44g: + game number
        enet_host_broadcast(gServer, 0, enet_packet_create(cheatMsg, 3, ENET_PACKET_FLAG_RELIABLE));
    }

    // Paso K4-39a: once per second, tell everybody if the game is paused (players who just arrived too)
    {
        const uint8_t pauseMsg[2] = { 'p', (uint8_t)(gNetPaused ? 1 : 0) };
        enet_host_broadcast(gServer, 0, enet_packet_create(pauseMsg, 2, ENET_PACKET_FLAG_RELIABLE));
    }

    if (!gDedicated)
    {
        const std::string newName = GetMyPlayerName();
        // Paso K4-35c: the host changed its name in the menu: tell everybody
        if (!gNetNames[0].empty() && gNetNames[0] != newName)
            NetTest_ServerNotice(gNetNames[0] + " IS NOW " + newName);
        gNetNames[0] = newName;  // The host is always player 1 (Paso 111g: not if dedicated)
        // Paso 603b: the host keeps its name: a player or spectator with the same one gets a number
        for (int s = 1; s < 8; s++)
            if (gSlotUsed[s] && !newName.empty() && gNetNames[s] == newName)
            {
                gNetNames[s] = NetTest_UniqueName(newName, s, -1);
                NetTest_ServerNotice(newName + " IS NOW " + gNetNames[s]);
            }
        for (int p = 0; p < (int)gServer->peerCount && p < 12; p++)
            if (gServer->peers[p].state == ENET_PEER_STATE_CONNECTED && !newName.empty() &&
                (int)(intptr_t)gServer->peers[p].data == NET_SPECTATOR_SLOT && gPeerNames[p] == newName)
            {
                gPeerNames[p] = NetTest_UniqueName(newName, -1, p);
                NetTest_ServerNotice(newName + " IS NOW " + gPeerNames[p]);
            }
    }

    // 'L', then for each of the 8 players: how many letters, then the letters
    std::string msg = "L";
    for (int i = 0; i < 8; i++)
    {
        std::string name = gSlotUsed[i] ? gNetNames[i] : "";
        if (name.size() > 12)
            name.resize(12);
        msg.push_back((char)name.size());
        msg += name;
    }
    // Paso 305: then the team of each of the 8 players (0 = RED, 1 = BLUE)
    for (int i = 0; i < 8; i++)
        msg.push_back((char)(NetTest_GetPlayerTeam(i) == 1 ? 1 : 0));
    // Paso K4-66c: then the character of each of the 8 players (0-11)
    for (int i = 0; i < 8; i++)
        msg.push_back((char)(gSlotUsed[i] ? gK4Skin[i] : 0));
    ENetPacket* packet = enet_packet_create(msg.data(), msg.size(),
                                            ENET_PACKET_FLAG_RELIABLE);
    enet_host_broadcast(gServer, 0, packet);
    
    // Paso 180b: then the spectators: 'O', how many, then for each: ping (2 bytes), name length, letters
    std::string specMsg = "O";
    std::string body;
    int specCount = 0;
    for (size_t p = 0; p < gServer->peerCount && p < 12; p++)
    {
        ENetPeer* peer = &gServer->peers[p];
        if (peer->state != ENET_PEER_STATE_CONNECTED ||
            (int)(intptr_t)peer->data != NET_SPECTATOR_SLOT)
            continue;  // Not a spectator
        std::string name = gPeerNames[p].empty() ? "SPECTATOR" : gPeerNames[p];
        if (name.size() > 12)
            name.resize(12);
        const uint16_t ping = (uint16_t)std::min<uint32_t>(peer->roundTripTime, 9999);
        body.append((const char*)&ping, 2);
        body.push_back((char)name.size());
        body += name;
        gSpecListNames[specCount] = name;  // Paso 180c: the server keeps the list too
        gSpecListPing[specCount] = ping;
        specCount++;
    }
    gSpecListCount = specCount;  // Paso 180c
    specMsg.push_back((char)specCount);
    specMsg += body;
    ENetPacket* specPacket = enet_packet_create(specMsg.data(), specMsg.size(),
                                                ENET_PACKET_FLAG_RELIABLE);
    enet_host_broadcast(gServer, 0, specPacket);
}

// Server: reads each player's ping (time to go and come back, in ms).
static void NetTest_ReadPings()
{
    if (gServer == nullptr)
        return;  // Only the server measures pings
    for (int i = 0; i < 8; i++)
        gNetPing[i] = 0;  // Start at 0 (host and empty slots)
    for (size_t p = 0; p < gServer->peerCount; p++)
    {
        ENetPeer* peer = &gServer->peers[p];
        if (peer->state != ENET_PEER_STATE_CONNECTED)
            continue;  // Nobody on this connection
        int slot = (int)(intptr_t)peer->data;
        if (slot >= NetTest_FirstClientSlot() && slot < 8)
            gNetPing[slot] = (int)peer->roundTripTime;
    }
}

// Server: sends everyone's ping to every client, once per second.
static void NetTest_SendPings()
{
    if (gServer == nullptr || gServer->connectedPeers == 0)
        return;  // Not a server, or nobody connected
    static Uint32 lastSent = 0;
    if (SDL_GetTicks() - lastSent < 1000)
        return;  // Once per second is enough
    lastSent = SDL_GetTicks();

    // 'Q', then 2 bytes per player (8 players) = 17 bytes
    uint8_t buf[17];
    buf[0] = 'Q';
    for (int i = 0; i < 8; i++)
    {
        int ping = gNetPing[i];
        if (ping > 9999)
            ping = 9999;  // Big enough to show ">999"
        uint16_t v = (uint16_t)ping;
        memcpy(buf + 1 + i * 2, &v, 2);
    }
    ENetPacket* packet = enet_packet_create(buf, 17, 0);  // 0 = not reliable
    enet_host_broadcast(gServer, 0, packet);
}

// Server: kicks players whose ping stays above the limit for 5 seconds.
static void NetTest_CheckPings()
{
    if (gServer == nullptr || gMaxPing <= 0)
        return;  // Not a server, or no limit
    const Uint32 now = SDL_GetTicks();
    for (size_t p = 0; p < gServer->peerCount; p++)
    {
        ENetPeer* peer = &gServer->peers[p];
        if (peer->state != ENET_PEER_STATE_CONNECTED)
            continue;
        int slot = (int)(intptr_t)peer->data;
        if (slot < NetTest_FirstClientSlot() || slot >= 8)
            continue;
        if (now - gJoinTime[slot] < 10000)
            continue;  // Just joined: ENet is still measuring
        if ((int)peer->roundTripTime <= gMaxPing)
        {
            gHighPingSince[slot] = 0;  // Ping is fine: reset the stopwatch
            continue;
        }
        if (gHighPingSince[slot] == 0)
        {
            gHighPingSince[slot] = now;  // Too high: start the stopwatch
            continue;
        }
        if (now - gHighPingSince[slot] >= 5000)
        {
            uint8_t msg[2] = { 'K', 0 };  // 'K' = "kicked: ping too high"
            ENetPacket* packet = enet_packet_create(msg, 2, ENET_PACKET_FLAG_RELIABLE);
            enet_peer_send(peer, 0, packet);
            enet_peer_disconnect_later(peer, 0);  // Close after sending the note
            gHighPingSince[slot] = 0;
            gKickedNow[slot] = true;  // Paso 208: so it does not also say LEFT
            NetTest_ServerNotice(NetTest_GetPlayerName(slot) + " KICKED (HIGH PING)");
            gLogging.textOut(FONTCOLORS::RED,
                "[NET] Player " + std::to_string(slot + 1) + " kicked: ping too high\n");
        }
    }
}

// Paso 149: Server: each frame, use the next numbered keys of every player, in order
static void NetTest_ApplyNumberedInput()
{
    if (gServer == nullptr)
        return;  // Only the server does this
    static int waits[8] = {0}, skips[8] = {0};  // Paso 150: counters for the log
    static Uint32 sLastKeys[8] = {0};           // Paso K4-68h: when we last used keys of each player
    static Uint32 lastLog = 0;
    const int cmds[8] = { IC_LEFT, IC_RIGHT, IC_UP, IC_DOWN,
                          IC_JUMP, IC_POGO, IC_FIRE, IC_RUN };
    for (int slot = NetTest_FirstClientSlot(); slot < 8; slot++)
    {
        if (gInNext[slot] == 0)
            continue;  // This player has not sent numbered keys yet
        if (gInLatest[slot] > gInNext[slot] + 32)
        {
            gInNext[slot] = gInLatest[slot] - 2;  // Paso 155: very far behind (loading, lag spike): jump ahead
            skips[slot]++;
        }
        else if (gInLatest[slot] > gInNext[slot] + 4)
        {
            gInNext[slot]++;  // Paso 153: a bit behind: drop only ONE frame
            skips[slot]++;
        }
        const uint32_t s = gInNext[slot];
        if (gInBufSeq[slot][s % 64] != s)
        {
            waits[slot]++;
            // Paso K4-68h: no keys for half a second: release them, so his Keen does not walk or shoot alone
            if (SDL_GetTicks() - sLastKeys[slot] > 500)
            {
                gRemoteInput[slot] = 0;
                for (int c = 0; c < MAX_COMMANDS; c++)
                    gInput.setRemoteCommand(slot, c, false);
            }
            continue;  // This frame has not arrived yet: keep the last keys and wait
        }
        const uint8_t bits = gInBuf[slot][s % 64];
        sLastKeys[slot] = SDL_GetTicks();   // Paso K4-68h
        gInNext[slot]++;
        gRemoteInput[slot] = bits;
        for (int i = 0; i < 8; i++)
            gInput.setRemoteCommand(slot, cmds[i], (bits & (1 << i)) != 0);
        // Step K2: UP+DOWN together = the bomb key (see NetTest_SendInput)
        const bool bomb = (bits & 3) == 3;  // Step K3: LEFT+RIGHT together = bomb key
        gInput.setRemoteCommand(slot, IC_BOMB, bomb);
        if (bomb)
        {
            gInput.setRemoteCommand(slot, IC_LEFT, false);
            gInput.setRemoteCommand(slot, IC_RIGHT, false);
        }
    }
    // Paso 150: every 5 seconds, write what happened
    if (SDL_GetTicks() - lastLog >= 5000)
    {
        lastLog = SDL_GetTicks();
        for (int slot = NetTest_FirstClientSlot(); slot < 8; slot++)
        {
            if (gInNext[slot] == 0)
                continue;
            gLogging.textOut(FONTCOLORS::GREEN,
                "[NET] P" + std::to_string(slot + 1)
                + " keys: waited " + std::to_string(waits[slot])
                + ", skipped " + std::to_string(skips[slot])
                + ", in line " + std::to_string((int)(gInLatest[slot] - gInNext[slot])) + "\n");
            waits[slot] = skips[slot] = 0;
        }
    }
}

// Paso 182b: Client: the Join/Watch key asks the server to switch: 'B'
bool Input_TakeJoinWatchPress();  // lives in CInput.cpp
static void NetTest_SendJoinWatch()
{
    if (!Input_TakeJoinWatchPress())
        return;  // Not pressed
// Paso K4-58a3: the host can't become a spectator: say it instead of doing nothing
    if (gServer != nullptr && !gDedicated && !gMenuController.active())
    {
        static Uint32 lastHint = 0;
        if (lastHint == 0 || SDL_GetTicks() - lastHint > 3000)   // not more than once every 3 seconds
        {
            lastHint = SDL_GetTicks();
            NetTest_AddChatLine("* THE HOST CAN'T WATCH");
        }
        return;
    }
    if (gClient == nullptr || gPeer == nullptr || gPeer->state != ENET_PEER_STATE_CONNECTED)
        return;  // Not online as a client (the host cannot watch)
    const char msg = 'B';  // 'B' = "I want to switch (join or watch)"
    ENetPacket* packet = enet_packet_create(&msg, 1, ENET_PACKET_FLAG_RELIABLE);
    enet_peer_send(gPeer, 0, packet);
    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Asked the server to switch (join/watch)\n");
    // Paso 185a: a spectator pressing J enters or leaves the line; a player never is in line
    if (gMySlot == NET_SPECTATOR_SLOT)
        gInLine = !gInLine;
    else
        gInLine = false;
}

static bool gDedicatedHidden = true;  // Paso 122a: dedicated: the game window starts hidden

// Paso 112b: dedicated: show the server state in the window title, once per second
static void NetTest_UpdateDedicatedTitle()
{
    if (!gDedicated || gServer == nullptr)
        return;
    static Uint32 lastTime = 0;
    if (SDL_GetTicks() - lastTime < 1000)
        return;
    lastTime = SDL_GetTicks();
    int players = 0;
    for (int i = 0; i < 8; i++)
        if (gSlotUsed[i])
            players++;
    int specs = 0;
    for (size_t p = 0; p < gServer->peerCount; p++)
        if (gServer->peers[p].state == ENET_PEER_STATE_CONNECTED &&
            (int)(intptr_t)gServer->peers[p].data == NET_SPECTATOR_SLOT)
            specs++;
    const std::string title = "NG DEDICATED SERVER - port " + std::to_string(gNetPort)
        + " - players " + std::to_string(players) + "/" + std::to_string(gServerMaxPlayers)
        + " - spectators " + std::to_string(specs);
    // Paso 112b: the game may recreate its window, so look for the newest one (numbers 1 to 32)
    SDL_Window* win = nullptr;
    int winId = 0;
    for (int id = 1; id <= 32; id++)
    {
        SDL_Window* w = SDL_GetWindowFromID(id);
        if (w != nullptr)
        {
            win = w;
            winId = id;
        }
    }
    static int lastLoggedId = -1;
    if (winId != lastLoggedId)
    {
        lastLoggedId = winId;
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Title window number: " + std::to_string(winId) + "\n");
                SDL_RendererInfo info;  // Paso 122b: write in the log how the window draws
        if (win != nullptr && SDL_GetRenderer(win) != nullptr &&
            SDL_GetRendererInfo(SDL_GetRenderer(win), &info) == 0)
            gLogging.textOut(FONTCOLORS::GREEN, std::string("[NET] Window draws with: ") + info.name + "\n");
    }
    if (win != nullptr)
    {
        SDL_SetWindowTitle(win, title.c_str());
        // Paso 122a: keep the game window hidden or shown, as the console asked
        const bool isHidden = (SDL_GetWindowFlags(win) & SDL_WINDOW_HIDDEN) != 0;
        if (gDedicatedHidden && !isHidden)
            SDL_HideWindow(win);
        else if (!gDedicatedHidden && isHidden)
        {
            SDL_ShowWindow(win);
            SDL_RaiseWindow(win);
        }
    }
}

extern int gCycleNextLevel;  // Paso 115c: lives in CPlayGameLevel.cpp
extern Uint32 gCycleAt;      // Paso 115c: lives in CPlayGameLevel.cpp
extern int gDMLevel;         // Paso 115c: lives in CPlayGameVorticon.cpp (current Deathmatch map)
extern bool DEATHMATCH;      // Paso 115c: lives in CPlayGameLevel.cpp

// Paso 119c: write one line in the console window
static void NetTest_ConsolePrint(const std::string& text)
{
    printf("%s\n", text.c_str());
    fflush(stdout);
}

// Paso 119c: the IP of a connection, as text
static std::string NetTest_PeerIp(ENetPeer* peer)
{
    char ipText[64] = {0};
    const ENetAddress real = NetTest_RealAddress(peer->address);   // Paso SALA5
    enet_address_get_host_ip(&real, ipText, sizeof(ipText));
    return ipText;
}

// Paso SALA5: who is really there. Through the relay, only the host knows the address of each player:
// it is for the bans, and it is never sent to the others
static ENetAddress NetTest_RealAddress(const ENetAddress& seen)
{
    ENetAddress real = seen;
    NetRooms_RealAddress(seen, real);
    return real;
}
// true = it comes from the relay, but we do not know who it is: its address is the one of everybody
static bool NetTest_IsUnknownRelay(const ENetAddress& seen)
{
    ENetAddress real;
    return NetRooms_IsRelayAddress(seen) && !NetRooms_RealAddress(seen, real);
}

// Paso SALA5: Server: every frame
static void NetTest_RoomHostTick()
{
    if (gServer == nullptr || !NetRooms_IsHostOpen())
        return;
    NetRooms_UpdateHost();
    ENetAddress lost;
    while (NetRooms_TakeLost(lost))   // The relay does not work for this player any more
        for (size_t p = 0; p < gServer->peerCount; p++)
        {
            ENetPeer* peer = &gServer->peers[p];
            if (peer->state != ENET_PEER_STATE_DISCONNECTED && peer->address.host == lost.host && peer->address.port == lost.port)
            {
                NetTest_ServerForgetPeer(peer);
                enet_peer_disconnect_now(peer, 0);
            }
        }

    NetRoomInfo info;
    info.name = NetTest_RoomName();
    info.version = NETGENIUS_VERSION;
    info.maxPlayers = gServerMaxPlayers;
    info.dedicated = gDedicated;
    info.deathmatch = DEATHMATCH;
    info.teams = DEATHMATCH && gTeams;
    if (gNetGameReady)
    {
        info.episode = gKeenFiles.exeFile.getEpisode();
        info.folder = NetTest_GameFolderName();
    }
    info.playing = gServerKeensTime != 0 && SDL_GetTicks() - gServerKeensTime < 3000;
    info.level = info.playing ? gServerGameLevel : 0;
    for (int i = 0; i < 8; i++)
        if (gSlotUsed[i])
            info.players++;
    for (size_t p = 0; p < gServer->peerCount; p++)
        if (gServer->peers[p].state == ENET_PEER_STATE_CONNECTED &&
            (int)(intptr_t)gServer->peers[p].data == NET_SPECTATOR_SLOT)
            info.spectators++;
    NetRooms_SetPublic(gRoomPublic, info);

    const std::string news = NetRooms_TakeNews();
    if (!news.empty())
    {
        gRoomNews = news;
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] " + news + "\n");
        NetTest_ConsoleEvent(news);
    }
    static std::string lastCode;
    const std::string code = NetRooms_GetCode();
    if (code != lastCode)
    {
        lastCode = code;
        if (!code.empty())
            NetTest_ConsoleEvent("Room code: " + code + (gRoomPublic ? "   (public)" : "   (private)"));
    }
}

// Paso SALA6: ---------- what the windows of the game use ----------
// Opens this PC as a host, from the game list. Afterwards the player chooses a game, as with "-server"
bool NetTest_HostRoom(int connection, bool isPublic, const std::string& name)
{
    NetTest_StopClient();
    NetTest_StopServer();
    for (int i = 1; i < 8; i++)
        gSlotUsed[i] = false;
    gRoomConnection = connection;
    gRoomPublic = isPublic;
    gRoomName = name;
    return NetTest_StartServer();
}
bool NetTest_IsRoomOpen()                    { return gServer != nullptr && NetRooms_IsHostOpen(); }
std::string NetTest_GetRoomCode()            { return NetRooms_GetCode(); }
std::string NetTest_GetRoomNews()            { return gRoomNews; }
int  NetTest_GetRoomConnection()             { return NetRooms_GetHostConnection(); }
bool NetTest_IsRoomPublic()                  { return gRoomPublic; }
void NetTest_SetRoomPublic(bool isPublic)    { gRoomPublic = isPublic; }
bool NetTest_IsRoomListed()                  { return NetRooms_IsListed(); }
int  NetTest_GetNetVersion()                 { return NET_PROTOCOL_VERSION; }

// Enters another room, or a server with its IP. Everything of an older server is forgotten
bool NetTest_JoinRoom(const std::string& code, int connection)
{
    NetTest_StopClient();
    NetTest_StopServer();
    gJoinConnection = connection;
    gRoomAgain = false;
    gWasConnected = false;
    gGameDeathmatch = -1;
    gMySlot = -1;
    gActiveMask = 0xFF;
    gInLine = false;
    gServerGameEpisode = 0;
    gServerGameFolder.clear();
    return NetTest_Connect(code.c_str());
}
// Paso SALA6: ---------- end ----------

// Paso 119d: send a connection away with a reason (players and spectators)
static void NetTest_KickPeer(ENetPeer* peer, const std::string& reason)
{
    const int slot = (int)(intptr_t)peer->data;
    const size_t seat = peer - gServer->peers;
    std::string name;
    if (slot >= 0 && slot < 8)
    {
        name = NetTest_GetPlayerName(slot);
        gKickedNow[slot] = true;  // So it does not also say LEFT
    }
    else
        name = (seat < 12 && !gPeerNames[seat].empty()) ? gPeerNames[seat] : "SPECTATOR";
    const std::string msg = "X" + reason;  // 'X' = "rejected", then the reason
    ENetPacket* packet = enet_packet_create(msg.data(), msg.size(), ENET_PACKET_FLAG_RELIABLE);
    enet_peer_send(peer, 0, packet);
    enet_peer_disconnect_later(peer, 0);  // Close after sending the note
    NetTest_ServerNotice(name + " " + reason);   // Paso CON1: it also goes to the console
}

// Paso 120a: banned IPs (each line of banlist.txt: IP, a space, then a note like the name)
static std::vector<std::string> gBanIps;
static std::vector<std::string> gBanNotes;
static bool gBanLoaded = false;

// Paso 120a: banlist.txt lives next to cgenius.exe
static std::string NetTest_BanListPath()
{
    char* base = SDL_GetBasePath();
    std::string path = std::string(base ? base : "") + "banlist.txt";
    if (base)
        SDL_free(base);
    return path;
}

// Paso 120a: read banlist.txt (only the first time)
static void NetTest_LoadBans()
{
    if (gBanLoaded)
        return;
    gBanLoaded = true;
    std::ifstream file(NetTest_BanListPath());
    std::string line;
    while (std::getline(file, line))
    {
        while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
            line.pop_back();
        if (line.empty() || line[0] == '#')
            continue;  // Empty line or comment
        const size_t space = line.find(' ');
        gBanIps.push_back(line.substr(0, space));
        gBanNotes.push_back(space == std::string::npos ? "" : line.substr(space + 1));
    }
}

// Paso 120a: write the whole list back to banlist.txt
static void NetTest_SaveBans()
{
    std::ofstream file(NetTest_BanListPath());
    if (!file)
    {
        NetTest_ConsolePrint("Could not write banlist.txt");
        return;
    }
    file << "# Banned IPs: one per line, IP then a note (NetGenius dedicated server)\n";  // Paso 505c
    for (size_t i = 0; i < gBanIps.size(); i++)
        file << gBanIps[i] << " " << gBanNotes[i] << "\n";
}

// Paso 120a: true if this IP is in the list
static bool NetTest_IsBanned(const std::string& ip)
{
    NetTest_LoadBans();
    for (const std::string& b : gBanIps)
        if (b == ip)
            return true;
    return false;
}

// Paso BAN1: true if this address belongs to this same PC (127.0.0.1 or its own network address).
// The relay of NukemNet hands us all its players from here, so this address does not say who they are.
// How it works: a PC can only open a socket on an address of its own.
static bool NetTest_IsOwnAddress(const ENetAddress& address)
{
    ENetSocket sock = enet_socket_create(ENET_SOCKET_TYPE_DATAGRAM);
    if (sock == ENET_SOCKET_NULL)
        return false;
    ENetAddress test;
    test.host = address.host;
    test.port = 0;  // Any free port
    const bool own = enet_socket_bind(sock, &test) == 0;
    enet_socket_destroy(sock);
    return own;
}

// Paso 119c: what to do with one typed line
static void NetTest_ConsoleCommand(const std::string& line)
{
    if (line.empty())
        return;
    NetTest_ServerLog("CONSOLE: " + line);
    // Split: first word = command (in capitals), the rest = what comes after it
    const size_t space = line.find(' ');
    std::string cmd = line.substr(0, space);
    const std::string rest = (space == std::string::npos) ? "" : line.substr(space + 1);
    for (char& c : cmd)
        c = (char)toupper((unsigned char)c);

    if (cmd == "HELP")
    {
        NetTest_ConsolePrint("HELP            this list");
        NetTest_ConsolePrint("SAY text        chat to everyone as SERVER");
        NetTest_ConsolePrint("PLAYERS         who is connected");
        NetTest_ConsolePrint("KICK number     send away the [number] shown by PLAYERS");
        NetTest_ConsolePrint("BAN number      kick and save its IP in banlist.txt");
        NetTest_ConsolePrint("BANLIST         show the banned IPs");
        NetTest_ConsolePrint("UNBAN n or ip   remove a ban (n = the (number) shown by BANLIST)");
        NetTest_ConsolePrint("CONFIG          show the settings (CONFIG RELOAD = read server.cfg again)");
        NetTest_ConsolePrint("CYCLE           show the order of the map cycle");
        NetTest_ConsolePrint("FILES           list the level files the server can send");
        NetTest_ConsolePrint("FOLDER          list all the files of the game folder");
        NetTest_ConsolePrint("MAP n / MAP NEXT change to level n, or to the next map of the cycle");
        NetTest_ConsolePrint("MODE dm / coop  change between Deathmatch and CO-OP");
        NetTest_ConsolePrint("FRAGLIMIT 0-100 TIMELIMIT 0-60  MONSTERS 0/1  SUICIDE 0/1  TEAMS 0/1");
        NetTest_ConsolePrint("ITEMS fast/normal/off  AMMO 5/10/99  SHIELD 0/2/3/5  LIVES 0/1/3/5/9");
        NetTest_ConsolePrint("RUN 0/1         0 = nobody can run, 1 = the RUN key works (at once)");
        NetTest_ConsolePrint("                (Deathmatch options: used from the next map)");
        NetTest_ConsolePrint("COOPLIVES 1/2/3/4/5/9  lives in CO-OP (used from the next campaign)");
        NetTest_ConsolePrint("ROOM            show the code of the room");   // Paso SALA5
        NetTest_ConsolePrint("PUBLIC ON/OFF   put the room in the public list, or take it out");
        NetTest_ConsolePrint("SHOW / HIDE     show or hide the game window");
        NetTest_ConsolePrint("QUIT            close the server");
        NetTest_ConsolePrint("MAXPING ms      kick players above this ping (0 = no limit)");
        NetTest_ConsolePrint("MAXSPEC n       how many spectators may watch (0 to 4)");
        NetTest_ConsolePrint("SPECCHAT 0/1    0 = spectators only talk among themselves");
        NetTest_ConsolePrint("VOTES ON/OFF    let the players vote with !vote, or not");  // Paso K4-75c
        NetTest_ConsolePrint("AUTOUPDATE ON/OFF  install new versions of NetGenius by itself, or not");  // Paso UPD5
        NetTest_ConsolePrint("SOUND ON/OFF    turn the server's sound on or off (for streaming)");
    }
    else if (cmd == "SAY")
    {
        if (rest.empty())
            NetTest_ConsolePrint("Use: SAY text");
        else
            NetTest_HostChat(rest);
    }
    else if (cmd == "PLAYERS")
    {
        if (gServer == nullptr)
        {
            NetTest_ConsolePrint("Server not running");
            return;
        }
        int count = 0;
        for (size_t p = 0; p < gServer->peerCount && p < 12; p++)
        {
            ENetPeer* peer = &gServer->peers[p];
            if (peer->state != ENET_PEER_STATE_CONNECTED)
                continue;
            const int slot = (int)(intptr_t)peer->data;
            std::string who;
            if (slot >= 0 && slot < 8)
            {
                who = "P" + std::to_string(slot + 1) + "  " + NetTest_GetPlayerName(slot);
                if (gTeams)
                    who += (NetTest_GetPlayerTeam(slot) == 1) ? "  BLUE" : "  RED";
            }
            else if (slot == NET_SPECTATOR_SLOT)
                who = "SPEC  " + (gPeerNames[p].empty() ? std::string("SPECTATOR") : gPeerNames[p]);
            else
                continue;  // Being rejected: not really here
            NetTest_ConsolePrint("[" + std::to_string(p + 1) + "] " + who + "  ping " + std::to_string(peer->roundTripTime)
                + "  ip " + NetTest_PeerIp(peer) + (NetRooms_IsRelayAddress(peer->address) ? "  (relay)" : ""));
            count++;
        }
        NetTest_ConsolePrint(std::to_string(count) + " connected");
    }
    else if (cmd == "KICK")
    {
        const int id = rest.empty() ? -1 : std::atoi(rest.c_str());
        if (gServer == nullptr || id < 1 || id > 12 || id > (int)gServer->peerCount ||
            gServer->peers[id - 1].state != ENET_PEER_STATE_CONNECTED)
        {
            NetTest_ConsolePrint("Use: KICK number (the [number] shown by PLAYERS)");
            return;
        }
        NetTest_KickPeer(&gServer->peers[id - 1], "KICKED BY SERVER");
    }
        else if (cmd == "MAXPING")  // Paso 119e
    {
        if (!rest.empty())
            NetTest_SetMaxPing(std::atoi(rest.c_str()));
        NetTest_ConsolePrint("Ping limit: " + (gMaxPing == 0 ? std::string("none") : std::to_string(gMaxPing) + " ms"));
    }
    else if (cmd == "MAXSPEC")  // Paso 119e
    {
        if (!rest.empty())
            NetTest_SetMaxSpectators(std::atoi(rest.c_str()));
        NetTest_ConsolePrint("Max spectators: " + std::to_string(gServerMaxSpectators));
    }
    else if (cmd == "VOTES")  // Paso K4-75c: only until the server closes; server.cfg is not changed
    {
        std::string want = rest;
        for (char& c : want)
            c = (char)toupper((unsigned char)c);
        if (want == "ON" || want == "1" || want == "OFF" || want == "0")
        {
            const bool on = (want == "ON" || want == "1");
            if (on != gVotesOn)
            {
                gVotesOn = on;
                if (!on)
                    gVoteLevel = 0;   // a vote that is running stops here
                NetTest_ServerNotice(on ? "VOTES ARE NOW ON" : "VOTES ARE NOW OFF");
                NetTest_ServerLog(on ? "VOTES: on" : "VOTES: off");
            }
        }
        else if (!want.empty())
            NetTest_ConsolePrint("Use: VOTES ON or VOTES OFF");
        NetTest_ConsolePrint(std::string("Votes: ") + (gVotesOn ? "ON" : "OFF"));
    }
    else if (cmd == "SPECCHAT")  // Paso 119e
    {
        if (!rest.empty())
            NetTest_SetSpecChat(std::atoi(rest.c_str()));
        NetTest_ConsolePrint(std::string("Spectator chat: ") + (gSpecChatPublic ? "everyone reads it" : "spectators only"));
    }
        else if (cmd == "BAN")  // Paso 120a
    {
        const int id = rest.empty() ? -1 : std::atoi(rest.c_str());
        if (gServer == nullptr || id < 1 || id > 12 || id > (int)gServer->peerCount ||
            gServer->peers[id - 1].state != ENET_PEER_STATE_CONNECTED)
        {
            NetTest_ConsolePrint("Use: BAN number (the [number] shown by PLAYERS)");
            return;
        }
        ENetPeer* peer = &gServer->peers[id - 1];
        const std::string ip = NetTest_PeerIp(peer);
        const int slot = (int)(intptr_t)peer->data;
        const std::string name = (slot >= 0 && slot < 8) ? NetTest_GetPlayerName(slot)
            : (!gPeerNames[id - 1].empty() ? gPeerNames[id - 1] : std::string("SPECTATOR"));
        // Paso SALA5: through our relay the real address is known, so there the ban works as always
        if (NetTest_IsOwnAddress(NetTest_RealAddress(peer->address)) || NetTest_IsUnknownRelay(peer->address))  // Paso BAN1: banning it would ban everybody who uses the relay
        {
            NetTest_ConsolePrint(name + " comes from this PC's own address, like everybody in NukemNet's relay: the real IP is not known.");
            NetTest_ConsolePrint("Only kicked, not banned. To keep this player out, also remove them from the NukemNet room.");
            NetTest_ServerLog("BAN " + name + ": shared address " + ip + ", only kicked");
            NetTest_KickPeer(peer, "KICKED BY SERVER");
            return;
        }
        if (!NetTest_IsBanned(ip))
        {
            gBanIps.push_back(ip);
            gBanNotes.push_back(name);
            NetTest_SaveBans();
        }
        NetTest_ServerLog("BAN " + ip + " " + name);
        NetTest_KickPeer(peer, "BANNED BY SERVER");
    }
        else if (cmd == "BANLIST")  // Paso 120c
    {
        NetTest_LoadBans();
        if (gBanIps.empty())
            NetTest_ConsolePrint("Nobody is banned");
        for (size_t i = 0; i < gBanIps.size(); i++)
            NetTest_ConsolePrint("(" + std::to_string(i + 1) + ") " + gBanIps[i] + "  " + gBanNotes[i]);
    }
    else if (cmd == "UNBAN")  // Paso 120c
    {
        NetTest_LoadBans();
        int index = -1;
        for (size_t i = 0; i < gBanIps.size(); i++)
            if (gBanIps[i] == rest)
                index = (int)i;                     // Written as an IP
        if (index < 0 && rest.find('.') == std::string::npos)
            index = std::atoi(rest.c_str()) - 1;    // Written as the (number) of BANLIST
        if (index < 0 || index >= (int)gBanIps.size())
        {
            NetTest_ConsolePrint("Use: UNBAN number (from BANLIST) or UNBAN ip");
            return;
        }
        NetTest_ConsolePrint("Unbanned " + gBanIps[index] + "  " + gBanNotes[index]);
        NetTest_ServerLog("UNBAN " + gBanIps[index] + " " + gBanNotes[index]);
        gBanIps.erase(gBanIps.begin() + index);
        gBanNotes.erase(gBanNotes.begin() + index);
        NetTest_SaveBans();
    }
        else if (cmd == "CONFIG")  // Paso 114b
    {
        std::string arg = rest;
        for (char& c : arg)
            c = (char)toupper((unsigned char)c);
        if (arg == "RELOAD")
        {
            const uint16_t portNow = gNetPort;
            NetTest_LoadServerConfig();
            if (gNetPort != portNow)
            {
                NetTest_ConsolePrint("The new port is used after restarting the server");
                gNetPort = portNow;  // The server keeps listening on the old one
            }
        }
        std::string levels;
        for (int lv : gCfgLevels)
            levels += std::to_string(lv) + " ";
        NetTest_ConsolePrint("port " + std::to_string(gNetPort) + "   mode " + gCfgMode
            + "   game " + (gCfgGame.empty() ? std::string("(none)") : gCfgGame));  // Paso 115d
        NetTest_ConsolePrint("levels " + (levels.empty() ? std::string("(none)") : levels));
        NetTest_ConsolePrint("players " + std::to_string(gCfgPlayers) + "   fraglimit " + std::to_string(gCfgFragLimit)
            + "   timelimit " + std::to_string(gCfgTimeLimit));
        NetTest_ConsolePrint("monsters " + std::to_string(gCfgMonsters) + "   suicide " + std::to_string(gCfgSuicide)
            + "   items " + (gCfgItems == 10000 ? "fast" : gCfgItems == 0 ? "off" : "normal")
            + "   ammo " + std::to_string(gCfgAmmo) + "   shield " + std::to_string(gCfgShield)
            + "   lives " + std::to_string(gCfgLives) + "   teams " + std::to_string(gCfgTeams)
            + "   run " + std::to_string(gCfgRun)
            + "   cooplives " + std::to_string(gCfgCoopLives));  // Paso 115e + 116n
        NetTest_ConsolePrint("maxping " + std::to_string(gMaxPing) + "   maxspec " + std::to_string(gServerMaxSpectators)
            + "   specchat " + (gSpecChatPublic ? "1" : "0")
            + "   votes " + (gVotesOn ? "1" : "0")   // Paso K4-75c
            + "   autoupdate " + (gAutoUpdate ? "1" : "0"));  // Paso UPD5
    }
        else if (cmd == "CYCLE")  // Paso 115a
    {
        int lv = -1;
        std::string order;
        for (size_t k = 0; k < gCfgLevels.size(); k++)
        {
            lv = NetTest_NextCycleLevel(lv);
            if (lv < 0)
                break;
            order += std::to_string(lv) + " ";
        }
        NetTest_ConsolePrint(order.empty() ? std::string("No map cycle (mode is not dm, or no valid levels)")
                                           : "Map cycle: " + order);
    }
        else if (cmd == "FOLDER")  // Paso 407b: the files of the game folder a player could download
    {
        const std::vector<NetFolderFile> files = NetTest_ListFolderFiles();
        uint32_t total = 0;
        for (const NetFolderFile& f : files)
        {
            char crcText[16];
            snprintf(crcText, sizeof(crcText), "%08X", (unsigned)f.crc);
            NetTest_ConsolePrint(f.name + "   " + std::to_string(f.size) + " bytes   " + crcText);
            total += f.size;
        }
        NetTest_ConsolePrint("Folder " + GetFullFileName(gKeenFiles.gameDir) + ": "
            + std::to_string(files.size()) + " files, " + std::to_string(total) + " bytes in all");
    }
        else if (cmd == "FILES")  // Paso 123b: the level files the server could send
    {
        int count = 0;
        long total = 0;
        for (int level = 1; level <= 99; level++)
        {
            const std::string name = NetTest_LevelFileName(level);
            std::string data;   // Paso K4-72a: works for Keen 4 too
            if (!NetTest_LevelData(level, data))
                continue;  // This game does not have that level
            const long size = (long)data.size();
            char crcText[16];
            snprintf(crcText, sizeof(crcText), "%08X",
                     (unsigned)NetCrc_FromBytes((const unsigned char*)data.data(), data.size()));
            NetTest_ConsolePrint(name + "   " + std::to_string(size) + " bytes   " + crcText);
            count++;
            total += size;
        }
        NetTest_ConsolePrint(std::to_string(count) + " files, " + std::to_string(total) + " bytes in all");
    }
    else if (cmd == "MODE")  // Paso K4-74a
    {
        std::string wanted = rest;
        for (char& c : wanted)
            c = (char)toupper((unsigned char)c);
        const std::string mode = NetTest_ModeFromText(wanted);
        const std::string problem = mode.empty() ? std::string("Use: MODE dm or MODE coop") : NetTest_ModeProblem(mode);
        if (!problem.empty())
        {
            NetTest_ConsolePrint(problem);
            return;
        }
        gModeChangeTo = mode;
        gModeChangeAt = SDL_GetTicks() + 3000;
        NetTest_ServerNotice(std::string(mode == "dm" ? "DEATHMATCH" : "CO-OP") + " IN 3 SECONDS");
        NetTest_ConsolePrint("Changing to " + mode + " in 3 seconds");
    }
        else if (cmd == "MAP")  // Paso 115c
    {
        const bool gameRunning = gServerKeensTime != 0 && SDL_GetTicks() - gServerKeensTime < 3000;
        if (!gameRunning || !DEATHMATCH)
        {
            NetTest_ConsolePrint("MAP works while a Deathmatch game is running");
            return;
        }
        std::string arg = rest;
        for (char& c : arg)
            c = (char)toupper((unsigned char)c);
        int level = -1;
        if (arg == "NEXT")
            level = NetTest_NextCycleLevel(gDMLevel);
        else
        {
            const int wanted = std::atoi(rest.c_str());
            const std::vector<int> found = NetTest_ListLevels();  // Only levels this game really has
            if (std::find(found.begin(), found.end(), wanted) != found.end())
                level = wanted;
        }
        if (level <= 0)
        {
            NetTest_ConsolePrint("Use: MAP number (a level this game has) or MAP NEXT (needs mode dm and levels)");
            return;
        }
        gCycleNextLevel = level;
        gCycleAt = SDL_GetTicks() + 3000;
        NetTest_Notice("CHANGING MAP TO LEVEL " + std::to_string(level));
        NetTest_ConsolePrint("Changing to level " + std::to_string(level) + " in 3 seconds");
    }
        else if (cmd == "FRAGLIMIT" || cmd == "TIMELIMIT" || cmd == "MONSTERS" || cmd == "SUICIDE" ||
             cmd == "ITEMS" || cmd == "AMMO" || cmd == "SHIELD" || cmd == "LIVES" || cmd == "TEAMS" ||
             cmd == "COOPLIVES")  // Paso 115e + 116n
    {
        std::string name = cmd;
        for (char& c : name)
            c = (char)tolower((unsigned char)c);
        std::string value = rest;
        while (!value.empty() && value.back() == ' ')
            value.pop_back();  // "99 " -> "99"
        if (!value.empty())
        {
            NetTest_SetDMOption(name, value);  // Says "Bad value" by itself if not allowed
            NetTest_ServerLog("SETTING " + name + " " + value);
            NetTest_ConsolePrint("Saved. It is used from the next map.");
        }
        NetTest_ConsoleCommand("CONFIG");  // Show all the settings
    }
    else if (cmd == "ROOM" || cmd == "PUBLIC")  // Paso SALA5
    {
        std::string arg = rest;
        for (char& c : arg)
            c = (char)toupper((unsigned char)c);
        if (!NetRooms_IsHostOpen())
        {
            NetTest_ConsolePrint("This server has no room: players enter with the IP.");
            NetTest_ConsolePrint("Write \"connection auto\" in server.cfg and open it again to have a code.");
            return;
        }
        if (cmd == "PUBLIC" && !arg.empty())
        {
            gRoomPublic = NetTest_IsOn(arg);
            if (!NetTest_SaveCfgSetting("public", gRoomPublic ? "1" : "0"))
                NetTest_ConsolePrint("It could not be saved in server.cfg: it is only for this time");
        }
        const std::string code = NetRooms_GetCode();
        NetTest_ConsolePrint("Room \"" + NetTest_RoomName() + "\"   code " + (code.empty() ? std::string("(waiting for the room server)") : code)
            + "   connection " + NetRooms_ConnectionName(gRoomConnection) + (gRoomPublic ? "   PUBLIC" : "   PRIVATE"));
        if (gRoomPublic && !NetRooms_IsListed())
            NetTest_ConsolePrint("It is not in the public list yet.");
        if (gRoomPublic && gRoomConnection != NET_CONN_RELAY)
            NetTest_ConsolePrint("Those who see the list can learn the IP of this server. With \"connection relay\" they can't.");
        if (!gRoomNews.empty())
            NetTest_ConsolePrint(gRoomNews);
    }
    else if (cmd == "AUTOUPDATE")  // Paso UPD5
    {
        std::string arg = rest;
        for (char& c : arg)
            c = (char)toupper((unsigned char)c);
        while (!arg.empty() && arg.back() == ' ')
            arg.pop_back();
        if (arg == "ON" || arg == "1" || arg == "OFF" || arg == "0")
        {
            gAutoUpdate = NetTest_IsOn(arg);
            if (gAutoUpdate)
                gUpdateAskAt = SDL_GetTicks();   // look for it now
            else
                Update_Cancel();                 // stop the download, if there is one
            NetTest_ServerLog(std::string("SETTING autoupdate ") + (gAutoUpdate ? "1" : "0"));
            if (!NetTest_SaveCfgSetting("autoupdate", gAutoUpdate ? "1" : "0"))
                NetTest_ConsolePrint("It could not be saved in server.cfg: it is only for this time");
        }
        else if (!arg.empty())
            NetTest_ConsolePrint("Use: AUTOUPDATE ON or AUTOUPDATE OFF");
        NetTest_ConsolePrint(std::string("Automatic updates are ") + (gAutoUpdate ? "ON" : "OFF")
            + "   (this is NetGenius " NETGENIUS_VERSION ")");
        if (gAutoUpdate && Update_IsReady())
            NetTest_ConsolePrint("Version " + Update_GetVersion() + " is ready: it is installed when nobody is connected");
    }
        else if (cmd == "SHOW" || cmd == "HIDE")  // Paso 122a
    {
        gDedicatedHidden = (cmd == "HIDE");  // The window changes within one second
        NetTest_ConsolePrint(gDedicatedHidden ? "Game window: hidden" : "Game window: shown (HIDE hides it again)");
    }
        else if (cmd == "SOUND")  // Paso 509b: turn the dedicated server's sound on or off (for streaming)
    {
        static bool soundOn = false;  // The dedicated server starts without sound
        std::string arg = rest;
        for (auto& ch : arg) ch = (char)std::toupper((unsigned char)ch);
        if (arg == "ON" && !soundOn)
        {
            if (gAudio.init())  // Opens the sound card and loads the game's sounds again
            {
                soundOn = true;
                // Paso K4-70a: start the current song again (it stayed silent until a menu was opened)
                const std::string track = gMusicPlayer.getCurTrack();
                if (!track.empty() && track != "-1" && gMusicPlayer.load(track))
                    gMusicPlayer.play();
                NetTest_ConsolePrint("Sound: ON");
            }
            else
                NetTest_ConsolePrint("Sound: this computer has no sound device");
        }
        else if (arg == "OFF" && soundOn)
        {
            gAudio.destroy();  // Closes the sound card: the game goes silent
            soundOn = false;
            NetTest_ConsolePrint("Sound: OFF");
        }
        else
            NetTest_ConsolePrint(std::string("Sound is ") + (soundOn ? "ON" : "OFF") + " (use SOUND ON or SOUND OFF)");
    }
    else if (cmd == "QUIT")  // Paso 122a: close the server cleanly
    {
        NetTest_ConsolePrint("Closing the server...");
        NetTest_ServerLog("SERVER CLOSED from the console");
        SDL_Event quitEvent;
        SDL_zero(quitEvent);
        quitEvent.type = SDL_QUIT;
        SDL_PushEvent(&quitEvent);  // Same as closing the game window
    }
    else
        NetTest_ConsolePrint("Unknown command: " + cmd + " (type HELP)");
}

// Paso UPD5: dedicated: looks for a new version when it starts and every hour. It is downloaded while the
// people play, and installed when nobody is connected: the server closes, changes its files and opens again
static void NetTest_AutoUpdate()
{
    if (!gDedicated || gServer == nullptr)
        return;
    static const Uint32 ASK_FIRST = 15000, ASK_AGAIN = 60 * 60 * 1000, EMPTY_TIME = 10000;
    static bool started = false, told = false, closing = false;
    static Uint32 busyAt = 0;      // last time that somebody was connected
    static std::string lastNews;   // the version that could not be installed: say it only once
    const Uint32 now = SDL_GetTicks();
    std::string version;

    if (!started)
    {
        started = true;
        gUpdateAskAt = now + ASK_FIRST;
        Update_SetServer();
        Update_Prepare();
        if (Update_TakeInstalled(version))
        {
            NetTest_ConsoleEvent("The server was updated to version " + version);
            NetTest_ServerLog("UPDATE: now version " + version);
        }
    }
    if (gServer->connectedPeers > 0)
        busyAt = now;
    if (!gAutoUpdate || closing)
        return;

    if (Update_TakeNews(version) && version != lastNews)
    {
        lastNews = version;
        NetTest_ConsoleEvent("Version " + version + " exists, but it could not be installed. Get it from " + Update_PageUrl());
        NetTest_ServerLog("UPDATE: version " + version + " could not be installed");
    }

    if (!Update_IsReady())
    {
        if ((Sint32)(now - gUpdateAskAt) >= 0 && Update_StartServer())
            gUpdateAskAt = now + ASK_AGAIN;
        return;
    }

    version = Update_GetVersion();
    if (!told)
    {
        told = true;
        NetTest_ServerLog("UPDATE: version " + version + " downloaded");
        if (gServer->connectedPeers > 0)
            NetTest_ServerNotice("NETGENIUS " + version + " IS READY: THE SERVER UPDATES WHEN IT IS EMPTY");
    }
    if (gServer->connectedPeers == 0 && now - busyAt >= EMPTY_TIME)
    {
        closing = true;
        NetTest_ConsoleEvent("Installing version " + version + " and opening the server again...");
        NetTest_ServerLog("UPDATE: closing to install version " + version);
        Update_OpenAgain(true);
        SDL_Event quitEvent;
        SDL_zero(quitEvent);
        quitEvent.type = SDL_QUIT;
        SDL_PushEvent(&quitEvent);
    }
}

// Paso 119b: dedicated: read the lines typed in the console (called every frame)
static void NetTest_ReadConsole()
{
    if (gConsoleMutex == nullptr)
        return;
    std::vector<std::string> lines;
    SDL_LockMutex(gConsoleMutex);
    lines.swap(gConsoleLines);  // Take everything from the tray at once
    SDL_UnlockMutex(gConsoleMutex);
    for (const std::string& line : lines)
        NetTest_ConsoleCommand(line);
}

// Paso 117c: dedicated watchdog: if the game freezes for 60 seconds, close it so the .bat restarts it
static SDL_atomic_t gHeartbeat;
static int SDLCALL NetTest_WatchdogThread(void*)
{
    for (;;)
    {
        SDL_Delay(5000);
        const Uint32 last = (Uint32)SDL_AtomicGet(&gHeartbeat);
        if (last != 0 && SDL_GetTicks() - last > 60000)
        {
            NetTest_ServerLog("WATCHDOG: frozen for 60 seconds, closing");  // Paso 117d: no printf (the console could block it)
            std::_Exit(3);  // Error code 3: the .bat restarts the server
        }
    }
    return 0;
}

// Paso SKN2: true = no network: everybody plays on this computer
bool NetTest_IsOffline()
{
    return gServer == nullptr && gClient == nullptr;
}

// Paso OPT1: the options of Configure > Controls that change how Keen plays.
// Local game: every player uses his own. Online: the same rules for everybody:
// Super Pogo and Auto Gun are off, the Impossible Pogo trick is on.
bool Opt_SuperPogo(int p)
{
    return NetTest_IsOffline() && gInput.SuperPogo(p);
}
bool Opt_ImpossiblePogo(int p)
{
    return !NetTest_IsOffline() || gInput.ImpossiblePogo(p);
}
bool Opt_AutoGun(int p)
{
    return NetTest_IsOffline() && gInput.AutoGun(p);
}
// Two Button Fire: the PC of a network player already turned jump + pogo into "fire" (see Opt_MyKey)
bool Opt_TwoButtonFire(int p)
{
    if (gClient != nullptr || (gServer != nullptr && p >= NetTest_FirstClientSlot()))
        return false;
    return gInput.getTwoButtonFiring(p);
}
// Paso RUN1: the RUN key: online the server decides for everybody
bool Opt_Run()
{
    if (NetTest_IsOffline())
        return true;
    return (gClient != nullptr) ? gServerRun : (gCfgRun != 0);
}
// Analog Movement as a client: our Keen has the number of the server, but the stick is the one of player 1
bool Opt_MyStick(int p, int command, bool negative, int &value)
{
    if (gClient == nullptr || p != gMySlot || !gInput.isAnalog(0) ||
        !gInput.getRawStickValue(0, command, value))
        return false;
    if (negative)
        value = -value;
    return true;
}

// Paso OPT2: HUD Display (Configure > Options): online the HUD is always shown: without it there is
// no health, ammo, chat, clock or scoreboard. Local game: whatever the player chose.
bool Opt_ShowHUD()
{
    return !NetTest_IsOffline() || gBehaviorEngine.mOptions[GameOption::HUD].value;
}
// Paso FF1: Friendly Fire (CO-OP): online the option of the server counts for everybody
bool Opt_FriendlyFire()
{
    if (gClient != nullptr && gServerFriendlyFire >= 0)
        return gServerFriendlyFire != 0;
    return gBehaviorEngine.mOptions[GameOption::ALLOWPKING].value;
}
// Paso OPT2: options that do nothing on this PC while it is online: not shown in the menu
bool Opt_IsHiddenOnline(GameOption option)
{
    if (NetTest_IsOffline())
        return false;
    if (option == GameOption::HUD)
        return true;    // always on, see Opt_ShowHUD
    // These are rules of the game: only the server (or host) decides them
    return gClient != nullptr &&
           (option == GameOption::ALLOWPKING || option == GameOption::KEYSTACK ||
            option == GameOption::LVLREPLAYABILITY);
}

// Paso PNG1: ---------- answer the network while the game draws or waits ----------
// Before, ENet only worked once per frame, so every message waited up to 16 ms on each side (~20 ms more ping).
// This helper runs ENet every millisecond, but ONLY between NetTest_SetIdle(true) and NetTest_SetIdle(false).
// It receives, confirms and sends; the messages stay in line and the game reads them in NetTest_Update, as always.
static SDL_mutex* gIdleMutex = nullptr;
static bool gNetIdle = false;   // protected by gIdleMutex

static int SDLCALL NetTest_IdleThread(void*)
{
    while (true)
    {
        SDL_LockMutex(gIdleMutex);
        if (gNetIdle)
        {
            // nullptr = keep the events for the game
            if (gServer != nullptr)
                enet_host_service(gServer, nullptr, 0);
            if (gClient != nullptr)
                enet_host_service(gClient, nullptr, 0);
        }
        SDL_UnlockMutex(gIdleMutex);
        SDL_Delay(1);
    }
    return 0;
}

// The game must not touch ENet between true and false
void NetTest_SetIdle(bool idle)
{
    if (gIdleMutex == nullptr)
    {
        if (!idle || !NetTest_IsOnline())
            return;   // Local game: nothing to do
        gIdleMutex = SDL_CreateMutex();
        if (gIdleMutex == nullptr)
            return;
        SDL_Thread* t = SDL_CreateThread(NetTest_IdleThread, "NetIdle", nullptr);
        if (t) SDL_DetachThread(t);   // It ends by itself when the game closes
    }
    SDL_LockMutex(gIdleMutex);
    gNetIdle = idle;
    SDL_UnlockMutex(gIdleMutex);
}
// Paso PNG1: ---------- end ----------

// Call this every frame: checks both server and client.
void NetTest_Update()
{
        // Paso 117c: dedicated: tell the watchdog "I am alive" (and start it the first time)
    if (gDedicated)
    {
        static bool sWatchdog = false;
        SDL_AtomicSet(&gHeartbeat, (int)SDL_GetTicks());
        if (!sWatchdog)
        {
            sWatchdog = true;
            SDL_Thread* t = SDL_CreateThread(NetTest_WatchdogThread, "Watchdog", nullptr);
            if (t) SDL_DetachThread(t);
        }
    }
    NetTest_RoomHostTick();   // Paso SALA5
    NetTest_RoomTick();       // Paso SALA4
    NetTest_ServiceHost(gServer, "Server");
    NetTest_ProcessJoinQueue();  // Paso 184
    NetTest_SendServerGame();  // Paso 88
    NetTest_ApplyNumberedInput();  // Paso 149
    NetTest_ServiceHost(gClient, "Client");
    NetTest_SendInput();
    NetTest_SendJoinWatch();  // Paso 182b
    NetTest_SendNames();
    NetTest_ReadPings();
    NetTest_SendPings();
    NetTest_CheckPings();
    NetTest_UpdateDedicatedTitle();  // Paso 112b
    NetTest_ReadConsole();  // Paso 119b
    NetTest_AutoUpdate();   // Paso UPD5

    // Paso K4-66c: not online any more: forget the characters of the others
    // Paso SKN2: everybody on this computer: players 2 to 8 have the characters of LOCAL SKINS
    static bool sWasOffline = false;
    const bool offline = NetTest_IsOffline();
    if (offline || sWasOffline)   // when we go online, everybody starts again as the normal Keen
        for (int i = 1; i < 8; i++)
            gK4Skin[i] = offline ? NetKeen_GetLocalSkin(i) : 0;
    sWasOffline = offline;
    NetKeen_UpdateSkins();   // repaints only the Keens whose character changed
}

// Returns true if remote player "slot" is holding key number "bit" (0-7).
bool NetTest_GetRemoteKey(int slot, int bit)
{
    if (slot < NetTest_FirstClientSlot() || slot >= 8)
        return false;
    return (gRemoteInput[slot] & (1 << bit)) != 0;
}

// Paso 143: Client: our own keys also move our own Keen here, right away (prediction)
void NetTest_PredictMyKeen()
{
    if (gClient == nullptr || gMySlot < 0 || gMySlot >= 8)  // Paso 111j: player 1 too (dedicated)
        return;  // Not a client, or we don't know our number yet
    if (gPeer == nullptr || gPeer->state != ENET_PEER_STATE_CONNECTED)
        return;  // Not connected
    const int cmds[8] = { IC_LEFT, IC_RIGHT, IC_UP, IC_DOWN,
                          IC_JUMP, IC_POGO, IC_RUN, IC_FIRE };  // Paso 161: fire here too (harmless shot)
    const bool typing = Chat_IsTyping();
    for (int i = 0; i < 8; i++)
        gInput.setRemoteCommand(gMySlot, cmds[i],
                                !typing && Opt_MyKey(cmds[i]));
 // Paso K4-60c2: Keen 4: the bomb key too, so our own Keen plays the throwing animation right away
    if (gKeenFiles.exeFile.getEpisode() >= 4)
        gInput.setRemoteCommand(gMySlot, IC_BOMB,
                                !typing && gInput.getRawKeyCommand(0, IC_BOMB));
}

// Paso 116x: a new map was loaded: forget every old position (client: ours, server: everybody's)
void NetTest_ForgetPositions()
{
    gMyPosValid = false;
    for (int i = 0; i < 8; i++)
        gCliPosValid[i] = false;
}

// Paso 157: Client: remember where our own Keen is, to send it with our keys
void NetTest_SetMyPosition(int x, int y, int sprite, int dir)
{
    gMyPosX = x;
    gMyPosY = y;
    gMySprite = (int16_t)sprite;
    gMyDir = (int8_t)dir;
    gMyPosValid = true;
    gMyPosTime = SDL_GetTicks();   // Paso K4-28m
    gMyRide = NetRide();           // Paso K4-75b: on no platform, unless NetTest_SetMyRide says so
}

// Paso K4-75b: Client: our own Keen rides platform "plat" (call it right after NetTest_SetMyPosition)
void NetTest_SetMyRide(int plat, int offX, int offY)
{
    gMyRide.plat = (int8_t)plat;
    gMyRide.offX = (int16_t)offX;
    gMyRide.offY = (int16_t)offY;
}

// Paso K4-75b: Server: which platform client "slot" rides. False = none
bool NetTest_GetClientRide(int slot, int& plat, int& offX, int& offY)
{
    if (gServer == nullptr || slot < 0 || slot >= 8 || !gCliPosValid[slot] || gCliRide[slot].plat < 0)
        return false;
    plat = gCliRide[slot].plat;
    offX = gCliRide[slot].offX;
    offY = gCliRide[slot].offY;
    return true;
}

// Paso K4-75b: Server: player "slot" rides this platform (call it just before NetTest_SendPositions)
void NetTest_SetRide(int slot, int plat, int offX, int offY)
{
    if (slot < 0 || slot >= 8)
        return;
    gOutRide[slot].plat = (int8_t)plat;
    gOutRide[slot].offX = (int16_t)offX;
    gOutRide[slot].offY = (int16_t)offY;
}

// Paso K4-75b: Client: which platform player "slot" rides, as the server says. False = none
bool NetTest_GetRide(int slot, int& plat, int& offX, int& offY)
{
    if (gClient == nullptr || slot < 0 || slot >= gNetPosCount || gNetRide[slot].plat < 0)
        return false;
    plat = gNetRide[slot].plat;
    offX = gNetRide[slot].offX;
    offY = gNetRide[slot].offY;
    return true;
}

// Paso K4-68h: Client: our Keen is dead: do not tell the server where the body is
void NetTest_ClearMyPosition()
{
    gMyPosValid = false;
}

// Paso K4-68g: Server: how long since client "slot" last told us where its Keen is, in milliseconds
Uint32 NetTest_GetClientSilence(int slot)
{
    if (gServer == nullptr || slot < 0 || slot >= 8 || !gCliPosValid[slot])
        return 0;
    return SDL_GetTicks() - gCliPosTime[slot];
}

// Paso 157: Server: where client "slot" says its Keen is. False if unknown.
// 1.0.1: Server: forget where this client said it was, until its next message
void NetTest_ForgetClientPosition(int slot)
{
    if (gServer != nullptr && slot >= NetTest_FirstClientSlot() && slot < 8)
        gCliPosValid[slot] = false;
}
bool NetTest_GetClientPosition(int slot, int& x, int& y, int& sprite, int& dir)
{
    if (gServer == nullptr || slot < NetTest_FirstClientSlot() || slot >= 8 || !gCliPosValid[slot])
        return false;
    if (SDL_GetTicks() - gCliPosTime[slot] > 3000)   // Paso K4-28l: no news for 3 s = not playing now
        return false;
    x = gCliPosX[slot];
    y = gCliPosY[slot];
    sprite = gCliSprite[slot];
    dir = gCliDir[slot];
    return true;
}


// Server: sends level, positions, sprites and directions to every client.
void NetTest_SendPositions(int level, const int* xs, const int* ys,
                           const int* sprites, const int* dirs, const int* flags, int count)
{
    // Paso K4-75b: take the platforms for this message and forget them for the next one
    NetRide rides[8];
    for (int i = 0; i < 8; i++)
    {
        rides[i] = gOutRide[i];
        gOutRide[i] = NetRide();
    }
    if (gServer == nullptr || gServer->connectedPeers == 0)
        return;  // Not a server, or nobody connected
    if (count > 8) count = 8;

    uint8_t buf[3 + 8 * NET_STRIDE];
    buf[0] = 'P';
    buf[1] = (uint8_t)level;
    buf[2] = (uint8_t)count;
    for (int i = 0; i < count; i++)
    {
        uint8_t* p = buf + 3 + i * NET_STRIDE;
        int32_t x = xs[i], y = ys[i];
        int16_t s = (int16_t)sprites[i];
        int8_t  d = (int8_t)dirs[i];
        memcpy(p + 0, &x, 4);
        memcpy(p + 4, &y, 4);
        memcpy(p + 8, &s, 2);
        memcpy(p + 10, &d, 1);
        p[11] = (uint8_t)flags[i];  // Paso 159
        Ride_Write(p + 12, rides[i]);   // Paso K4-75b
    }
    ENetPacket* packet = enet_packet_create(buf, 3 + count * NET_STRIDE, 0);
    enet_host_broadcast(gServer, 2, packet);  // Paso 142: channel 2 = positions only
}

// Client: gets player i's state, only if we are on the server's level.
bool NetTest_GetPosition(int myLevel, int i, int& x, int& y, int& sprite, int& dir)
{
    if (gClient == nullptr || myLevel != gNetLevel || i < 0 || i >= gNetPosCount)
        return false;
    x = gNetPosX[i];
    y = gNetPosY[i];
    sprite = gNetSprite[i];
    dir = gNetDir[i];
    return true;
}

// Paso 159: client: state of player i (1 = dying, 2 = invisible). 0 if unknown.
int NetTest_GetPlayerFlags(int i)
{
    if (gClient == nullptr || i < 0 || i >= gNetPosCount)
        return 0;
    return gNetFlags[i];
}

// Paso K4-68e: Client: how long the server has been silent, in milliseconds (0 = not connected)
Uint32 NetTest_GetServerSilence()
{
    if (gClient == nullptr || gPeer == nullptr || gPeer->state != ENET_PEER_STATE_CONNECTED || gLastServerMsg == 0)
        return 0;
    return SDL_GetTicks() - gLastServerMsg;
}

// Paso K4-68d: Client: true if the server's positions are recent (false = the connection is cut)
bool NetTest_IsServerFresh()
{
    return gClient != nullptr && SDL_GetTicks() - gNetPosTime < 300;
}

// Client: tells which level the server is on (-1 if unknown).
int NetTest_GetServerLevel()
{
    return (gClient != nullptr) ? gNetLevel : -1;
}

// Server: sends the position, drawing and owner of every shot to the clients.
void NetTest_SendRays(int level, const int* xs, const int* ys,
                      const int* sprites, const int* owners, int count)
{
    if (gServer == nullptr || gServer->connectedPeers == 0)
        return;
    if (count > NET_MAX_RAYS) count = NET_MAX_RAYS;

    uint8_t buf[3 + NET_MAX_RAYS * 11];
    buf[0] = 'R';
    buf[1] = (uint8_t)level;
    buf[2] = (uint8_t)count;
    for (int i = 0; i < count; i++)
    {
        uint8_t* p = buf + 3 + i * 11;
        int32_t x = xs[i], y = ys[i];
        int16_t s = (int16_t)sprites[i];
        memcpy(p + 0, &x, 4);
        memcpy(p + 4, &y, 4);
        memcpy(p + 8, &s, 2);
        p[10] = (uint8_t)(int8_t)owners[i];  // Paso 160
    }
    ENetPacket* packet = enet_packet_create(buf, 3 + count * 11, 0);
    enet_host_broadcast(gServer, 2, packet);  // Paso 160: channel 2 = fast lane
}

// Client: how many shots the server sent for our level (0 if other level).
int NetTest_GetRayCount(int myLevel)
{
    if (gClient == nullptr || myLevel != gRayLevel)
        return 0;
    return gRayCount;
}

// Client: gets shot number i.
void NetTest_GetRay(int i, int& x, int& y, int& sprite)
{
    x = gRayX[i];
    y = gRayY[i];
    sprite = gRaySprite[i];
}

// Paso 160: client: player who fired shot i (-1 = not a player)
int NetTest_GetRayOwner(int i)
{
    if (i < 0 || i >= NET_MAX_RAYS)
        return -1;
    return gRayOwner[i];
}

// Server: sends every enemy's state to the clients.
void NetTest_SendEnemies(int level, const int* xs, const int* ys,
                         const int* sprites, const int* flags, int count)
{
    if (gServer == nullptr || gServer->connectedPeers == 0)
        return;
    if (count > NET_MAX_ENEMIES) count = NET_MAX_ENEMIES;

    uint8_t buf[3 + NET_MAX_ENEMIES * 11];
    buf[0] = 'E';
    buf[1] = (uint8_t)level;
    buf[2] = (uint8_t)count;
    for (int i = 0; i < count; i++)
    {
        uint8_t* p = buf + 3 + i * 11;
        int32_t x = xs[i], y = ys[i];
        int16_t s = (int16_t)sprites[i];
        memcpy(p + 0, &x, 4);
        memcpy(p + 4, &y, 4);
        memcpy(p + 8, &s, 2);
        p[10] = (uint8_t)flags[i];
    }
    ENetPacket* packet = enet_packet_create(buf, 3 + count * 11, 0);
    enet_host_broadcast(gServer, 0, packet);
}

// Paso K5-5: Server: something of the level made a sound: tell the clients.
// owner = the player who fired that shot (-1 = nobody)
void NetTest_SendWorldSound(int level, int snd, int owner, int x, int y)
{
    if (gServer == nullptr || gServer->connectedPeers == 0)
        return;

    uint8_t buf[13];
    const int16_t s = (int16_t)snd;
    const int32_t px = x, py = y;
    buf[0] = 's';
    buf[1] = (uint8_t)level;
    memcpy(buf + 2, &s, 2);
    buf[4] = (uint8_t)(int8_t)owner;
    memcpy(buf + 5, &px, 4);
    memcpy(buf + 9, &py, 4);
    // A sound that arrives late is useless, so it is never sent again
    ENetPacket* packet = enet_packet_create(buf, sizeof(buf), ENET_PACKET_FLAG_UNSEQUENCED);
    enet_host_broadcast(gServer, 0, packet);
}

// Paso K5-5: Client: takes the next sound of our level. False = there are no more
bool NetTest_NextWorldSound(int myLevel, int& snd, int& owner, int& x, int& y)
{
    while (!gWorldSounds.empty())
    {
        const WorldSound ws = gWorldSounds.front();
        gWorldSounds.erase(gWorldSounds.begin());
        if (ws.level != myLevel || SDL_GetTicks() - ws.time > 300)
            continue;   // other level, or too old (we were in a menu)
        snd = ws.snd;
        owner = ws.owner;
        x = ws.x;
        y = ws.y;
        return true;
    }
    return false;
}

// Client: how many enemies the server sent for our level (0 if other level).
int NetTest_GetEnemyCount(int myLevel)
{
    if (gClient == nullptr || myLevel != gEnemyLevel)
        return 0;
    return gEnemyCount;
}

// Client: gets enemy number i.
void NetTest_GetEnemy(int i, int& x, int& y, int& sprite, int& flags)
{
    x = gEnemyX[i];
    y = gEnemyY[i];
    sprite = gEnemySprite[i];
    flags = gEnemyFlags[i];
}

// Server: sends the inventory (lives, ammo, score...) of every player.
void NetTest_SendInventory(const void* data, int size, int count)
{
    if (gServer == nullptr || gServer->connectedPeers == 0)
        return;
    if (count > 8) count = 8;
    if (size <= 0 || size > 255) return;  // Safety

    uint8_t buf[3 + 8 * 256];
    buf[0] = 'I';
    buf[1] = (uint8_t)size;
    buf[2] = (uint8_t)count;
    memcpy(buf + 3, data, size * count);
    ENetPacket* packet = enet_packet_create(buf, 3 + size * count, 0);
    enet_host_broadcast(gServer, 0, packet);
}

// Paso INV1: Server, Keen 1-3: the inventories were sent 60 times per second, almost always the same ones.
// Now: at once when something changes (4 times, in case one gets lost), and if nothing changes, 6 times per second.
// The first second of a level, or after somebody enters or leaves, they go in every frame as before.
void NetTest_SendInventoryIfChanged(int level, const void* data, int size, int count)
{
    static uint8_t sLast[8 * 256] = {0};
    static int sLastBytes = -1, sLastLevel = -1, sFast = 0, sQuiet = 0;
    static size_t sLastPeers = 0;
    if (gServer == nullptr || gServer->connectedPeers == 0)
    {
        sLastPeers = 0;
        return;
    }
    if (count > 8) count = 8;
    if (size <= 0 || size > 255 || count < 0) return;  // Safety

    const int bytes = size * count;
    if (level != sLastLevel || gServer->connectedPeers != sLastPeers || bytes != sLastBytes)
        sFast = 60;
    else if (memcmp(sLast, data, bytes) != 0)
        sFast = std::max(sFast, 4);
    sLastLevel = level;
    sLastPeers = gServer->connectedPeers;
    sLastBytes = bytes;
    memcpy(sLast, data, bytes);

    if (sFast > 0)
        sFast--;
    else if (++sQuiet < 10)
        return;
    sQuiet = 0;
    NetTest_SendInventory(data, size, count);
}

// Client: copies player i's inventory into "out". Returns false if not available.
bool NetTest_GetInventory(int i, void* out, int size)
{
    if (gClient == nullptr || i < 0 || i >= gInvCount || size != gInvSize)
        return false;
    memcpy(out, gInvBuf + i * size, size);
    return true;
}

// Paso K4-22: Server: sends the list of changed tiles of the level
void NetTest_SendTiles(int level, const uint8_t* data, int count)
{
    if (gServer == nullptr || gServer->connectedPeers == 0)
        return;
    if (count > NET_MAX_TILES) count = NET_MAX_TILES;
    static uint8_t buf[4 + NET_MAX_TILES * 7];
    buf[0] = 'm';
    buf[1] = (uint8_t)level;
    buf[2] = (uint8_t)(count & 0xFF);
    buf[3] = (uint8_t)((count >> 8) & 0xFF);
    memcpy(buf + 4, data, count * 7);
    ENetPacket* packet = enet_packet_create(buf, 4 + count * 7, 0);
    enet_host_broadcast(gServer, 0, packet);
}

// Paso K4-22: Client: the last list of changed tiles for our level. Returns how many (0 = none).
// "serial" changes every time a new list arrives.
int NetTest_GetTiles(int myLevel, const uint8_t*& data, int& serial)
{
    if (gClient == nullptr || myLevel != gTileLevel)
        return 0;
    data = gTileBuf;
    serial = gTileSerial;
    return gTileCount;
}

// Paso K4-45a: true = this window is the network server
bool NetTest_IsHosting()
{
    return gServer != nullptr;
}

// Client: my player number (0 = player 1). -1 if not a client or unknown.
int NetTest_GetMySlot()
{
    if (gClient == nullptr || gMySlot == NET_SPECTATOR_SLOT)
        return -1;  // Paso 173a: not a client, or a spectator (no Keen of its own)
    return gMySlot;
}

// Paso K4-66c: the player number of my own Keen, also for the host (-1 = none: spectator or dedicated server)
int NetTest_GetMySkinSlot()
{
    if (gDedicated)
        return -1;
    if (gClient != nullptr)
        return NetTest_GetMySlot();
    return 0;   // host or local game: player 1 is me
}

// Paso 177a: Client: true if we joined as a spectator (no Keen of our own)
bool NetTest_IsSpectator()
{
    return gClient != nullptr && (gMySlot == NET_SPECTATOR_SLOT || gWaitNextLevel || gOutOfLives);  // Paso 116g + 116o
}
// Paso 180c: how many spectators are watching (0 in a local game)
int NetTest_GetSpectatorCount()
{
    if (gServer != nullptr)
        return (gServer->connectedPeers == 0) ? 0 : gSpecListCount;
    if (gClient != nullptr)
        return gSpecListCount;
    return 0;
}

// Paso 180c: name and ping of spectator number i (0 = first)
bool NetTest_GetSpectator(int i, std::string& name, int& ping)
{
    if (i < 0 || i >= NetTest_GetSpectatorCount() || i >= 12)
        return false;
    name = gSpecListNames[i];
    ping = gSpecListPing[i];
    return true;
}

extern bool gMonsters;  // Paso 126: lives in CVorticonMapLoader.cpp
extern int gItemRespawnMs;  // Paso 132: lives in CPlayerItems.cpp
extern int gDMLives;  // Paso 139: lives in CPlayGameLevel.cpp
extern bool gTeams;  // Paso 141: lives in CPlayGameLevel.cpp

// Server: sends the game settings to everyone, once per second.
void NetTest_SendGameInfo(bool deathmatch, int fragLimit, int timeLimit,
                          int players, int level)
{
        gServerMaxPlayers = deathmatch ? 8 : 4;  // CO-OP = 4 players, DEATHMATCH = 8
        gServerKeens = players;  // Paso 184b: Keens in this map
        gServerKeensTime = SDL_GetTicks();  // Paso 185c: a game is running right now
        gServerGameLevel = level;  // Paso 425b: remember the level (for !vote restart)
    if (gServer == nullptr || gServer->connectedPeers == 0)
        return;
    static Uint32 lastSent = 0;
    if (SDL_GetTicks() - lastSent < 1000)
        return;  // Once per second is enough
    lastSent = SDL_GetTicks();

    uint8_t mask = 0;  // One bit per connected player
    for (int i = 0; i < 8; i++)
        if (gSlotUsed[i])
            mask |= (1 << i);
        // Paso 126/132: 0 = Co-op, 1 = Deathmatch, +2 monsters ON, +4 items FAST, +8 items OFF
    const uint8_t modeByte = deathmatch ? (1 | (gMonsters ? 2 : 0)
                                            | (gItemRespawnMs == 10000 ? 4 : 0)
                                            | (gItemRespawnMs == 0 ? 8 : 0)
                                            | (gDMLives == 1 ? 16 : gDMLives == 3 ? 32 : gDMLives == 5 ? 48 : gDMLives == 9 ? 128 : 0)  // Paso 139 + 116u
                                            | (gTeams ? 64 : 0)) : 0;  // Paso 141
    uint8_t buf[8] = { 'G', modeByte, (uint8_t)fragLimit,
                       (uint8_t)timeLimit, (uint8_t)players, (uint8_t)level, mask,
                       (uint8_t)gBehaviorEngine.mDifficulty };  // Step 98: + difficulty
    ENetPacket* packet = enet_packet_create(buf, 8, ENET_PACKET_FLAG_RELIABLE);
    enet_host_broadcast(gServer, 0, packet);

    // Paso FF1: our Friendly Fire option, so every PC draws the shots in the same way
    // Paso RUN1: + if the RUN key works here
    const uint8_t ffMsg[3] = { 'i', (uint8_t)(gBehaviorEngine.mOptions[GameOption::ALLOWPKING].value ? 1 : 0),
                               (uint8_t)(gCfgRun ? 1 : 0) };
    enet_host_broadcast(gServer, 0, enet_packet_create(ffMsg, 3, ENET_PACKET_FLAG_RELIABLE));
}

// Step 98: Client: the host's difficulty (-1 = not received yet)
int NetTest_GetGameDifficulty()
{
    return gGameDifficulty;
}

// 1.0.1: the LIVES option of this game (0 = unlimited). Client: the one of the server
int NetTest_GetDMLives()
{
    if (gClient == nullptr || gGameDeathmatch < 0)
        return gDMLives;
    static const int livesTable[4] = {0, 1, 3, 5};
    return (gGameDeathmatch & 128) ? 9 : livesTable[(gGameDeathmatch >> 4) & 3];
}

// Client: gives the game settings from the server. False if not received yet.
bool NetTest_GetGameInfo(int& deathmatch, int& fragLimit, int& timeLimit, int& players)
{
    if (gClient == nullptr || gGameDeathmatch < 0)
        return false;
    deathmatch = gGameDeathmatch;
    fragLimit  = gGameFragLimit;
    timeLimit  = gGameTimeLimit;
    players    = gGamePlayers;
    return true;
}

// Client connection status for the screen:
// 0 = not a client, 1 = waiting, 2 = connected, 3 = cannot connect, 4 = connection lost
int NetTest_GetClientStatus()
{
    if (gClient == nullptr || (gPeer == nullptr && !gRoomJoin))
        return 0;
    if (gServerFull)
        return 5;  // The server said it is full
    if (gPingKicked)
        return 6;  // The server kicked us: ping too high
    if (!gRejectReason.empty())
        return 7;  // Step 93: the server rejected us: different game files
    if (gPeer != nullptr && gPeer->state == ENET_PEER_STATE_CONNECTED)
    {
        gWasConnected = true;
        return 2;
    }
    if (gWasConnected)
        return 4;
    if (gRoomJoin)   // Paso SALA4: the steps before the connection have their own times
        return gRoomFailed ? 3 : 1;
    if (SDL_GetTicks() - gConnectStart > 10000)  // 10 seconds without answer
        return 3;
    return 1;
}

// Step 93: Client: why the server rejected us (empty = not rejected)
std::string NetTest_GetRejectReason()
{
    return gRejectReason;
}

// Paso UPD4: Client: true if the server rejected us because its NetGenius is newer than ours
bool NetTest_IsMyVersionOld()
{
    int mine = 0, server = 0;
    return std::sscanf(gRejectReason.c_str(), "MOD VERSION %d, SERVER USES %d", &mine, &server) == 2 && mine < server;
}

// Client: the server IP we are calling (empty if not a client)
std::string NetTest_GetServerIp()
{
    return gServerIp;
}

// Server: true if player "slot" is connected (slot 0 = host, always true)
bool NetTest_IsSlotActive(int slot)
{
    if (slot < 0 || slot >= 8)
        return false;
    if (gClient != nullptr)
        return (gActiveMask & (1 << slot)) != 0;  // Client: ask the server's list
    if (gServer == nullptr)
        return true;   // Not hosting (local game): everyone is active
    return gSlotUsed[slot];
}

// Paso 230: Server: how many Keens are needed so every connected player has one
// (highest used slot + 1). Returns 0 if we are not hosting.
int NetTest_GetNeededPlayers()
{
    if (gServer == nullptr)
        return 0;  // Not hosting: nothing to protect
    int needed = 1;  // The host (slot 0) always counts
    for (int i = 1; i < 8; i++)
        if (gSlotUsed[i])
            needed = i + 1;
    // Paso 185b: spectators waiting in line also get a Keen in the next game
    for (int i = 0; i < gJoinQueueCount; i++)
        if (gServer->peers[gJoinQueue[i]].state == ENET_PEER_STATE_CONNECTED)
            needed++;
    if (needed > 8)
        needed = 8;  // Never more than 8 Keens
    return needed;
}

// Client: forget the old game and call the same server again
void NetTest_Reconnect()
{
    const std::string ip = gServerIp;  // Keep a copy: StopClient closes everything
    if (ip.empty())
        return;
    // Paso SALA4: a room needs some steps before the connection: do not start again in the middle of them
    if (gRoomJoin && !gRoomFailed && !gRoomIn && SDL_GetTicks() - gRoomSince < 15000)
        return;
    gRoomAgain = true;
    NetTest_StopClient();
    gWasConnected   = false;  // Fresh start for the status messages
    gGameDeathmatch = -1;     // Wait for new game settings
    // Paso 185a: keep my role in the new game. A spectator in line comes back as a player.
    if (gMySlot == NET_SPECTATOR_SLOT)
        gWantSpectate = !gInLine;
    else if (gMySlot >= 0)
        gWantSpectate = false;
    gInLine = false;
    gMySlot         = -1;     // The server will tell us our number again
    gActiveMask     = 0xFF;
    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Trying to reconnect...\n");
    NetTest_Connect(ip.c_str());
}

// Name of player "slot" (0 = player 1). If unknown: "PLAYER n"
std::string NetTest_GetPlayerName(int slot)
{
    if (slot < 0 || slot >= 8)
        return "PLAYER";
    if (slot == 0 && gClient == nullptr && !gDedicated)
        return GetMyPlayerName();  // Host or local game: player 1 is you (Paso 111g: not if dedicated)
    if (!gNetNames[slot].empty())
        return gNetNames[slot];
    return "PLAYER " + std::to_string(slot + 1);
}

// Ping of player "slot" in milliseconds. -1 if we are not playing online.
int NetTest_GetPlayerPing(int slot)
{
    if (slot < 0 || slot >= 8)
        return -1;
    if (gServer == nullptr && gClient == nullptr)
        return -1;  // Local game: there is no ping
    return gNetPing[slot];
}

// Paso 142: team of player "slot" (0 = RED, 1 = BLUE)
int NetTest_GetPlayerTeam(int slot)
{
    if (slot < 0 || slot >= 8)
        return 0;
    if (slot == 0 && gClient == nullptr && !gDedicated)   // Paso K4-69b
        return gMyTeam;  // Host or local game: player 1 is you
    if (gServer == nullptr && gClient == nullptr)   // Paso HUD4: everybody on this PC: one RED, one BLUE...
        return (gMyTeam + slot) % 2;                // player 1 keeps the team chosen in the menu
    return gNetTeams[slot];
}

// Paso 80: Client: which game the server is playing (0 = not known yet)
int NetTest_GetServerGameEpisode()
{
    return gServerGameEpisode;
}

// Paso 85: Client: game folder of the server, like "keen1dm" (empty = not known)
std::string NetTest_GetServerGameFolder()
{
    return gServerGameFolder;
}

// Paso 90: Client: how many times the server switched to another game
int NetTest_GetServerGameChanges()
{
    return gServerGameChanges;
}
// Paso K4-27g: Client: tell the server "I placed a gem in the holder at tile x, y"
void NetTest_SendGemPlaced(int tx, int ty)
{
    if (gClient == nullptr || gPeer == nullptr || gPeer->state != ENET_PEER_STATE_CONNECTED)
        return;
    const uint8_t msg[5] = { 'g', (uint8_t)(tx & 0xFF), (uint8_t)((tx >> 8) & 0xFF),
                                  (uint8_t)(ty & 0xFF), (uint8_t)((ty >> 8) & 0xFF) };
    ENetPacket* packet = enet_packet_create(msg, 5, ENET_PACKET_FLAG_RELIABLE);
    enet_peer_send(gPeer, 0, packet);
}

// Paso K4-27g: Server: takes the oldest gem placed by a client. False if there is none.
bool NetTest_TakeGemPlaced(int& slot, int& tx, int& ty)
{
    if (gGemCount <= 0)
        return false;
    slot = gGemSlot[0];
    tx = gGemX[0];
    ty = gGemY[0];
    for (int k = 1; k < gGemCount; k++)
    {
        gGemSlot[k - 1] = gGemSlot[k];
        gGemX[k - 1] = gGemX[k];
        gGemY[k - 1] = gGemY[k];
    }
    gGemCount--;
    return true;
}
// Paso K4-28b: Client: tell the server "I joined in the middle of the level, next to player buddy"
void NetTest_SendJoinedNear(int buddy)
{
    if (gClient == nullptr || gPeer == nullptr || gPeer->state != ENET_PEER_STATE_CONNECTED)
        return;
    const uint8_t msg[2] = { 'j', (uint8_t)buddy };
    ENetPacket* packet = enet_packet_create(msg, 2, ENET_PACKET_FLAG_RELIABLE);
    enet_peer_send(gPeer, 0, packet);
}

// Paso K4-28b: Server: takes the oldest "joined next to a friend". False if there is none.
bool NetTest_TakeJoinedNear(int& slot, int& buddy)
{
    if (gJoinCount <= 0)
        return false;
    slot = gJoinSlot[0];
    buddy = gJoinFriend[0];
    for (int k = 1; k < gJoinCount; k++)
    {
        gJoinSlot[k - 1] = gJoinSlot[k];
        gJoinFriend[k - 1] = gJoinFriend[k];
    }
    gJoinCount--;
    return true;
}

// Paso K4-28p: Client: our game calls this every frame while it runs
void NetTest_MarkInGame()
{
    gMyInGameTime = SDL_GetTicks();
}

// Paso K4-28p: Server: is this client inside a game right now? (always true for us and offline)
bool NetTest_IsClientInGame(int slot)
{
    if (gServer == nullptr || slot < NetTest_FirstClientSlot() || slot >= 8)
        return true;
    return SDL_GetTicks() - gCliInGameTime[slot] < 5000;   // Paso K4-29c: more room for lag
}

// Paso K4-48h: when this client last said "I am inside the game" (0 = never)
Uint32 NetTest_GetClientInGameTime(int slot)
{
    if (slot < 0 || slot >= 8)
        return 0;
    return gCliInGameTime[slot];
}

// Paso K4-30a: Client: our spectator camera looks here now (call it every frame while watching)
void NetTest_SetSpectatorCamera(int x, int y)
{
    gMyCamX = x;
    gMyCamY = y;
    gMyCamTime = SDL_GetTicks();
}

// Paso K4-30a: Server: camera number i of the spectators (false if none, or older than 1.5 s)
bool NetTest_GetSpectatorCamera(int i, int& x, int& y)
{
    if (gServer == nullptr || i < 0 || i >= 16)
        return false;
    if (gSpecCamTime[i] == 0 || SDL_GetTicks() - gSpecCamTime[i] > 1500)
        return false;
    x = gSpecCamX[i];
    y = gSpecCamY[i];
    return true;
}

// Paso K4-40a: Server: the match is over: show the final scores to everybody for some seconds
void NetTest_SetMatchOver(int seconds, const int* scores)
{
    if (gServer == nullptr)
        return;
    uint8_t msg[10];
    msg[0] = 'e';
    msg[1] = (uint8_t)seconds;
    for (int i = 0; i < 8; i++)
    {
        gMatchScores[i] = scores[i];
        msg[2 + i] = (uint8_t)(scores[i] < 0 ? 0 : (scores[i] > 255 ? 255 : scores[i]));
    }
    gMatchOverUntil = SDL_GetTicks() + (Uint32)seconds * 1000;
    enet_host_broadcast(gServer, 0, enet_packet_create(msg, 10, ENET_PACKET_FLAG_RELIABLE));

    // 1.0.1: the message above can't carry scores below 0: send them again in 2 bytes (NetGenius 1.0 ignores this one)
    uint8_t full[17];
    full[0] = 'n';
    for (int i = 0; i < 8; i++)
    {
        const int16_t value = (int16_t)scores[i];
        memcpy(full + 1 + i*2, &value, 2);
    }
    enet_host_broadcast(gServer, 0, enet_packet_create(full, 17, ENET_PACKET_FLAG_RELIABLE));
}
// Paso K4-40c: true only once, when the final scores just finished showing
bool NetTest_TakeMatchEnded()
{
    if (gMatchOverUntil == 0 || SDL_GetTicks() < gMatchOverUntil)
        return false;
    gMatchOverUntil = 0;
    return true;
}

// Paso K4-40c: Server: tell everybody that the host went back to its menu
void NetTest_SendBackToLobby()
{
    if (gServer == nullptr)
        return;
    gLobbySince = SDL_GetTicks();
    const uint8_t msg[1] = { 'l' };
    enet_host_broadcast(gServer, 0, enet_packet_create(msg, 1, ENET_PACKET_FLAG_RELIABLE));
}
// Paso K4-43a: may this PC use cheats now? Local game: yes. Online: only if the server allows them.
bool NetTest_CheatsAllowed()
{
    if (DEATHMATCH)   // Paso K4-58a: never in Deathmatch
        return false;
    if (gClient != nullptr)
        return gServerCheats;
    if (gServer != nullptr)
        return gCfgCheats != 0;
    return true;
}

// Paso K4-44a: cheats of one Keen (1 god, 2 jump, 4 noclip). Local game: this PC's cheats, as always.
// Server: our own Keen uses our cheats, the others use what their players sent. Client: only our own Keen.
static int NetTest_CheatBits(int p)
{
    if (DEATHMATCH)   // Paso K4-58a: a cheat left on from CO-OP does nothing in Deathmatch
        return 0;
    const auto &c = gBehaviorEngine.mCheatmode;
    const int mine = (c.god ? 1 : 0) | (c.jump ? 2 : 0) | (c.noclipping ? 4 : 0);
    if (gClient != nullptr)
        return (p == gMySlot) ? mine : 0;
    if (gServer != nullptr)
    {
        if (gCfgCheats == 0)
            return 0;
        if (p == 0 && !gDedicated)
            return mine;
        return (p >= 0 && p < 8) ? gCliCheatBits[p] : 0;
    }
    return mine;
}
bool Cheat_God(int p)    { return (NetTest_CheatBits(p) & 1) != 0; }
bool Cheat_Jump(int p)   { return (NetTest_CheatBits(p) & 2) != 0; }
bool Cheat_Noclip(int p) { return (NetTest_CheatBits(p) & 4) != 0; }

// Paso K4-44a: Client: ask the server for free items for my Keen
void NetTest_RequestItemsCheat()
{
    if (gPeer == nullptr || gPeer->state != ENET_PEER_STATE_CONNECTED)
        return;
    const uint8_t msg[1] = { 'v' };
    enet_peer_send(gPeer, 0, enet_packet_create(msg, 1, ENET_PACKET_FLAG_RELIABLE));
}

// Paso K4-44a: Server: true once if player p asked for free items (and cheats are allowed)
bool NetTest_TakeItemsCheat(int p)
{
    if (gServer == nullptr || p < 0 || p >= 8 || !gCliWantsItems[p])
        return false;
    gCliWantsItems[p] = false;
    return gCfgCheats != 0;
}

// Paso K4-44f: Client: a new game starts on the world map: forget the server's level from the last game
void NetTest_NewGameStarted()
{
    // Paso K4-53d: Deathmatch starts inside the server's level; CO-OP starts on the world map (0)
    if (gClient != nullptr)
        gNetLevel = (gGameDeathmatch > 0) ? gGameLevel : 0;
}

// Paso K4-53d: Client: the level the server says it is playing
int NetTest_GetGameLevel()
{
    return gGameLevel;
}

void NetTest_SetCheatsAllowed(bool allowed)
{
    gCfgCheats = allowed ? 1 : 0;
}

// Paso RUN1: the RUN row of the menus
void NetTest_SetRunAllowed(bool allowed)
{
    gCfgRun = allowed ? 1 : 0;
}

bool NetTest_GetRunOption()
{
    return gCfgRun != 0;
}

bool NetTest_GetCheatsOption()
{
    return gCfgCheats != 0;
}

// Paso K4-40c2 + K4-40c3: a new game started: announce it again, and tell the clients
void NetTest_ClearLobby()
{
    if (gServer != nullptr)
        gGameId++;   // Paso K4-44g: the server started a new game: a new number
    if (gServer != nullptr && gLobbySince != 0)
    {
        const uint8_t msg[1] = { 'k' };
        enet_host_broadcast(gServer, 0, enet_packet_create(msg, 1, ENET_PACKET_FLAG_RELIABLE));
    }
    gLobbySince = 0;
}

// Paso K4-44g: the number of the server's game (a new game = a new number)
int NetTest_GetGameId()
{
    return gGameId;
}
// Paso K4-46a: server: tell the clients which levels are finished (when it changes, and every 2 s)
void NetTest_SetLevelsDone(uint32_t mask)
{
    static Uint32 lastSent = 0;
    if (gServer == nullptr)
        return;
    if (mask == gLevelsDone && SDL_GetTicks() - lastSent < 2000)
        return;
    lastSent = SDL_GetTicks();
    gLevelsDone = mask;
    uint8_t buf[5] = { 'r' };
    memcpy(buf + 1, &mask, 4);
    enet_host_broadcast(gServer, 0, enet_packet_create(buf, 5, ENET_PACKET_FLAG_RELIABLE));
}
uint32_t NetTest_GetLevelsDone() { return gLevelsDone; }

// Paso K4-47a: trophies shared in CO-OP: 'q', count(4), name
// From a client: "I advanced this trophy by count". From the server: count 0 = "the team completed it".
static ENetPacket* NetTest_MakeAchvPacket(const std::string& name, int count)
{
    const size_t n = std::min<size_t>(name.size(), 60);
    uint8_t buf[65] = { 'q' };
    memcpy(buf + 1, &count, 4);
    memcpy(buf + 5, name.data(), n);
    return enet_packet_create(buf, 5 + n, ENET_PACKET_FLAG_RELIABLE);
}
// Client: tell the server we advanced a trophy (does nothing offline)
void NetTest_ReportAchievement(const std::string& name, int count)
{
    if (gClient == nullptr || gPeer == nullptr || gPeer->state != ENET_PEER_STATE_CONNECTED || count <= 0)
        return;
    enet_peer_send(gPeer, 0, NetTest_MakeAchvPacket(name, count));
}
// Server: a trophy was completed: tell every client
void NetTest_AnnounceAchievement(const std::string& name)
{
    if (gServer == nullptr || gServer->connectedPeers == 0)
        return;
    enet_host_broadcast(gServer, 0, NetTest_MakeAchvPacket(name, 0));
}
// Both: take the next trophy news that arrived (false = none)
bool NetTest_TakeAchievement(std::string& name, int& count)
{
    if (gAchvIn.empty())
        return false;
    name = gAchvIn.front().first;
    count = gAchvIn.front().second;
    gAchvIn.erase(gAchvIn.begin());
    return true;
}

// Paso K4-40c: Client: true only once, after the host went back to its menu
bool NetTest_TakeHostToLobby()
{
    const bool was = gHostToLobby;
    gHostToLobby = false;
    return was;
}

// Paso K4-40a: are the final scores showing right now?
bool NetTest_IsMatchOver()
{
    return gMatchOverUntil != 0 && SDL_GetTicks() < gMatchOverUntil;
}

// Paso K4-40a: final score of a player (for the board)
int NetTest_GetMatchScore(int slot)
{
    return (slot >= 0 && slot < 8) ? gMatchScores[slot] : 0;
}
// Paso K4-58b: Server or local game: seconds left in the round (-1 = no clock). Sent once per second.
void NetTest_SetClock(int seconds)
{
    if (gClient != nullptr)
        return;   // a client only listens
    gClockSec = seconds;
    gClockAt = SDL_GetTicks();
    static Uint32 lastSent = 0;
    if (gServer == nullptr || SDL_GetTicks() - lastSent < 1000)
        return;
    lastSent = SDL_GetTicks();
    const int16_t value = (int16_t)seconds;
    uint8_t msg[3] = { 't', 0, 0 };
    memcpy(msg + 1, &value, 2);
    enet_host_broadcast(gServer, 0, enet_packet_create(msg, 3, ENET_PACKET_FLAG_RELIABLE));
}

// Paso K4-58b: the clock to show (-1 = nothing). An old value (no news for 3 seconds) is not shown.
int NetTest_GetClock()
{
    return (gClockAt != 0 && SDL_GetTicks() - gClockAt < 3000) ? gClockSec : -1;
}

// Paso K4-39a: Server: pause or resume the game for everybody
void NetTest_SetPaused(bool paused)
{
    if (gServer == nullptr || paused == gNetPaused)
        return;
    gNetPaused = paused;
    NetTest_ServerNotice(paused ? "GAME PAUSED BY HOST" : "GAME RESUMED");
    const uint8_t pauseMsg[2] = { 'p', (uint8_t)(paused ? 1 : 0) };
    enet_host_broadcast(gServer, 0, enet_packet_create(pauseMsg, 2, ENET_PACKET_FLAG_RELIABLE));   // tell them now
}

// Paso K4-39a: is the game paused by the host? (never stuck if the connection is gone)
bool NetTest_IsPaused()
{
    if (NetTest_IsMatchOver())
        return true;   // Paso K4-40a: nothing moves while the final scores show
    // Paso K4-48f4: Client: after the final scores, stay frozen up to 3 more seconds
    // while the host's "back to the menu" message arrives (nothing dies or sounds meanwhile)
    if (gClient != nullptr && gMatchOverUntil != 0 && SDL_GetTicks() < gMatchOverUntil + 3000)
        return true;
    if (gServer != nullptr)
        return gNetPaused;
    return gNetPaused && gPeer != nullptr && gPeer->state == ENET_PEER_STATE_CONNECTED;
}