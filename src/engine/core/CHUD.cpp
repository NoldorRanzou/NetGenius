/*
 * CHUD.cpp
 *
 *  Created on: 01.07.2010
 *      Author: gerstrong
 */

#include "CHUD.h"
#include "engine/core/CCamera.h"
#include "engine/core/CBehaviorEngine.h"
#include "engine/core/Playerdefines.h"
#include "engine/core/spritedefines.h"
#include "graphics/GsGraphics.h"

#include <base/video/CVideoDriver.h>
#include <base/interface/StringUtils.h>
#include <base/CInput.h>  // Paso 56: to know if TAB is held
#include <string>
extern bool DEATHMATCH;  // Paso 139: lives in CPlayGameLevel.cpp
extern int gDMLives;     // Paso 139: lives in CPlayGameLevel.cpp
int NetTest_GetDMLives();   // 1.0.1: lives in NetTest.cpp
std::string NetTest_GetPlayerName(int slot);  // Paso 61: lives in NetTest.cpp
int NetTest_GetPlayerPing(int slot);  // Paso 133: lives in NetTest.cpp
bool NetTest_GetChatNow(std::string& text);  // Paso CHA1: lives in NetTest.cpp
bool Chat_IsTyping();  // Paso 205: lives in CInput.cpp
bool Input_IsScoreboardHeld();  // Paso TAB5: lives in CInput.cpp
bool Chat_IsTeamMode();  // Paso 218: lives in CInput.cpp
const std::string& Chat_GetTypingText();  // Paso 206: lives in CInput.cpp
void NetTest_Notice(const std::string& text);  // Paso 209: lives in NetTest.cpp
extern bool gTeams;                   // Paso 311: lives in CPlayGameLevel.cpp
int NetTest_GetPlayerTeam(int slot);  // Paso 311: lives in NetTest.cpp
bool NetTest_IsSpectator();  // Paso 179b: lives in NetTest.cpp
bool NetSpec_IsWatching();   // Paso CHA1: lives in CMapPlayGalaxy.cpp
bool Vort_IsWatching();      // Paso CHA1: lives in CPlayGameVorticon.cpp
bool Vort_HostIsOut();       // Paso LIV1: lives in CPlayGameVorticon.cpp
static bool HUD_OnlyWatching() { return NetTest_IsSpectator() || Vort_HostIsOut(); }   // Paso LIV1: no box of its own
int NetTest_GetSpectatorCount();  // Paso 180d: lives in NetTest.cpp
bool NetTest_GetSpectator(int i, std::string& name, int& ping);  // Paso 180d: lives in NetTest.cpp
bool NetTest_IsSlotActive(int slot);  // Paso 121: lives in NetTest.cpp
bool NetTest_IsMatchOver();             // Paso K4-40b: lives in NetTest.cpp
int NetTest_GetMatchScore(int slot);    // Paso K4-40b: lives in NetTest.cpp
bool NetTest_GetObituary(int i, std::string& text);   // Paso K4-56a: lives in NetTest.cpp
int NetTest_GetClock();   // Paso K4-58b: lives in NetTest.cpp
#include "engine/keen/galaxy/res/NetKeenGfx.h"   // Paso K4-60b: bomb pictures
extern int gNetKeenSpriteBase;                   // Paso K4-60b: lives in CEGAGraphicsGalaxy.cpp
// Paso K4-65a: what our Keen is carrying, for the icons next to the HUD box
extern int gK4LaserType[8];              // lives in CPlayerBase.cpp (1 = triple, 2 = rapid)
extern int gK4LaserShots[8];
extern Uint32 gDoubleUntil[8];           // lives in CPlayerItems.cpp (Keen 1)
bool NetDM_IsShielded(int idx);          // lives in CMapPlayGalaxy.cpp
int NetTest_GetPlayerFlags(int i);       // lives in NetTest.cpp (4 = shield on)
int NetTest_GetServerLevel();            // lives in NetTest.cpp (-1 = we are not a client)

// Paso K4-56a: who killed whom, on the right side of the screen
static void HUD_DrawObituaries(GsWeakSurface &blit, GsFontLegacy &font, int y)
{
    SDL_Surface *screen = gVideoDriver.getBlitSurface();
    const int rowH = font.getPixelTextHeight() + 2;
    for (int i = 0; i < 3; i++)
    {
        std::string text;
        if (!NetTest_GetObituary(i, text))
            continue;
        const int w = (int)font.calcPixelTextWidth(text);
        const int x = screen->w - w - 4;
        SDL_Rect strip;   // black strip behind the letters
        strip.x = x - 2;
        strip.y = y - 1;
        strip.w = (Uint16)(w + 4);
        strip.h = (Uint16)rowH;
        SDL_FillRect(screen, &strip, SDL_MapRGB(screen->format, 0, 0, 0));
        font.drawFont(blit, text, x, y, false);
        y += rowH;
    }
}

// Paso CHA1: the last chat message, in one line, like the games of the Build engine.
// "y" is the last row of the screen: if we are typing or watching, that row is taken and the message goes above it
static void HUD_DrawChat(GsWeakSurface &blit, GsFontLegacy &font, int y, const int rowH)
{
    std::string text;
    if (!NetTest_GetChatNow(text))
        return;
    const bool watching = (gBehaviorEngine.getEpisode() >= 4) ? NetSpec_IsWatching() : Vort_IsWatching();
    if (Chat_IsTyping() || watching)
        y -= rowH + 2;
    SDL_Surface *screen = gVideoDriver.getBlitSurface();
    SDL_Rect strip;   // black strip behind the letters, so they can be read
    strip.x = 2;
    strip.y = y - 1;
    strip.w = (Uint16)(font.calcPixelTextWidth(text) + 4);
    strip.h = (Uint16)rowH;
    SDL_FillRect(screen, &strip, SDL_MapRGB(screen->format, 0, 0, 0));
    font.drawFont(blit, text, 4, y, false);
}

// Paso 311: which color a player's Keen uses (same rule as paso 310)
static int HUD_WantedVar(int id)
{
    if (DEATHMATCH && gTeams && id >= 0 && id < 8)
        return 8 + NetTest_GetPlayerTeam(id);  // 8 = RED, 9 = BLUE
    return id;
}

static int gHudShownVar[8] = {-1,-1,-1,-1,-1,-1,-1,-1};  // Paso 311b: color drawn in each HUD now


static int gHudScores[8] = {0}; // Score of each player, shared by all HUD boxes
static int gPrevScores[8] = {0}; // Scores of the previous frame
static int gWinner = -1;                   // Who won the last round (-1 = nobody)
static Uint32 gWinUntil = 0;               // Until when the WINS message is shown
static int gPrevTimeLeft = -1;             // Clock of the previous frame
extern int gTimeLeftSec;  // Seconds left in the round (lives in CPlayGameLevel.cpp)
int gNetTimeLeftSec = -1;  // Clock received from the server (clients only)
int gHudHealth[8] = {100, 100, 100, 100, 100, 100, 100, 100};  // Step F1-5: health of each player, filled by CPlayGameLevel.cpp
int gHudBombs[8] = {0};  // Step F4-2: bombs of each player, filled by CPlayGameLevel.cpp
// Paso K4-65b: Keen 1: active effects of each player, for the icons; filled by CPlayGameLevel.cpp
int gHudLaser[8] = {0};       // 0 = normal, 1 = triple, 2 = rapid
bool gHudDouble[8] = {false};
bool gHudShield[8] = {false};

// Paso K4-65b: draws one of the item pictures (the same ones Keen 4 uses) straight on the screen
static void HUD_DrawItemIcon(const int picture, const int x, const int y)
{
    static const Uint8 ega[16][3] = {
        {0,0,0},    {0,0,170},   {0,170,0},   {0,170,170},  {170,0,0},   {170,0,170},  {170,85,0},  {170,170,170},
        {85,85,85}, {85,85,255}, {85,255,85}, {85,255,255}, {255,85,85}, {255,85,255}, {255,255,85}, {255,255,255} };
    SDL_Surface *scr = gVideoDriver.getBlitSurface();
    const NetKeenPic &pic = gNetKeenPics[picture];
    for (int py = 0; py < pic.h; py++)
    {
        for (int px = 0; px < pic.w; px++)
        {
            const char c = pic.pix[py*pic.w + px];
            if (c == '.')
                continue;   // see-through
            const Uint8 *rgb = ega[(c <= '9') ? c - '0' : c - 'A' + 10];
            SDL_Rect dot;
            dot.x = x + px;  dot.y = y + py;
            dot.w = 1;       dot.h = 1;
            SDL_FillRect(scr, &dot, SDL_MapRGB(scr->format, rgb[0], rgb[1], rgb[2]));
        }
    }
}

// Paso HUD1: is everybody playing on this PC, on the same screen? (no server and no connection)
bool NetTest_IsOnline();              // lives in NetTest.cpp
bool NetKeen_HasCharacter(int slot);  // lives in CEGAGraphicsGalaxy.cpp
static bool HUD_IsLocalGroup()
{
    return !NetTest_IsOnline() && gBehaviorEngine.numPlayers() > 1;
}

// Paso HUD1: CO-OP on one PC: every player's box, side by side, like the original game
static bool HUD_ShowAllBoxes()
{
    return HUD_IsLocalGroup() && !DEATHMATCH;
}

// Paso HUD2: Deathmatch on one PC: a strip at the bottom with one cell per player
static bool HUD_ShowStrip()
{
    return HUD_IsLocalGroup() && DEATHMATCH;
}

static int gStripCharges[8] = {0};  // Paso HUD2: shots and lives of each player; every HUD writes its own
static int gStripLives[8] = {0};

static const int STRIP_CELL_W = 40;   // 8 cells fill the 320 pixels of the game

// Paso HUD2: small number (5x7 pixels per digit), the same in all the episodes
static void HUD_DrawSmallNumber(SDL_Surface *scr, const int number, int x, const int y, const Uint32 color)
{
    static const char *digits[10] = {   // 7 rows of 5 pixels
        "01110100011001110101110011000101110", "00100011000010000100001000010001110",
        "01110100010000100110010001000011111", "01110100010000100110000011000101110",
        "00010001100101010010111110001000010", "11111100001111000001000011000101110",
        "01110100001111010001100011000101110", "11111000010001000100010000100001000",
        "01110100011000101110100011000101110", "01110100011000101111000010000101110" };
    for (const char c : itoa(std::min(99, std::max(0, number))))
    {
        for (int i = 0; i < 35; i++)
        {
            if (digits[c - '0'][i] != '1')
                continue;
            SDL_Rect dot;
            dot.x = x + i % 5;  dot.y = y + i / 5;
            dot.w = 1;          dot.h = 1;
            SDL_FillRect(scr, &dot, color);
        }
        x += 6;
    }
}

// Paso HUD2: draws the whole strip: face, shots, bombs, lives (if they are limited) and health bar
static void HUD_DrawStrip()
{
    SDL_Surface *scr = gVideoDriver.getBlitSurface();
    const bool galaxy = gBehaviorEngine.getEpisode() >= 4;
    const bool showLives = gDMLives > 0;
    const int n = std::min((int)gBehaviorEngine.numPlayers(), 8);
    const int cellH = showLives ? 36 : 27;
    const int left = (scr->w - n * STRIP_CELL_W) / 2;
    const int top = scr->h - cellH;

    auto color = [&](const int r, const int g, const int b) { return SDL_MapRGB(scr->format, r, g, b); };
    auto fill = [&](const int x, const int y, const int w, const int h, const Uint32 c)
    {
        SDL_Rect r;
        r.x = x;  r.y = y;  r.w = w;  r.h = h;
        SDL_FillRect(scr, &r, c);
    };
    const Uint32 white = color(255, 255, 255);

    SDL_Rect oldClip;
    SDL_GetClipRect(scr, &oldClip);

    for (int i = 0; i < n; i++)
    {
        const int x = left + i * STRIP_CELL_W;
        const int hp = std::max(0, gHudHealth[i]);

        // Frame and black inside. White frame = the camera follows this player
        fill(x, top, STRIP_CELL_W, cellH, i == CCamera::getLead() ? white : color(85, 85, 85));
        fill(x + 1, top + 1, STRIP_CELL_W - 2, cellH - 2, color(0, 0, 0));

        // Face: the top of the player's own picture
        int var = HUD_WantedVar(i);
        if (galaxy && NetKeen_HasCharacter(i))
            var = i;   // a NetKeen character already wears its team's colour
        GsSprite &keen = gGraphics.getSprite(var, galaxy ? 23 : pMapDOWNFRAME);   // 23 = Keen looks at us (Keen 4, 5 and 6)
        if (!keen.empty())
        {
            SDL_Rect face;
            face.x = x + 2;  face.y = top + 3;
            face.w = 16;     face.h = galaxy ? 16 : 11;
            if (!galaxy)
                face.y += 3;
            SDL_SetClipRect(scr, &face);
            keen.drawSprite(face.x + (16 - (int)keen.getWidth()) / 2, face.y,
                            keen.getWidth(), keen.getHeight(), 255);
            SDL_SetClipRect(scr, &oldClip);
        }

        // Shots
        const int iconX = x + 19, numX = x + 27;
        int y = top + 2;
        if (!gBehaviorEngine.getPhysicsSettings().player.infiniteAmmo)
        {
            fill(iconX, y + 2, 7, 2, color(255, 85, 85));
            fill(iconX, y + 4, 2, 3, color(170, 170, 170));
            HUD_DrawSmallNumber(scr, gStripCharges[i], numX, y, white);
        }

        // Bombs
        y += 9;
        fill(iconX + 1, y + 1, 4, 6, color(85, 85, 255));
        fill(iconX, y + 2, 6, 4, color(85, 85, 255));
        fill(iconX + 5, y, 1, 1, color(255, 255, 85));
        HUD_DrawSmallNumber(scr, gHudBombs[i], numX, y, white);

        // Lives, only if they are limited: a heart
        if (showLives)
        {
            y += 9;
            const Uint32 red = color(255, 85, 85);
            fill(iconX, y + 1, 2, 2, red);
            fill(iconX + 3, y + 1, 2, 2, red);
            fill(iconX, y + 2, 5, 2, red);
            fill(iconX + 1, y + 4, 3, 1, red);
            fill(iconX + 2, y + 5, 1, 1, red);
            HUD_DrawSmallNumber(scr, gStripLives[i], numX, y, white);
        }

        // Health bar: green, yellow or red. At least 1 pixel while alive
        const int barY = top + cellH - 6;
        const int barMax = STRIP_CELL_W - 4;
        fill(x + 2, barY, barMax, 4, color(60, 60, 60));
        const int bar = (hp > 0) ? std::max(1, std::min(hp, 100) * barMax / 100) : 0;
        if (bar > 0)
            fill(x + 2, barY, bar, 4, hp > 60 ? color(85, 255, 85) : hp > 25 ? color(255, 255, 85) : color(255, 85, 85));

        // Active effects: their icons over the cell, only while they last
        if (hp > 0)
        {
            const int laser = galaxy ? (gK4LaserShots[i] > 0 ? gK4LaserType[i] : 0) : gHudLaser[i];
            const bool twice = galaxy ? SDL_GetTicks() < gDoubleUntil[i] : gHudDouble[i];
            const bool shield = galaxy ? NetDM_IsShielded(i) : gHudShield[i];
            int effectX = x;
            auto showIcon = [&](const int picture)
            {
                HUD_DrawItemIcon(picture, effectX, top - 17);
                effectX += 12;
            };
            if (laser == 1) showIcon(NK_SPR_TRIPLE);
            if (laser == 2) showIcon(NK_SPR_RAPID);
            if (twice)      showIcon(NK_SPR_DOUBLE);
            if (shield)     showIcon(NK_SPR_SHIELD);
        }
    }
}
// 1.0.1: Keen 4-6 in Deathmatch: a panel like the one of NetKeen: health and bombs above, kills and shots below.
// Pictures: one character per pixel, the 16 EGA colours ('.' = nothing)
struct HudPic { int w, h; const char *pix; };
static const HudPic HUD_CROSS = {10, 10,
    "...CCCC..." "...444C..." "...444C..." "CC4444CCCC" "444444444C"
    "444444444C" "444444444C" "...444C..." "...444C..." "...444C..."};
static const HudPic HUD_BOMB = {9, 10,
    ".......FE" ".....FF.." "........." "7F.7F78.." "F..F.F.7."
    "7F.7F7.7." ".......8." "F....F8.." ".FFFF.8.." ".....8..."};
static const HudPic HUD_TARGET = {16, 13,
    ".....CCCCCC....." "...CC..CC..CC..." "..C..22CC2...C.." ".C..2EECCE2...C."
    "CC.2EEECCEE2..CC" "C..2EEECCEE2...C" "CCCCCCCCCCCCCCCC" "C..2EEECC......C"
    "CC..2EECC7778.CC" ".C.....CC.778.C." "..C....CC....C.." "...CC..CC..CC..." ".....CCCCCC....."};
static const HudPic HUD_GUN = {11, 8,
    "...8.....7." "..82....7F." "..82A7A77FC" ".8222828874" ".822A....7."
    ".822A......" ".822A......" ".882A......"};
static const HudPic HUD_HEART = {9, 8,
    ".CC...CC." "CCCC.CCCC" "C44CCC44C" "C4444444C" ".C44444C." "..C444C.." "...C4C..." "....C...."};

static const int HUD_ROW_H = 13;   // height of each black box

// One black box with a picture and a number. Returns its width
static int HUD_DrawPanelBox(SDL_Surface *scr, const HudPic &pic, const int picX, const int picY,
                            const int number, const size_t digits, const int minW, const int x, const int y)
{
    static const Uint8 ega[16][3] = {
        {0,0,0},    {0,0,170},   {0,170,0},   {0,170,170},  {170,0,0},   {170,0,170},  {170,85,0},  {170,170,170},
        {85,85,85}, {85,85,255}, {85,255,85}, {85,255,255}, {255,85,85}, {255,85,255}, {255,255,85}, {255,255,255} };
    auto fill = [&](const int fx, const int fy, const int w, const int h, const int c)
    {
        SDL_Rect r;
        r.x = fx;  r.y = fy;  r.w = w;  r.h = h;
        SDL_FillRect(scr, &r, SDL_MapRGB(scr->format, ega[c][0], ega[c][1], ega[c][2]));
    };

    const std::string plain = itoa(number < 0 ? -number : number);
    const size_t places = std::max(digits, plain.size() + (number < 0 ? 1 : 0));
    const int w = std::max(minW, picX + pic.w + 1 + (int)places * 8 + 3);

    fill(x + 1, y, w - 2, HUD_ROW_H, 0);       // the box, without its four corners
    fill(x, y + 1, w, HUD_ROW_H - 2, 0);

    const int numX = x + w - 3 - (int)places * 8;
    gGraphics.drawDigits(getRightAlignedString(plain, places), numX, y + 2, scr);
    if (number < 0)                            // the digits of the game have no minus sign
    {
        const int minusX = numX + (int)(places - plain.size() - 1) * 8;
        fill(minusX, y + 2, 8, 8, 0);
        fill(minusX + 2, y + 5, 5, 1, 12);
    }

    for (int i = 0; i < pic.w * pic.h; i++)
    {
        const char c = pic.pix[i];
        if (c != '.')
            fill(x + picX + i % pic.w, y + picY + i / pic.w, 1, 1, (c <= '9') ? c - '0' : c - 'A' + 10);
    }
    return w;
}

// The whole panel. Returns its width (the icons of the active effects go to its right)
static int HUD_DrawNetKeenPanel(const int id, const int x, const int y, const int frags, const int shots, const int lives)
{
    SDL_Surface *scr = gVideoDriver.getBlitSurface();
    const int gap = 3;

    int top = HUD_DrawPanelBox(scr, HUD_CROSS, 5, 1, std::max(0, gHudHealth[id]), 3, 45, x, y) + gap;
    top += HUD_DrawPanelBox(scr, HUD_BOMB, 5, 2, gHudBombs[id], 1, 28, x + top, y);

    int y2 = y + HUD_ROW_H + 2;
    int bottom = HUD_DrawPanelBox(scr, HUD_TARGET, 2, 0, frags, 2, 37, x, y2);
    if (!gBehaviorEngine.getPhysicsSettings().player.infiniteAmmo)
        bottom += gap + HUD_DrawPanelBox(scr, HUD_GUN, 4, 3, shots, 2, 36, x + bottom + gap, y2);

    if (NetTest_GetDMLives() > 0)   // LIVES: only when they are limited
        HUD_DrawPanelBox(scr, HUD_HEART, 5, 2, std::max(0, lives), 2, 37, x, y2 + HUD_ROW_H + 2);
    return std::max(top, bottom);
}

const int EFFECT_TIME = 10;
const int EFFECT_SPEED = 10;

CHUD::CHUD(uint32_t &score, signed char &lives,
           signed int &charges, const int playerIdx,
           const int spriteVar) :
m_score(score),
mLives(lives),
m_charges(charges),
mOldScore((int32_t)score),
mOldCharges(charges)
{
    setup(playerIdx, spriteVar);
}

void CHUD::createHUDBlit()
{        
    mHUDBlit.createRGBSurface(mRenderRect.SDLRect());
    mHUDBlit.makeBlitCompatible();    
}

void CHUD::setup(const int playerIdx,
                 const int spriteVar)
{
    mId = playerIdx;

    mRenderRect.pos.x = 8;	mRenderRect.pos.y = 4;

    // Start at zero, beacuse we need more room for the HUD Boxes
    if(gBehaviorEngine.numPlayers() > 3)
    {
        mRenderRect.pos.x = 0;	mRenderRect.pos.y = 0;
    }

    size_t Episode = gBehaviorEngine.getEpisode();

    if( Episode >= 1 && Episode <= 3 )
    {
        mRenderRect.dim.x = 84;	mRenderRect.dim.y = 30;
        // mRenderRect.pos.x += (mRenderRect.dim.x-4)*playerIdx;
        // Paso 55: all boxes in the same corner

        createHUDBlit();
        CreateVorticonBackground();
        const int shownVar = HUD_WantedVar(mId);  // Paso 311b
        if (mId >= 0 && mId < 8)
        gHudShownVar[mId] = shownVar;
    }
    else // Galaxy HUD
    {
        mRenderRect.dim.x = 80;	mRenderRect.dim.y = 30;

        auto &hudBg = *gGraphics.getSprite(spriteVar, "HUDBACKGROUND");

        mHUDBox.copy(hudBg);
		
        mRenderRect.dim.y = mHUDBox.getHeight();
        mRenderRect.dim.x = mHUDBox.getWidth()-7;
        // mRenderRect.pos.x += (mRenderRect.dim.x-2)*playerIdx;
        // NetGenius: all Galaxy boxes in the same corner (like Paso 55)

        createHUDBlit();
    }
}

/**
 * \brief This function prepares the Background, so in process it can be rendered.
 * This function should only be called once!
 */
void CHUD::CreateVorticonBackground()
{
    const int shownVar = HUD_WantedVar(mId);  // Paso 311b: color to draw
    if (mId >= 0 && mId < 8)
        gHudShownVar[mId] = shownVar;

    // Create a surface for the Background
    mBackground.createRGBSurface(mRenderRect.SDLRect());

    // This also works better with older SDL versions
    mBackground.applyDisplayFormat();
    mBackground.fillRGB(0x00, 0xFE, 0xFF);
    mBackground.setColorKey(0x00, 0xFE, 0xFF);

	SDL_Rect headsrGsRect, headdstrect;
	headsrGsRect.x = 0;
	headsrGsRect.y = 0;
    headdstrect.w = headsrGsRect.w = 16;
	headdstrect.h = headsrGsRect.h = 16;
    headdstrect.x = 0;
    headdstrect.y = 11;


    mKeenHeadSprite.copy(gGraphics.getSprite(shownVar,pMapDOWNFRAME));

    if(mKeenHeadSprite.empty())
        return;


    auto &keenHeadSmartSfc = mKeenHeadSprite.Surface();

    keenHeadSmartSfc.blitTo(mBackground, headsrGsRect, headdstrect);

	int sprite=0;
	const int Episode = gBehaviorEngine.getEpisode();
	if(Episode == 1) sprite = OBJ_RAY_DEFSPRITE_EP1;
	else if(Episode == 2) sprite = OBJ_RAY_DEFSPRITE_EP2;
	else if(Episode == 3) sprite = OBJ_RAY_DEFSPRITE_EP3;

	// Draw the shot
    mKeenGunSprite = gGraphics.getSprite(shownVar,sprite);
    headdstrect.w = headsrGsRect.w = mKeenGunSprite.getWidth();
    headdstrect.h = headsrGsRect.h = mKeenGunSprite.getHeight();
    headdstrect.x = 45-(headsrGsRect.w/2);
    headdstrect.y = 19-(headsrGsRect.h/2);

    auto &keenGunSfc = mKeenGunSprite.Surface();
    keenGunSfc.blitTo(mBackground, headsrGsRect, headdstrect);

	// Draw the rounded borders
    DrawCircle(0, 0, 76);
    if (!(DEATHMATCH && gDMLives == 0))  // Paso 312: no lives box when lives are infinite
        DrawCircle(17-4, 15-2, 22);
    DrawCircle(58-4, 15-2, 22);
}

// Draw a circle on the surface
void CHUD::DrawCircle(int x, int y, int width)
{
    GsRect<Uint16> text;

    GsRect<Uint16> outline;


	Uint8 r,g,b;
    auto &Font = gGraphics.getFontLegacy(1);
	Font.getBGColour(&r, &g, &b);

    outline.pos.x = x+4;
    outline.pos.y = y;
    outline.dim.x = width-8;
    outline.dim.y = 12;

    mBackground.fillRGB(outline, 0,0,0);  // Black

    outline.pos.x = x+2;
    outline.pos.y = y+1;
    outline.dim.x = width-4;
    outline.dim.y = 10;

    mBackground.fillRGB(outline, 0,0,0);  // Black

    outline.pos.x = x+1;
    outline.pos.y = y+2;
    outline.dim.x = width-2;
    outline.dim.y = 8;

    mBackground.fillRGB(outline, 0,0,0);  // Black

    outline.pos.x = x;
    outline.pos.y = y+4;
    outline.dim.x = width;
    outline.dim.y = 4;

    mBackground.fillRGB(outline, 0,0,0);  // Black

    text.pos.x = x+4;
    text.pos.y = y+1;
    text.dim.x = width-8;
    text.dim.y = 10;

    mBackground.fillRGBA(text, r,g,b, 255);  // Background colour

    text.pos.x = x+2;
    text.pos.y = y+2;
    text.dim.x = width-4;
    text.dim.y = 8;

    mBackground.fillRGBA(text, r,g,b, 255);  // Background colour

    text.pos.x = x+1;
    text.pos.y = y+4;
    text.dim.x = width-2;
    text.dim.y = 4;

    mBackground.fillRGBA(text, r,g,b, 255);  // Background colour
}

/**
 * \brief This part of the code will render the entire HUD. Galaxy Version
 */
void CHUD::renderGalaxy()
{
  // Compute the score that really will be seen
  int score, lives, charges;
  score = (mOldScore<999999999) ? mOldScore : 999999999;
  lives = (mLives<99) ? mLives : 99;
  charges = (mOldCharges<99) ? mOldCharges : 99;

  // Draw the HUD with all the digits
  auto hudBlitsfc = mHUDBlit.getSDLSurface();

  const int w = mHUDBox.getWidth();
  const int h = mHUDBox.getHeight();

  mHUDBox.drawSprite( hudBlitsfc, -4, 0, w, h);

  if(lives >= 0)
  {
    gGraphics.drawDigits(getRightAlignedString(itoa(score),9), 4, 4, hudBlitsfc );

    CPhysicsSettings &Physics = gBehaviorEngine.getPhysicsSettings();
    if(!Physics.player.infiniteAmmo)
        gGraphics.drawDigits(getRightAlignedString(itoa(charges),2),60, 20, hudBlitsfc );

    gGraphics.drawDigits(getRightAlignedString(itoa(lives),2), 20, 20, hudBlitsfc );

    // NetGenius K4-21a: no red line under the helmet (each window only shows its own HUD), like Paso 140
    // Paso HUD1: with all the boxes on screen, it marks who the camera follows, like the original
    if(HUD_ShowAllBoxes() && mId == CCamera::getLead())
    {
        SDL_Rect rect;
        rect.x = 7;  rect.y = 29;
        rect.w = 10; rect.h = 1;
        SDL_FillRect(hudBlitsfc, &rect, SDL_MapRGB(hudBlitsfc->format, 255, 0, 0));
    }
  }

  auto finalRenderRect = mRenderRect;     // Finally pull it a bit down if there are extra borders.
  finalRenderRect.pos.y += gVideoDriver.getVidConfig().mHorizBorders;

  auto weak = GsWeakSurface(gVideoDriver.getBlitSurface());

  // NetGenius: only draw the HUD box of our own Keen (the one the camera follows)
  // Paso HUD1: CO-OP on one PC: all the boxes. Paso HUD2: Deathmatch on one PC: no box, the strip has it all
  if(HUD_ShowAllBoxes())
      finalRenderRect.pos.x += (mRenderRect.dim.x-2)*mId;
  // 1.0.1: Deathmatch (online, or one player on this PC): the panel of NetKeen instead of the box of Keen 4-6
  const bool netKeenPanel = DEATHMATCH && !HUD_ShowStrip();
  int panelW = mRenderRect.dim.x;
  if(netKeenPanel && mId == CCamera::getLead() && mId >= 0 && mId < 8 && !HUD_OnlyWatching())
      panelW = HUD_DrawNetKeenPanel(mId, finalRenderRect.pos.x, finalRenderRect.pos.y, (int32_t)m_score, charges, mLives);
  else if(HUD_ShowAllBoxes() || (mId == CCamera::getLead() && !HUD_ShowStrip() && !netKeenPanel))
  {
    mHUDBlit.blitTo(weak, finalRenderRect);
  }
  
  // Paso K4-25a: chat messages and the typing line (like Keen 1's Paso 204-205)
  if(mId == CCamera::getLead())
  {
    auto &Font = gGraphics.getFontLegacy(0);  // Galaxy dialog font
    const Uint32 oldColor = Font.getFGColor();
    Font.setupColor(weak.mapRGB(255, 255, 255));  // White letters
    SDL_Surface *screen = gVideoDriver.getBlitSurface();
    const int rowH = Font.getPixelTextHeight() + 1;

    // Paso CHA1: one chat line, at the bottom of the screen (above the one where we type)
    HUD_DrawChat(weak, Font, screen->h - rowH - 4, rowH);

    // Paso K4-65a: Deathmatch: icons of the active effects, to the right of the HUD box
    if(DEATHMATCH && !HUD_ShowStrip() && gBehaviorEngine.getEpisode() >= 4 && mId >= 0 && mId < 8 &&
       !HUD_OnlyWatching() && gHudHealth[mId] > 0)
    {
        const bool isClient = NetTest_GetServerLevel() >= 0;
        const bool shield = isClient ? (NetTest_GetPlayerFlags(mId) & 4) != 0 : NetDM_IsShielded(mId);
        int iconX = finalRenderRect.pos.x + panelW + 3;
        auto drawIcon = [&](const int picture)
        {
            GsSprite &icon = gGraphics.getSprite(0, gNetKeenSpriteBase + picture);
            icon.drawSprite(iconX, finalRenderRect.pos.y + 1, icon.getWidth(), icon.getHeight(), 255);   // Paso K4-65a2: 255 = solid (the pickup effect leaves it see-through)
            iconX += 18;
        };
        if(gK4LaserShots[mId] > 0 && gK4LaserType[mId] == 1)
            drawIcon(NK_SPR_TRIPLE);
        if(gK4LaserShots[mId] > 0 && gK4LaserType[mId] == 2)
            drawIcon(NK_SPR_RAPID);
        if(SDL_GetTicks() < gDoubleUntil[mId])
            drawIcon(NK_SPR_DOUBLE);
        if(shield)
            drawIcon(NK_SPR_SHIELD);
    }

        // Paso K4-58b: round clock, at the top in the middle, like 4:59
    const int clockSec = DEATHMATCH ? NetTest_GetClock() : -1;
    if(clockSec >= 0)
    {
        const int secs = clockSec % 60;
        const std::string clock = itoa(clockSec / 60) + ":" + (secs < 10 ? "0" : "") + itoa(secs);
        const int cw = (int)Font.calcPixelTextWidth(clock);
        const int cx = (screen->w - cw) / 2;
        const int cy = gVideoDriver.getVidConfig().mHorizBorders + 5;
        SDL_Rect strip;   // black strip behind the numbers
        strip.x = cx - 3;
        strip.y = cy - 1;
        strip.w = (Uint16)(cw + 6);
        strip.h = (Uint16)rowH;
        SDL_FillRect(screen, &strip, SDL_MapRGB(screen->format, 0, 0, 0));
        Font.drawFont(weak, clock, cx, cy, false);
    }

    // Paso K4-56a: obituaries: under the "Respawning..." box, so it does not cover them
    HUD_DrawObituaries(weak, Font, gVideoDriver.getVidConfig().mHorizBorders + Font.getPixelTextHeight() * 3 + 20);

    // While typing, show the chat line at the bottom of the screen
    if(Chat_IsTyping())
    {
        const int ty = screen->h - rowH - 4;
        SDL_Rect strip;
        strip.x = 2;
        strip.y = ty - 1;
        strip.w = 316;
        strip.h = (Uint16)rowH;
        SDL_FillRect(screen, &strip, SDL_MapRGB(screen->format, 0, 0, 0));
        std::string shown = Chat_GetTypingText();
        const std::string label = Chat_IsTeamMode() ? (NetTest_IsSpectator() ? "SPECS: " : "TEAM: ") : "SAY: ";
        const size_t room = 38 - label.size();
        if (shown.size() > room)
            shown = shown.substr(shown.size() - room);  // Only the end fits on screen
        Font.drawFont(weak, label + shown + "_", 4, ty, false);
    }

    Font.setupColor(oldColor);  // Put the font color back, so the message boxes look normal
  }
  
  // Paso K4-25c: TAB scoreboard (like Keen 1's Pasos 56-61): name, score, lives and ping
  static int boardScore[8] = {0};
  static int boardLives[8] = {0};
  if(mId >= 0 && mId < 8)
  {
      boardScore[mId] = (int32_t)m_score;  // Each HUD writes its own player's numbers
      boardLives[mId] = mLives;
  }

  if(mId == CCamera::getLead() && Input_IsScoreboardHeld())
  {
    auto &Font = gGraphics.getFontLegacy(0);
    const Uint32 oldColor = Font.getFGColor();
    Font.setupColor(weak.mapRGB(255, 255, 255));
    SDL_Surface *screen = gVideoDriver.getBlitSurface();
    const int rowH = Font.getPixelTextHeight() + 2;
    const int top = gVideoDriver.getVidConfig().mHorizBorders + 40;
    const int n = std::min((int)gBehaviorEngine.numPlayers(), 8);

    // Draws a text so that it ends at rightX (numbers line up on the right)
    auto drawRight = [&](const std::string &txt, int rightX, int y)
    {
        Font.drawFont(weak, txt, rightX - (int)Font.calcPixelTextWidth(txt), y, false);
    };

    // Only players who are really connected, sorted by score (most first)
    int order[8];
    int rows = 0;
    for(int i = 0; i < n; i++)
        if(NetTest_IsSlotActive(i))
            order[rows++] = i;
    for(int a = 0; a < rows; a++)
        for(int b = a + 1; b < rows; b++)
            if(boardScore[order[b]] > boardScore[order[a]])
            {
                const int tmp = order[a];
                order[a] = order[b];
                order[b] = tmp;
            }

    // Paso K4-29o: count spectators, so the box has room for them
    const int specs = NetTest_GetSpectatorCount();

    // Black box in the middle of the screen
    SDL_Rect box;
    box.x = 40;  box.y = top;
    box.w = 240; box.h = (Uint16)(rowH * (rows + 1) + 10 + (specs > 0 ? rowH * (specs + 1) + 4 : 0));
    SDL_FillRect(screen, &box, SDL_MapRGB(screen->format, 0, 0, 0));

    const int headY = top + 4;
    Font.drawFont(weak, "PLAYER", 48, headY, false);
    drawRight("SCORE", 186, headY);
    drawRight("LIVES", 230, headY);
    drawRight("PING", 266, headY);

    for(int i = 0; i < rows; i++)
    {
        const int p = order[i];
        const int y = headY + rowH * (i + 1) + 2;
        Font.drawFont(weak, NetTest_GetPlayerName(p), 48, y, false);
        drawRight(itoa(boardScore[p]), 186, y);
        drawRight(itoa(std::max(0, boardLives[p])), 230, y);
        const int ping = NetTest_GetPlayerPing(p);
        if(ping > 999)
            drawRight(">999", 266, y);
        else if(ping >= 0)
            drawRight(itoa(ping), 266, y);
        if(p == CCamera::getLead())
            Font.drawFont(weak, "<", 270, y, false);  // Our own row
    }

    // Paso K4-29o: spectators under the players, with their ping
    if(specs > 0)
    {
        const int sy = headY + rowH * (rows + 1) + 6;
        Font.drawFont(weak, "SPECTATORS", 48, sy, false);
        for(int s = 0; s < specs; s++)
        {
            std::string sname;
            int sping = 0;
            if(!NetTest_GetSpectator(s, sname, sping))
                continue;
            const int y = sy + rowH * (s + 1);
            Font.drawFont(weak, sname, 48, y, false);
            if(sping > 999)
                drawRight(">999", 266, y);
            else if(sping >= 0)
                drawRight(itoa(sping), 266, y);
        }
    }

    Font.setupColor(oldColor);
  }
}
/**
 * \brief This part of the code will render the entire HUD. Vorticon version
 */
void CHUD::renderVorticon()
{
	// Compute the score that really will be seen
	int score, lives, charges;
    score = (mOldScore<99999999) ? mOldScore : 99999999;
    lives = (mLives<99) ? mLives : 99;
    charges = (mOldCharges<99) ? mOldCharges : 99;

    // Paso 311: team color changed -> draw the head and the ray again
    if (mId >= 0 && mId < 8 && HUD_WantedVar(mId) != gHudShownVar[mId])
        CreateVorticonBackground();

	// Draw the background
    mBackground.blitTo(mHUDBlit);


    auto &Font = gGraphics.getFontLegacy(1);

    // Print the lives (Paso 139: not in Deathmatch with infinite lives)
    if (!(DEATHMATCH && gDMLives == 0))
        Font.drawFont(mHUDBlit, getRightAlignedString(itoa(lives),2), 15, 15, false);

    // Print the charges
    CPhysicsSettings &Physics = gBehaviorEngine.getPhysicsSettings();
    if(!Physics.player.infiniteAmmo)
        Font.drawFont(mHUDBlit, getRightAlignedString(itoa(charges),2), 56, 15, false);

    // Print the score (Step F1-5: in Deathmatch, show the health here instead, like "HP   100")
    if (DEATHMATCH && mId >= 0 && mId < 8)
    {
        const int hp = std::max(0, gHudHealth[mId]);  // Never show a negative number
        Font.drawFont(mHUDBlit, "HP" + getRightAlignedString(itoa(hp),6), 8, 2, false );
    }
    else
        Font.drawFont(mHUDBlit, getRightAlignedString(itoa(score),8),8, 2, false );

     // Paso 140: no red line under the Keen (each window only shows its own HUD)
    // Paso HUD1: with all the boxes on screen, it marks who the camera follows, like the original
    if (HUD_ShowAllBoxes())
    {
        SDL_Rect rect;
        rect.x = 2;  rect.y = 28;
        rect.w = 10; rect.h = 2;
        if (mId == CCamera::getLead())
            mHUDBlit.fillRGBA(rect, 0xFF, 0x0, 0x0, 0xFF);
        else
            mHUDBlit.fillRGBA(rect, 0x0, 0x0, 0x0, 0x0);
    }

    auto finalRenderRect = mRenderRect;     // Finally pull it a bit down if there are extra borders.
    finalRenderRect.pos.y += gVideoDriver.getVidConfig().mHorizBorders;

     GsWeakSurface blit(gVideoDriver.getBlitSurface());

    // Paso 55: only draw the HUD box of our own Keen (the one the camera follows)
    // Paso HUD1: CO-OP on one PC: all the boxes. Paso HUD2: Deathmatch on one PC: no box, the strip has it all
    if(HUD_ShowAllBoxes())
        finalRenderRect.pos.x += (mRenderRect.dim.x-4)*mId;
    if(HUD_ShowAllBoxes() ||
       (mId == CCamera::getLead() && !HUD_ShowStrip() && !HUD_OnlyWatching()))  // Paso 179b: no box for spectators
    {
        mBackground.blitTo(blit, finalRenderRect);
        mHUDBlit.blitTo(blit, finalRenderRect);
    // Step F4-2: Deathmatch: bombs counter (Paso K23-3: under the HUD box, not beside it)
        if (DEATHMATCH && mId >= 0 && mId < 8)
        {
            const std::string txt = "BOMBS:" + itoa(gHudBombs[mId]);
            SDL_Surface *scr = gVideoDriver.getBlitSurface();
            SDL_Rect strip;  // Black strip behind the letters, so they can be read
            strip.x = finalRenderRect.pos.x + 2;
            strip.y = finalRenderRect.pos.y + mRenderRect.dim.y + 2;
            strip.w = (Uint16)(txt.size() * 8 + 4);
            strip.h = 10;
            SDL_FillRect(scr, &strip, SDL_MapRGB(scr->format, 0, 0, 0));
            Font.drawFont(blit, txt, strip.x + 2, strip.y + 1, false);
            
            // Paso K4-65b: icons of the active effects, to the right of the HUD box
            int iconX = finalRenderRect.pos.x + mRenderRect.dim.x + 3;
            auto showIcon = [&](const int picture)
            {
                HUD_DrawItemIcon(picture, iconX, finalRenderRect.pos.y + 1);
                iconX += 18;
            };
            if (gHudLaser[mId] == 1) showIcon(NK_SPR_TRIPLE);
            if (gHudLaser[mId] == 2) showIcon(NK_SPR_RAPID);
            if (gHudDouble[mId])     showIcon(NK_SPR_DOUBLE);
            if (gHudShield[mId])     showIcon(NK_SPR_SHIELD);
        }
    }
    
    // Paso 204: chat messages (drawn once, by our own HUD)
    if(mId == CCamera::getLead())
    {
        SDL_Surface *screen = gVideoDriver.getBlitSurface();
        // Paso CHA1: one chat line, at the bottom of the screen (above the one where we type)
        HUD_DrawChat(blit, Font, screen->h - 14, 10);

        // Paso K4-56b: obituaries, on the right, under the clock
        HUD_DrawObituaries(blit, Font, finalRenderRect.pos.y + 34);

        // Paso 205: while typing, show the chat line at the bottom of the screen
        if(Chat_IsTyping())
        {
            const int ty = screen->h - 14;
            SDL_Rect strip;
            strip.x = 2;
            strip.y = ty - 1;
            strip.w = 316;
            strip.h = 10;
            SDL_FillRect(screen, &strip, SDL_MapRGB(screen->format, 0, 0, 0));
            std::string shown = Chat_GetTypingText();
            const std::string label = Chat_IsTeamMode() ? (NetTest_IsSpectator() ? "SPECS: " : "TEAM: ") : "SAY: ";  // Paso 218 + 196
            const size_t room = 38 - label.size();  // TEAM: is one letter longer
            if (shown.size() > room)
                shown = shown.substr(shown.size() - room);  // Only the end fits on screen
            Font.drawFont(blit, label + shown + "_", 4, ty, false);
        }
    }
  
    // Deathmatch scoreboard: only the first HUD draws it, so it is not repeated
    // Each HUD box writes its player's score on the shared board
    if(mId >= 0 && mId < 8)
        gHudScores[mId] = (int32_t)m_score;   // 1.0.1: in Deathmatch it can be below 0

    if(mId == 0 && gBehaviorEngine.numPlayers() >= 1)  // Paso TAB1: also with 1 player
    {
        std::string board;
        for(int i = 0; i < (int)gBehaviorEngine.numPlayers() && i < 8; i++)
        {
            board += "P" + itoa(i+1) + ":" + itoa(gHudScores[i]) + " ";
        }
        // Font.drawFont(blit, board, 8, finalRenderRect.pos.y + 32, false);  
        // Paso 59: replaced by TAB scoreboard
        
        // Round clock in the top right corner, like 4:59
        // Client: use the server's clock if it arrived. Server: use its own.
        const int timeLeft = (gNetTimeLeftSec >= 0) ? gNetTimeLeftSec : gTimeLeftSec;
        if(timeLeft >= 0)
        {
            const int mins = timeLeft / 60;
            const int secs = timeLeft % 60;
            std::string clock = itoa(mins) + ":" + (secs < 10 ? "0" : "") + itoa(secs);
            Font.drawFont(blit, clock, 272, finalRenderRect.pos.y + 4, false);
        }
        
        // Round end: all scores drop to 0, or the clock starts again
        const int n = std::min((int)gBehaviorEngine.numPlayers(), 8);
        bool allZero = true;
        int best = -1;
        int bestScore = 0;
        bool tie = false;
        for(int i = 0; i < n; i++)
        {
            if(gHudScores[i] != 0) allZero = false;
            if(gPrevScores[i] > bestScore) { bestScore = gPrevScores[i]; best = i; tie = false; }
            else if(best >= 0 && gPrevScores[i] == bestScore) tie = true;
        }
        const bool clockRestarted = gPrevTimeLeft >= 0 && gPrevTimeLeft <= 1 && timeLeft > gPrevTimeLeft;
        if(((allZero && best >= 0) || clockRestarted) && SDL_GetTicks() >= gWinUntil)
        {
            gWinner = (best >= 0 && !tie) ? best : 8;  // 8 means draw
            gWinUntil = SDL_GetTicks() + 4000;  // 4 seconds
        }
        for(int i = 0; i < n; i++)
            gPrevScores[i] = gHudScores[i];
        if(gPrevTimeLeft > 60 && timeLeft >= 0 && timeLeft <= 60)
            NetTest_Notice("1 MINUTE LEFT");  // Paso 209: the clock just reached 1:00
        gPrevTimeLeft = timeLeft;
        // Paso 128: no more "WINS!" guessed by the HUD; the server's chat notice says who won
        
        // Paso 56: scoreboard of all players while TAB is held
        const bool finalBoard = NetTest_IsMatchOver();   // Paso K4-40b: end of the match: everybody sees the board
        // Paso K4-40b: the score shown: the final one while the board is final, the live one otherwise
        auto boardScore = [&](int p) -> int
        {
            return finalBoard ? NetTest_GetMatchScore(p) : gHudScores[p];
        };
        if(Input_IsScoreboardHeld() || finalBoard)  // Paso TAB5: key chosen in Online keys
        {
            SDL_Surface *screen = gVideoDriver.getBlitSurface();
            // Paso K4-40b2: the final board goes lower, so the chat lines above it (who won) can be read
            const int top = gVideoDriver.getVidConfig().mHorizBorders + (finalBoard ? 90 : 40);
            if (finalBoard)   // Paso K4-40b: title over the board
            {
                SDL_Rect title;
                title.x = 40;  title.y = top - 14;
                title.w = 240; title.h = 14;
                SDL_FillRect(screen, &title, SDL_MapRGB(screen->format, 0, 0, 0));
                const std::string titleText = "FINAL SCORES";
                Font.drawFont(blit, titleText, (screen->w - (int)titleText.size() * 8) / 2, top - 11, false);
            }

            // Black box in the middle of the screen
            SDL_Rect box;
            box.x = 40;  box.y = top;
            int rowsNeeded = 0;  // Paso 121: rows = only players who are really connected
            for(int i = 0; i < n; i++)
                if(NetTest_IsSlotActive(i))
                    rowsNeeded++;
            const int specs = NetTest_GetSpectatorCount();  // Paso 180d
            box.w = 240; box.h = 24 + 10*rowsNeeded + (specs > 0 ? 14 + 10*specs : 0);  // Paso 133 + 180d: room for spectators
            SDL_FillRect(screen, &box, SDL_MapRGB(screen->format, 0, 0, 0));

            Font.drawFont(blit, "PLAYER      FRAGS PING", 66, top + 6, false);

            // Paso 57: list of player numbers, sorted by frags (most first)
            int order[8];
            int k = 0;  // Paso 121: only players who are really connected
            for(int i = 0; i < n; i++)
                if(NetTest_IsSlotActive(i) && k < 8)
                    order[k++] = i;
            rowsNeeded = k;

            for(int a = 0; a < rowsNeeded; a++)
                for(int b = a + 1; b < rowsNeeded; b++)
                    if(boardScore(order[b]) > boardScore(order[a]))   // Paso K4-40b
                    {
                        const int tmp = order[a];
                        order[a] = order[b];
                        order[b] = tmp;
                    }

            for(int i = 0; i < rowsNeeded; i++)  // Paso 121
            {
                const int p = order[i];  // Player shown in this row
                // Paso 61: name filled with spaces up to 12 letters, so the frags stay in line
                std::string name = NetTest_GetPlayerName(p);
                while(name.size() < 12)
                    name += " ";
                std::string row = name +
                getRightAlignedString(itoa(boardScore(p)), 4);

                // Paso 133: ping column (0-999, or ">999" if bigger)
                const int ping = NetTest_GetPlayerPing(p);
                if(ping > 999)
                    row += "  >999";
                else if(ping >= 0)
                    row += "  " + getRightAlignedString(itoa(ping), 4);
                Font.drawFont(blit, row, 66, top + 20 + 10*i, false);
                
                // Paso 59: arrow on our own row (the Keen the camera follows)
                if(p == CCamera::getLead())
                    Font.drawFont(blit, "<", 246, top + 20 + 10*i, false);

                // Paso 58: head of this player's Keen, in its own colour
                GsSprite &head = gGraphics.getSprite(HUD_WantedVar(p), pMapDOWNFRAME);  // Paso 311
                if(!head.empty())
                {
                    SDL_Rect src, dst;
                    src.x = 0;  src.y = 0;  src.w = 16;  src.h = 10;  // Only the top part (the head)
                    dst.x = 46; dst.y = top + 19 + 10*i;
                    dst.w = 16; dst.h = 10;
                    head.Surface().blitTo(blit, src, dst);
                }
            }
            
            // Paso 180d: spectators under the players, with their ping
            if (specs > 0)
            {
                const int sy = top + 20 + 10*rowsNeeded + 4;  // Paso 121
                Font.drawFont(blit, "SPECTATORS", 66, sy, false);
                for (int s = 0; s < specs; s++)
                {
                    std::string sname;
                    int sping = 0;
                    if (!NetTest_GetSpectator(s, sname, sping))
                        continue;
                    while (sname.size() < 12)
                        sname += " ";
                    std::string row = sname + "    ";  // Empty frags column
                    row += (sping > 999) ? std::string("  >999")
                                         : "  " + getRightAlignedString(itoa(sping), 4);
                    Font.drawFont(blit, row, 66, sy + 10 + 10*s, false);
                }
            }
        }
    }
}


void CHUD::render()
{
	size_t Episode = gBehaviorEngine.getEpisode();

	timer++;

	if(timer >= EFFECT_TIME)
	{
	    timer = 0;
	    
	mOldCharges = m_charges;  // Paso 135: show the real ammo right away (no counting up)
	}

    // Signed difference, so it also works when the score goes down
    const long target = (int32_t)m_score;   // 1.0.1: in Deathmatch it can be below 0
    const long diff = target - mOldScore;
    int delta = (int)(diff / EFFECT_SPEED);

    if(mOldScore < target)
	{
	    if(delta == 0)
		delta = 1;
        mOldScore += delta;
        if(mOldScore > target)
        mOldScore = target;
	}
    else if(mOldScore > target)
	{
    	    if(delta == 0)
		delta = -1;

        mOldScore += delta;
            if(mOldScore < target)
        mOldScore = target;
	}

	if( Episode>=1 && Episode<=3 )
    {
	  renderVorticon();
    }
	else if( Episode>=4 && Episode<=6 )
    {
      renderGalaxy();
    }

    // Paso HUD2: Deathmatch on one PC: the last HUD draws the strip, when all of them wrote their numbers
    if(mId >= 0 && mId < 8)
    {
        gStripCharges[mId] = m_charges;
        gStripLives[mId] = mLives;
    }
    if(HUD_ShowStrip() && mId == std::min((int)gBehaviorEngine.numPlayers(), 8) - 1 &&
       !Input_IsScoreboardHeld() && !NetTest_IsMatchOver())   // the scoreboard needs that room
        HUD_DrawStrip();
}


void CHUD::sync()
{
    mOldCharges = m_charges;
    mOldScore = (int32_t)m_score;
}
