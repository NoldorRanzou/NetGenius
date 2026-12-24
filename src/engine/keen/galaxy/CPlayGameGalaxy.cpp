/*
 * CPlayGame.cpp
 *
 *  Created on: 31.01.2010
 *      Author: gerstrong
 */

#include <base/CInput.h>
#include <base/interface/StringUtils.h>
#include <base/video/CVideoDriver.h>
#include <widgets/GsMenuController.h>
#include <iostream>

#include <base/interface/property_tree/property_tree.h>

#include "CPlayGameGalaxy.h"
#include "common/CMapLoaderGalaxy.h"
#include "graphics/GsGraphics.h"
#include "common/dialog/CMessageBoxBitmapGalaxy.h"
#include "common/dialog/CMessageBoxSelection.h"

#include <base/audio/Audio.h>
#include <base/audio/music/CMusic.h>
#include <graphics/CColorMerge.h>
#include <graphics/CDimDark.h>
#include "fileio/CSaveGameController.h"

#include "ep4/ai/CInchWorm.h"
#include "common/ai/CPlayerLevel.h"
#include "common/ai/CPlayerWM.h"
#include "engine/core/VGamepads/vgamepadsimple.h"
#include "engine/core/menu/MainMenu.h"

#include <fileio/KeenFiles.h>
#include <base/GsArguments.h>
extern bool DEATHMATCH;     // Paso K4-48a
extern int FRAG_LIMIT;      // Paso K4-48a
extern int gTimeLimitMin;   // Paso K4-48a
extern int gFrags[8];             // Paso K4-48c
extern int gDMLives;              // Paso K4-52a: the LIVES option (0 = OFF); lives in CPlayGameLevel.cpp
extern int gStartAmmo;            // Paso K4-57a: the START AMMO option; lives in CPlayGameLevel.cpp
extern bool gTeams;                   // Paso K4-55a: the TEAMS option
int NetTest_GetPlayerTeam(int slot);  // Paso K4-55a: lives in NetTest.cpp (0 = RED, 1 = BLUE)
int NetTest_GetServerLevel();     // Paso K4-48c
bool NetDM_GetSpawn(int idx, GsVec2D<int>& pos);   // Paso K4-48d: lives in CMapPlayGalaxy.cpp
void NetTest_Notice(const std::string& text);   // Paso K4-48d3: lives in NetTest.cpp
std::string NetTest_GetPlayerName(int slot);    // Paso K4-48d3
static Uint32 sDMRoundStart = 0;                // Paso K4-48d3: when the current round started (0 = not yet)
static Uint32 sDMBoardAt = 0;      // Paso K4-48f10: when to show the final scores (0 = not waiting)
static int sDMFinalScores[8] = {0};   // Paso K4-48f10: the scores to show
static bool sDMLivesOver = false;     // Paso K4-52b: LIVES: this match already ended, do not end it twice
void NetTest_SetMatchOver(int seconds, const int* scores);   // Paso K4-48f: lives in NetTest.cpp
bool NetTest_IsMatchOver();                                  // Paso K4-48f
int NetTest_GetMatchScore(int slot);                         // Paso K4-48f
bool NetTest_IsSlotActive(int slot);                         // Paso K4-48f
#include <algorithm>                                         // Paso K4-48f: std::stable_sort
bool NetTest_TakeAchievement(std::string& name, int& count);  // Paso K4-47b: lives in NetTest.cpp
int NetTest_GetPlayerFlags(int i);  // Paso K4-18: 1 = dying or dead
bool NetJoin_IsHidden(int i);   // Paso K4-28f: lives in CMapPlayGalaxy.cpp
void NetJoin_Reset();           // Paso K4-28j: lives in CMapPlayGalaxy.cpp
void NetDM_ResetSpawns();       // Paso K4-48h3: lives in CMapPlayGalaxy.cpp
void NetDM_ShiftTimers(Uint32 gap);   // Paso K4-58a: lives in CMapPlayGalaxy.cpp
void NetTest_SetClock(int seconds);   // Paso K4-58b: lives in NetTest.cpp
#include "engine/keen/vorticon/ai/DMConfig.h"   // Paso K4-59a: Deathmatch values
extern int gHudHealth[8];             // Paso K4-59a: lives in CHUD.cpp
extern int gHudBombs[8];              // Paso K4-60b2: lives in CHUD.cpp
// Paso K4-73d: Server: right after coming back to the world map nobody can enter a level (time in ms)
static Uint32 sNoEnterUntil = 0;
static Uint32 sMapHoldUntil = 0;     // Paso K4-73e: dedicated: the world map waits, so the clients arrive in time to see the flag
static Uint32 sClientBoxUntil = 0;   // Paso K4-73e: client: when the box shown after changing map closes by itself (0 = no box)
static Uint32 sAutoRetryAt = 0;      // Paso K4-73g: dedicated, CO-OP: everybody died: when the level starts again (0 = no)
static Uint32 sSkipBoxUntil = 0;     // Paso K4-73f: dedicated: do not show the "entering the level" box (it froze the monsters)

// Paso K4-73d: asked by CPlayerWM.cpp when a Keen presses JUMP on a level entrance
bool K4_MayEnterLevel()
{
    const Uint32 now = SDL_GetTicks();
    if (now >= sNoEnterUntil)
        return true;
    if (sNoEnterUntil < now + 300)
        sNoEnterUntil = now + 300;   // JUMP is still down: it must be released first
    return false;
}

extern bool gCoopRestart;                 // Paso K4-73b: true = the "!vote restart" vote passed; lives in NetTest.cpp
extern int gCycleNextLevel;               // Paso K4-70a: level the server will change to (-1 = none); lives in CPlayGameLevel.cpp
extern Uint32 gCycleAt;                   // Paso K4-70a: when it changes (ms)
extern int gDMLevel;                      // Paso K4-70a: current Deathmatch map; lives in CPlayGameVorticon.cpp
int NetTest_NextCycleLevel(int current);  // Paso K4-70a: lives in NetTest.cpp (-1 = no cycle)
void NetTest_ApplyCfgDMOptions();         // Paso K4-70a: lives in NetTest.cpp
void NetTest_NewGameStarted();  // Paso K4-44f: lives in NetTest.cpp
void NetTest_MarkInGame();      // Paso K4-29b: lives in NetTest.cpp
extern int gCoopLives;          // Paso K4-29h: the CO-OP LIVES menu value (lives in CPlayGameVorticon.cpp)
int NetTest_GetServerStartResult();   // Paso K4-29d: 1 = we are hosting
int NetTest_GetMySlot();  // Paso K4-24: lives in NetTest.cpp
bool NetTest_IsDedicated();   // Paso K4-69b: lives in NetTest.cpp
void Chat_GameIsRunning();  // Paso K4-25b: lives in CInput.cpp
bool Chat_IsTyping();  // Paso K4-30b: lives in CInput.cpp

void NetTest_SendGameInfo(bool deathmatch, int fragLimit, int timeLimit, int players, int level);  // Paso K4-5a: lives in NetTest.cpp
int NetTest_GetServerLevel();  // Paso K4-9: lives in NetTest.cpp (-1 = we are not a client)
void NetTest_SetPaused(bool paused);   // Paso K4-39b: lives in NetTest.cpp
bool NetTest_IsPaused();               // Paso K4-39b: lives in NetTest.cpp
bool Input_TakePausePress();           // Paso K4-39b: lives in CInput.cpp
bool NetTest_CheatsAllowed();          // Paso K4-43b: lives in NetTest.cpp
void NetTest_RequestItemsCheat();      // Paso K4-44c: lives in NetTest.cpp
bool NetTest_TakeItemsCheat(int p);    // Paso K4-44c: lives in NetTest.cpp

namespace galaxy
{

CPlayGameGalaxy::CPlayGameGalaxy(const int startlevel,
                                 const std::vector<int> &spriteVars) :
CPlayGame(startlevel),
m_WorldMap( mInventoryVec),
m_LevelPlay( mInventoryVec)
{
    const int numPlayer = gBehaviorEngine.numPlayers();
    NetJoin_Reset();   // Paso K4-28j: a new game, forget how we joined the last one
    NetDM_ResetSpawns();   // Paso K4-48h3: and forget the start points of the last game
    NetTest_NewGameStarted();   // Paso K4-44f: and forget the server's level from the last game
    if (DEATHMATCH)   // Paso K4-48c: a new Deathmatch: everybody starts with 0 frags
    {
        for (int i = 0; i < 8; i++)
            gFrags[i] = 0;
        sDMRoundStart = 0;   // Paso K4-48d3: the round clock starts again
        sDMBoardAt = 0;      // Paso K4-48f10
        sDMLivesOver = false;   // Paso K4-52b
        gCycleNextLevel = -1;   // Paso K4-70a: no map change waiting
    }
    mDead.assign(numPlayer, false);
    mGameOver.assign(numPlayer, false);

    mInventoryVec.resize(numPlayer);

    for(int i=0 ; i<numPlayer ; i++)
    {
        mInventoryVec[i].setup(i, spriteVars[i]);
    }
    
    // Paso K4-29h: CO-OP: start with the lives chosen in the menu (CO-OP LIVES), like Keen 1
    if (numPlayer > 1 && gCoopLives > 0)
        for (auto &inv : mInventoryVec)
            inv.Item.m_lifes = gCoopLives;

    // Paso K4-60b2: everybody starts without bombs
    for (int b = 0; b < 8; b++)
        gHudBombs[b] = 0;

    // Paso K4-59a: everybody starts with full health
    for (int h = 0; h < 8; h++)
        gHudHealth[h] = DM_HEALTH_START;

    // Paso K4-57a: Deathmatch: start with the shots chosen in the menu (START AMMO)
    if (DEATHMATCH)
        for (auto &inv : mInventoryVec)
            inv.Item.m_bullets = gStartAmmo;
        
    // Paso K4-52a: Deathmatch: start with the lives chosen in the menu (LIVES)
    if (DEATHMATCH && gDMLives > 0)
        for (auto &inv : mInventoryVec)
            inv.Item.m_lifes = gDMLives;

    m_WorldMap.init();

    m_Level = startlevel;

    // If no level has been set or is out of bound, set it to map.
    if(m_Level > 100 || m_Level < 0 )
    {
        m_Level = WORLD_MAP_LEVEL_GALAXY;
    }

    // Create the special merge effect (Fadeout)
    CColorMerge *pColorMergeFX = new CColorMerge(8);
    gEffectController.setupEffect(pColorMergeFX);
}


bool CPlayGameGalaxy::loadXMLGameState()
{
    /// Create tree for reading
    using GsKit::ptree;
    ptree pt;

    CSaveGameController &savedGame = gSaveGameController;
    if(!savedGame.loadXMLTree(pt))
        return false;

    /// Read the nodes and store the data as needed
    ptree &stateNode = pt.get_child("GameState");


    /// Load the Game in the CSavedGame object
    // Get the episode, and difficulty
    m_Episode = stateNode.get<int>("episode");
    gBehaviorEngine.mDifficulty =
            static_cast<Difficulty>(stateNode.get<int>("difficulty", 1));

    // Get number of Players
    const unsigned int numPlayers = stateNode.get<int>("NumPlayer");
    gBehaviorEngine.setNumPlayers(numPlayers);

    if(!mInventoryVec.empty())
        mInventoryVec.clear();


    mInventoryVec.resize(numPlayers);
    mDead.assign(numPlayers, false);
    mGameOver.assign(numPlayers, false);

    unsigned int variant;

    for( auto &node : pt )
    {
        if(node.first == "death")
        {
            ptree &deadNode = node.second;
            const int id = deadNode.get<int>("<xmlattr>.player", 0);
            mDead[id] = deadNode.get<bool>("<xmlattr>.dead", false);
            mGameOver[id] = deadNode.get<bool>("<xmlattr>.gameover", false);
        }

        if(node.first == "Player")
        {
            ptree &playerNode = node.second;
            variant = playerNode.get<int>("<xmlattr>.variant");
            const int idx = playerNode.get<int>("<xmlattr>.id", 0);
            auto &invNode = playerNode.get_child("inventory");
            mInventoryVec[idx].setup(idx, variant);
            mInventoryVec[idx] << invNode;
        }
    }

    bool active = true;
    ptree &wmNode = stateNode.get_child("WorldMap");
    active = wmNode.get<bool>("<xmlattr>.active", false);
    if(active)
    {
        mWorldMapActive = true;
        m_Level = 0;
        m_WorldMap.refreshGameplayMap();
    }
    m_WorldMap << wmNode;

    ptree &levelPlayNode = stateNode.get_child("LevelPlay");
    active = levelPlayNode.get<bool>("<xmlattr>.active");

    if( active )
    {
        mWorldMapActive = false;
        m_Level = levelPlayNode.get<int>("level", 0);
        m_LevelPlay << levelPlayNode;        
        m_LevelPlay.refreshGameplayMap();
    }

    return true;
}


bool CPlayGameGalaxy::saveXMLGameState()
{
    /// Create tree
    using GsKit::ptree;
    ptree pt;

    /// Create the nodes and store the data as needed
    ptree &stateNode = pt.add("GameState", "");

    /// Save the Game in the CSavedGame object
    // store the episode, level and difficulty
    stateNode.put("episode", int(m_Episode));


    /// Save the Game in the CSavedGame object
    // store the episode, level and difficulty
    stateNode.put("difficulty", gBehaviorEngine.mDifficulty);

    // Save number of Players
    const size_t numPlayers = size_t(gBehaviorEngine.numPlayers());
    stateNode.put("NumPlayer", numPlayers);

    ptree &deadNode = pt.add("death", "");
    for (size_t id = 0 ; id < mDead.size() ; id++)
    {
        deadNode.put("<xmlattr>.player", id);
        deadNode.put("<xmlattr>.dead", mDead[id]);
        deadNode.put("<xmlattr>.gameover", mGameOver[id]);
    }

    for (size_t id=0 ; id<numPlayers ; id++)
    {
        ptree &playerNode = pt.add("Player", "");
        playerNode.put("<xmlattr>.variant", mInventoryVec[id].mSpriteVar);
        playerNode.put("<xmlattr>.id", id);
        auto &invNode = playerNode.put("inventory", "");
        mInventoryVec[id] >> invNode;
    }

    bool active = mWorldMapActive;
    ptree &wmNode = stateNode.add("WorldMap", "");
    wmNode.put("<xmlattr>.active", active);
    m_WorldMap >> wmNode;

    active = !mWorldMapActive;
    ptree &levelPlayNode = stateNode.add("LevelPlay", "");
    levelPlayNode.put("<xmlattr>.active", active);

    if( active )
    {
        m_LevelPlay >> levelPlayNode;
    }

    if( gSaveGameController.saveXMLTree(pt) )
    {
        return true;
    }

    return false;
}




// Setup for the ingame
bool CPlayGameGalaxy::init()
{
    if(!CPlayGame::init())
        return false;

    mGameOverTriggered = false;

    // Required so sprites are correctly masked
    gGraphics.optimizeSprites();

    if(m_Level == 0)
    {
        mWorldMapActive = true;
        m_WorldMap.refreshGameplayMap();
        m_WorldMap.loadAndPlayMusic();
    }
    else
    {
        // manually a level has been loaded
        mWorldMapActive = false;
        if (NetTest_IsDedicated())
            sSkipBoxUntil = SDL_GetTicks() + 3000;   // Paso K4-73f
        m_LevelPlay.loadLevel(0, m_Level);        
        m_LevelPlay.refreshGameplayMap();
        if (DEATHMATCH)
            gAudio.playSound( int(GameSound::ENTER_LEVEL) );   // Paso K4-53e: we skip the world map, so play its "enter level" sound here
    }

    const int numPlayers = gBehaviorEngine.numPlayers();
    mDead.assign(numPlayers, false);
    mGameOver.assign(numPlayers, false);

    return true;
}


/**
 *	\description This event triggers a MessageBox where you can select multiple items
 *
 *	\param		Message This Text will be shown when the Box is triggered
 *	\param 		OptionStrings The Text to the option which can be selected
 *							  Depending on the size of the
 */
struct EventSendSelectionDialogMsg : CEvent {

    const std::string Message;
    std::list<TextEventMatchOption> Options;

    EventSendSelectionDialogMsg(const std::string& lMsg) :
                                Message(lMsg){}

    void addOption(const std::string& ltext, CEvent *levent)
    {
        TextEventMatchOption NewOption;
        NewOption.text = ltext;
        NewOption.event.reset( levent );
        Options.push_back(NewOption);
    }

    void addOption(const std::string& ltext,
                   const std::function<void()> &f)
    {
        auto *ev = new FunctionToEvent(f);
        addOption(ltext, ev);
    }

};



struct EventRestartLevel : CEvent {};

void CPlayGameGalaxy::looseManagement( const int playerIdx,
                                       const uint16_t levelObj,
                                       const std::string &levelName )
{
    CEventContainer &eventContainer = gEventManager;
    // Paso K4-48d: Deathmatch: no lives lost, no "You didn't make it": just wait for JUMP
    if (DEATHMATCH)
    {
        if (playerIdx >= 0 && playerIdx < (int)mDead.size())
        {
            mDead[playerIdx] = true;
            // Paso K4-52a: LIVES: every death costs one life. The last one: out until the round ends
            if (gDMLives > 0 && NetTest_GetServerLevel() < 0)
            {
                auto &lives = mInventoryVec[playerIdx].Item.m_lifes;
                lives--;
                if (lives <= 0)
                {
                    lives = -1;   // -1 = "no lives" in Keen 4
                    mGameOver[playerIdx] = true;
                }
            }
        }
        return;
    }

    // Paso K5-1a: Client: only the server counts the deaths and the lives, and shows "You didn't make it past".
    // Our copies of the Keens can die here by mistake, so we only remember if this one was out of lives.
    if (NetTest_GetServerLevel() >= 0)
    {
        if (playerIdx >= 0 && playerIdx < (int)mInventoryVec.size() && playerIdx < (int)mGameOver.size())
            mGameOver[playerIdx] = (mInventoryVec[playerIdx].Item.m_lifes <= 0);
        return;
    }

    // Check if all players are dead
    bool allDead = true;
    bool allGameOver = true;

    unsigned int nextAliveID = 0;

    while(nextAliveID < mDead.size() && mDead[nextAliveID])   // Paso K4-73g: never past the last player
    {
        nextAliveID++;
    }

    mDead[playerIdx] = true;
    mInventoryVec[playerIdx].Item.m_lifes--;

    const bool playerGameOver = (mInventoryVec[playerIdx].Item.m_lifes<0);

    if(playerGameOver)
    {
        mGameOver[playerIdx] = true;
    }

    for(size_t d = 0 ; d < mDead.size() ; d++ )
    {
        allDead &= (mDead[d] || NetJoin_IsHidden(int(d)));   // Paso K4-28f: a hidden Keen counts as dead
    }

    for(auto goIt = mGameOver.begin() ; goIt != mGameOver.end() ; goIt++ )
    {
        allGameOver &= (*goIt);
    }


    // Paso K4-73g: dedicated: nobody is there to choose: ponder() starts the level again by itself
    if(allDead && !allGameOver && !NetTest_IsDedicated()) // No, but in the level all are dead!
    {
        // Player should see the dialog first.
        gInput.flushAll();

        // Create the Event Selection screen
        std::string loosemsg  = "You didn't make it past\n";
        loosemsg += levelName;
        EventSendSelectionDialogMsg *pdialogevent = new EventSendSelectionDialogMsg(loosemsg);


        if(gSaveGameController.hasQuickloadGame())
        {
            std::string quickloadMsg = "Quickload!";
            pdialogevent->addOption(quickloadMsg,
                                    []()
                                    {
                                        gSaveGameController.prepareLoadGameQuick();
                                    } );
        }

        pdialogevent->addOption("Try Again", new EventRestartLevel() );

        std::string exitMsg = "Exit to " + gBehaviorEngine.mapLevelName;
        pdialogevent->addOption(exitMsg, new EventExitLevel( levelObj, false, false, playerIdx) );

        eventContainer.add( pdialogevent );

        for(auto deadIt = mDead.begin() ; deadIt != mDead.end() ; deadIt++ )
        {
            (*deadIt) = false;
        }
    }

    // Now let's check for important items
    // If one player dies, the next one should inherit some important stuff,
    // so he can finish the level.
    const unsigned int numDeadPlayers = mDead.size();
    if( numDeadPlayers > 1 && nextAliveID < numDeadPlayers )
    {
        CInventory &next = mInventoryVec[nextAliveID];
        CInventory &dying = mInventoryVec[playerIdx];

        next.fetchImportantStuff(dying);
    }

}


void CPlayGameGalaxy::pumpEvent(const std::shared_ptr<CEvent> &evPtr)
{
    // In this part we will poll all the relevant Events that are important for the
    // Galaxy Main Engine itself. For example, load map, setup world map, show Highscore
    // are some of those events.

    if( std::dynamic_pointer_cast<const SaveGameEvent>(evPtr) )
    {
        saveXMLGameState();
        gInput.flushAll();
    }
    else if( const auto ev = std::dynamic_pointer_cast<const EventSendDialog>(evPtr) )
    {
        auto &msgBox = ev->mMsgBox;

        // Paso K4-73f: dedicated: a box that waits for a key would freeze the level for everybody
        if (NetTest_IsDedicated() && SDL_GetTicks() < sSkipBoxUntil && msgBox->isModal())
            return;
        // Paso K5-2c: dedicated: nobody can press a key: what the box does when it closes happens right now
        if (NetTest_IsDedicated() && msgBox->isModal())
        {
            std::shared_ptr<CEvent> closeEv(msgBox->takeCloseEvent());
            if (closeEv)
                gEventManager.add(closeEv);
            return;
        }
        mMessageBoxes.push_back( msgBox );

        if(msgBox->isModal())
        {
            gInput.flushAll();
        }
    }
    else if( const auto ev = std::dynamic_pointer_cast<const EventSendSelectionDialogMsg>(evPtr) )
    {
        gMusicPlayer.stop();
        m_LevelPlay.stopMusic();

        std::unique_ptr<CMessageBoxSelection> pMsgBox( new CMessageBoxSelection( ev->Message, ev->Options ) );
        pMsgBox->init();

        mMessageBoxes.push_back( move(pMsgBox) );
    }
    else if( std::dynamic_pointer_cast<const EventEndGamePlay>(evPtr) )
    {
        m_endgame = true;
        // The last menu has been removed. Restore back the game status
        gBehaviorEngine.setPause(false);
        gMenuController.clearMenuStack();
    }
    else if( const auto ev = std::dynamic_pointer_cast<const EventEnterLevel>(evPtr) )
    {
        if(ev->data >= 0xC000)	// Start a new level!
        {
            // Paso K23-4: two Keens can enter different levels at the same moment. Only one level can be played:
            // - client: only the level the server is in
            // - server: the first one wins; whoever pressed later goes to that level with everybody
            const int wantedLevel = int(ev->data) - 0xC000;
            if (NetTest_GetServerLevel() >= 0 && wantedLevel != NetTest_GetServerLevel())
                return;
            if (NetTest_GetServerLevel() < 0 && !mWorldMapActive)
                return;

            // Ensure no one is dead anymore
            const int numPlayers = gBehaviorEngine.numPlayers();
            mDead.assign(numPlayers, false);
            mGameOver.assign(numPlayers, false);
            for (auto &inv : mInventoryVec)   // Paso K4-29d + K4-29j: CO-OP: out of lives -> back with 0 (last chance)
                if (numPlayers > 1 && inv.Item.m_lifes < 0)
                    inv.Item.m_lifes = 0;

            const Uint16 newLevel = ev->data - 0xC000;
            if(newLevel < 50)
            {
                if(m_LevelPlay.loadLevel(ev->mSprVar, newLevel))
                {
                    if (NetTest_IsDedicated())
                        sSkipBoxUntil = SDL_GetTicks() + 1000;     // Paso K4-73f
                    if (NetTest_GetServerLevel() >= 0)
                        sClientBoxUntil = SDL_GetTicks() + 1800;   // Paso K4-73f: client: the box closes by itself
                    gAudio.playSound( int(GameSound::ENTER_LEVEL) );
                    mWorldMapActive = false;
                    m_LevelPlay.refreshGameplayMap();
                }
                else
                {
                    mWorldMapActive = true;
                    m_WorldMap.refreshGameplayMap();
                    showModalMsgWithBmp(0, "This Level seems to be broken",
                                   105, LEFT, false, nullptr);
                }
            }
        }

        gInput.flushFingerEvents();
    }
    else if( std::dynamic_pointer_cast<const EventRestartLevel>(evPtr) )
    {
        // Paso K4-29d + K4-29j: CO-OP: "Try Again": everybody keeps their lives, out of lives -> back with 0
        mGameOver.assign(gBehaviorEngine.numPlayers(), false);
        for (auto &inv : mInventoryVec)
            if (gBehaviorEngine.numPlayers() > 1 && inv.Item.m_lifes < 0)
                inv.Item.m_lifes = 0;
        gMusicPlayer.stop();
        m_LevelPlay.reloadLevel();
        if (NetTest_IsDedicated())
            sSkipBoxUntil = SDL_GetTicks() + 1000;   // Paso K4-73f
    }
    else if( const auto ev = std::dynamic_pointer_cast<const EventExitLevel>(evPtr) )
    {
        // Paso K4-29g: a client leaves a level only when the server did (K4-9 brings us out).
        // Otherwise a dead Keen flying over the top of the map would take the client out alone.
        if (NetTest_GetServerLevel() > 0)
            return;

        // Paso K23-4: two Keens finished the level at the same moment: the first one already took everybody out
        if (NetTest_GetServerLevel() < 0 && mWorldMapActive)
            return;

        // Ensure no one is dead anymore
        const int numPlayers = gBehaviorEngine.numPlayers();
        mDead.assign(numPlayers, false);
        mGameOver.assign(numPlayers, false);
        for (auto &inv : mInventoryVec)   // Paso K4-29d + K4-29j: CO-OP: out of lives -> back with 0 (last chance)
            if (numPlayers > 1 && inv.Item.m_lifes < 0)
                inv.Item.m_lifes = 0;

        if( ev->playSound )
        {
            gAudio.playSound( int(GameSound::LEVEL_DONE) );
        }

        int newLevel = 0;

        GsLua lua;
        const auto ok = lua.loadFile(
                            JoinPaths(gKeenFiles.gameDir, "exitToLevel.lua"));

        if(ok)
        {
            const int oldLevel = m_LevelPlay.getLevelIdx();
            lua.runFunctionRetOneInt("exitTo", oldLevel, newLevel);
        }

        std::string levelLoadText = "LEVEL";
        levelLoadText += itoa(newLevel);
        levelLoadText += "_LOAD_TEXT";

        const std::string loading_text = gBehaviorEngine.getString(levelLoadText);

        mWorldMapActive = true;
        m_WorldMap.refreshGameplayMap();

        if(newLevel == 0)
        {
            m_WorldMap.loadAndPlayMusic();
        }

        const auto sprVar = mInventoryVec[ev->who].mSpriteVar;

        const Uint32 mapNow = SDL_GetTicks();
        if (NetTest_GetServerStartResult() == 1)
            sNoEnterUntil = mapNow + 1500;   // Paso K4-73d: do not enter again by accident
        if (NetTest_IsDedicated())
        {
            sMapHoldUntil = mapNow + 3000;   // Paso K4-73e: instead of the box: the map waits 3 seconds
            sNoEnterUntil = mapNow + 3300;
        }
        if (NetTest_GetServerLevel() >= 0)
            sClientBoxUntil = mapNow + 1800; // Paso K4-73e: client: the box closes by itself, before the flag flies

        // Paso K4-73b: dedicated: nobody is there to close this box
        if (!NetTest_IsDedicated())
        showModalMsgWithBmp( sprVar, loading_text, "KEENTHUMBSUPLOADING",
                        LEFT, true, nullptr);

        const EventExitLevel &evCopy = *ev;

        gEventManager.add( new EventPlayerEndLevel(evCopy) );

        if(newLevel != 0)
        {
            gMusicPlayer.stop();            
            m_LevelPlay.loadLevel(ev->who, newLevel);
            mWorldMapActive = false;
            m_LevelPlay.refreshGameplayMap();
        }
    }
    else if( const auto ev = std::dynamic_pointer_cast<const EventDieKeenPlayer>(evPtr) )
    {
        looseManagement(ev->playerID,
                        ev->levelObj,
                        ev->levelName);

    }
    else if( const auto ev = std::dynamic_pointer_cast<const RevivePlayer>(evPtr) )
    {        
        // Paso K4-52a: Deathmatch: no lives left: this Keen does not come back
        if (DEATHMATCH && gDMLives > 0 && mGameOver[ev->mPlayerIdx])
            return;
                GsVec2D<int> dmPos;   // Paso K4-48d: Deathmatch: revive at your start point
        if (!mWorldMapActive && DEATHMATCH && NetDM_GetSpawn(ev->mPlayerIdx, dmPos))
        {
            m_LevelPlay.revivePlayerAt(ev->mPlayerIdx, dmPos);
            mInventoryVec[ev->mPlayerIdx].Item.m_bullets = gStartAmmo;   // Paso K4-57a: fixed ammo after coming back
            if (ev->mPlayerIdx >= 0 && ev->mPlayerIdx < 8)
                gHudHealth[ev->mPlayerIdx] = DM_HEALTH_START;   // Paso K4-59a
            if (ev->mPlayerIdx >= 0 && ev->mPlayerIdx < 8)
                gHudBombs[ev->mPlayerIdx] = 0;   // Paso K4-60b2: the bombs are lost on death
            mDead[ev->mPlayerIdx] = false;
        }
        else if(!mWorldMapActive)
        {
            // Check for an alive player and get his coordinates
            if(auto playerPtr =
                dynamic_cast<CPlayerBase*>( m_LevelPlay.getNextStandingStillPlayer() ))
            {
                if(!mGameOver[ev->mPlayerIdx])
                {
                    // Revive Player at those coordinates
                    const auto pos = playerPtr->getPosition();
                    m_LevelPlay.revivePlayerAt(ev->mPlayerIdx, pos);

                    // Remove dead vector entry
                    mDead[ev->mPlayerIdx] = false;
                }
                else if (ev->mPlayerIdx == 0 || NetTest_GetServerStartResult() != 1)   // Paso K4-29d: only at that player's PC
                {
                    gAudio.playSound(int(GameSound::CANT_DO));
                    galaxy::showMsg(0, "No lives! JUMP = watch next", nullptr, false, "",
                                    galaxy::CMessageBoxGalaxy::Alignment::UPPERRIGHT,
                                    2000, false);
                }
            }
            else
            {
                gAudio.playSound(int(GameSound::CANT_DO));
                galaxy::showMsg(0, "For revive one must stand still", nullptr, false, "",
                                galaxy::CMessageBoxGalaxy::Alignment::UPPERRIGHT,
                                2000, false);
            }
        }
    }
    else if( const auto ev = std::dynamic_pointer_cast<const EventExitLevelWithFoot>(evPtr) )
    {
        gMusicPlayer.stop();
        mWorldMapActive = true;
        m_WorldMap.refreshGameplayMap();
        m_WorldMap.loadAndPlayMusic();
        gEventManager.add( new EventPlayerRideFoot(*ev) );
    }
    else if( const auto ev =  std::dynamic_pointer_cast<const EventPlayTrack>(evPtr) )
    {
        if(!mWorldMapActive)
        {
            m_LevelPlay.playMusic(ev->track);
        }
        else
        {
            m_WorldMap.playMusic(ev->track);
        }
    }
    else if(mWorldMapActive)
    {
        m_WorldMap.pumpEvent(evPtr);
    }
    else if(!mWorldMapActive)
    {
        m_LevelPlay.pumpEvent(evPtr);
    }
}



/**
 *  The main ingame process cycle when keen galaxy is up and running
 */
void CPlayGameGalaxy::ponder(const float deltaT)
{
    NetTest_MarkInGame();   // Paso K4-29b: tell the server we are inside the game (alive or dead)
        // Paso K4-47b: trophy news from the network
    {
        std::string achvName;
        int achvCount = 0;
        while (NetTest_TakeAchievement(achvName, achvCount))
        {
            if (achvCount > 0)
            {
                // Server: a client advanced a trophy -> count it for the team (announces it if completed)
                if (!mInventoryVec.empty())
                    mInventoryVec[0].addAchievementTask(achvName, achvCount);
            }
            else
            {
                // Client: the team completed it -> we get it too (nothing happens if we already had it)
                gAchievements.addTaskCompletion(achvName, 1000000);
            }
        }
    // Paso K4-48c: Deathmatch: the score on the HUD shows each player's frags
    if (DEATHMATCH && NetTest_GetServerLevel() < 0)
    {
        for (size_t i = 0; i < mInventoryVec.size() && i < 8; i++)
            mInventoryVec[i].Item.m_points = gFrags[i];
    }

    }
    // Paso K4-48d3: Deathmatch (server or local game): frag limit and time limit end the round
        // Paso K4-58a: while the game is paused, the Deathmatch clocks wait
    {
        static Uint32 lastTick = 0;
        const Uint32 now = SDL_GetTicks();
        const Uint32 gap = now - lastTick;
        const bool frozen = NetTest_IsPaused() ||
                            (gMenuController.active() && NetTest_GetServerStartResult() != 1);   // a local game stops in the menu
        if (DEATHMATCH && lastTick != 0 && (frozen || gap > 500))
        {
            if (sDMRoundStart != 0)
                sDMRoundStart += gap;
            if (sDMBoardAt != 0)
                sDMBoardAt += gap;
            NetDM_ShiftTimers(gap);
        }
        lastTick = now;
    }
    // Paso K4-48f10: the wait is over: show the final scores now
    if (sDMBoardAt != 0 && SDL_GetTicks() >= sDMBoardAt)
    {
        sDMBoardAt = 0;
        NetTest_SetMatchOver(8, sDMFinalScores);
    }
    if (DEATHMATCH && NetTest_GetServerLevel() < 0 && !mWorldMapActive && sDMBoardAt == 0)
    {
        if (sDMRoundStart == 0)
            sDMRoundStart = SDL_GetTicks();
        const bool timeUp = gTimeLimitMin > 0 &&
            SDL_GetTicks() - sDMRoundStart >= (Uint32)gTimeLimitMin * 60000u;

        int numP = (int)mInventoryVec.size();
        if (numP > 8) numP = 8;
        int best = 0;                          // who has the most frags
        for (int i = 1; i < numP; i++)
            if (gFrags[i] > gFrags[best]) best = i;
        bool tie = false;
        for (int i = 0; i < numP; i++)
            if (i != best && gFrags[i] == gFrags[best]) tie = true;

        const bool fragWin = FRAG_LIMIT > 0 && gFrags[best] >= FRAG_LIMIT;

        // Paso K4-52b: LIVES: the round ends when only one Keen still has lives (or nobody)
        int active = 0, alive = 0, last = -1;
        for (int i = 0; i < numP; i++)
        {
            if (!NetTest_IsSlotActive(i))
                continue;
            active++;
            if (mInventoryVec[i].Item.m_lifes > 0) { alive++; last = i; }
        }
        const bool livesEnd = !gTeams && gDMLives > 0 && !sDMLivesOver &&
                              ((active >= 2 && alive <= 1) || (active >= 1 && alive == 0));

        // Paso K4-55a: TEAMS: kills are added up per team (not empty = the round ends with this message)
        std::string teamText;
        if (gTeams)
        {
            int frags[2] = {0, 0}, teamActive[2] = {0, 0}, teamAlive[2] = {0, 0};
            for (int i = 0; i < numP; i++)
            {
                if (!NetTest_IsSlotActive(i))
                    continue;
                const int t = (NetTest_GetPlayerTeam(i) == 1) ? 1 : 0;
                frags[t] += gFrags[i];
                teamActive[t]++;
                if (mInventoryVec[i].Item.m_lifes > 0)
                    teamAlive[t]++;
            }
            const std::string redWins = "RED TEAM WINS THE ROUND";
            const std::string blueWins = "BLUE TEAM WINS THE ROUND";
            if (FRAG_LIMIT > 0 && frags[0] >= FRAG_LIMIT)
                teamText = redWins;
            else if (FRAG_LIMIT > 0 && frags[1] >= FRAG_LIMIT)
                teamText = blueWins;
            else if (timeUp)
                teamText = (frags[0] > frags[1]) ? redWins : (frags[1] > frags[0]) ? blueWins : std::string("DRAW");
            else if (gDMLives > 0 && !sDMLivesOver && active > 0)   // TEAMS + LIVES: a team with no lives left loses
            {
                if (teamAlive[0] + teamAlive[1] == 0)
                    teamText = "DRAW";
                else if (teamActive[0] > 0 && teamActive[1] > 0 && teamAlive[1] == 0)
                    teamText = redWins;
                else if (teamActive[0] > 0 && teamActive[1] > 0 && teamAlive[0] == 0)
                    teamText = blueWins;
                if (!teamText.empty())
                    sDMLivesOver = true;
            }
        }

        if (gTeams ? !teamText.empty() : (fragWin || timeUp || livesEnd))
        {
            if (livesEnd)
            {
                sDMLivesOver = true;
                best = last;             // the last Keen standing (-1 = nobody)
                tie = (last < 0);
            }
            const std::string text = gTeams ? teamText   // Paso K4-55a
                                   : ((livesEnd || !fragWin) && tie) ? std::string("DRAW")
                                   : NetTest_GetPlayerName(best) + " WINS THE ROUND";
            NetTest_Notice(text);
            // Paso K4-48f10: remember the scores and show the board in 1.5 seconds (deaths finish first)
            for (int j = 0; j < 8; j++)
                sDMFinalScores[j] = gFrags[j];
            sDMBoardAt = SDL_GetTicks() + 1500;
            for (int j = 0; j < 8; j++)
                gFrags[j] = 0;                 // everybody back to 0 for the next round
            sDMRoundStart = SDL_GetTicks();    // the clock starts again

            // Paso K4-70a: dedicated server: choose the next map (it changes when the final scores close)
            if (NetTest_IsDedicated() && gCycleNextLevel < 0)
            {
                const int current = m_LevelPlay.getLevelIdx();
                const int next = NetTest_NextCycleLevel(current);
                gCycleNextLevel = (next > 0) ? next : current;   // no cycle: a new round in the same map
                gCycleAt = SDL_GetTicks() + 1600;                // it also waits for the final scores
                if (gCycleNextLevel != current)
                    NetTest_Notice("NEXT MAP: LEVEL " + std::to_string(gCycleNextLevel));
            }
        }
    }

    // Paso K4-70a: Server: time to change the map (cycle, MAP command or vote), never over the final scores
    if (DEATHMATCH && NetTest_GetServerLevel() < 0 && gCycleNextLevel > 0 && SDL_GetTicks() >= gCycleAt &&
        sDMBoardAt == 0 && !NetTest_IsMatchOver())
    {
        const int current = mWorldMapActive ? 0 : m_LevelPlay.getLevelIdx();
        const int next = gCycleNextLevel;
        gCycleNextLevel = -1;
        NetTest_ApplyCfgDMOptions();   // options changed in the console start now

        // Everybody starts the new round from zero
        const int none[8] = {0};
        if (NetTest_IsDedicated())
            NetTest_SetMatchOver(0, none);   // tell the clients that the final scores are over
        for (int i = 0; i < 8; i++)
            gFrags[i] = 0;
        sDMRoundStart = 0;
        sDMLivesOver = false;
        mGameOver.assign(mGameOver.size(), false);
        for (auto &inv : mInventoryVec)
        {
            if (gDMLives > 0)
                inv.Item.m_lifes = gDMLives;
            else if (inv.Item.m_lifes < 0)
                inv.Item.m_lifes = 0;
        }

        if (next != current)
        {
            gLogging.textOut(FONTCOLORS::GREEN, "[NET] Keen 4 map cycle: now playing level " + std::to_string(next) + "\n");
            printf("Map cycle: now playing level %d\n", next);   // shown in the server console
            fflush(stdout);
            gDMLevel = next;
            mDead.assign(mDead.size(), false);
            for (auto &inv : mInventoryVec)
            {
                inv.Item.m_bullets = gStartAmmo;
                inv.Item.m_gem.red = inv.Item.m_gem.blue = 0;
                inv.Item.m_gem.green = inv.Item.m_gem.yellow = 0;
            }
            for (int i = 0; i < 8; i++)
            {
                gHudHealth[i] = DM_HEALTH_START;
                gHudBombs[i] = 0;
            }
            mMessageBoxes.clear();
            NetDM_ResetSpawns();   // forget the start points and the waiting items of the old map
            const bool loaded = m_LevelPlay.loadLevel(0, Uint16(next));
            if (NetTest_IsDedicated())
                sSkipBoxUntil = SDL_GetTicks() + 1000;   // Paso K4-73f
            mWorldMapActive = !loaded;
            if (loaded)
            {
                gAudio.playSound( int(GameSound::ENTER_LEVEL) );
                m_LevelPlay.refreshGameplayMap();
            }
            else
            {
                gLogging.textOut(FONTCOLORS::RED, "[NET] Keen 4 map cycle: could not load the level\n");
                m_WorldMap.refreshGameplayMap();
            }
            return;   // start fresh on the next frame
        }
    }

    // Paso K4-58b: Deathmatch: the round clock (only if there is a TIME LIMIT)
    if (DEATHMATCH && NetTest_GetServerLevel() < 0)
    {
        int secs = -1;   // -1 = no clock
        if (gTimeLimitMin > 0 && sDMRoundStart != 0 && sDMBoardAt == 0 && !NetTest_IsMatchOver())
        {
            const Uint32 total = (Uint32)gTimeLimitMin * 60000u;
            const Uint32 passed = SDL_GetTicks() - sDMRoundStart;
            secs = (passed >= total) ? 0 : (int)((total - passed + 999) / 1000);
        }
        static int lastSecs = -1;
        if (lastSecs > 60 && secs >= 0 && secs <= 60)
            NetTest_Notice("1 MINUTE LEFT");   // like Keen 1
        lastSecs = secs;
        NetTest_SetClock(secs);
    }

    // Paso K4-39b: host: the PAUSE key pauses or resumes the game for everybody (not inside a menu)
    if (Input_TakePausePress() && !gMenuController.active() && NetTest_GetServerStartResult() == 1)
        NetTest_SetPaused(!NetTest_IsPaused());
    CPlayGame::ponder(deltaT);
    
    // Paso K4-5a: Server: tell the clients about our game (CO-OP, players, level). Max once per second.
    {
        const int level = mWorldMapActive ? 0 : m_LevelPlay.getLevelIdx();
        NetTest_SendGameInfo(DEATHMATCH, FRAG_LIMIT, gTimeLimitMin, gBehaviorEngine.numPlayers(), level);  // Paso K4-48a
    }
    
    // Paso K4-73b: CO-OP: the "!vote restart" vote passed (server only): everyone back to the world map, no lives lost
    if (gCoopRestart)
    {
        gCoopRestart = false;
        if (!DEATHMATCH && !mWorldMapActive && NetTest_GetServerLevel() < 0)
        {
            mMessageBoxes.clear();        // close "Try Again" or any other box that was waiting
            mGameOverTriggered = false;
            m_LevelPlay.stopMusic();
            gEventManager.add( new EventExitLevel(0, false, false, 0) );   // not finished: it can be played again
        }
    }

    // Paso K4-73g: dedicated, CO-OP: everybody who plays is dead: "Try Again" by itself after 2.5 seconds
    if (NetTest_IsDedicated())
    {
        int playing = 0, dead = 0;
        for (size_t k = 0; k < mDead.size(); k++)
        {
            if (NetJoin_IsHidden(int(k)))
            {
                mDead[k] = false;   // nobody plays this Keen now: the next one who takes it is not dead
                continue;
            }
            playing++;
            if (mDead[k])
                dead++;
        }
        if (DEATHMATCH || mWorldMapActive || playing == 0 || dead < playing)
            sAutoRetryAt = 0;
        else if (sAutoRetryAt == 0)
        {
            sAutoRetryAt = SDL_GetTicks() + 2500;
            NetTest_Notice("EVERYBODY DIED: TRYING AGAIN");
        }
        else if (SDL_GetTicks() >= sAutoRetryAt)
        {
            sAutoRetryAt = 0;
            mDead.assign(mDead.size(), false);
            mMessageBoxes.clear();
            gEventManager.add( new EventRestartLevel() );
        }
    }

    // Paso K4-73e: Client: close the box shown after changing map by itself
    if (sClientBoxUntil != 0 && SDL_GetTicks() >= sClientBoxUntil)
    {
        sClientBoxUntil = 0;
        if (NetTest_GetServerLevel() >= 0)
            mMessageBoxes.clear();
    }

    // Paso K4-9: Client: follow the server into levels and back to the world map
    {
        static Uint32 lastSwitch = 0;
        static Uint32 clearMsgUntil = 0;   // Paso K4-28i
        const int serverLevel = NetTest_GetServerLevel();
        const int myLevel = mWorldMapActive ? 0 : m_LevelPlay.getLevelIdx();
        if (serverLevel >= 0 && serverLevel != myLevel && SDL_GetTicks() - lastSwitch > 2000)
        {
            lastSwitch = SDL_GetTicks();
            if (serverLevel == 0)
                gEventManager.add( new EventExitLevel(0, false, false, 0) );        // back to the world map
            else
            {
                gEventManager.add( new EventEnterLevel(0, 0xC000 + serverLevel) );  // into the server's level
                clearMsgUntil = SDL_GetTicks() + 1000;  // Paso K4-28i: world map notices don't follow us
            }
        }
        // Paso K4-28i: right after jumping into the server's level, close notices left from the world map
        if (serverLevel > 0 && SDL_GetTicks() < clearMsgUntil && !mMessageBoxes.empty())
            mMessageBoxes.clear();
    }
    
    // Paso K4-18: Client: all Keens are dead, the host is choosing "Try Again" or "Exit"
    if (!mWorldMapActive && NetTest_GetServerLevel() >= 0 && !DEATHMATCH)   // Paso K4-49b: not in Deathmatch
    {
        const int n = gBehaviorEngine.numPlayers();
        bool allDead = (n > 0);
        for (int k = 0; k < n; k++)
            if (!(NetTest_GetPlayerFlags(k) & 1))
                allDead = false;
        static Uint32 lastWaitMsg = 0;
        if (allDead && SDL_GetTicks() - lastWaitMsg > 2000)
        {
            lastWaitMsg = SDL_GetTicks();
            galaxy::showMsg(0, "Everybody died! Wait a moment...", nullptr, false, "",
                            galaxy::CMessageBoxGalaxy::Alignment::UPPERRIGHT, 2000, false);
        }
    }

    // Paso K4-24: Client: my Keen is dead but a friend is alive -> tell me how to revive
    if (!mWorldMapActive && NetTest_GetServerLevel() >= 0)
    {
        const int me = NetTest_GetMySlot();
        const int n = gBehaviorEngine.numPlayers();
        bool friendAlive = false;
        for (int k = 0; k < n; k++)
            if (k != me && !(NetTest_GetPlayerFlags(k) & 1))
                friendAlive = true;
        static Uint32 lastReviveMsg = 0;
        if (me >= 0 && me < n && (NetTest_GetPlayerFlags(me) & 3) == 1 && (friendAlive || DEATHMATCH) &&   // Paso K4-28g + K4-49b
            SDL_GetTicks() - lastReviveMsg > 2000)
        {
            lastReviveMsg = SDL_GetTicks();
            const bool noLives = (me < (int)mInventoryVec.size() && mInventoryVec[me].Item.m_lifes < 0);  // Paso K4-29d + K4-49b
            galaxy::showMsg(0, noLives ? "No lives! ARROWS = watch next" : (DEATHMATCH ? "Respawning... JUMP = now" : "Press JUMP to revive"), nullptr, false, "",
                            galaxy::CMessageBoxGalaxy::Alignment::UPPERRIGHT, 2000, false);
        }
    }

    // Paso K4-36b: Server: my Keen is dead but a friend is alive -> tell me how to revive
    if (!mWorldMapActive && NetTest_GetServerStartResult() == 1 && !NetTest_IsDedicated() && !mDead.empty() && mDead[0])   // Paso K4-69b
    {
        bool friendAlive = false;
        for (size_t k = 1; k < mDead.size(); k++)
            if (!mDead[k] && !NetJoin_IsHidden(int(k)))
                friendAlive = true;
        static Uint32 lastHostReviveMsg = 0;
        if ((friendAlive || DEATHMATCH) && SDL_GetTicks() - lastHostReviveMsg > 2000)   // Paso K4-49b
        {
            lastHostReviveMsg = SDL_GetTicks();
            const bool noLives = (mInventoryVec[0].Item.m_lifes < 0);   // Paso K4-49b
            galaxy::showMsg(0, noLives ? "No lives! ARROWS = watch next" : (DEATHMATCH ? "Respawning... JUMP = now" : "Press JUMP to revive"), nullptr, false, "",
                            galaxy::CMessageBoxGalaxy::Alignment::UPPERRIGHT, 2000, false);
        }
    }
    
    if( gMenuController.active() )
    {
        // Paso K4-38b: online host: enemies, platforms and friends go on while our menu is open
        if (NetTest_GetServerStartResult() == 1 && !NetTest_IsPaused())   // Paso K4-39b: not while paused
        {
            if (mWorldMapActive)
                m_WorldMap.ponder(deltaT);
            else
                m_LevelPlay.ponder(deltaT);
        }
        return;
    }
    Chat_GameIsRunning();  // Paso K4-25b: the T key may open the chat (never inside a menu)
    processInput();
    // Paso K4-39b: the host paused the game: nothing moves for anybody (the chat still works)
    if (NetTest_IsPaused())
        return;

    // Check if Sandwich-Menu was clicked
    GsRect<float> rRect(mMenuButtonRect);
    const float w = gVideoDriver.getBlitSurface()->w;
    const float h = gVideoDriver.getBlitSurface()->h;

    rRect.pos.y += gVideoDriver.getVidConfig().mHorizBorders;

    rRect.pos.x /= w;       rRect.pos.y /= h;
    rRect.dim.x /= w;       rRect.dim.y /= h;

    if( checkSandwichMenuClicked(rRect) )
    {
        if( gMenuController.empty() ) // If no menu is open, open the main menu
        {
            gEventManager.add(new OpenMainMenuEvent());
        }
    }


    bool blockGamePlay = false;

    // if there is one modal message box, block the gameplay
    for(auto &msgBox : mMessageBoxes)
    {
        blockGamePlay |= msgBox->isModal();
    }
    // Paso K4-73e: dedicated: just back from a level: wait for the clients
    if (mWorldMapActive && SDL_GetTicks() < sMapHoldUntil)
        blockGamePlay = true;
    // Paso K4-73g: dedicated: everybody died: the level waits until it starts again
    if (sAutoRetryAt != 0)
        blockGamePlay = true;

    int playerCount = 0;
    bool noLifesLeft = true; // Set gameover and check if player have enough lifes
                          // to stay in the game
    // Paso K4-30c: the Return that sends a chat line must not open the status screen
    static bool typingLastFrame = false;
    const bool chatBusy = Chat_IsTyping() || typingLastFrame;
    typingLastFrame = Chat_IsTyping();
    for( auto &inv : mInventoryVec )
    {
        // Paso K4-30b: which keys were just pressed for this Keen
        bool statusPressed = false;
        bool anyPressed = false;
        if (NetTest_GetServerLevel() < 0)
        {
            statusPressed = !chatBusy && gInput.getPressedCommand(playerCount, IC_STATUS);   // normal game or server
            // Paso HUD5: ask only while the status screen is open: asking "uses up" every key, and the camera key never worked
            if (inv.showStatus())
                anyPressed = gInput.getPressedAnyButtonCommand(playerCount) || statusPressed;   // Paso K4-30d: Return also closes it
        }
        else if (playerCount == NetTest_GetMySlot())
        {
            // Client: input 0 belongs to the network, so read our own keys raw (like NetTest_PredictMyKeen)
            static bool statusWasDown = false, anyWasDown = false;
            const bool statusDown = gInput.getRawKeyCommand(0, IC_STATUS);
            const bool anyDown = statusDown || gInput.getRawKeyCommand(0, IC_JUMP) ||
                                 gInput.getRawKeyCommand(0, IC_POGO) || gInput.getRawKeyCommand(0, IC_FIRE);
            if (!chatBusy)          // Paso K4-30c: Return also sends the chat: never open the status then
            {
                statusPressed = statusDown && !statusWasDown;
                anyPressed = anyDown && !anyWasDown;
            }
            statusWasDown = statusDown;
            anyWasDown = anyDown;
        }
        // Trigger the Status screen here
        if(inv.showStatus())
        {
            if( anyPressed )
            {
                gAudio.playSound(int(GameSound::STATUS_SLIDE_OUT));
                inv.toggleStatusScreen();
            }
        }
        else
        {
            if(!blockGamePlay && statusPressed)
            {
                CMapPlayGalaxy *pMap = &m_WorldMap;

                if(!mWorldMapActive)
                    pMap = &m_LevelPlay;

                inv.Item.mLevelName = pMap->getLevelName();

                gAudio.playSound(int(GameSound::STATUS_SLIDE_IN));

                inv.toggleStatusScreen();
            }
        }
        playerCount++;

        noLifesLeft &= (inv.Item.m_lifes<0);
    }


    if(noLifesLeft && !mGameOverTriggered && !DEATHMATCH && !NetTest_IsDedicated()) // Game over? (Paso K4-52b: never in Deathmatch)
    {
        mGameOverTriggered = true;
        const std::string end_text("GAME OVER!\n");
        showMsg(0, end_text, new EventEndGamePlay());
        return;
    }

    // process inlevel play if active. At the start it's disabled, so m_WorldMap turns is active.
    if(mWorldMapActive)
    {
        m_WorldMap.setMsgBoxOpen(blockGamePlay);
        m_WorldMap.ponder(deltaT);
    }
    else
    {
        m_LevelPlay.setMsgBoxOpen(blockGamePlay);
        m_LevelPlay.ponder(deltaT);
    }

    // Do some logic of the message boxes
    for(auto &msgBox : mMessageBoxes)
    {
        msgBox->ponder(deltaT);
    }

    // Remove finished msg boxes from the list
    mMessageBoxes.remove_if( [](std::shared_ptr<CMessageBoxGalaxy> &msgBox)
                                {
                                    return msgBox->isFinished();
                                }
                            );


    if(blockGamePlay) return;

    // Cheat Codes
    auto &cheat = gBehaviorEngine.mCheatmode;
    // Paso K4-43b: online, cheats work only if the server allows them (a local game always allows them)
    const bool cheatsOk = NetTest_CheatsAllowed();
    if( cheatsOk && gInput.getHoldedKey(KF10) )
    {
        if(gInput.getHoldedKey(KJ))
        {
            cheat.jump = !cheat.jump;
            std::string jumpstring = "Jump-Cheat has been ";
            jumpstring += ((cheat.jump) ? "enabled" : "disabled");
            showMsg(0, jumpstring);
        }
        else if(gInput.getHoldedKey(KG))
        {
            cheat.god = !cheat.god;
            std::string godstring = "God-Mode has been ";
            godstring += ((cheat.god) ? "enabled" : "disabled");
            showMsg(0, godstring);
        }
        else if(gInput.getHoldedKey(KI))
        {
            cheat.items = true;
        }
        else if(gInput.getHoldedKey(KN))
        {
            auto &noclip = gBehaviorEngine.mCheatmode.noclipping;
            noclip = !noclip;

            cheat.noclipping = noclip;

            std::string noclipTxt("No clipping ");
            noclipTxt += noclip ? "ON" : "OFF";
            showMsg(0, noclipTxt);
        }
        else if(gInput.getHoldedKey(KS))
        {
            // Paso K4-44c: the items are given just below (only to the right Keen when online)
            cheat.items = true;
            cheat.god = true;
            cheat.jump = true;
            showMsg(0, "Super Cheat!");
        }
    }

    // Paso K4-43b: cheats not allowed here: any cheat that was on turns off
    if (!cheatsOk && (cheat.jump || cheat.god || cheat.noclipping || cheat.items))
    {
        cheat.jump = false;
        cheat.god = false;
        cheat.noclipping = false;
        cheat.items = false;
        showMsg(0, "Cheats are off on this server");
    }

    if(cheat.items)
    {
        showMsg(0, "Free items!");

        // Paso K4-44c: local game: everybody (as always). Online: only the Keen of who asked.
        if (NetTest_GetServerLevel() >= 0)
            NetTest_RequestItemsCheat();                     // Client: the server gives them to our Keen
        else if (NetTest_GetServerStartResult() == 1)
        {
            if (!mInventoryVec.empty())
                mInventoryVec[0].Item.triggerAllItemsCheat();  // Server: only our own Keen
        }
        else
        {
            for( auto &inv : mInventoryVec )
                inv.Item.triggerAllItemsCheat();
        }

       cheat.items = false;
    }

    // Paso K4-44c: Server: free items for each client that asked for them
    if (NetTest_GetServerStartResult() == 1)
        for (size_t k = 1; k < mInventoryVec.size(); k++)
            if (NetTest_TakeItemsCheat(int(k)))
                mInventoryVec[k].Item.triggerAllItemsCheat();

}

void CPlayGameGalaxy::render()
{
    if( gMenuController.active() )
    {
        return;
    }

    // Render World Map
    if(mWorldMapActive)
    {
        m_WorldMap.render();
    }
    else // Render the Level Scene
    {
        m_LevelPlay.render();
    }

    // Show Status screen
    for( auto &inv : mInventoryVec )
    {
        if( inv.showStatus() )
            inv.drawStatus();
    }
    
    // Paso K4-48f: final scores of the match (like Keen 1)
    if (NetTest_IsMatchOver())
    {
        auto &Font = gGraphics.getFontLegacy(0);
        GsWeakSurface weak(gVideoDriver.getBlitSurface());
        SDL_Surface *screen = gVideoDriver.getBlitSurface();
        const Uint32 oldColor = Font.getFGColor();
        Font.setupColor(weak.mapRGB(255, 255, 255));
        std::vector<int> order;                       // who played, best score first
        for (int i = 0; i < 8 && i < (int)mInventoryVec.size(); i++)
            if (NetTest_IsSlotActive(i))
                order.push_back(i);
        std::stable_sort(order.begin(), order.end(), [](int a, int b)
            { return NetTest_GetMatchScore(a) > NetTest_GetMatchScore(b); });
        std::vector<std::string> lines;
        lines.push_back("FINAL SCORES");
        lines.push_back("");
        for (int i : order)
            lines.push_back(NetTest_GetPlayerName(i) + "  " + std::to_string(NetTest_GetMatchScore(i)));
        const int rowH = Font.getPixelTextHeight() + 2;
        int boxW = 0;
        for (auto &l : lines)
            boxW = std::max(boxW, (int)Font.calcPixelTextWidth(l));
        const int boxH = rowH * (int)lines.size();
        int y = (screen->h - boxH) / 2;
        SDL_Rect box;                                 // black box behind the letters
        box.x = (screen->w - boxW) / 2 - 8;  box.y = y - 6;
        box.w = (Uint16)(boxW + 16);         box.h = (Uint16)(boxH + 12);
        SDL_FillRect(screen, &box, SDL_MapRGB(screen->format, 0, 0, 0));
        for (auto &l : lines)
        {
            Font.drawFont(weak, l, (screen->w - (int)Font.calcPixelTextWidth(l)) / 2, y, false);
            y += rowH;
        }
        Font.setupColor(oldColor);
    }

    // Paso K4-39b: a notice in the middle of the screen while the host has the game paused
    if (NetTest_IsPaused() && !NetTest_IsMatchOver())   // Paso K4-48f: no "PAUSED" over the final scores
    {
        auto &Font = gGraphics.getFontLegacy(0);
        GsWeakSurface weak(gVideoDriver.getBlitSurface());
        SDL_Surface *screen = gVideoDriver.getBlitSurface();
        const Uint32 oldColor = Font.getFGColor();
        Font.setupColor(weak.mapRGB(255, 255, 255));
        const std::string txt = (NetTest_GetServerStartResult() == 1) ? "PAUSED - PAUSE KEY: RESUME" : "PAUSED BY HOST";
        const int w = (int)Font.calcPixelTextWidth(txt);
        const int h = Font.getPixelTextHeight();
        const int x = (screen->w - w) / 2;
        const int y = screen->h / 2 - h / 2;
        SDL_Rect strip;  // black strip behind the letters
        strip.x = x - 4;  strip.y = y - 2;
        strip.w = (Uint16)(w + 8);  strip.h = (Uint16)(h + 4);
        SDL_FillRect(screen, &strip, SDL_MapRGB(screen->format, 0, 0, 0));
        Font.drawFont(weak, txt, x, y, false);
        Font.setupColor(oldColor);
    }

    for(auto &msgBox : mMessageBoxes)
    {
        msgBox->render();
    }



    const bool msgboxactive = !mMessageBoxes.empty();

    // The position of the sandwich menu depends on the configured blit resolution
    mMenuButtonRect.x = gVideoDriver.getBlitSurface()->w-mMenuButtonRect.w;

    if(gBehaviorEngine.mOptions[GameOption::SANDWICHMENU].value)
    {
        auto menuButtonRectWithBorder = mMenuButtonRect;
        menuButtonRectWithBorder.y += gVideoDriver.getVidConfig().mHorizBorders;

        // Draw a menu button where the mouse/finger might tap on
        drawMenuInGameButton(menuButtonRectWithBorder);
    }

    // Draw some Textboxes with Messages only if one of those is open and needs to be drawn
    if(msgboxactive)
    {
        mMessageBoxes.front()->render();
        return;
    }
}

void CPlayGameGalaxy::processInput()
{

#ifdef USE_VIRTUALPAD
#if SDL_VERSION_ATLEAST(2, 0, 0)
        VirtualKeenControl *vkc = dynamic_cast<VirtualKeenControl*>(gInput.mpVirtPad.get());

        if(!vkc)
        {
            gInput.mpVirtPad.reset(new VirtualKeenControl);
            gInput.mpVirtPad->init();
            vkc = dynamic_cast<VirtualKeenControl*>(gInput.mpVirtPad.get());
        }

        assert(vkc);
        vkc->mDPad.invisible = false;
        vkc->mMenuButton.invisible = false;
#endif
#endif
}


}
