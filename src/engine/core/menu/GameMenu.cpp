#include "GameMenu.h"
#include <graphics/GsGraphics.h>
#include <base/video/CVideoDriver.h>

#include <widgets/GsMenuController.h>
#include <string>
#include <vector>

bool NetTest_GetChatLine(int i, std::string& text, Uint32& ageMs);   // Paso K4-53a2: lives in NetTest.cpp

// Paso K4-53a2: Keen 4: the last 2 notices (JOINED, LEFT...) on top of the menu, which covers the whole screen
static void DrawNoticesOverMenu()
{
    std::vector<std::string> notices;
    for (int i = 0; i < 8; i++)
    {
        std::string text;
        Uint32 age = 0;
        if (NetTest_GetChatLine(i, text, age) && age < 6000)   // each one shows for 6 seconds
            notices.push_back(text);
    }
    if (notices.empty())
        return;

    auto &Font = gGraphics.getFontLegacy(0);
    const Uint32 oldColor = Font.getFGColor();
    GsWeakSurface weak(gVideoDriver.getBlitSurface());
    SDL_Surface *screen = gVideoDriver.getBlitSurface();
    Font.setupColor(weak.mapRGB(255, 255, 255));
    const int rowH = Font.getPixelTextHeight() + 1;
    int y = gVideoDriver.getVidConfig().mHorizBorders + 4;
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

GameMenu::GameMenu( const GsRect<float>& rect,
                    const Style &style,
                    const bool replayMusicAfterClose) :
CBaseMenu( rect, CGUIDialog::FXKind(0) ),
mStyle(style)
{
    if(style == Style::GALAXY)
    {
        GsRect<float> dlgRect(0.25f, 0.282f, 0.45f, 0.5f);
        mpMenuDialog->setRect(dlgRect);

        mpReturnButton =
            mpMenuDialog->add( new GameButton( "< back",
                                               new CloseMenuEvent(replayMusicAfterClose),
                                               style) );

        mpReturnButton->setRect(GsRect<float>(0.01f, 0.01f,
                                              0.15f/dlgRect.dim.x,
                                              0.05f/dlgRect.dim.y));

    }
    else if(style == Style::VORTICON)
    {
        GsRect<float> dlgRect(0.15f, 0.282f, 0.70f, 0.6f);
        mpMenuDialog->setRect(dlgRect);


        GsRect<float> buttonRect(-0.10f, -0.15f,
                                 0.17f/dlgRect.dim.x,
                                 0.08f/dlgRect.dim.y);

        mpReturnButton =
            mpMenuDialog->add( new GameButton( "< back",
                                               buttonRect,
                                               new CloseMenuEvent(replayMusicAfterClose),
                                               Style::VORTICON) );
        mpReturnButton->enableBackground(true);
        mpReturnButton->enableBorder(true);
        mpReturnButton->enableCenteringH(true);
        mpReturnButton->setEnabledColor(GsColor(0xCF,0x1F,0x1F));
    }
    else
    {
        const auto localRect = mpMenuDialog->getRect();

        mpReturnButton =
            mpMenuDialog->add(
                    new GsButton( "< back",
                                  GsRect<float>(-0.05f, -0.05f,
                                                0.06f/localRect.dim.x,
                                                0.06f/localRect.dim.y),
                                                new CloseMenuEvent(replayMusicAfterClose)) );
    }


    mpReturnButton->setHovered(true);

    const auto & backgndFnc = gMenuController.mBackroundDrawFcn;

    if(backgndFnc)
    {
        initBackground = &GameMenu::initBackgroundNoStyle;
    }
    else
    {
        if(style == Style::GALAXY)
        {
            initBackground = &GameMenu::initGalaxyBackground;
        }
        else if(style == Style::VORTICON)
        {
            initBackground = &GameMenu::initVorticonBackground;
        }
        else
        {
            initBackground = &GameMenu::initBackgroundNoStyle;
        }
    }

    (this->*initBackground)();
}

void GameMenu::setProperty( const Property newProperty )
{
    mpReturnButton->setText( newProperty == CLOSEABLE ? "close" : "back" );

    auto rect = mpReturnButton->getRect();
    mpReturnButton->setRect(rect);
}

void GameMenu::initGalaxyBackground()
{
    GsBitmap backgroundBmp( *gGraphics.getBitmapFromStr(0, "KEENSWATCH") );

    GsRect<Uint16> gameRes = gVideoDriver.getGameResolution();
    backgroundBmp.scaleTo(gameRes);

    GsRect<Uint16> bmpRect(backgroundBmp.width(), backgroundBmp.height());

    GsWeakSurface swatchSfc(backgroundBmp.getSDLSurface());

    mBackground.create( 0, bmpRect.dim.x, bmpRect.dim.y, RES_BPP, 0, 0, 0, 0);
    swatchSfc.blitTo(mBackground);
   

    // Besides the Background Bitmap we need to draw two lines
    SDL_Rect scoreRect;
    scoreRect.w = (15*gameRes.dim.x)/32;
    scoreRect.h = gameRes.dim.y/200;
    scoreRect.x = gameRes.dim.x/4;
    scoreRect.y = 55;

    if(gameRes.dim.y > 200) // This will display the line score correctly.
    {
        scoreRect.y = (scoreRect.y*gameRes.dim.y)/202;
    }

    mBackground.fillRGB(scoreRect, 84, 234, 84);

    GsRect<float> rect = mpMenuDialog->getRect();
    const SDL_Rect sdlRect = gVideoDriver.toBlitRect(rect);

    // check if resolution still match to background. If not update it.
    const auto bgRectW = sdlRect.w;
    const auto bgRectH = sdlRect.h;

    mCachedBgRect.dim.x = bgRectW;
    mCachedBgRect.dim.y = bgRectH;
}

void GameMenu::initVorticonBackground()
{
    GsRect<float> rect = mpMenuDialog->getRect();

    const SDL_Rect sdlRect = gVideoDriver.toBlitRect(rect);
    mCachedBgRect.dim.x = sdlRect.w;
    mCachedBgRect.dim.y = sdlRect.h;
    mBackground.create(0, sdlRect.w, sdlRect.h, RES_BPP, 0, 0, 0, 0);

    const auto numLegFonts = gGraphics.getNumLegacyFonts();
    if(numLegFonts <= 1)
       return;

    // Now lets draw the text of the list control
    auto &Font = gGraphics.getFontLegacy(1);

    SDL_Surface *backSfc = mBackground.getSDLSurface();

    // Draw the characters for the classical vorticon menu

    // Start with the blank space (normally it's white. Might be different in some mods)
    for( int x=8 ; x<sdlRect.w-8 ; x+=8 )
    {
        for( int y=8 ; y<sdlRect.h-8 ; y+=8 )
        {
            Font.drawCharacter( backSfc, 32,
                                Uint16(x), Uint16(y) );
        }
    }

    // Now draw the borders
    mpMenuDialog->drawBorderRect(backSfc, sdlRect);
}

void GameMenu::initBackgroundNoStyle()
{
    GsRect<float> rect = mpMenuDialog->getRect();

    const SDL_Rect sdlRect = gVideoDriver.toBlitRect(rect);
    mCachedBgRect.dim.x = sdlRect.w;
    mCachedBgRect.dim.y = sdlRect.h;
    mBackground.create(0, sdlRect.w, sdlRect.h, RES_BPP, 0, 0, 0, 0);

    GsColor backColor(0xFF, 0xFF, 0xFF);
    GsColor borderColor(0x7F, 0x7F, 0x7F);

    mBackground.fillRGBA(backColor);
    mBackground.fillRGBA(GsRect<Uint16>(0, 0, sdlRect.w, 1), borderColor);
    mBackground.fillRGBA(GsRect<Uint16>(0, 0, 1, sdlRect.h), borderColor);
    mBackground.fillRGBA(GsRect<Uint16>(0, sdlRect.h-1, sdlRect.w, 1 ), borderColor);
    mBackground.fillRGBA(GsRect<Uint16>(sdlRect.w-1, 0, 1, sdlRect.h), borderColor);

    const auto & backgndFnc = gMenuController.mBackroundDrawFcn;

    if(backgndFnc)
        backgndFnc(mBackground);
}

// Processes the stuff that the menus have in common
void GameMenu::ponder(const float deltaT)
{
    CBaseMenu::ponder(deltaT);
}


void GameMenu::setMenuLabel(const std::string &label)
{
    if(mStyle == Style::GALAXY)
    {
        CBaseMenu::setMenuLabel(label);
    }
}

void GameMenu::render()
{
    GsRect<float> rect = mpMenuDialog->getRect();
    const SDL_Rect sdlRect = gVideoDriver.toBlitRect(rect);

    // check if resolution still match to background. If not update it.
    const auto bgRectW = sdlRect.w;
    const auto bgRectH = sdlRect.h;

    if(bgRectW != mCachedBgRect.dim.x ||
       bgRectH != mCachedBgRect.dim.y)
    {
        (this->*initBackground)();
        return;
    }

    GsWeakSurface blit(gVideoDriver.getBlitSurface());

    if(!mBackground.empty())
    {        
        if(mStyle == Style::GALAXY)
        {
            mBackground.blitTo(blit);
        }
        else
        {
            mBackground.blitTo(blit, sdlRect);
        }
    }

    CBaseMenu::render();

    if (mStyle == Style::GALAXY)
        DrawNoticesOverMenu();   // Paso K4-53a2
}
