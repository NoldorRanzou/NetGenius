#include <base/GsLogging.h>
#include <base/GsTimer.h>
#include <base/GsApp.h>
#include <base/interface/StringUtils.h>
#include <base/CInput.h>
#include <base/audio/Audio.h>

#include <widgets/GsMenuController.h>
#include <base/GsArguments.h>
#include <base/video/CVideoDriver.h>

#include "engine/core/CResourceLoader.h"
#include "engine/core/CBehaviorEngine.h"
#include "engine/core/menu/MainMenu.h"
#include "engine/core/menu/SelectionMenu.h"
#include "engine/core/menu/ControlSettings.h"
#include "engine/core/menu/CHelpMenu.h"
#include "fileio/CPatcher.h"
#include "fileio/CSaveGameController.h"
#include "engine/core/CMessages.h"
#include "VorticonEngine.h"

#include "CHelp.h"
#include "CStory.h"
#include "COrderingInfo.h"
#include "CAbout.h"
#include "CCredits.h"
#include "CPreviews.h"

#include "CPassiveVort.h"
#include "CAudioVorticon.h"

#include "playgame/CPlayGameVorticon.h"

#include <fileio/KeenFiles.h>
#include "engine/CGameLauncher.h"  // Paso 91: to go back to the game selector

#include <algorithm>
#include <base/audio/Audio.h>   // Paso K4-48f8: gAudio.stopAllSounds()

bool NetTest_GetGameInfo(int& deathmatch, int& fragLimit, int& timeLimit, int& players);
int NetTest_GetClientStatus();
std::string NetTest_GetRoomCode();   // Paso SALA8: lives in NetTest.cpp ("" = no room)
Uint32 NetTest_GetServerSilence();   // Paso K4-68f: lives in NetTest.cpp
void NetTest_Reconnect();
void NetTest_StopClient();
std::string NetTest_GetServerIp();
int NetTest_GetServerStartResult();
bool NetTest_IsDedicated();  // Paso 116s: lives in NetTest.cpp
bool NetTest_TakeMatchEnded();     // Paso K4-40c: lives in NetTest.cpp
bool NetTest_IsMatchOver();        // Paso K4-40e: lives in NetTest.cpp
void NetTest_SendBackToLobby();    // Paso K4-40c: lives in NetTest.cpp
bool NetTest_TakeHostToLobby();    // Paso K4-40c: lives in NetTest.cpp
void NetTest_ClearLobby();         // Paso K4-40c2: lives in NetTest.cpp
int NetTest_GetGameId();           // Paso K4-44j: lives in NetTest.cpp
int NetTest_GetNeededPlayers();                  // Paso 230: lives in NetTest.cpp
void NetTest_Notice(const std::string& text);    // Paso 230: lives in NetTest.cpp
void NetTest_MarkInGame();   // Paso K4-35d: lives in NetTest.cpp
extern std::string gNetNotice;
extern Uint32 gNetNoticeUntil;
extern bool gNetBlockInput;
extern bool DEATHMATCH;  // Lives in CPlayGameLevel.cpp: current game mode
extern int FRAG_LIMIT;
extern int gTimeLimitMin;
extern bool gMonsters;  // Paso 126: lives in CVorticonMapLoader.cpp
extern int gItemRespawnMs;  // Paso 132: lives in CPlayerItems.cpp
extern int gDMLives;  // Paso 139: lives in CPlayGameLevel.cpp
extern bool gTeams;  // Paso 141: lives in CPlayGameLevel.cpp
static bool gResourcesReady = false;  // True once the game finished loading
static Uint32 gReadySince = 0;  // When loading finished (for the join delay)
static bool gNetEngineRestarted = false;  // Paso K4-28o: Keen 1 was opened (again) from the game selector
std::string NetTest_GetRejectReason();  // Step 93b: lives in NetTest.cpp
bool NetTest_IsMyVersionOld();          // Paso UPD4: lives in NetTest.cpp
bool Update_IsEnabled();                // Paso UPD4: lives in updatecheck.cpp
void Update_SetToJoin();                // Paso UPD4: lives in updatecheck.cpp
static std::string gRejectText;         // Step 93b: why the server rejected us (for the screen)
static Uint32 gRejectUntil = 0;         // Step 93b: show it until this time
extern bool gNetGameReady;  // Step 94: lives in NetTest.cpp
std::vector<int> NetTest_ListLevels();  // Step 95: lives in NetTest.cpp
int NetTest_GetGameDifficulty();  // Step 98: lives in NetTest.cpp
int NetTest_GetServerGameChanges();  // Paso 91: lives in NetTest.cpp
int NetTest_GetServerGameEpisode();  // Paso 91d: lives in NetTest.cpp
bool NetTest_GetCfgStart(int& level, int& fragLimit, int& timeLimit, int& players);  // Paso 115d
void NetTest_GetCfgDMOptions(bool& monsters, bool& suicide, int& itemsMs, int& ammo,
                             int& shieldSec, int& lives, bool& teams);  // Paso 115e
bool NetTest_GetCfgCoop(int& players);  // Paso 116a: lives in NetTest.cpp
bool NetTest_TakeModeChange();          // Paso K4-74b: true once: time to start the other mode; lives in NetTest.cpp
extern int gCycleNextLevel;             // Paso K4-74b: lives in CPlayGameLevel.cpp
extern bool gCoopRestart;               // Paso K4-74b: lives in NetTest.cpp
bool NetTest_IsDownloading();           // Paso 405b: lives in NetTest.cpp
std::string NetTest_GetDownloadText();  // Paso 405b: lives in NetTest.cpp
bool NetTest_GetChatLine(int i, std::string& text, Uint32& ageMs);   // Paso K4-53a: lives in NetTest.cpp

#include <cstdio>

namespace vorticon
{


bool setupAudio()
{
    CAudioVorticon *audio = new CAudioVorticon;

    gMusicPlayer.setIMFLoadTrackCallback(imfMusicTrackloader);

    if(audio->loadSoundData(0))
    {
        gAudio.setupSoundData(audio->sndSlotMap, audio);
        return true;
    }

    return false;
}

VorticonEngine::VorticonEngine(const bool openedGamePlay,
               const int ep,
               const std::string &dataPath) :
KeenEngine(openedGamePlay, ep, dataPath),
mEp(ep)
{
    gResourcesReady = false;      // Paso K4-28o: a fresh Keen 1 must load before drawing or joining
    gNetGameReady = false;        // Paso K4-28o: new ID card only when loaded
    gNetEngineRestarted = true;   // Paso K4-28o: join the server's game again
}

void VorticonEngine::onResolutionChanged()   // Paso RES1
{
    if( auto *playgame = dynamic_cast<CPlayGameVorticon*>(mpScene.get()))
        playgame->redrawMap();
    else if( auto *passive = dynamic_cast<vorticon::CPassiveVort*>(mpScene.get()))
        passive->redrawMap();
}

void VorticonEngine::ponder(const float deltaT)
{
    watchResolution();   // Paso RES1

        // Paso 116s: dedicated server: nobody uses the menu there -> close any menu that opens by itself
    {
        if (NetTest_IsDedicated() && gMenuController.active())
            gMenuController.clearMenuStack();
    }
    
    // Paso K4-40e: while the final scores show, nobody can open the menu (server or client)
    if (NetTest_IsMatchOver() && gMenuController.active())
        gMenuController.clearMenuStack();

    // Paso K4-40c: host who plays: the final scores ended -> back to the main menu, the players wait for us
    if (NetTest_TakeMatchEnded() && NetTest_GetServerStartResult() == 1 && !NetTest_IsDedicated())
    {
        NetTest_SendBackToLobby();
        gMenuController.clearMenuStack();
        gAudio.stopAllSounds();   // Paso K4-48f8: no sounds left over from the level
        mOpenedGamePlay = false;
        gEventManager.add( new GMSwitchToPassiveMode() );
        openMainMenu();
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Match over: host back to the menu\n");
    }

    // Paso K4-74b: dedicated server: change between Deathmatch and CO-OP (vote or MODE command)
    {
        static Uint32 sStartModeAt = 0;   // when the new mode starts (0 = no change)
        if (sStartModeAt == 0 && mOpenedGamePlay && !NetTest_IsMatchOver() && NetTest_TakeModeChange())
        {
            NetTest_SendBackToLobby();    // the clients leave the level and wait for the new game
            gCycleNextLevel = -1;         // forget any map change or restart of the old mode
            gCoopRestart = false;
            gMenuController.clearMenuStack();
            gAudio.stopAllSounds();
            gMusicPlayer.stop();
            mOpenedGamePlay = false;
            gEventManager.add( new GMSwitchToPassiveMode() );
            sStartModeAt = SDL_GetTicks() + 1500;
        }
        else if (sStartModeAt != 0 && SDL_GetTicks() >= sStartModeAt)
        {
            sStartModeAt = 0;
            switchToPassiveMode();        // starts the game by itself, like when the server opens
        }
    }

        // Paso 116j: dedicated CO-OP: back at the title screen (game over or the end) -> new campaign in 5 seconds
    {
        static Uint32 sTitleSince = 0;
        int coopPlayers = 0;
        const bool atTitle = dynamic_cast<vorticon::CPassiveVort*>(mpScene.get()) != nullptr;
        if (gResourcesReady && atTitle && NetTest_GetCfgCoop(coopPlayers))
        {
            if (sTitleSince == 0)
                sTitleSince = SDL_GetTicks();
            else if (SDL_GetTicks() - sTitleSince > 5000)
            {
                sTitleSince = 0;
                gMenuController.clearMenuStack();  // Close any menu that opened by itself
                gMenuDeathmatch = false;
                gBehaviorEngine.setNumPlayers(coopPlayers);
                gEventManager.add( new StartNewGameEvent(NORMAL) );
                NetTest_Notice("NEW CAMPAIGN");
                gLogging.textOut(FONTCOLORS::GREEN, "[NET] Dedicated: new CO-OP campaign\n");
            }
        }
        else
            sTitleSince = 0;
    }

    // Client: when the server's settings arrive, join its game automatically
    static bool autoJoined = false;
    static Uint32 lostSince = 0;
    static int lostStage = 0;  // 0 = ok, 1 = lost, 2 = reconnecting, 3 = left game, 4 = done
    static int joinedDm = -1, joinedFrags = 0, joinedMins = 0, joinedPlayers = 0;  // Settings we joined with
    static int sJoinedGameId = -1;  // Paso K4-44j: the number of the game we joined
    int dm, frags, mins, players;
        if (gNetEngineRestarted)   // Paso K4-28o: a fresh Keen 1: forget we joined before
    {
        gNetEngineRestarted = false;
        autoJoined = false;
        lostSince = 0;
        lostStage = 0;
    }
    
    // Client waiting to join: keep the menu hidden
    const bool isWaitingClient = !autoJoined && !mOpenedGamePlay &&
        NetTest_GetGameInfo(dm, frags, mins, players);
    if (isWaitingClient)
        gMenuController.hide(true);
    // Paso K4-53b: connected, but the host is still in its menu: ESC opens the menu and we stay connected
    static bool sWaitMenu = false;      // true = the menu was opened with ESC during the wait
    static Uint32 sWaitMenuAt = 0;      // when it was opened
    const bool inLobby = !autoJoined && !mOpenedGamePlay &&
        NetTest_GetClientStatus() == 2 && !isWaitingClient;
    if (!inLobby)
        sWaitMenu = false;
    else if (sWaitMenu && gMenuController.empty() && SDL_GetTicks() - sWaitMenuAt > 500)
        sWaitMenu = false;              // the player closed the menu: waiting again
    if (inLobby && !mpInfoScene)
        gMenuController.hide(!sWaitMenu);
    // Client waiting or connecting: ESC cancels and shows the normal menu
    const int waitStatus = NetTest_GetClientStatus();
    // Client connecting, or connected and about to join: ignore every key and close any menu
    const bool isJoiningClient = !autoJoined && !mOpenedGamePlay &&
        (waitStatus == 1 || (waitStatus == 2 && isWaitingClient));
         gNetBlockInput = isJoiningClient;  // Tell the network: send no keys while joining
    if (isJoiningClient)
    {
        gInput.flushAll();            // Throw away any key pressed right now
        gMenuController.hide(true);   // No menu while connecting
        if (mpInfoScene)              // Paso K4-53b: an info screen closes too
        {
            mpInfoScene->teardown();
            mpInfoScene = nullptr;
            gMenuController.lock(false);
        }
        if (!gMenuController.empty())
            gMenuController.clearMenuStack();  // A menu opened by itself: close it
    }
    // Paso K4-53b: ESC during the wait: open the menu, still connected
    if (inLobby && !sWaitMenu && !mpInfoScene)
    {
        if (gInput.getPressedKey(KQUIT))
        {
            sWaitMenu = true;
            sWaitMenuAt = SDL_GetTicks();
            gMenuController.clearMenuStack();
            gMenuController.hide(false);
            openMainMenu();
            gInput.flushAll();          // this ESC must not close the menu again
        }
        else if (!gMenuController.empty())
            gInput.flushAll();          // a hidden menu must not receive keys
    }
    if (!autoJoined && gResourcesReady && SDL_GetTicks() - gReadySince > 3000 &&
    !NetTest_IsDownloading() &&  // Paso 405b: wait until the downloads end
    !mOpenedGamePlay &&
    NetTest_GetGameInfo(dm, frags, mins, players))
{
    autoJoined = true;
    joinedDm = dm;  joinedFrags = frags;  joinedMins = mins;  joinedPlayers = players;
    sJoinedGameId = NetTest_GetGameId();  // Paso K4-44j
    lostStage = 0;  // Fresh game: watch the connection again
    gMenuController.hide(false);  // Show menus again (for ESC in the game)
    FRAG_LIMIT    = frags;
    gTimeLimitMin = mins;
    gMonsters     = (dm & 2) != 0;  // Paso 126: monsters ON/OFF from the server
    gItemRespawnMs = (dm & 8) ? 0 : (dm & 4) ? 10000 : 20000;  // Paso 132: item respawn from the server
    { const int livesTable[4] = {0, 1, 3, 5}; gDMLives = (dm & 128) ? 9 : livesTable[(dm >> 4) & 3]; }  // Paso 139 + 116u: lives from the server
    gTeams = (dm & 64) != 0;  // Paso 141: team Deathmatch from the server
    gBehaviorEngine.setNumPlayers(players);
    {   // Step 98: join with the host's difficulty (NORMAL if unknown)
        const int diff = NetTest_GetGameDifficulty();
        const Difficulty d = (diff >= EASY && diff <= ELITE) ? (Difficulty)diff : NORMAL;
        gEventManager.add( new StartNewGameEvent(d, -1, dm != 0) );
    }
    gLogging.textOut(FONTCOLORS::GREEN, "[NET] Joining the server's game automatically\n");
}

    // Client: the server started a different game -> leave and join the new one
    if (autoJoined && mOpenedGamePlay &&
        NetTest_GetGameInfo(dm, frags, mins, players) &&
        (dm != joinedDm || frags != joinedFrags || mins != joinedMins || players != joinedPlayers ||
         NetTest_GetGameId() != sJoinedGameId))  // Paso K4-44j: same settings, but a NEW game
    {
        autoJoined = false;  // The join code above will run again
        mOpenedGamePlay = false;  // No game open anymore: allows joining again
        gEventManager.add( new GMSwitchToPassiveMode() );
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Server changed the game: joining again\n");
    }
    
    // Paso 91: Client: the server switched to another game (for example keen1 -> keen1dm)
    // -> reconnect and go back to the game selector, which opens the new game by itself
    static int knownGameChanges = -1;
    if (!gResourcesReady)
        knownGameChanges = -1;  // Still loading: take note when ready
    else if (knownGameChanges < 0)
        knownGameChanges = NetTest_GetServerGameChanges();  // Game ready: remember how it is now
    else if (NetTest_GetServerGameChanges() != knownGameChanges && NetTest_GetClientStatus() != 0)
    {
        knownGameChanges = -1;
        autoJoined = false;       // Join again in the new game
        lostStage = 0;
        gResourcesReady = false;  // The new game must load first
        gNetGameReady = false;    // New ID card only when the new game is loaded
        gMenuController.clearMenuStack();
        gMenuController.hide(false);
        NetTest_Reconnect();      // Fresh connection for the new game
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Server changed to another game: back to the game selector\n");
        gEventManager.add( new GMSwitchToGameLauncher() );
        return;
    }

    // Paso K4-40c: Client: the host went back to its menu after the final scores -> leave the level and wait
    if (NetTest_TakeHostToLobby() && autoJoined && mOpenedGamePlay)
    {
        autoJoined = false;       // Join again when the host starts
        mOpenedGamePlay = false;
        gMenuController.clearMenuStack();
        gAudio.stopAllSounds();   // Paso K4-48f8: no sounds left over from the level
        gEventManager.add( new GMSwitchToPassiveMode() );
    }

    // Paso 91d: Client: the host went back to its game selector -> leave the level and wait for it
    if (autoJoined && mOpenedGamePlay && NetTest_GetClientStatus() == 2 &&
        NetTest_GetServerGameEpisode() == 0)
    {
        autoJoined = false;       // Join again when the host starts
        mOpenedGamePlay = false;
        gEventManager.add( new GMSwitchToPassiveMode() );
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Host went to the game selector: waiting\n");
    }

    // Client: server gone -> try to reconnect once; if it fails, open the menu
    const int netStatus = NetTest_GetClientStatus();
    // Paso K4-54b: we chose "Disconnect": leave the level and go to the main menu
    if (autoJoined && netStatus == 0)
    {
        const bool wasPlaying = mOpenedGamePlay;
        autoJoined = false;
        gMenuController.hide(false);
        if (wasPlaying)
        {
            mOpenedGamePlay = false;
            gBehaviorEngine.setPause(false);
            gAudio.stopAllSounds();
            gEventManager.add( new GMSwitchToPassiveMode() );
            lostStage = 3;  // The code below opens the main menu in half a second
            lostSince = SDL_GetTicks();
        }
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Keen 1: disconnected by the player\n");
    }
    // Paso 136: the server kicked us for high ping -> hang up and go to the menu
    if (netStatus == 6)
    {
        NetTest_StopClient();  // Close the connection: no automatic reconnect
        gNetNotice = "PING TOO HIGH";
        gNetNoticeUntil = SDL_GetTicks() + 8000;  // Show it for 8 seconds
        autoJoined = false;
        mOpenedGamePlay = false;
        gMenuController.hide(false);
        gEventManager.add( new GMSwitchToPassiveMode() );
        lostStage = 3;  // The code below opens the main menu in half a second
        lostSince = SDL_GetTicks();
        gLogging.textOut(FONTCOLORS::RED, "[NET] Left the game: ping too high\n");
    }

    // Paso UPD4: the server has a newer NetGenius -> go to the game list, which updates and joins again
    if (netStatus == 7 && NetTest_IsMyVersionOld() && Update_IsEnabled())
    {
        NetTest_StopClient();
        autoJoined = false;
        mOpenedGamePlay = false;
        lostStage = 0;
        gResourcesReady = false;
        gNetGameReady = false;
        gMenuController.clearMenuStack();
        gMenuController.hide(false);
        Update_SetToJoin();
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] The server is newer: looking for an update\n");
        gEventManager.add( new GMSwitchToGameLauncher() );
        return;
    }

    // Step 93b: the server rejected us (different game files) -> hang up and go to the menu
    if (netStatus == 7)
    {
        gRejectText = NetTest_GetRejectReason();  // Read it before hanging up
        gRejectUntil = SDL_GetTicks() + 10000;    // Show it for 10 seconds
        NetTest_StopClient();  // Close the connection: no automatic reconnect
        autoJoined = false;
        mOpenedGamePlay = false;
        gMenuController.hide(false);
        gEventManager.add( new GMSwitchToPassiveMode() );
        lostStage = 3;  // The code below opens the main menu in half a second
        lostSince = SDL_GetTicks();
        gLogging.textOut(FONTCOLORS::RED, "[NET] Left: rejected by server\n");
    }
    if (lostStage == 0 && netStatus == 4)
    {
        lostStage = 1;
        lostSince = SDL_GetTicks();
    }
    else if (lostStage == 1 && SDL_GetTicks() - lostSince > 1000)
    {
        lostStage = 2;
        lostSince = SDL_GetTicks();
        NetTest_Reconnect();  // Call the server again
    }
    else if (lostStage == 2 && netStatus == 2)
    {
        lostStage = 0;  // Back online: keep playing
    }
    else if (lostStage == 2 && SDL_GetTicks() - lostSince > 4000)
    {
        lostStage = 5;  // Paso 117e: no answer: leave the game, but keep calling the server
        autoJoined = false;       // If the server comes back, join again
        mOpenedGamePlay = false;
        lostSince = SDL_GetTicks();
        gMenuController.hide(false);
        gEventManager.add( new GMSwitchToPassiveMode() );
    }
      else if (lostStage == 5)  // Paso 117e/f: out of the game: call the server every 5 seconds, for 2 minutes
    {
        static Uint32 sLastTry = 0;
        // Paso 117f: ESC read straight from the keyboard (while connecting, the normal keys are blocked)
        const bool escNow = SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_ESCAPE] != 0 ||
                                gInput.getRawPadCommand(0, IC_BACK);   // Paso PAD1
        if (netStatus == 2)
            lostStage = 0;  // The server is back: the join code above enters its game by itself
        else if (escNow || SDL_GetTicks() - lostSince > 120000)
        {
            NetTest_StopClient();         // Paso 117f: hang up for good: now it is a normal local game
            gMenuController.hide(false);  // Menus allowed again
            lostStage = 3;                // The code below opens the main menu
            lostSince = SDL_GetTicks();
            gLogging.textOut(FONTCOLORS::RED, "[NET] Stopped calling the server\n");
        }
        else if (SDL_GetTicks() - sLastTry > 5000)
        {
            sLastTry = SDL_GetTicks();
            NetTest_Reconnect();
        }
    }
    else if (lostStage == 3 && SDL_GetTicks() - lostSince > 500)
    {
        lostStage = 4;
        openMainMenu();
    }
    
    // Paso K4-35d: an open menu or info screen pauses our game, but we are still in it
    if (mOpenedGamePlay && (!gMenuController.empty() || mpInfoScene))
        NetTest_MarkInGame();

    if( mpInfoScene )
    {
        mpInfoScene->ponder();
        if( mpInfoScene->destroyed() )
        {
            mpInfoScene->teardown();
            mpInfoScene = nullptr;
            gInput.flushAll();
            gMenuController.lock(false);
            gMenuController.hide(false);
        }
    }
    else
    {
        KeenEngine::ponder(deltaT);
    }
}

void VorticonEngine::render()
{
    if(mpInfoScene)
    {
        mpInfoScene->render();
    }
    else
    {
        KeenEngine::render();
    }

    // Client: show the connection status on screen
    const char* statusText = nullptr;
    const std::string connectingText = "CONNECTING TO " + NetTest_GetServerIp() + "...";
    const std::string lostText = "CONNECTION TO " + NetTest_GetServerIp() + " LOST";
    const std::string downloadText = NetTest_IsDownloading() ? NetTest_GetDownloadText() : "";  // Paso 405b
    switch (NetTest_GetClientStatus())
    {
        case 1: statusText = connectingText.c_str(); break;
        case 2:
            if (!mOpenedGamePlay)
            {
                int a, b, c, d;
                statusText = NetTest_GetGameInfo(a, b, c, d)
                    ? "CONNECTED! JOINING..."
                    : "WAITING FOR HOST TO START";
                    if (!downloadText.empty())
                    statusText = downloadText.c_str();  // Paso 405b: downloading: show the progress
            }
            break;
        case 3: statusText = "CANNOT CONNECT TO SERVER"; break;
        case 4: statusText = lostText.c_str(); break;
        case 5: statusText = "SERVER FULL"; break;
        default: break;
    }
    // Paso K4-68f: the connection failed in the middle of the game: say it at the bottom while we keep playing
    int statusY = 8;
    if (mOpenedGamePlay)
    {
        const int netStatus = NetTest_GetClientStatus();
        const Uint32 silence = NetTest_GetServerSilence();
        statusY = gVideoDriver.getBlitSurface()->h - 28;
        if (netStatus == 1 || netStatus == 4 || silence > 8000)
            statusText = "DISCONNECTED - RECONNECTING...";
        else if (silence > 2000)
            statusText = "CONNECTION PROBLEM...";
    }
    if (statusText && gResourcesReady)
    {
        auto &font = gGraphics.getFontLegacy(1);
        font.drawFont(gVideoDriver.getBlitSurface(), statusText, 8, statusY, true);
    }
        // Server: when the game can draw, say if the server started (only once)
    static bool serverNoticeShown = false;
    if (gResourcesReady && !serverNoticeShown && NetTest_GetServerStartResult() != 0)
    {
        serverNoticeShown = true;
        gNetNotice = (NetTest_GetServerStartResult() == 1)
            ? "SERVER SUCCESSFULLY INITIALIZED"
            : "SERVER FAILED TO INITIALIZE";
        if (!NetTest_GetRoomCode().empty())
            gNetNotice = "YOUR ROOM IS OPEN: " + NetTest_GetRoomCode();   // Paso SALA8
        gNetNoticeUntil = SDL_GetTicks() + 5000;  // Show it for 5 seconds
    }

    // Show "PLAYER X JOINED / LEFT" for a few seconds
    if (gResourcesReady && SDL_GetTicks() < gNetNoticeUntil)
    {
        auto &font = gGraphics.getFontLegacy(1);
        font.drawFont(gVideoDriver.getBlitSurface(), gNetNotice, 8, 40, true);
    }
    
    // Step 93b: the server rejected us: say why, on two lines
    if (gResourcesReady && SDL_GetTicks() < gRejectUntil)
    {
        auto &font = gGraphics.getFontLegacy(1);
        font.drawFont(gVideoDriver.getBlitSurface(), "REJECTED BY SERVER:", 8, 8, true);
        font.drawFont(gVideoDriver.getBlitSurface(), gRejectText, 8, 18, true);
    }

    // Paso K4-53a: the last 2 notices (JOINED, LEFT...) also show on the title screen and its menu
    else if (gResourcesReady && !mOpenedGamePlay)
    {
        std::vector<std::string> notices;
        for (int i = 0; i < 8; i++)
        {
            std::string text;
            Uint32 age = 0;
            if (NetTest_GetChatLine(i, text, age) && age < 6000)   // each one shows for 6 seconds
                notices.push_back(text);
        }
        auto &font = gGraphics.getFontLegacy(1);
        int y = 18;   // below the connection text
        for (size_t i = (notices.size() > 2) ? notices.size() - 2 : 0; i < notices.size(); i++)
        {
            font.drawFont(gVideoDriver.getBlitSurface(), notices[i], 8, y, true);
            y += 10;
        }
    }
}


void VorticonEngine::openMainMenu()
{
    if( !gMenuController.empty() )
        return;

    gMusicPlayer.pause();

    #if defined (SINGLEPLAYER)
    const bool singlePlayer = true;
    #else
    const bool singlePlayer = false;
    #endif

    gEventManager.add( new OpenMenuEvent(
                           new MainMenu(mOpenedGamePlay,
                                        Style::VORTICON,
                                        singlePlayer, "Vorticon") ) );
}


///
// This is used for loading all the resources of the game the use has chosen.
// It loads graphics, sound and text into the memory
///
bool VorticonEngine::loadResources( const Uint8 flags )
{
    gLogging.ftextOut("Loading Vorticon Engine...<br>");

    mEngineLoader.setStyle(PROGRESS_STYLE_BAR);


    struct VorticonDataLoad : public Action
    {
        const int mEp;
        const Uint8 mFlags;
        const std::string &mDataPath;
        CResourceLoaderBackground &mLoader;

        VorticonDataLoad(const int ep,
                         const Uint8 flags,
                         const std::string &datapath,
                         CResourceLoaderBackground &loader) :
            mEp(ep),
            mFlags(flags),
            mDataPath(datapath),
            mLoader(loader) {}

        int handle()
        {
            CExeFile &ExeFile = gKeenFiles.exeFile;
            int version = ExeFile.getEXEVersion();
            unsigned char *p_exedata = ExeFile.getRawData();
            const auto pexedatasize = ExeFile.getRawDataSize();
/*
            if( mEp == 1 && version == 134)
            {
                gLogging.ftextOut("This version of the game is not supported!<br>");
                return 0;
            }
*/
            // Patch the EXE-File-Data directly in the memory.
            CPatcher Patcher(ExeFile, gBehaviorEngine.mPatchFname);
            Patcher.process();

            mLoader.setPermilage(100);

            gTimer.setLPS(DEFAULT_LPS_VORTICON);

            gBehaviorEngine.readTeleporterTable(p_exedata);

            if( (mFlags & LOADGFX) == LOADGFX )
            {
                // Decode the entire graphics for the game (EGALATCH, EGASPRIT, etc.)
                // This will also read the Tile-Properties
                CEGAGraphicsVort graphics(mLoader);
                graphics.loadData(version, p_exedata);
                mLoader.setPermilage(400);
                mLoader.setStyle(PROGRESS_STYLE_BITMAP);
            }

            if( (mFlags & LOADSTR) == LOADSTR )
            {
                // load the strings.
                CMessages Messages(p_exedata, pexedatasize, mEp, false, version);
                Messages.extractGlobalStringsUsingExe();
                mLoader.setPermilage(500);
            }

            if( (mFlags & LOADSND) == LOADSND )
            {
                // Load the sound data
                setupAudio();
                gAudio.setLoadAudioResourcesFcn(setupAudio);
                mLoader.setPermilage(800);
            }

            gBehaviorEngine.getPhysicsSettings().loadGameConstants(mEp, p_exedata);
            mLoader.setPermilage(900);

            // If there are patches left that must be apllied later, do it here!
            Patcher.postProcess();

            mLoader.setPermilage(1000);

            gEventManager.add(new FinishedLoadingResources());
            return 1;
        }
    };

    mEngineLoader.RunLoadActionBackground(new VorticonDataLoad(mEp, flags, mDataPath, mEngineLoader));
    mEngineLoader.start();

    return true;
}

void VorticonEngine::switchToPassiveMode()
{
    gResourcesReady = true;  // Loading finished: the client may join now
    gReadySince = SDL_GetTicks();
    gNetGameReady = true;  // Step 94: now the ID card can be computed
    // Step 95: write the available levels in the log (test)
    {
        std::string list;
        for (int lv : NetTest_ListLevels())
            list += std::to_string(lv) + " ";
        gLogging.textOut(FONTCOLORS::GREEN, "[MAPS] Levels found: " + list + "\n");
    }
    // Now look if there are any old savegames that need to be converted
    gSaveGameController.setGameDirectory(mDataPath);
    gSaveGameController.setEpisode(mEp);

    mpScene.reset( new vorticon::CPassiveVort() );

    if(!setupNativeRes("Vorticon", 2))
        gLogging << "Error loading video settings for Vorticon engine while trying to switch passive." << CLogFile::endl;

    //mpGameMode->init();

    mOpenedGamePlay = false;
    gMusicPlayer.stop();

    std::string finaleStr = gArgs.getValue("finale");
    std::transform(finaleStr.begin(), finaleStr.end(), finaleStr.begin(), ::tolower);
    if(finaleStr == "on")
    {
        gEventManager.add( new StartNewGameEvent(EASY) );
    }

    const auto argLevel = gArgs.getValue("level");
    // Level as parameter given?
    if(!argLevel.empty())
    {
        const int startLevel = atoi(argLevel.c_str());
        gEventManager.add(new StartNewGameEvent(EASY, startLevel));
    }
    
    // Paso 115d: dedicated server: start the Deathmatch from server.cfg by itself
    {
        int level, frags, mins, players;
        if (NetTest_GetCfgStart(level, frags, mins, players))
        {
            const std::vector<int> have = NetTest_ListLevels();
            if (std::find(have.begin(), have.end(), level) == have.end())
                level = have.empty() ? 17 : have.front();  // Not in this game: use its first map
            gDMLevel      = level;
            FRAG_LIMIT    = frags;
            gTimeLimitMin = mins;
            // Paso 115e: the Deathmatch options from server.cfg (same values as the menu)
            {
                bool monsters, suicide, teams;
                int itemsMs, ammo, shieldSec, lives;
                NetTest_GetCfgDMOptions(monsters, suicide, itemsMs, ammo, shieldSec, lives, teams);
                gMonsters       = monsters;
                gSuicidePenalty = suicide;
                gItemRespawnMs  = itemsMs;
                gStartAmmo      = ammo;
                PROTECT_TIME_MS = (Uint32)shieldSec * 1000;  // Seconds -> milliseconds
                gDMLives        = lives;
                gTeams          = teams;
            }
            gBehaviorEngine.setNumPlayers(players);
            gEventManager.add( new StartNewGameEvent(NORMAL, -1, true) );  // Same as START in the menu
            gLogging.textOut(FONTCOLORS::GREEN, "[NET] Dedicated: starting Deathmatch on level "
                             + std::to_string(level) + "\n");
        }
    }
    
    // Paso 116a: dedicated server: start the CO-OP campaign from server.cfg by itself
    {
        int players;
        if (NetTest_GetCfgCoop(players))
        {
            gMenuDeathmatch = false;  // Same as choosing CO-OP in the menu
            gBehaviorEngine.setNumPlayers(players);
            gEventManager.add( new StartNewGameEvent(NORMAL) );  // CO-OP -> players -> NORMAL
            gLogging.textOut(FONTCOLORS::GREEN, "[NET] Dedicated: starting CO-OP campaign with "
                             + std::to_string(players) + " players\n");
        }
    }

}


void VorticonEngine::pumpEvent(const std::shared_ptr<CEvent> &evPtr)
{
    KeenEngine::pumpEvent(evPtr);

    if( std::dynamic_pointer_cast<const SetNativeResolutionEv>(evPtr) )
    {
        const auto &vidConfig = gVideoDriver.getVidConfig();
        const GsRect<Uint16> gameRect = fairResolution(vidConfig.mGameRect);   // Paso RES1

        gVideoDriver.setNativeResolution(gameRect, 2);
        onResolutionChanged();
    }
    else if( std::dynamic_pointer_cast<const FinishedLoadingResources>(evPtr) )
    {
        switchToPassiveMode();
        //gSaveGameController.convertAllOldFormats();
    }
    else if( const auto pNewGame = std::dynamic_pointer_cast<const NewGamePlayersEvent>(evPtr) )
    {
        // Paso 230: never fewer Keens than connected players (nobody is left out)
        int players = pNewGame->mSelection;
        const int needed = NetTest_GetNeededPlayers();
        if (needed > players)
        {
            players = needed;
            NetTest_Notice("Players raised to " + std::to_string(players) +
                           " so nobody is left out");
        }
        gBehaviorEngine.setNumPlayers(players);
        // After choosing players: Deathmatch settings or Co-op difficulty
        if(gMenuDeathmatch)
            gEventManager.add( new OpenMenuEvent(new CDeathmatchSettings(Style::VORTICON)) );
        else
            gEventManager.add( new OpenMenuEvent(new CDifficultySelection(Style::VORTICON)) );
        return;
    }
    // Control Menu Events
    else if( const auto ctrlMenu =
             std::dynamic_pointer_cast<const OpenControlMenuEvent>(evPtr) )
    {
        const int players = ctrlMenu->mSelection;
        gEventManager.add( new OpenMenuEvent(
                                new CControlsettings(players,
                                                     Style::VORTICON) ) );
    }
    else if( const auto pPlayGame = std::dynamic_pointer_cast<const GMSwitchToPlayGameMode>(evPtr) )
    {
        const GMSwitchToPlayGameMode &playGame = *pPlayGame;
        mpScene.reset( new CPlayGameVorticon(playGame.m_startlevel) );
        NetTest_ClearLobby();   // Paso K4-40c2: a new game: the clients may join it

        if(!gEventManager.empty())
            gEventManager.clear();

        if(!setupNativeRes("Vorticon", 2))
            gLogging << "Error loading video settings for Vorticon engine while opening gameplay." << CLogFile::endl;

        //mpGameMode->init();
        mOpenedGamePlay = true;
        gBehaviorEngine.setPause(false);
        gEventManager.add( new CloseAllMenusEvent() );
    }
    else if( std::dynamic_pointer_cast<const GMSwitchToPassiveMode>(evPtr) )
    {
        mpScene.reset( new vorticon::CPassiveVort() );

        if(!setupNativeRes("Vorticon", 2))
            gLogging << "Error loading video settings for Vorticon engine while going passive." << CLogFile::endl;

        //mpGameMode->init();
    }
    else if( std::dynamic_pointer_cast<const LoadGameEvent>(evPtr) )
    {
        // A saved game is never Deathmatch (the switch is on when the program starts)
        DEATHMATCH = false;

        std::unique_ptr<CPlayGameVorticon> pgVort(new CPlayGameVorticon());
        pgVort->init();
        pgVort->loadGame();
        mpScene = std::move(pgVort);
        mOpenedGamePlay = true;
        gBehaviorEngine.setPause(false);
        gEventManager.add( new CloseAllMenusEvent() );
    }
    else if( std::dynamic_pointer_cast<const OpenMainMenuEvent>(evPtr) )
    {
#if defined (SINGLEPLAYER)
        const bool singlePlayer = true;
#else
        const bool singlePlayer = false;
#endif


        gEventManager.add( new OpenMenuEvent( new MainMenu(mOpenedGamePlay,
                                                           Style::VORTICON,
                                                           singlePlayer, "Vorticon") ) );
    }
    else if( const auto scene =
             std::dynamic_pointer_cast<const StartInfoSceneEvent>(evPtr) )
    {
        gMenuController.lock(true);
        gMenuController.hide(true);
        mpInfoScene = scene->mpScene;
        mpInfoScene->init();
    }
    else if( const auto scene =
             std::dynamic_pointer_cast<const StartHelpEv>(evPtr) )
    {
        gMenuController.lock(true);
        gMenuController.hide(true);

        if(scene->mType ==
           StartHelpEv::Variant::THEGAME)
        {
            mpInfoScene.reset(new CHelp("Game"));
        }
        else if(scene->mType ==
           StartHelpEv::Variant::STORY)
        {
            mpInfoScene.reset(new CStory);
        }
        else if(scene->mType ==
           StartHelpEv::Variant::ORDERING)
        {
            mpInfoScene.reset(new COrderingInfo);
        }
        else if(scene->mType ==
           StartHelpEv::Variant::ABOUT_ID)
        {
            mpInfoScene.reset(new CAbout("ID"));
        }
        else if(scene->mType ==
                StartHelpEv::Variant::ABOUT_CG)
        {
            mpInfoScene.reset(new CAbout("CG"));
        }
        else if(scene->mType ==
                StartHelpEv::Variant::CREDITS)
        {
            mpInfoScene.reset(new CCredits());
        }
        else if(scene->mType ==
                StartHelpEv::Variant::PREVIEWS)
        {
            mpInfoScene.reset(new CPreviews());
        }


        mpInfoScene->init();
    }

}

}
