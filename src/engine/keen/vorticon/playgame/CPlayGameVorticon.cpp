/*
 * CPlayGameVorticon.cpp
 *
 *  Created on: 03.10.2009
 *      Author: gerstrong
 *
 */

#include <base/GsTimer.h>
#include <base/video/CVideoDriver.h>
#include <base/CInput.h>
#include <base/GsLogging.h>  // Paso 150
#include <widgets/GsMenuController.h>
#include <base/GsArguments.h>
#include <algorithm>
#include <cstring>
#include <map>
#include <set>
#include <vector>

#include "CPlayGameVorticon.h"
#include <base/audio/Audio.h>
#include "engine/core/mode/Scene.h"
#include "engine/core/menu/MainMenu.h"
#include "engine/core/VGamepads/vgamepadsimple.h"
#include "../CVorticonMapLoader.h"
#include "graphics/GsGraphics.h"
#include "../ai/CTeleporter.h"
#include "../ai/CRay.h"
#include "../ai/CCarrier.h"   // Paso K23-1

#include "../finale/CEndingEp1.h"
#include "../finale/CEndingEp2.h"
#include "../finale/CEndingEp3.h"

#include <graphics/CColorMerge.h>

#include <fileio/KeenFiles.h>

// Network functions (defined in NetTest.cpp)
int gDMLevel = 1;   // Paso K4-80a: Deathmatch map the menu starts on (it was 17)
int gCoopLives = 4;  // Paso 116n: lives of each Keen when a CO-OP campaign starts (4 = original game)
bool gServerSlotWaiting[8] = {false};  // Paso 116aa: server: this player arrived late and waits for the next level
extern int gCycleNextLevel;  // Paso 115b: lives in CPlayGameLevel.cpp
extern Uint32 gCycleAt;      // Paso 115b
extern bool gNetKillNow;          // Paso K23-2: lives in CPlayerLevel.cpp
extern Uint32 gProtectUntil[8];   // Paso K4-41: lives in CPlayGameLevel.cpp
Uint32 NetTest_GetClientInGameTime(int slot);   // Paso K4-48h: lives in NetTest.cpp
int NetTest_GetGameId();                        // Paso K4-48h
bool NetTest_IsDedicated();                     // Paso K4-48h
extern Uint32 PROTECT_TIME_MS;    // Paso K4-41: lives in CPlayGameLevel.cpp
void NetTest_ApplyCfgDMOptions();  // Paso 115e: lives in NetTest.cpp
extern bool gWaitNextLevel;  // Paso 116g: lives in NetTest.cpp
int NetTest_GetServerStartResult();  // Paso 116h: 1 = we are the server
void NetTest_SendPositions(int level, const int* xs, const int* ys,
                           const int* sprites, const int* dirs, const int* flags, int count);
int NetTest_GetPlayerFlags(int i);  // Paso 159
bool NetTest_IsServerFresh();       // Paso K4-68f: false = nothing arrives from the server right now
Uint32 NetTest_GetClientSilence(int slot);   // Paso K4-68g: lives in NetTest.cpp
void NetTest_ClearMyPosition();              // Paso K4-68h: lives in NetTest.cpp
bool NetTest_GetPosition(int myLevel, int i, int& x, int& y, int& sprite, int& dir);
int NetTest_GetServerLevel();

void NetTest_SendRays(int level, const int* xs, const int* ys,
                      const int* sprites, const int* owners, int count);
int NetTest_GetRayOwner(int i);  // Paso 160
int NetTest_GetRayCount(int myLevel);
void NetTest_SendEnemies(int level, const int* xs, const int* ys,
                         const int* sprites, const int* flags, int count);
int NetTest_GetEnemyCount(int myLevel);
void NetTest_GetEnemy(int i, int& x, int& y, int& sprite, int& flags);
void NetTest_SendInventoryIfChanged(int level, const void* data, int size, int count);   // Paso INV1
bool NetTest_GetInventory(int i, void* out, int size);
void NetTest_SendGameInfo(bool deathmatch, int fragLimit, int timeLimit, int players, int level);
extern bool DEATHMATCH;
extern bool gTeams;                   // Paso 306: lives in CPlayGameLevel.cpp
int NetTest_GetPlayerTeam(int slot);  // Paso 306: lives in NetTest.cpp
extern int FRAG_LIMIT;
extern int gTimeLimitMin;
int NetTest_GetMySlot();
bool NetTest_IsSlotActive(int slot);
bool NetTest_IsSpectator();  // Paso 177b: lives in NetTest.cpp
static int gSpecFollow = 0;  // Paso 177b: spectator: which player the camera follows (0 = player 1)
static bool gSpecFree = false;            // Paso 181: spectator: free camera on/off (key F)
static int gSpecFreeX = 0, gSpecFreeY = 0; // Paso 181: the point of the map the free camera looks at
bool Input_TakeFreeCamPress();  // Paso 181c: lives in CInput.cpp
bool NetTest_IsDedicated();     // Paso 428: lives in NetTest.cpp
bool NetTest_IsHosting();       // Paso K4-45a: lives in NetTest.cpp
static bool gHostOut = false;   // Paso LIV1: the host that also plays has no lives left: it watches until the next round
static Uint32 gHostOutAt = 0;   // Paso LIV1: last time it was checked (old news do not count: the game was closed)
bool Vort_HostIsOut() { return gHostOut && SDL_GetTicks() - gHostOutAt < 500; }   // the HUD asks this too
// Paso 428: true = this window only watches (a spectator, or the dedicated server: it has no Keen of its own)
static bool Net_WatchOnly()
{
    return NetTest_IsSpectator() || NetTest_IsDedicated() || Vort_HostIsOut();
}
bool Vort_IsWatching() { return Net_WatchOnly(); }   // Paso CHA1: the last row of the screen is taken
std::string NetTest_GetPlayerName(int slot);  // Paso 179: lives in NetTest.cpp
void NetTest_GetRay(int i, int& x, int& y, int& sprite);
void Chat_GameIsRunning();  // Paso 207: lives in CInput.cpp
int NetTest_GetChatTotal();  // Paso 212: lives in NetTest.cpp
void NetTest_PredictMyKeen();  // Paso 143: lives in NetTest.cpp
void NetTest_SetMyPosition(int x, int y, int sprite, int dir);                  // Paso 157
void NetTest_MarkInGame();                       // Paso K4-28p: lives in NetTest.cpp
void NetTest_SetPaused(bool paused);             // Paso K4-39c: lives in NetTest.cpp
bool NetTest_IsPaused();                         // Paso K4-39c: lives in NetTest.cpp
bool NetTest_CheatsAllowed();                    // Paso K4-43c: lives in NetTest.cpp
void NetTest_SetMessageBoxOpen(bool open);       // Paso K4-44k: lives in NetTest.cpp
void NetTest_SetLevelsDone(uint32_t mask);       // Paso K4-46a: lives in NetTest.cpp
uint32_t NetTest_GetLevelsDone();                // Paso K4-46a: lives in NetTest.cpp
void NetTest_RequestItemsCheat();                // Paso K4-44e: lives in NetTest.cpp
bool NetTest_TakeItemsCheat(int p);              // Paso K4-44e: lives in NetTest.cpp
bool Opt_ShowHUD();           // Paso OPT2: lives in NetTest.cpp
bool NetTest_IsMatchOver();   // Paso K4-40b3: lives in NetTest.cpp
bool NetTest_IsOnline();      // Paso HUD5: lives in NetTest.cpp (false = everybody plays on this PC)
bool Input_TakePausePress();                     // Paso K4-39c: lives in CInput.cpp
bool NetTest_IsClientInGame(int slot);           // Paso K4-28p
void NetTest_Notice(const std::string& text);    // Paso K4-28p
bool NetTest_GetClientPosition(int slot, int& x, int& y, int& sprite, int& dir);  // Paso 157


void PowerItems_Draw(CMap &map);   // Paso K23-4: lives in CPlayerItems.cpp

// Paso K23-3: ---------- blocks, lights and endings, the same for everybody ----------
void NetTest_SendTiles(int level, const uint8_t* data, int count);      // lives in NetTest.cpp
int NetTest_GetTiles(int myLevel, const uint8_t*& data, int& serial);   // lives in NetTest.cpp
int NetTest_GetMySkinSlot();                                            // lives in NetTest.cpp
bool gHostReading = false;        // the host reads a message: the game goes on behind it
bool gNetTriggerNow = false;      // the client is copying something the server already did
bool gTantalusFired = false;      // Keen 2: somebody fired the Tantalus Ray in this level
Uint32 gLightTouchedAt = 0;       // when the light was switched in this window
static int sEndX[8] = {0}, sEndY[8] = {0}, sEndSprite[8] = {0};   // server: where the Keens were when the ending started
static Uint32 sDedicatedEndAt = 0;   // dedicated server: the game is won, back to the title at this time

const int NET_TILE_FLAGS = 9;          // a "block" with this plane number carries the flags below
const Uint16 NET_FLAG_DARK = 1;        // the light of the level is off
const Uint16 NET_FLAG_TANTALUS = 2;    // the Tantalus Ray was fired
const Uint16 NET_FLAG_ENDING = 4;      // the server is showing the ending
const Uint32 NET_TILE_WAIT_MS = 1500;  // time the server has to confirm something we did here

struct NetTileSeen { Uint16 tile; Uint32 when; };
static std::map<Uint32, NetTileSeen> sTileSeen;   // client: the last changes in this window, and when
static std::vector<Uint16> sTileStart;            // client: the level as it was at the beginning

// Is player i the one who plays in this window? (in a local game: everybody)
bool Net_IsKeenOfThisWindow(int i)
{
    if (!NetTest_IsHosting() && NetTest_GetServerLevel() < 0)
        return true;
    return i == NetTest_GetMySkinSlot();
}

// A level was just loaded: from now on, only the real changes are counted
static void Net_TilesStart(CMap &map)
{
    map.mNetTileChanges.clear();
    sTileSeen.clear();
    sTileStart.clear();
    gTantalusFired = false;
    gLightTouchedAt = 0;
    if (NetTest_GetServerLevel() < 0)
        return;
    sTileStart.reserve(size_t(map.m_width) * map.m_height);
    for (int y = 0; y < int(map.m_height); y++)
        for (int x = 0; x < int(map.m_width); x++)
            sTileStart.push_back(map.at(x, y));
}

// Server: tells the clients which blocks changed, and the flags.
// onlyFlags: during an ending the map is another one, so its blocks are not sent
static void Net_SendTiles(CMap &map, const int level, const bool ending, const bool onlyFlags)
{
    if (NetTest_GetServerStartResult() != 1)
        return;

    static uint8_t buf[400 * 7];
    int count = 0;
    auto add = [&](const Uint16 x, const Uint16 y, const int plane, const Uint16 tile)
    {
        uint8_t* p = buf + count * 7;
        memcpy(p + 0, &x, 2);
        memcpy(p + 2, &y, 2);
        p[4] = uint8_t(plane);
        memcpy(p + 5, &tile, 2);
        count++;
    };

    Uint16 flags = 0;
    if (map.m_Dark)     flags |= NET_FLAG_DARK;
    if (gTantalusFired) flags |= NET_FLAG_TANTALUS;
    if (ending)         flags |= NET_FLAG_ENDING;
    // The two numbers are the size of the whole list, so the client knows if a part was left out
    size_t total = 0;
    if (!onlyFlags)
        for (const auto &ch : map.mNetTileChanges)
            if (int(ch.first >> 28) == 1)
                total++;
    add(Uint16(std::min<size_t>(total, 65535)), onlyFlags ? 1 : 0, NET_TILE_FLAGS, flags);

    if (!onlyFlags)
        for (const auto &ch : map.mNetTileChanges)
        {
            if (count >= 400)
                break;
            const int plane = int(ch.first >> 28);
            if (plane == 1)
            {
                const Uint16 x = Uint16(ch.first & 0x3FFF);
                const Uint16 y = Uint16((ch.first >> 14) & 0x3FFF);
                add(x, y, plane, map.at(x, y));
            }
        }

    // Something new: send it soon. Nothing new: repeat it twice per second, in case it was lost
    static std::vector<uint8_t> sLast;
    static int sLastLevel = -1, sFrames = 0;
    sFrames++;
    const std::vector<uint8_t> now(buf, buf + count * 7);
    const bool news = (level != sLastLevel || now != sLast);
    if (sFrames < (news ? 4 : 30))
        return;
    sFrames = 0;
    sLastLevel = level;
    sLast = now;
    NetTest_SendTiles(level, buf, count);
}

// Paso ITM2: Client: the server says that somebody took this block: play its sound, if it is on our screen
static void Net_TakenSound(CMap &map, const int x, const int y, const Uint16 newTile)
{
    const auto &prop = gBehaviorEngine.getTileProperties();
    const Uint16 oldTile = map.at(x, y);
    if (oldTile >= prop.size() || newTile != prop[oldTile].chgtile)
        return;   // something else changed it

    const int kind = prop[oldTile].behaviour;
    GameSound snd;
    if (kind >= 6 && kind <= 10)
        snd = GameSound::GET_BONUS;
    else if ((kind >= 11 && kind <= 16) || kind == 28)
        snd = GameSound::GET_ITEM;
    else if (kind >= 18 && kind <= 21)
        snd = GameSound::GET_CARD;
    else if (kind == 27)
        snd = GameSound::ANKH;
    else
        return;   // not an item

    const auto scroll = map.getMainScrollCoords();
    const SDL_Rect gameres = gVideoDriver.getGameResolution().SDLRect();
    const int px = (x << TILE_S) - int(scroll.x);
    const int py = (y << TILE_S) - int(scroll.y);
    if (px > -16 && px < int(gameres.w) && py > -16 && py < int(gameres.h))
        gAudio.playStereofromCoord(int(snd), SoundPlayMode::PLAY_NOW, px);
}

// Client: makes our blocks equal to the server's. Returns the server's flags.
static Uint16 Net_CopyTiles(CMap &map, const int level)
{
    static Uint16 sFlags = 0;
    static int sSerial = -1;
    const Uint32 now = SDL_GetTicks();

    // Remember what changed in this window (we picked something up, used a switch...)
    for (const auto &ch : map.mNetTileChanges)
    {
        auto it = sTileSeen.find(ch.first);
        if (it == sTileSeen.end() || it->second.tile != ch.second)
            sTileSeen[ch.first] = NetTileSeen{ch.second, now};
    }

    const uint8_t* data = nullptr;
    int serial = 0;
    const int count = NetTest_GetTiles(level, data, serial);
    if (count <= 0 || data[4] != NET_TILE_FLAGS)
        return 0;
    if (serial == sSerial)
        return 0;   // Nothing new
    sSerial = serial;

    Uint16 total, onlyFlags;
    memcpy(&total, data + 0, 2);
    memcpy(&onlyFlags, data + 2, 2);
    memcpy(&sFlags, data + 5, 2);

    if (gLightTouchedAt == 0 || now - gLightTouchedAt > NET_TILE_WAIT_MS)
    {
        const bool dark = (sFlags & NET_FLAG_DARK) != 0;
        if (map.m_Dark != dark && onlyFlags == 0)
        {
            map.m_Dark = dark;
            gGraphics.Palette.setdark(dark);
        }
    }

    if (onlyFlags != 0 || sTileStart.size() != size_t(map.m_width) * map.m_height)
        return sFlags;

    // Did we change this block a moment ago? Then the server may not know it yet
    auto isRecent = [&](const Uint32 key)
    {
        const auto it = sTileSeen.find(key);
        return it != sTileSeen.end() && it->second.when != 0 && now - it->second.when < NET_TILE_WAIT_MS;
    };
    auto put = [&](const Uint32 key, const Uint16 x, const Uint16 y, const Uint16 tile)
    {
        map.changeTile(x, y, tile);
        sTileSeen[key] = NetTileSeen{tile, 0};
    };

    // Paso ITM2: the first list of a level tells what happened before we arrived: no sounds
    static int sSoundLevel = -1;
    const bool withSound = (sSoundLevel == level);
    sSoundLevel = level;

    std::set<Uint32> listed;
    for (int k = 1; k < count; k++)
    {
        const uint8_t* p = data + k * 7;
        Uint16 x, y, tile;
        memcpy(&x, p + 0, 2);
        memcpy(&y, p + 2, 2);
        memcpy(&tile, p + 5, 2);
        if (p[4] != 1 || x >= map.m_width || y >= map.m_height)
            continue;
        const Uint32 key = (Uint32(1) << 28) | (Uint32(y) << 14) | Uint32(x);
        listed.insert(key);
        if (map.at(x, y) != tile && !isRecent(key))
        {
            if (withSound)
                Net_TakenSound(map, x, y, tile);
            put(key, x, y, tile);
        }
    }

    // A block that changed only here: the server never did it, so put the old one back
    if (int(total) == count - 1)
    {
        std::vector<Uint32> wrong;
        for (const auto &ch : map.mNetTileChanges)
            if (int(ch.first >> 28) == 1 && listed.count(ch.first) == 0 && !isRecent(ch.first))
                wrong.push_back(ch.first);
        for (const Uint32 key : wrong)
        {
            const Uint16 x = Uint16(key & 0x3FFF);
            const Uint16 y = Uint16((key >> 14) & 0x3FFF);
            const Uint16 old = sTileStart[size_t(y) * map.m_width + x];
            if (map.at(x, y) != old)
                put(key, x, y, old);
        }
    }
    return sFlags;
}

// Client: the picture of something that only exists on the server (a shock wave, a fire ball...).
// It does nothing by itself: the server moves it
class CNetPicture : public CVorticonSpriteObject
{
public:
    CNetPicture(std::shared_ptr<CMap> pMap, const int x, const int y) :
        CVorticonSpriteObject(pMap, x, y, OBJ_NONE)
    {
        solid = false;
        inhibitfall = true;
        canbezapped = false;
    }
    void process() override {}
    void processFalling() override {}
};
// Paso K23-3: ---------- end ----------

////
// Creation Routine
////
/// \brief CPlayGameVorticon::CPlayGameVorticon
/// \param ExeFile
/// \param level
/// \param SavedGame
///
///
CPlayGameVorticon::
CPlayGameVorticon(const int startlevel) :
CPlayGame(startlevel)
{
    // Deathmatch: start directly in the arena level (LEVEL17.CK1)
    extern bool DEATHMATCH;
    if(DEATHMATCH)
        m_Level = gDMLevel;  // Step 96: the map chosen in the menu
        
    // If no level has been set or is out of bound, set it to map.
    if(m_Level > 100 || m_Level <= 0 )
    {
        m_Level = WORLD_MAP_LEVEL_VORTICON;
    }

    mMap.reset(new CMap());
    m_level_command = (m_Level==WORLD_MAP_LEVEL_VORTICON) ? GOTO_WORLD_MAP : START_LEVEL;

    if(!m_Player.empty())
    {
        m_Player.clear();
    }

    const int numPlayers = gBehaviorEngine.numPlayers();

    m_Player.assign( numPlayers, CPlayer(mpLevelCompleted, mMap, 0) );

    for(int i=0 ; i<numPlayers ; i++ )
    {
        // Put some important Player properties
        auto &player = m_Player[i];
        player.m_index = i;
        player.setDatatoZero();
        player.setupCameraObject();
        player.setSpriteVariantId(i);
        player.setSpecialIdx(i);
        player.mpCamera->attachObject(&player);
        player.mpCamera->allowLead(i);
        // Paso 116n: CO-OP: every Keen starts the campaign with the chosen lives
    if (!DEATHMATCH && gCoopLives > 0)
        for (auto &player : m_Player)
            player.inventory.lives = gCoopLives;
    }


    // Set the whole completed level list to false
    memset( mpLevelCompleted, false, MAX_LEVELS_VORTICON*sizeof(bool));

    m_showPauseDialog = false;

    if(gBehaviorEngine.mDifficulty==EASY)
    {
        gGraphics.Palette.setdarkness(FADE_DARKNESS_EASY);
    }
    else if(gBehaviorEngine.mDifficulty==NORMAL)
    {
        gGraphics.Palette.setdarkness(FADE_DARKNESS);
    }
    else
    {
        gGraphics.Palette.setdarkness(FADE_DARKNESS_HARD);
    }
}

// Setup all the players, when one level is started
void CPlayGameVorticon::setupPlayers()
{
    m_showKeensLeft=false;

    if(!mpHUDVec.empty())
        mpHUDVec.clear();

    const auto numPlayers = gBehaviorEngine.numPlayers();

    for (auto i=0 ; i<numPlayers ; i++)
    {
        auto &player = m_Player[static_cast<unsigned int>(i)];

        if( m_Level == WORLD_MAP_LEVEL_VORTICON )
        {
            player.m_playingmode = CPlayer::WORLDMAP;
            m_showKeensLeft |= ( player.pdie == PDIE_DEAD );
        }
        else
        {
            player.m_playingmode = CPlayer::LEVELPLAY;
            player.mSpriteIdx = PSTANDFRAME;
            player.solid=true;
        }
        player.dontdraw = false;
        player.pdie = PDIE_NODIE;
        const auto p_idx = player.getPlayerIdx();

        if(player.mpCamera)
        {
            player.mpCamera->allowLead(p_idx);
        }

        // Calibrate Player to the right position, so it won't fall when level starts
        GsSprite &sprite = gGraphics.getSprite(i,PSTANDFRAME);
        player.w = sprite.getWidth()<<STC;
        player.h = sprite.getHeight();
        mMap->m_Dark = false;
        gGraphics.Palette.setdark(mMap->m_Dark);

        // Set the pointers to the map and object data
        player.setMapData(mMap);
        player.exists = true;
        player.solid = true;


        stInventory &inventory = m_Player.at(static_cast<unsigned int>(i)).inventory;

        mpHUDVec.push_back( std::unique_ptr<CHUD>(new CHUD(inventory.score, inventory.lives,
                                                                inventory.charges, i,
                                                                i)) );
    }

}

bool CPlayGameVorticon::init()
{
    // Call super class init method.
    CPlayGame::init();
    
    void NetTest_ForgetPositions();  // Paso 116x: lives in NetTest.cpp
    NetTest_ForgetPositions();       // New map: old positions from the last level are not valid here

    // Required to get sprites correctly masked
    gGraphics.optimizeSprites();

    // Create the special merge effect (Fadeout)
    CColorMerge *pColorMergeFX = new CColorMerge(8);
    gEffectController.setupEffect(pColorMergeFX);


    CVorticonMapLoaderWithPlayer MapLoader( mMap, m_Player, mSpriteObjectContainer );
    MapLoader.m_checkpointset = m_checkpointset;
    const int numPlayers = gBehaviorEngine.numPlayers();

    // load level map
    if( !MapLoader.load( m_Episode, m_Level, m_Gamepath ) )
        return false;

    gSaveGameController.setLevel(m_Level);
    mMap->setLevel(m_Level);
    extern int gSpawnLevel;
    gSpawnLevel = -1;  // Paso 134: new map loaded -> redo the level start setup (ammo, kills, items)

    //// If those worked fine, continue the initialization
    // draw level map
    mMap->drawAll();
    Net_TilesStart(*mMap);   // Paso K23-3

    // Now Scroll to the position of the player and center him
    mMap->gotoPos( 32, 64 ); // Ensure that the edges are never seen

    setupPlayers();

    // Well, all players are living because they were newly spawn.
    gTimer.ResetSecondsTimer();

    gInput.flushAll();

    // Initialize the AI
    mpObjectAI.reset( new CVorticonSpriteObjectAI(mMap, mSpriteObjectContainer, m_Player,
            numPlayers, m_Episode, m_Level,
            mMap->m_Dark) );

    // Check if Player meets the conditions to show a cutscene. This also happens, when finale of episode is reached
    verifyFinales();

    // When Level starts it's never dark!
    gGraphics.Palette.setdark(false);

    std::string finaleStr = gArgs.getValue("finale");
    std::transform(finaleStr.begin(), finaleStr.end(), finaleStr.begin(), ::tolower);
    if(finaleStr == "on")
    {
        createFinale();
        gArgs.removeTag("finale");
    }

    if(m_showKeensLeft)
    {
      gAudio.playSound(int(GameSound::KEENSLEFT), SoundPlayMode::PLAY_NOW);
    }

    // In the case that we are in Episode 3 last Level, show Mortimer Messages
    if( m_Episode == 3 && m_Level == 16 && !DEATHMATCH && !NetTest_IsDedicated() )   // Paso K23-3
    {
        std::unique_ptr<CMessageBoxVort> msg1(new CMessageBoxVort(gBehaviorEngine.getString("EP3_MORTIMER"),false, true));
        std::unique_ptr<CMessageBoxVort> msg2(new CMessageBoxVort(gBehaviorEngine.getString("EP3_MORTIMER2"),false, true));
        std::unique_ptr<CMessageBoxVort> msg3(new CMessageBoxVort(gBehaviorEngine.getString("EP3_MORTIMER3"),false, true));
        std::unique_ptr<CMessageBoxVort> msg4(new CMessageBoxVort(gBehaviorEngine.getString("EP3_MORTIMER4"),false, true));
        std::unique_ptr<CMessageBoxVort> msg5(new CMessageBoxVort(gBehaviorEngine.getString("EP3_MORTIMER5"),false, true));
        std::unique_ptr<CMessageBoxVort> msg6(new CMessageBoxVort(gBehaviorEngine.getString("EP3_MORTIMER6"),false, true));
        mMessageBoxes.push_back(move(msg1));
        mMessageBoxes.push_back(move(msg2));
        mMessageBoxes.push_back(move(msg3));
        mMessageBoxes.push_back(move(msg4));
        mMessageBoxes.push_back(move(msg5));
        mMessageBoxes.push_back(move(msg6));
        gAudio.playSound(int(GameSound::MORTIMER));
    }

    mCurMusicTrack = gMusicPlayer.getCurTrack();
    gMusicPlayer.play();

    return true;
}

bool CPlayGameVorticon::StatusScreenOpen()
{
    const int numPlayers = gBehaviorEngine.numPlayers();
    for( unsigned short i=0 ; i<numPlayers ; i++ )
    {
        if(m_Player[i].m_showStatusScreen)
        {
            m_Player[i].processStatusScreen();
            return true;
        }
    }

    return false;
}

void CPlayGameVorticon::redrawMap()
{
    if(mMap && mMap->m_width > 0)   // Paso RES1: nothing is loaded at the very beginning
        mMap->drawAll();
}

void CPlayGameVorticon::pumpEvent(const std::shared_ptr<CEvent> &evPtr)
{
    // Process Related Events.
    if( std::dynamic_pointer_cast<const SaveGameEvent>(evPtr) )
    {
        saveXMLGameState();
        gInput.flushAll();
    }
    else if( std::dynamic_pointer_cast<const ResetScrollSurface>(evPtr) )
    {
        if(mMap)
        {
            mMap->drawAll();
            const auto scroll = mMap->getMainScrollCoords();
            gVideoDriver.updateScrollBuffer( scroll.x, scroll.y );
            return;
        }
    }
    else if( std::dynamic_pointer_cast<const EventEndGamePlay>(evPtr) )
    {
        // The last menu has been removed. Restore back the game status
        gBehaviorEngine.setPause(false);
        gMenuController.clearMenuStack();
        gEventManager.add<GMSwitchToPassiveMode>();
    }
    else if( std::dynamic_pointer_cast<const EventReloadMusic>(evPtr) )
    {
        reloadBgMusic();
        gMusicPlayer.play();
    }

    if(mpObjectAI)
    {
        mpObjectAI->pumpEvent(evPtr);
    }

}



void CPlayGameVorticon::reloadBgMusic()
{
    gMusicPlayer.setIMFLoadTrackCallback(imfMusicTrackloader);
    gMusicPlayer.load(mCurMusicTrack);
}



////
// Process Routine
////

void CPlayGameVorticon::ponder(const float deltaT)
{
    NetTest_MarkInGame();   // Paso K4-28p: tell the server we are inside the game
    NetTest_SetMessageBoxOpen(!mMessageBoxes.empty());  // Paso K4-44k: a message on screen = our Keen waits
    if (NetTest_GetServerStartResult() == 1)  // Paso K4-46a: server: tell the clients which levels are DONE
    {
        uint32_t done = 0;
        for (int lv = 1; lv < 32 && lv < MAX_LEVELS_VORTICON; lv++)
            if (mpLevelCompleted[lv])
                done |= (1u << lv);
        NetTest_SetLevelsDone(done);
    }
    // Paso K4-39c: host: the PAUSE key pauses or resumes the game for everybody (not inside a menu)
    if (Input_TakePausePress() && !gMenuController.active() && NetTest_GetServerStartResult() == 1)
        NetTest_SetPaused(!NetTest_IsPaused());
    CPlayGame::ponder(deltaT);
    _ponder(deltaT);
}

void CPlayGameVorticon::_ponder(const float deltaT)
{   
#ifdef USE_VIRTUALPAD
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
    // Paso 115b: dedicated server: time to change to the next map of the cycle
    if (gCycleNextLevel > 0 && SDL_GetTicks() >= gCycleAt && !mpFinale)
    {
        NetTest_ApplyCfgDMOptions();  // Paso 115e: options changed in the console start now
        const int next = gCycleNextLevel;
        gCycleNextLevel = -1;
        printf("Map cycle: now playing level %d\n", next);  // Paso 116v: shown in the server console
        fflush(stdout);
        m_level_command = START_LEVEL;
        m_Level = next;
        gDMLevel = next;          // So the menu remembers the map too
        m_checkpointset = false;
        gMusicPlayer.stop();
        cleanup();   // Unload the current map
        init();      // Load the next map of the cycle
        return;      // Start fresh on the next cycle
    }

        // Paso K4-46b: client on the world map: a level became DONE after we arrived -> mark it and reload the map
    if (NetTest_GetServerLevel() >= 0 && m_Level == WORLD_MAP_LEVEL_VORTICON && !mpFinale)
    {
        const uint32_t done = NetTest_GetLevelsDone();
        bool changed = false;
        for (int lv = 1; lv < 32 && lv < MAX_LEVELS_VORTICON; lv++)
        {
            if ((done & (1u << lv)) && !mpLevelCompleted[lv])
            {
                mpLevelCompleted[lv] = true;
                changed = true;
            }
        }
        if (changed)
        {
            m_level_command = GOTO_WORLD_MAP;
            cleanup();   // Unload the map
            init();      // Load it again, now with the DONE signs
            return;
        }
    }

// Network (client): follow the server to its level or back to the map
    {
        const int serverLevel = NetTest_GetServerLevel();
        // Paso 116g: CO-OP: just arrived at the world map but the others are inside a level -> only watch it
        {
            static int sMapFrames = 0;
            static const void* sScene = nullptr;
            static bool sFreshGame = true;  // Paso 116y: true until this game enters its first level
            if (sScene != this)
                sFreshGame = true;          // A new game was opened (we just connected)
            else if (m_Level != WORLD_MAP_LEVEL_VORTICON)
                sFreshGame = false;         // We already played a level in this game
            if (sScene != this || m_Level != WORLD_MAP_LEVEL_VORTICON)
            {
                sScene = this;
                sMapFrames = 0;
            }
            else if (sMapFrames < 1000)
                sMapFrames++;
            if (serverLevel < 0 || serverLevel == WORLD_MAP_LEVEL_VORTICON || DEATHMATCH)
                gWaitNextLevel = false;   // Not a client, back on the map, or Deathmatch: play normally
            else if (m_Level == WORLD_MAP_LEVEL_VORTICON && serverLevel != m_Level && sMapFrames < 30 && sFreshGame &&
                     NetTest_GetMySlot() >= 0)  // Paso 116z: a real spectator (no seat) never "waits": it only watches
                gWaitNextLevel = true;    // The level started before we arrived
        }
        if (serverLevel >= 0 && serverLevel != m_Level && !mpFinale)
        {            
                        // Paso 116r: count the lives entering a level; coming back with fewer = someone died
            static int sLivesInLevel = -1;
            bool someoneDied = false;
            {
                int total = 0;
                for (int i = 0; i < (int)m_Player.size() && i < 8; i++)
                {
                    stInventory inv = m_Player[i].inventory;
                    NetTest_GetInventory(i, &inv, (int)sizeof(inv));  // Newest lives from the server
                    total += inv.lives;
                }
                if (serverLevel == WORLD_MAP_LEVEL_VORTICON)
                    someoneDied = (sLivesInLevel >= 0 && total < sLivesInLevel);
                else
                    sLivesInLevel = total;
            }
            m_level_command = (serverLevel == WORLD_MAP_LEVEL_VORTICON)
                              ? GOTO_WORLD_MAP : START_LEVEL;
            const bool cameFromMap = (m_Level == WORLD_MAP_LEVEL_VORTICON);  // Paso 427a
            m_Level = serverLevel;
            m_checkpointset = false;
            gMusicPlayer.stop();
             // Paso K4-46a: mark the levels the server already finished (DONE on the world map)
            {
                const uint32_t done = NetTest_GetLevelsDone();
                for (int lv = 1; lv < 32 && lv < MAX_LEVELS_VORTICON; lv++)
                    if (done & (1u << lv))
                        mpLevelCompleted[lv] = true;
            }
            cleanup();   // Unload the current map
            init();      // Load the server's level
            // Paso 427a: the server entered a level from the world map: play the "enter level" sound here too
            if (cameFromMap && m_Level != WORLD_MAP_LEVEL_VORTICON)
                gAudio.playSound(int(GameSound::ENTER_LEVEL), SoundPlayMode::PLAY_NOW);
            if (someoneDied && m_Level == WORLD_MAP_LEVEL_VORTICON && !m_showKeensLeft)
            {
                m_showKeensLeft = true;  // Paso 116r: show the lives box
                gAudio.playSound(int(GameSound::KEENSLEFT), SoundPlayMode::PLAY_NOW);
            }
            return;      // Start fresh on the next cycle
        }
    }
    
    // Paso 116o: Deathmatch with lives: a client with no lives left watches as a spectator until the next round
    {
        extern bool gOutOfLives;  // lives in NetTest.cpp
        extern int gDMLives;      // lives in CPlayGameLevel.cpp
        const int me = NetTest_GetMySlot();
        const bool out = DEATHMATCH && gDMLives > 0 && NetTest_GetServerLevel() >= 0 &&
                         me >= 0 && me < (int)m_Player.size() && m_Player[me].inventory.lives <= 0;
        // Paso LIV1: the same for the host (its Keen is always player 1)
        gHostOut = DEATHMATCH && gDMLives > 0 && NetTest_GetServerStartResult() == 1 && !NetTest_IsDedicated() &&
                   m_Level != WORLD_MAP_LEVEL_VORTICON && !m_Player.empty() && m_Player[0].inventory.lives <= 0;
        gHostOutAt = SDL_GetTicks();
        if ((out || gHostOut) && !gOutOfLives)
        {
            gSpecFollow = gHostOut ? 1 : (me + 1) % 8;  // Start by watching somebody else
            gSpecFree = false;                          // Paso LIV1: never start with the free camera
            Input_TakeFreeCamPress();                   // ...even if its key was pressed while playing
        }
        gOutOfLives = out || gHostOut;
    }

    // Paso K4-38e: online host: the level goes on behind our menu (the clients need it)
    const bool hostMenu = gMenuController.active() && NetTest_GetServerStartResult() == 1;
    // Paso K4-39c: the host paused the game: nothing moves for anybody (the chat still works)
    const bool netPaused = NetTest_IsPaused();
    if (netPaused && !gMenuController.active())
        Chat_GameIsRunning();
    if( !mpFinale && !netPaused && (!gMenuController.active() || hostMenu) ) // Game is not paused, no messages have to be shown and no menu is open
    {
        auto &mplayer = gMusicPlayer;
        const auto curTrack = mplayer.getCurTrack();
        if(mCurMusicTrack != curTrack)
        {
            reloadBgMusic();
        }

        // Paso K23-3: online host: the others keep playing while we read a message
        gHostReading = !mMessageBoxes.empty() && NetTest_GetServerStartResult() == 1;
        // Paso STA1: online our Keen goes on behind the status screen
        const bool mayPlay = mMessageBoxes.empty() || gHostReading;
        const bool statusOpen = mayPlay && StatusScreenOpen();
        if(mayPlay && (!statusOpen || NetTest_IsOnline()))
        {
            if (!hostMenu)
                Chat_GameIsRunning();  // Paso 207: playing now, T may open the chat (Paso K4-38e: not behind our menu)
            
            // Paso 212: short sound when a chat message arrives ("-chatsound off" turns it off)
            {
                static const bool chatSoundOn = (gArgs.getValue("chatsound") != "off");
                static int lastChatTotal = 0;
                const int chatTotal = NetTest_GetChatTotal();
                if (chatTotal != lastChatTotal)
                {
                    lastChatTotal = chatTotal;
                    if (chatSoundOn)
                        gAudio.playSound(int(GameSound::GUN_CLICK), SoundPlayMode::PLAY_FORCE);
                }
            }

            // Perform AIs
            if(mpObjectAI)
                mpObjectAI->process();

            if( !gBehaviorEngine.paused() )
            {
              // Paso 144: client: our keys move our own Keen right now (inside levels only)
              if (m_Level != WORLD_MAP_LEVEL_VORTICON && NetTest_GetServerLevel() == m_Level)
                  NetTest_PredictMyKeen();

              // The following functions must be worldmap dependent
              if( m_Level == WORLD_MAP_LEVEL_VORTICON )
              {
                if (!hostMenu)   // Paso K4-38e: on the world map our Keen waits while our menu is open
                    processOnWorldMap(); // TODO: I think the main loop of that should be here!
              }
              else
              {
                processInLevel(); // TODO: I think the main loop of that should be here!
              }
              
              // Network (server): Keens without a connected player are hidden ghosts
              static bool sWasActive[8] = {false};  // Paso 111e: was this player here last frame?
              for (int i = 0; i < (int)m_Player.size() && i < 8; i++)
              {
                  bool active = NetTest_IsSlotActive(i);
                                    // Paso K4-28p: server: connected but not inside the game (e.g. at the game selector) = empty seat
                  {
                      static bool sSeenInGame[8] = {false};
                      static bool sSaidLeft[8] = {false};
                      const bool inGame = NetTest_IsClientInGame(i);
                      if (active && inGame)
                      {
                          if (sSaidLeft[i])
                              NetTest_Notice(NetTest_GetPlayerName(i) + " IS BACK");
                          sSeenInGame[i] = true;
                          sSaidLeft[i] = false;
                      }
                      else if (active && sSeenInGame[i] && !sSaidLeft[i])
                      {
                          sSaidLeft[i] = true;
                          NetTest_Notice(NetTest_GetPlayerName(i) + " LEFT THE GAME");
                      }
                      if (!active)   // disconnected: the usual LEFT is enough, start fresh next time
                      {
                          sSeenInGame[i] = false;
                          sSaidLeft[i] = false;
                      }
                      if (!inGame)
                          active = false;
                  }
                // Paso K4-48h: a new game: a client "arrived" only after it said "in game" in THIS game
                  {
                      static int sGameId = -1;
                      static Uint32 sGameStart = 0;
                      if (sGameId != NetTest_GetGameId())
                      {
                          sGameId = NetTest_GetGameId();
                          sGameStart = SDL_GetTicks();
                      }
                      if (NetTest_GetServerStartResult() == 1 && i >= (NetTest_IsDedicated() ? 0 : 1) &&
                          NetTest_GetClientInGameTime(i) <= sGameStart)
                          active = false;
                  }
                  // Paso 116h: server, CO-OP: a player who arrives during a level waits hidden until the next one
                  static bool sWaitSlot[8] = {false};
                  static int sWaitX[8], sWaitY[8];
                  if (NetTest_GetServerStartResult() == 1 && !DEATHMATCH &&
                      m_Level != WORLD_MAP_LEVEL_VORTICON && active)
                  {
                      if (!sWasActive[i] && !sWaitSlot[i])
                      {
                          sWaitSlot[i] = true;   // Arrived now, while the level was already running
                          sWaitX[i] = m_Player[i].getXPosition();
                          sWaitY[i] = m_Player[i].getYPosition();
                      }
                  }
                  else
                      sWaitSlot[i] = false;      // World map, Deathmatch, local game, or the player left
                  gServerSlotWaiting[i] = sWaitSlot[i];  // Paso 116aa: other files need to know
                  if (sWaitSlot[i])
                  {
                      m_Player[i].moveToForce(GsVec2D<int>(sWaitX[i], sWaitY[i]));  // Frozen and safe
                      m_Player[i].pdie = PDIE_NODIE;
                      active = false;            // Like an empty seat: hidden, shots go through
                  }
                  // Paso K4-41: Deathmatch: a Keen whose player is still connecting can't be hurt,
                  // and gets the normal shield for a while when its player really arrives
                  if (DEATHMATCH && NetTest_GetServerStartResult() == 1)
                  {
                      if (!active && m_Player[i].pdie == PDIE_NODIE)
                          m_Player[i].ankhtime = 1;
                      else if (active && !sWasActive[i])
                          gProtectUntil[i] = SDL_GetTicks() + PROTECT_TIME_MS;
                  }
                  if (!active)
                      m_Player[i].dontdraw = true;    // Not drawn
                  else if (!sWasActive[i])
                      m_Player[i].dontdraw = false;   // Paso 111e: its player just arrived: show it again                 
                  sWasActive[i] = active;
                  m_Player[i].canbezapped = active;   // Shots go through
              }
              
              // Paso 145: client: shots copied from the server never hurt Keens here.
              // Only the server decides who gets hit.
              if (NetTest_GetServerLevel() == m_Level)
                  for (int i = 0; i < (int)m_Player.size() && i < 8; i++)
                      m_Player[i].canbezapped = false;
                                    // Paso 167: server (or offline) Deathmatch: a death never lasts more than ~5 seconds.
              // If it gets stuck (for example flying near the top of the map), end it so the Keen respawns.
              if (DEATHMATCH && NetTest_GetServerLevel() < 0)
              {
                  static int dyingFrames[8] = {0};
                  for (int i = 0; i < (int)m_Player.size() && i < 8; i++)
                  {
                      if (m_Player[i].pdie == PDIE_DYING)
                          dyingFrames[i]++;
                      else
                          dyingFrames[i] = 0;
                      if (dyingFrames[i] > 300)
                      {
                          dyingFrames[i] = 0;
                          m_Player[i].pdie = PDIE_DEAD;  // The respawn code takes over next frame
                          gLogging.textOut(FONTCOLORS::RED, "[DM] Stuck death ended for P"
                              + std::to_string(i + 1) + " at "
                              + std::to_string(m_Player[i].getXPosition()) + ","
                              + std::to_string(m_Player[i].getYPosition()) + "\n");
                      }
                  }
              }
              
              // Paso 158: server: each client decides where its own Keen is.
              // Ignored while it is dying, or if it is more than 4 tiles away (respawn, teleport, cheats).
              // Paso 166: and it glides there smoothly, even when a packet is lost.
              static int sTgtX[8], sTgtY[8], sVelX[8], sVelY[8], sDrawX[8], sDrawY[8];
              static int sWait[8] = {0};
              static bool sOk[8] = {false};
              for (int i = 0; i < (int)m_Player.size() && i < 8; i++)  // Paso 111e: from player 1
              {
                
              // Paso K4-68g: did the connection of this player fail for a moment while he was playing?
                  static bool sCut[8] = {false};
                  static int sNearFrames[8] = {0};
                  static int sCutLevel = -1;
                  if (sCutLevel != m_Level)
                  {
                      sCutLevel = m_Level;   // new level: start again
                      for (int k = 0; k < 8; k++)
                      {
                          sCut[k] = false;
                          sNearFrames[k] = 0;
                      }
                  }
                  const Uint32 silence = NetTest_GetClientSilence(i);
                  if (m_Player[i].pdie != PDIE_NODIE || !NetTest_IsSlotActive(i))
                  {
                      sCut[i] = false;       // dead or gone: the server decides where he appears
                      sNearFrames[i] = 0;
                  }
                  else if (silence > 300)
                      sCut[i] = true;
                      
                  // Paso K4-68h: he just revived: ignore his old position until he sends a new one
                  static bool sWasDead[8] = {false};
                  if (m_Player[i].pdie != PDIE_NODIE)
                      sWasDead[i] = true;
                  else if (sWasDead[i])
                  {
                      if (silence > 300)
                      {
                          sOk[i] = false;
                          continue;
                      }
                      sWasDead[i] = false;
                  }

                  int cx, cy, cs, cd;
                  if (!NetTest_GetClientPosition(i, cx, cy, cs, cd))
                  {
                      sOk[i] = false;  // No position from this player (or we are not the server)
                      continue;
                  }
                  if (m_Player[i].pdie != PDIE_NODIE)
                  {
                      sOk[i] = false;  // Dying: the server decides
                      continue;
                  }
                  int dx = cx - m_Player[i].getXPosition();
                  int dy = cy - m_Player[i].getYPosition();
                  if (dx < 0) dx = -dx;
                  if (dy < 0) dy = -dy;
                  if (dx > 2048 || dy > 2048)
                  {
                  // Paso K4-68g: he is back after a short cut: accept the place where he is now
                      if (sCut[i] && silence < 300 && sNearFrames[i] >= 120)
                      {
                          sCut[i] = false;
                          m_Player[i].moveToForce(GsVec2D<int>(cx, cy));
                          gLogging.textOut(FONTCOLORS::GREEN, "[NET] Followed P" + std::to_string(i + 1) + " after a short cut\n");
                      }
                      sOk[i] = false;  // Too far: the server decides
                      continue;
                  }
                  if (silence < 300)   // Paso K4-68g: connection fine and both agree
                  {
                      sCut[i] = false;
                      sNearFrames[i]++;
                  }

                  // Paso 166: new position from the client? Remember how fast it is moving
                  if (!sOk[i] || cx != sTgtX[i] || cy != sTgtY[i])
                  {
                      const int frames = sWait[i] + 1;
                      sVelX[i] = (cx - sTgtX[i]) / frames;
                      sVelY[i] = (cy - sTgtY[i]) / frames;
                      if (!sOk[i] || sVelX[i] > 512 || sVelX[i] < -512 ||
                          sVelY[i] > 512 || sVelY[i] < -512)
                          sVelX[i] = sVelY[i] = 0;   // A huge jump is not real movement
                      sTgtX[i] = cx;
                      sTgtY[i] = cy;
                      sWait[i] = 0;
                  }
                  else if (sWait[i] == 0)
                      sWait[i] = 1;                  // Nothing new: maybe lost, keep it moving 1 frame
                  else
                      sVelX[i] = sVelY[i] = 0;       // Still nothing: it really stopped

                  const int goalX = sTgtX[i] + sVelX[i] * sWait[i];
                  const int goalY = sTgtY[i] + sVelY[i] * sWait[i];
                  if (!sOk[i])
                  {
                      sDrawX[i] = goalX;             // First time: go straight there
                      sDrawY[i] = goalY;
                      sOk[i] = true;
                  }
                  else
                  {
                      const int gdx = goalX - sDrawX[i];
                      const int gdy = goalY - sDrawY[i];
                      // Close: cover half the distance; less than 2 pixels: land exactly
                      if (gdx > -64 && gdx < 64) sDrawX[i] = goalX; else sDrawX[i] += gdx / 2;
                      if (gdy > -64 && gdy < 64) sDrawY[i] = goalY; else sDrawY[i] += gdy / 2;
                  }
                  m_Player[i].moveToForce(GsVec2D<int>(sDrawX[i], sDrawY[i]));
                  m_Player[i].mSpriteIdx = cs;
                  m_Player[i].xDirection = cd;
              }

              // Network (server): send every player's state to the clients
              {
                  int xs[8], ys[8], sprites[8], dirs[8], flags[8];
                  int n = (int)std::min<size_t>(m_Player.size(), 8);
                  for (int i = 0; i < n; i++)
                  {
                      xs[i] = m_Player[i].getXPosition();
                      ys[i] = m_Player[i].getYPosition();
                      sprites[i] = m_Player[i].mSpriteIdx;
                      dirs[i] = m_Player[i].xDirection;
                      // Paso 159: 1 = dying, 2 = invisible right now (shield blink)
                      flags[i] = (m_Player[i].pdie != PDIE_NODIE ? 1 : 0)
                               | ((m_Player[i].dontdraw || m_Player[i].beingteleported) ? 2 : 0);   // Paso K23-3: also in a teleporter or on Messie
                  }
                  NetTest_SendPositions(m_Level, xs, ys, sprites, dirs, flags, n);
                  Net_SendTiles(*mMap, m_Level, sDedicatedEndAt != 0,
                                m_Level == WORLD_MAP_LEVEL_VORTICON || gTantalusFired);   // Paso K23-3
              }

              // Paso K23-3: client: the same blocks, lights and endings as the server
              if (NetTest_GetServerLevel() == m_Level)
              {
                  const Uint16 flags = Net_CopyTiles(*mMap, m_Level);
                  if ((flags & NET_FLAG_TANTALUS) && !gTantalusFired && m_Level != WORLD_MAP_LEVEL_VORTICON)
                  {
                      gNetTriggerNow = true;
                      processLevelTrigger(LVLTRIG_TANTALUS_RAY);
                      gNetTriggerNow = false;
                      return;
                  }
                  if ((flags & NET_FLAG_ENDING) && !mFinaleSeen && m_Level == WORLD_MAP_LEVEL_VORTICON)
                  {
                      mFinaleSeen = true;
                      createFinale();
                      return;
                  }
              }

              // Network (client): while synced, our keyboard only goes to the server
              if (NetTest_GetServerLevel() == m_Level || NetTest_IsDedicated())  // Paso 428: dedicated = keys never move a Keen
                  gInput.blockLocalKeysForAWhile();

              // Network (client): move every player to the server's position
              const int mySlotNow = NetTest_GetMySlot();  // Paso 144
              // Paso K4-68i: we connected again after a long cut: for a moment, stand where the server puts us
              static int sSlotBefore = -2;
              static Uint32 sRejoinAt = 0;
              // Paso K4-68j: any new number counts (also spectator -> player), and coming back from a cut with 0 HP
              static bool sFreshBefore = true;
              static bool sLift = false;
              const bool freshNow = NetTest_IsServerFresh();
              if (mySlotNow >= 0 && mySlotNow < 8 && mySlotNow < (int)m_Player.size())
              {
                  if (sSlotBefore != -2 && sSlotBefore != mySlotNow)
                      sRejoinAt = SDL_GetTicks();
                  if (freshNow && !sFreshBefore && m_Player[mySlotNow].inventory.health <= 0)
                      sRejoinAt = SDL_GetTicks();   // We died during the cut
              }
              sFreshBefore = freshNow;
              sSlotBefore = mySlotNow;
              if (sRejoinAt != 0 && !NetTest_IsServerFresh())
                  sRejoinAt = SDL_GetTicks();     // No new positions yet: keep waiting
              if (sRejoinAt != 0 && SDL_GetTicks() - sRejoinAt > 700)
              {
                  sRejoinAt = 0;                  // Done: our PC moves our Keen again
                  sLift = true;                   // Paso K4-68j: land on the platform, never inside it
              }
              for (int i = 0; i < (int)m_Player.size() && i < 8; i++)
              {
                  int x, y, sprite, dir;
                  if (NetTest_GetPosition(m_Level, i, x, y, sprite, dir))
                  {
                      // Paso 159: copy the server's blink, and know if this Keen is dying
                      const int netFlags = NetTest_GetPlayerFlags(i);
                      m_Player[i].dontdraw = (netFlags & 2) != 0;    
                      // Paso 116g: we arrived during this level: our Keen waits hidden at the server's spot
                      if (i == mySlotNow && gWaitNextLevel)
                      {
                          m_Player[i].dontdraw = true;
                          m_Player[i].pdie = PDIE_NODIE;
                          m_Player[i].moveToForce(GsVec2D<int>(x, y));
                          continue;  // Not playing this level: send no position to the server
                      }            
                      // Paso K23-2: the server says this Keen just died: now it dies here too (sound and animation)
                      static bool sNetDead[8] = {false};
                      const bool netDead = (netFlags & 1) != 0;
                      if (netDead && !sNetDead[i] && m_Player[i].pdie == PDIE_NODIE)
                      {
                          gNetKillNow = true;
                          m_Player[i].kill(true);
                          gNetKillNow = false;
                      }
                      sNetDead[i] = netDead;
                      // Paso 163: only the server kills. If this PC "killed" a Keen on its own, undo it.
                      if (!(netFlags & 1) && m_Player[i].pdie != PDIE_NODIE)
                      {
                          m_Player[i].pdie = PDIE_NODIE;
                          m_Player[i].solid = true;
                          if (m_Player[i].mpCamera)
                              m_Player[i].mpCamera->allowLead(i);  // Camera may follow it again
                          gLogging.textOut(FONTCOLORS::RED, "[NET] Local death undone for P"
                              + std::to_string(i + 1) + " at "
                              + std::to_string(m_Player[i].getXPosition()) + ","
                              + std::to_string(m_Player[i].getYPosition()) + " server says "
                              + std::to_string(x) + "," + std::to_string(y) + "\n");  // Paso 116b
                      }
                      static bool myKeenWasDying = false;
                      if (i == mySlotNow && (netFlags & 1))
                      {
                          myKeenWasDying = true;  // Our Keen is dying: just copy the server (below)
                          NetTest_ClearMyPosition();   // Paso K4-68h: a dead Keen has no position
                      }

                      // Paso 144: our own Keen (inside levels) moves by itself (not while dying).
                      if (i == mySlotNow && m_Level != WORLD_MAP_LEVEL_VORTICON && !(netFlags & 1))
                      {
                          // Paso 159: it just came back to life: jump to where the server put it
                          if (myKeenWasDying)
                          {
                              myKeenWasDying = false;
                              m_Player[i].moveToForce(GsVec2D<int>(x, y - 256));  // Paso K4-68j: 8 pixels up
                              gLogging.textOut(FONTCOLORS::GREEN, "[NET] Respawn: back at the server's point\n");
                          }
                          // Paso 146/158: remember where our Keen was in the last 64 frames (about 1 second)
                          static int histX[64], histY[64];
                          static int histNext = 0, histCount = 0;
                          // Paso K4-68i: just connected again: copy the server's place, do not send ours
                          if (DEATHMATCH && sRejoinAt != 0)
                          {
                              m_Player[i].moveToForce(GsVec2D<int>(x, y));
                              histCount = 0;
                              histNext = 0;
                              NetTest_ClearMyPosition();
                              continue;
                          }
                          // Paso K23-2: this was inside the block above, after "continue", so it never ran
                          if (DEATHMATCH && sLift)
                          {
                              sLift = false;
                              m_Player[i].moveToForce(GsVec2D<int>(x, y - 256));  // Paso K4-68j: 8 pixels up
                          }
                          // Paso 169: the first second of a level, don't follow big jumps
                          // (the server may still send old positions from before the level started)
                          static int levelFrames = 0, lastLevelSeen = -1;
                          if (m_Level != lastLevelSeen)
                          {
                              lastLevelSeen = m_Level;
                              levelFrames = 0;
                              histCount = 0;
                              histNext = 0;
                          }
                          if (levelFrames < 60)
                              levelFrames++;
                          const int myX = m_Player[i].getXPosition();
                          const int myY = m_Player[i].getYPosition();
                          histX[histNext] = myX;
                          histY[histNext] = myY;
                          histNext = (histNext + 1) % 64;
                          if (histCount < 64)
                              histCount++;

                          // Find the moment in our memory closest to what the server says
                          int bestDist = 1 << 30, bestDx = 0, bestDy = 0;
                          for (int h = 0; h < histCount; h++)
                          {
                              const int ddx = x - histX[h];
                              const int ddy = y - histY[h];
                              const int dist = (ddx < 0 ? -ddx : ddx) + (ddy < 0 ? -ddy : ddy);
                              if (dist < bestDist)
                              {
                                  bestDist = dist;
                                  bestDx = ddx;
                                  bestDy = ddy;
                              }
                          }

                          // Paso 158: our PC decides where our Keen is.
                          // Only when the server moved it far away (respawn, teleport) do we follow it.
                          // Paso K4-68g: after a cut, give the server 1.5 seconds to learn where we are now
                          static Uint32 cutAt = 0;
                          if (!NetTest_IsServerFresh())
                              cutAt = SDL_GetTicks();
                          if (bestDist > 2048 && levelFrames >= 60 &&
                              (cutAt == 0 || SDL_GetTicks() - cutAt > 1500))   // Paso K4-68f: never back to an old position
                          {
                              m_Player[i].moveToForce(GsVec2D<int>(x, y - 256));
                              histCount = 0;
                              histNext = 0;
                              gLogging.textOut(FONTCOLORS::RED, "[NET] Fix: BIG jump, off by "
                                  + std::to_string(bestDx) + ", " + std::to_string(bestDy) + "\n");
                          }

                          // Paso 158: tell the server where our Keen is now
                          NetTest_SetMyPosition(m_Player[i].getXPosition(), m_Player[i].getYPosition(),
                                                m_Player[i].mSpriteIdx, m_Player[i].xDirection);
                          continue;  // Keep our own drawing and direction
                      }
                      // Paso 162: other players glide to the server's position instead of jumping
                      static int tgtX[8], tgtY[8], velX[8], velY[8], drawX[8], drawY[8];
                      static int waitFrames[8] = {0};
                      static bool smoothOk[8] = {false};
                      if (!smoothOk[i] || x != tgtX[i] || y != tgtY[i])
                      {
                          // New position from the server: remember how fast it is moving
                          const int frames = waitFrames[i] + 1;
                          velX[i] = (x - tgtX[i]) / frames;
                          velY[i] = (y - tgtY[i]) / frames;
                         // Paso 163: a huge jump (first time, respawn) is not real movement
                          if (!smoothOk[i] || velX[i] > 512 || velX[i] < -512 ||
                              velY[i] > 512 || velY[i] < -512)
                              velX[i] = velY[i] = 0;
                          tgtX[i] = x;
                          tgtY[i] = y;
                          waitFrames[i] = 0;
                      }
                      else if (waitFrames[i] == 0)
                          waitFrames[i] = 1;          // Nothing new: maybe lost, keep it moving 1 frame
                      else
                          velX[i] = velY[i] = 0;      // Still nothing: it really stopped
                      const int goalX = tgtX[i] + velX[i] * waitFrames[i];
                      const int goalY = tgtY[i] + velY[i] * waitFrames[i];
                      const int gdx = goalX - drawX[i];
                      const int gdy = goalY - drawY[i];
                      if (!smoothOk[i] || (netFlags & 1) ||
                          gdx > 2048 || gdx < -2048 || gdy > 2048 || gdy < -2048)
                      {
                          drawX[i] = goalX;           // Far away or dying: jump straight there
                          drawY[i] = goalY;
                          smoothOk[i] = true;
                      }
                      else
                      {
                          // Paso 164: less than 2 pixels away: land exactly (no 1-unit leftovers)
                          if (gdx > -64 && gdx < 64) drawX[i] = goalX; else drawX[i] += gdx / 2;
                          if (gdy > -64 && gdy < 64) drawY[i] = goalY; else drawY[i] += gdy / 2;
                      }
                      m_Player[i].moveToForce(GsVec2D<int>(drawX[i], drawY[i]));
                      m_Player[i].mSpriteIdx = sprite;   // Same drawing as server
                      m_Player[i].xDirection = dir;      // Same looking direction
                          // Paso 427b: our own Keen on the world map: step sound when its walking drawing changes
                      if (i == mySlotNow && m_Level == WORLD_MAP_LEVEL_VORTICON)
                      {
                          static int lastSprite = -1, lastX = 0, lastY = 0;
                          const bool moved = (x != lastX || y != lastY);
                          if (lastSprite >= 0 && sprite != lastSprite && moved)
                              gAudio.playSound(int(GameSound::KEEN_WALK));
                          lastSprite = sprite;
                          lastX = x;
                          lastY = y;
                      }
                  }
              }

              // Network (server): send every shot and enemy to the clients
              {
                  int rx[32], ry[32], rs[32], ro[32];
                  int rn = 0;
                  static int ex[128], ey[128], es[128], ef[128];
                  int en = 0;
                  for (auto &obj : mSpriteObjectContainer)
                  {
                      if (!obj || obj->m_type == OBJ_PLAYER)
                          continue;
                      if (obj->m_type == OBJ_RAY)
                      {
                          if (rn < 32 && obj->exists)
                          {
                              rx[rn] = obj->getXPosition();
                              ry[rn] = obj->getYPosition();
                              rs[rn] = obj->mSpriteIdx;
                              // Paso 160: player number of the owner, or -1
                              CRay* rayObj = dynamic_cast<CRay*>(obj.get());
                              // Step F4-6: bombs are sent as "no owner", so the thrower's own screen draws them too
                              ro[rn] = (rayObj && rayObj->getOwnerType() == OBJ_PLAYER && !rayObj->mIsBomb)
                                       ? (int)rayObj->getOwnerID() : -1;
                              rn++;
                          }
                      }
                      else if (en < 128)
                      {
                          ex[en] = obj->getXPosition();
                          ey[en] = obj->getYPosition();
                          es[en] = obj->mSpriteIdx;
                          ef[en] = (obj->exists ? 1 : 0) | (obj->mIsDead ? 2 : 0);
                          en++;
                      }
                  }
                  NetTest_SendRays(m_Level, rx, ry, rs, ro, rn);
                  NetTest_SendEnemies(m_Level, ex, ey, es, ef, en);
                  
                  // Inventories (lives, ammo, score...) of every player
                  static stInventory invs[8];
                  int pn = (int)std::min<size_t>(m_Player.size(), 8);
                  for (int i = 0; i < pn; i++)
                      invs[i] = m_Player[i].inventory;
                  NetTest_SendInventoryIfChanged(m_Level, invs, (int)sizeof(stInventory), pn);   // Paso INV1
                  NetTest_SendGameInfo(DEATHMATCH, FRAG_LIMIT, gTimeLimitMin, pn, m_Level);
              }

              // Network (client): copy shots and enemies from the server
              if (NetTest_GetServerLevel() == m_Level)
              {
                  const int rayCount = NetTest_GetRayCount(m_Level);
                  const int enemyCount = NetTest_GetEnemyCount(m_Level);
                  int ri = 0;  // Next server shot to use
                  int ei = 0;  // Next server enemy to use

                  for (auto &obj : mSpriteObjectContainer)
                  {
                      if (!obj || obj->m_type == OBJ_PLAYER)
                          continue;
                      int x, y, sprite, flags;
                      if (obj->m_type == OBJ_RAY)
                      {
                          // Paso 161: a shot fired here by our own Keen
                          CRay* localRay = dynamic_cast<CRay*>(obj.get());
                          if (localRay && localRay->getOwnerType() == OBJ_PLAYER)
                          {
                              if (localRay->exists)
                              {
                                  // Paso 168: our shot stops (zap) when it touches another Keen,
                                  // just like on the server. Only a picture: the server decides the kill.
                                  if (localRay->isFlying())
                                  {
                                      for (int j = 0; j < (int)m_Player.size() && j < 8; j++)
                                      {
                                          // Paso 306: in team Deathmatch, our shot goes through teammates
                                          const bool teammate = gTeams && NetTest_GetPlayerTeam(j) == NetTest_GetPlayerTeam(mySlotNow);
                                          if (j != mySlotNow && !teammate && NetTest_IsSlotActive(j) &&
                                              !(NetTest_GetPlayerFlags(j) & 1) &&
                                              localRay->hitdetect(m_Player[j]))
                                          {
                                              localRay->setZapped();
                                              break;
                                          }
                                      }
                                  }
                                  continue;                    // Still flying: leave it alone
                              }
                              localRay->setOwner(OBJ_RAY, 0);  // Finished: reuse it for server shots
                          }
                          // Paso 161: skip the server's copies of our own shots (ours are already drawn)
                          while (ri < rayCount && NetTest_GetRayOwner(ri) == mySlotNow)
                              ri++;

                          // Reuse our shot objects instead of creating new ones
                          if (ri < rayCount)
                          {
                              NetTest_GetRay(ri, x, y, sprite);
                              obj->moveToForce(GsVec2D<int>(x, y));
                              obj->mSpriteIdx = sprite;
                              obj->exists = true;
                              ri++;
                          }
                          else
                              obj->exists = false;
                      }
                      else if (ei < enemyCount)
                      {
                          // Enemy number "ei" is the same on both sides
                          NetTest_GetEnemy(ei, x, y, sprite, flags);
                          // Paso K23-1: a platform glides, and our Keen rides on it
                          if (CCarrier *carrier = dynamic_cast<CCarrier*>(obj.get()))
                          {
                              if ((flags & 1) == 0 || (flags & 2) != 0)
                                  carrier->releaseRiders();
                              carrier->netMoveTo(x, y);
                          }
                          else
                              obj->moveToForce(GsVec2D<int>(x, y));
                          obj->mSpriteIdx = sprite;
                          obj->exists  = (flags & 1) != 0;
                          obj->mIsDead = (flags & 2) != 0;
                          ei++;
                      }
                      else if (dynamic_cast<CNetPicture*>(obj.get()) != nullptr)
                          obj->exists = false;   // Paso K23-3: the server does not have it any more
                  }
                  // Paso K23-3: the server has more objects than us: show their pictures
                  {
                      int last = -1;
                      for (int k = ei; k < enemyCount; k++)
                      {
                          int x, y, sprite, flags;
                          NetTest_GetEnemy(k, x, y, sprite, flags);
                          if (flags & 1)
                              last = k;
                      }
                      for (; ei <= last; ei++)
                      {
                          int x, y, sprite, flags;
                          NetTest_GetEnemy(ei, x, y, sprite, flags);
                          std::unique_ptr<CNetPicture> pic(new CNetPicture(mMap, x, y));
                          pic->mSpriteIdx = sprite;
                          pic->exists  = (flags & 1) != 0;
                          pic->mIsDead = (flags & 2) != 0;
                          mSpriteObjectContainer.push_back(move(pic));
                      }
                  }
                  // Copy every player's inventory from the server
                  for (int i = 0; i < (int)m_Player.size() && i < 8; i++)
                      NetTest_GetInventory(i, &m_Player[i].inventory, (int)sizeof(stInventory));
   
                  // Deathmatch: round clock received from the server
                  extern int gNetTimeLeftSec;
                  if (!m_Player.empty())
                      gNetTimeLeftSec = m_Player[0].inventory.timeLeftSec;

                  // Not enough shot objects: create the missing ones
                  for (; ri < rayCount; ri++)
                  {
                      if (NetTest_GetRayOwner(ri) == mySlotNow)
                          continue;  // Paso 161: our own shot, already drawn here
                      int x, y, sprite;
                      NetTest_GetRay(ri, x, y, sprite);
                      std::unique_ptr<CRay> ray(new CRay(mMap, x, y, RIGHT, RIGHT, 0,
                                                         OBJ_RAY, 0, 0));
                      ray->mSpriteIdx = sprite;
                      mSpriteObjectContainer.push_back(move(ray));
                  }
              }
                // Network (client): the camera follows my own Keen
              {
                  int mySlot = NetTest_GetMySlot();
                  // Paso 123: the server's own Keen is player 1 (slot 0) in Deathmatch
                  // Paso HUD5: not in a local Deathmatch: there the camera key chooses whom to follow
                  if (mySlot < 0 && ((DEATHMATCH && NetTest_IsOnline()) || NetTest_IsHosting()))  // Paso K4-45a: CO-OP server too
                      mySlot = 0;
                // Paso 178: spectator: RIGHT/LEFT arrow = next/previous connected player
                  if (Net_WatchOnly())
                  {
                      const int count = (int)std::min<size_t>(m_Player.size(), 8);
                      int step = 0;
                      // Paso 178b: read the arrows straight from SDL (the network blocks the normal keys)
                      static bool prevRight = false, prevLeft = false;
                      const Uint8* keys = SDL_GetKeyboardState(nullptr);
                      const bool right = keys[SDL_SCANCODE_RIGHT] != 0 || gInput.getRawPadCommand(0, IC_RIGHT);
                      const bool left  = keys[SDL_SCANCODE_LEFT]  != 0 || gInput.getRawPadCommand(0, IC_LEFT);
                      if (right && !prevRight) step = 1;   // Only at the moment it is pressed
                      if (left  && !prevLeft)  step = -1;
                      prevRight = right;
                      prevLeft  = left;
                      if (gSpecFree)
                          step = 0;  // Paso 181: in free mode the arrows move the camera instead
                      // Also move on by itself if the player we watch left the game
                      // Paso LIV1: or if it has no lives left (there is nothing to see until the next round)
                      extern int gDMLives;
                      auto canWatch = [&](const int i)
                      {
                          return NetTest_IsSlotActive(i) &&
                                 (!DEATHMATCH || gDMLives == 0 || i >= count || m_Player[i].inventory.lives > 0);
                      };
                      if (count > 0 && (step != 0 || !canWatch(gSpecFollow)))
                      {
                          if (step == 0)
                              step = 1;
                          for (int tries = 0; tries < count; tries++)
                          {
                              gSpecFollow = (gSpecFollow + step + count) % count;
                              if (canWatch(gSpecFollow))
                                  break;  // Found a connected player
                          }
                      }
                  }
                // Paso 177b: a spectator follows the player it chose
                  if (Net_WatchOnly())
                      mySlot = gSpecFollow;
                  if (mySlot >= 0 && mySlot < (int)m_Player.size())
                  {
                      mCamLead = mySlot;
                      CCamera::setLead(mySlot);  // Tell the camera too
                  }
                // Paso 181: spectator: F = free camera on/off; in free mode the arrows move the view
                  if (Net_WatchOnly() && mCamLead >= 0 && mCamLead < (int)m_Player.size())
                  {
                      auto &lead = m_Player[mCamLead];
                      const Uint8* fkeys = SDL_GetKeyboardState(nullptr);
                      if (Input_TakeFreeCamPress())  // Paso 181c: the key chosen in Controls > Misc
                      {
                          gSpecFree = !gSpecFree;
                          gSpecFreeX = (int)lead.getXPosition();  // Start where we look now
                          gSpecFreeY = (int)lead.getYPosition();
                          for (auto &pl : m_Player)  // Clean every camera's shift
                              if (pl.mpCamera)
                                  pl.mpCamera->mRelcam.x = pl.mpCamera->mRelcam.y = 0;
                      }
                      if (gSpecFree)
                      {
                          const int speed = 150;  // How fast the free camera moves
                          if (fkeys[SDL_SCANCODE_LEFT] || gInput.getRawPadCommand(0, IC_LEFT))  gSpecFreeX -= speed;
                          if (fkeys[SDL_SCANCODE_RIGHT] || gInput.getRawPadCommand(0, IC_RIGHT)) gSpecFreeX += speed;
                          if (fkeys[SDL_SCANCODE_UP] || gInput.getRawPadCommand(0, IC_UP))    gSpecFreeY -= speed;
                          if (fkeys[SDL_SCANCODE_DOWN] || gInput.getRawPadCommand(0, IC_DOWN))  gSpecFreeY += speed;
                          // Do not leave the map
                          const int maxX = (int)(mMap->m_width << CSF);
                          const int maxY = (int)(mMap->m_height << CSF);
                          gSpecFreeX = std::max(0, std::min(gSpecFreeX, maxX));
                          gSpecFreeY = std::max(0, std::min(gSpecFreeY, maxY));
                          // Paso 181 (fix): move the map view ourselves, centered on the chosen point
                          const auto res = gVideoDriver.getGameResolution();
                          int sx = (gSpecFreeX >> STC) - res.dim.x / 2;
                          int sy = (gSpecFreeY >> STC) - res.dim.y / 2;
                          const int maxSx = (mMap->m_width << 4) - res.dim.x - 32;   // Same limits as the camera
                          const int maxSy = (mMap->m_height << 4) - res.dim.y - 32;
                          sx = std::max(32, std::min(sx, maxSx));
                          sy = std::max(32, std::min(sy, maxSy));
                          mMap->gotoPos(sx, sy);
                      }
                    }
                 }   
              // Paso HUD5: on one PC the camera itself reads the camera key; here we only copy whom it follows
              if (!NetTest_IsOnline())
                  mCamLead = CCamera::getLead();
              if(m_Player.size() > static_cast<unsigned int>(mCamLead) )
              {
                  if(m_Player[static_cast<unsigned int>(mCamLead)].pdie)
                  {
                      const int numPlayers = gBehaviorEngine.numPlayers();
                      for( int i=0 ; i<numPlayers ; i++ )
                      {
                          if(m_Player[i].pdie)
                              cycleCamLead();
                      }
                  }
                  else
                  {
                      for(auto &player : m_Player)
                      {
                          // Process Players' Cameras
                            if (!(Net_WatchOnly() && gSpecFree))  // Paso 181: free camera = no auto camera
                              player.processCamera();
                      }
                  }
              }
            }

            for(auto &player : m_Player)
            {
                // Process Player Events
                player.processEvents();
                if(player.level_done == LEVEL_DONE_WALK)
                {
                    mCurMusicTrack = "-1";
                    gMusicPlayer.stop();
                }
            }


        }
    }

    if(mpFinale) // Finale processing if it is opened
    {
        // Paso K23-3: server: keep talking to the clients during the ending
        if (NetTest_GetServerStartResult() == 1)
        {
            const int zeros[8] = {0};
            NetTest_SendPositions(m_Level, sEndX, sEndY, sEndSprite, zeros, zeros, (int)std::min<size_t>(m_Player.size(), 8));
            Net_SendTiles(*mMap, m_Level, !gTantalusFired, true);
            NetTest_SendGameInfo(DEATHMATCH, FRAG_LIMIT, gTimeLimitMin, (int)std::min<size_t>(m_Player.size(), 8), m_Level);
        }

        mpFinale->ponder();

        if( mpFinale->getHasFinished() )
        {
            mpFinale.release();

            if(!m_gameover && NetTest_GetServerLevel() >= 0)
            {
                // Paso K23-3: client: the ending is over. Wait on the world map until the server finishes too
                mFinaleSeen = true;
                m_level_command = GOTO_WORLD_MAP;
                m_Level = WORLD_MAP_LEVEL_VORTICON;
                cleanup();
                init();
                return;
            }
            else if(!m_gameover)
            {
                CHighScores *pHighScores = new CHighScores();
                pHighScores->init();
                collectHighScoreInfo(*pHighScores);
                gEventManager.add(new GMSwitchToPassiveMode());
                gEventManager.add(new StartInfoSceneEvent( pHighScores ));
            }
        }
    }

    // Render the dialogs which are seen when the game is paused
    if( !mMessageBoxes.empty() )
    {
        // Finally draw Dialogs like status screen, game paused, etc.
        processPauseDialogs();
    }


    // Check if Sandwich Menu was clicked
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

    // Paso 116k: dedicated CO-OP: everybody dead with no lives left for 3 seconds -> back to the title
    {
        bool NetTest_GetCfgCoop(int& players);
        void NetTest_Notice(const std::string& text);
        static Uint32 sAllDeadSince = 0;
        int coopPlayers = 0;
        bool allDead = false;
        if (!DEATHMATCH && !mpFinale && !m_Player.empty() &&
            NetTest_GetServerStartResult() == 1 && NetTest_GetCfgCoop(coopPlayers))
        {
            allDead = true;
            bool someoneHere = false;  // Paso 425f: is at least one player connected?
            for (int i = 0; i < (int)m_Player.size(); i++)
            {
                if (NetTest_IsSlotActive(i))
                    someoneHere = true;
                const bool finished = !NetTest_IsSlotActive(i) || gServerSlotWaiting[i] ||
                    (m_Player[i].inventory.lives <= 0 && m_Player[i].pdie == PDIE_DEAD);
                if (!finished) { allDead = false; break; }
            }
            if (m_gameover)
                allDead = true;        // Paso K23-3: the Tantalus Ray destroyed the Earth
            if (!someoneHere)
                allDead = false;  // Paso 425f: empty server = nobody lost, keep waiting (no GAME OVER loop)
        }
        if (!allDead)
            sAllDeadSince = 0;
        else if (sAllDeadSince == 0)
            sAllDeadSince = SDL_GetTicks();
        else if (SDL_GetTicks() - sAllDeadSince > (gTantalusFired ? 15000u : 3000u))   // Paso K23-3: time to watch the Earth
        {
            sAllDeadSince = 0;
            NetTest_Notice("GAME OVER");
            gLogging.textOut(FONTCOLORS::RED, "[NET] Dedicated: everybody is out of lives, back to the title\n");
            gEventManager.add(new GMSwitchToPassiveMode());
            return;
        }
    }
    
    // Paso K23-3: dedicated server: the game is won and everybody had time to watch the ending
    if (sDedicatedEndAt != 0 && SDL_GetTicks() >= sDedicatedEndAt)
    {
        sDedicatedEndAt = 0;
        gLogging.textOut(FONTCOLORS::GREEN, "[NET] Dedicated: the game is won, back to the title\n");
        gEventManager.add(new GMSwitchToPassiveMode());
        return;
    }

    // Paso 116l: online client: only the server decides the game over
    if (m_gameover && !gTantalusFired && NetTest_GetServerStartResult() != 1 && NetTest_GetServerLevel() >= 0)
    {
        m_gameover = false;
        mpGameoverBmp.reset();
    }

    // Check if we are in gameover mode. If yes, than show the bitmaps and block the FKeys().
    // Only confirmation button is allowed
    if(m_gameover && !mpFinale) // game over mode
    {
        if( mpGameoverBmp )
        {
            // Paso K23-3: a client stays here until the server goes back to its title
            if( gInput.getPressedAnyCommand() && NetTest_GetServerLevel() < 0 )
            {
                CHighScores *pHighScores = new CHighScores();
                pHighScores->init();
                collectHighScoreInfo(*pHighScores);
                gEventManager.add(new GMSwitchToPassiveMode());
                gEventManager.add(new StartInfoSceneEvent( pHighScores ));
            }
        }
        else // Bitmap must first be created
        {
            GsBitmap *pBitmap = gGraphics.getBitmapFromStr(0, "GAMEOVER");
            gAudio.playSound(int(GameSound::GAME_OVER), SoundPlayMode::PLAY_NOW);
            mpGameoverBmp.reset( new CEGABitmap( mMap , gVideoDriver.getBlitSurface(), pBitmap) );

            GsRect<Uint16> gameRes = gVideoDriver.getGameResolution();

            mpGameoverBmp->setScrPos( (gameRes.dim.x/2) -(pBitmap->width()/2),
                                      (gameRes.dim.y/2) -(pBitmap->height()/2) );
        }
    }
    else // No game over
    {
        // Handle special functional keys for paused game, F1 Help, god mode, all items, etc.
        handleFKeys();
        verifyMultiplayerConsistency();
    }

}

void CPlayGameVorticon::render()
{
    // Check for fading processes if necessary
    if(gGraphics.Palette.in_progress())
    {
        gGraphics.Palette.applyFade();
    }

    // Draw all the Stuff here!
    drawAllElements();

    if( m_Level == WORLD_MAP_LEVEL_VORTICON && m_showKeensLeft )
    {
        showKeensLeft();
    }

    if(m_gameover && !mpFinale) // game over mode
    {
        if( mpGameoverBmp )
        {
            mpGameoverBmp->draw();
        }
    }

    if(gBehaviorEngine.mOptions[GameOption::SANDWICHMENU].value)
    {
        // The position of the sandwich menu depends on the configured blit resolution
        mMenuButtonRect.x = gVideoDriver.getBlitSurface()->w-mMenuButtonRect.w;

        auto menuButtonRectWithBorder = mMenuButtonRect;
        menuButtonRectWithBorder.y += gVideoDriver.getVidConfig().mHorizBorders;

        // Draw the Ingame button for mouse/finger control
        drawMenuInGameButton(menuButtonRectWithBorder);
    }
}

void CPlayGameVorticon::cycleCamLead()
{
    mCamLead++;

    const int numPlayers = gBehaviorEngine.numPlayers();
    if( mCamLead >= numPlayers  )
        mCamLead = 0;
}


void CPlayGameVorticon::handleFKeys()
{
    // Paso K4-43c: cheats never in Deathmatch; online, only if the server allows them
    const bool cheatsOk = NetTest_CheatsAllowed() && !DEATHMATCH;
    if (!cheatsOk)
    {
        auto &cheat = gBehaviorEngine.mCheatmode;
        cheat.god = false;          // Any cheat that was on turns off
        cheat.jump = false;
        cheat.items = false;
        cheat.noclipping = false;
    }

        // CTSpace Cheat
    // Paso K4-44e: online, the free items go only to the Keen of whoever asked
    const size_t numPlayers = size_t(gBehaviorEngine.numPlayers());
    auto giveCheatItems = [&](size_t i)
    {
        m_Player[i].pfiring = false;
        if (!m_Player[i].m_playingmode)
            return;
        CPhysicsSettings &Phy = gBehaviorEngine.getPhysicsSettings();
        if(Phy.misc.ctspace_keys)
        {
            m_Player[i].give_keycard(DOOR_YELLOW);
            m_Player[i].give_keycard(DOOR_RED);
            m_Player[i].give_keycard(DOOR_GREEN);
            m_Player[i].give_keycard(DOOR_BLUE);
        }
        else
        {
            m_Player[i].take_keycard(DOOR_YELLOW);
            m_Player[i].take_keycard(DOOR_RED);
            m_Player[i].take_keycard(DOOR_GREEN);
            m_Player[i].take_keycard(DOOR_BLUE);
        }
        m_Player[i].inventory.charges = Phy.misc.ctspace_ammo;
        m_Player[i].inventory.HasPogo = true;
        m_Player[i].inventory.lives += 5;
    };

    if (cheatsOk && ((gInput.getHoldedKey(KC) &&
                      gInput.getHoldedKey(KT) &&
                      gInput.getHoldedKey(KSPACE)) ||
                     gBehaviorEngine.mCheatmode.items))
    {
        gBehaviorEngine.mCheatmode.items = false;
        gInput.flushAll();
        if (NetTest_GetMySlot() >= 0)
            NetTest_RequestItemsCheat();          // Client: the server gives them to our Keen
        else if (NetTest_GetServerStartResult() == 1)
        {
            if (numPlayers > 0 && !NetTest_IsDedicated())
                giveCheatItems(0);                // Host: only its own Keen
        }
        else
        {
            for (size_t i = 0; i < numPlayers; i++)
                giveCheatItems(i);                // Local game: everybody, like the original
        }
        std::unique_ptr<CMessageBoxVort> msg(new CMessageBoxVort(gBehaviorEngine.getString("CTSPACECHEAT")));
        mMessageBoxes.push_back( move(msg) );
    }

    // Paso K4-44e: server: a client asked for the free items -> only its Keen gets them
    if (NetTest_GetServerStartResult() == 1)
    {
        const size_t first = NetTest_IsDedicated() ? 0 : 1;  // Dedicated: player 1 is a client too
        for (size_t i = first; i < numPlayers && i < 8; i++)
            if (NetTest_TakeItemsCheat((int)i))
                giveCheatItems(i);
    }


    // Cycle Cam Code
    // Paso HUD5: only online: on one PC this took the key away from the camera, and it worked every other time
    if( NetTest_IsOnline() && gInput.getPressedCommand(mCamLead, IC_CAMLEAD) )
    {
        cycleCamLead();
    }

    // GOD cheat -- toggle god mode
    // Paso K4-44i: read the real keys and switch only when G+O+D STARTS being held
    // (on the world map it switched twice in one press: on and off again)
    const Uint8* godKeys = SDL_GetKeyboardState(nullptr);
    const bool godHeld = godKeys[SDL_SCANCODE_G] && godKeys[SDL_SCANCODE_O] && godKeys[SDL_SCANCODE_D];
    static bool sGodWasHeld = false;
    const bool godPressed = godHeld && !sGodWasHeld;
    sGodWasHeld = godHeld;
    if ( cheatsOk && godPressed )
    {
        // Paso K4-43e: switch it ONCE (the old code switched it once per Keen: with 2 players it never turned on)
        gBehaviorEngine.mCheatmode.god = !gBehaviorEngine.mCheatmode.god;
        gBehaviorEngine.mCheatmode.jump = !gBehaviorEngine.mCheatmode.jump;

        std::vector<CPlayer>::iterator it_player = m_Player.begin();
        for( ; it_player != m_Player.end() ; it_player++)
        {

            // If player on map, disable the solid property of the players
            if(m_Level == 80)
            {
                it_player->solid = gBehaviorEngine.mCheatmode.noclipping;
                it_player->noclipping = gBehaviorEngine.mCheatmode.noclipping;
            }

            it_player->performCollisions();
        }

        gAudio.playSound(int(GameSound::GUN_CLICK), SoundPlayMode::PLAY_FORCE);

        // Show a message like in the original game
        std::unique_ptr<CMessageBoxVort> msg(
                    new CMessageBoxVort(
                        gBehaviorEngine.mCheatmode.god ?
                            gBehaviorEngine.getString("GODMODEON") :
                            gBehaviorEngine.getString("GODMODEOFF")));
        mMessageBoxes.push_back(move(msg));
        gInput.flushKeys();
    }

    if(gInput.getPressedKey(KP) && mMessageBoxes.empty())
    {
        gAudio.playSound(int(GameSound::GUN_CLICK), SoundPlayMode::PLAY_FORCE);
        std::unique_ptr<CMessageBoxVort> msg( new CMessageBoxVort("Game Paused") );
        mMessageBoxes.push_back(move(msg));
    }

    if(m_Player.empty())
    {
        return;
    }
}


#define ShareWithOthers(pattern) \
    bool pattern = false;  \
    for(size_t i=0;i<numPlayers;i++)  \
    {  \
        if(m_Player[i].inventory.pattern) \
        {  \
            pattern = true;  \
            break;  \
        } \
    }  \
    if(pattern)  \
    { \
        for(size_t i=0;i<numPlayers;i++)  \
        { \
            m_Player[i].inventory.pattern = true; \
        } \
    }


void CPlayGameVorticon::verifyMultiplayerConsistency()
{
    const size_t numPlayers = size_t(gBehaviorEngine.numPlayers());

    ShareWithOthers(HasPogo);
    ShareWithOthers(HasJoystick);
    ShareWithOthers(HasWiskey);
    ShareWithOthers(HasBattery);
    ShareWithOthers(HasVacuum);

}



// The Ending and mortimer cutscenes for example
void CPlayGameVorticon::verifyFinales()
{
    // Paso K23-3: online client: the server says when the ending starts
    sDedicatedEndAt = 0;
    if (NetTest_GetServerLevel() >= 0)
        return;

    // first we need to know which Episode we were on
    if(m_Episode == 1)
    {
        bool hasBattery, hasWiskey, hasJoystick, hasVaccum;
        hasBattery = hasWiskey = hasJoystick = hasVaccum = false;

        // Check if one of the Players has the items
        const unsigned int numPlayers = gBehaviorEngine.numPlayers();
        for( size_t i=0 ;i < numPlayers ; i++)
        {
            hasBattery |= m_Player[i].inventory.HasBattery;
            hasWiskey |= m_Player[i].inventory.HasWiskey;
            hasJoystick |= m_Player[i].inventory.HasJoystick;
            hasVaccum |= m_Player[i].inventory.HasVacuum;
        }

        // If they have have the items, we can go home
        if(hasBattery && hasWiskey && hasJoystick && hasVaccum)
            createFinale();
    }
    else if(m_Episode == 2)
    {
        bool allCitiesSaved;
        allCitiesSaved = mpLevelCompleted[4];
        allCitiesSaved &= mpLevelCompleted[6];
        allCitiesSaved &= mpLevelCompleted[7];
        allCitiesSaved &= mpLevelCompleted[9];
        allCitiesSaved &= mpLevelCompleted[11];
        allCitiesSaved &= mpLevelCompleted[13];
        allCitiesSaved &= mpLevelCompleted[15];
        allCitiesSaved &= mpLevelCompleted[16];

        if(allCitiesSaved)
            createFinale();
    }
    else if(m_Episode == 3)
    {
        if(mpLevelCompleted[16] == true) // If this level is completed, Mortimer has been killed!
            createFinale();
    }
}

void CPlayGameVorticon::createFinale()
{
    // Paso K23-3: dedicated server: nobody watches here. The clients have 2 minutes to see the ending
    if (NetTest_IsDedicated())
    {
        sDedicatedEndAt = SDL_GetTicks() + 120000;
        return;
    }
    for (size_t i = 0; i < m_Player.size() && i < 8; i++)
    {
        sEndX[i] = m_Player[i].getXPosition();
        sEndY[i] = m_Player[i].getYPosition();
        sEndSprite[i] = m_Player[i].mSpriteIdx;
    }
    // Paso K23-3: only Keen 1 acts in the ending, and the camera follows him
    for (size_t i = 1; i < m_Player.size(); i++)
        m_Player[i].dontdraw = true;
    if (!m_Player.empty())
    {
        m_Player[0].dontdraw = false;
        m_Player[0].beingteleported = false;
    }
    mCamLead = 0;
    CCamera::setLead(0);

    if(m_Episode == 1)
    {
        mpFinale.reset(new CEndingEp1(mMessageBoxes, mMap, m_Player, m_hideobjects, mSpriteObjectContainer));
    }
    else if(m_Episode == 2)
    {
        mpFinale.reset(new CEndingEp2(mMessageBoxes, mMap, m_Player, mSpriteObjectContainer));
    }
    else if(m_Episode == 3)
    {
        mpFinale.reset(new CEndingEp3(mMessageBoxes, mMap, m_Player, mSpriteObjectContainer));
    }
}

void CPlayGameVorticon::teleportPlayerFromLevel(CPlayer &player, int origx, int origy)
{
    int destx, desty;

    std::unique_ptr<CTeleporter> teleporter(
                new CTeleporter(mMap,
                                m_Player,
                                Uint32(origx),
                                Uint32(origy)) );

    player.beingteleported = true;
    player.solid = false;
    destx = gBehaviorEngine.getTeleporterTableAt(5).x;
    desty = gBehaviorEngine.getTeleporterTableAt(5).y;
    teleporter->solid = false;
    teleporter->direction = TELEPORTING_SCROLL;
    teleporter->destx = destx>>TILE_S;
    teleporter->desty = desty>>TILE_S;
    teleporter->whichplayer = int(player.m_index);
    mSpriteObjectContainer.push_back(move(teleporter));
}

void CPlayGameVorticon::collectHighScoreInfo(CHighScores &highScores)
{
    highScores.fetchScoreTable();

    if(m_Episode == 1)
    {
        bool extra[4];

        extra[0] = m_Player[0].inventory.HasJoystick;
        extra[1] = m_Player[0].inventory.HasBattery;
        extra[2] = m_Player[0].inventory.HasVacuum;
        extra[3] = m_Player[0].inventory.HasWiskey;

        highScores.writeEP1HighScore(m_Player[0].inventory.score, extra);
    }
    else if(m_Episode == 2)
    {
        // episode 2: game is won when all cities are saved
        int saved_cities=0;
        if (mpLevelCompleted[4]) saved_cities++;
        if (mpLevelCompleted[6]) saved_cities++;
        if (mpLevelCompleted[7]) saved_cities++;
        if (mpLevelCompleted[13]) saved_cities++;
        if (mpLevelCompleted[11]) saved_cities++;
        if (mpLevelCompleted[9]) saved_cities++;
        if (mpLevelCompleted[15]) saved_cities++;
        if (mpLevelCompleted[16]) saved_cities++;

        highScores.writeEP2HighScore(int(m_Player[0].inventory.score),
                                     saved_cities);
    }
    else
    {
        highScores.writeHighScoreCommon(int(m_Player[0].inventory.score));
    }
}

// This function draws the objects that need to be seen on the screen
void CPlayGameVorticon::drawObjects()
{
    if(m_hideobjects) return;

    if(mMap && !mpFinale)
        PowerItems_Draw(*mMap);   // Paso K23-4

    for( auto &obj : mSpriteObjectContainer )
        obj->draw();

    // We draw the Player as last, because we want to see him in front of the other objects
    std::vector<CPlayer>::iterator it_player = m_Player.begin();
    std::vector<CPlayer>::iterator it_end = m_Player.end();
    for (; it_player != it_end ; it_player++)
    {
        if(!it_player->beingteleported)
        {
            it_player->draw();
        }
    }

}

void CPlayGameVorticon::drawAllElements()
{
    // Animate the tiles of the map
    mMap->animateAllTiles();

    // Blit the background
    gVideoDriver.blitScrollSurfaces();

    // Draw all objects to the screen
    drawObjects();

    // RenderShake Effect
    mMap->renderShaking();

    // Draw masked tiles here!
    mMap->_drawForegroundTiles();

    for( size_t i=0 ; i<m_Player.size() ; i++ )
    {
        m_Player[i].drawStatusScreen();
    }

    if(mpFinale) // Finale processing if it is opened
    {
        mpFinale->render();
    }
    else if(Opt_ShowHUD()) // Draw the HUD (Paso 179b: also for spectators: TAB, chat, clock; Paso OPT2: online always)
    {
        for( auto &hud : mpHUDVec )
        {
            hud->render();
        }
    }

    // Paso 179: spectator: "OBSERVING NAME" at the bottom, in the middle
    if (Net_WatchOnly() && !mpFinale)
    {
        const std::string text = gSpecFree ? std::string("FREE CAMERA")
                                           : "OBSERVING " + NetTest_GetPlayerName(gSpecFollow);  // Paso 181
        auto *surface = gVideoDriver.getBlitSurface();
        const int x = (surface->w - (int)text.size() * 8) / 2;  // Each letter is 8 pixels wide
        const int y = surface->h - 10;
        auto &font = gGraphics.getFontLegacy(1);
        font.drawFont(surface, text, x, y, true);
    }                

    // Paso 116g: joined during a CO-OP level: tell the player why they only watch
    if (gWaitNextLevel && !mpFinale)
    {
        const std::string waitText = "WAITING FOR THE NEXT LEVEL";
        auto *waitSurface = gVideoDriver.getBlitSurface();
        const int waitX = (waitSurface->w - (int)waitText.size() * 8) / 2;
        gGraphics.getFontLegacy(1).drawFont(waitSurface, waitText, waitX, 30, true);
    }

    // Paso 116o: tell the player why they are only watching
    {
        extern bool gOutOfLives;
        if (gOutOfLives && !mpFinale)
        {
            const std::string text = "OUT OF LIVES - WAIT FOR THE NEXT ROUND";
            auto *surface = gVideoDriver.getBlitSurface();
            const int x = (surface->w - (int)text.size() * 8) / 2;  // Centered
            gGraphics.getFontLegacy(1).drawFont(surface, text, x, 30, true);
        }
    }
    
    // Paso K4-39c: a notice in the middle of the screen while the host has the game paused
    if (NetTest_IsPaused() && !mpFinale && !NetTest_IsMatchOver())   // Paso K4-40b3: no "PAUSED" over the final scores
    {
        const std::string text = (NetTest_GetServerStartResult() == 1) ? "PAUSED - PAUSE KEY: RESUME" : "PAUSED BY HOST";
        auto *surface = gVideoDriver.getBlitSurface();
        const int x = (surface->w - (int)text.size() * 8) / 2;   // each letter is 8 pixels wide
        const int y = surface->h / 2 - 4;
        gGraphics.getFontLegacy(1).drawFont(surface, text, x, y, true);
    }

    // Process the dialogs which are seen when the game is paused
    if( !mMessageBoxes.empty() )
    {
        // Finally draw Dialogs like status screen, game paused, etc.
        renderPauseDialogs();
    }


}
////
// Cleanup Routine
////
void CPlayGameVorticon::cleanup()
{
    if(!mSpriteObjectContainer.empty())
        mSpriteObjectContainer.clear();
}
