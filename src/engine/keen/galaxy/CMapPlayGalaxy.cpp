/*
 * CMapPlayGalaxy.cpp
 *
 *  Created on: 25.03.2011
 *      Author: gerstrong
 */

#include "CMapPlayGalaxy.h"
#include "common/ai/CPlayerBase.h"
#include "common/ai/CSpriteItem.h"  // Paso K5-5
#include "common/ai/Autogun.h"      // Paso K5-5
#include "common/ai/CFlag.h"  // Paso K4-23a
#include "common/ai/CBullet.h"  // Paso K4-60c3: gBombHits
#include "common/ai/platform/CPlatform.h"  // Paso K4-27a
#include "common/ai/platform/CPlatformDrop.h"  // Paso K4-75f
#include "common/ai/platform/CVarPlatform.h"   // Paso K4-77b
#include <algorithm>                        // Paso K4-27b: std::min / std::max
#include <array>                            // Paso K4-77c
#include "engine/core/CBehaviorEngine.h"
#include "ep4/CMapLoaderGalaxyEp4.h"
#include "ep5/CMapLoaderGalaxyEp5.h"
#include "ep6/CMapLoaderGalaxyEp6.h"
#include "ep4/ai/CInchWorm.h"
#include "ep4/ai/CFoot.h"
#include "ep4/ai/CSmokePuff.h"
#include "ep6/ai/CGrabbiter.h"   // Paso K6-1
#include "ep6/ai/CRocket.h"
#include "ep6/ai/CRope.h"
#include "engine/core/VGamepads/vgamepadsimple.h"
#include "fileio/CExeFile.h"
#include <base/GsLogging.h>
#include "graphics/GsGraphics.h"  // Paso K4-13b: gGraphics (to draw the server's enemies)
#include <base/video/CVideoDriver.h>
#include <widgets/GsMenuController.h>   // Paso K4-38c: to know if our menu is open

#include <base/interface/property_tree/property_tree.h>
#include <base/interface/Base64.h>

#include "GalaxyEngine.h"

#include <fstream>   // Paso K4-75a
#include <map>       // Paso K5-5

// Paso K4-75a: show the names over the other Keens? Chosen in PLAYER SETUP and kept in shownames.txt (0 = no)
static bool LoadShowNames()
{
    std::ifstream file("shownames.txt");
    int value = 1;
    if (!(file >> value))
        value = 1;   // no file yet: names on, as always
    return value != 0;
}
static bool sShowNames = LoadShowNames();
bool K4_GetShowNames()
{
    return sShowNames;
}
void K4_SetShowNames(const bool show)   // the menu calls this
{
    if (show == sShowNames)
        return;
    sShowNames = show;
    std::ofstream file("shownames.txt");
    if (file)
        file << (show ? 1 : 0) << "\n";
}

// Paso CAM3: Deathmatch: do UP and DOWN move the view? Chosen in PLAYER SETUP and kept in updownview.txt (1 = yes)
static bool LoadUpDownView()
{
    std::ifstream file("updownview.txt");
    int value = 0;
    if (!(file >> value))
        value = 0;   // no file yet: they do not move it
    return value != 0;
}
static bool sUpDownView = LoadUpDownView();
bool K4_GetUpDownView()
{
    return sUpDownView;
}
void K4_SetUpDownView(const bool move)   // the menu calls this
{
    if (move == sUpDownView)
        return;
    sUpDownView = move;
    std::ofstream file("updownview.txt");
    if (file)
        file << (move ? 1 : 0) << "\n";
}

// Paso FPS1: draw as few frames per second as the original in DOS? Chosen in PLAYER SETUP and kept in classicmotion.txt (1 = yes)
static bool LoadClassicMotion()
{
    std::ifstream file("classicmotion.txt");
    int value = 0;
    if (!(file >> value))
        value = 0;   // no file yet: the normal, smoother drawing
    return value != 0;
}
static bool sClassicMotion = LoadClassicMotion();
bool K4_GetClassicMotion()
{
    return sClassicMotion;
}
void K4_SetClassicMotion(const bool classic)   // the menu calls this
{
    if (classic == sClassicMotion)
        return;
    sClassicMotion = classic;
    std::ofstream file("classicmotion.txt");
    if (file)
        file << (classic ? 1 : 0) << "\n";
}

void NetTest_SendTiles(int level, const uint8_t* data, int count);       // Paso K4-22: lives in NetTest.cpp
int NetTest_GetTiles(int myLevel, const uint8_t*& data, int& serial);    // Paso K4-22
bool NetTest_IsSlotActive(int slot);  // Paso K4-17g: lives in NetTest.cpp
bool NetTest_IsDedicated();           // Paso K4-69b: lives in NetTest.cpp
bool NetTest_IsOnline();              // Paso HUD3: lives in NetTest.cpp (false = everybody plays on this PC)
// Paso K4-69b: number of the first Keen that belongs to a client.
// Normal host: 1 (Keen 0 is the host). Dedicated server: 0 (nobody plays on the server).
static int FirstRemoteKeen() { return NetTest_IsDedicated() ? 0 : 1; }
void NetTest_SendPositions(int level, const int* xs, const int* ys,
                           const int* sprites, const int* dirs, const int* flags, int count);  // Paso K4-7: lives in NetTest.cpp
bool NetTest_GetPosition(int myLevel, int i, int& x, int& y, int& sprite, int& dir);  // Paso K4-8
int NetTest_GetServerLevel();   // Paso K4-8
int NetTest_GetMySlot();        // Paso K4-8
void NetTest_PredictMyKeen();   // Paso K4-8
int NetTest_GetPlayerFlags(int i);  // Paso K4-11: 1 = dying
bool NetTest_IsServerFresh();       // Paso K4-68d: false = nothing arrives from the server right now
void NetTest_TrackDeath(int slot, bool dead);   // Paso K4-56a: lives in NetTest.cpp
int NetTest_GetKiller(int victim);                // Paso K4-57a: lives in NetTest.cpp (-1 = nobody)
void NetTest_SetKiller(int victim, int killer);   // Paso K4-57a: lives in NetTest.cpp
extern bool gSuicidePenalty;                      // Paso K4-57a: the SUICIDE PENALTY option
extern int gFrags[8];                             // Paso K4-57a: kills of each player
extern const int MIN_FRAGS;                       // 1.0.1: lives in CRay.cpp (-100)
#include "engine/keen/vorticon/ai/DMConfig.h"     // Paso K4-59a: Deathmatch values
bool Opt_ShowHUD();                               // Paso OPT2: lives in NetTest.cpp
extern int gHudHealth[8];                         // Paso K4-59a: lives in CHUD.cpp
extern int gHudBombs[8];                          // Paso K4-60b2: lives in CHUD.cpp
void K4Items_Clear();                             // Paso K4-57b: lives in CPlayerBase.cpp
void K4Items_Update(std::shared_ptr<CMap> map);   // Paso K4-57b
bool K4Items_JustTook(const int x, const int y);  // Paso ITM1: these two live in CPlayerBase.cpp
extern bool gK4TellTiles;
void NetTest_SetMyPosition(int x, int y, int sprite, int dir);  // Paso K4-12a
bool NetTest_GetClientPosition(int slot, int& x, int& y, int& sprite, int& dir);  // Paso K4-12b
void NetTest_SendEnemies(int level, const int* xs, const int* ys,
                         const int* sprites, const int* flags, int count);  // Paso K4-13a
int NetTest_GetEnemyCount(int myLevel);                                 // Paso K4-13b
void NetTest_GetEnemy(int i, int& x, int& y, int& sprite, int& flags);  // Paso K4-13b
void NetTest_SendWorldSound(int level, int snd, int owner, int x, int y);            // Paso K5-5
bool NetTest_NextWorldSound(int myLevel, int& snd, int& owner, int& x, int& y);      // Paso K5-5
extern bool (*gSpriteSoundHook)(CSpriteObject &obj, int snd);                        // Paso K5-5: lives in CSpriteObject.cpp
std::string NetTest_GetPlayerName(int slot);  // Paso K4-25d: lives in NetTest.cpp
int NetTest_GetPlayerPing(int slot);          // Paso K4-25d: -1 = not online
void NetTest_SendInventory(const void* data, int size, int count);  // Paso K4-20: lives in NetTest.cpp
bool NetTest_GetInventory(int i, void* out, int size);              // Paso K4-20
bool NetTest_TakeGemPlaced(int& slot, int& tx, int& ty);            // Paso K4-27i: lives in NetTest.cpp
void NetSwitch_Add(int tx, int ty);                                 // Paso K4-75g: lives in CPlayerLevel.cpp
// Paso K4-77c: Deathmatch: holders where a Keen of this PC just put a gem (CPlayerLevel.cpp calls this)
static std::vector<std::pair<int, int>> sGemsPlacedHere;
void K4Door_Add(int tx, int ty) { sGemsPlacedHere.push_back({tx, ty}); }
int NetTest_GetServerStartResult();   // Paso K4-28e: 1 = we are hosting
// Paso K5-2: lifts, teleporters, fuses and the security card of Keen 5
#include "engine/core/spritedefines.h"                                  // BLANKSPRITE
bool K5_SetLift(CMap &map, const int x, const int y, const int step);   // lives in CPlayerWM.cpp
void NetCard_Add(int slot, int tx, int ty);                             // lives in CPlayerLevel.cpp
static int sSendDoorFrames = 0;                 // Server: a big door is moving: send the changes more often
void NetCard_Started() { sSendDoorFrames = 90; }
void NetSwitch_Tell() { sSendDoorFrames = 65; }   // Paso BRG1: a switch was used: tell the clients during 1 second (a message can get lost)
static Uint32 sNetMapJumpUntil[8] = {0};        // Server: we moved this client's Keen on the world map: wait for him
void NetWM_EverybodyJumps()
{
    for (auto &until : sNetMapJumpUntil)
        until = SDL_GetTicks() + 15000;
}
// Paso K6-1: Keen 6: who travels over the map: 0 = nobody carries him, 1 = the rocket (or, on a client, the server), 2 = the satellite
int gWMCarried[8] = {0};
static int sRocketRider = -1;       // who started the rocket
static bool sGrabbiterFed = false;  // the grabbiter sleeps
void NetWM_SetCarried(int idx, int how)
{
    if (idx < 0 || idx >= 8)
        return;
    gWMCarried[idx] = how;
    if (how == 1)
        sRocketRider = idx;
    if (how == 0)
        sNetMapJumpUntil[idx] = SDL_GetTicks() + 15000;   // his PC comes to this place, not the other way round
}
bool K6_HasRope();                  // these live in CPlayerWM.cpp
void K6_SetRope(const bool on);
// Paso K4-48e2: "Keen start" marks of the level (CMapLoaderGalaxy.cpp)
extern int gK4SpawnCount;
extern int gK4SpawnTileX[32];
extern int gK4SpawnTileY[32];
extern int gK4SpawnDir[32];
// Paso K4-48d: Deathmatch: where each Keen appeared at the start of the level (respawn point)
static int sDMSpawnLevel = -1;
static GsVec2D<int> sDMSpawn[8];
static bool sDMSpawnSet[8] = {};
static bool sDMArrived[8] = {false};   // Paso K4-54d: Server: this player already loaded the level and is playing
// Paso K4-48e3: rotate the respawns through the level's marks
extern bool DEATHMATCH;
extern bool gTeams;                   // Paso K4-55b: the TEAMS option
bool NetKeen_HasCharacter(const int slot);   // Paso K4-67d: lives in CEGAGraphicsGalaxy.cpp
int NetTest_GetPlayerTeam(int slot);  // Paso K4-55b: lives in NetTest.cpp (0 = RED, 1 = BLUE)
static int sDMOffX = 0, sDMOffY = 0;     // distance from a mark to where Keen really stands
static bool sDMOffsetSet = false;
static int sDMRespawnTimes[8] = {0};    // how many times each player came back
static int sDMNextDir[8] = {0};         // Paso K4-48e4: direction of the mark (1 right, -1 left, 0 = keep)
bool NetDM_GetSpawn(int idx, GsVec2D<int>& pos)
{
    if (idx < 0 || idx >= 8) return false;
    // Paso K4-48e3: level with extra marks: each respawn goes to the next mark
    if (DEATHMATCH && gK4SpawnCount > 1 && sDMOffsetSet)
    {
        sDMRespawnTimes[idx]++;
        const int p = (idx + sDMRespawnTimes[idx]) % gK4SpawnCount;
        sDMNextDir[idx] = gK4SpawnDir[p];   // Paso K4-48e4: look where the mark looks
        pos = GsVec2D<int>((gK4SpawnTileX[p] << CSF) + sDMOffX,
                           (gK4SpawnTileY[p] << CSF) + sDMOffY);
        return true;
    }
    if (!sDMSpawnSet[idx]) idx = 0;            // unknown: use player 1's start
    if (!sDMSpawnSet[idx]) return false;
    pos = sDMSpawn[idx];
    return true;
}

// Paso K4-49c: Deathmatch: a dead Keen comes back by itself after 3 seconds
static Uint32 sDMGoneSince[8] = {0};
static Uint32 sNoFollowUntil[8] = {0};   // Paso K4-59c2: just came back to life: his old position does not count
void NetTest_ForgetClientPosition(int slot);   // 1.0.1: lives in NetTest.cpp
void NetDM_ClearRespawnTimers()
{
    for (int s = 0; s < 8; s++)
        sDMGoneSince[s] = 0;
}
bool NetDM_AutoRespawnDue(int idx)
{
    if (!DEATHMATCH || idx < 0 || idx >= 8)
        return false;
    const Uint32 now = SDL_GetTicks();
    if (sDMGoneSince[idx] == 0)   // first moment we see him gone: start counting
    {
        sDMGoneSince[idx] = now;
        return false;
    }
    return (now - sDMGoneSince[idx]) >= 3000;
}

// Paso K4-48h3: a new game: forget the start points (and give everybody the shield again)
void NetDM_ResetSpawns()
{
    K4Items_Clear();   // Paso K4-57b: a new game: no items waiting to come back
    sDMSpawnLevel = -1;
        sDMOffsetSet = false;   // Paso K4-48e3
    for (int s = 0; s < 8; s++)
        sDMArrived[s] = false;   // Paso K4-54d
    for (int s = 0; s < 8; s++)
        sDMRespawnTimes[s] = 0;
    NetDM_ClearRespawnTimers();   // Paso K4-49c
    for (int s = 0; s < 8; s++)
        sDMSpawnSet[s] = false;
}

// Paso K4-48d2: Deathmatch: a Keen that just came back can't be killed for a moment (shield)
extern bool DEATHMATCH;
extern Uint32 PROTECT_TIME_MS;   // lives in CPlayGameLevel.cpp (Keen 1); the menu changes it
static Uint32 sDMShieldUntil[8] = {0};
static bool sDMBlinking[8] = {false};
extern int gK4LaserShots[8];     // Paso K4-61a: lives in CPlayerBase.cpp
extern int gK4Pickups[8];        // Paso K4-69c: lives in CSpriteItem.cpp
extern int gK4PickupSound[8];    // Paso K4-69c
#include <base/audio/Audio.h>    // Paso K4-69c
extern int gK4LaserType[8];      // Paso K4-61b: lives in CPlayerBase.cpp too
// Paso K4-64a: double damage: how much a shot or a bomb of this player hurts right now
extern Uint32 gDoubleUntil[8];   // lives in CPlayerItems.cpp (Keen 1)
int NetDM_DamageOf(int shooter, int damage)
{
    if (DEATHMATCH && shooter >= 0 && shooter < 8 && SDL_GetTicks() < gDoubleUntil[shooter])
        return damage * 2;
    return damage;
}
void NetDM_StartShield(int idx)
{
    if (DEATHMATCH && idx >= 0 && idx < 8)
        sDMShieldUntil[idx] = SDL_GetTicks() + PROTECT_TIME_MS;
    if (idx >= 0 && idx < 8)
        gK4LaserShots[idx] = 0;   // Paso K4-61a: he starts or comes back to life: only the normal laser
    if (idx >= 0 && idx < 8)
        gDoubleUntil[idx] = 0;    // Paso K4-64a: and no double damage
}
// Paso K4-63a: the shield item: protected for "ms" (it never makes a longer shield shorter)
void NetDM_GiveShield(int idx, int ms)
{
    if (!DEATHMATCH || idx < 0 || idx >= 8)
        return;
    const Uint32 until = SDL_GetTicks() + ms;
    if (sDMShieldUntil[idx] < until)
        sDMShieldUntil[idx] = until;
}
bool NetDM_IsShielded(int idx)
{
    return DEATHMATCH && idx >= 0 && idx < 8 && SDL_GetTicks() < sDMShieldUntil[idx];
}
// Paso K4-58a: the game was paused for "gap" ms: the shield and the 3 seconds to come back wait too
void NetDM_ShiftTimers(Uint32 gap)
{
    for (int s = 0; s < 8; s++)
    {
        if (sDMShieldUntil[s] != 0)
            sDMShieldUntil[s] += gap;
        if (gDoubleUntil[s] != 0)
            gDoubleUntil[s] += gap;   // Paso K4-64b: the double damage waits too
        if (sDMGoneSince[s] != 0)
            sDMGoneSince[s] += gap;
    }
}
// Paso K4-48d2b: Client: blink any Keen the server says has the shield (flag 4)
static bool sNetBlinkOn[8] = {false};
static void NetDM_ApplyBlink(galaxy::CPlayerBase *player, int i)
{
    if (i < 0 || i >= 8)
        return;
    if (NetTest_GetPlayerFlags(i) & 4)
    {
        player->dontdraw = ((SDL_GetTicks() / 100) % 2) == 0;
        sNetBlinkOn[i] = true;
    }
    else if (sNetBlinkOn[i])
    {
        player->dontdraw = false;   // shield over: visible again
        sNetBlinkOn[i] = false;
    }
}
void NetTest_Notice(const std::string& text);   // Paso K4-28n: lives in NetTest.cpp
bool NetTest_IsClientInGame(int slot);   // Paso K4-29b: lives in NetTest.cpp
bool Input_TakeFreeCamPress();   // Paso K4-29l: lives in CInput.cpp (the free camera key, like Keen 1)
void NetTest_SetSpectatorCamera(int x, int y);           // Paso K4-30b: lives in NetTest.cpp
bool NetTest_GetSpectatorCamera(int i, int& x, int& y);  // Paso K4-30c: lives in NetTest.cpp

// Paso K4-20: one player's inventory as it travels over the network (only plain numbers)
struct NetInvGalaxy
{
    int32_t lives, points, lifeAt, drops, bullets;
    int32_t gemRed, gemBlue, gemGreen, gemYellow, keycards;
    int32_t health;   // Paso K4-59a
    int32_t bombs;    // Paso K4-60b2
    int32_t laserType, laserShots;   // Paso K4-61b: special laser (0 normal, 1 triple, 2 rapid) and its shots
    int32_t doubleDamage;   // Paso K4-64b: 1 = double damage is on
    int32_t pickups, pickupSound;   // Paso K4-69c: how many items he took, and the sound of the last one
    int32_t hook, sandwich, rocketCard;   // Paso K6-1: Keen 6
    int32_t mapState;                     // Paso K6-1: 1 = the rope is there, 2 = the grabbiter sleeps
};   

// Paso K4-28c: Client: did we come into this game through the world map, like everybody? (reset by each new game)
static bool sNetSawWorldMap = false;
static bool sNetJoinDone = false;
static Uint32 sNetJoinGraceUntil = 0;
void NetJoin_Reset() { sNetSawWorldMap = false; sNetJoinDone = false; sNetJoinGraceUntil = 0; }
void NetTest_SendJoinedNear(int buddy);   // Paso K4-28b: lives in NetTest.cpp
// Paso K5-2a: Client: we take a lift or a teleporter: do not go back to where the server still sees us
void NetWM_IJump(int milliseconds)
{
    if (NetTest_GetServerLevel() >= 0)
        sNetJoinGraceUntil = SDL_GetTicks() + milliseconds;
}
// Paso K4-28f: which Keens are hidden (player not in the game yet). Now outside the block, so others can ask.
static bool sNetHidden[8] = {false};
static int sNetStartX[8] = {0}, sNetStartY[8] = {0};   // Paso K4-73c: where each Keen starts in this map
bool NetJoin_IsHidden(int i) { return i >= 0 && i < 8 && sNetHidden[i]; }
static int sNetSpecFollow = -1;   // Paso K4-29f: spectator: whom we watch (-1 = we are not a spectator)
// Paso K4-75b: moving platforms with lag: we send "platform number + where he stands on it"
void NetTest_SetMyRide(int plat, int offX, int offY);                       // lives in NetTest.cpp
bool NetTest_GetClientRide(int slot, int& plat, int& offX, int& offY);      // lives in NetTest.cpp
void NetTest_SetRide(int slot, int plat, int offX, int offY);               // lives in NetTest.cpp
bool NetTest_GetRide(int slot, int& plat, int& offX, int& offY);            // lives in NetTest.cpp

// Paso K4-75b: which platform this Keen rides (its number, in the order of the map). False = none
template <class T>
static bool Ride_Find(const T &objects, galaxy::CPlayerBase *keen, int &plat, int &offX, int &offY)
{
    if (keen->pSupportedbyobject == nullptr || keen->m_jumpdownfromobject ||
        !keen->exists || keen->mDying || keen->mIsDead)
        return false;
    int n = 0;
    for (auto &o : objects)
    {
        auto *p = dynamic_cast<galaxy::CPlatform*>(o.get());
        if (p == nullptr)
            continue;
        if (p == keen->pSupportedbyobject)
        {
            plat = n;
            offX = keen->getXPosition() - p->getXPosition();
            offY = keen->getYPosition() - p->getYPosition();
            return n < 127;
        }
        n++;
    }
    return false;   // he rides something else (a Bounder...)
}

// Paso K4-75b: platform number "plat" of this map (nullptr = there is no such platform)
template <class T>
static galaxy::CPlatform *Ride_Get(const T &objects, int plat)
{
    for (auto &o : objects)
        if (auto *p = dynamic_cast<galaxy::CPlatform*>(o.get()))
            if (plat-- == 0)
                return p;
    return nullptr;
}

// Paso K4-75b: the copy of an online player stands on this platform: let the platform hold it,
// so the copy does not fall (and does not make the falling sound) again and again
static void Ride_Attach(galaxy::CPlatform *plat, galaxy::CPlayerBase *keen)
{
    if (plat != nullptr && keen->exists && !keen->mDying && keen->pSupportedbyobject == nullptr)
        plat->getTouchedBy(*keen);
}
static bool sNetSpecFree = false;            // Paso K4-29l: spectator: free camera on/off
bool NetSpec_IsWatching() { return sNetSpecFollow >= 0 || sNetSpecFree; }   // Paso CHA1: the last row of the screen is taken
static int sNetSpecFreeX = 0, sNetSpecFreeY = 0;  // Paso K4-29l: where the free camera looks
    
CMapPlayGalaxy::CMapPlayGalaxy(std::vector<CInventory> &inventoryVec) :
mInventoryVec(inventoryVec)
{}

bool CMapPlayGalaxy::init()
{
    mpMap.reset(new CMap());
    return true;
}


void CMapPlayGalaxy::refreshGameplayMap()
{
    const auto scroll = mpMap->getMainScrollCoords();
    gVideoDriver.updateScrollBuffer( scroll.x, scroll.y );
    gVideoDriver.setRefreshSignal(true);
}

void CMapPlayGalaxy::pumpEvent(const std::shared_ptr<CEvent> &evPtr)
{
    if( const auto ev = std::dynamic_pointer_cast<const EventSpawnObject>(evPtr) )
    {
        std::shared_ptr<CGalaxySpriteObject> obj( static_cast<CGalaxySpriteObject*>(
                            const_cast<CSpriteObject*>(ev->pObject) ) );
        mObjectPtr.push_back( move(obj) );
    }
    else if( const auto ev = std::dynamic_pointer_cast<const EventSpawnFoot>(evPtr) ) // Special Case where the Foot is created
    {                                                                                // Episode 4 Secret level
        // kill all the InchWorms in that case, so they can't do any spawning
        for( auto obj=mObjectPtr.rbegin() ; obj!=mObjectPtr.rend() ; obj++ )
        {
            galaxy::CInchWorm *inchworm = dynamic_cast<galaxy::CInchWorm*>(obj->get());
            if( inchworm != nullptr )
            {
                inchworm->exists = false;
            }
        }


        // Create the foot with Smoke Puff
        int posX = ev->x;
        int posY = ev->y-(6<<CSF);
        for( int x=-1 ; x<2 ; x++ )
        {
            for( int y=-1 ; y<2 ; y++ )
            {
                std::shared_ptr<CGalaxySpriteObject> smoke(new galaxy::CSmokePuff( mpMap, posX+(x<<CSF), posY+(y<<CSF), 0 ));
                mObjectPtr.push_back( smoke );
            }
        }

        std::shared_ptr<CGalaxySpriteObject> foot(new galaxy::CFoot( mpMap, ev->foeID, 0x2EF4, posX, posY));
        mObjectPtr.push_back( foot );
    }
    else if( const auto moveBut = std::dynamic_pointer_cast<const EventMoveAllPlayersBut>(evPtr) )
    {
        const auto excp = moveBut->mException;
        const auto target = moveBut->mTarget;

        for( auto obj = mObjectPtr.begin(); obj != mObjectPtr.end() ; obj++)
        {
            if(auto *player = dynamic_cast<galaxy::CPlayerBase*>(obj->get()) )
            {
                if(player->getPlayerIdx() != excp)
                {
                    player->moveToForce(target);
                    player->m_camera.setPosition(target);
                    player->setAction(0); // Reset what they are doing, so no collision fails and strange stuff would happen
                }
            }
        }
    }
    else if( std::dynamic_pointer_cast<const EventReloadMusic>(evPtr) )
    {
        reloadBgMusic();
        gMusicPlayer.play();
    }


    for( auto obj = mObjectPtr.begin(); obj != mObjectPtr.end() ; obj++)
    {
        auto &objRef = *(obj->get());
        objRef.pumpEvent(evPtr);
    }
}

CSpriteObject *CMapPlayGalaxy::getNextStandingStillPlayer()
{
    CSpriteObject *playerPtr = nullptr;

    for( auto obj = mObjectPtr.begin(); obj != mObjectPtr.end() ; obj++)
    {
        if( galaxy::CPlayerBase *player = dynamic_cast<galaxy::CPlayerBase*>(obj->get()) )
        {
            // Player must be alive
            if(!player->exists || player->mIsDead)
                continue;

            // player must be standing still and do nothing
            if(player->isOneOfActionNumbers(0, 7))  // Paso K4-17c: reading the book (6, 7) also counts as standing still
            {
                playerPtr = player;
                break;
            }
        }
    }
    return playerPtr;
}



// 1.0.1: is this place outside the map? (2 blocks of margin)
bool CMapPlayGalaxy::isOutsideMap(const int x, const int y) const
{
    const int margin = 2<<CSF;
    return x < -margin || y < -margin ||
           x > (int)(mpMap->m_width<<CSF) + margin || y > (int)(mpMap->m_height<<CSF) + margin;
}

// 1.0.1: Deathmatch: right after loading a level every Keen stands on the first start mark: put each one on his own.
// Before, this waited for the first moment of the game. If something moved a Keen before that (the server, while a
// message was open), all the starting points of the level were wrong, even outside the map.
void CMapPlayGalaxy::placeAtStartMarks()
{
    sDMSpawnLevel = mpMap->getLevel();
    sDMOffsetSet = false;
    for (int s = 0; s < 8; s++)
        sDMSpawnSet[s] = false;
    if (!DEATHMATCH || gK4SpawnCount < 1)
        return;

    for (auto &obj : mObjectPtr)
    {
        auto *player = dynamic_cast<galaxy::CPlayerBase*>(obj.get());
        if (player == nullptr)
            continue;
        const int i = player->getSpriteVariantIdx();
        if (i < 0 || i >= 8 || sDMSpawnSet[i])
            continue;
        // How far the real Keen is from the mark (the game puts him standing on the floor)
        sDMOffX = player->getXPosition() - (gK4SpawnTileX[0] << CSF);
        sDMOffY = player->getYPosition() - (gK4SpawnTileY[0] << CSF);
        sDMOffsetSet = true;
        const int p = i % gK4SpawnCount;   // player 1 -> mark 1, player 2 -> mark 2...
        sDMSpawn[i] = GsVec2D<int>((gK4SpawnTileX[p] << CSF) + sDMOffX, (gK4SpawnTileY[p] << CSF) + sDMOffY);
        sDMSpawnSet[i] = true;
        if (p != 0)
        {
            player->moveToForce(sDMSpawn[i]);
            player->m_camera.setPosition(sDMSpawn[i]);
            player->xDirection = gK4SpawnDir[p];
        }
        NetDM_StartShield(i);
    }
}

void CMapPlayGalaxy::revivePlayerAt(const int playerIdx, const GsVec2D<int> pos)
{
    galaxy::CPlayerBase *player = nullptr;

    for( auto obj = mObjectPtr.begin(); obj != mObjectPtr.end() ; obj++)
    {
        // If the Player is not only dying, but also lost it's existence, meaning he got out of the screen
        // show the death-message or go gameover.
        player = dynamic_cast<galaxy::CPlayerBase*>(obj->get());
        if( player )
        {
            if(player->getSpriteVariantIdx() == playerIdx)
            {
                break;
            }
        }
    }

    if(player)
    {
        player->moveToForce(pos);
        player->m_camera.setPosition(pos);  // Paso K4-17d: the camera comes along, not left where he died
        player->mIsDead = false;
        const int oldDir = player->xDirection;   // Paso K4-48d1b: keep facing the same way
        player->resetMainVars();
        player->xDirection = (oldDir < 0) ? -1 : 1;   // never 0 (a shot with direction 0 stays still)
        if (playerIdx >= 0 && playerIdx < 8 && sDMNextDir[playerIdx] != 0)   // Paso K4-48e4
        {
            player->xDirection = sDMNextDir[playerIdx];
            sDMNextDir[playerIdx] = 0;
        }
        player->setAction(0);
        player->m_camera.allowLead(playerIdx);
        // Paso K4-49j: Deathmatch: the host's Keen is back -> the host's camera follows him again
        // Paso HUD5: not on one shared screen: there the camera key decides
        if (DEATHMATCH && NetTest_IsOnline() && playerIdx == 0 && NetTest_GetServerLevel() != mpMap->getLevel())
            CCamera::resetCamLead();
        player->blockedd = 1;
        NetDM_StartShield(playerIdx);   // Paso K4-48d2
        if (playerIdx >= 0 && playerIdx < 8)
        {
            sDMGoneSince[playerIdx] = 0;   // Paso K4-49c: alive again, the clock stops
            sNoFollowUntil[playerIdx] = SDL_GetTicks() + 3000;   // Paso K4-59c2
            NetTest_ForgetClientPosition(playerIdx);   // 1.0.1: what his PC said before dying is old news
        }
    }
}


void CMapPlayGalaxy::stopMusic()
{
    gMusicPlayer.stop();
    mCurMusicTrack = "-1";
}

void CMapPlayGalaxy::playMusic(const int track)
{
    gMusicPlayer.setIMFLoadTrackCallback(imfMusicTrackloader);
    gMusicPlayer.stop();
    if( gMusicPlayer.loadTrack(track) )
    {
        mCurMusicTrack = gMusicPlayer.getCurTrack();
        gMusicPlayer.play();
    }
    else
    {
        gLogging.textOut("Warning: The music cannot be played. Check that all the files have been correctly copied!");
    }
}


void CMapPlayGalaxy::reloadBgMusic()
{
    try{
        gMusicPlayer.setIMFLoadTrackCallback(imfMusicTrackloader);
        gMusicPlayer.load(mCurMusicTrack);
    }
    catch(...) {
        throw "reloadBgMusic: unknown exception.";
    }
}

// Paso K4-68a: Client: our own laser shots fly here right away, without waiting for the server
static Uint32 sMyShotSeen = 0;                       // last time one of our shots was on the map
struct MyImpact { int x, y; Uint32 time; };
static std::vector<MyImpact> sMyImpacts;             // where our shots hit something a moment ago
static bool NearMyImpact(int x, int y)
{
    for (const auto &hit : sMyImpacts)
        if (std::abs(hit.x - x) < 1536 && std::abs(hit.y - y) < 1536)   // 3 tiles
            return true;
    return false;
}
// Paso K4-68b: Client: our own bombs too
static Uint32 sMyBombSeen = 0;                       // last time one of our bombs was on the map
static std::vector<MyImpact> sMyBlasts;              // where our bombs exploded a moment ago
static bool NearMyBlast(int x, int y)
{
    for (const auto &hit : sMyBlasts)
        if (std::abs(hit.x - x) < 1536 && std::abs(hit.y - y) < 1536)   // 3 tiles
            return true;
    return false;
}

// Paso K5-5: the sounds of monsters, turrets and shots exist only on the server: it tells the clients about them
bool NetTest_IsMyKeen(int slot);   // Paso SND1: lives in NetTest.cpp
static int sSoundLevel = -1;   // the level we are playing

// Paso ITM2: the sounds of taking an item
static bool IsItemSound(const int snd)
{
    return snd == int(GameSound::GET_BONUS) || snd == int(GameSound::GET_AMMO) || snd == int(GameSound::GET_DROP) ||
           snd == int(GameSound::GET_GEM)   || snd == int(GameSound::GET_CARD) || snd == int(GameSound::EXTRA_LIFE);
}

static bool OnSpriteSound(CSpriteObject &obj, int snd)
{
    if (dynamic_cast<CGalaxySpriteObject*>(&obj) == nullptr)
        return true;   // another game (Keen 1, 2 or 3)

    // Paso SND1: online, only our own Keen makes the falling sound
    if (snd == int(GameSound::KEEN_FALL) && dynamic_cast<galaxy::CPlayerBase*>(&obj) != nullptr)
        return NetTest_IsMyKeen(dynamic_cast<galaxy::CPlayerBase*>(&obj)->getPlayerIdx());

    // Paso ITM2: online, the items that the others take are heard only on the screen where it happens, like in NetKeen
    if (IsItemSound(snd) && NetTest_IsOnline())
    {
        auto *keen = dynamic_cast<galaxy::CPlayerBase*>(&obj);
        if (keen != nullptr && NetTest_GetServerLevel() < 0)   // the powerups are sent by CSpriteItem.cpp
            NetTest_SendWorldSound(sSoundLevel, snd, keen->getPlayerIdx(), int(obj.getXPosition()), int(obj.getYPosition()));
        return obj.isOnOwnScreen();
    }

    // The clients already make these sounds by themselves
    const bool clientsKnow = obj.cansupportplayer ||
                             dynamic_cast<galaxy::CPlayerBase*>(&obj) != nullptr ||
                             dynamic_cast<galaxy::CPlatform*>(&obj) != nullptr ||
                             dynamic_cast<galaxy::CFlag*>(&obj) != nullptr ||
                             dynamic_cast<galaxy::CSpriteItem*>(&obj) != nullptr;
    if (!clientsKnow && NetTest_GetServerStartResult() == 1 && NetTest_GetServerLevel() < 0)
    {
        int owner = -1;
        if (auto *bomb = dynamic_cast<galaxy::CBomb*>(&obj))
            owner = bomb->getThrower();
        else if (dynamic_cast<galaxy::CBullet*>(&obj) != nullptr)
            owner = int(obj.getSpriteVariantIdx());
        NetTest_SendWorldSound(sSoundLevel, snd, owner, int(obj.getXPosition()), int(obj.getYPosition()));
    }

    // Turrets of NetKeen: only the ones near our screen, and those that shoot together sound once
    auto *gun = dynamic_cast<galaxy::AutoShot*>(&obj);
    if (gun != nullptr && gun->isLaser() && snd == int(GameSound::ROBORED_SHOOT))
    {
        static Uint32 lastLaser = 0;
        const Uint32 now = SDL_GetTicks();
        if (!gun->calcVisibility() || now - lastLaser < 100)
            return false;
        lastLaser = now;
    }
    return true;
}

// Paso K5-5: Client: play the sounds that the server told us about, if they happen near our screen
static void PlayServerSounds(CMap &map)
{
    static std::map<int, Uint32> lastTime;   // when each sound was played
    const int farMargin = gBehaviorEngine.getPhysicsSettings().misc.visibility << CSF;
    const auto scroll = map.getMainScrollCoords();
    const SDL_Rect gameres = gVideoDriver.getGameResolution().SDLRect();

    int snd, owner, x, y;
    while (NetTest_NextWorldSound(map.getLevel(), snd, owner, x, y))
    {
        if (snd < 0 || snd >= int(GameSound::NUM_SOUNDS))
            continue;   // Safety

        // My own shots and bombs already sound here, except when they hit something that only the server saw
        if (owner >= 0 && owner == NetTest_GetMySlot())
        {
            const bool newHit = (snd == int(GameSound::SHOT_HIT) && !NearMyImpact(x, y)) ||
                                (snd == int(GameSound::MINE_EXPLOSION) && !NearMyBlast(x, y));
            if (!newHit)
                continue;
        }

        // Paso ITM2: an item (one tile big) must be inside our screen, without the extra margin
        const int margin = IsItemSound(snd) ? 0 : farMargin;
        const int size = IsItemSound(snd) ? (1 << CSF) : 0;

        const int left = (int(scroll.x) << STC) - margin - size;
        const int top  = (int(scroll.y) << STC) - margin - size;
        const int right  = (int(scroll.x + gameres.w) << STC) + margin;
        const int bottom = (int(scroll.y + gameres.h) << STC) + margin;
        if (x < left || x > right || y < top || y > bottom)
            continue;   // too far

        const Uint32 now = SDL_GetTicks();
        if (lastTime.count(snd) && now - lastTime[snd] < 60)
            continue;   // several at the same time sound once
        lastTime[snd] = now;
        gAudio.playStereofromCoord(snd, SoundPlayMode::PLAY_NOW, (x >> STC) - int(scroll.x));
    }
}

// Paso K4-71b: spectators: the Keen we watch crossed a door or came back to life far away: take the view there
// (the normal camera only slides, and the walls of each room stop it)
static void SpecFollowJump(galaxy::CPlayerBase *lead)
{
    static int lastWho = -1, lastX = 0, lastY = 0;
    const int who = lead->getPlayerIdx();
    const int x = lead->getXPosition();
    const int y = lead->getYPosition();
    const bool jumped = (who == lastWho) && (std::abs(x - lastX) > 1024 || std::abs(y - lastY) > 1024);   // 2 tiles in one frame
    lastWho = who;
    lastX = x;
    lastY = y;
    if (jumped && !sNetSpecFree)
        lead->m_camera.setPosition(lead->getPosition());
}

void CMapPlayGalaxy::ponderBase(const float deltaT)
{
    bool oneInvOpen = false;

    auto &mplayer = gMusicPlayer;
    const auto curTrack = mplayer.getCurTrack();

    if(mCurMusicTrack != curTrack){
        reloadBgMusic();
    }

    // Check if the engine need to be paused
    // Paso OFF1: without network nobody is a spectator
    if (!NetTest_IsOnline())
    {
        sNetSpecFollow = -1;
        sNetSpecFree = false;
    }

    // Paso STA1: online the game never stops for the others, so our Keen goes on behind the status screen too
    if (!NetTest_IsOnline())
    {
        for( auto &inv : mInventoryVec) {
            oneInvOpen |= inv.showStatus();
        }
    }

    // Animate the tiles of the map
    mpMap->m_animation_enabled = !oneInvOpen;

    if(mMsgBoxOpen) {
        mpMap->m_animation_enabled = true;
    }

    mpMap->animateAllTiles();
    
    // Paso K4-13b: Client in the server's level: enemies, shots and items are copies from the server
    const bool netClient = (NetTest_GetServerLevel() == mpMap->getLevel());
    
    // Paso K5-5: sounds of the level
    sSoundLevel = mpMap->getLevel();
    gSpriteSoundHook = OnSpriteSound;
    if (netClient)
        PlayServerSounds(*mpMap);

    // Paso K4-15: where every Keen is, so enemies near ANY Keen stay awake (not only near our screen)
    int keenX[8], keenY[8], keenCount = 0;
    for (auto &o : mObjectPtr)
        if (auto *p = dynamic_cast<galaxy::CPlayerBase*>(o.get()))
            if (keenCount < 8)  // Paso K4-19: dead Keens also keep their area awake
            {
                keenX[keenCount] = p->getXPosition();
                keenY[keenCount] = p->getYPosition();
                keenCount++;
            }

    // Paso K4-75f: Client: the platforms that fall when somebody steps on them, and where to put them this frame
    std::vector<std::pair<galaxy::CPlatform*, GsVec2D<int>>> dropSpots;
    std::vector<std::pair<galaxy::CVarPlatform*, int>> varDirs;   // Paso K4-77b: where they are going

    // Paso K4-27b: Client: push our platforms towards the server's ones (whoever rides them travels along)
    if (netClient)
    {
        const int count = NetTest_GetEnemyCount(mpMap->getLevel());
        int k = 0;
        for (auto &o : mObjectPtr)
        {
            auto *plat = dynamic_cast<galaxy::CPlatform*>(o.get());
            if (!plat)
                continue;
            int x = 0, y = 0, sprite = 0, flags = 0;
            bool found = false;
            while (k < count && !found)
            {
                NetTest_GetEnemy(k++, x, y, sprite, flags);
                found = (flags & 2) != 0;   // the next platform from the server
            }
            if (!found)
                break;
            const int dx = x - plat->getXPosition();
            const int dy = y - plat->getYPosition();
            bool carrying = false;   // Paso K4-27c: is our Keen riding it? Then don't push it
            CSpriteObject *myRider = nullptr;   // Paso K4-75b
            for (auto &q : mObjectPtr)
                if (q->pSupportedbyobject == plat)
                {
                    // Paso K4-75b: only OUR Keen counts (the copies of the others are placed on it later)
                    auto *rider = dynamic_cast<galaxy::CPlayerBase*>(q.get());
                    if (rider == nullptr || rider->getPlayerIdx() == NetTest_GetMySlot())
                    {
                        carrying = true;
                        myRider = q.get();
                    }
                }
            if (dx > 4096 || dx < -4096 || dy > 4096 || dy < -4096)
            {
                plat->moveToForce(GsVec2D<int>(x, y));   // very far (just arrived): jump there once
                if (myRider != nullptr)   // Paso K4-75b: our Keen jumps with it, or he would be left in the air
                    myRider->moveToForce(GsVec2D<int>(myRider->getXPosition() + dx, myRider->getYPosition() + dy));
            }
            else if (!carrying && (dynamic_cast<galaxy::CPlatformDrop*>(plat) != nullptr ||
                                   dynamic_cast<galaxy::CVarPlatform*>(plat) != nullptr))   // Paso K4-77b
            {
                // Paso K4-75f: a platform that falls goes back up by itself, and that fought against our pushes
                // (it trembled). While our Keen is not on it, it just follows the server's one.
                auto closer = [](int gap) { return (gap >= -32 && gap <= 32) ? gap : gap / 2; };
                dropSpots.push_back({plat, GsVec2D<int>(plat->getXPosition() + closer(dx),
                                                        plat->getYPosition() + closer(dy))});
            }
            else if (!carrying)
            {
                const int step = 16;  // small push per frame, so a Keen on it is carried smoothly
                plat->netNudge(std::max(-step, std::min(step, dx)), std::max(-step, std::min(step, dy)));
            }
            // Paso K4-27e: copy the server's direction only when it CHANGES there,
            // so our own turn at the end of the track is never undone by an older message
            static int lastDir[128];
            static int lastDirLevel = -1;
            // Paso K4-77b: the ones that follow arrows: same way as the server's, unless our Keen rides it
            if (auto *var = dynamic_cast<galaxy::CVarPlatform*>(plat))
            {
                if (!carrying || dx > 4096 || dx < -4096 || dy > 4096 || dy < -4096)   // or it has just jumped there
                    varDirs.push_back({var, sprite});
                continue;
            }
            if (lastDirLevel != mpMap->getLevel())
            {
                lastDirLevel = mpMap->getLevel();   // new level: forget the old directions
                for (int n = 0; n < 128; n++)
                    lastDir[n] = -1;
            }
            const int entry = k - 1;   // where this platform is in the server's list
            if (entry >= 0 && entry < 128 && lastDir[entry] != sprite)
            {
                lastDir[entry] = sprite;
                plat->xDirection = (sprite & 3) - 1;
                plat->yDirection = ((sprite >> 2) & 3) - 1;
            }
        }
    }

    // Paso K4-27c: copies of other online players never ride our platforms (their own PC decides where they are)
    const int myNetIdx = netClient ? NetTest_GetMySlot() : FirstRemoteKeen() - 1;   // Paso K4-69b: dedicated: -1 = nobody
    auto isNetCopy = [myNetIdx](CSpriteObject *o) -> bool
    {
        auto *p = dynamic_cast<galaxy::CPlayerBase*>(o);
        if (p == nullptr)
            return false;
        const int idx = p->getPlayerIdx();
        return idx != myNetIdx && NetTest_GetPlayerPing(idx) >= 0;   // another player who is online
    };
    // Paso K4-68a: Client: is this object one of my own laser shots? (K4-68b: or bombs)
    auto isMyShot = [netClient, myNetIdx](CSpriteObject *o) -> bool
    {
        if (auto *bomb = dynamic_cast<galaxy::CBomb*>(o))   // Paso K4-68b
            return netClient && bomb->getThrower() == myNetIdx;
        return netClient && dynamic_cast<galaxy::CBullet*>(o) != nullptr &&
               int(o->getSpriteVariantIdx()) == myNetIdx;
    };
    if (netClient)
    {
        const Uint32 now = SDL_GetTicks();
        sMyImpacts.erase(std::remove_if(sMyImpacts.begin(), sMyImpacts.end(),
                         [now](const MyImpact &hit) { return now - hit.time > 1500; }), sMyImpacts.end());
        sMyBlasts.erase(std::remove_if(sMyBlasts.begin(), sMyBlasts.end(),
                        [now](const MyImpact &hit) { return now - hit.time > 1500; }), sMyBlasts.end());
        for (auto &o : mObjectPtr)
        {
            if (!o->exists || !isMyShot(o.get()))
                continue;
            if (auto *bomb = dynamic_cast<galaxy::CBomb*>(o.get()))   // Paso K4-68b
            {
                sMyBombSeen = now;
                if (bomb->isExploding())
                    sMyBlasts.push_back({ int(o->getXPosition()), int(o->getYPosition()), now });
                continue;
            }
            sMyShotSeen = now;
            if (o->mIsDead)
                sMyImpacts.push_back({ int(o->getXPosition()), int(o->getYPosition()), now });
        }

        // The server says one of my shots hit something that mine did not see (a monster): stop mine too
        static std::vector<MyImpact> done;   // hits we already took care of
        done.erase(std::remove_if(done.begin(), done.end(),
                   [now](const MyImpact &hit) { return now - hit.time > 1000; }), done.end());
        const int count = NetTest_GetEnemyCount(mpMap->getLevel());
        for (int k = 0; k < count; k++)
        {
            int x, y, sprite, flags;
            NetTest_GetEnemy(k, x, y, sprite, flags);
            if ((flags & 2) || (flags & 96) != 96 || ((flags >> 2) & 7) != myNetIdx || NearMyImpact(x, y))
                continue;
            bool known = false;
            for (const auto &hit : done)
                known |= (hit.x == x && hit.y == y);
            if (known)
                continue;
            done.push_back({ x, y, now });
            CSpriteObject *passed = nullptr;   // my shot that flew farthest beyond that point
            int farthest = 0;
            for (auto &o : mObjectPtr)
            {
                if (!o->exists || o->mIsDead || !isMyShot(o.get()) || dynamic_cast<galaxy::CBomb*>(o.get()))
                    continue;
                const int dx = int(o->getXPosition()) - x;
                const int dy = int(o->getYPosition()) - y;
                const int along = (o->xDirection != 0) ? dx * o->xDirection : dy * o->yDirection;
                const int aside = std::abs(o->xDirection != 0 ? dy : dx);
                if (along > farthest && aside < 512 + along / 2)
                {
                    farthest = along;
                    passed = o.get();
                }
            }
            if (passed != nullptr)
                passed->exists = false;
        }

        // Paso K4-68b: the server says my bomb exploded, but mine is still flying here
        // (it hit a monster, or a Keen who is not there in my window): remove mine, the server's explosion is drawn
        static std::vector<MyImpact> doneBlasts;   // explosions we already took care of
        doneBlasts.erase(std::remove_if(doneBlasts.begin(), doneBlasts.end(),
                         [now](const MyImpact &hit) { return now - hit.time > 1500; }), doneBlasts.end());
        for (int k = 0; k < count; k++)
        {
            int x, y, sprite, flags;
            NetTest_GetEnemy(k, x, y, sprite, flags);
            if ((flags & 2) || (flags & 192) != 192 || ((flags >> 2) & 7) != myNetIdx)
                continue;
            bool known = false;
            for (const auto &hit : doneBlasts)
                known |= (std::abs(hit.x - x) < 1536 && std::abs(hit.y - y) < 1536);
            if (known)
                continue;
            doneBlasts.push_back({ x, y, now });
            if (!sMyBlasts.empty())
                continue;   // mine already exploded
            for (auto &o : mObjectPtr)
                if (o->exists && isMyShot(o.get()) && dynamic_cast<galaxy::CBomb*>(o.get()))
                {
                    o->exists = false;   // the oldest one
                    break;
                }
        }
    }

    if(!oneInvOpen && !mMsgBoxOpen)
    {
        for( auto obj = mObjectPtr.begin(); obj != mObjectPtr.end() ; obj++)
        {
            auto &objRef = *(obj->get());
            
            // Paso K4-13b: Client: freeze and hide our own enemies (the server's copy is drawn instead)
            if (netClient && !objRef.cansupportplayer && !isMyShot(obj->get()) &&   // Paso K4-68a
                dynamic_cast<galaxy::CPlayerBase*>(obj->get()) == nullptr &&
                dynamic_cast<galaxy::CFlag*>(obj->get()) == nullptr &&  // Paso K4-23a: flags must fly and unlock the map
                dynamic_cast<galaxy::CPlatform*>(obj->get()) == nullptr)  // Paso K4-27d: our platforms keep working
            {
                objRef.dontdraw = true;
                continue;
            }
            bool visibility = false;

            if( objRef.exists )
            {
                visibility = objRef.calcVisibility();
            // Paso K4-15: also awake if it is near any Keen (other players may be far from our screen)
                for (int k = 0; k < keenCount && !visibility; k++)
                {
                    const int dx = objRef.getXPosition() - keenX[k];
                    const int dy = objRef.getYPosition() - keenY[k];
                    visibility = (dx > -7168 && dx < 7168 && dy > -5120 && dy < 5120);  // 14 x 10 tiles
                }
                // Paso K4-30c: Server: also awake if a spectator's free camera looks near it
                for (int s = 0; s < 16 && !visibility; s++)
                {
                    int camX = 0, camY = 0;
                    if (!NetTest_GetSpectatorCamera(s, camX, camY))
                        continue;   // nobody there, or it stopped sending
                    const int dx = objRef.getXPosition() - camX;
                    const int dy = objRef.getYPosition() - camY;
                    visibility = (dx > -7168 && dx < 7168 && dy > -5120 && dy < 5120);  // same 14 x 10 tiles
                }

                if( visibility )
                {
                    // Process the AI of the object as it's given
                    // Paso K4-38c: while the host's menu is open, the host's own Keen waits (the menu uses the same keys)
                    auto *hostKeen = dynamic_cast<galaxy::CPlayerBase*>(&objRef);
                    const bool hostWaits = gMenuController.active() && NetTest_GetServerStartResult() == 1 &&
                                           hostKeen != nullptr && hostKeen->getPlayerIdx() == 0;
                    if (!hostWaits)
                        objRef.process();

                    // Check collision between objects using NlogN order
                    auto theOther = obj; theOther++;
                    for( ; theOther != mObjectPtr.end() ; theOther++)
                    {
                        auto &theOtherRef = *(theOther->get());
                        if( !theOtherRef.exists )
                            continue;

                    // Paso K4-13b: Client: frozen enemies touch nobody
                        if (netClient && !theOtherRef.cansupportplayer && !isMyShot(theOther->get()) &&   // Paso K4-68a
                            dynamic_cast<galaxy::CPlayerBase*>(theOther->get()) == nullptr &&
                            dynamic_cast<galaxy::CPlatform*>(theOther->get()) == nullptr)  // Paso K4-27d
                            continue;

                    // Paso K4-68a: Client: my shot flies through Keens who are dead or not playing yet
                        {
                            auto *keen = isMyShot(obj->get()) ? dynamic_cast<galaxy::CPlayerBase*>(theOther->get())
                                       : isMyShot(theOther->get()) ? dynamic_cast<galaxy::CPlayerBase*>(obj->get())
                                       : nullptr;
                            if (keen != nullptr && (NetTest_GetPlayerFlags(keen->getPlayerIdx()) & 3))
                                continue;
                        }

                    // Paso K4-27c: a platform never grabs the copy of another online player
                        if ((dynamic_cast<galaxy::CPlatform*>(obj->get()) && isNetCopy(theOther->get())) ||
                            (dynamic_cast<galaxy::CPlatform*>(theOther->get()) && isNetCopy(obj->get())))
                            continue;

                        objRef.isNearby(theOtherRef);
                        theOtherRef.isNearby(objRef);

                        if( objRef.hitdetect(theOtherRef) )
                        {
                            objRef.getTouchedBy(theOtherRef);
                            theOtherRef.getTouchedBy(objRef);
                        }
                    }
                }
            }

            // If the Player is not only dying, but also lost it's existence, meaning he got out of the screen
            // show the death-message or go gameover.
            if( galaxy::CPlayerBase *player = dynamic_cast<galaxy::CPlayerBase*>(obj->get()) )
            {
                if(player->exists)
                {
                    // Paso K4-48d: remember where each Keen appeared in this level
                    if (sDMSpawnLevel != mpMap->getLevel())
                    {
                        sDMSpawnLevel = mpMap->getLevel();
                        for (int s = 0; s < 8; s++) sDMSpawnSet[s] = false;
                    }
                    const int spIdx = player->getSpriteVariantIdx();
                    // (normally placeAtStartMarks() already did all this when the level was loaded)
                    if (spIdx >= 0 && spIdx < 8 && !sDMSpawnSet[spIdx] && !player->mDying)
                    {
                        sDMSpawn[spIdx] = player->getPosition();
                        // Paso K4-48e2: Deathmatch with extra marks: each player starts at its own mark
                        if (DEATHMATCH && gK4SpawnCount > 1)
                        {
                            // How far the real Keen is from mark 1 (the game puts him standing on the floor)
                            const int offX = sDMSpawn[spIdx].x - (gK4SpawnTileX[0] << CSF);
                            const int offY = sDMSpawn[spIdx].y - (gK4SpawnTileY[0] << CSF);
                            sDMOffX = offX;   // Paso K4-48e3: remember it for the respawns
                            sDMOffY = offY;
                            sDMOffsetSet = true;
                            const int p = spIdx % gK4SpawnCount;   // player 1 -> mark 1, player 2 -> mark 2...
                            const GsVec2D<int> spot((gK4SpawnTileX[p] << CSF) + offX,
                                                    (gK4SpawnTileY[p] << CSF) + offY);
                            sDMSpawn[spIdx] = spot;
                            if (p != 0)
                            {
                                player->moveToForce(spot);
                                player->m_camera.setPosition(spot);
                                player->xDirection = gK4SpawnDir[p];
                            }
                        }
                        sDMSpawnSet[spIdx] = true;
                         NetDM_StartShield(spIdx);   // Paso K4-48h2: first time in this level: shield
                    }
                    
                    // Paso K4-48d2: blink while the shield is on
                    if (spIdx >= 0 && spIdx < 8)
                    {
                        if (NetDM_IsShielded(spIdx) && !netClient)   // Paso K4-49h: a client blinks only when the server says so
                        {
                            player->dontdraw = ((SDL_GetTicks() / 100) % 2) == 0;
                            sDMBlinking[spIdx] = true;
                        }
                        else if (sDMBlinking[spIdx])
                        {
                            player->dontdraw = false;   // shield over: visible again
                            sDMBlinking[spIdx] = false;
                        }
                    }

                    // Special cases, when Keen is god, but still has to die,
                    // kill him anyways.
                    if( player->touchedBottomOfMap() )
                    {
                        player->kill(true);
                    }

                    // 1.0.1: a dying Keen must leave the screen to be really dead. If he can't (he bounces on
                    // the floor of the map...), it ends by itself: before, he could never come back to life
                    if (spIdx >= 0 && spIdx < 8)
                    {
                        static Uint32 dyingSince[8] = {0};
                        if (!player->mDying)
                            dyingSince[spIdx] = 0;
                        else if (dyingSince[spIdx] == 0)
                            dyingSince[spIdx] = SDL_GetTicks();
                        else if (SDL_GetTicks() - dyingSince[spIdx] > (DEATHMATCH ? 2500u : 6000u))
                        {
                            dyingSince[spIdx] = 0;
                            player->mIsDead = true;
                            player->honorPriority = true;
                        }
                    }

                    // Is he really dead?
                    if( player->mIsDead || (!visibility && player->mDying) )
                    {
                        player->processDead();
                    }
                }
                else
                {
                    const auto curPlayerIdx = player->getSpriteVariantIdx();
                    if(!(DEATHMATCH && mInventoryVec[curPlayerIdx].Item.m_lifes < 0) &&   // Paso HUD5: out of lives: he waits for the next round
                       gInput.getPressedCommand(curPlayerIdx, IC_CAMLEAD))
                    {
                        gEventManager.add(new RevivePlayer(curPlayerIdx));
                    }
                    // Paso K4-17a: Server: a dead online player revives by holding jump (max 1 try per second)
                    else if (!netClient &&
                             (curPlayerIdx >= FirstRemoteKeen() ? NetTest_IsSlotActive(curPlayerIdx)          // Paso K4-17g: only real online players
                                                : (NetTest_GetServerStartResult() == 1 ||   // Paso K4-36a: and the host itself when online
                                                   (DEATHMATCH && !NetTest_IsOnline()))) &&   // Paso HUD5: and player 1 in a local Deathmatch
                             (gInput.getHoldedCommand(curPlayerIdx, IC_JUMP) ||
                              NetDM_AutoRespawnDue(curPlayerIdx)) &&   // Paso K4-49c: or 3 seconds passed
                             !(DEATHMATCH && mInventoryVec[curPlayerIdx].Item.m_lifes < 0))   // Paso K4-52b: out of lives: no more tries
                    {
                        static Uint32 lastReviveTry[8] = {0};   // 1.0.1: one clock per player
                        if (curPlayerIdx < 8 && SDL_GetTicks() - lastReviveTry[curPlayerIdx] > 1000)
                        {
                            lastReviveTry[curPlayerIdx] = SDL_GetTicks();
                            gEventManager.add(new RevivePlayer(curPlayerIdx));
                        }
                    }
                }
            }

            objRef.processEvents();
        }
        
    }

    // Paso K4-60c3: bomb explosions (server or local game only): hurt every Keen close to them
    if (DEATHMATCH && NetTest_GetServerLevel() < 0)
    {
        for (const auto &hit : galaxy::gBombHits)
        {
            for (auto &obj : mObjectPtr)
            {
                auto *player = dynamic_cast<galaxy::CPlayerBase*>(obj.get());
                if (player == nullptr)   // Paso K4-60c4: monsters
                {
                    if (std::abs(obj->getXMidPos() - hit.x) <= DM_BOMB_RANGE &&
                        std::abs(obj->getYMidPos() - hit.y) <= DM_BOMB_RANGE)
                        galaxy::Bomb_HitMonster(*obj, mpMap);
                    continue;
                }
                if (!player->exists || player->mDying || player->mIsDead)
                    continue;
                const int i = player->getPlayerIdx();
                if (i < 0 || i >= 8 || NetJoin_IsHidden(i) || NetDM_IsShielded(i))
                    continue;   // not playing, or protected
                const bool self = (i == hit.owner);
                if (!self && gTeams && NetTest_GetPlayerTeam(i) == NetTest_GetPlayerTeam(hit.owner))
                    continue;   // TEAMS: no friendly fire
                const int dx = std::abs(player->getXMidPos() - hit.x);
                const int dy = std::abs(player->getYMidPos() - hit.y);
                if (dx > DM_BOMB_RANGE || dy > DM_BOMB_RANGE)
                    continue;   // too far
                gHudHealth[i] -= NetDM_DamageOf(hit.owner, self ? DM_BOMB_DAMAGE / 2 : DM_BOMB_DAMAGE);   // Paso K4-64a; half damage to yourself, like Keen 1
                if (gHudHealth[i] > 0)
                    continue;
                player->kill(false);
                if (!player->mDying)
                    gHudHealth[i] = 1;   // could not die now (entering a door)
                else if (!self && hit.owner >= 0 && hit.owner < 8)
                {
                    gFrags[hit.owner]++;
                    NetTest_SetKiller(i, hit.owner);   // for the obituary
                }
            }
        }
    }
    galaxy::gBombHits.clear();

    // Paso K6-1: world map of Keen 6
    if (gBehaviorEngine.getEpisode() == 6 && mpMap->getLevel() == 0)
    {
        if (netClient)
        {
            // The things of the map are frozen on a client, so our own Keen looks here if he touches them
            const int me = NetTest_GetMySlot();
            galaxy::CPlayerBase *mine = nullptr;
            for (auto &o : mObjectPtr)
                if (auto *p = dynamic_cast<galaxy::CPlayerBase*>(o.get()))
                    if (p->getPlayerIdx() == me)
                        mine = p;
            if (mine != nullptr && mine->exists && me >= 0 && me < 8 && !gWMCarried[me] && !oneInvOpen && !mMsgBoxOpen)
                for (auto &o : mObjectPtr)
                    if ((dynamic_cast<galaxy::CGrabbiter*>(o.get()) || dynamic_cast<galaxy::CRocket*>(o.get())) &&
                        o->exists && mine->hitdetect(*o))
                        o->getTouchedBy(*mine);
        }
        else
        {
            // The rocket takes everybody with it, so nobody is left behind
            static bool wasFlying = false;
            galaxy::CRocket *rocket = nullptr;
            galaxy::CPlayerBase *rider = nullptr;
            for (auto &o : mObjectPtr)
            {
                if (auto *r = dynamic_cast<galaxy::CRocket*>(o.get()))
                    rocket = r;
                if (auto *p = dynamic_cast<galaxy::CPlayerBase*>(o.get()))
                    if (p->getPlayerIdx() == sRocketRider)
                        rider = p;
            }
            const bool flying = rocket != nullptr && rider != nullptr && gWMCarried[rider->getPlayerIdx()] == 1;
            if (flying || wasFlying)
                for (auto &o : mObjectPtr)
                {
                    auto *p = dynamic_cast<galaxy::CPlayerBase*>(o.get());
                    if (p == nullptr || p == rider || !p->exists)
                        continue;
                    const int i = p->getPlayerIdx();
                    if (i < 0 || i >= 8 || gWMCarried[i] == 2)   // he hangs from the satellite
                        continue;
                    if (flying)
                    {
                        gWMCarried[i] = 1;
                        p->solid = false;
                        p->dontdraw = true;
                        p->moveToForce(rocket->getPosition());
                    }
                    else if (gWMCarried[i] == 1 && rider != nullptr)
                    {
                        p->solid = true;                      // we arrived
                        p->dontdraw = false;
                        p->moveToForce(rider->getPosition());
                        p->m_camera.setPosition(rider->getPosition());
                        NetWM_SetCarried(i, 0);
                    }
                }
            wasFlying = flying;
        }
    }

    // Paso K4-75f: Client: our falling platforms go where the server's ones are, whatever they did by themselves
    for (auto &spot : dropSpots)
    {
        bool mine = false;   // our Keen has just landed on it: from now on it moves by itself
        for (auto &q : mObjectPtr)
            if (q->pSupportedbyobject == spot.first && !isNetCopy(q.get()))
                mine = true;
        if (!mine)
            spot.first->moveToForce(spot.second);
    }
    // Paso K4-77b: Client: and the ones that follow arrows learn which way the server's ones go
    for (auto &dir : varDirs)
        dir.first->netAim((dir.second & 3) - 1, ((dir.second >> 2) & 3) - 1);

    // Paso K4-12b: Server: each client decides where its own Keen is (like Keen 1, pasos 158 + 166).
    // Ignored while it is dying, or if it is more than 8 tiles away (old level, revive, cheats).
    for (auto &obj : mObjectPtr)
    {
        auto *player = dynamic_cast<galaxy::CPlayerBase*>(obj.get());
        if (player == nullptr)
            continue;
        const int i = player->getPlayerIdx();
        if (i < FirstRemoteKeen() || i >= 8)   // Paso K4-69b
            continue;

        static int sTgtX[8], sTgtY[8], sVelX[8], sVelY[8], sDrawX[8], sDrawY[8];
        static int sWait[8] = {0};
        static bool sOk[8] = {false};
        static int sFarFrames[8] = {0};   // Paso K4-28a: how long the client has been far away

        int cx, cy, cs, cd;
        if (!NetTest_GetClientPosition(i, cx, cy, cs, cd) || !player->exists || player->mDying || player->mIsDead)  // Paso K4-16
        {
            sOk[i] = false;   // no position from this player, or dying: the server decides
            if (NetJoin_IsHidden(i))
                sDMArrived[i] = false;   // Paso K4-54d: he left the game: he must arrive again
            if (NetTest_IsOnline() && !sDMArrived[i] && !NetTest_GetClientPosition(i, cx, cy, cs, cd))   // Paso HUD3: on one PC nobody has to arrive (they could never be hurt)
                NetDM_StartShield(i);   // Paso K4-48h2: still loading: keep the shield fresh until it arrives
            continue;
        }
        // 1.0.1: Deathmatch: nobody can be outside the map: do not follow him there
        if (DEATHMATCH && isOutsideMap(cx, cy))
        {
            sOk[i] = false;
            continue;
        }
        // Paso K4-75b: he rides a platform on his PC: put him at the same place of OUR platform
        galaxy::CPlatform *ridePlat = nullptr;
        {
            int plat, offX, offY;
            if (NetTest_GetClientRide(i, plat, offX, offY) &&
                (ridePlat = Ride_Get(mObjectPtr, plat)) != nullptr)
            {
                cx = ridePlat->getXPosition() + offX;
                cy = ridePlat->getYPosition() + offY;
            }
        }
        int dx = cx - player->getXPosition();
        int dy = cy - player->getYPosition();
        if (dx < 0) dx = -dx;
        if (dy < 0) dy = -dy;
        // Paso K6-1: the rocket or the satellite carries him here: his PC follows us
        if (mpMap->getLevel() == 0 && gWMCarried[i])
        {
            sOk[i] = false;
            continue;
        }
        // Paso K5-2a: we sent everybody to another place of the world map: he will come, do not follow him back
        if (dx <= 2048 && dy <= 2048)
            sNetMapJumpUntil[i] = 0;
        else if (mpMap->getLevel() == 0 && SDL_GetTicks() < sNetMapJumpUntil[i])
        {
            sOk[i] = false;
            continue;
        }
        if (dx > 2048 || dy > 2048)
        {
            // Paso K4-28a: on the world map the client is right (e.g. it joined in the middle of a level
            // and came back to the map far away from where the server had it). Follow it after 1 second.
            // Paso K5-2a: Keen 5 and 6 have teleporters: follow him sooner
            if (mpMap->getLevel() == 0 && ++sFarFrames[i] > (gBehaviorEngine.getEpisode() >= 5 ? 10 : 60))
            {
                sFarFrames[i] = 0;
                player->moveToForce(GsVec2D<int>(cx, cy));
            }
            // Paso K4-59c2: inside a level: he crossed a door on his PC: follow him after 1/3 of a second
            if (mpMap->getLevel() != 0 && sDMArrived[i] && SDL_GetTicks() > sNoFollowUntil[i] && ++sFarFrames[i] > 5)
            {
                sFarFrames[i] = 0;
                player->solid = true;
                player->dontdraw = false;
                player->setAction(0);
                player->moveToForce(GsVec2D<int>(cx, cy));
                gLogging.textOut(FONTCOLORS::GREEN, "[NET] K4 followed player " + std::to_string(i + 1) + " through a door\n");
            }
            sOk[i] = false;   // too far: the server decides
            continue;
        }
        sFarFrames[i] = 0;    // Paso K4-28a: close again
        sNoFollowUntil[i] = 0;   // 1.0.1: his PC already knows that he came back: if he takes a door now, follow him
        if (!sDMArrived[i])
            gHudHealth[i] = DM_HEALTH_START;   // Paso K4-59a: a new player in this place: full health
        if (!sDMArrived[i])
            gHudBombs[i] = 0;   // Paso K4-60b2: and no bombs
        sDMArrived[i] = true;   // Paso K4-54d: he is really playing now

        // New position from the client? Remember how fast it is moving
        if (!sOk[i] || cx != sTgtX[i] || cy != sTgtY[i])
        {
            const int frames = sWait[i] + 1;
            sVelX[i] = (cx - sTgtX[i]) / frames;
            sVelY[i] = (cy - sTgtY[i]) / frames;
            if (!sOk[i] || sVelX[i] > 512 || sVelX[i] < -512 || sVelY[i] > 512 || sVelY[i] < -512)
                sVelX[i] = sVelY[i] = 0;   // a huge jump is not real movement
            sTgtX[i] = cx;
            sTgtY[i] = cy;
            sWait[i] = 0;
        }
        else if (sWait[i] == 0)
            sWait[i] = 1;                  // nothing new: maybe lost, keep it moving 1 frame
        else
            sVelX[i] = sVelY[i] = 0;       // still nothing: it really stopped

        const int goalX = sTgtX[i] + sVelX[i] * sWait[i];
        const int goalY = sTgtY[i] + sVelY[i] * sWait[i];
        if (!sOk[i])
        {
            sDrawX[i] = goalX;             // first time: go straight there
            sDrawY[i] = goalY;
            sOk[i] = true;
        }
        else
        {
            const int gdx = goalX - sDrawX[i];
            const int gdy = goalY - sDrawY[i];
            if (gdx > -64 && gdx < 64) sDrawX[i] = goalX; else sDrawX[i] += gdx / 2;
            if (gdy > -64 && gdy < 64) sDrawY[i] = goalY; else sDrawY[i] += gdy / 2;
        }
        player->moveToForce(GsVec2D<int>(sDrawX[i], sDrawY[i]));
        if (mpMap->getLevel() == 0)
            player->dontdraw = (cs == BLANKSPRITE);   // Paso K5-2a: he travels inside a lift
        if (cs != BLANKSPRITE)
            player->mSpriteIdx = cs;
        player->xDirection = cd;
        Ride_Attach(ridePlat, player);   // Paso K4-75b
    }

    // Paso K4-13a: Server: send the enemies, shots and items near any Keen (max 128)
    {
        static int ex[128], ey[128], es[128], ef[128];
        int en = 0;

        int px[8], py[8], pn = 0;   // where the Keens are
        for (auto &obj : mObjectPtr)
            if (auto *player = dynamic_cast<galaxy::CPlayerBase*>(obj.get()))
                if (pn < 8)
                {
                    px[pn] = player->getXPosition();
                    py[pn] = player->getYPosition();
                    pn++;
                }

        // Paso K4-27a: ALL platforms first, always in the same order, so the client can match them one by one
        for (auto &obj : mObjectPtr)
        {
            if (en >= 128)
                break;
            auto *plat = dynamic_cast<galaxy::CPlatform*>(obj.get());
            if (!plat)
                continue;
            ex[en] = plat->getXPosition();
            ey[en] = plat->getYPosition();
            es[en] = (plat->xDirection + 1) | ((plat->yDirection + 1) << 2);  // directions instead of a sprite
            ef[en] = 2 | (plat->exists ? 1 : 0);                                // bit 1 = platform
            en++;
        }

        for (auto &obj : mObjectPtr)
        {
            if (en >= 128)
                break;
            auto &o = *obj;
            if (!o.exists || o.dontdraw || o.cansupportplayer ||
                dynamic_cast<galaxy::CPlatform*>(&o) != nullptr)   // Paso K4-27d: platforms travel apart (K4-27a)
                continue;   // gone, invisible, or a platform (platforms move by themselves on every PC)
            if (dynamic_cast<galaxy::CPlayerBase*>(&o))
                continue;   // Keens travel separately
            bool nearKeen = false;
            for (int k = 0; k < pn && !nearKeen; k++)
            {
                const int dx = o.getXPosition() - px[k];
                const int dy = o.getYPosition() - py[k];
                nearKeen = (dx > -12288 && dx < 12288 && dy > -8192 && dy < 8192);  // 24 x 16 tiles
            }
            // Paso K4-30d: also send the ones a spectator's free camera looks at
            for (int s = 0; s < 16 && !nearKeen; s++)
            {
                int camX = 0, camY = 0;
                if (!NetTest_GetSpectatorCamera(s, camX, camY))
                    continue;
                const int dx = o.getXPosition() - camX;
                const int dy = o.getYPosition() - camY;
                nearKeen = (dx > -12288 && dx < 12288 && dy > -8192 && dy < 8192);  // same 24 x 16 tiles
            }
            if (!nearKeen)
                continue;
            ex[en] = o.getXPosition();
            ey[en] = o.getYPosition();
            es[en] = o.mSpriteIdx;
            ef[en] = 1 | ((o.getSpriteVariantIdx() & 7) << 2);   // bit 0 = exists, bits 2-4 = colour
            if (dynamic_cast<galaxy::CBullet*>(&o) != nullptr)
                ef[en] |= 32 | (o.mIsDead ? 64 : 0);   // Paso K4-68a: bit 5 = laser shot, bit 6 = it hit something
            if (auto *bomb = dynamic_cast<galaxy::CBomb*>(&o))   // Paso K4-68b: bit 7 = bomb, bits 2-4 = who threw it
                ef[en] = 1 | ((bomb->getThrower() & 7) << 2) | 128 | (bomb->isExploding() ? 64 : 0);
            en++;
        }
        NetTest_SendEnemies(mpMap->getLevel(), ex, ey, es, ef, en);
    }
    // Paso K4-37: Server: our Keen is dead and out of lives -> watch like a client spectator (arrows, F)
    if (NetTest_GetServerStartResult() == 1 && !NetTest_IsDedicated())   // Paso K4-69b
    {
        galaxy::CPlayerBase *me = nullptr;
        std::vector<galaxy::CPlayerBase*> alive;   // the living friends we can watch
        for (auto &o2 : mObjectPtr)
        {
            auto *p2 = dynamic_cast<galaxy::CPlayerBase*>(o2.get());
            if (p2 == nullptr)
                continue;
            const int k = p2->getPlayerIdx();
            if (k == 0)
                me = p2;
            else if (k > 0 && k < 8 && p2->exists && !p2->mDying && !NetJoin_IsHidden(k))
                alive.push_back(p2);
        }
        const bool spectating = (me != nullptr && mpMap->getLevel() != 0 && !mInventoryVec.empty() &&
                                 mInventoryVec[0].Item.m_lifes < 0 && (!me->exists || me->mDying));
        if (!spectating)
        {
            sNetSpecFollow = -1;
            sNetSpecFree = false;
        }
        else
        {
            const Uint8 *keys = SDL_GetKeyboardState(nullptr);
            static bool prevRight = false, prevLeft = false;
            const bool right = keys[SDL_SCANCODE_RIGHT] != 0 || gInput.getRawPadCommand(0, IC_RIGHT);
            const bool left  = keys[SDL_SCANCODE_LEFT]  != 0 || gInput.getRawPadCommand(0, IC_LEFT);
            const bool up    = keys[SDL_SCANCODE_UP]    != 0 || gInput.getRawPadCommand(0, IC_UP);
            const bool down  = keys[SDL_SCANCODE_DOWN]  != 0 || gInput.getRawPadCommand(0, IC_DOWN);
            int step = 0;
            if (right && !prevRight) step = 1;    // only at the moment it is pressed
            if (left && !prevLeft)   step = -1;
            prevRight = right;
            prevLeft = left;

            galaxy::CPlayerBase *target = nullptr;
            if (!alive.empty())
            {
                int cur = 0;   // the friend we watch now (the first one if he died)
                for (size_t a = 0; a < alive.size(); a++)
                    if (alive[a]->getPlayerIdx() == sNetSpecFollow)
                        cur = (int)a;
                if (!sNetSpecFree && step != 0)
                    cur = (cur + step + (int)alive.size()) % (int)alive.size();
                target = alive[cur];
                sNetSpecFollow = target->getPlayerIdx();
            }

            if (Input_TakeFreeCamPress())
            {
                sNetSpecFree = !sNetSpecFree;
                const galaxy::CPlayerBase *from = target ? target : me;   // start where we look now
                sNetSpecFreeX = from->getXPosition();
                sNetSpecFreeY = from->getYPosition();
            }

            if (sNetSpecFree)
            {
                const int speed = 150;
                if (left)  sNetSpecFreeX -= speed;
                if (right) sNetSpecFreeX += speed;
                if (up)    sNetSpecFreeY -= speed;
                if (down)  sNetSpecFreeY += speed;
                const int maxX = (int)(mpMap->m_width << CSF);   // do not leave the map
                const int maxY = (int)(mpMap->m_height << CSF);
                sNetSpecFreeX = std::max(0, std::min(sNetSpecFreeX, maxX));
                sNetSpecFreeY = std::max(0, std::min(sNetSpecFreeY, maxY));
                me->m_camera.setPosition(GsVec2D<int>(sNetSpecFreeX, sNetSpecFreeY));
            }
            else if (target != nullptr)
                me->m_camera.setPosition(GsVec2D<int>(target->getXPosition(), target->getYPosition()));
        }
    }

    // Paso K4-69b: dedicated server: its own keyboard never moves a Keen
    if (NetTest_IsDedicated())
        gInput.blockLocalKeysForAWhile();

    // Paso K4-71a: dedicated server: its window is always a spectator, like Keen 1
    // (LEFT/RIGHT = watch the next player, F = free camera moved with the 4 arrows)
    if (NetTest_IsDedicated())
    {
        galaxy::CPlayerBase *lead = nullptr;           // the Keen whose camera is on the screen
        std::vector<galaxy::CPlayerBase*> players;     // who we can watch, in order of player number
        for (auto &o2 : mObjectPtr)
        {
            auto *p2 = dynamic_cast<galaxy::CPlayerBase*>(o2.get());
            if (p2 == nullptr)
                continue;
            const int k = p2->getPlayerIdx();
            if (k < 0 || k >= 8 || k >= (int)mInventoryVec.size())
                continue;
            if (lead == nullptr || k == CCamera::getLead())
                lead = p2;
            const bool outOfLives = mInventoryVec[k].Item.m_lifes < 0;
            const bool gone = !p2->exists && !DEATHMATCH;   // in Deathmatch he comes back in a moment: wait for him
            if (NetTest_IsSlotActive(k) && !NetJoin_IsHidden(k) && !outOfLives && !gone)
                players.push_back(p2);
        }
        std::sort(players.begin(), players.end(), [](galaxy::CPlayerBase *a, galaxy::CPlayerBase *b)
                  { return a->getPlayerIdx() < b->getPlayerIdx(); });

        const Uint8 *keys = SDL_GetKeyboardState(nullptr);
        static bool prevRight = false, prevLeft = false;
        const bool right = keys[SDL_SCANCODE_RIGHT] != 0 || gInput.getRawPadCommand(0, IC_RIGHT);
        const bool left  = keys[SDL_SCANCODE_LEFT]  != 0 || gInput.getRawPadCommand(0, IC_LEFT);
        const bool up    = keys[SDL_SCANCODE_UP]    != 0 || gInput.getRawPadCommand(0, IC_UP);
        const bool down  = keys[SDL_SCANCODE_DOWN]  != 0 || gInput.getRawPadCommand(0, IC_DOWN);
        int step = 0;
        if (right && !prevRight) step = 1;    // only at the moment it is pressed
        if (left && !prevLeft)   step = -1;
        prevRight = right;
        prevLeft = left;

        if (players.empty())
            sNetSpecFollow = -1;              // nobody is playing: the view stays where it is
        else
        {
            int cur = 0;                      // who we watch now (the first one if he left)
            for (size_t a = 0; a < players.size(); a++)
                if (players[a]->getPlayerIdx() == sNetSpecFollow)
                    cur = (int)a;
            if (!sNetSpecFree && step != 0)
                cur = (cur + step + (int)players.size()) % (int)players.size();
            lead = players[cur];
            sNetSpecFollow = lead->getPlayerIdx();
            if (CCamera::getLead() != sNetSpecFollow)
            {
                CCamera::setLead(sNetSpecFollow);
                lead->m_camera.setPosition(lead->getPosition());   // go straight to him
            }
            SpecFollowJump(lead);   // Paso K4-71b: he crossed a door
        }

        if (lead != nullptr && Input_TakeFreeCamPress())
        {
            sNetSpecFree = !sNetSpecFree;
            sNetSpecFreeX = lead->getXPosition();   // start where we look now
            sNetSpecFreeY = lead->getYPosition();
            if (!sNetSpecFree)
                lead->m_camera.setPosition(lead->getPosition());
        }
        if (lead != nullptr && sNetSpecFree)
        {
            const int speed = 150;
            if (left)  sNetSpecFreeX -= speed;
            if (right) sNetSpecFreeX += speed;
            if (up)    sNetSpecFreeY -= speed;
            if (down)  sNetSpecFreeY += speed;
            const int maxX = (int)(mpMap->m_width << CSF);   // do not leave the map
            const int maxY = (int)(mpMap->m_height << CSF);
            sNetSpecFreeX = std::max(0, std::min(sNetSpecFreeX, maxX));
            sNetSpecFreeY = std::max(0, std::min(sNetSpecFreeY, maxY));
            lead->m_camera.setPosition(GsVec2D<int>(sNetSpecFreeX, sNetSpecFreeY));
        }
    }

    // Paso K4-28e: Server: the Keen of a player who is not in the game is hidden, like a dead Keen
    // waiting to revive: not drawn, does nothing, nothing touches it. When the player really plays
    // (its positions arrive), the Keen comes back next to a living friend.
    // Paso K4-28h: this runs BEFORE K4-7, so the client never receives "dead" while it comes back.
    if (NetTest_GetServerStartResult() == 1 && NetTest_GetServerLevel() < 0)   // only on the host
    {
        static int sNetHiddenLevel = -1;   // Paso K4-28f: sNetHidden now lives at the top of the file
        static bool sNetSeenPlaying[8] = {false};   // Paso K4-28n: this player really played in this map
        static bool sNetSaidLeft[8] = {false};      // Paso K4-28n: "LEFT THE GAME" was already said
        if (sNetHiddenLevel != mpMap->getLevel())
        {
            sNetHiddenLevel = mpMap->getLevel();   // new map: every Keen is new
            for (int k = 0; k < 8; k++)
            {
                sNetHidden[k] = false;
                sNetSeenPlaying[k] = false;
                sNetSaidLeft[k] = false;
            }
            // Paso K4-73c: remember where each Keen starts in this map
            for (auto &obj : mObjectPtr)
                if (auto *p = dynamic_cast<galaxy::CPlayerBase*>(obj.get()))
                    if (p->getPlayerIdx() >= 0 && p->getPlayerIdx() < 8)
                    {
                        sNetStartX[p->getPlayerIdx()] = p->getXPosition();
                        sNetStartY[p->getPlayerIdx()] = p->getYPosition();
                    }
        }
        for (auto &obj : mObjectPtr)
        {
            auto *player = dynamic_cast<galaxy::CPlayerBase*>(obj.get());
            if (player == nullptr)
                continue;
            const int i = player->getPlayerIdx();
            if (i < FirstRemoteKeen() || i >= 8)   // Paso K4-69b
                continue;
            // Paso K4-29b: "playing" = connected and its game is open (dead Keens still count)
            const bool playing = NetTest_IsSlotActive(i) && NetTest_IsClientInGame(i);
            if (playing)   // Paso K4-28n
            {
                if (sNetSaidLeft[i])
                    NetTest_Notice(NetTest_GetPlayerName(i) + " IS BACK");
                sNetSeenPlaying[i] = true;
                sNetSaidLeft[i] = false;
            }
            if (!playing)
            {
                // Paso K4-28n: still connected, but stopped playing (e.g. went to the game selector)
                if (sNetSeenPlaying[i] && !sNetSaidLeft[i] && NetTest_IsSlotActive(i))
                {
                    sNetSaidLeft[i] = true;
                    NetTest_Notice(NetTest_GetPlayerName(i) + " LEFT THE GAME");
                }
                if (player->exists || !sNetHidden[i])
                {
                    player->exists = false;
                    player->dontdraw = true;
                    player->mDying = false;
                    player->mIsDead = false;
                    sNetHidden[i] = true;
                    gLogging.textOut(FONTCOLORS::GREEN, "[NET] K4 hide player " + std::to_string(i + 1) + "\n");
                }
            }
            else if (sNetHidden[i] || (mpMap->getLevel() == 0 && !player->exists))   // Paso K4-29k: on the world map nobody dies
            {
                galaxy::CPlayerBase *buddy = nullptr;
                for (auto &o2 : mObjectPtr)
                {
                    auto *p2 = dynamic_cast<galaxy::CPlayerBase*>(o2.get());
                    if (p2 && p2 != player && p2->exists && !p2->mDying && !p2->mIsDead &&
                        NetTest_IsSlotActive(p2->getPlayerIdx()))
                    {
                        buddy = p2;
                        break;
                    }
                }
                // Paso K4-54a: Deathmatch: who arrives appears at its own mark, not next to a friend
                const bool ownMark = DEATHMATCH && sDMSpawnSet[i] && sDMSpawnLevel == mpMap->getLevel();
                // Paso K4-73c: dedicated server: the first player who arrives has no friend here: use the start of the map
                bool firstOne = NetTest_IsDedicated() && buddy == nullptr && !ownMark;
                for (auto &o3 : mObjectPtr)
                    if (auto *p3 = dynamic_cast<galaxy::CPlayerBase*>(o3.get()))
                        if (p3 != player && !NetJoin_IsHidden(p3->getPlayerIdx()))
                            firstOne = false;   // somebody plays here, but he is dead right now
                if (buddy == nullptr && !ownMark && !firstOne)
                    continue;   // nobody alive right now: wait
                const GsVec2D<int> pos(ownMark ? sDMSpawn[i].x : (firstOne ? sNetStartX[i] : buddy->getXPosition()),
                                       ownMark ? sDMSpawn[i].y : (firstOne ? sNetStartY[i] : buddy->getYPosition()));
                player->moveToForce(pos);
                player->m_camera.setPosition(pos);
                player->exists = true;
                player->dontdraw = false;
                player->mIsDead = false;
                player->mDying = false;
                if (mpMap->getLevel() != 0)   // inside a level: stand up like after a revive
                {
                    player->resetMainVars();
                    player->setAction(0);
                    player->blockedd = 1;
                }
                sNetHidden[i] = false;
                NetDM_StartShield(i);   // Paso K4-48h: Deathmatch: a player who arrives gets the shield
                gLogging.textOut(FONTCOLORS::GREEN, "[NET] K4 show player " + std::to_string(i + 1)
                                 + (ownMark ? std::string(" at its own mark")
                                 : firstOne ? std::string(" at the start of the map")   // Paso K4-73c
                                            : " next to player " + std::to_string(buddy->getPlayerIdx() + 1)) + "\n");
            }
        }
    }

    // Paso K4-57b: Deathmatch: put back the items whose time has come (server or local game)
    if (DEATHMATCH && NetTest_GetServerLevel() < 0)
        K4Items_Update(mpMap);

    // Paso K4-7: Server: send where every Keen is (position, drawing, direction, dying)
    {
        int xs[8] = {0}, ys[8] = {0}, sprites[8] = {0}, dirs[8] = {0}, flags[8] = {0};
        int n = 0;
        for (auto &obj : mObjectPtr)
        {
            if (auto *player = dynamic_cast<galaxy::CPlayerBase*>(obj.get()))
            {
                const int i = player->getPlayerIdx();
                if (i < 0 || i >= 8)
                    continue;
                xs[i] = player->getXPosition();
                ys[i] = player->getYPosition();
                sprites[i] = player->mSpriteIdx;
                if (mpMap->getLevel() == 0 && player->dontdraw)
                    sprites[i] = BLANKSPRITE;   // Paso K5-2a: invisible: inside a lift
                dirs[i] = player->xDirection;
                flags[i] = (player->mDying || player->mIsDead || !player->exists) ? 1 : 0;  // Paso K4-16: gone = dead too
                // Paso K4-28g: a hidden Keen (player not in the game yet) is "waiting" (2), not just dead
                if (!NetJoin_IsHidden(i))
                {
                    // Paso K4-57a: SUICIDE PENALTY: died without another player's shot -> lose 1 kill (never below -100)
                    static bool wasDead[8] = {false};
                    const bool deadNow = (flags[i] != 0);
                    if (DEATHMATCH && gSuicidePenalty && deadNow && !wasDead[i] &&
                        NetTest_GetServerLevel() < 0 && NetTest_GetKiller(i) < 0 && gFrags[i] > MIN_FRAGS)
                        gFrags[i]--;
                    if (DEATHMATCH && deadNow && !wasDead[i] && NetTest_GetServerLevel() < 0)
                        gHudHealth[i] = 0;   // Paso K4-59a: dead by a monster, a pit...: the HUD shows 0
                    wasDead[i] = deadNow;

                    NetTest_TrackDeath(i, deadNow);   // Paso K4-56a: obituaries
                    NetTest_SetKiller(i, -1);         // Paso K4-57a: forget the killer, also in a local game
                }
                if (NetJoin_IsHidden(i))   // Paso K4-29b: the same list K4-28e uses
                    flags[i] |= 2;
                if (NetDM_IsShielded(i))
                    flags[i] |= 4;   // Paso K4-48d2b: 4 = shield on (blink)
                if (mpMap->getLevel() == 0 && gWMCarried[i])
                    flags[i] |= 8;   // Paso K6-1: 8 = the server carries him over the map
                // Paso K4-75b: tell everybody which platform he rides
                {
                    int plat, offX, offY;
                    const bool rides = (i >= FirstRemoteKeen()) ? NetTest_GetClientRide(i, plat, offX, offY)
                                                                : Ride_Find(mObjectPtr, player, plat, offX, offY);
                    if (rides && !(flags[i] & 3))   // not dead, not hidden
                        NetTest_SetRide(i, plat, offX, offY);
                }
                if (i + 1 > n)
                    n = i + 1;
            }
        }
        NetTest_SendPositions(mpMap->getLevel(), xs, ys, sprites, dirs, flags, n);
    }

    // Paso K5-2b: CO-OP in Keen 5: the machines destroyed count for the whole team, whoever broke the last fuse
    if (gBehaviorEngine.getEpisode() == 5 && !DEATHMATCH && NetTest_GetServerLevel() < 0)
    {
        int broken = 0;
        bool secret = false;
        for (const auto &inv : mInventoryVec)
        {
            broken = std::max(broken, inv.Item.fuse_levels_completed);
            secret |= inv.Item.fuse_level_secret_completed;
        }
        for (auto &inv : mInventoryVec)
        {
            inv.Item.fuse_levels_completed = broken;
            inv.Item.fuse_level_secret_completed = secret;
        }
    }

    // Paso K6-1: CO-OP in Keen 6: the hook, the sandwich and the rocket card are for the whole team
    if (gBehaviorEngine.getEpisode() == 6 && !DEATHMATCH && NetTest_GetServerLevel() < 0 && gBehaviorEngine.numPlayers() > 1)
    {
        if (mpMap->getLevel() == 0)
        {
            sGrabbiterFed = false;
            for (auto &o : mObjectPtr)
                if (auto *g = dynamic_cast<galaxy::CGrabbiter*>(o.get()))
                    sGrabbiterFed |= g->getActionNumber(2);   // 2 = he sleeps
        }
        bool hook = false, sandwich = false, card = false;
        for (const auto &inv : mInventoryVec)
        {
            hook     |= inv.Item.m_special.hook > 0;
            sandwich |= inv.Item.m_special.sandwich > 0;
            card     |= inv.Item.m_special.rocketKeycard > 0;
        }
        for (auto &inv : mInventoryVec)
        {
            inv.Item.m_special.hook = (hook && !K6_HasRope()) ? 1 : 0;           // already used by somebody
            inv.Item.m_special.sandwich = (sandwich && !sGrabbiterFed) ? 1 : 0;
            inv.Item.m_special.rocketKeycard = card ? 1 : 0;
        }
    }

    // Paso K4-20b: Server: send everybody's lives, points, ammo, gems and keycard (about 6 times per second)
    {
        static int invFrames = 0;
        if (++invFrames >= 10)
        {
            invFrames = 0;
            NetInvGalaxy inv[8];
            const int n = (mInventoryVec.size() < 8) ? (int)mInventoryVec.size() : 8;
            for (int k = 0; k < n; k++)
            {
                const stItemGalaxy &it = mInventoryVec[k].Item;
                inv[k].lives = it.m_lifes;
                inv[k].points = (int32_t)it.m_points;
                inv[k].lifeAt = (int32_t)it.m_lifeAt;
                inv[k].drops = it.m_drops;
                inv[k].bullets = it.m_bullets;
                inv[k].gemRed = it.m_gem.red;
                inv[k].gemBlue = it.m_gem.blue;
                inv[k].gemGreen = it.m_gem.green;
                inv[k].gemYellow = it.m_gem.yellow;
                inv[k].keycards = it.m_keycards;
                inv[k].health = gHudHealth[k];   // Paso K4-59a
                inv[k].bombs = gHudBombs[k];     // Paso K4-60b2
                inv[k].laserType = gK4LaserType[k];     // Paso K4-61b
                inv[k].laserShots = gK4LaserShots[k];   // Paso K4-61b
                inv[k].pickups = gK4Pickups[k];           // Paso K4-69c
                inv[k].pickupSound = gK4PickupSound[k];   // Paso K4-69c
                inv[k].doubleDamage = (SDL_GetTicks() < gDoubleUntil[k]) ? 1 : 0;   // Paso K4-64b
                const bool ep6 = gBehaviorEngine.getEpisode() == 6;   // Paso K6-1
                inv[k].hook = ep6 ? it.m_special.hook : 0;
                inv[k].sandwich = ep6 ? it.m_special.sandwich : 0;
                inv[k].rocketCard = ep6 ? it.m_special.rocketKeycard : 0;
                inv[k].mapState = ep6 ? ((K6_HasRope() ? 1 : 0) | (sGrabbiterFed ? 2 : 0)) : 0;
            }
            NetTest_SendInventory(inv, sizeof(NetInvGalaxy), n);
        }
    }

    bool doorMoved = false;   // Paso K4-77c: a door just changed: tell the clients now
    // Paso K4-27i: Server: a client placed a gem. Take it from that player, fill the holder and open the door.
    {
        struct NetGemDoor { int tx, ty, frames; };
        static std::vector<NetGemDoor> gemDoors;
        static int gemDoorsLevel = -1;
        if (gemDoorsLevel != mpMap->getLevel())
        {
            gemDoors.clear();
            gemDoorsLevel = mpMap->getLevel();
        }

        // Paso K4-77c: Deathmatch: the doors close again by themselves, like in NetKeen
        struct TimedDoor
        {
            int x, y;                                   // top block of the door
            std::vector<int> tiles;                     // the closed door, block by block
            std::vector<std::array<int, 3>> holders;    // holder x, y and its empty tile
            int step;                                   // 0 = closed ... 3 = open
            int frames;                                 // frames until the next step
            int openFor;                                // how long it has been fully open
            bool closing;
            int resend;
        };
        static std::vector<TimedDoor> timedDoors;
        static int timedLevel = -1;
        if (timedLevel != mpMap->getLevel() || !DEATHMATCH)
        {
            timedDoors.clear();
            sGemsPlacedHere.clear();
            timedLevel = mpMap->getLevel();
        }
        auto addTimedDoor = [&](int hx, int hy)
        {
            const int empty = mpMap->at(hx, hy, 1);
            const auto &props = gBehaviorEngine.getTileProperties(1);
            const int flag = (empty >= 0 && empty < (int)props.size()) ? props[empty].behaviour : 0;
            if (flag < 7 || flag > 10)
                return;   // no empty holder there
            const int target = mpMap->getPlaneDataAt(2, hx << CSF, hy << CSF);
            const int dx = target >> 8, dy = target & 0xFF;
            // The map began again: forget the doors of before
            timedDoors.erase(std::remove_if(timedDoors.begin(), timedDoors.end(), [&](const TimedDoor &d)
                { return mpMap->at(d.holders[0][0], d.holders[0][1], 1) == d.holders[0][2]; }), timedDoors.end());
            mpMap->setTile(hx, hy, empty + 18, true, 1);   // holder with the gem
            doorMoved = true;
            for (auto &d : timedDoors)
            {
                if (target != 0 && d.x == dx && dy >= d.y && dy < d.y + (int)d.tiles.size())
                {   // another holder of a door that is already open: 5 seconds more
                    d.holders.push_back({hx, hy, empty});
                    d.openFor = 0;
                    d.closing = false;
                    return;
                }
            }
            TimedDoor d{dx, dy, {}, {{hx, hy, empty}}, 0, 0, 0, false, 0};
            if (target != 0 && dx < (int)mpMap->m_width)
            {
                for (int y = dy; y < (int)mpMap->m_height && y < dy + 64; y++)
                {
                    const int t = mpMap->at(dx, y, 1);
                    if (!d.tiles.empty())
                    {
                        const int above = d.tiles.back();
                        if (t != above && t != above + 18 && t != above + 2 * 18)
                            break;   // the door ends here
                    }
                    d.tiles.push_back(t);
                }
            }
            timedDoors.push_back(d);
        };
        for (const auto &g : sGemsPlacedHere)
            addTimedDoor(g.first, g.second);
        sGemsPlacedHere.clear();

        // Same as CPlayerLevel::openDoorsTile, but starting from the holder tile
        auto openDoor = [&](int hx, int hy)
        {
            const Uint32 targetXY = mpMap->getPlaneDataAt(2, hx << CSF, hy << CSF);
            if (targetXY == 0)
                return;  // this holder is not linked to a door
            const Uint32 newX = targetXY >> 8;
            Uint32 newY = targetXY & 0xFF;
            for (int guard = 0; guard < 64; guard++)
            {
                const Uint32 tileno = mpMap->getPlaneDataAt(1, newX << CSF, newY << CSF);
                mpMap->setTile(newX, newY, tileno + 1, true, 1);
                newY++;
                const Uint32 next = mpMap->getPlaneDataAt(1, newX << CSF, newY << CSF);
                if (next != tileno && next != tileno + 18 && next != tileno + 2 * 18)
                    break;
            }
        };

        int gslot, gtx, gty;
        while (NetTest_TakeGemPlaced(gslot, gtx, gty))
        {
            auto &tileProps = gBehaviorEngine.getTileProperties(1);
            const int tile = mpMap->at(gtx, gty, 1);
            const int flag = (tile >= 0 && tile < (int)tileProps.size()) ? tileProps[tile].behaviour : 0;
            if (gBehaviorEngine.getEpisode() == 6)   // Paso K6-1
            {
                if (mpMap->getLevel() == 0)
                {
                    if (gslot < 0 || gslot >= (int)mInventoryVec.size())
                        continue;
                    auto &special = mInventoryVec[gslot].Item.m_special;
                    const int info = mpMap->getPlaneDataAt(2, gtx << CSF, gty << CSF);
                    if (info == 0x0F || info == 0x10)   // he threw the rope to the mountain
                    {
                        if (special.hook > 0 && !K6_HasRope())
                        {
                            K6_SetRope(true);
                            const int ropeY = (info == 0x0F) ? gty - 2 : gty + 1;
                            spawnObj(new galaxy::CRope(mpMap, gtx << CSF, ropeY << CSF));
                        }
                        continue;
                    }
                    for (auto &o : mObjectPtr)          // he gave the sandwich to the grabbiter
                        if (auto *g = dynamic_cast<galaxy::CGrabbiter*>(o.get()))
                            if (special.sandwich > 0 && !g->getActionNumber(2) &&
                                std::abs(int(g->getXMidPos() >> CSF) - gtx) <= 1 && std::abs(int(g->getYMidPos() >> CSF) - gty) <= 1)
                                g->setAction(2);
                    continue;
                }
                if (tile == 0x439 || tile == 0x43C)     // he hit a big switch
                {
                    NetSwitch_Add(gtx, gty);
                    sSendDoorFrames = 20;   // tell the clients soon
                    continue;
                }
            }
            if (gBehaviorEngine.getEpisode() == 5)   // Paso K5-2
            {
                if (mpMap->getLevel() == 0)   // he took a lift: the other end opens for everybody
                {
                    const int to = mpMap->getPlaneDataAt(2, gtx << CSF, gty << CSF);
                    if ((flag == 33 || flag == 34) && to > 0x100 && to < 0xC000)
                        K5_SetLift(*mpMap, (to >> 8) + 1, to & 0xFF, 5);
                    continue;
                }
                if (tile == 0x078A && mpMap->mFuseInLevel)   // he broke a fuse
                {
                    mpMap->setTile(gtx, gty, mpMap->at(0, 0, 1), true, 1);
                    mpMap->setTile(gtx, gty + 1, mpMap->at(0, 1, 1), true, 1);
                    mpMap->mNumFuses--;
                    doorMoved = true;
                    continue;
                }
                if (flag == 32)   // he opened the door of the security card
                {
                    NetCard_Add(gslot, gtx, gty);
                    continue;
                }
            }
            if (flag == 5 || flag == 6 || flag == 15)   // Paso K4-75g: it is a switch (platform or bridge), not a gem
            {
                NetSwitch_Add(gtx, gty);
                continue;
            }
            if (flag < 7 || flag > 10 || gslot < 0 || gslot >= (int)mInventoryVec.size())
                continue;  // no empty holder there
            auto &gem = mInventoryVec[gslot].Item.m_gem;
            int &count = (flag == 7) ? gem.red : (flag == 8) ? gem.yellow : (flag == 9) ? gem.blue : gem.green;
            if (count <= 0)
                continue;  // that player has no gem of this color
            count--;
            if (DEATHMATCH)   // Paso K4-77c
            {
                addTimedDoor(gtx, gty);
                continue;
            }
            mpMap->setTile(gtx, gty, tile + 18, true, 1);  // holder with the gem
            gemDoors.push_back({gtx, gty, 0});
            NetSwitch_Tell();   // Paso BRG1
        }

        // The door opens in 3 steps (frames 0, 5 and 8), like when Keen places the gem himself
        for (auto &d : gemDoors)
        {
            if (d.frames == 0 || d.frames == 5 || d.frames == 8)
                openDoor(d.tx, d.ty);
            d.frames++;
        }
        gemDoors.erase(std::remove_if(gemDoors.begin(), gemDoors.end(),
                       [](const NetGemDoor &d) { return d.frames > 8; }), gemDoors.end());

        // Paso K4-77c: move the Deathmatch doors: they open, wait 5 seconds and close
        for (size_t k = 0; k < timedDoors.size(); )
        {
            TimedDoor &d = timedDoors[k];
            if (mpMap->at(d.holders[0][0], d.holders[0][1], 1) == d.holders[0][2])
            {
                timedDoors.erase(timedDoors.begin() + k);   // the map began again
                continue;
            }
            // Is a living Keen in the doorway? "margin" counts also those who are about to enter
            auto keenThere = [&](int margin)
            {
                const int x1 = (d.x << CSF) - margin, x2 = ((d.x + 1) << CSF) + margin;
                const int y1 = d.y << CSF, y2 = (d.y + (int)d.tiles.size()) << CSF;
                for (auto &o : mObjectPtr)
                {
                    auto *p = dynamic_cast<galaxy::CPlayerBase*>(o.get());
                    if (p != nullptr && p->exists && !p->mIsDead && !p->mDying &&
                        (int)p->getXRightPos() >= x1 && (int)p->getXLeftPos() <= x2 &&
                        (int)p->getYDownPos() >= y1 && (int)p->getYUpPos() <= y2)
                        return true;
                }
                return false;
            };
            if (d.step == 3 && !d.closing)
            {
                d.openFor++;
                // After 10 seconds, only a Keen exactly in the doorway can keep it open
                if (d.openFor >= 300 && !keenThere(d.openFor < 600 ? (1 << CSF) : 0))
                {
                    d.closing = true;
                    d.frames = 0;
                }
            }
            else if (d.closing && keenThere(0))
                d.closing = false;   // somebody got in: open again

            if (d.frames > 0)
                d.frames--;
            else if ((d.closing && d.step > 0) || (!d.closing && d.step < 3))
            {
                d.step += d.closing ? -1 : 1;
                d.frames = 8;
                for (int b = 0; b < (int)d.tiles.size(); b++)
                    mpMap->setTile(d.x, d.y + b, d.tiles[b] + d.step, true, 1);
                doorMoved = true;
                d.resend = 6;
            }
            if (d.resend > 0 && --d.resend == 0)
                doorMoved = true;   // once more, in case that message was lost

            if (d.closing && d.step == 0)
            {
                for (const auto &h : d.holders)
                    mpMap->setTile(h[0], h[1], h[2], true, 1);   // the holder is empty again
                timedDoors.erase(timedDoors.begin() + k);
                continue;
            }
            k++;
        }
    }

        // Paso K4-22c: Server: once per second, send every tile that changed in this level
    {
        static int tileFrames = 0;

        // Paso K4-75b: the switches of the platforms change the hidden plane of the map (their stop marks).
        // Remember every mark that changed, so the clients' platforms start and stop like ours.
        static std::vector<Uint16> infoStart;        // the hidden plane when the level began
        static std::vector<int> infoChanged;         // places that changed at least once
        static std::vector<Uint16> infoSent;         // the value we saw there the last time
        static const void *infoMap = nullptr;
        static int infoLevel = -1, infoEp = -1;
        static int infoFrames = 0;
        if (NetTest_GetServerStartResult() == 1 && ++infoFrames >= 10)   // 6 times per second
        {
            infoFrames = 0;
            const int mw = (int)mpMap->m_width, mh = (int)mpMap->m_height;
            const int ep = gBehaviorEngine.getEpisode();
            if (infoMap != mpMap.get() || infoLevel != mpMap->getLevel() || infoEp != ep ||
                (int)infoStart.size() != mw * mh)
            {
                infoMap = mpMap.get();   // new level: start again
                infoLevel = mpMap->getLevel();
                infoEp = ep;
                infoChanged.clear();
                infoSent.clear();
                infoStart.resize(mw * mh);
                for (int c = 0; c < mw * mh; c++)
                    infoStart[c] = (Uint16)mpMap->getPlaneDataAt(2, (c % mw) << CSF, (c / mw) << CSF);
            }
            for (int c = 0; c < mw * mh; c++)
            {
                const Uint16 now = (Uint16)mpMap->getPlaneDataAt(2, (c % mw) << CSF, (c / mw) << CSF);
                const Uint16 old = infoStart[c];
                const bool isMark = now == 31 || old == 31 || (now >= 0x5B && now <= 0x62);   // stops and arrows only
                if (now != old && isMark && std::find(infoChanged.begin(), infoChanged.end(), c) == infoChanged.end())
                {
                    infoChanged.push_back(c);
                    infoSent.push_back(old);
                }
            }
            for (size_t k = 0; k < infoChanged.size(); k++)
            {
                const int c = infoChanged[k];
                const Uint16 now = (Uint16)mpMap->getPlaneDataAt(2, (c % mw) << CSF, (c / mw) << CSF);
                if (now != infoSent[k])
                {
                    infoSent[k] = now;
                    tileFrames = 60;   // somebody used a switch: tell it now, do not wait
                }
            }
        }

        if (sSendDoorFrames > 0 && (--sSendDoorFrames % 8) == 0)   // Paso K5-2b
            tileFrames = 60;
        if (doorMoved)          // Paso K4-77c
            tileFrames = 60;
        if (gK4TellTiles)       // Paso ITM1
        {
            gK4TellTiles = false;
            tileFrames = 60;
        }
        if (++tileFrames >= 60)
        {
            tileFrames = 0;
            static uint8_t tbuf[400 * 7];
            int tcount = 0;
            // Paso K4-75b: first the marks of the platforms (plane 2)
            for (size_t k = 0; k < infoChanged.size() && tcount < 100 && infoLevel == mpMap->getLevel(); k++)
            {
                const Uint16 tx = Uint16(infoChanged[k] % (int)mpMap->m_width);
                const Uint16 ty = Uint16(infoChanged[k] / (int)mpMap->m_width);
                uint8_t* p = tbuf + tcount * 7;
                memcpy(p + 0, &tx, 2);
                memcpy(p + 2, &ty, 2);
                p[4] = 2;
                memcpy(p + 5, &infoSent[k], 2);
                tcount++;
            }
            for (const auto &ch : mpMap->mNetTileChanges)
            {
                if (tcount >= 400)
                    break;
                const Uint16 tx = Uint16(ch.first & 0x3FFF);
                const Uint16 ty = Uint16((ch.first >> 14) & 0x3FFF);
                const uint8_t tplane = uint8_t(ch.first >> 28);
                const Uint16 ttile = mpMap->at(tx, ty, tplane);   // Paso K4-27f: the tile as it is NOW (doors animate after being set)
                uint8_t* p = tbuf + tcount * 7;
                memcpy(p + 0, &tx, 2);
                memcpy(p + 2, &ty, 2);
                p[4] = tplane;
                memcpy(p + 5, &ttile, 2);
                tcount++;
            }
            NetTest_SendTiles(mpMap->getLevel(), tbuf, tcount);
        }
    }

    // Paso K4-8: Client: our keys move our own Keen; the other Keens go where the server says
    const int myLevel = mpMap->getLevel();
    if (NetTest_GetServerLevel() == myLevel)
    {
        NetTest_PredictMyKeen();            // our keyboard controls our own player number
        gInput.blockLocalKeysForAWhile();   // ...and not Keen 1
        const int mySlot = NetTest_GetMySlot();
        if (mySlot >= 0)
            CCamera::setLead(mySlot);       // the camera follows us
        // Paso K4-29m + K4-29n: a spectator from the line (no Keen of our own):
        // arrows choose whom we watch; the free camera key (like Keen 1) moves the view with the arrows
        if (mySlot < 0)
        {
            static bool prevRight = false, prevLeft = false;
            const Uint8 *keys = SDL_GetKeyboardState(nullptr);
            const bool right = keys[SDL_SCANCODE_RIGHT] != 0 || gInput.getRawPadCommand(0, IC_RIGHT);
            const bool left  = keys[SDL_SCANCODE_LEFT]  != 0 || gInput.getRawPadCommand(0, IC_LEFT);
            const bool up    = keys[SDL_SCANCODE_UP]    != 0 || gInput.getRawPadCommand(0, IC_UP);
            const bool down  = keys[SDL_SCANCODE_DOWN]  != 0 || gInput.getRawPadCommand(0, IC_DOWN);
            int step = 0;
            if (right && !prevRight) step = 1;    // only at the moment it is pressed
            if (left && !prevLeft)   step = -1;
            prevRight = right;
            prevLeft = left;
            if (sNetSpecFree)
                step = 0;                          // in free mode the arrows move the view instead
            const int n = ((int)mInventoryVec.size() < 8) ? (int)mInventoryVec.size() : 8;
            int follow = (sNetSpecFollow >= 0 && sNetSpecFollow < n) ? sNetSpecFollow : 0;
            const bool lost = (NetTest_GetPlayerFlags(follow) & 3) != 0;   // the one we watch died or left
            if (n > 0 && (step != 0 || lost))
            {
                if (step == 0)
                    step = 1;
                for (int t = 0; t < n; t++)
                {
                    follow = (follow + step + n) % n;
                    if ((NetTest_GetPlayerFlags(follow) & 3) == 0)
                        break;   // found a living player
                }
            }
            sNetSpecFollow = follow;

            // The Keen we watch (its camera is the one on the screen)
            galaxy::CPlayerBase *lead = nullptr;
            for (auto &o2 : mObjectPtr)
            {
                auto *p2 = dynamic_cast<galaxy::CPlayerBase*>(o2.get());
                if (p2 == nullptr)
                    continue;
                if (p2->getPlayerIdx() == follow)
                    lead = p2;
                else
                    p2->m_camera.mFreeze = false;
            }
            if (lead != nullptr)
            {
                // Paso SPC1: nobody is alive: the view waits where he died, it does not fall with him out of the map
                const bool nobody = (NetTest_GetPlayerFlags(follow) & 3) != 0;
                const bool isBack = lead->m_camera.mFreeze && !nobody;
                lead->m_camera.mFreeze = nobody && !sNetSpecFree;

                // Paso SPC1: go straight to another Keen. The camera of a Keen who was not on the screen stays where
                // he appeared, and from there the walls of the rooms did not let it reach him: the screen was black
                if (CCamera::getLead() != follow || isBack)
                {
                    CCamera::setLead(follow);
                    if (!sNetSpecFree)
                        lead->m_camera.setPosition(lead->getPosition());
                }
                if (!nobody)
                    SpecFollowJump(lead);   // Paso K4-71b: he crossed a door
            }
            if (lead != nullptr && Input_TakeFreeCamPress())
            {
                sNetSpecFree = !sNetSpecFree;
                sNetSpecFreeX = lead->getXPosition();   // start where we look now
                sNetSpecFreeY = lead->getYPosition();
                if (!sNetSpecFree)
                    lead->m_camera.setPosition(lead->getPosition());   // Paso K4-71b
            }
            if (lead != nullptr && sNetSpecFree)
            {
                const int speed = 150;
                if (left)  sNetSpecFreeX -= speed;
                if (right) sNetSpecFreeX += speed;
                if (up)    sNetSpecFreeY -= speed;
                if (down)  sNetSpecFreeY += speed;
                const int maxX = (int)(mpMap->m_width << CSF);   // do not leave the map
                const int maxY = (int)(mpMap->m_height << CSF);
                sNetSpecFreeX = std::max(0, std::min(sNetSpecFreeX, maxX));
                sNetSpecFreeY = std::max(0, std::min(sNetSpecFreeY, maxY));
                lead->m_camera.setPosition(GsVec2D<int>(sNetSpecFreeX, sNetSpecFreeY));
                NetTest_SetSpectatorCamera(sNetSpecFreeX, sNetSpecFreeY);   // Paso K4-30b: tell the server where we look
            }
        }

    // Paso K4-20c: Client: lives, points, ammo, gems and keycard come from the server
        for (int k = 0; k < (int)mInventoryVec.size() && k < 8; k++)
        {
            NetInvGalaxy inv;
            if (!NetTest_GetInventory(k, &inv, sizeof(inv)))
                continue;
            stItemGalaxy &it = mInventoryVec[k].Item;
            it.m_lifes = (signed char)inv.lives;
            it.m_points = (unsigned long)inv.points;
            it.m_lifeAt = (unsigned long)inv.lifeAt;
            it.m_drops = inv.drops;
            it.m_bullets = inv.bullets;
            it.m_gem.red = inv.gemRed;
            it.m_gem.blue = inv.gemBlue;
            it.m_gem.green = inv.gemGreen;
            it.m_gem.yellow = inv.gemYellow;
            it.m_keycards = inv.keycards;
            if (gBehaviorEngine.getEpisode() == 6)   // Paso K6-1
            {
                it.m_special.hook = (unsigned char)inv.hook;
                it.m_special.sandwich = (unsigned char)inv.sandwich;
                it.m_special.rocketKeycard = (unsigned char)inv.rocketCard;
                if (myLevel == 0 && k == 0)
                {
                    if (inv.mapState & 1)
                        K6_SetRope(true);
                    if (inv.mapState & 2)
                        for (auto &o : mObjectPtr)
                            if (auto *g = dynamic_cast<galaxy::CGrabbiter*>(o.get()))
                                if (!g->getActionNumber(2))
                                    g->setAction(2);   // he sleeps: he does not stop us any more
                }
            }
            gHudHealth[k] = inv.health;   // Paso K4-59a
            gHudBombs[k] = inv.bombs;     // Paso K4-60b2
            gK4LaserType[k] = inv.laserType;     // Paso K4-61b
            gK4LaserShots[k] = inv.laserShots;   // Paso K4-61b
            // Paso K4-69c: our own Keen took an item on the server: play its sound here
            if (k == mySlot)
            {
                static int lastPickups = 0, lastSlot = -1, lastLevel = -1;
                if (lastSlot == mySlot && lastLevel == myLevel && inv.pickups > lastPickups)
                    gAudio.playSound(inv.pickupSound);
                lastPickups = inv.pickups;
                lastSlot = mySlot;
                lastLevel = myLevel;
            }
            gDoubleUntil[k] = inv.doubleDamage ? SDL_GetTicks() + 500 : 0;   // Paso K4-64b: on until the server says no
        }

        // Paso K4-22c: Client: put the server's changed tiles in our map (only when a new list arrives)
        {
            // Paso K4-75b: marks of the platforms: if we have just used a switch ourselves,
            // wait a moment before believing the server (its list may be older than our press)
            struct NetMark { Uint16 x, y, seen; Uint32 at; };
            static std::vector<NetMark> marks;
            static int marksLevel = -1;
            if (marksLevel != myLevel)
            {
                marksLevel = myLevel;
                marks.clear();
            }
            for (auto &m : marks)
            {
                const Uint16 now = (Uint16)mpMap->getPlaneDataAt(2, m.x << CSF, m.y << CSF);
                if (now != m.seen)
                {
                    m.seen = now;
                    m.at = SDL_GetTicks();
                }
            }

            static int lastTileSerial = -1;
            const uint8_t* tdata = nullptr;
            int serial = 0;
            const int tcount = NetTest_GetTiles(myLevel, tdata, serial);
            // Paso BRG1: a list that left the server before our press arrived there shows the bridge as it was:
            // it turned our bridge back under our feet. Our own tiles wait until the server had time to answer
            const int ownWait = std::min(2000, 500 + 2 * std::max(100, NetTest_GetPlayerPing(NetTest_GetMySlot())));
            if (tcount > 0 && serial != lastTileSerial)
            {
                lastTileSerial = serial;
                for (int k = 0; k < tcount; k++)
                {
                    const uint8_t* p = tdata + k * 7;
                    Uint16 tx, ty, ttile;
                    memcpy(&tx, p + 0, 2);
                    memcpy(&ty, p + 2, 2);
                    memcpy(&ttile, p + 5, 2);
                    const int tplane = p[4];
                    const auto own = mpMap->mNetOwnTiles.find((Uint32(tplane) << 28) | (Uint32(ty) << 14) | Uint32(tx));
                    if (own != mpMap->mNetOwnTiles.end())   // Paso BRG1
                    {
                        if (int(SDL_GetTicks() - own->second) < ownWait)
                            continue;
                        mpMap->mNetOwnTiles.erase(own);
                    }
                    if (tplane == 2)   // Paso K4-75b
                    {
                        if (tx >= mpMap->m_width || ty >= mpMap->m_height)
                            continue;
                        const Uint16 now = (Uint16)mpMap->getPlaneDataAt(2, tx << CSF, ty << CSF);
                        auto m = std::find_if(marks.begin(), marks.end(),
                                              [tx, ty](const NetMark &a) { return a.x == tx && a.y == ty; });
                        if (m == marks.end())
                            m = marks.insert(marks.end(), NetMark{tx, ty, now, 0});
                        if (now != ttile && (m->at == 0 || SDL_GetTicks() - m->at > 1500))
                        {
                            mpMap->setInfoTile({Uint32(tx), Uint32(ty)}, ttile);
                            m->seen = ttile;
                        }
                        continue;
                    }
                    if (tplane == 1 && ttile != 0 && mpMap->at(tx, ty, 1) == 0 && K4Items_JustTook(tx, ty))
                        continue;   // Paso ITM1: we have just taken it and the server did not know yet
                    if (tplane <= 1 && mpMap->at(tx, ty, tplane) != ttile)
                        mpMap->setTile(tx, ty, ttile, true, tplane);
                }
            }
        }

        for (auto &obj : mObjectPtr)
        {
            auto *player = dynamic_cast<galaxy::CPlayerBase*>(obj.get());
            if (player == nullptr)
                continue;
            const int i = player->getPlayerIdx();
            if (i == mySlot)
            {
                player->m_camera.mFreeze = false;   // Paso SPC1: we were watching and now we play
                // Paso K4-29e: no lives left: we are a spectator, the camera follows a living friend
                // (JUMP = watch the next one). We play again in the next level.
                const bool spectating = (myLevel != 0 && i >= 0 && i < (int)mInventoryVec.size() &&
                    mInventoryVec[i].Item.m_lifes < 0 && (NetTest_GetPlayerFlags(i) & 1));  // Paso K4-29f: the server says we are dead
                if (!spectating)
                {
                    sNetSpecFollow = -1;
                    sNetSpecFree = false;
                }
                if (spectating)
                {
                    // Paso K4-29l: like Keen 1: RIGHT/LEFT = next/previous living friend,
                    // free camera key (Controls > Misc) = free camera moved with the 4 arrows
                    const Uint8 *keys = SDL_GetKeyboardState(nullptr);
                    static bool prevRight = false, prevLeft = false;
                    const bool right = keys[SDL_SCANCODE_RIGHT] != 0 || gInput.getRawPadCommand(0, IC_RIGHT);
                    const bool left  = keys[SDL_SCANCODE_LEFT]  != 0 || gInput.getRawPadCommand(0, IC_LEFT);
                    const bool up    = keys[SDL_SCANCODE_UP]    != 0 || gInput.getRawPadCommand(0, IC_UP);
                    const bool down  = keys[SDL_SCANCODE_DOWN]  != 0 || gInput.getRawPadCommand(0, IC_DOWN);
                    int step = 0;
                    if (right && !prevRight) step = 1;    // only at the moment it is pressed
                    if (left && !prevLeft)   step = -1;
                    prevRight = right;
                    prevLeft = left;

                    // The living friends we can watch (dead or hidden ones are skipped)
                    std::vector<galaxy::CPlayerBase*> alive;
                    for (auto &o2 : mObjectPtr)
                    {
                        auto *p2 = dynamic_cast<galaxy::CPlayerBase*>(o2.get());
                        if (p2 == nullptr || p2 == player)
                            continue;
                        const int k = p2->getPlayerIdx();
                        if (k >= 0 && k < 8 && (NetTest_GetPlayerFlags(k) & 3) == 0)
                            alive.push_back(p2);
                    }
                    galaxy::CPlayerBase *target = nullptr;
                    if (!alive.empty())
                    {
                        int cur = 0;   // the friend we watch now (the first one if he died)
                        for (size_t a = 0; a < alive.size(); a++)
                            if (alive[a]->getPlayerIdx() == sNetSpecFollow)
                                cur = (int)a;
                        if (!sNetSpecFree && step != 0)
                            cur = (cur + step + (int)alive.size()) % (int)alive.size();
                        target = alive[cur];
                        sNetSpecFollow = target->getPlayerIdx();
                    }

                    if (Input_TakeFreeCamPress())
                    {
                        sNetSpecFree = !sNetSpecFree;
                        const galaxy::CPlayerBase *from = target ? target : player;   // start where we look now
                        sNetSpecFreeX = from->getXPosition();
                        sNetSpecFreeY = from->getYPosition();
                    }

                    if (sNetSpecFree)
                    {
                        const int speed = 150;   // how fast the free camera moves (like Keen 1)
                        if (left)  sNetSpecFreeX -= speed;
                        if (right) sNetSpecFreeX += speed;
                        if (up)    sNetSpecFreeY -= speed;
                        if (down)  sNetSpecFreeY += speed;
                        const int maxX = (int)(mpMap->m_width << CSF);   // do not leave the map
                        const int maxY = (int)(mpMap->m_height << CSF);
                        sNetSpecFreeX = std::max(0, std::min(sNetSpecFreeX, maxX));
                        sNetSpecFreeY = std::max(0, std::min(sNetSpecFreeY, maxY));
                        player->m_camera.setPosition(GsVec2D<int>(sNetSpecFreeX, sNetSpecFreeY));
                        NetTest_SetSpectatorCamera(sNetSpecFreeX, sNetSpecFreeY);   // Paso K4-30b: tell the server where we look
                    }
                    else if (target != nullptr)
                        player->m_camera.setPosition(GsVec2D<int>(target->getXPosition(), target->getYPosition()));
                    continue;   // a spectator sends no position
                }

                // Paso K6-1: the rocket or the satellite carries us: we go where the server says
                {
                    static bool wasCarried = false;
                    const bool carried = myLevel == 0 && (NetTest_GetPlayerFlags(i) & 8) && i >= 0 && i < 8;
                    if (i >= 0 && i < 8)
                        gWMCarried[i] = carried ? 1 : 0;
                    int cx, cy, cs, cd;
                    if (carried && NetTest_GetPosition(myLevel, i, cx, cy, cs, cd))
                    {
                        const int gx = cx - player->getXPosition();
                        const int gy = cy - player->getYPosition();
                        const bool isFar = std::abs(gx) > 2048 || std::abs(gy) > 2048;
                        player->solid = false;
                        player->moveToForce(GsVec2D<int>(cx - (isFar ? 0 : gx / 2), cy - (isFar ? 0 : gy / 2)));
                        if (isFar)
                            player->m_camera.setPosition(GsVec2D<int>(cx, cy));
                        player->dontdraw = (cs == BLANKSPRITE);
                        if (cs != BLANKSPRITE)
                            player->mSpriteIdx = cs;
                        wasCarried = true;
                        NetTest_SetMyPosition(player->getXPosition(), player->getYPosition(), cs, player->xDirection);
                        continue;
                    }
                    if (wasCarried)
                    {
                        wasCarried = false;       // we arrived: stand exactly where the server put us
                        player->solid = true;
                        player->dontdraw = false;
                        if (NetTest_GetPosition(myLevel, i, cx, cy, cs, cd))
                            player->moveToForce(GsVec2D<int>(cx, cy));
                    }
                }

                // Paso K4-28c: we came into this level without passing the world map with the server
                if (myLevel == 0)
                    sNetSawWorldMap = true;
                else if (!DEATHMATCH && !sNetSawWorldMap && !sNetJoinDone && player->exists && !player->mDying && !player->mIsDead)
                {
                    static int joinFrames = 0;
                    if (++joinFrames > 30)   // half a second in the level first
                    {
                        joinFrames = 0;
                        sNetJoinDone = true;  // only once (even if no friend is found)
                        for (int k = 0; k < 8; k++)
                        {
                            int fx, fy, fs, fd;
                            if (k == mySlot || (NetTest_GetPlayerFlags(k) & 1) || !NetTest_IsSlotActive(k) ||
                                !NetTest_GetPosition(myLevel, k, fx, fy, fs, fd))
                                continue;
                            const GsVec2D<int> pos(fx, fy);
                            player->moveToForce(pos);
                            player->m_camera.setPosition(pos);
                            sNetJoinGraceUntil = SDL_GetTicks() + 3000;  // let the server move its copy too
                            NetTest_SendJoinedNear(k);
                            gLogging.textOut(FONTCOLORS::GREEN, "[NET] K4 joined late: next to player "
                                             + std::to_string(k + 1) + "\n");
                            break;
                        }
                    }
                }

                // Paso K4-12a: our PC decides where our Keen is. Only a big move by the
                // server (revive, teleport) that lasts more than 1 second is followed.
                static int farFrames = 0;
                int sx, sy, ss, sd;
                if (!NetTest_IsServerFresh())
                    farFrames = 0;   // Paso K4-68d: the connection is cut: do not go back to an old position
                else if (NetTest_GetPosition(myLevel, i, sx, sy, ss, sd))
                {
                    int dx = sx - player->getXPosition();
                    int dy = sy - player->getYPosition();
                    if (dx < 0) dx = -dx;
                    if (dy < 0) dy = -dy;
                    farFrames = (dx > 4096 || dy > 4096) ? farFrames + 1 : 0;  // more than 16 tiles away
                    // 1.0.1: Deathmatch: our Keen is outside the map: go back inside right now
                    if (DEATHMATCH && player->exists && !player->mDying &&
                        isOutsideMap(player->getXPosition(), player->getYPosition()) && !isOutsideMap(sx, sy))
                    {
                        farFrames = 0;
                        player->moveToForce(GsVec2D<int>(sx, sy));
                        player->m_camera.setPosition(GsVec2D<int>(sx, sy));
                    }
                    if (farFrames > 60 && SDL_GetTicks() > sNetJoinGraceUntil)  // Paso K4-28c: not right after joining late
                    {
                        farFrames = 0;
                        player->moveToForce(GsVec2D<int>(sx, sy));
                        if (myLevel == 0)
                            player->m_camera.setPosition(GsVec2D<int>(sx, sy));   // Paso K5-2a
                    }
                }
                // Paso K4-17b: the server revived us: come back to life where the server says.
                // 1.0.1: also if our PC still shows us dying. If the server already said "dead" and now it says "alive",
                // it is true at once. If it never said "dead", wait a little: that news may still be on its way.
                {
                    static Uint32 downSince = 0;
                    static bool serverSaidDead = false;
                    const Uint32 now = SDL_GetTicks();
                    if (player->exists && !player->mDying && !player->mIsDead)
                    {
                        downSince = 0;
                        serverSaidDead = false;
                    }
                    else
                    {
                        if (downSince == 0)
                            downSince = now;
                        if (NetTest_GetPlayerFlags(i) & 1)
                            serverSaidDead = true;
                    }
                    int rx, ry, rs, rd;
                    if (downSince != 0 && now - downSince > (serverSaidDead ? 300u : 1500u) &&
                        !(NetTest_GetPlayerFlags(i) & 1) &&
                        NetTest_GetPosition(myLevel, i, rx, ry, rs, rd))
                    {
                        downSince = 0;
                        serverSaidDead = false;
                        gLogging.textOut(FONTCOLORS::GREEN, "[NET] K4 revive CLIENT\n");  // Test K4-17
                        // Paso K4-17e: revive our own Keen right here
                        const GsVec2D<int> pos(rx, ry);
                        player->moveToForce(pos);
                        player->m_camera.setPosition(pos);
                        player->mIsDead = false;
                        player->mDying = false;
                        player->resetMainVars();
                        player->xDirection = (rd < 0) ? -1 : 1;   // Paso K4-48d1c: never look "nowhere" (0)
                        player->setAction(0);
                        player->m_camera.allowLead(i);
                        player->blockedd = 1;
                        player->exists = true;
                        player->dontdraw = false;
                        NetDM_StartShield(i);   // Paso K4-48d2
                    }
                }
                // Paso K4-14: only the server decides if an enemy killed us
                if ((NetTest_GetPlayerFlags(i) & 3) == 1 && player->exists && !player->mDying && !player->mIsDead)  // Paso K4-16 + K4-28g: not when "waiting"
                    player->kill(true);

                if (player->exists && !player->mDying)  // Paso K4-17f: do not send our corpse position
                {
                    NetTest_SetMyPosition(player->getXPosition(), player->getYPosition(),
                                          (myLevel == 0 && player->dontdraw) ? BLANKSPRITE   // Paso K5-2a: inside a lift
                                                                             : player->mSpriteIdx, player->xDirection);
                    int plat, offX, offY;   // Paso K4-75b: and the platform we ride
                    if (Ride_Find(mObjectPtr, player, plat, offX, offY))
                        NetTest_SetMyRide(plat, offX, offY);
                }
                NetDM_ApplyBlink(player, i);   // Paso K4-48d2b: my own Keen blinks too
                continue;  // our own Keen moves by itself
            }
                        // Paso K4-29a: Client: the server hid this Keen (nobody plays it now): hide it here too
            {
                static bool sHiddenHere[8] = {false};
                if (i >= 0 && i < 8)
                {
                    if (NetTest_GetPlayerFlags(i) & 2)
                    {
                        player->dontdraw = true;
                        sHiddenHere[i] = true;
                        continue;
                    }
                    if (sHiddenHere[i])          // somebody plays it again: show it
                    {
                        player->dontdraw = false;
                        sHiddenHere[i] = false;
                    }
                }
            }
            int x, y, sprite, dir;
            if (i < 0 || i >= 8 || !NetTest_GetPosition(myLevel, i, x, y, sprite, dir))
                continue;

            // Paso K4-75b: he rides a platform: put him at the same place of OUR platform
            galaxy::CPlatform *ridePlat = nullptr;
            {
                int plat, offX, offY;
                if (NetTest_GetRide(i, plat, offX, offY) &&
                    (ridePlat = Ride_Get(mObjectPtr, plat)) != nullptr)
                {
                    x = ridePlat->getXPosition() + offX;
                    y = ridePlat->getYPosition() + offY;
                }
            }

            // Paso K4-11: glide to the server's position (like Keen 1, pasos 162-164)
            static int tgtX[8], tgtY[8], velX[8], velY[8], drawX[8], drawY[8];
            static int waitFrames[8] = {0};
            static bool smoothOk[8] = {false};
            static int smoothLevel = -1;
            if (smoothLevel != myLevel)
            {
                smoothLevel = myLevel;           // new level: start fresh
                for (int k = 0; k < 8; k++)
                    smoothOk[k] = false;
            }
            const bool dying = (NetTest_GetPlayerFlags(i) & 1) != 0;

            if (!smoothOk[i] || x != tgtX[i] || y != tgtY[i])
            {
                // New position from the server: remember how fast it is moving
                const int frames = waitFrames[i] + 1;
                velX[i] = (x - tgtX[i]) / frames;
                velY[i] = (y - tgtY[i]) / frames;
                if (!smoothOk[i] || velX[i] > 512 || velX[i] < -512 || velY[i] > 512 || velY[i] < -512)
                    velX[i] = velY[i] = 0;       // a huge jump is not real movement
                tgtX[i] = x;
                tgtY[i] = y;
                waitFrames[i] = 0;
            }
            else if (waitFrames[i] == 0)
                waitFrames[i] = 1;               // nothing new: maybe lost, keep it moving 1 frame
            else
                velX[i] = velY[i] = 0;           // still nothing: it really stopped

            const int goalX = tgtX[i] + velX[i] * waitFrames[i];
            const int goalY = tgtY[i] + velY[i] * waitFrames[i];
            const int gdx = goalX - drawX[i];
            const int gdy = goalY - drawY[i];
            if (!smoothOk[i] || dying || gdx > 2048 || gdx < -2048 || gdy > 2048 || gdy < -2048)
            {
                drawX[i] = goalX;                // far away or dying: jump straight there
                drawY[i] = goalY;
                smoothOk[i] = true;
            }
            else
            {
                // less than 2 pixels away: land exactly; otherwise cover half the distance
                if (gdx > -64 && gdx < 64) drawX[i] = goalX; else drawX[i] += gdx / 2;
                if (gdy > -64 && gdy < 64) drawY[i] = goalY; else drawY[i] += gdy / 2;
            }
                        // Paso K4-55c: our copy of this Keen died here (a pit, spikes...) but the server says he is alive:
            // bring the copy back, or he would stay invisible in our window
            {
                static int aliveFrames[8] = {0};
                aliveFrames[i] = dying ? 0 : aliveFrames[i] + 1;
                if (aliveFrames[i] > 15 &&   // wait 1/4 of a second: maybe the news of his death is on its way
                    (!player->exists || player->mDying || player->mIsDead))
                {
                    aliveFrames[i] = 0;
                    player->mIsDead = false;
                    player->mDying = false;
                    player->resetMainVars();
                    player->setAction(0);
                    player->blockedd = 1;
                    player->exists = true;
                    player->dontdraw = false;
                    gLogging.textOut(FONTCOLORS::GREEN, "[NET] K4 friend is back: player " + std::to_string(i + 1) + "\n");
                }
            }
            player->moveToForce(GsVec2D<int>(drawX[i], drawY[i]));
            if (myLevel == 0)
                player->dontdraw = (sprite == BLANKSPRITE);   // Paso K5-2a: he travels inside a lift
            if (sprite != BLANKSPRITE)
                player->mSpriteIdx = sprite;   // same drawing as on the server
            player->xDirection = dir;      // looking the same way
            Ride_Attach(ridePlat, player);   // Paso K4-75b

            // Paso K4-49f: a dead Keen that stopped moving is already gone on the server: hide it here too
            {
                static int stillFrames[8] = {0};
                static int lastX[8] = {0}, lastY[8] = {0};
                static bool hiddenDead[8] = {false};
                if (dying && x == lastX[i] && y == lastY[i])
                    stillFrames[i]++;
                else
                    stillFrames[i] = 0;
                lastX[i] = x;
                lastY[i] = y;
                if (dying && stillFrames[i] > 20)   // about 1/3 of a second without moving
                {
                    player->dontdraw = true;
                    hiddenDead[i] = true;
                    continue;
                }
                if (hiddenDead[i])                  // alive again: show it
                {
                    player->dontdraw = false;
                    hiddenDead[i] = false;
                }
            }
            NetDM_ApplyBlink(player, i);   // Paso K4-48d2b
        }
    }
}

void CMapPlayGalaxy::render()
{
    auto &vidDrv = gVideoDriver;
    vidDrv.blitScrollSurfaces();

    // Paso K4-55b: TEAMS: while we draw, every Keen wears its team's colour (8 = RED, 9 = BLUE)
    std::vector<std::pair<galaxy::CPlayerBase*, int>> realColours;
    if (DEATHMATCH && gTeams)
    {
        for (auto &obj : mObjectPtr)
        {
            if (auto *p = dynamic_cast<galaxy::CPlayerBase*>(obj.get()))
            {
                const int real = p->getSpriteVariantIdx();
                if (NetKeen_HasCharacter(real))
                    continue;   // Paso K4-67d: a NetKeen character is already painted in its team's colour
                realColours.push_back(std::make_pair(p, real));
                p->setSpriteVariantId(8 + (NetTest_GetPlayerTeam(real) == 1 ? 1 : 0));
            }
        }
    }

    // Draw all the sprites without player
    // The player sprites are drawn at the end (Reverse order of drawing)
    galaxy::CPlayerBase* player[8] = {nullptr};  // Paso K4-7: room for 8 players (was only 4)

    int pIt = 0;
    auto objVecSize = mObjectPtr.size();
    for( int ctr = 0 ; ctr < int(objVecSize)  ; ctr++)
    {
        auto &obj = mObjectPtr[objVecSize-ctr-1];

        if( galaxy::CPlayerBase* curplayer = dynamic_cast<galaxy::CPlayerBase*>(obj.get()) )
        {
            player[pIt] = curplayer;
            pIt++;
            continue;
        }

        if(obj->honorPriority )
            obj->draw();
    }

    for(int i=0 ; i<pIt ; i++)
    {
        // Paso K4-60c4: Deathmatch: flash white when this Keen loses health (works on clients too)
        static int sLastHealth[8] = {0};
        const int who = player[i]->getPlayerIdx();
        if (DEATHMATCH && who >= 0 && who < 8)
        {
            if (gHudHealth[who] < sLastHealth[who] && !player[i]->mDying)
                player[i]->blink(10);   // about 10 frames of white
            sLastHealth[who] = gHudHealth[who];
        // Paso K4-64b: double damage: a white flash twice per second, like Keen 1
            if (SDL_GetTicks() < gDoubleUntil[who] && !player[i]->mDying && (SDL_GetTicks() % 500) < 40)
                player[i]->blink(6);
        }
        player[i]->draw();
    }
    
    // Paso K4-13b: Client: draw the server's enemies, shots and items
    if (NetTest_GetServerLevel() == mpMap->getLevel())
    {
        const int count = NetTest_GetEnemyCount(mpMap->getLevel());
        const auto scroll = mpMap->getMainScrollCoords();
        const SDL_Rect gameres = gVideoDriver.getGameResolution().SDLRect();
        // Paso K4-68a2 + K4-68b: draw my own shots and bombs in the same way as the server's ones
        for (auto &obj : mObjectPtr)
        {
            if (!obj->exists)
                continue;
            auto *bomb = dynamic_cast<galaxy::CBomb*>(obj.get());
            if (bomb == nullptr && dynamic_cast<galaxy::CBullet*>(obj.get()) == nullptr)
                continue;
            const int owner = bomb ? bomb->getThrower() : int(obj->getSpriteVariantIdx());
            const int var = bomb ? 0 : owner;   // bombs have only one colour
            const int sprite = int(obj->mSpriteIdx);
            if (owner != NetTest_GetMySlot() || sprite < 0 || sprite >= int(gGraphics.getSpriteVec(var).size()))
                continue;
            GsSprite &spr = gGraphics.getSprite(var, sprite);
            const int sx = (int(obj->getXPosition()) >> STC) - scroll.x + spr.getXOffset();
            const int sy = (int(obj->getYPosition()) >> STC) - scroll.y + spr.getYOffset();
            if (spr.empty() || sx + spr.getWidth() < 0 || sy + spr.getHeight() < 0 || sx > gameres.w || sy > gameres.h)
                continue;   // off the screen
            spr.drawSprite(sx, sy, spr.getWidth(), spr.getHeight());
        }
        for (int k = 0; k < count; k++)
        {
            int x, y, sprite, flags;
            NetTest_GetEnemy(k, x, y, sprite, flags);
            const int owner = (flags >> 2) & 7;
            const int var = (flags & 128) ? 0 : owner;   // Paso K4-68b: bombs have only one colour
            if ((flags & 2) || !(flags & 1) || sprite < 0 ||   // Paso K4-27a: platforms are not drawn twice
                sprite >= int(gGraphics.getSpriteVec(var).size()))
                continue;
            // Paso K4-68a: my own shots are already flying here: do not draw the late copy of the server
            if ((flags & 32) && var == NetTest_GetMySlot() &&
                ((flags & 64) ? NearMyImpact(x, y) : (SDL_GetTicks() - sMyShotSeen < 1500)))
                continue;
            // Paso K4-68b: the same with my own bombs
            if ((flags & 128) && owner == NetTest_GetMySlot() &&
                ((flags & 64) ? NearMyBlast(x, y) : (SDL_GetTicks() - sMyBombSeen < 1500)))
                continue;
            GsSprite &spr = gGraphics.getSprite(var, sprite);
            if (spr.empty())
                continue;
            const int sx = (x >> STC) - scroll.x + spr.getXOffset();
            const int sy = (y >> STC) - scroll.y + spr.getYOffset();
            if (sx + spr.getWidth() < 0 || sy + spr.getHeight() < 0 || sx > gameres.w || sy > gameres.h)
                continue;   // off the screen
            spr.drawSprite(sx, sy, spr.getWidth(), spr.getHeight());
        }
    }
    

    // RenderShake Effect
    mpMap->renderShaking();

    // Draw foregroundtiles here!
    mpMap->_drawForegroundTiles();

    for( auto obj=mObjectPtr.rbegin() ;
         obj!=mObjectPtr.rend() ; obj++ )
    {
        if(!(*obj)->honorPriority)
            (*obj)->draw();
    }

    // Paso K4-55b: the Keens are drawn: give everybody the real number back
    for (auto &rc : realColours)
        rc.first->setSpriteVariantId(rc.second);

    // Paso K4-25d: names over the other Keens (online games only)
    {
        auto &Font = gGraphics.getFontLegacy(0);
        const Uint32 oldColor = Font.getFGColor();
        GsWeakSurface weak(gVideoDriver.getBlitSurface());
        SDL_Surface *screen = gVideoDriver.getBlitSurface();
        Font.setupColor(weak.mapRGB(255, 255, 255));
        const auto scroll = mpMap->getMainScrollCoords();
        const int rowH = Font.getPixelTextHeight();
        SDL_Rect used[8];   // Paso K4-34: where we already drew a name this frame
        int usedN = 0;
        for (int i = 0; i < pIt && sShowNames; i++)   // Paso K4-75a: only if the NAMES option is on
        {
            galaxy::CPlayerBase *p = player[i];
            const int idx = p->getSpriteVariantIdx();
            const bool onPlatform = p->pSupportedbyobject != nullptr;   // Paso K4-75b: the platform draws him, but he is there
            if (!p->exists || (p->dontdraw && !onPlatform) || idx == CCamera::getLead() ||
                NetTest_GetPlayerPing(idx) < 0)
                continue;
            const std::string name = NetTest_GetPlayerName(idx);
            if (name.empty())
                continue;
            const int w = (int)Font.calcPixelTextWidth(name);
            const int x = (p->getXMidPos() >> STC) - scroll.x - w / 2;
            int y = (p->getYUpPos() >> STC) - scroll.y - rowH - 3;
            // Paso K4-34: if this name covers one we already drew, move it up until it is free
            bool moved = true;
            while (moved)
            {
                moved = false;
                for (int u = 0; u < usedN; u++)
                {
                    if (x - 2 < used[u].x + used[u].w && used[u].x < x + w + 2 &&
                        y - 1 < used[u].y + used[u].h && used[u].y < y + rowH)
                    {
                        y = used[u].y - rowH - 2;   // just above the other name
                        moved = true;
                    }
                }
            }
            SDL_Rect strip;  // Black strip behind the letters, so they can be read
            strip.x = x - 2;
            strip.y = y - 1;
            strip.w = (Uint16)(w + 4);
            strip.h = (Uint16)(rowH + 1);
            SDL_FillRect(screen, &strip, SDL_MapRGB(screen->format, 0, 0, 0));
            if (usedN < 8)
                used[usedN++] = strip;   // Paso K4-34: remember this place
            Font.drawFont(weak, name, x, y, false);
        }
        // Paso K4-29f: spectator: say whom we watch, at the bottom of the screen
        if (sNetSpecFollow >= 0 || sNetSpecFree)
        {
            const std::string txt = sNetSpecFree ? std::string("FREE CAMERA - F: BACK")
                : "WATCHING " + NetTest_GetPlayerName(sNetSpecFollow) + " - ARROWS: CHANGE";   // Paso K4-29l
            const int w = (int)Font.calcPixelTextWidth(txt);
            const SDL_Rect gameres = gVideoDriver.getGameResolution().SDLRect();
            const int x = (gameres.w - w) / 2;
            const int y = gameres.h - rowH - 4;
            SDL_Rect strip;
            strip.x = x - 2;
            strip.y = y - 1;
            strip.w = (Uint16)(w + 4);
            strip.h = (Uint16)(rowH + 1);
            SDL_FillRect(screen, &strip, SDL_MapRGB(screen->format, 0, 0, 0));
            Font.drawFont(weak, txt, x, y, false);
        }
        Font.setupColor(oldColor);
    }

    if( Opt_ShowHUD() )   // Paso OPT2: online always
    {
        for(auto &inv : mInventoryVec)
        {
            inv.drawHUD();
        }
    }

}


// Saved GameState stuff for that individual map

void CMapPlayGalaxy::operator>>(CSaveGameController &savedGame)
{
    const Uint16 level = mpMap->getLevel();
    savedGame.encodeData( level );

    std::vector< std::shared_ptr<CGalaxySpriteObject> > filteredObjects;

    // let's filter the Foe out that won't do any good!
    for( auto &it : mObjectPtr )
    {
        if( it->mFoeID != 0 )
        {
            filteredObjects.push_back( it );
        }
    }

    const size_t size = filteredObjects.size();

    // save the number of objects on screen
    savedGame.encodeData(size);

    for( auto &it : filteredObjects )
    {
        // save all the objects states
        int newYpos = it->getYPosition();
        int newXpos = it->getXPosition();

        savedGame.encodeData( it->mFoeID );
        savedGame.encodeData( newXpos );
        savedGame.encodeData( newYpos );
        savedGame.encodeData( it->mIsDead );
        savedGame.encodeData( it->onscreen );
        savedGame.encodeData( it->hasbeenonscreen );
        savedGame.encodeData( it->exists );
        savedGame.encodeData( it->blockedd );
        savedGame.encodeData( it->blockedu );
        savedGame.encodeData( it->blockedl );
        savedGame.encodeData( it->blockedr );
        savedGame.encodeData( it->xDirection );
        savedGame.encodeData( it->yDirection );
        savedGame.encodeData( it->mHealthPoints );
        savedGame.encodeData( it->canbezapped );
        savedGame.encodeData( it->cansupportplayer );
        savedGame.encodeData( it->inhibitfall );
        savedGame.encodeData( it->honorPriority );
        savedGame.encodeData( it->mSpriteIdx );
        savedGame.encodeData( it->m_ActionNumber );
        it->serialize(savedGame);
    }

    // Save the map_data as it is left
    savedGame.encodeData(mpMap->m_width);
    savedGame.encodeData(mpMap->m_height);

    const Uint32 mapSize = mpMap->m_width*mpMap->m_height*sizeof(word);

    savedGame.addData( reinterpret_cast<gs_byte*>(mpMap->getBackgroundData()), mapSize );
    savedGame.addData( reinterpret_cast<gs_byte*>(mpMap->getForegroundData()), mapSize );
    savedGame.addData( reinterpret_cast<gs_byte*>(mpMap->getInfoData()), mapSize );
}



// This is for loading the game
bool CMapPlayGalaxy::operator<<(CSaveGameController &savedGame)
{
    Uint16 level;
    savedGame.decodeData( level );

    std::unique_ptr<galaxy::CMapLoaderGalaxy> mapLoader;
    const auto episode = gBehaviorEngine.getEpisode();

    mpMap.reset(new CMap());

    if(episode == 4)
    {
        mapLoader.reset( new galaxy::CMapLoaderGalaxyEp4( mObjectPtr, mInventoryVec) );
    }
    else if(episode == 5)
    {
        mapLoader.reset( new galaxy::CMapLoaderGalaxyEp5( mObjectPtr, mInventoryVec) );
    }
    else if(episode == 6)
    {
        mapLoader.reset( new galaxy::CMapLoaderGalaxyEp6( mObjectPtr, mInventoryVec, gBehaviorEngine.isDemo()) );
    }
    else
    {
        gLogging.textOut("Error loading the file. This game is not supported!");
        return false;
    }

    // Load the World map level.
    mapLoader->loadMap( mpMap, level );

    // Load the Background Music
    gMusicPlayer.stop();

    if( !galaxy::loadLevelMusic(level) )
    {
        gLogging.textOut("Warning: The music cannot be played. Check that all the files have been correctly copied!");
    }
    else
    {
        mCurMusicTrack = gMusicPlayer.getCurTrack();
        gMusicPlayer.play();
    }


    // load the number of objects on screen
    Uint32 size;
    Uint32 x, y;
    Uint16 foeID;
    uint16_t actionNumber;
    savedGame.decodeData(size);

    // Now load the previously created objects

    if(!mObjectPtr.empty())
        mObjectPtr.clear();

    mpMap->mNumFuses = 0;
    mpMap->mFuseInLevel = false;

    for( Uint32 i=0 ; i<size ; i++ )
    {
        savedGame.decodeData(foeID);
        savedGame.decodeData(x);
        savedGame.decodeData(y);

        auto pNewfoe = mapLoader->addFoe(mpMap, foeID, x, y);

        if(!pNewfoe)
        {
            pNewfoe.reset(new CGalaxySpriteObject(mpMap, foeID, x, y, 0));
        }

        savedGame.decodeData( pNewfoe->mIsDead );
        savedGame.decodeData( pNewfoe->onscreen );
        savedGame.decodeData( pNewfoe->hasbeenonscreen );
        savedGame.decodeData( pNewfoe->exists );
        savedGame.decodeData( pNewfoe->blockedd );
        savedGame.decodeData( pNewfoe->blockedu );
        savedGame.decodeData( pNewfoe->blockedl );
        savedGame.decodeData( pNewfoe->blockedr );
        savedGame.decodeData( pNewfoe->xDirection );
        savedGame.decodeData( pNewfoe->yDirection );
        savedGame.decodeData( pNewfoe->mHealthPoints );
        savedGame.decodeData( pNewfoe->canbezapped );
        savedGame.decodeData( pNewfoe->cansupportplayer );
        savedGame.decodeData( pNewfoe->inhibitfall );
        savedGame.decodeData( pNewfoe->honorPriority );
        savedGame.decodeData( pNewfoe->mSpriteIdx );
        savedGame.decodeData( actionNumber );
        pNewfoe->deserialize(savedGame);

        if(pNewfoe->exists)
        {
            pNewfoe->setActionForce(actionNumber);
            std::shared_ptr<CGalaxySpriteObject> newFoe(pNewfoe);
            mObjectPtr.push_back(newFoe);
        }
    }

    // Save the map_data as it is left
    savedGame.decodeData(mpMap->m_width);
    savedGame.decodeData(mpMap->m_height);

    savedGame.readDataBlock( reinterpret_cast<gs_byte*>(mpMap->getBackgroundData()) );
    savedGame.readDataBlock( reinterpret_cast<gs_byte*>(mpMap->getForegroundData()) );
    savedGame.readDataBlock( reinterpret_cast<gs_byte*>(mpMap->getInfoData()) );

    if( mpMap->m_width * mpMap->m_height > 0 )
    {
        mpMap->drawAll();
    }

    return true;
}


// Saves the level using the Savegamecontroller in XML.
void CMapPlayGalaxy::operator>>(GsKit::ptree &levelNode)
{
    // Coding here
    const Uint16 level = mpMap->getLevel();
    levelNode.put("level", level);

    std::vector< std::shared_ptr<CGalaxySpriteObject> > filteredObjects;

    // let's filter the Foe out that won't do any good, by having an invalid foe id
    for( auto &it : mObjectPtr )
    {
        if( it->mFoeID == 0 ) continue;
        filteredObjects.push_back( it );
    }

    const size_t size = filteredObjects.size();

    // save the number of objects on screen
    levelNode.put("NumSprites", size);

    for( auto &it : filteredObjects )
    {
        auto &spriteNode = levelNode.add("Sprite", "");

        // save all the objects states
        const auto newYpos = it->getYPosition();
        const auto newXpos = it->getXPosition();

        spriteNode.put("<xmlattr>.id", it->mFoeID);
        spriteNode.put("<xmlattr>.variant", it->getSpriteVariantIdx());
        spriteNode.put("<xmlattr>.x", newXpos);
        spriteNode.put("<xmlattr>.y", newYpos);

        spriteNode.put("dead", it->mIsDead);
        spriteNode.put("onscreen", it->onscreen);
        spriteNode.put("hasbeenonscreen", it->hasbeenonscreen);
        spriteNode.put("exists", it->exists);
        spriteNode.put("blockedd", it->blockedd);
        spriteNode.put("blockedu", it->blockedu);
        spriteNode.put("blockedl", it->blockedl);
        spriteNode.put("blockedr", it->blockedr);
        spriteNode.put("xDirection", it->xDirection);
        spriteNode.put("yDirection", it->yDirection);
        spriteNode.put("health", (int)it->mHealthPoints);
        spriteNode.put("canbezapped", it->canbezapped);
        spriteNode.put("cansupportplayer", it->cansupportplayer);
        spriteNode.put("inhibitfall", it->inhibitfall);
        spriteNode.put("honorPriority", it->honorPriority);
        spriteNode.put("spritePic", it->mSpriteIdx);
        spriteNode.put("Actionumber", it->m_ActionNumber);
        it->serialize(spriteNode);
    }

    // Save the map_data as it is left
    {
        auto &mapNode = levelNode.put("Map", "");
        mapNode.put("width", mpMap->m_width);
        mapNode.put("height", mpMap->m_height);

        const Uint32 mapSize = mpMap->m_width*mpMap->m_height*sizeof(word);

        const std::string b64textBG   = base64Encode( reinterpret_cast<gs_byte*>(mpMap->getBackgroundData()), mapSize);
        const std::string b64textFG   = base64Encode( reinterpret_cast<gs_byte*>(mpMap->getForegroundData()), mapSize);
        const std::string b64textInfo = base64Encode( reinterpret_cast<gs_byte*>(mpMap->getInfoData()), mapSize);

        mapNode.put("bgdata", b64textBG);
        mapNode.put("fgdata", b64textFG);
        mapNode.put("infodata", b64textInfo);
    }
}

// This is for loading the game
void CMapPlayGalaxy::operator<<(GsKit::ptree &levelNode)
{
    int level = levelNode.get<int>("level", 0);

    init();

    std::unique_ptr<galaxy::CMapLoaderGalaxy> mapLoader;
    const unsigned int episode = gBehaviorEngine.getEpisode();

    if(episode == 4)
    {
        mapLoader.reset( new galaxy::CMapLoaderGalaxyEp4( mObjectPtr, mInventoryVec) );
    }
    else if(episode == 5)
    {
        mapLoader.reset( new galaxy::CMapLoaderGalaxyEp5( mObjectPtr, mInventoryVec) );
    }
    else if(episode == 6)
    {
        mapLoader.reset( new galaxy::CMapLoaderGalaxyEp6( mObjectPtr, mInventoryVec, gBehaviorEngine.isDemo() ) );
    }
    else
    {
        gLogging.textOut("Error loading the file. This game is not supported!");
        return;
    }

    // Load the World map level.
    mapLoader->loadMap( mpMap, level );

    gMusicPlayer.stop();

    // Prepare to load the Background Music
    if( !galaxy::loadLevelMusic(level) )
    {
        gLogging.textOut("Warning: The music cannot be played. "
                         "Check that all the files have been correctly copied!");
    }
    else
    {
        mCurMusicTrack = gMusicPlayer.getCurTrack();
        gMusicPlayer.play();
    }

    // load the number of objects on screen
    Uint16 foeID;

    // Now load the previously created objects
    if(!mObjectPtr.empty())
        mObjectPtr.clear();

    mapLoader->resetNumLoadedPlayers();

    mpMap->mNumFuses = 0;
    mpMap->mFuseInLevel = false;

    gLogging << "Restoring sprite states." << CLogFile::endl;

    for( auto &levelItem : levelNode )
    {
        if(levelItem.first != "Sprite")
            continue;

        auto &spriteNode = levelItem.second;

        foeID = spriteNode.get<int>("<xmlattr>.id");
        int sprVarID = spriteNode.get<int>("<xmlattr>.variant", 0);
        const auto x = spriteNode.get<int>("<xmlattr>.x", 0);
        const auto y = spriteNode.get<int>("<xmlattr>.y", 0);

        if(x < 0 || y < 0)
        {
            gLogging << "Warning: Ignoring Position (" << x << ","
                     << y << ") of foe " << foeID << "." << CLogFile::endl;

            continue;
        }

        auto pNewfoe = mapLoader->addFoe(mpMap, foeID, x, y);

        if(pNewfoe == nullptr)
        {
            gLogging << "Warning: Creating Dummy object of unknown type(" << x << ","
                     << y << ") of foe " << foeID << ". For some reason your savestate has it." << CLogFile::endl;

            pNewfoe.reset(new CGalaxySpriteObject(mpMap, foeID, x, y, sprVarID));
        }

        pNewfoe->mIsDead = spriteNode.get<bool>("dead", false);
        pNewfoe->onscreen = spriteNode.get<bool>("onscreen", false);
        pNewfoe->hasbeenonscreen = spriteNode.get<bool>("hasbeenonscreen", false);
        pNewfoe->exists = spriteNode.get<bool>("exists", false);
        pNewfoe->blockedd = spriteNode.get<bool>("blockedd", false);
        pNewfoe->blockedu = spriteNode.get<bool>("blockedu", false);
        pNewfoe->blockedl = spriteNode.get<bool>("blockedl", false);
        pNewfoe->blockedr = spriteNode.get<bool>("blockedr", false);
        pNewfoe->xDirection = spriteNode.get<int>("xDirection", 0);
        pNewfoe->yDirection = spriteNode.get<int>("yDirection", 0);
        pNewfoe->mHealthPoints = spriteNode.get<int>("health", 1);
        pNewfoe->canbezapped = spriteNode.get<bool>("canbezapped", false);
        pNewfoe->cansupportplayer = spriteNode.get<bool>("cansupportplayer", false);
        pNewfoe->inhibitfall = spriteNode.get<bool>("inhibitfall", false);
        pNewfoe->honorPriority = spriteNode.get<bool>("honorPriority", false);
        pNewfoe->mSpriteIdx = spriteNode.get<int>("spritePic", 1);
        const Uint16 actionNumber = spriteNode.get<int>("Actionumber", 1);
        pNewfoe->deserialize(spriteNode);

        if(pNewfoe->exists)
        {
            pNewfoe->setActionForce(actionNumber);
            mObjectPtr.push_back(pNewfoe);
        }
    }

    gLogging << "Restoring World Map status." << CLogFile::endl;

    // Save the map_data as it is left
    {
        auto &mapNode = levelNode.get_child("Map");
        mpMap->m_width = mapNode.get<int>("width");
        mpMap->m_height = mapNode.get<int>("height");

        const std::string b64textBG   = mapNode.get<std::string>("bgdata");
        const std::string b64textFG   = mapNode.get<std::string>("fgdata");
        const std::string b64textInfo = mapNode.get<std::string>("infodata");

        base64Decode(reinterpret_cast<gs_byte*>
                     (mpMap->getBackgroundData()), b64textBG);
        base64Decode(reinterpret_cast<gs_byte*>
                     (mpMap->getForegroundData()), b64textFG);
        base64Decode(reinterpret_cast<gs_byte*>
                     (mpMap->getInfoData()), b64textInfo);
    }

    if( mpMap->m_width * mpMap->m_height > 0 )
    {
        mpMap->drawAll();
    }
}


