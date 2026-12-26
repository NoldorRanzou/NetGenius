

#include "CGameLauncher.h"
#ifdef DOWNLOADER
#include "gamedownloader.h"
#endif
#include "downloadgui.h"
#include "core/mode/Scene.h"

#include <widgets/GsProgressbar.h>
#include <widgets/GsButton.h>
#include <base/GsApp.h>
#include <base/GsEventContainer.h>
#include <base/interface/FindFile.h>
#include <base/interface/ThreadPool.h>
#include <base/CInput.h>

#include <sstream>

// Paso CRS1: the launcher is closed: stop what is still downloading
DownloadGui::~DownloadGui()
{
    mpGameState->cancel = true;
    mpCatalogState->cancel = true;
}

bool DownloadGui::start()
{
    return false;
}

void DownloadGui::pumpEvent(const std::shared_ptr<CEvent> &evPtr)
{
}

void DownloadGui::tryDownloadCatalogueFile()
{
#ifdef DOWNLOADER
    // Try to download the catalogue file in the background
    GameDownloader *pCatalogueDownloader =
                new GameDownloader(mpCatalogState->progress,
                                   mpCatalogState->errorCode,
                                   mpCatalogState->cancel);
    pCatalogueDownloader->setupDownloadCatalogue(true);
    pCatalogueDownloader->keepAlive(mpCatalogState);

    mpPlusMorebutton->enable(false);
    mpPlusMorebutton->setText("Scanning...");

    mpCatalogDownloadThread = gThreadPool->start(pCatalogueDownloader,
                          "Loading catalogue file in the background");
#endif // DOWNLOADER
}

void DownloadGui::verifyGameStore(std::vector<GameEntry> &entries)
{
    mpCatalogState->progress = 0;
    mpCatalogState->cancel = false;

#ifdef DOWNLOADER

    GameDownloader gameDownloader(mpCatalogState->progress,
                                  mpCatalogState->errorCode,
                                  mpCatalogState->cancel);

    std::vector< std::string > missingList;

    // First try
    gameDownloader.checkForMissingGames( missingList );

    if(!gameDownloader.hasCatalog())
    {
        std::stringstream ss;

        const auto cataFile   = gameDownloader.catalogFName();
        const auto searchPath = GetFirstSearchPath();

        ss << "You seem not to have a game catalog.\n";
        ss << "The file is called " << "\"" << cataFile  <<  "\" \n";
        ss << "I can try to download it or \n";
        ss << "you copy one into:\n";
        ss << "\"" << searchPath << "\".\n";

        std::string msg(ss.str());

        showMessageBox(msg);
    }

    // If no games in the store found and you don't yet have games, gray button out
    if(missingList.empty())
    {
        if(!entries.empty())
        {
            mpPlusMorebutton->setText("Empty Store");
            mpPlusMorebutton->enable(false);
        }
    }        

    mGameCatalogue = gameDownloader.getGameCatalogue();

#endif // DOWNLOADER
}

void DownloadGui::render()
{
    if(mClosed)
        return;

    if(mpGameStoreDialog)
        mpGameStoreDialog->processRendering();
}

void DownloadGui::pullGame(const int selection)
{
#ifdef DOWNLOADER
    assert(selection >= 0);

    if(selection < 0)
        return;

    // Start downloading the game
    const auto gameFileName = mGameCatalogue[size_t(selection)].mLink;
    const auto gameName = mGameCatalogue[size_t(selection)].mName;

    mDownloading = true;
    mpDloadTitleText->setText("Downloading Game...");

    mpGameState->cancel = false;

    mpDloadProgressCtrl->enableFancyAnimation(true);

    GameDownloader *pDownloader = new GameDownloader(mpGameState->progress,
                                                     mpGameState->errorCode,
                                                     mpGameState->cancel,
                                                     gameFileName,
                                                     gameName);
    pDownloader->keepAlive(mpGameState);
    mpGameDownloadThread = gThreadPool->start(pDownloader, "Game Downloader started!");
#endif // DOWNLOADER
}

void DownloadGui::ponder(const float deltaT)
{
    int ret;
    if(gThreadPool->finalizeIfReady(mpCatalogDownloadThread, &ret))
    {
        mpPlusMorebutton->setText("+ More");

        if(ret == 0) // if everything went fine
        {
            mpPlusMorebutton->enable(true);
        }
        else
        {
            mpPlusMorebutton->enable(false);
        }

        gEventManager.add("verifyGameStoreEvent");
        mpCatalogDownloadThread = nullptr;
    }

    if(mClosed)
        return;

    if(mpGameStoreDialog)
    {
        // Command (Keyboard/Joystick) events for the game center dialog
        for( int cmd = IC_LEFT ; cmd < MAX_COMMANDS ; cmd++ )
        {
            if( gInput.getPressedCommand(cmd) )
            {
                const std::shared_ptr<CEvent> cmdEvent(
                            new CommandEvent( static_cast<InpCmd>(cmd) ));
                mpGameStoreDialog->sendEvent(cmdEvent);
                break;
            }
        }

        mpGameStoreDialog->processLogic();
    }

    // Update the description if selection changed
    int sel = mpGSSelList->getSelection();

    if(sel == -1)
        return;

    if(mLastStoreSelection != sel &&
        size_t(sel) < mGameCatalogue.size())
    {
        auto &gameEntry = mGameCatalogue[size_t(sel)];

        mpDDescriptionText->setText(gameEntry.mDescription);

        mpCurrentDownloadBmp->setBitmapPtr(gameEntry.mBmpPtr);

        mLastStoreSelection = sel;
    }

    // Disable some dialog elements while downloading
    if(mDownloading)
    {
        mpGSSelList->enable(false);
        mpDloadCancel->enable(true);
        mpDloadBack->enable(false);
        mpDloadDownload->enable(false);
    }


    if(mpGameState->progress >= 1000)
    {
        mFinishedDownload = true;
    }

    // When everything is done, The launcher should be restarted, for searching new games.
    if( mFinishedDownload &&
        mpGameDownloadThread->finished &&
        mpDloadProgressCtrl->finished() )
    {
        mpGameStoreDialog = nullptr;
        gEventManager.add(new GMSwitchToGameLauncher() );
    }
}


void DownloadGui::setupDownloadDialog()
{
#ifdef DOWNLOADER
    mpGameStoreDialog.reset(  new CGUIDialog( GsRect<float>(0.1f, 0.1f, 0.8f, 0.85f),
                                              CGUIDialog::FXKind::EXPAND )  );
    mpGameStoreDialog->initEmptyBackground();

    mFinishedDownload = 0;
    mpGameState->progress = 0;
    mDownloading = false;
    mpGameState->errorCode = 0;

    int progress = 0;
    bool cancel = false;
    GameDownloader gameDownloader(progress, mpGameState->errorCode, cancel);

    std::vector< std::string > missingList;
    gameDownloader.checkForMissingGames( missingList );

    // Selection List
    mpGSSelList =
            mpGameStoreDialog->add(
                new GsTextSelectionList(
                          GsRect<float>(0.01f, 0.04f, 0.50f, 0.65f) ) );

    mpGSSelList->setBackgroundColor( GsColor(0xFF, 0xFF, 0xFF) );

    auto gamePuller = [this](){this->pullGame(mpGSSelList->getSelection());};

    if(!missingList.empty())
    {
        // Create the selection list
        for( auto &gameName : missingList )
        {
            mpGSSelList->addText(gameName);
        }

        mpGSSelList->setSelection(0);
        mpGSSelList->setConfirmButtonEvent(gamePuller);
    }

    mpGSSelList->setBackButtonEvent(new GMQuit());

    // Title
    mpDloadTitleText = std::dynamic_pointer_cast<GsText>(
            mpGameStoreDialog->add(new GsText("Select your Game for Download",
                                                       GsRect<float>(0.0f, 0.0f,
                                                                     1.0f, 0.05f)))
                                                           );

    // Create an empty Bitmap control for the preview
    mpCurrentDownloadBmp =
            mpGameStoreDialog->add(
                new GsBitmapBox(GsRect<float>(0.51f, 0.04f, 0.48f, 0.38f)));


    // Description Text Box
    mpDDescriptionText = std::dynamic_pointer_cast<GsText>(
            mpGameStoreDialog->add(new GsText("Description",
                                                       GsRect<float>(0.01f, 0.70f,
                                                                     0.98f, 0.05f))
                                          ) );



    // Progress Bar
    mpDloadProgressCtrl = std::dynamic_pointer_cast<GsProgressBar>(
            mpGameStoreDialog->add(
                    new GsProgressBar(mpGameState->progress,
                                      mpGameState->errorCode,
                                      GsRect<float>(0.1f, 0.8f, 0.8f, 0.05f))));

    // Bottom Controls
    mpDloadBack = std::dynamic_pointer_cast<GsButton>(
            mpGameStoreDialog->add(
                    new GsButton( "< Back",
                                  GsRect<float>(0.100f, 0.865f, 0.25f, 0.07f),
                                  [&]()
                                  {
                                    if(mpMsgDialog)
                                        mpMsgDialog = nullptr;
                                    if(mpGameStoreDialog)
                                        mpGameStoreDialog = nullptr;

                                    mClosed = true;

                                  } ) ));

    mpDloadCancel = std::dynamic_pointer_cast<GsButton>(
            mpGameStoreDialog->add(
                    new GsButton( "Cancel",
                                  GsRect<float>(0.375f, 0.865f, 0.25f, 0.07f),
                                  [&]()
                                  {
                                    mpGameState->cancel = true;
                                    mpDloadCancel->enable(false);
                                    mpDloadProgressCtrl->setUserAbort(true);
                                  },
                                  -1,
                                  1.0f, 0.675f, 0.675f)) );

    mpDloadCancel->enable(false);
    mpDloadDownload = std::dynamic_pointer_cast<GsButton>(
            mpGameStoreDialog->add(
                    new GsButton( "Download",
                                  GsRect<float>(0.650f, 0.865f, 0.25f, 0.07f),
                                  gamePuller)));


    mGameCatalogue = gameDownloader.getGameCatalogue();
#endif

    mClosed = false;
}
