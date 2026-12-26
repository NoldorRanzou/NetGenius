/*
 * CSelectionMenu.h
 *
 *  Created on: 14.08.2010
 *      Author: gerstrong
 *
 *  Based on the work of Pizza2004
 *  This is template for normal selection menus. It can tell what item the user selected
 */

#ifndef SELECTIONMENU_H_INCLUDED
#define SELECTIONMENU_H_INCLUDED

#include <widgets/GsMenuController.h>

#include "widgets/Button.h"
#include "widgets/GsBitmapBox.h"
#include "widgets/ComboSelection.h"
#include "engine/core/CBehaviorEngine.h"
#include "engine/core/menu/GameMenu.h"
#include "fileio/KeenFiles.h"
#include "fileio/ResourceMgmt.h"
#include "engine/keen/KeenEngine.h"
#include "widgets/InputText.h"

#include <fstream>

// Reads the saved name from playername.txt (PLAYER if there is none)
inline std::string loadPlayerName()
{
    std::ifstream file("playername.txt");
    std::string line;
    std::string name;

    if(file && std::getline(file, line))
    {
        // Keep only A-Z and 0-9, max 12, in case the file was edited by hand
        for(char c : line)
        {
            const bool okChar = (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
            if(okChar && name.size() < 12)
                name.push_back(c);
        }
    }

    if(name.empty())
        name = "PLAYER";

    return name;
}

// Writes the name into playername.txt
inline void savePlayerName(const std::string &name)
{
    std::ofstream file("playername.txt");
    if(file)
        file << name << "\n";
}

// The name of this player, loaded from the file when the game starts
inline std::string gPlayerName = loadPlayerName();

extern bool gTypingText;  // lives in GsApp.cpp


#include <base/interface/StringUtils.h>
#include <base/interface/FindFile.h>


struct SelectionEvent : CEvent
{
    virtual ~SelectionEvent();

    SelectionEvent(const int option) :
        mSelection(option) {}

    int mSelection;
};

// Invoked when New Game -> Players selected
struct NewGamePlayersEvent : SelectionEvent
{
    virtual ~NewGamePlayersEvent();

    NewGamePlayersEvent(const int players) :
        SelectionEvent(players) {}
};



template <class _T>
class CPlayersSelection : public GameMenu
{

public:
    CPlayersSelection(bool numFirst,
                      const Style style,
                      const unsigned int maxPlayers = MAX_PLAYERS,
                      const unsigned int minPlayers = 1) :   // Paso K4-79a: first number of the list
        GameMenu( GsRect<float>(0.25f, 0.35f, 0.5f, 0.3f),
                  style )
    {
        std::string	playerStr;
        for( unsigned int i = minPlayers ; i <= maxPlayers ; i++ )
        {
            if(numFirst)
                playerStr = itoa(i) + " Player";
            else
                playerStr = "Player " + itoa(i);

            GameButton *button = new GameButton( playerStr, new _T(i), style );

            mpButtonList.push_back( button );
            mpMenuDialog->add( mpButtonList.back() );
            mpMenuDialog->fit();
        }

        mpMenuDialog->setSelection(0);
    }

    std::list<GameButton*> mpButtonList;
};

#include "widgets/NumberControl.h"
#include <base/GsEventContainer.h>

extern int FRAG_LIMIT;     // lives in CPlayGameLevel.cpp
extern int gTimeLimitMin;  // lives in CPlayGameLevel.cpp
extern bool gMonsters;     // Paso 124: lives in CVorticonMapLoader.cpp
extern bool gSuicidePenalty;  // Paso 129: lives in CPlayGameLevel.cpp
extern int gItemRespawnMs;  // Paso 131: lives in CPlayerItems.cpp
extern int gStartAmmo;  // Paso 133: lives in CPlayGameLevel.cpp
extern Uint32 PROTECT_TIME_MS;  // Paso 136: lives in CPlayGameLevel.cpp
extern int gDMLives;  // Paso 138: lives in CPlayGameLevel.cpp
extern bool gTeams;  // Paso 141: lives in CPlayGameLevel.cpp
int NetTest_GetServerStartResult();     // Paso RUN1: lives in NetTest.cpp (1 = we are hosting)
void NetTest_SetRunAllowed(bool allowed);   // Paso RUN1: lives in NetTest.cpp
bool NetTest_GetRunOption();                // Paso RUN1: lives in NetTest.cpp
extern int gDMLevel;  // Step 96: lives in CPlayGameVorticon.cpp
std::vector<int> NetTest_ListLevels();  // Step 95: lives in NetTest.cpp

#include <list>
#include <vector>
#include <algorithm>

// Step 96: the level numbers as text for the MAP option ("17", "20"...). Never empty.
inline std::list<std::string> DMMapOptions()
{
    std::list<std::string> options;
    for (int lv : NetTest_ListLevels())
        options.push_back(std::to_string(lv));
    if (options.empty())
        options.push_back("17");
    return options;
}

// Deathmatch settings: kills and minutes, then START
class CDeathmatchSettings : public GameMenu
{
public:
    CDeathmatchSettings(const Style style) :
        GameMenu( GsRect<float>(0.25f, 0.3f, 0.5f, 0.35f), style )
    {
        // Text, minimum, maximum, step, starting value
        const auto mapOptions = DMMapOptions();  // Step 96
        auto pMap = mpMenuDialog->add( new ComboSelection( "MAP", mapOptions, style ) );  // Step 96
        auto pKills   = mpMenuDialog->add( new NumberControl( "KILLS", 0, 100, 1, 10, false, style ) );
        auto pMinutes = mpMenuDialog->add( new NumberControl( "MINUTES", 0, 60, 1, 0, false, style ) );
        auto pMonsters = mpMenuDialog->add( new ComboSelection( "MONSTERS", {"OFF", "ON"}, style ) );  // Paso 125
        auto pSuicide = mpMenuDialog->add( new ComboSelection( "SUICIDE PENALTY", {"ON", "OFF"}, style ) );  // Paso 129
        auto pItems = mpMenuDialog->add( new ComboSelection( "RESPAWN", {"FAST", "NORMAL", "OFF"}, style ) );  // Paso 131
        auto pAmmo = mpMenuDialog->add( new ComboSelection( "START AMMO", {"5", "10", "99"}, style ) );  // Paso 133
        auto pShield = mpMenuDialog->add( new ComboSelection( "SHIELD TIME", {"0", "2", "3", "5"}, style ) );  // Paso 136: seconds
        auto pLives = mpMenuDialog->add( new ComboSelection( "LIVES", {"OFF", "1", "3", "5", "9"}, style ) );  // Paso 138 + 116u
        auto pTeams = mpMenuDialog->add( new ComboSelection( "TEAMS", {"OFF", "ON"}, style ) );  // Paso 141
        // Paso RUN1: only when hosting: without network everybody can run
        std::shared_ptr<ComboSelection> pRun;
        if (NetTest_GetServerStartResult() == 1)
        {
            pRun = mpMenuDialog->add( new ComboSelection( "RUN KEY", {"OFF", "ON"}, style ) );
            pRun->setSelection(NetTest_GetRunOption() ? "ON" : "OFF");
        }

        mpMenuDialog->add( new GameButton( "START",
            [pMap, pKills, pMinutes, pMonsters, pSuicide, pItems, pAmmo, pShield, pLives, pTeams, pRun]()
            {
                if (pRun)   // Paso RUN1
                    NetTest_SetRunAllowed(pRun->getSelection() == "ON");
                gDMLevel = std::stoi(pMap->getSelection());  // Step 96: "20" -> 20
                FRAG_LIMIT    = pKills->getSelection();
                gTimeLimitMin = pMinutes->getSelection();
                gMonsters     = (pMonsters->getSelection() == "ON");  // Paso 125
                gSuicidePenalty = (pSuicide->getSelection() == "ON");  // Paso 129
                const std::string items = pItems->getSelection();  // Paso 131
                gItemRespawnMs = (items == "FAST") ? 10000 : (items == "OFF") ? 0 : 20000;
                gStartAmmo = std::stoi(pAmmo->getSelection());  // Paso 133: "10" -> 10
                PROTECT_TIME_MS = (Uint32)std::stoi(pShield->getSelection()) * 1000;  // Paso 136: "5" -> 5000 ms
                const std::string lives = pLives->getSelection();  // Paso 138
                gDMLives = (lives == "OFF") ? 0 : std::stoi(lives);
                gTeams = (pTeams->getSelection() == "ON");  // Paso 141
                gEventManager.add( new StartNewGameEvent(NORMAL, -1, true) );
            },
            style ) );

        // Show 0 from the start instead of "?"
        {   // Step 96: start on the last map used (17 the first time), if it exists here
            const std::string want = std::to_string(gDMLevel);
            const bool has = std::find(mapOptions.begin(), mapOptions.end(), want) != mapOptions.end();
            pMap->setSelection(has ? want : mapOptions.front());
        }
        // Paso 502b: start on the game's current values (launch arguments or the last game)
        pKills->setSelection(FRAG_LIMIT);
        pMinutes->setSelection(gTimeLimitMin);
        pMonsters->setSelection(gMonsters ? "ON" : "OFF");
        pSuicide->setSelection(gSuicidePenalty ? "ON" : "OFF");
        pItems->setSelection(gItemRespawnMs == 10000 ? "FAST" : (gItemRespawnMs == 0 ? "OFF" : "NORMAL"));
        pAmmo->setSelection(std::to_string(gStartAmmo));
        pShield->setSelection(std::to_string(PROTECT_TIME_MS / 1000));
        pLives->setSelection(gDMLives == 0 ? "OFF" : std::to_string(gDMLives));
        pTeams->setSelection(gTeams ? "ON" : "OFF");

        mpMenuDialog->fit();
        mpMenuDialog->setSelection(0);
    }
};

extern bool gMenuDeathmatch;  // lives in CPlayGameLevel.cpp
int NetTest_GetNeededPlayers();                  // Paso 231: lives in NetTest.cpp
void NetTest_Notice(const std::string& text);    // Paso 231: lives in NetTest.cpp
extern int gCoopLives;  // Paso 116n: lives in CPlayGameVorticon.cpp
void NetTest_SetCheatsAllowed(bool allowed);   // Paso K4-43d: lives in NetTest.cpp
bool NetTest_GetCheatsOption();                // Paso K4-43d: lives in NetTest.cpp
bool NetTest_OnlyDeathmatch();                 // Paso K4-78a: lives in NetTest.cpp
int NetTest_GetServerStartResult();            // Paso K4-79a: lives in NetTest.cpp (1 = we are hosting)

// Paso K4-79a: online there must be a Keen for somebody else: the list starts at 2. Without network, 1 is for playing alone
inline unsigned int MinPlayersToChoose()
{
    return (NetTest_GetServerStartResult() == 1) ? 2 : 1;
}

// New Game: choose CO-OP or DEATHMATCH, then the number of players
class CGameModeSelection : public GameMenu
{
public:
    CGameModeSelection(const Style style) :
         GameMenu( GsRect<float>(0.25f, 0.3f, 0.5f, 0.35f), style )
    {
        // Paso 116n: lives for the CO-OP campaign
        auto pCoopLives = mpMenuDialog->add( new ComboSelection( "CO-OP LIVES", {"1", "2", "3", "4", "5", "9"}, style ) );
        pCoopLives->setSelection(std::to_string(gCoopLives));
        // Paso K4-43d: CO-OP cheats (F10 in Keen 4-6, codes in Keen 1-3) for everybody, or for nobody
        auto pCheats = mpMenuDialog->add( new ComboSelection( "CHEATS", {"OFF", "ON"}, style ) );
        pCheats->setSelection(NetTest_GetCheatsOption() ? "ON" : "OFF");
        // Paso RUN1: only when hosting: without network everybody can run
        std::shared_ptr<ComboSelection> pRun;
        if (NetTest_GetServerStartResult() == 1)
        {
            pRun = mpMenuDialog->add( new ComboSelection( "RUN KEY", {"OFF", "ON"}, style ) );
            pRun->setSelection(NetTest_GetRunOption() ? "ON" : "OFF");
        }
        const bool onlyDM = NetTest_OnlyDeathmatch();   // Paso K4-78a: these maps can't be played in CO-OP
        auto pCoop = mpMenuDialog->add( new GameButton( onlyDM ? "CO-OP: DM MAPS ONLY" : "CO-OP",
            [style, pCoopLives, pCheats, pRun]()
            {
                if (NetTest_OnlyDeathmatch())   // Paso K4-78a
                    return;  // Stay in this menu
                gCoopLives = std::stoi(pCoopLives->getSelection());  // Paso 116n: "5" -> 5
                NetTest_SetCheatsAllowed(pCheats->getSelection() == "ON");  // Paso K4-43d
                if (pRun)   // Paso RUN1
                    NetTest_SetRunAllowed(pRun->getSelection() == "ON");
                // Paso 231: CO-OP is max 4 players; never kick anyone already connected
                if (NetTest_GetNeededPlayers() > 4)
                {
                    NetTest_Notice("CO-OP max 4 players. Use DEATHMATCH");
                    return;  // Stay in this menu
                }
                gMenuDeathmatch = false;
                gEventManager.add( new OpenMenuEvent( new CPlayersSelection<NewGamePlayersEvent>(true, style, 4, MinPlayersToChoose()) ) );
            },
            style ) );
            
        mpMenuDialog->add( new GameButton( "DEATHMATCH",
            [style]()
            {
                gMenuDeathmatch = true;
                gEventManager.add( new OpenMenuEvent( new CPlayersSelection<NewGamePlayersEvent>(true, style, MAX_PLAYERS, MinPlayersToChoose()) ) );
            },
            style ) );

        if (onlyDM)   // Paso K4-78a: these three rows are for CO-OP: gray
        {
            pCoop->enable(false);
            pCoopLives->enable(false);
            pCheats->enable(false);
            if (pRun)
                pRun->enable(false);   // Paso RUN1: the DEATHMATCH menu has its own
        }

        mpMenuDialog->fit();
        mpMenuDialog->setSelection((onlyDM ? 3 : 2) + (pRun ? 1 : 0));   // Paso K4-43d: CO-OP (CHEATS is a new row above it); 3 = DEATHMATCH
    }
};

class CDifficultySelection : public GameMenu
{

public:
    CDifficultySelection(const Style style) :
        GameMenu( GsRect<float>(0.25f, 0.2f, 0.5f, 0.5f), style )
    {
        mpMenuDialog->add( new GameButton( "EASY", new StartNewGameEvent(EASY), style ) );
        mpMenuDialog->add( new GameButton( "NORMAL", new StartNewGameEvent(NORMAL), style ) );
        mpMenuDialog->add( new GameButton( "HARD", new StartNewGameEvent(HARD), style ) );
        mpMenuDialog->add( new GameButton( "EXPERT", new StartNewGameEvent(EXPERT), style ) );
        mpMenuDialog->add( new GameButton( "NINJA", new StartNewGameEvent(NINJA), style ) );
        mpMenuDialog->add( new GameButton( "ELITE", new StartNewGameEvent(ELITE), style ) );
        
        setMenuLabel("NEWGAMELABEL");

        mpMenuDialog->setSelection(1);

        mpMenuDialog->fit();
    }
};


class CPlayerSpriteVarSelection : public GameMenu
{
public:
    CPlayerSpriteVarSelection(const Style style);

    void changeEvent();

    // Processes the stuff that the menus have in common
    void ponder(const float deltaT) override;

private:

    std::shared_ptr<GsBitmapBox> mpBmpBox;

    std::vector< std::shared_ptr<GsBitmap> > mpPlayerBmpVec;

    std::map<std::string, int> mIdMap;

    int mCurIdx = 0;

    std::shared_ptr<GameButton> mpGameButton;
    std::shared_ptr<GameButton> mpChangeButton;

};

#include <map>
#include <base/CInput.h>
#include <widgets/GsText.h>
#include <graphics/GsGraphics.h>   // Paso K4-66d

int NetKeen_GetMySkin();                  // Paso K4-66b: lives in CEGAGraphicsGalaxy.cpp
void NetKeen_SetMySkin(const int skin);   // Paso K4-66b: lives in CEGAGraphicsGalaxy.cpp
int NetKeen_GetLocalSkin(const int player);                    // Paso SKN2: lives in CEGAGraphicsGalaxy.cpp
void NetKeen_SetLocalSkin(const int player, const int skin);   // Paso SKN2: lives in CEGAGraphicsGalaxy.cpp
bool NetTest_IsOffline();                                      // Paso SKN2: lives in NetTest.cpp

bool K4_GetShowNames();                   // Paso K4-75a: lives in CMapPlayGalaxy.cpp
void K4_SetShowNames(const bool show);    // Paso K4-75a: lives in CMapPlayGalaxy.cpp
bool K4_GetUpDownView();                  // Paso CAM3: lives in CMapPlayGalaxy.cpp
void K4_SetUpDownView(const bool move);   // Paso CAM3: lives in CMapPlayGalaxy.cpp
bool K4_GetClassicMotion();                     // Paso FPS1: lives in CMapPlayGalaxy.cpp
void K4_SetClassicMotion(const bool classic);   // Paso FPS1: lives in CMapPlayGalaxy.cpp

// Paso K4-66b: names of the characters, in the same order as the drawings (0-11)
inline const std::vector<std::string>& SkinNames()
{
    static const std::vector<std::string> names =
        {"KEEN", "LINDSEY", "ALIEN", "MORTIMER", "VORTICON", "COUNCIL", "HELPER", "DREAMS",
         "MCMIRE", "ELITE", "NINJA", "MOM"};   // Paso K4-75d
    return names;
}

// Paso K4-66d: the box of the nickname. In Keen 4-6 it draws the name in the middle of the frame, not at its top
class CNameBox : public InputText
{
public:
    using InputText::InputText;

    void processRender(const GsRect<float> &RectDispCoordFloat) override
    {
        if(mStyle == Style::GALAXY && gGraphics.getNumLegacyFonts() > 1)
        {
            GsRect<float> box = getRect();
            box.transform(RectDispCoordFloat);
            const float letterHeight = float(gGraphics.getFontLegacy(1).getPixelTextHeight());

            if(box.dim.y > letterHeight)
            {
                const float top = (box.dim.y - letterHeight) / (2.0f * box.dim.y);
                mTextWidget.setRect( GsRect<float>(0.0f, top, 1.0f, 1.0f - top) );
            }
        }

        // Paso K1-12: Keen 1-3: the blue ball takes 24 pixels on the left. Leave the same on the right, so the name is in the middle
        const float ball = 24.0f;
        if(mStyle == Style::VORTICON && RectDispCoordFloat.dim.x > 3.0f * ball)
        {
            const float width = RectDispCoordFloat.dim.x;
            mTextWidget.setRect( GsRect<float>(0.0f, 0.0f, (width - 2.0f * ball) / (width - ball), 1.0f) );
        }

        InputText::processRender(RectDispCoordFloat);
    }
};

// Paso SKN2: LOCAL SKINS: the characters of the players 2 to 8 when everybody plays on this computer
class CLocalSkinsMenu : public GameMenu
{
public:
    CLocalSkinsMenu(const Style style) :
        GameMenu( GsRect<float>(0.25f, 0.3f, 0.5f, 0.35f), style )
    {
        const auto &names = SkinNames();
        for(int player = 1 ; player < 8 ; player++)
        {
            auto pSkin = mpMenuDialog->add( new ComboSelection(
                                                "PLAYER " + std::to_string(player + 1),
                                                std::list<std::string>(names.begin(), names.end()),
                                                style ) );
            pSkin->setSelection( names[NetKeen_GetLocalSkin(player)] );
            mSkins.push_back(pSkin);
        }

        mpMenuDialog->fit();
        mpMenuDialog->setSelection(0);
    }

    // Every frame: use the characters shown in the menu (does nothing if they are the same)
    void ponder(const float deltaT) override
    {
        GameMenu::ponder(deltaT);

        const auto &names = SkinNames();
        for(size_t i = 0 ; i < mSkins.size() ; i++)
        {
            const auto it = std::find(names.begin(), names.end(), mSkins[i]->getSelection());
            if(it != names.end())
                NetKeen_SetLocalSkin( int(i) + 1, int(it - names.begin()) );
        }
    }

private:
    std::vector< std::shared_ptr<ComboSelection> > mSkins;   // the first one is player 2
};

// PLAYER SETUP: here the player writes their name (step 61a)
class CPlayerSetupMenu : public GameMenu
{
public:
    CPlayerSetupMenu(const Style style) :
        GameMenu( GsRect<float>(0.1f, 0.35f, 0.8f, 0.3f), style )
    {
        // A box that shows the current name
        // Paso K4-66d: a lower box in Keen 4-6, with the name in the middle
        const bool galaxyStyle = (style == Style::GALAXY);
        mpInput = mpMenuDialog->add( new CNameBox(
                                            gPlayerName,
                                            GsRect<float>(0.0f, galaxyStyle ? 0.25f : 0.3f, 1.0f, galaxyStyle ? 0.17f : 0.33f),
                                            0,
                                            style ) );

        // First Enter on the box: start writing
        mpInput->setActivationEvent([this]()
        {
            mpInput->setReleased(false);
            startTyping();
        });
        // Title above the box
        auto title = mpMenuDialog->add( new GsText(
                                            "ENTER YOUR NICKNAME:",
                                            GsRect<float>(0.0f, galaxyStyle ? 0.07f : 0.15f, 1.0f, 0.2f),
                                            0 ) );
        title->enableCenteringH(true);

        // Paso K4-66b: the character, only in Keen 4 (Enter = next one)
        if(gBehaviorEngine.getEpisode() >= 4)
        {
            const auto &names = SkinNames();
            mpSkin = mpMenuDialog->add( new ComboSelection(
                                            "SKIN",
                                            std::list<std::string>(names.begin(), names.end()),
                                            style ) );
            mpSkin->setRect( GsRect<float>(0.1f, 0.43f, 0.8f, 0.1f) );   // Paso FPS1: five rows, 0.1 each
            mpSkin->setSelection( names[NetKeen_GetMySkin()] );
        }

        // Paso K4-75a: names over the other Keens, only in Keen 4-6 (Enter = change)
        if(gBehaviorEngine.getEpisode() >= 4 && gBehaviorEngine.getEpisode() <= 6)
        {
            mpNames = mpMenuDialog->add( new ComboSelection( "NAMES", {"ON", "OFF"}, style ) );
            mpNames->setRect( GsRect<float>(0.1f, 0.53f, 0.8f, 0.1f) );
            mpNames->setSelection( K4_GetShowNames() ? "ON" : "OFF" );

            // Paso CAM3: Deathmatch: UP and DOWN also move the view
            mpUpDown = mpMenuDialog->add( new ComboSelection( "UP/DOWN VIEW", {"OFF", "ON"}, style ) );
            mpUpDown->setRect( GsRect<float>(0.1f, 0.63f, 0.8f, 0.1f) );
            mpUpDown->setSelection( K4_GetUpDownView() ? "ON" : "OFF" );

            // Paso SKN2: characters of the players 2 to 8 of this computer (online each one chooses its own)
            auto pLocal = mpMenuDialog->add( new GameButton( "LOCAL SKINS",
                [style]() { gEventManager.add( new OpenMenuEvent( new CLocalSkinsMenu(style) ) ); },
                style ) );
            pLocal->setRect( GsRect<float>(0.1f, 0.73f, 0.8f, 0.1f) );
            pLocal->enable( NetTest_IsOffline() );
        }

        // Paso FPS2: draw as few pictures per second as the original in DOS (only what this player sees)
        const int classicFPS = int( ClassicFPS( int(gBehaviorEngine.getEpisode()) ) );
        if(classicFPS > 0)
        {
            mpClassic = mpMenuDialog->add( new ComboSelection( std::to_string(classicFPS) + " FPS (DOS)", {"OFF", "ON"}, style ) );
            mpClassic->setRect( GsRect<float>(0.1f, galaxyStyle ? 0.83f : 0.75f, 0.8f, 0.1f) );
            mpClassic->setSelection( K4_GetClassicMotion() ? "ON" : "OFF" );
        }

        mpMenuDialog->setSelection(0);
    }

    // When this menu closes, turn off the "typing" sign
    ~CPlayerSetupMenu()
    {
        gTypingText = false;
    }

    // While writing, the menu ignores its normal keys
    void sendEvent(std::shared_ptr<CEvent> &command)
    {
        if(mTyping)
            return;

        mpMenuDialog->sendEvent(command);
    }

    // Runs every frame
    void ponder(const float deltaT) override
    {
        GameMenu::ponder(deltaT);

        gTypingText = mTyping;

        // Paso K4-66b: use the character shown in the menu (does nothing if it is the same)
        if(mpSkin)
        {
            const auto &names = SkinNames();
            const auto it = std::find(names.begin(), names.end(), mpSkin->getSelection());
            if(it != names.end())
                NetKeen_SetMySkin( int(it - names.begin()) );
        }

        // Paso K4-75a: use what the NAMES option shows (does nothing if it is the same)
        if(mpNames)
            K4_SetShowNames( mpNames->getSelection() == "ON" );

        // Paso CAM3: the same with UP/DOWN VIEW
        if(mpUpDown)
            K4_SetUpDownView( mpUpDown->getSelection() == "ON" );

        // Paso FPS1: the same with the classic motion
        if(mpClassic)
            K4_SetClassicMotion( mpClassic->getSelection() == "ON" );

        if(!mTyping)
            return;

        // Letters A-Z
        for(int k = KA ; k <= KZ ; k++)
        {
            if(keyHit(k))
                addChar( char('A' + (k - KA)) );
        }

        // Numbers 0-9
        for(int k = KNUM0 ; k <= KNUM9 ; k++)
        {
            if(keyHit(k))
                addChar( char('0' + (k - KNUM0)) );
        }

        // Backspace: erase the last letter
        if(keyHit(KBCKSPCE) && !mBuffer.empty())
        {
            mBuffer.pop_back();
            showBuffer();
        }

        // Enter: finish and remember the name
        if(keyHit(KENTER))
        {
            mTyping = false;
            gTypingText = false;
            if(mBuffer.empty())
                mBuffer = "PLAYER";
            gPlayerName = mBuffer;
            savePlayerName(gPlayerName);
            mpInput->setText(gPlayerName);
        }
    }

private:

    void startTyping()
    {
        mTyping = true;
        mBuffer.clear();
        mLastHeld.clear();
        mLastHeld[KENTER] = true;  // ignore the same Enter that opened the box
        showBuffer();
    }

    void addChar(const char c)
    {
        if(mBuffer.size() >= 12)   // max 12 letters
            return;
        mBuffer.push_back(c);
        showBuffer();
    }

    // Shows what you wrote, with a _ as cursor
    void showBuffer()
    {
        // Paso K1-12: Keen 1-3: a space on the left weighs the same as the _, so the name does not move when you finish
        const bool vorticon = gBehaviorEngine.getEpisode() <= 3;
        mpInput->setText((vorticon ? " " : "") + mBuffer + "_");
    }

    // true only in the moment a key goes down (not while it stays down)
    bool keyHit(const int key)
    {
        const bool held = gInput.getHoldedKey(key);
        const bool hit = held && !mLastHeld[key];
        mLastHeld[key] = held;
        return hit;
    }

    std::shared_ptr<InputText> mpInput;
    std::shared_ptr<ComboSelection> mpSkin;   // Paso K4-66b (empty outside Keen 4)
    std::shared_ptr<ComboSelection> mpNames;  // Paso K4-75a (empty outside Keen 4-6)
    std::shared_ptr<ComboSelection> mpUpDown; // Paso CAM3 (empty outside Keen 4-6)
    std::shared_ptr<ComboSelection> mpClassic; // Paso FPS1
    bool mTyping = false;
    std::string mBuffer;
    std::map<int, bool> mLastHeld;
};
extern int gMyTeam;  // Paso 143: lives in NetTest.cpp (0 = RED, 1 = BLUE)
void NetTest_SendMyTeam();  // Paso 300: lives in NetTest.cpp

// Paso 143: choose your team for team Deathmatch
class CTeamSelection : public GameMenu
{
public:
    CTeamSelection(const Style style) :
        GameMenu( GsRect<float>(0.25f, 0.35f, 0.5f, 0.3f), style )
    {
        mpRed = mpMenuDialog->add( new GameButton( "RED",
            []() { gMyTeam = 0; NetTest_SendMyTeam(); gEventManager.add( new CloseMenuEvent(true) ); }, style ) );
        mpBlue = mpMenuDialog->add( new GameButton( "BLUE",
            []() { gMyTeam = 1; NetTest_SendMyTeam(); gEventManager.add( new CloseMenuEvent(true) ); }, style ) );

        mpMenuDialog->fit();
        mpMenuDialog->setSelection(gMyTeam);  // The cursor starts on your current team
    }

    // Paso 302: every frame, put the * on the current team (only redraws when it changes)
    void ponder(const float deltaT) override
    {
        GameMenu::ponder(deltaT);
        if (mShownTeam != gMyTeam)
        {
            mShownTeam = gMyTeam;
            mpRed->setText(gMyTeam == 0 ? "RED *" : "RED");
            mpBlue->setText(gMyTeam == 1 ? "BLUE *" : "BLUE");
        }
    }

private:
    std::shared_ptr<GameButton> mpRed;
    std::shared_ptr<GameButton> mpBlue;
    int mShownTeam = -1;  // Team the * is on right now (-1 = not drawn yet)
};

#endif /* SELECTIONMENU_H_INCLUDED */
