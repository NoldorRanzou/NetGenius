/*
 * CMainMenu.cpp
 *
 *  Created on: 19.02.2012
 *      Author: gerstrong and pizza2004
 */

#include "MainMenu.h"
#include <base/CInput.h>
#include <base/GsApp.h>
#include <widgets/GsMenuController.h>


#include "SettingsMenu.h"
#include "SelectionMenu.h"
#include "LoadMenu.h"
#include "SaveMenu.h"
#include "achievementmenu.h"
#include "QuitMenu.h"
#include "RoomMenu.h"   // Paso SALA8
#include "engine/core/CBehaviorEngine.h"
#include "fileio/CSaveGameController.h"

#include "widgets/Button.h"
#include "engine/core/mode/Scene.h"
#include "SelectionMenu.h"
#include "CHelpMenu.h"

// Lets other files (like NetTest.cpp) read this player's name
std::string GetMyPlayerName()
{
    return gPlayerName;
}

// Paso 503a: "-name" launch argument: the name only for this time (playername.txt stays the same).
// Same cleaning as PLAYER SETUP: only A-Z and 0-9, max 12. Small letters become capitals.
void SetMyPlayerNameFromLaunch(const std::string& raw)
{
    std::string name;
    for (char c : raw)
    {
        if (c >= 'a' && c <= 'z')
            c = char(c - 'a' + 'A');
        const bool okChar = (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
        if (okChar && name.size() < 12)
            name.push_back(c);
    }
    if (!name.empty())  // Nothing valid: keep the saved name
        gPlayerName = name;
}

// Lives in NetTest.cpp: 2 = we are a client connected to a host
int NetTest_GetClientStatus();
void NetTest_StopClient();   // Paso K4-53b: lives in NetTest.cpp
extern bool DEATHMATCH;  // Lives in CPlayGameLevel.cpp: current game mode

void MainMenu::createGameMenu( const bool openedGamePlay, 
                               const Style style,
                               const bool singlePlayer,
                               const std::string_view &engineName )
{
    GsButton *button = nullptr;

    if(singlePlayer)
    {
        gBehaviorEngine.setNumPlayers(1);

        button = new GameButton( "New Game",
                                 new NewGamePlayersEvent(1), style );
    }
    else
    {
        button = new GameButton( "New Game",
                 new OpenMenuEvent(
                    new CGameModeSelection(style) ), style );
    }

	mpMenuDialog->add( button );
    
    // Online client: only the host can start a new game
    const bool isOnlineClient = (NetTest_GetClientStatus() == 2);
    if (isOnlineClient)
        button->enable(false);
        
    // Online (host or client): the clients would not get the loaded map
    const bool canSaveLoad = CSaveGameController::isAllowed();

    // Deathmatch running: saving or loading makes no sense
    const bool inDeathmatch = openedGamePlay && DEATHMATCH;

	// TODO: Some items are still disabled, because those are not yet implemented in Galaxy

    auto loadButton =
            mpMenuDialog->add( new GameButton( "Load",
                                               new OpenMenuEvent( new CLoadMenu(style) ),
                                               style ) );
    loadButton->enable(canSaveLoad && !inDeathmatch);

    auto saveButton =
            mpMenuDialog->add( new GameButton( "Save",
                                               new OpenMenuEvent( new CSaveMenu(style) ),
                                               style ) );
    saveButton->enable(openedGamePlay && canSaveLoad && !inDeathmatch);

    mpMenuDialog->add(new GameButton( "Configure",
                                             new OpenMenuEvent( new SettingsMenu(style, engineName) ),
                                             style) );
                                             
    mpMenuDialog->add(new GameButton( "Player Setup",
                                      new OpenMenuEvent( new CPlayerSetupMenu(style) ),
                                      style) );
    mpMenuDialog->add(new GameButton( "Team",  // Paso 301: the team menu shows the current one
                                      new OpenMenuEvent( new CTeamSelection(style) ),
                                      style) );  // Paso 143                                 
    if (NetTest_IsRoomOpen())   // Paso SALA8: host: the code of the room
        mpMenuDialog->add(new GameButton( "Room",
                                          new OpenMenuEvent( new CRoomMenu(style) ),
                                          style) );

    if(style == Style::VORTICON || style == Style::NONE)
    {
        GsButton *highscoreButton = new GameButton( "High Scores",
                                                    new EventHighScores(),
                                                    style);

        mpMenuDialog->add( highscoreButton );
        highscoreButton->enable(true);
    }

/*
    {


        GsButton *infoButton = new GameButton( "Info",
                                               new OpenMenuEvent( new CHelpMenu() ) );
        mpMenuDialog->add( infoButton );
        infoButton->enable(false);
    }*/

    if(style == Style::GALAXY)
    {

        mpMenuDialog->add(
                    new GameButton( "Achievements",
                                    new OpenMenuEvent(
                                        new AchievementMenu(0, style) ),
                                    style) );
    }


    if(style == Style::VORTICON || style == Style::NONE)
    {
        mpMenuDialog->add(new GameButton( "Info",
                                          new OpenMenuEvent( new CHelpMenu(style) ),
                                          style) );        
    }
    // Paso K4-53b + K4-54b: connected client: leave the server at any moment
    if (isOnlineClient)
    {
        mpMenuDialog->add(new GameButton( "Disconnect",
            [openedGamePlay]()
            {
                NetTest_StopClient();
                gEventManager.add( new CloseAllMenusEvent() );
                if (!openedGamePlay)   // inside a game, the engine leaves the level and opens the menu
                    gEventManager.add( new OpenMainMenuEvent() );
            },
            style ) );
    }

    mpMenuDialog->add(new GameButton( "Quit",
                                      new OpenMenuEvent(
                                          new QuitMenu(openedGamePlay, style) ),
                                      style ) );

    setMenuLabel("MAINMENULABEL");

    mpMenuDialog->fit();
    select(1);
}

void MainMenu::ponder(const float dt)
{
    // If IC_BACK is invoked, make the menu controller close the controller
    if( gInput.getPressedCommand(IC_BACK) )
    {
        gEventManager.add( new CloseMenuEvent(true) );
        return;
    }

    handleInput(dt);

    mpMenuDialog->processLogic();
}

MainMenu::MainMenu( const bool openedGamePlay, 
                    const Style style,
                    const bool singlePlayer,
                    const std::string_view &engineName ) :
GameMenu( GsRect<float>(0.25f, 0.23f, 0.5f, 0.5f),
          style, true)
{   
    createGameMenu(openedGamePlay, style, singlePlayer, engineName);
}

