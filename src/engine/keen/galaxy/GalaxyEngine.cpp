#include <base/GsLogging.h>
#include <base/GsTimer.h>
#include <base/GsApp.h>
#include <base/interface/StringUtils.h>
#include <widgets/GsMenuController.h>
#include <graphics/CColorMerge.h>
#include <base/video/CVideoDriver.h>
#include <fileio/KeenFiles.h>
#include <base/GsArguments.h>

#include <base/audio/Audio.h>

#include "GalaxyEngine.h"
#include "engine/core/CResourceLoader.h"
#include "engine/core/CBehaviorEngine.h"
#include "engine/core/menu/MainMenu.h"
#include "fileio/CConfiguration.h"
#include "fileio/CPatcher.h"
#include "fileio/CSaveGameController.h"
#include "engine/core/CMessages.h"

#include "CPassive.h"
#include "CPlayGameGalaxy.h"

#include "engine/core/menu/ControlSettings.h"
#include "menu/ComputerWrist.h"
#include "res/CAudioGalaxy.h"

std::vector<int> NetTest_ListLevels();  // Paso K4-2c: lives in NetTest.cpp
extern bool gNetGameReady;  // Paso K4-4: lives in NetTest.cpp
bool NetTest_IsDownloading();           // Paso K4-72a: lives in NetTest.cpp
std::string NetTest_GetDownloadText();  // Paso K4-72a: lives in NetTest.cpp
bool NetTest_GetGameInfo(int& deathmatch, int& fragLimit, int& timeLimit, int& players);  // Paso K4-5b
void NetTest_ClearLobby();    // Paso K4-44g: lives in NetTest.cpp
int NetTest_GetGameId();      // Paso K4-44g: lives in NetTest.cpp
int NetTest_GetGameDifficulty();  // Paso K4-5b: lives in NetTest.cpp
int NetTest_GetClientStatus();  // Paso K4-10: 1 = connecting, 2 = connected
std::string NetTest_GetRoomCode();   // Paso SALA8: lives in NetTest.cpp ("" = no room)
Uint32 NetTest_GetServerSilence();   // Paso K4-68e: lives in NetTest.cpp
void NetTest_StopClient();      // Paso K4-10
extern bool gNetBlockInput;     // Paso K4-10: true = send no keys to the server
std::string NetTest_GetServerIp();      // Paso K4-26a: lives in NetTest.cpp
std::string NetTest_GetRejectReason();  // Paso K4-26a: lives in NetTest.cpp
bool NetTest_IsMyVersionOld();          // Paso UPD4: lives in NetTest.cpp
bool Update_IsEnabled();                // Paso UPD4: lives in updatecheck.cpp
void Update_SetToJoin();                // Paso UPD4: lives in updatecheck.cpp
#include "graphics/GsGraphics.h"        // Paso K4-26a: fonts
void NetTest_Reconnect();               // Paso K4-26b: lives in NetTest.cpp
int NetTest_GetServerGameChanges();     // Paso K4-26c: lives in NetTest.cpp
int NetTest_GetServerGameEpisode();     // Paso K4-53c: lives in NetTest.cpp (0 = the host is in its game selector)
int NetTest_GetGameLevel();             // Paso K4-53d: lives in NetTest.cpp
#include "engine/CGameLauncher.h"       // Paso K4-26c: to go back to the game selector
static std::string gLeaveText1, gLeaveText2;  // Paso K4-26b: why we left (shown for a while)
static Uint32 gLeaveUntil = 0;
static bool gNetEngineRestarted = false;  // Paso K4-28k: Keen 4 was opened (again) from the game selector
static Uint32 gOpenMenuAt = 0;   // Paso K4-48f5: open the main menu at this time (0 = no)
int NetTest_GetServerStartResult();     // Paso K4-32: 1 = server started, other = failed, 0 = no server
void NetTest_MarkInGame();   // Paso K4-35b: lives in NetTest.cpp
extern bool DEATHMATCH;        // Paso K4-48a: true = Deathmatch (shared with Keen 1)
extern bool gMenuDeathmatch;   // Paso K4-48a: DEATHMATCH chosen in the menu
extern int gDMLevel;           // Paso K4-48a: the map chosen for Deathmatch
#include <algorithm>           // Paso K4-48a: std::find

// Paso K4-50b: the Deathmatch map, only if it is in the MAP list. Otherwise, the first map of the list
static int K4_ValidDMLevel()
{
    const std::vector<int> levels = NetTest_ListLevels();
    if (std::find(levels.begin(), levels.end(), gDMLevel) != levels.end())
        return gDMLevel;
    return levels.empty() ? 1 : levels.front();
}

bool NetTest_IsMatchOver();       // Paso K4-48f: lives in NetTest.cpp
bool NetTest_TakeMatchEnded();    // Paso K4-48f
void NetTest_SendBackToLobby();   // Paso K4-48f
bool NetTest_TakeHostToLobby();   // Paso K4-48f
bool NetTest_IsDedicated();       // Paso K4-48f
int NetTest_GetNeededPlayers();                // Paso K4-79a: lives in NetTest.cpp
void NetTest_Notice(const std::string& text);  // Paso K4-79a: lives in NetTest.cpp
bool NetTest_GetChatLine(int i, std::string& text, Uint32& ageMs);   // Paso K4-53a: lives in NetTest.cpp
// Paso K4-69a: dedicated server: start the game from server.cfg by itself (all these live in other files)
bool NetTest_GetCfgStart(int& level, int& fragLimit, int& timeLimit, int& players);
bool NetTest_GetCfgCoop(int& players);
bool NetTest_TakeModeChange();   // Paso K4-74a: true once: time to start the other mode
void NetTest_GetCfgDMOptions(bool& monsters, bool& suicide, int& itemsMs, int& ammo,
                             int& shieldSec, int& lives, bool& teams);
extern int FRAG_LIMIT;
extern int gTimeLimitMin;
extern bool gMonsters;
extern bool gSuicidePenalty;
extern int gItemRespawnMs;
extern int gStartAmmo;
extern Uint32 PROTECT_TIME_MS;
extern int gDMLives;
extern bool gTeams;

namespace galaxy
{


const Uint32 GalaxySongAssignments[] =
{
    0x02F206,  // Keen 4
    0x03067A,  // Keen 5
    0x03103E,  // Keen 6
    0x02A872,  // Keen 6 Demo
    0x030C9E   // Keen 6, version 1.50
};



bool setupAudio()
{

    gMusicPlayer.setIMFLoadTrackCallback(imfMusicTrackloader);
    const CExeFile &ExeFile = gKeenFiles.exeFile;
    const auto ep = static_cast<unsigned int>(ExeFile.getEpisode());

    CAudioGalaxy *audio = new CAudioGalaxy();

    if(audio->loadSoundData(0))
    {
        const std::map<int, int> &slotMap = audio->sndSlotMapGalaxy[ep];
        gAudio.setupSoundData(slotMap, audio);
        return true;
    }

    return false;
}

bool loadLevelMusic(const int level)
{

    CExeFile &ExeFile = gKeenFiles.exeFile;
    const auto episode = ExeFile.getEpisode();
    int Idx = episode-4;

    if(episode == 6)
    {
        if(ExeFile.isDemo())
        {
            Idx = 3;
        }
        if(ExeFile.getEXEVersion() == 150)
        {
            Idx = 4;
        }
    }

    const std::string path = gKeenFiles.gameDir;

    std::string levelname = "level";
    if(level < 10) levelname += "0";
    levelname += itoa(level) + ".ck" + itoa(episode);

    gMusicPlayer.setIMFLoadTrackCallback(imfMusicTrackloader);
    if(gMusicPlayer.LoadfromMusicTable(path, levelname))
    {
        return true;
    }

    int track = gMusicPlayer.readTrackNofromMusicTable(path, levelname);

    // Does the file provide some number as track number to use.
    if(track <= -1)
    {
        track = 0;
        gs_byte* rawDataPtr = ExeFile.getRawData();

        gs_byte* musictable_start = rawDataPtr+GalaxySongAssignments[Idx];

        memcpy( &track, musictable_start+level*sizeof(Uint16), sizeof(Uint16));
    }

    if(track > 30)
    {
      gLogging.textOut("Sorry, this track is invalid! Please report the developers.");
      return false;
    }

    return  gMusicPlayer.loadTrack(track);
}

GalaxyEngine::GalaxyEngine(const bool openedGamePlay,
             const int ep,
             const std::string &dataPath) :
KeenEngine(openedGamePlay, ep, dataPath),
mEp(ep)
{}

bool GalaxyEngine::start()
{
    gNetEngineRestarted = true;   // Paso K4-28k: join the server's game again
    gNetGameReady = false;        // Paso K4-28k: wait until this new Keen 4 has loaded
    if(!setupNativeRes("Galaxy", 2))
      return false;

    return KeenEngine::start();
}

// Paso K4-69a: dedicated server: start the game from server.cfg by itself
// Paso K4-74a: now a function: it is also used to change between Deathmatch and CO-OP
static void K4_StartCfgGame(std::vector<int> &spriteVars)
{
    int level = 0, frags = 0, mins = 0, players = 0;
    const bool startDM   = NetTest_GetCfgStart(level, frags, mins, players);
    const bool startCoop = !startDM && NetTest_GetCfgCoop(players);
    if (startDM)
    {
        int shieldSec = 0;
        NetTest_GetCfgDMOptions(gMonsters, gSuicidePenalty, gItemRespawnMs, gStartAmmo,
                                shieldSec, gDMLives, gTeams);
        PROTECT_TIME_MS = (Uint32)shieldSec * 1000;   // seconds -> milliseconds
        FRAG_LIMIT    = frags;
        gTimeLimitMin = mins;
        gDMLevel      = level;
        gDMLevel      = K4_ValidDMLevel();   // not in this game: use its first map
    }
    if (startDM || startCoop)
    {
        gMenuDeathmatch = startDM;
        gBehaviorEngine.setNumPlayers(players);
        spriteVars.clear();                 // one colour per player
        for (int i = 0; i < players; i++)
            spriteVars.push_back(i);
        gEventManager.add( new StartNewGameEvent(NORMAL, -1, startDM) );
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Keen 4 dedicated: starting " +
                         std::string(startDM ? "Deathmatch on level " + std::to_string(gDMLevel) : "CO-OP") +
                         " for " + std::to_string(players) + " players\n");
    }
}

void GalaxyEngine::ponder(const float deltaT)
{
    const int ep = gBehaviorEngine.getEpisode();

    watchResolution();   // Paso RES1

    // Paso K4-69a: dedicated server: nobody uses the menu there
    if (NetTest_IsDedicated() && gMenuController.active())
        gMenuController.clearMenuStack();

    // Paso K4-74a: dedicated server: change between Deathmatch and CO-OP (vote or MODE command)
    {
        static Uint32 sStartModeAt = 0;   // when the new mode starts (0 = no change)
        if (sStartModeAt == 0 && mOpenedGamePlay && !NetTest_IsMatchOver() && NetTest_TakeModeChange())
        {
            NetTest_SendBackToLobby();    // the clients leave the level and wait for the new game
            gMenuController.clearMenuStack();
            switchToPassive();
            gAudio.stopAllSounds();
            sStartModeAt = SDL_GetTicks() + 1500;
        }
        else if (sStartModeAt != 0 && SDL_GetTicks() >= sStartModeAt)
        {
            sStartModeAt = 0;
            K4_StartCfgGame(mSpriteVars);
        }
    }

    // Paso K4-5b: Client: when the server's game info arrives, join its game automatically
    {
        static bool autoJoined = false;
        static Uint32 readySince = 0;  // when our game finished loading (0 = not yet)
        int dm, frags, mins, players;
        
        if (gNetEngineRestarted)   // Paso K4-28k: a fresh Keen 4: forget we joined before
        {
            gNetEngineRestarted = false;
            autoJoined = false;
            readySince = 0;
        }

        if (!gNetGameReady)
            readySince = 0;
        else if (readySince == 0)
            readySince = SDL_GetTicks();
        // Paso K4-10: Client connecting or waiting to join: no menus and no keys
        const int status = NetTest_GetClientStatus();
        const bool haveInfo = NetTest_GetGameInfo(dm, frags, mins, players);
        if (haveInfo)
            gTeams = (dm & 64) != 0;      // Paso K4-55a + K4-75e: TEAMS from the server, always up to date
        const bool waiting = !autoJoined && !mOpenedGamePlay && (status == 1 || status == 2);
        const bool joining = waiting && (status == 1 || haveInfo);
        gNetBlockInput = joining;
        // Paso K4-53b: connected, but the host has not started yet: ESC opens the menu and we stay connected
        static bool waitMenu = false;       // true = the menu was opened with ESC during the wait
        static Uint32 waitMenuAt = 0;       // when it was opened
        const bool inLobby = waiting && status == 2 && !haveInfo;
        if (!inLobby)
            waitMenu = false;
        else if (waitMenu && gMenuController.empty() && SDL_GetTicks() - waitMenuAt > 500)
            waitMenu = false;               // the player closed the menu: waiting again
        if (waiting)
            gMenuController.hide(!waitMenu);   // no menu while connecting, except the one opened with ESC
        if (joining)
        {
            gInput.flushAll();              // throw away any key pressed now
            mpComputerWrist = nullptr;      // Paso K4-53b: the help screen closes too
            if (!gMenuController.empty())
                gMenuController.clearMenuStack();
        }
        if (inLobby && !waitMenu && !mpComputerWrist)
        {
            if (gInput.getPressedKey(KQUIT))
            {
                waitMenu = true;
                waitMenuAt = SDL_GetTicks();
                gMenuController.clearMenuStack();
                gMenuController.hide(false);
                openMainMenu();
                gInput.flushAll();          // this ESC must not close the menu again
            }
            else if (!gMenuController.empty())
                gInput.flushAll();          // a hidden menu must not receive keys
        }
            static int sJoinedGameId = -1;   // Paso K4-44g
        if (!autoJoined && !mOpenedGamePlay && readySince != 0 &&
            SDL_GetTicks() - readySince > 3000 &&
            !NetTest_IsDownloading() &&   // Paso K4-72a: wait until the levels have arrived
            NetTest_GetGameInfo(dm, frags, mins, players))
        {
            autoJoined = true;
            gBehaviorEngine.setNumPlayers(players);
            DEATHMATCH = (dm & 1) != 0;   // Paso K4-48a: play the server's mode

            // One colour (sprite variant) per player, or the game would crash
            mSpriteVars.clear();
            for (int i = 0; i < players; i++)
                mSpriteVars.push_back(i);

            gMenuController.clearMenuStack();  // close any open menu
            gMenuController.hide(false);       // Paso K4-10: menus work again inside the game

            const int diff = NetTest_GetGameDifficulty();
            const Difficulty d = (diff >= EASY && diff <= ELITE) ? (Difficulty)diff : NORMAL;
            // Paso K4-53d: Deathmatch: straight into the server's level (-1 = world map, for CO-OP)
            const int gameLevel = NetTest_GetGameLevel();
            const int joinLevel = ((dm & 1) != 0 && gameLevel > 0) ? gameLevel : -1;
            gEventManager.add( new StartNewGameEvent(d, joinLevel, (dm & 1) != 0) );   // Paso K4-49g: carry the server's mode
            gLogging.textOut(FONTCOLORS::GREEN, "[NET] Keen 4: joining the server's game automatically\n");
            sJoinedGameId = NetTest_GetGameId();   // Paso K4-44g: the game we joined
        }
        // Paso K4-44g: Client: the server started a NEW game (same settings): leave the old one and join again
        if (autoJoined && mOpenedGamePlay && status == 2 && NetTest_GetGameId() != sJoinedGameId)
        {
            autoJoined = false;          // The join code above runs again
            mOpenedGamePlay = false;
            gMenuController.clearMenuStack();
            gEventManager.add( new GMSwitchToPassiveMode() );
            gLogging.textOut(FONTCOLORS::GREEN, "[NET] Keen 4: the server started a new game: joining again\n");
        }
        // Paso K4-48f: Client: the host went back to its menu after the final scores -> leave the level and wait
        if (NetTest_TakeHostToLobby() && autoJoined && mOpenedGamePlay)
        {
            autoJoined = false;          // join again when the host starts a new game
            gMenuController.clearMenuStack();
            switchToPassive();           // Paso K4-48f3: really leave the level (Keen 4 ignores GMSwitchToPassiveMode)
            gAudio.stopAllSounds();   // Paso K4-48f4: no sounds left over from the level
            gLogging.textOut(FONTCOLORS::GREEN, "[NET] Keen 4: host back to the menu: waiting\n");
        }
        // Paso K4-53c: Client: the host went to its game selector -> leave the level and wait (like Keen 1, Paso 91d)
        if (autoJoined && mOpenedGamePlay && status == 2 && NetTest_GetServerGameEpisode() == 0)
        {
            autoJoined = false;          // join again when the host starts a new game
            gMenuController.clearMenuStack();
            mpComputerWrist = nullptr;   // the help screen closes too
            switchToPassive();
            gAudio.stopAllSounds();
            gLogging.textOut(FONTCOLORS::GREEN, "[NET] Keen 4: host went to the game selector: waiting\n");
        }
        // Paso UPD4: Client: the server has a newer NetGenius -> go to the game list, which updates and joins again
        if (status == 7 && NetTest_IsMyVersionOld() && Update_IsEnabled())
        {
            NetTest_StopClient();
            autoJoined = false;
            gNetGameReady = false;
            gMenuController.clearMenuStack();
            gMenuController.hide(false);
            Update_SetToJoin();
            gLogging.textOut(FONTCOLORS::GREEN, "[NET] The server is newer: looking for an update\n");
            gEventManager.add( new GMSwitchToGameLauncher() );
            return;
        }
        // Paso K4-26c: Client: the server switched to another game (like Keen 1, Paso 91)
        // -> call it again and go back to the game selector, which opens the server's game by itself
        static int knownGameChanges = -1;
        const bool otherGame = (status == 7 &&
            NetTest_GetRejectReason().find("MOD VERSION") != 0 &&   // Paso UPD4: calling again does not help
            NetTest_GetRejectReason().find("SERVER USES") != std::string::npos);  // e.g. "YOU HAVE KEEN 4, SERVER USES KEEN 1"
        if (!gNetGameReady)
            knownGameChanges = -1;   // Still loading: take note when ready
        else if (knownGameChanges < 0)
            knownGameChanges = NetTest_GetServerGameChanges();  // Game ready: remember how it is now
        else if (status != 0 && (otherGame || NetTest_GetServerGameChanges() != knownGameChanges))
        {
            knownGameChanges = -1;
            autoJoined = false;        // Join again in the new game
            gNetGameReady = false;     // New ID card only when the new game is loaded
            gMenuController.clearMenuStack();
            gMenuController.hide(false);
            NetTest_Reconnect();       // Fresh connection for the new game
            gLogging.textOut(FONTCOLORS::GREEN, "[NET] Keen 4: server changed to another game: back to the game selector\n");
            gEventManager.add( new GMSwitchToGameLauncher() );
            return;
        }

        // Paso K4-26b: Client: kicked, rejected or connection lost (like Keen 1, Pasos 93b, 117 and 136)
        static Uint32 lostSince = 0;
        static int lostStage = 0;  // 0 ok, 1 lost, 2 reconnecting, 3 menu soon, 4 done, 5 out of the game but calling
        const Uint32 now = SDL_GetTicks();
        auto leaveGame = [this]()
        {
            autoJoined = false;            // If the server comes back, join again
            gMenuController.hide(false);
            if (mOpenedGamePlay)
                switchToPassive();         // Back to the title screen
        };
        // Paso K4-54b: we chose "Disconnect": leave the level and go to the main menu
        if (autoJoined && status == 0)
        {
            const bool wasPlaying = mOpenedGamePlay;
            leaveGame();
            if (wasPlaying)
            {
                gBehaviorEngine.setPause(false);
                gAudio.stopAllSounds();
                lostStage = 3;             // The code below opens the main menu in half a second
                lostSince = now;
            }
            gLogging.textOut(FONTCOLORS::GREEN, "[NET] Keen 4: disconnected by the player\n");
        }
        if (status == 6 || status == 7)    // Kicked for ping, or rejected: hang up for good
        {
            gLeaveText1 = (status == 6) ? "PING TOO HIGH" : "REJECTED BY SERVER:";
            gLeaveText2 = (status == 7) ? NetTest_GetRejectReason() : "";
            gLeaveUntil = now + 10000;     // Show it for 10 seconds
            NetTest_StopClient();
            leaveGame();
            lostStage = 3;
            lostSince = now;
            gLogging.textOut(FONTCOLORS::RED, "[NET] Keen 4: left the game: " + gLeaveText1 + " " + gLeaveText2 + "\n");
        }
        else if (lostStage == 4 && autoJoined)
            lostStage = 0;                 // A new game started: watch the connection again
        else if (lostStage == 0 && status == 4)
        {
            lostStage = 1;
            lostSince = now;
        }
        else if (lostStage == 1 && now - lostSince > 1000)
        {
            lostStage = 2;
            lostSince = now;
            NetTest_Reconnect();           // Call the server again
        }
        else if (lostStage == 2 && status == 2)
            lostStage = 0;                 // Back online: keep playing
        else if (lostStage == 2 && now - lostSince > 4000)
        {
            lostStage = 5;                 // No answer: leave the game, but keep calling
            lostSince = now;
            leaveGame();
        }
        else if (lostStage == 5)
        {
            static Uint32 lastTry = 0;
            // ESC read straight from the keyboard (while connecting, the normal keys are blocked)
            const bool escNow = SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_ESCAPE] != 0 ||
                                gInput.getRawPadCommand(0, IC_BACK);   // Paso PAD1
            if (status == 2)
                lostStage = 0;             // The server is back: the join code enters its game
            else if (escNow || now - lostSince > 120000)
            {
                NetTest_StopClient();      // Stop calling: now it is a normal local game
                gMenuController.hide(false);
                lostStage = 3;
                lostSince = now;
                gLogging.textOut(FONTCOLORS::RED, "[NET] Keen 4: stopped calling the server\n");
            }
            else if (now - lastTry > 5000)
            {
                lastTry = now;
                NetTest_Reconnect();
            }
        }
        else if (lostStage == 3 && now - lostSince > 500)
        {
            lostStage = 4;
            openMainMenu();
        }
    }
    
    // Paso K4-48f: while the final scores show, nobody can open the menu (server or client)
    if (NetTest_IsMatchOver() && gMenuController.active())
        gMenuController.clearMenuStack();

    // Paso K4-48f: host: the final scores ended -> back to the main menu, the players wait for us
    if (NetTest_TakeMatchEnded() && NetTest_GetServerStartResult() == 1 && !NetTest_IsDedicated())
    {
        NetTest_SendBackToLobby();
        gMenuController.clearMenuStack();
        switchToPassive();               // Paso K4-48f3: back to the title screen for real
        gAudio.stopAllSounds();   // Paso K4-48f4: no sounds left over from the level
        gOpenMenuAt = SDL_GetTicks() + 500;   // Paso K4-48f5: the menu opens in half a second (like after a lost connection)
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Keen 4: match over: host back to the menu\n");
    }
    // Paso K4-48f5: time to open the host's main menu
    if (gOpenMenuAt != 0 && SDL_GetTicks() >= gOpenMenuAt)
    {
        gOpenMenuAt = 0;
        gInput.flushAll();   // forget keys pressed meanwhile
        openMainMenu();
    }
    // Paso K4-35b: an open menu or help screen pauses our game, but we are still in it
    if (mOpenedGamePlay && (!gMenuController.empty() || mpComputerWrist))
        NetTest_MarkInGame();

    if(mpComputerWrist)
    {
        mpComputerWrist->ponder(deltaT);
        return;
    }

    KeenEngine::ponder(deltaT);

    if( gInput.getPressedCommand(IC_HELP) && !gMenuController.empty())
    {
        // Check if music is playing and pause if it is
        gMusicPlayer.pause();

        // Episode 6 for a strange reason does not have the help screen
        if(!mpComputerWrist && (ep!=6))
        {
            gBehaviorEngine.setPause(false);
            gEventManager.add( new CloseAllMenusEvent() );

            mpComputerWrist.reset(new ComputerWrist(false, true, false));

            if(ep == 5)
            {
                mpComputerWrist->playSong(8);
            }
        }
    }

}

void GalaxyEngine::render()
{
    KeenEngine::render();

    if(mpComputerWrist)
    {
        mpComputerWrist->render();
    }
    
    // Paso K4-26a: Client: show the connection status on screen (like Keen 1)
    std::string line1, line2;
    switch (NetTest_GetClientStatus())
    {
        case 1: line1 = "CONNECTING TO " + NetTest_GetServerIp() + "..."; break;
        case 2:
            if (!mOpenedGamePlay)
            {
                int a, b, c, d;
                line1 = NetTest_GetGameInfo(a, b, c, d) ? "CONNECTED! JOINING..."
                                                        : "WAITING FOR HOST TO START";
                if (NetTest_IsDownloading())
                    line1 = NetTest_GetDownloadText();   // Paso K4-72a: show the progress
            }
            break;
        case 3: line1 = "CANNOT CONNECT TO SERVER"; break;
        case 4: line1 = "CONNECTION TO " + NetTest_GetServerIp() + " LOST"; break;
        case 5: line1 = "SERVER FULL"; break;
        case 6: line1 = "PING TOO HIGH"; break;
        case 7: line1 = "REJECTED BY SERVER:"; line2 = NetTest_GetRejectReason(); break;
        default: break;
    }
    // Paso K4-68e: Client: the connection failed in the middle of the game: say it while we keep playing
    if (mOpenedGamePlay)
    {
        const int netStatus = NetTest_GetClientStatus();
        const Uint32 silence = NetTest_GetServerSilence();
        if (netStatus == 1 || netStatus == 4 || silence > 8000)
            line1 = "DISCONNECTED - RECONNECTING...";
        else if (silence > 2000)
            line1 = "CONNECTION PROBLEM...";
    }
    // Paso K4-32: Server: say once if the server started (like Keen 1)
    static bool serverNoticeShown = false;
    static Uint32 serverNoticeUntil = 0;
    if (gNetGameReady && !serverNoticeShown && NetTest_GetServerStartResult() != 0)
    {
        serverNoticeShown = true;
        serverNoticeUntil = SDL_GetTicks() + 5000;  // Show it for 5 seconds
    }
    if (line1.empty() && SDL_GetTicks() < serverNoticeUntil)
        line1 = (NetTest_GetServerStartResult() == 1) ? "SERVER SUCCESSFULLY INITIALIZED"
                                                      : "SERVER FAILED TO INITIALIZE";
    if (line1 == "SERVER SUCCESSFULLY INITIALIZED" && !NetTest_GetRoomCode().empty())
        line1 = "YOUR ROOM IS OPEN: " + NetTest_GetRoomCode();   // Paso SALA8

    if (line1.empty() && SDL_GetTicks() < gLeaveUntil)
    {
        line1 = gLeaveText1;   // Paso K4-26b: we were kicked or rejected: say why for a while
        line2 = gLeaveText2;
    }
    if (!line1.empty() && gNetGameReady)
    {
        auto &Font = gGraphics.getFontLegacy(0);
        const Uint32 oldColor = Font.getFGColor();
        GsWeakSurface weak(gVideoDriver.getBlitSurface());
        SDL_Surface *screen = gVideoDriver.getBlitSurface();
        Font.setupColor(weak.mapRGB(255, 255, 255));
        const int rowH = Font.getPixelTextHeight() + 1;
        // Paso K4-68e: inside a game the text goes at the bottom, so it does not cover the HUD
        const int border = gVideoDriver.getVidConfig().mHorizBorders;
        const int top = mOpenedGamePlay ? screen->h - border - 2 * rowH - 4 : border + 4;
        int y = top;
        for (const std::string &txt : {line1, line2})
        {
            if (txt.empty())
                continue;
            SDL_Rect strip;  // Black strip behind the letters, so they can be read
            strip.x = 2;
            strip.y = y - 1;
            strip.w = (Uint16)(Font.calcPixelTextWidth(txt) + 4);
            strip.h = (Uint16)rowH;
            SDL_FillRect(screen, &strip, SDL_MapRGB(screen->format, 0, 0, 0));
            Font.drawFont(weak, txt, 4, y, false);
            y += rowH;
        }
        Font.setupColor(oldColor);
    }

    // Paso K4-53a: the last 2 notices (JOINED, LEFT...) also show on the title screen and behind a menu
    if (gNetGameReady && (!mOpenedGamePlay || gMenuController.active()))
    {
        std::vector<std::string> notices;
        for (int i = 0; i < 8; i++)
        {
            std::string text;
            Uint32 age = 0;
            if (NetTest_GetChatLine(i, text, age) && age < 6000)   // each one shows for 6 seconds
                notices.push_back(text);
        }
        auto &Font = gGraphics.getFontLegacy(0);
        const Uint32 oldColor = Font.getFGColor();
        GsWeakSurface weak(gVideoDriver.getBlitSurface());
        SDL_Surface *screen = gVideoDriver.getBlitSurface();
        Font.setupColor(weak.mapRGB(255, 255, 255));
        const int rowH = Font.getPixelTextHeight() + 1;
        int y = gVideoDriver.getVidConfig().mHorizBorders + 4;
        if (!line1.empty()) y += rowH;   // below the connection text
        if (!line2.empty()) y += rowH;
        for (size_t i = (notices.size() > 2) ? notices.size() - 2 : 0; i < notices.size(); i++)
        {
            SDL_Rect strip;   // black strip behind the letters
            strip.x = 2;
            strip.y = y - 1;
            strip.w = (Uint16)(Font.calcPixelTextWidth(notices[i]) + 4);
            strip.h = (Uint16)rowH;
            SDL_FillRect(screen, &strip, SDL_MapRGB(screen->format, 0, 0, 0));
            Font.drawFont(weak, notices[i], 4, y, false);
            y += rowH;
        }
        Font.setupColor(oldColor);
    }
}


void GalaxyEngine::openMainMenu()
{
    if( mpComputerWrist ) return;

    if( !gMenuController.empty() )  return;

    gMusicPlayer.stop();

#if defined (SINGLEPLAYER)
const bool singlePlayer = true;
#else
const bool singlePlayer = false;
#endif


    gEventManager.add( new OpenMenuEvent(
                           new MainMenu(mOpenedGamePlay,
                                        Style::GALAXY, singlePlayer, "Galaxy") ) );

    gEffectController.setupEffect( new CColorMerge(16) );
}



bool GalaxyEngine::loadResources( const Uint8 flags )
{
    gLogging << "Loading Galaxy Engine...<br>";

    gTimer.setLPS(DEFAULT_LPS_GALAXY);

    mEngineLoader.setStyle(PROGRESS_STYLE_BAR);

    struct GalaxyDataLoad : public Action
    {
        const Uint8 mFlags;
        CResourceLoaderBackground &mLoader;

        GalaxyDataLoad(const Uint8 flags, CResourceLoaderBackground &loader) :
            mFlags(flags),
            mLoader(loader) {}

        int handleExeFile()
        {
            CExeFile &ExeFile = gKeenFiles.exeFile;
            int version = ExeFile.getEXEVersion();
            unsigned char *p_exedata = ExeFile.getRawData();
            const auto pexedatasize = ExeFile.getRawDataSize();
            const int Episode = ExeFile.getEpisode();

            mLoader.setPermilage(10);

            // Patch the EXE-File-Data directly in the memory.
            CPatcher Patcher(ExeFile, gBehaviorEngine.mPatchFname);
            Patcher.process();

            mLoader.setPermilage(50);

            if( (mFlags & LOADGFX) == LOADGFX )
            {
                // Decode the entire graphics for the game (Only EGAGRAPH.CK?)
                gLogging.ftextOut("Loading graphics...\n<br>");
                CEGAGraphicsGalaxy graphics;
                if( !graphics.loadData() )
                {
                    gLogging.ftextOut("Failed to load graphics data! Quitting...\n<br>");
                    gEventManager.add( new GMQuit() );
                    return 0;
                }

                mLoader.setPermilage(400);
                gLogging.ftextOut("Done Loading graphics...\n<br>");
            }

            if( (mFlags & LOADSTR) == LOADSTR )
            {
                // load the strings.
                gLogging.ftextOut("Loading game text...\n<br>");
                CMessages Messages(p_exedata, pexedatasize, Episode, ExeFile.isDemo(), version);
                Messages.extractGlobalStringsUsingExe();
                Messages.extractGlobalStringsUsingLua();
                mLoader.setPermilage(450);
                gLogging.ftextOut("Done game text...\n<br>");
            }


            if( (mFlags & LOADSND) == LOADSND )
            {
                gLogging.ftextOut("Loading sound effects... <br>");

                // Load the sound data
                setupAudio();
                gAudio.setLoadAudioResourcesFcn(setupAudio);

                mLoader.setPermilage(900);
                gLogging.ftextOut("Done loading sound effects.<br>");
            }

            gLogging.ftextOut("Loading game constants...<br>");

            gBehaviorEngine.getPhysicsSettings().loadGameConstants(Episode, p_exedata);

            gLogging.ftextOut("Looking for patches...<br>");

            // If there are patches left that must be applied later, do it here!
            Patcher.postProcess();

            gLogging.ftextOut("Done loading the resources...<br>");

            mLoader.setPermilage(1000);

            //dumpActionFormatToFile("keen5.act", 425);

            gEventManager.add(new FinishedLoadingResources());

            return 1;
        }

        int handleLuaFile()
        {
            mLoader.setPermilage(50);

            const int episode = gBehaviorEngine.getEpisode();

            if( (mFlags & LOADGFX) == LOADGFX )
            {
                // Decode the entire graphics for the game (Only EGAGRAPH.CK?)
                CEGAGraphicsGalaxy graphics;
                if( !graphics.loadData() )
                {
                    gLogging << "Failed to load graphics data! Quitting...";
                    gEventManager.add( new GMQuit() );
                    return 0;
                }

                mLoader.setPermilage(400);
            }

            if( (mFlags & LOADSTR) == LOADSTR )
            {
                // load the strings.
                CMessages Messages(nullptr, 0, episode, false, 0);
                Messages.extractGlobalStringsUsingLua();
            }


            if( (mFlags & LOADSND) == LOADSND )
            {
                gLogging.ftextOut("Loading audio... <br>");

                // Load the sound data
                setupAudio();
                gAudio.setLoadAudioResourcesFcn(setupAudio);

                mLoader.setPermilage(900);
                gLogging.ftextOut("Done loading audio.<br>");
            }

            gLogging.ftextOut("Loading game constants...<br>");

            gBehaviorEngine.getPhysicsSettings().loadGameConstants(episode, nullptr);

            gLogging.ftextOut("Done loading the resources...<br>");

            mLoader.setPermilage(1000);

            gEventManager.add(new FinishedLoadingResources());

            return 1;
        }

        int handle()
        {
            int ok = 0;

            if(gKeenFiles.exeFile.isLuaScript())
            {
                ok = handleLuaFile();
            }
            else
            {
                ok = handleExeFile();
            }

            if(ok)
            {
                const auto scriptPath =
                        JoinPaths(gKeenFiles.gameDir, "gameConsts.lua");
                gBehaviorEngine.
                        getPhysicsSettings().
                            loadGameConstantsFromLua(scriptPath);
            }

            return ok;
        }
    };

    mEngineLoader.RunLoadActionBackground(new GalaxyDataLoad(flags, mEngineLoader));
    mEngineLoader.start();

    return true;
}


void GalaxyEngine::switchToPassive()
{
    // set the appropiate  Episode and GamePath for save games
    CSaveGameController &savedgames = gSaveGameController;
    savedgames.setGameDirectory(mDataPath);
    savedgames.setEpisode(mEp);

    mpScene.reset( new galaxy::CPassiveGalaxy() );
    //mpGameMode->init();

    gMusicPlayer.stop();

    mOpenedGamePlay = false;
}

void GalaxyEngine::switchToGameplay(const int startLevel,
                                    const std::vector<int> &spriteVars)
{
    mpScene.reset( new CPlayGameGalaxy(startLevel, spriteVars) );
    NetTest_ClearLobby();   // Paso K4-44g: server: a new game number (clients follow us into it)
    //mpGameMode->init();
    mOpenedGamePlay = true;
    gBehaviorEngine.setPause(false);
    gEventManager.add( new CloseAllMenusEvent() );
}


void GalaxyEngine::pumpEvent(const std::shared_ptr<CEvent> &evPtr)
{
    KeenEngine::pumpEvent(evPtr);

    const auto style = Style::GALAXY;

    if( std::dynamic_pointer_cast<const SetNativeResolutionEv>(evPtr) )
    {
        const GsRect<Uint16> gameRect = fairResolution(gVideoDriver.getVidConfig().mGameRect);   // Paso RES1
        gVideoDriver.setNativeResolution(gameRect, 2);
    }
    else if( std::dynamic_pointer_cast<const FinishedLoadingResources>(evPtr) )
    {
        NetTest_ListLevels();  // Paso K4-2c: test - writes the Keen 4 levels in the log
        gNetGameReady = true;  // Paso K4-4: now the network may check ID cards
        const auto argLevel = gArgs.getValue("level");

        // Level as parameter given?
        if(!argLevel.empty())
        {
            const int startLevel = atoi(argLevel.c_str());

            // There always is at least one sprite variant, the original one!
            if(mSpriteVars.empty())
            {
                mSpriteVars.push_back(0);
            }

            switchToGameplay(startLevel, mSpriteVars);
            gEventManager.add(new StartNewGameEvent(EASY, startLevel));
        }
        else
        {
            switchToPassive();
        }
        //gSaveGameController.convertAllOldFormats();
        K4_StartCfgGame(mSpriteVars);   // Paso K4-69a: dedicated server: start the game from server.cfg by itself
    }
    else if( std::dynamic_pointer_cast<const EventEndGamePlay>(evPtr) )
    {
        if( dynamic_cast<CPlayGameGalaxy*>(mpScene.get()) )
        {
            switchToPassive();
        }
        else
        {
            assert(0);
        }
    }
    else if( const auto pNewGame =
             std::dynamic_pointer_cast<const NewGamePlayersEvent>(evPtr) )
    {
        int numPlayerVars = pNewGame->mSelection;
        // Paso K4-79a: like Keen 1: never fewer Keens than connected players (nobody is left out)
        const int needed = NetTest_GetNeededPlayers();
        if (needed > numPlayerVars)
        {
            numPlayerVars = needed;
            NetTest_Notice("Players raised to " + std::to_string(numPlayerVars) +
                           " so nobody is left out");
        }
        gBehaviorEngine.setNumPlayers(numPlayerVars);
        if (NetTest_GetClientStatus() == 0)   // Paso K4-49e: a client keeps the server's mode
            DEATHMATCH = gMenuDeathmatch;   // Paso K4-48a: CO-OP or DEATHMATCH, as chosen in the menu
        

        // Ensure the Sprite variations are correctly setup
        if(numPlayerVars > 1 || gMenuDeathmatch)   // Paso K4-79a: Deathmatch alone (practice) has its settings menu too
        {
            mSpriteVars.clear();
            for(int i=0 ; i<numPlayerVars ; i++ )
            {
                mSpriteVars.push_back(i);
            }

            // Paso K4-48d3b: Deathmatch: the same settings menu as Keen 1 (KILLS, MINUTES, SHIELD...)
            if (gMenuDeathmatch)
            {
                gDMLevel = K4_ValidDMLevel();   // Paso K4-50b: Keen 1's "17" may not be in the Keen 4 list
                gEventManager.add( new OpenMenuEvent(
                                       new CDeathmatchSettings(Style::GALAXY)) );
            }
            else
                gEventManager.add( new OpenMenuEvent(
                                       new CDifficultySelection(
                                           Style::GALAXY)) );
        }
        else
        {
            gEventManager.add( new OpenMenuEvent(
                                   new CPlayerSpriteVarSelection(Style::GALAXY)) );
        }
        return;
    }
    else if( const auto pStart =
             std::dynamic_pointer_cast<const SelectPlayerSpriteVarEvent>(evPtr) )
    {
        mSpriteVars.assign(1, pStart->mSpecialIdx);
        gEventManager.add( new OpenMenuEvent(
                               new CDifficultySelection(Style::GALAXY)) );
        return;
    }
    // Control Menu Events
    else if( const auto ctrlMenu =
             std::dynamic_pointer_cast<const OpenControlMenuEvent>(evPtr) )
    {
        const int players = ctrlMenu->mSelection;
        gEventManager.add( new OpenMenuEvent(
                                new CControlsettings(players, style) ) );
    }
    else if( const auto pPlayGame =
             std::dynamic_pointer_cast<const GMSwitchToPlayGameMode>(evPtr) )
    {
        const GMSwitchToPlayGameMode &playGame = const_cast<GMSwitchToPlayGameMode&>(*pPlayGame);
        int startLevel = playGame.m_startlevel;
        // Paso K4-48a: host: take the mode chosen in the menu (CO-OP or DEATHMATCH)
        if (NetTest_GetClientStatus() == 0)
            DEATHMATCH = gMenuDeathmatch;
        // Paso K4-48a: Deathmatch starts inside a level, never on the world map
        // (for now always Border Village; the Keen 4 map menu comes later)
        if (DEATHMATCH && NetTest_GetClientStatus() == 0 && startLevel <= 0)
            startLevel = K4_ValidDMLevel();   // Paso K4-50b: the map chosen in the menu
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Keen 4 start: DM=" + std::to_string(DEATHMATCH) +
                         " level=" + std::to_string(startLevel) + "\n");
        switchToGameplay(startLevel, mSpriteVars);
    }
    else if( std::dynamic_pointer_cast<const LoadGameEvent>(evPtr) ) // If GamePlayMode is not running but loading is requested...
    {
        // A saved game is never Deathmatch (the switch is on when the program starts)
        DEATHMATCH = false;

        // Ensure the Sprite variations are correctly setup
        mSpriteVars.clear();
        for(int i=0 ; i<gBehaviorEngine.numPlayers() ; i++ )
        {
            mSpriteVars.push_back(i);
        }

        std::unique_ptr<CPlayGameGalaxy> pgGalaxy(new CPlayGameGalaxy(0, mSpriteVars));
        pgGalaxy->init();
        pgGalaxy->loadGame();
        mpScene = std::move(pgGalaxy);
        mOpenedGamePlay = true;
        gBehaviorEngine.setPause(false);
        gEventManager.add( new CloseAllMenusEvent() );
        gInput.flushAll();
    }
    else if( std::dynamic_pointer_cast<const OpenMainMenuEvent>(evPtr) )
    {
        openMainMenu();
    }
    else if( std::dynamic_pointer_cast<const CloseComputerWrist>(evPtr) )
    {
        mpComputerWrist = nullptr;
        gEventManager.add(new EventReloadMusic);
    }

    else if( const auto ocw =
             std::dynamic_pointer_cast<const OpenComputerWrist>(evPtr) )
    {
        gInput.flushAll();
        mpComputerWrist.reset(new ComputerWrist(ocw->mGrayMode,
                                                ocw->mShowPageNo,
                                                ocw->mNoMainMenu,
                                                ocw->mSection));
        mpComputerWrist->playSong(ocw->mPlaySong);
    }

}


}
