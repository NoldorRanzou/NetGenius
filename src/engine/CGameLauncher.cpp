/*
 * CGameLauncher.cpp
 *
 *  Created on: 22.09.2009
 *      Author: gerstrong
 */

#include "CGameLauncher.h"
#include "updatecheck.h"   // Paso UPD2
#include "updateinstall.h" // Paso UPD3
#include <base/GsLogging.h>
#include <base/video/CVideoDriver.h>
#include <base/CInput.h>
#include <base/PointDevice.h>
#include <base/InputEvents.h>
#include <base/GsApp.h>
#include <widgets/GsTextSelectionList.h>
#include <widgets/GsBanner.h>
#include <widgets/GsButton.h>
#include <widgets/GsText.h>

#include <graphics/GsGraphics.h>
#include <base/interface/FindFile.h>
#include <base/interface/StringUtils.h>
#include <base/audio/Audio.h>
#include <base/GsArguments.h>

#include <widgets/GsMenuController.h>

#include "core/VGamepads/vgamepadsimple.h"
#include "core/mode/Scene.h"
#include "core/menu/SettingsMenu.h"

#include "fileio/CConfiguration.h"
#include "fileio/ResourceMgmt.h"
#include "fileio/KeenFiles.h"
#include "fileio/crc.h"

#include "../version.h"

#include <iostream>
#include <fstream>
#include <SDL_image.h>
#include <algorithm>

#include "keen/vorticon/VorticonEngine.h"
#include "keen/galaxy/GalaxyEngine.h"
#include "keen/dreams/dreamsengine.h"

#ifdef BUILD_COSMOS
#include "cosmos/CosmoEngine.h"
#endif // BUILD_COSMOS

#include <base/interface/property_tree/xml_parser.h>

// Paso 83: Network functions (defined in NetTest.cpp)
int NetTest_GetServerGameEpisode();
std::string NetTest_GetServerGameFolder();  // Paso 86
extern bool gNetGameReady;  // Paso 91b: lives in NetTest.cpp
int NetTest_GetClientStatus();          // Paso 187b: lives in NetTest.cpp
std::string NetTest_GetRejectReason();  // Paso 187b
void NetTest_StopClient();              // Paso 187b
bool NetTest_IsOffline();               // Paso UPD2: lives in NetTest.cpp
bool NetTest_IsDedicated();              // Paso UPD5
std::string NetTest_GetServerIp();      // Paso UPD4: lives in NetTest.cpp
std::string NetTest_GetConnectText();   // Paso SALA4
bool NetTest_IsRoomError();             // Paso SALA4
bool NetTest_IsRoomOpen();              // Paso SALA7
bool NetTest_IsRoomPublic();            // Paso SALA7
std::string NetTest_GetRoomCode();      // Paso SALA7
std::string NetTest_GetCfgGame();       // Paso 115d: lives in NetTest.cpp
static std::string sNetAutoLaunched;  // Paso 89: server game we auto started, like "1|keen1dm" ("" = none)
void NetTest_DownloadServerFolder();     // Paso 412b: lives in NetTest.cpp
int NetTest_GetFolderState();            // Paso 412b
std::string NetTest_GetFolderTarget();   // Paso 412b
std::string NetTest_GetFolderText();     // Paso 412b
void NetTest_CancelFolderDownload();     // Paso 412e
static bool sNetFolderWait = false;      // Paso 412b: true while the server's folder downloads

/// Main Class implementation
GameLauncher::GameLauncher() :
mLauncherDialog(CGUIDialog(GsRect<float>(0.1f, 0.1f, 0.8f, 0.85f),
                           CGUIDialog::FXKind::EXPAND)),
mGameScanner()
{}

GameLauncher::~GameLauncher()
{
    if(!NetTest_IsDedicated())   // Paso UPD5: a server goes on looking for updates while the game runs
        Update_Cancel();   // Paso UPD2
}

struct ExecutableListFiller
{
    std::set<std::string> list;

    bool operator() (const std::string& filename) {
        std::string ext = GetFileExtension(filename);
        if ( stringcaseequal(ext, "exe") ||
             stringcaseequal(ext, "lua") )
        {
            list.insert(stringtolower(filename));
        }

        return true;
    }
};


#include "gamelauncher.menu.h"

bool buildWidgets(CGUIDialog &dlg)
{
    // Create an empty property tree object
    using GsKit::ptree;
    ptree pt;

    try
    {
        // Load the XML file into the property tree. If reading fails
        // (cannot open file, parse error), an exception is thrown.
        read_xml(gamelauncher_menu, gamelauncher_menu_len, pt);

        gLogging << "Build Widgets." << CLogFile::endl;

        return buildDialogWidgetsFrom(dlg, pt.get_child("Dialog"));
    }
    catch(std::exception const& ex)
    {
        gLogging << "Exception while reading menu node: " << ex.what() << "\n";
        return false;
    }
    catch(...)
    {
        gLogging << "Unknown Exception while reading menu node\n.";
        return false;
    }
}

////
// Initialization Routine
////
bool GameLauncher::setupMenu()
{
    mMustquit      = false;
    mDonePatchSelection = false;
    mChosenGame    = -1;
    mLauncherDialog.initEmptyBackground();
    mSelection      = -1;


    // TODO: Put that scanning into a separate section so we can show a loading menu
    // Scan for games...
    mEntries.clear();

    gLogging.ftextOut("Game Autodetection Started<br>" );

    // Process any custom labels
    getLabels();

    bool gamesDetected = false;

    // Scan VFS DIR_ROOT for exe's
    gamesDetected |= scanExecutables(DIR_ROOT);
    mGameScanner.setPermilage(100);

    // Recursivly scan into DIR_GAMES subdir's for exe's
    gamesDetected |= scanSubDirectories(DIR_GAMES,
                                        DEPTH_MAX_GAMES,
                                        200, 900);

    // Save any custom labels
    putLabels();

    const auto openSettingsMenuEvent = [&]()
    {
        mLauncherDialog.enable(false);
        gEventManager.add( new OpenMenuEvent(
                               new SettingsMenu(Style::NONE, "Launcher") ) );
    };

    REGISTER_EV_FUNC(openSettingsMenuEvent);

    #ifdef DOWNLOADER
    const auto GMDownloadDlgOpen = [&]()
    {
        mDownloadGui.setupDownloadDialog();
    };

    REGISTER_EV_FUNC(GMDownloadDlgOpen);
    #endif // DOWNLOADER

    // Build widgets.
    try
    {
        if(!buildWidgets(mLauncherDialog))
            return false;
    }
    catch(...)
    {
        return false;
    }

    // Set the right references coming from the GsWidgets system
    mLauncherDialog.passTagToRef("currentBitmapBox", mCurrentBmp);
    mLauncherDialog.passTagToRef("GSSelList", mpGSSelList);
    mLauncherDialog.passTagToRef("plusMoreButton", mpPlusMorebutton);

#ifdef DOWNLOADER
    mDownloadGui.setPlusMoreButtonRef(mpPlusMorebutton);
#endif // DOWNLOADER

    mpPlusMorebutton->enable(false);

#ifndef DOWNLOADER
    mpPlusMorebutton->hide();
#endif // DOWNLOADER

    mpGSSelList->setBackgroundColor( GsColor(0xFF, 0xFF, 0xFF) );

    mPreviewBmpPtrVec.resize(mEntries.size());

    std::vector<GameEntry>::iterator it = mEntries.begin();
    unsigned int i=0;
    for( ; it != mEntries.end() ; it++	)
    {
        mpGSSelList->addText(it->name);

        // And try to add a preview bitmap
        std::string fullfilename = "preview.bmp";
        fullfilename = getResourceFilename(fullfilename, it->path, false);
        fullfilename = GetFullFileName(fullfilename);

        if(IsFileAvailable(fullfilename))
        {
            mPreviewBmpPtrVec[i].reset(new GsBitmap);
            mPreviewBmpPtrVec[i]->loadHQBitmap(fullfilename);
        }
        i++;
    }

    mpGSSelList->fitWithHeight(0.0f, 1.0f, 0.2f);

    mpGSSelList->setConfirmButtonEvent(new GMStart());
    mpGSSelList->setBackButtonEvent(new GMQuit());

    #ifdef DOWNLOADER

    const auto verifyGameStoreEvent = [&]()
    {
        mDownloadGui.verifyGameStore(mEntries);
    };

    REGISTER_EV_FUNC(verifyGameStoreEvent);

    verifyGameStoreEvent();
    mDownloadGui.tryDownloadCatalogueFile();
    #endif

    REGISTER_EV_FACTORY(GMStart);
    mLauncherDialog.passTagToRef("startButton", mpStartButton);

    mLauncherDialog.passTagToRef("EpisodeText", mpEpisodeText);
    mLauncherDialog.passTagToRef("VersionText", mpVersionText);
    mLauncherDialog.passTagToRef("DemoText", mpDemoText);


    // This way it goes right to the selection list.
    mLauncherDialog.setSelection(2);

    mGameScanner.setPermilage(1000);

    gLogging.ftextOut("Game Autodetection Finished<br>" );

    std::shared_ptr<CGUIBanner> guiBanner;
    mLauncherDialog.passTagToRef("GUIBannerText", guiBanner);

    guiBanner->setText("NetGenius " NETGENIUS_VERSION "\n"
                       "by Noldor Ranzou\n"
                       "based on Commander Genius " CGVERSION "\n");

    // Paso SALA7: the public rooms, entering with a code, and opening a room
    mLauncherDialog.add(
                new GsButton("Online rooms",
                             GsRect<float>(0.55f, 0.555f, 0.40f, 0.055f),
                             [this]() { mRoomsGui.open(); }));

#ifdef DOWNLOADER
    // Paso UPD2: the option to get new versions. Added last: the numbers used in setSelection stay the same
    mpUpdateButton = mLauncherDialog.add(
                new GsButton(updateButtonText(),
                             GsRect<float>(0.55f, 0.625f, 0.40f, 0.045f),
                             [this]()
                             {
                                 Update_SetEnabled(!Update_IsEnabled());
                                 if(!Update_IsEnabled())
                                     Update_Cancel();
                                 mpUpdateButton->setText(updateButtonText());
                             },
                             -1, GsColor(0xD0, 0xD0, 0xD0)));
    mpUpdateButton->enableBorder(false);
#endif // DOWNLOADER

    if(!gamesDetected)
    {
        std::stringstream ss;

        const auto searchPathGames =
                JoinPaths(GetFirstSearchPath(),"games");

        auto solvedPath = searchPathGames;
        ReplaceFileVariables(solvedPath);

        ss << "No games detected!\n";
        ss << "You can copy some into:\n";
        ss << "\"" << solvedPath << "\",\n";
        ss << "or download using \"+ More\" button\n";
        ss << "on the next page.\n";

        std::string msg(ss.str());

        showMessageBox(msg);

        return false;
    }

    // Set the first game selected and highlight the start button
    if(mpGSSelList) mpGSSelList->setSelection(0);

    mLauncherDialog.setSelection(3);

    std::string gameDir = gArgs.getValue("dir");
    gameDir.erase(std::remove(gameDir.begin(), gameDir.end(), '\"'),
                  gameDir.end());

    if(!gameDir.empty())
    {
        int chosenGame = 0;
        bool found = false;

        // Check if the given parameter makes one game start.
        for( GameEntry &entry : mEntries)
        {
            if(entry.path == gameDir)
            {
                // found!
                mChosenGame = chosenGame;
                gLogging.textOut("Launching game from directory: \"" + gameDir + "\"\n");
                gArgs.removeTag("dir");

                setupModsDialog();

                ExecutableListFiller exefileslist;
                const std::string dataDir = getDirectory( mChosenGame );
                FindFiles(exefileslist, dataDir, false, FM_REG);

                if( !exefileslist.list.empty() )
                {
                    mExecFilename = *(exefileslist.list.begin());
                }


                // Nothing else to do, break the loop
                found = true;
                break;
            }
            chosenGame++;
        }

        if(!found)
        {
            const std::string err = "The game from directory: \"" + gameDir + "\" cannot the launched." +
                    "Maybe it's missing or not compatible. Please check if you can run that through the game launcher.\n";

            gLogging.textOut(err);

            showMessageBox("Given path :\"" + gameDir + "\" unknown.\nPlease check the CGLog File!");
        }
    }

    return true;
}


bool GameLauncher::scanSubDirectories(const std::string& path,
                                       const size_t maxdepth,
                                       const size_t startPermil,
                                       const size_t endPermil)
{
    bool gamesDetected = false;

    std::set<std::string> dirs;
    FileListAdder fileListAdder;
    GetFileList(dirs, fileListAdder,
                path, false, FM_DIR);

    size_t interval = dirs.size();

    if(interval <= 0)
        interval = 1;

    size_t deltaPerMil = (endPermil-startPermil)/interval;
    size_t permil = startPermil;

    if(deltaPerMil < 1)
        deltaPerMil = 1;

    mGameScanner.setPermilage(int(startPermil));

    for( const auto &subdir : dirs )
    {
        std::string newpath = JoinPaths(path, subdir);

        gamesDetected |= scanExecutables(newpath);

        size_t lastPermil = permil + deltaPerMil;
        if(lastPermil>endPermil)
            lastPermil = endPermil;

        if(maxdepth > 1 && scanSubDirectories(newpath, maxdepth - 1, permil, lastPermil))
        {
            gamesDetected = true;
        }

        permil = lastPermil;
        mGameScanner.setPermilage(int(permil));
    }

    mGameScanner.setPermilage(int(endPermil));

    return gamesDetected;
}

std::string GameLauncher::filterGameName(const std::string &path)
{
    size_t pos = 0;

    std::string text = path;

    while(1)
    {
        if( (pos = text.find("\\")) == text.npos)
        {
            if( (pos = text.find("/")) == text.npos)
            {
                break;
            }
        }

        text = text.substr(pos+1);
    }

    return text;
}


enum class GAME_TYPE
{
    COMMANDER_KEEN = 0,
    COSMO,
    UNKNOWN,
    SIZE
};

bool detectCosmoGame(const std::string &curFname,
                     int &ep, bool &isLua)
{
    for(int i = 1; i <= 3; ++i)
    {
        std::string cosmoName = "cosmo" + itoa(i) + ".exe";
        if(curFname.find(cosmoName) != curFname.npos)
        {
            ep = i;
            return true;
        }
    }

    return false;
}


bool detectKeenGame(const std::string &curFname,
                    int &ep, bool &isLua)
{
    ep = -1;
    isLua = false;

    {
        // Episode 1-6 and 7 stands for Keen Dreams
        if(curFname.find("kdreams") != curFname.npos)
        {
            ep = 7;
        }

        for(int i = 1; i <= 6; ++i)
        {
            std::string keenName = "keen" + itoa(i) + "e.exe";
            if(curFname.find(keenName) != curFname.npos)
            {
                ep = i;
                break;
            }

            keenName = "keen" + itoa(i) + ".exe";
            if(curFname.find(keenName) != curFname.npos)
            {
                ep = i;
                break;
            }

            keenName = "keen" + itoa(i) + ".lua";
            if(curFname.find(keenName) != curFname.npos)
            {
                ep = i;
                isLua = true;
                break;
            }

            keenName = "k" + itoa(i) + "demo.exe";
            if(curFname.find(keenName) != curFname.npos)
            {
                ep = i;
                break;
            }
        }

        if(ep < 0)
            return false;
    }

    return true;
}


bool GameLauncher::scanExecutables(const std::string& path)
{
    bool result = false;

    gLogging.ftextOut("Search on vfs: %s<br>", path.c_str() );

    // First compare which matches are possible,
    // before you even try to open them in the loop.
    ExecutableListFiller execlist;
    FindFiles(execlist, path, false, FM_REG);


    for(const auto &curFname : execlist.list)
    {
        gLogging.ftextOut("Scanning %s \n<br>", curFname.c_str() );

        int ep = -1;
        bool isLua = false;


        CExeFile executable;

#ifdef BUILD_COSMOS
        if(detectCosmoGame(curFname, ep, isLua))
        {
            gLogging << "Cosmo's Cosmic Adventure game detected: " << curFname.c_str() << CLogFile::endl;

            if(!executable.readGenericExeData("cosmo", ep, path))
                continue;
        }
        else
#endif // BUILD_COSMOS
            if(detectKeenGame(curFname, ep, isLua))
        {
            gLogging.ftextOut("Commander Keen game detected: %s \n<br>", curFname.c_str() );

            // Load the exe into memory or a lua script
            if(isLua)
            {
                if(!executable.readMainLuaScript(static_cast<unsigned int>(ep),
                                                    path))
                    continue;
            }
            else
            {
                if(!executable.readKeenExeData(static_cast<unsigned int>(ep), path))
                    continue;
            }
        }
        else
        {
            continue;
        }

        // Process the exe for type
        GameEntry newentry;
        newentry.crcpass = executable.getEXECrc();
        newentry.version = static_cast<short>(executable.getEXEVersion());
        newentry.supported = executable.isSupported();
        newentry.episode = static_cast<Uint16>(ep);
        newentry.demo = executable.isDemo();
        newentry.path    = path;
        newentry.exefilename = executable.getFileName();
        // Check for an existing custom label for the menu
        newentry.name    = scanLabels(executable.getFileName());

        std::string verstr;
        std::string gamespecstring = "Detected game file: " + executable.getFileName();

        if( newentry.version<=0 ) // Version couldn't be read!
        {
            verstr = "unknown";
            gamespecstring += " (Unknown Version)<br>";
        }
        else
        {
            verstr = "v" + itoa(newentry.version/100) + "." + itoa(newentry.version%100);
            gamespecstring += " Version: ";
            gamespecstring += verstr;
            gamespecstring += "<br>";
        }


        if( newentry.name.length() <= 0 )
        {
            newentry.name = filterGameName(newentry.path);
        }

        // Save the type information about the exe
        mEntries.push_back(newentry);

        gLogging.textOut(gamespecstring);

        result |= true;
    }

    return result;
}


bool GameLauncher::start()
{
    // CRC init when Launcher starts.
    crc32_init();
    Update_Prepare();   // Paso UPD2
    
    // Paso 91b: we are in the game selector: no game is ready (the server tells the clients)
    gNetGameReady = false;

    SDL_ShowCursor(gVideoDriver.getVidConfig().mShowCursor ? SDL_ENABLE : SDL_DISABLE);

    // Make sure we use the right video settings for the launcher
    if(!setupNativeRes("Launcher", 2))
        return false;

    // In some cases especially when another game was running, the scene wasn't cleaned up.
    // We do this here
    GsWeakSurface blit(gVideoDriver.getBlitSurface());
    blit.fillRGB(0, 0, 0);

    // Load the graphics for menu and background.
    // Resources for the main menu
    // This is only for the menu. We only need one fontmap for the list of games and some buttons
    gGraphics.createEmptyFontmaps(1);
    auto &Font = gGraphics.getFontLegacy(0);

    const auto height = gVideoDriver.getHeight();

    // Depending on the height the font is loaded as scaled
    // so readability is better on higher resolutions.
    if(height >= 1920)
    {
        Font.loadinternalFont(8);
    }
    else if(height >= 960)
    {
        Font.loadinternalFont(4);
    }
    else if(height >= 480)
    {
        Font.loadinternalFont(2);
    }
    else
    {
        Font.loadinternalFont(1);
    }

    struct GamesScan : public Action
    {
        GameLauncher &mGameLauncher;

        GamesScan(GameLauncher &launcher) :
            mGameLauncher(launcher) {}

        int handle()
        {
            if(!mGameLauncher.setupMenu())
            {
                gLogging.textOut(FONTCOLORS::RED,"No game can be launched, because game data files are missing.<br>");
                return 0;
            }

            return 1;
        }
    };

    mGameScanner.setStyle(PROGRESS_STYLE_TEXT);
    mGameScanner.RunLoadActionBackground(new GamesScan(*this));
    mGameScanner.start();

    return true;
}


struct PatchListFiller
{
    std::set<std::string> list;

    bool operator() (const std::string& filename) {
        std::string ext = GetFileExtension(filename);
        if (stringcaseequal(ext, "pat"))
        {
            list.insert(filename);
        }

        return true;
    }
};





void GameLauncher::setupModsDialog()
{
    if(int(mEntries.size()) <= mChosenGame)
        return;

    const std::string dataDir = getDirectory( mChosenGame );

    // TODO: fetch the List of available patch files
    // Get the list of ".pat" files
    PatchListFiller patchlist;
    FindFiles(patchlist, dataDir, false, FM_REG);

    if( patchlist.list.empty() )
    {
        mPatchFilename = "";
        mDonePatchSelection=true;
        return;
    }

    // If the there are not at least 2 mods to select, do not create the patch selection dialog
    if( patchlist.list.size() == 1 )
    {
        mPatchFilename = *(patchlist.list.begin());
        mDonePatchSelection=true;
        return;
    }

    mpPatchDialog.reset(new CGUIDialog(GsRect<float>(0.1f, 0.1f, 0.8f, 0.85f),
                                       CGUIDialog::FXKind::EXPAND));
    mpPatchDialog->initEmptyBackground();

    if(!mPatchStrVec.empty())
        mPatchStrVec.clear();

    mpPatchSelList = new GsTextSelectionList(
                                GsRect<float>(0.01f, 0.07f, 0.49f, 0.87f));

    mpPatchSelList->setBackgroundColor( GsColor(0xFF, 0xFF, 0xFF) );

    for( auto &elem : patchlist.list )
    {
        const std::string dirname = GetDirName(elem);
        std::string name = elem.substr(dirname.size()+1);
        name = name.substr(0, name.size()-4);
        mPatchStrVec.push_back(elem);
        mpPatchSelList->addText(name);
    }

    mpPatchSelList->setConfirmButtonEvent(new GMPatchSelected());
    mpPatchSelList->setBackButtonEvent(new GMQuit());

    mpPatchDialog->add(new GsText("Choose your patch:",
                                    GsRect<float>(0.0f, 0.0f, 1.0f, 0.05f)));
    mpPatchDialog->add(mpPatchSelList);


    mpPatchDialog->add(new GsButton( "Start >",
                                     GsRect<float>(0.65f, 0.865f, 0.3f, 0.07f),
                                     new GMPatchSelected() ));
}



// Paso UPD2: the option of the game list. While a new version is coming it shows how much is left
std::string GameLauncher::updateButtonText()
{
    const std::string status = Update_GetStatus();
    if(!status.empty())
        return "[X] " + status;
    return Update_IsEnabled() ? "[X] Automatic updates" : "[ ] Automatic updates";
}


// Paso UPD2: there is a newer NetGenius: the player decides
void GameLauncher::showUpdateBox(const std::string &version)
{
    showMessageBox("NetGenius " + version + " is available!\n"
                   "You have version " NETGENIUS_VERSION ".\n"
                   "\n"
                   "To play online, everybody should\n"
                   "have the same version.",
                   "Later");

    mpMsgDialog->add(new GsButton("Download page",
                                  GsRect<float>(0.25f, 0.60f, 0.5f, 0.10f),
                                  [this]()
                                  {
                                      if(SDL_OpenURL(Update_PageUrl().c_str()) != 0)
                                          gLogging.ftextOut("Could not open the browser: %s<br>", SDL_GetError());
                                      mpMsgDialog = nullptr;
                                  }));
}


bool GameLauncher::setChosenGame(const int chosengame)
{
    mChosenGame = chosengame;
    return waschosen();
}


void GameLauncher::pumpEvent(const std::shared_ptr<CEvent> &evPtr)
{
    if( std::dynamic_pointer_cast<const GMStart>(evPtr) )
    {
        const int chosengame = mpGSSelList->getSelection();
        setChosenGame(chosengame);

        // TODO: fetch the List of available patch files
        // Get the list of ".pat" files
        ExecutableListFiller exefileslist;
        const std::string dataDir = getDirectory( mChosenGame );
        FindFiles(exefileslist, dataDir, false, FM_REG);

        if( !exefileslist.list.empty() )
        {
            mExecFilename = *(exefileslist.list.begin());
        }


        if(mChosenGame >= 0)
        {
            setupModsDialog();
        }
    }
    else if( std::dynamic_pointer_cast<const GMPatchSelected>(evPtr) )
    {
        const auto sel = mpPatchSelList->getSelection();

        if(sel>0)
        {
            mPatchFilename = mPatchStrVec[sel];
            mDonePatchSelection = true;
        }
    }
/*
#ifdef USE_VIRTUALPAD
    else if( dynamic_cast<const OpenVGamePadSettingsEvent*>(evPtr) )
    {
        gInput.setInVPadConfigState(true);
    }
#endif
*/



    // Check Scroll events happening on this Launcher
    if( const auto mwe = std::dynamic_pointer_cast<const MouseWheelEvent>(evPtr) )
    {
        // Wrapper for the simple mouse scroll event
        if(mwe->amount.y > 0.0f)
        {
            const std::shared_ptr<CEvent> cmdEvent(new CommandEvent( IC_UP ));
            mLauncherDialog.sendEvent(cmdEvent);
        }
        else if(mwe->amount.y < 0.0f)
        {
            const std::shared_ptr<CEvent> cmdEvent(new CommandEvent( IC_DOWN ));
            mLauncherDialog.sendEvent(cmdEvent);
        }
        if(mwe->amount.x < 0.0f)
        {
            const std::shared_ptr<CEvent> cmdEvent(new CommandEvent( IC_RIGHT ));
            mLauncherDialog.sendEvent(cmdEvent);
        }
        else if(mwe->amount.x > 0.0f)
        {
            const std::shared_ptr<CEvent> cmdEvent(new CommandEvent( IC_LEFT ));
            mLauncherDialog.sendEvent(cmdEvent);
        }
    }
}



void GameLauncher::ponderGameSelDialog(const float deltaT)
{
    // If GameScanner is running, don't do anything else
    if(mGameScanner.isRunning())
    {
        mGameScanner.run(deltaT);
        return;
    }

    // Did the user press (X)?
    if( gInput.getExitEvent() )
    {
        mMustquit = true;
        return;
    }

    // Command (Keyboard/Joystick) are handled here
    for( int cmd = IC_LEFT ; cmd < MAX_COMMANDS ; cmd++ )
    {
        if( gInput.getPressedCommand(cmd) )
        {
            const std::shared_ptr<CEvent> cmdEvent(
                        new CommandEvent( static_cast<InpCmd>(cmd) ));
            mLauncherDialog.sendEvent(cmdEvent);
            break;
        }
    }

    if(mpGSSelList)
    {
        // Check if the selection changed. Update the right data panel
        if(mSelection != mpGSSelList->getSelection() &&
           !mEntries.empty() )
        {
            mSelection = mpGSSelList->getSelection();

            if(mSelection != -1)
            {
                const auto sel = static_cast<unsigned int>(mSelection);

                // In case another list loaded, but we have an old selection
                if(sel >= mEntries.size())
                {
                    mSelection = 0;
                }
                else
                {
                    auto &entry = mEntries[sel];
                    const std::string nameText = "Episode " + itoa(entry.episode);
                    mpEpisodeText->setText(nameText);
                    float fVer = entry.version;
                    fVer /= 100.0f;

                    // Only show valid entries
                    if (fVer > 0.0f)
                        mpVersionText->setText("Version: " + ftoa(fVer));
                    else
                        mpVersionText->setText("Unknown Version");

                    if(mpDemoText)
                    {
                        mpDemoText->setText(entry.demo ? "Demo" : "");
                    }


                    // Now update the bitmap
                    if(mCurrentBmp)
                    {
                        mCurrentBmp->setBitmapPtr(mPreviewBmpPtrVec[sel]);
                    }
                }
            }
        }
    }

    mLauncherDialog.processLogic();
}


void GameLauncher::ponderPatchDialog()
{
    if(mpPatchDialog)
        mpPatchDialog->processLogic();

    auto &be = gBehaviorEngine;

    // Launch the code of the Startmenu here in case a game has been chosen
    if( mDonePatchSelection ) // Means a game has been selected
    {
        mpPatchDialog = nullptr;

        //// Game has been chosen. Launch it!
        // Get the path were to Launch the game
        const std::string DataDirectory = getDirectory( mChosenGame );

        // We have to check which Episode will be used
        const int episode = getEpisode( mChosenGame );

        be.mPatchFname = mPatchFilename;

        if( episode > 0 ) // The game has to have a valid episode!
        {
            // Get the EXE-Data of the game and load it into the memory.
            bool ok = false;
            auto gametype = GAME_TYPE::UNKNOWN;

            if(gKeenFiles.exeFile.readKeenExeData(episode, DataDirectory))
            {
               ok = true;
               gametype = GAME_TYPE::COMMANDER_KEEN;
            }
            else if(gKeenFiles.exeFile.readMainLuaScript(episode, DataDirectory))
            {
               ok = true;
               gametype = GAME_TYPE::COMMANDER_KEEN;
            }
            else if(gKeenFiles.exeFile.readGenericExeData("cosmo",
                                                          episode,
                                                          DataDirectory))
            {
               ok = true;
               gametype = GAME_TYPE::COSMO;
            }

            if(!ok)
            {
                letchooseagain();
            }
            else
            {
                gKeenFiles.gameDir = DataDirectory;

                if(gametype == GAME_TYPE::COMMANDER_KEEN)
                {
                    if(episode >= 1 && episode <= 7)
                    {
                        // Now let's decide which engine we have to start.
                        if(episode >= 1 && episode <= 3)
                        {
                            gEventManager.add( new StartVorticonEngine(false, episode, DataDirectory) );
                        }
                        else if(episode >= 4 && episode <= 6)
                        {
                            gEventManager.add( new StartGalaxyEngine(false, episode, DataDirectory) );
                        }
                        else if(episode == 7)
                        {
                            gEventManager.add( new StartDreamsEngine(false, DataDirectory) );
                        }
                    }
                    else // Everything else cannot be
                    {
                        gLogging.textOut("Something is wrong with your Episode configuration! Please check the game your chose");
                    }
                }
#ifdef BUILD_COSMOS
                else if(gametype == GAME_TYPE::COSMO)
                {
                    gEventManager.add( new StartCosmosEngine(false, episode, DataDirectory) );
                }
#endif // BUILD_COSMOS
                else
                {
                    gLogging.textOut("Unknown Game");
                    letchooseagain();
                }
            }
        }
        else
        {
            letchooseagain();
            gLogging.textOut(FONTCOLORS::RED,"No Suitable game was detected in this path! Please check its contents!\n");
        }
    }
}



////
// Process Routine
////
void GameLauncher::ponder(const float deltaT)
{
#ifdef DOWNLOADER
    mDownloadGui.ponder(deltaT);

    if(mDownloadGui.isOpen())
        return;
#endif // DOWNLOADER

    if(mGameScanner.isRunning())
    {
        mGameScanner.run(deltaT);
        return;
    }

    // In case after display/video setting changes, we need to reset the native resolution
    if(gVideoDriver.getRefreshSignal())
    {
        setupNativeRes("Launcher", 2);

        gVideoDriver.setRefreshSignal(false);
    }

    if(gMenuController.active())
    {
        mLauncherDialog.enable(false);
        return;
    }


    if(mpMsgDialog)
    {
        // Command (Keyboard/Joystick) events for the game center dialog
        for( int cmd = IC_LEFT ; cmd < MAX_COMMANDS ; cmd++ )
        {
            if( gInput.getPressedCommand(cmd) )
            {
                const std::shared_ptr<CEvent> cmdEvent(
                            new CommandEvent( static_cast<InpCmd>(cmd) ));
                mpMsgDialog->sendEvent(cmdEvent);
                break;
            }
        }

        mpMsgDialog->processLogic();
        return;
    }

    if(!mLauncherDialog.isEnabled())
    {
        mLauncherDialog.enable(true);
    }

    // Paso SALA7: the window of the rooms
    if(mRoomsGui.isOpen())
    {
        mRoomsGui.ponder();
        if(mRoomsGui.takeJoining())
            sNetAutoLaunched.clear();   // Another host: its game also starts by itself, even if it is the same one
        return;
    }

    // Button should disabled unless a game was selected
    if(mpStartButton && mpGSSelList)
    {
        const auto selection = mpGSSelList->getSelection();

        if(selection >= 0 && selection < int(mEntries.size()))
        {
            mpStartButton->enable(true);
        }
        else
        {
            mpStartButton->enable(false);
        }
    }
    
    // Paso 187b: Client: the server refused us while we are still in this menu -> say why
    {
        const int st = NetTest_GetClientStatus();
        if (st == 5 || st == 7)  // 5 = server full, 7 = rejected (for example SPECTATORS FULL)
        {
            const std::string why = (st == 5) ? std::string("SERVER FULL") : NetTest_GetRejectReason();
            NetTest_StopClient();  // Hang up: there is no game to join
            gLogging.textOut("[NET] Refused by server: " + why + "\n");
            showMessageBox((NetTest_IsRoomError() ? "COULD NOT ENTER THE ROOM:\n" : "REJECTED BY SERVER:\n") + why);
            return;
        }
    }

    // Paso UPD2: look for a new version, but never when we are here only to join or to run a server
    if(mChosenGame < 0 && NetTest_IsOffline())
    {
        Update_Start();
        if(mpUpdateButton)
            mpUpdateButton->setText(updateButtonText());   // it also shows the download

        const bool finished = Update_IsFinished();   // read before the news, so we do not miss them

        // Paso UPD3: downloaded: close, install and open again
        if(Update_IsReady())
        {
            // Paso UPD4: "-connect" is only repeated if the server is waiting for our new version
            Update_OpenAgain(Update_IsToJoin() || NetTest_GetServerIp().empty());
            mMustquit = true;
            gEventManager.add( new GMQuit() );
            return;
        }

        std::string version;
        if(Update_TakeInstalled(version))
        {
            showMessageBox("NetGenius was updated to version " + version + ".");
            return;
        }
        if(Update_IsEnabled() && Update_TakeNews(version))
        {
            Update_Cancel();
            showUpdateBox(version);
            return;
        }

        // Paso UPD4: the server is newer, but there is nothing to install
        if(Update_IsToJoin() && finished)
        {
            Update_Cancel();
            showMessageBox("REJECTED BY SERVER:\n" + NetTest_GetRejectReason());
            return;
        }
    }

    // Paso 83: Client: start the same game as the server (only once)
    const std::string netGameKey = std::to_string(NetTest_GetServerGameEpisode()) + "|" + NetTest_GetServerGameFolder();  // Paso 89
    if(mChosenGame < 0 && NetTest_GetServerGameEpisode() > 0 && netGameKey != sNetAutoLaunched)
    {
        sNetAutoLaunched = netGameKey;
        const int serverEp = NetTest_GetServerGameEpisode();
        int found = -1;

        // Paso 86: first look for the same folder name (keen1 and keen1dm are both episode 1)
        const std::string serverFolder = NetTest_GetServerGameFolder();
        for(int i = 0; i < int(mEntries.size()) && !serverFolder.empty(); i++)
        {
            if(mEntries[i].episode == serverEp &&
               stringcaseequal(filterGameName(mEntries[i].path), serverFolder))
            {
                found = i;
                break;
            }
        }

        // Paso 412b: we don't have that folder and it is Keen 1 or Keen 4 (shareware): download it
        if(found < 0 && !serverFolder.empty() && (serverEp == 1 || serverEp == 4))
        {
            sNetFolderWait = true;
            NetTest_DownloadServerFolder();
            gLogging.textOut("[NET] Downloading the server game folder " + serverFolder + "\n");
        }

        // No folder with that name: use the episode only
        if(found < 0 && !sNetFolderWait)
        {
            for(int i = 0; i < int(mEntries.size()); i++)
            {
                if(mEntries[i].episode == serverEp)
                {
                    if(found < 0 || (mEntries[found].demo && !mEntries[i].demo))  // Full game wins over demo
                        found = i;
                }
            }
        }

        if(found >= 0)
        {
            gLogging.textOut("[NET] Starting the server game automatically\n");
            if(mpGSSelList) mpGSSelList->setSelection(found);
            gEventManager.add(new GMStart());  // Same as pressing "Start"
        }
        else if(!sNetFolderWait)
        {
            // Paso 87: we don't have it: tell the player on screen
            const std::string gameName = (serverEp == 7) ? std::string("KEEN DREAMS")
                                                         : "KEEN " + itoa(serverEp);
            gLogging.textOut("[NET] We don't have the server game: " + gameName + "\n");
            showMessageBox("YOU NEED " + gameName + "\nINSTALLED TO JOIN");
        }
    }

    // Paso 412c: Client: waiting for the server's folder. When it is complete, add it and start it.
    if(sNetFolderWait && mChosenGame < 0)
    {
        const int folderState = NetTest_GetFolderState();
        if(folderState == 3)
        {
            sNetFolderWait = false;
            const std::string folder = NetTest_GetFolderTarget();
            const size_t before = mEntries.size();
            scanExecutables(JoinPaths(DIR_GAMES, folder));  // Looks only in the new folder
            mPreviewBmpPtrVec.resize(mEntries.size());
            if(mEntries.size() > before)
            {
                setChosenGame(int(before));  // The new folder is the last one of the list
                ExecutableListFiller exefileslist;
                FindFiles(exefileslist, getDirectory(mChosenGame), false, FM_REG);
                if(!exefileslist.list.empty())
                    mExecFilename = *(exefileslist.list.begin());
                setupModsDialog();  // Same as pressing "Start"
                gLogging.textOut("[NET] Downloaded folder " + folder + " ready: starting it\n");
            }
            else
                showMessageBox("DOWNLOADED " + folder + "\nBUT IT CANNOT BE STARTED");
        }
        else if(folderState == 4)
        {
            sNetFolderWait = false;
            showMessageBox("COULD NOT DOWNLOAD\nTHE SERVER GAME\n(see client_log.txt)");
        }
    }

    // Paso 115d: dedicated server: open the game folder from server.cfg by itself (only once)
    {
        static bool sCfgGameTried = false;
        const std::string cfgGame = NetTest_GetCfgGame();
        if (!sCfgGameTried && mChosenGame < 0 && !cfgGame.empty() && !mEntries.empty())
        {
            sCfgGameTried = true;
            int found = -1;
            for (int i = 0; i < int(mEntries.size()); i++)
            {
                if (stringcaseequal(filterGameName(mEntries[i].path), cfgGame))
                {
                    found = i;
                    break;
                }
            }
            if (found >= 0)
            {
                gLogging.textOut("[NET] Dedicated: opening game folder " + cfgGame + "\n");
                if (mpGSSelList) mpGSSelList->setSelection(found);
                gEventManager.add(new GMStart());  // Same as pressing "Start"
            }
            else
            {
                gLogging.textOut("[NET] Dedicated: game folder " + cfgGame + " not found\n");
            }
        }
    }

        // Paso 412e: while the server's folder downloads, the game list is locked. ESC cancels.
    if(sNetFolderWait)
    {
        const bool closeWindow = gInput.getExitEvent();
        if(closeWindow || gInput.getPressedKey(KQUIT))
        {
            sNetFolderWait = false;
            NetTest_CancelFolderDownload();  // Throws away the half folder
            NetTest_StopClient();            // Hang up: now it is the normal game list
            gLogging.textOut("[NET] Folder download cancelled\n");
            if(!closeWindow)
            {
                showMessageBox("DOWNLOAD CANCELLED");
                return;
            }
        }
        else
            return;  // Locked: the list does not react to keys or mouse
    }

    // Paso K4-31a: Client: while connecting (or connected, waiting for the server's game) the list is locked. ESC cancels.
    if (mChosenGame < 0 && !sNetFolderWait)
    {
        const int st = NetTest_GetClientStatus();  // 1 = connecting, 2 = connected
        // Paso K4-31b: once we entered the server's game, coming back here by ourselves is free
        if (st == 1 || (st == 2 && netGameKey != sNetAutoLaunched))
        {
            const bool closeWindow = gInput.getExitEvent();
            if (closeWindow || gInput.getPressedKey(KQUIT))
            {
                NetTest_StopClient();  // Hang up: now it is the normal game list
                gLogging.textOut("[NET] Connection cancelled in the game list\n");
                if (!closeWindow)
                {
                    showMessageBox("CONNECTION CANCELLED");
                    return;
                }
            }
            else
                return;  // Locked: the list does not react to keys or mouse
        }
    }

    if(!mDonePatchSelection && mChosenGame < 0)
    {
        ponderGameSelDialog(deltaT);
    }
    else if(mChosenGame >= 0 && mChosenGame < int(mEntries.size()))
    {
        ponderPatchDialog();
    }
    else if(getQuit())
    {
        // User chose "exit", time to quit CG...
        gEventManager.add( new GMQuit() );
    }
}

void GameLauncher::renderMouseTouchState()
{
    GsWeakSurface blit(gVideoDriver.getBlitSurface());

    // Show mouse/touch cursor Pos and actions
    if(!mMouseTouchCurSfc)
    {
        const SDL_Rect sdlRect = gVideoDriver.getBlitSurface()->clip_rect;
        mMouseTouchCurSfc.create(0, sdlRect.w, 150, RES_BPP, 0, 0, 0, 0);
    }

    mMouseTouchCurSfc.fillRGB(0, 0, 0);

    auto &Font = gGraphics.getFontLegacy(0);

    const auto &pos = gPointDevice.mPointingState.mPos;
    const auto &act = gPointDevice.mPointingState.mActionButton;
    std::string tempbuf = "MTC: " + ftoa(pos.x) + "," +
                          ftoa(pos.y) + "->" + itoa(act);
    mMouseTouchCurSfc.fillRGB(0, 0, 0);
    Font.drawFont(mMouseTouchCurSfc.getSDLSurface(),
                  tempbuf,
                  0, 100, true);

    // In there is garbage of other drawn stuff clean it up.
    mMouseTouchCurSfc.blitTo(blit);
}

void GameLauncher::render()
{
#ifdef DOWNLOADER
    if(mDownloadGui.isOpen())
    {
        mDownloadGui.render();
        return;
    }
#endif // DOWNLOADER

    GsWeakSurface blit(gVideoDriver.getBlitSurface());

    if(mpMsgDialog)
    {
        mpMsgDialog->processRendering();
#ifdef DUMP_MTCS
        renderMouseTouchState();
#endif

        return;
    }

    if(mRoomsGui.isOpen())   // Paso SALA7
    {
        mRoomsGui.render();
        return;
    }

    if(!mDonePatchSelection && mChosenGame < 0)
    {
        // If GameScanner is running, don't do anything else
        if(mGameScanner.isRunning())
        {
            mGameScanner.render();
            return;
        }

        // Do the rendering of the dialog
        mLauncherDialog.processRendering();
    }


    // Do the rendering of external dialogs
    if(mpPatchDialog)
        mpPatchDialog->processRendering();
        
    // Paso 412d: Client: show the progress of the folder download
    if(sNetFolderWait)
    {
        auto &font = gGraphics.getFontLegacy(0);
        font.drawFont(gVideoDriver.getBlitSurface(), NetTest_GetFolderText() + "  (ESC = CANCEL)", 8, 8, true);
    }
    
    // Paso K4-31a: Client: say why the game list is locked
    if (!sNetFolderWait && mChosenGame < 0)
    {
        const int st = NetTest_GetClientStatus();
        const std::string netGameKey = std::to_string(NetTest_GetServerGameEpisode()) + "|" + NetTest_GetServerGameFolder();
        if (st == 1 || (st == 2 && netGameKey != sNetAutoLaunched))  // Paso K4-31b
        {
            auto &font = gGraphics.getFontLegacy(0);
            const std::string txt = (st == 1) ? NetTest_GetConnectText() : "CONNECTED! WAITING FOR THE SERVER GAME...";
            font.drawFont(gVideoDriver.getBlitSurface(), txt + "  (ESC = CANCEL)", 8, 8, true);
        }
    }

    // Paso SALA7: Host: the room is open and it waits for a game
    if (NetTest_IsRoomOpen() && mChosenGame < 0)
    {
        const std::string code = NetTest_GetRoomCode();
        gGraphics.getFontLegacy(0).drawFont(gVideoDriver.getBlitSurface(),
            "YOUR ROOM: " + (code.empty() ? std::string("WAITING FOR THE CODE...") : code)
            + (NetTest_IsRoomPublic() ? "  (PUBLIC)" : "  (PRIVATE)") + "  CHOOSE A GAME", 8, 8, true);
    }
}


void GameLauncher::getLabels()
{
    bool found;
    Uint16 i;
    std::string line, dir;
    std::ifstream gamescfg;

    mGameNames.clear();
    mGamePaths.clear();

    OpenGameFileR(gamescfg, GAMESCFG);
    if (gamescfg.is_open())
    {
        while ( !gamescfg.eof() )
        {
            getline(gamescfg,line);

            if (strncmp(line.c_str(),GAMESCFG_DIR,strlen(GAMESCFG_DIR)) == 0)
            {
                dir = line.substr(strlen(GAMESCFG_DIR));

                // Check for duplicates
                found = false;
                for ( i=0; i<mGamePaths.size(); i++ )
                {
                    if (strncmp(mGamePaths.at(i).c_str(),dir.c_str(),dir.length()) == 0)
                    {
                        found = true;
                        break;
                    }
                }

                // If not a duplicate get the custom name
                if (!found)
                {
                    getline(gamescfg,line);
                    if (strncmp(line.c_str(),GAMESCFG_NAME,strlen(GAMESCFG_NAME)) == 0)
                    {
                        mGamePaths.push_back( dir );

                        std::string gamePath = line.substr(strlen(GAMESCFG_NAME));

                        mGameNames.push_back( filterGameName(gamePath) );
                    }
                }
            }
        }
        gamescfg.close();
    }
}

std::string GameLauncher::scanLabels(const std::string& path)
{
    Uint16 i;

    for ( i=0; i<mGamePaths.size(); i++ )
    {
        if (strncmp(mGamePaths.at(i).c_str(),path.c_str(),path.length()) == 0)
        {
            return mGameNames.at(i);
        }
    }
    return "";
}

void GameLauncher::putLabels()
{
    Uint16 i;
    std::string line;
    std::ofstream gamescfg;

    OpenGameFileW(gamescfg, GAMESCFG);
    if (gamescfg.is_open())
    {
        for ( i=0; i<mEntries.size(); i++ )
        {
            line = GAMESCFG_DIR + mEntries.at(i).exefilename;
            gamescfg << line << std::endl;
            line = GAMESCFG_NAME + mEntries.at(i).name;
            gamescfg << line << std::endl << std::endl;
        }
        gamescfg.close();
    }
}
