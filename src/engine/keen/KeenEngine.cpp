#include <base/GsEvent.h>
#include <base/GsLogging.h>
#include <widgets/GsMenuController.h>

#include "KeenEngine.h"
#include "../CGameLauncher.h"
#include <fileio/ResourceMgmt.h>
#include "fileio/CSaveGameController.h"
#include "fileio/KeenFiles.h"

#include <base/audio/music/CMusic.h>
#include <base/CInput.h>
#include <base/video/CVideoDriver.h>

int NetTest_GetServerStartResult();   // Paso K4-38a: lives in NetTest.cpp (1 = we are hosting)


bool K4_GetClassicMotion();   // Paso FPS2: lives in CMapPlayGalaxy.cpp
bool NetTest_IsDedicated();   // Paso FPS2: lives in NetTest.cpp

// Paso FPS2: pictures per second to draw right now, like in DOS. 0 = draw as always.
// Never in the launcher or in the dedicated server
float K4_ClassicFPSNow()   // the main loop (GsApp.cpp) asks this
{
    if(!K4_GetClassicMotion() || !KeenEngine::isOpen() || NetTest_IsDedicated())
        return 0.0f;

    return ClassicFPS( int(gBehaviorEngine.getEpisode()) );
}


bool NetTest_IsOnline();   // Paso RES1: lives in NetTest.cpp

GsRect<Uint16> KeenEngine::fairResolution(const GsRect<Uint16> &wanted)
{
    if(NetTest_IsOnline())
        return GsRect<Uint16>(0, 0, 320, 200);
    return wanted;
}

void KeenEngine::watchResolution()
{
    if(mEngineLoader.isRunning())
        return;   // wait until everything is loaded

    const auto now = gVideoDriver.getGameResolution();

    if(NetTest_IsOnline())
    {
        const auto fair = fairResolution(now);
        if(now.dim.x == fair.dim.x && now.dim.y == fair.dim.y)
            return;

        mOwnRes = now;
        gVideoDriver.setNativeResolution(fair, 2);
    }
    else if(mOwnRes.dim.x > 0)
    {
        const auto own = mOwnRes;
        mOwnRes = GsRect<Uint16>(0, 0, 0, 0);
        gVideoDriver.setNativeResolution(own, 2);
    }
    else
        return;

    onResolutionChanged();
    gMenuController.updateGraphics();
    gVideoDriver.setRefreshSignal(true);
}

KeenEngine::~KeenEngine()
{
    mNumOpen--;
    gMusicPlayer.stop();
}

void KeenEngine::switchToGamePlayMode(const int startLevel)
{
    const int episode = static_cast<int>(gBehaviorEngine.getEpisode());

    std::string DataDirectory = gKeenFiles.gameDir;
    gEventManager.add( new GMSwitchToPlayGameMode( episode,
                                                   DataDirectory,
                                                   startLevel ) );
}



bool KeenEngine::start()
{
    CExeFile &ExeFile = gKeenFiles.exeFile;

    if(!ExeFile.isLuaScript())
    {
        const int version = ExeFile.getEXEVersion();

        gLogging.ftextOut("Commander Keen Episode %d (Version %d.%d) was detected.<br>", mEp, version/100, version%100);

        if( ExeFile.getHeaderData() == nullptr)
        {
            gLogging.textOut(FONTCOLORS::RED, "KeenEngine::loadResources: Could not load data from the EXE File<br>");
            gEventManager.add(new GMSwitchToGameLauncher() );
            return false;
        }

        gBehaviorEngine.setDemo(ExeFile.isDemo());
    }
    else
    {
        gLogging << "Commander Keen Lua based executable detected!<br>";
    }


    gKeenFiles.setupFilenames(mEp);

    if(!loadGamefileNames())
    {
        return false;
    }

    gBehaviorEngine.setEpisode(mEp);

    auto &&eng = gVideoDriver.mpVideoEngine;

    if(!eng)
    {
        gLogging << "Broken Video Engine!!<br>";
        return false;
    }

    // Load the Resources
    if( !loadResources( LOADALL ) )
    {
        return false;
    }

    return true;
}

void KeenEngine::pumpEvent(const std::shared_ptr<CEvent> &evPtr)
{
    GameEngine::pumpEvent(evPtr);

    if( const std::shared_ptr<StartNewGameEvent> pStart =
        std::dynamic_pointer_cast<StartNewGameEvent>(evPtr) )
    {
        gBehaviorEngine.mDifficulty = pStart->mDifficulty;
        extern bool DEATHMATCH;
        DEATHMATCH = pStart->mDeathmatch;  // Menu choice: Coop or Deathmatch
        switchToGamePlayMode(pStart->mStartLevel);
        return;
    }
}

void KeenEngine::ponder(const float deltaT)
{
    if(gMenuController.active())
    {
        // Paso K4-38a: online host in Keen 4-6: the game goes on behind our menu (the clients need it)
        if (NetTest_GetServerStartResult() == 1 && mOpenedGamePlay)   // Paso K4-38e + K4-48f7: only inside a game (not the title/intro)
            GameEngine::ponder(deltaT);
        return;
    }

    GameEngine::ponder(deltaT);

    if(!mpScene)
        return;

    if( gMusicPlayer.paused())
    {
        gMusicPlayer.play();
    }

    // Did the player press the quit/back button
    if( gInput.getPressedCommand(IC_BACK) )
    {
        if( gMenuController.empty() ) // If no menu is open, open the main menu
        {
            openMainMenu();
        }
    }
}



