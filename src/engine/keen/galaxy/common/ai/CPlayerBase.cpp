/*
 * CPlayerBase.cpp
 *
 *  Created on: 19.06.2011
 *      Author: gerstrong
 */

#include "CPlayerBase.h"
#include "CItemEffect.h"
#include "CSpriteItem.h"
#include "CBullet.h"
#include <base/CInput.h>
#include <base/video/CVideoDriver.h>
#include <base/audio/Audio.h>
#include <engine/core/CBehaviorEngine.h>
#include <fileio/KeenFiles.h>
#include <base/GsLogging.h>  // Test K4-17
int NetTest_GetServerLevel();  // Test K4-17: lives in NetTest.cpp (-1 if we are not a client)
#include "../../common/dialog/CMessageBoxBitmapGalaxy.h"
int NetTest_GetServerLevel();        // Paso K4-33: lives in NetTest.cpp
int NetTest_GetServerStartResult();  // Paso K4-33
int NetTest_GetMySlot();             // Paso K4-33
bool NetDM_IsShielded(int idx);      // Paso K4-48d2: lives in CMapPlayGalaxy.cpp
bool Cheat_God(int p);               // Paso K4-44b: lives in NetTest.cpp
bool Opt_Run();                  // Paso RUN1: lives in NetTest.cpp
bool NetTest_IsOnline();         // Paso RUN1: lives in NetTest.cpp
bool Opt_TwoButtonFire(int p);   // Paso OPT1: lives in NetTest.cpp
bool Opt_MyStick(int p, int command, bool negative, int &value);   // Paso OPT1
// Paso K4-59b: Deathmatch: point items give health instead of points. False = not Deathmatch (give the points)
#include "engine/keen/vorticon/ai/DMConfig.h"
#include <algorithm>
extern bool DEATHMATCH;
extern int gHudHealth[8];   // lives in CHUD.cpp
bool K4_HealItem(int idx, int points)
{
    if (!DEATHMATCH)
        return false;
    if (idx < 0 || idx >= 8 || NetTest_GetServerLevel() >= 0 || gHudHealth[idx] <= 0)
        return true;   // a client only waits for the server's number; a dead Keen is not healed
    const int heal = (points >= 5000) ? DM_HEAL_ITEM10
                   : (points >= 2000) ? DM_HEAL_2000
                   : (points >= 1000) ? DM_HEAL_ITEM9
                   : (points >= 500)  ? DM_HEAL_ITEM6
                   : (points >= 200)  ? DM_HEAL_ITEM8 : DM_HEAL_ITEM7;
    gHudHealth[idx] = std::min(DM_HEALTH_MAX + 0, gHudHealth[idx] + heal);
    return true;
}

// Paso K4-57b: Deathmatch: picked-up items come back after a while (the RESPAWN option)
#include <vector>
#include <SDL.h>
extern bool DEATHMATCH;
extern int gItemRespawnMs;   // lives in CPlayerItems.cpp (0 = never)
struct K4RespawnItem { int level; bool isSprite; int x, y, pic; Uint16 foe; int sprVar; Uint32 when; };
static std::vector<K4RespawnItem> sK4Items;

// Paso K4-61a: special laser of each player: 0 = normal, 1 = triple, 2 = rapid; and how many special shots are left
int gK4LaserType[8] = {0};
int gK4LaserShots[8] = {0};

// Server or local game: remember an item that was just picked up
void K4Items_Save(int level, bool isSprite, int x, int y, int pic, int foe, int sprVar)
{
    // Paso K4-77c: the gems always come back (1 minute, like NetKeen, if RESPAWN is off)
    const bool isGem = isSprite && foe >= 57 && foe <= 60;
    const int waitMs = (isGem && gItemRespawnMs <= 0) ? 60000 : gItemRespawnMs;
    if (!DEATHMATCH || waitMs <= 0 || NetTest_GetServerLevel() >= 0)
        return;
    for (auto &it : sK4Items)
        if (it.level == level && it.isSprite == isSprite && it.x == x && it.y == y)
            return;   // already in the list
    sK4Items.push_back({level, isSprite, x, y, pic, (Uint16)foe, sprVar,
                        SDL_GetTicks() + (Uint32)waitMs});
}

// A new game: forget the list
void K4Items_Clear()
{
    sK4Items.clear();
}

// Paso ITM1: Server: a block item was taken or came back: tell the clients now, do not wait for the next list
bool gK4TellTiles = false;

// Paso ITM1: Client: block items that our own Keen took a moment ago.
// The list of the server may be older than that and would show them again for an instant
struct K4TakenBlock { int x, y; Uint32 at; };
static std::vector<K4TakenBlock> sK4Taken;
bool K4Items_JustTook(const int x, const int y)   // CMapPlayGalaxy.cpp asks this
{
    const Uint32 now = SDL_GetTicks();
    sK4Taken.erase(std::remove_if(sK4Taken.begin(), sK4Taken.end(),
                                  [now](const K4TakenBlock &t) { return now - t.at > 1000; }), sK4Taken.end());
    for (const auto &t : sK4Taken)
        if (t.x == x && t.y == y)
            return true;
    return false;
}
static void K4Items_BlockTaken(const int x, const int y)
{
    if (NetTest_GetServerLevel() >= 0)
        sK4Taken.push_back({x, y, SDL_GetTicks()});
    else
        gK4TellTiles = true;
}

// Every frame: put back the items whose time has come
void K4Items_Update(std::shared_ptr<CMap> map)
{
    static Uint32 lastRun = 0;
    const Uint32 now = SDL_GetTicks();
    const Uint32 gap = now - lastRun;
    if (lastRun != 0 && gap > 500)   // the game was paused: the items wait too
        for (auto &it : sK4Items)
            it.when += gap;
    lastRun = now;

    for (size_t k = 0; k < sK4Items.size(); )
    {
        const K4RespawnItem it = sK4Items[k];
        if (it.level == map->getLevel() && now < it.when)
        {
            k++;
            continue;
        }
        sK4Items.erase(sK4Items.begin() + k);
        if (it.level != map->getLevel())
            continue;   // from another level: just forget it
        if (it.isSprite)
            spawnObj(new galaxy::CSpriteItem(map, it.foe, it.x, it.y, it.pic, it.sprVar));
        else if (map->at(it.x, it.y, 1) == 0)
        {
            map->setTile(it.x, it.y, it.pic, true, 1);
            gK4TellTiles = true;   // Paso ITM1
        }
        gLogging.textOut(FONTCOLORS::GREEN, "[ITEM] K4 item is back\n");
    }
}

namespace galaxy {

const int CPlayerBase::mEpisodeActionNumMap[3][NUM_KEEN_ACTIONS] =
{
        // Episode 4
        {
                0,  // A_KEEN_STAND
                1,  // A_KEEN_ON_PLAT
                1,  // A_KEEN_BORED
                2,  // A_KEEN_QUESTION
                8,  // A_KEEN_MOON
                11, // A_KEEN_BOOK_OPEN
                15, // A_KEEN_BOOK_READ
                18, // A_KEEN_BOOK_CLOSE
                21, // A_KEEN_LOOKUP
                23, // A_KEEN_LOOKDOWN
                26, // A_KEEN_ACTION_1
                27, // A_KEEN_ACTION_2
                28, // A_KEEN_ACTION_3
                29, // A_KEEN_DIE
                30, // A_KEEN_DIE_ALT
                33, // A_KEEN_SHOOT
                35, // A_KEEN_SHOOT_UP
                37, // A_KEEN_ACTION_4
                40, // A_KEEN_SLIDE
                41, // A_KEEN_ENTER_DOOR
                46, // A_KEEN_POLE
                47, // A_KEEN_POLE_CLIMB
                50, // A_KEEN_POLE_SLIDE
                54, // A_KEEN_POLE_SHOOT
                56, // A_KEEN_POLE_SHOOTUP
                58, // A_KEEN_POLE_SHOOTDOWN
                60, // A_KEEN_RUN
                64, // A_KEEN_POGO_START
                65, // A_KEEN_POGO_UP
                66, // A_KEEN_POGO_HIGH
                67, // A_KEEN_JUMP
                68, // A_KEEN_JUMP_DOWN
                69, // A_KEEN_FALL
                71, // A_KEEN_JUMP_SHOOT
                74, // A_KEEN_JUMP_SHOOTUP
                77, // A_KEEN_JUMP_SHOOTDOWN
                80, // A_KEEN_HANG
                82, // A_KEEN_CLIMB
                94  // A_KEEN_RIDING_ON_FOOT
        },

        // Episode 5
        {
                0,  // A_KEEN_STAND
                1,  // A_KEEN_ON_PLAT
                2,  // A_KEEN_BORED
                3,  // A_KEEN_QUESTION
                8,  // A_KEEN_MOON
                11, // A_KEEN_BOOK_OPEN
                15, // A_KEEN_BOOK_READ
                18, // A_KEEN_BOOK_CLOSE
                19, // A_KEEN_LOOKUP
                21, // A_KEEN_LOOKDOWN
                26, // A_KEEN_ACTION_1
                27, // A_KEEN_ACTION_2
                28, // A_KEEN_ACTION_3
                27, // A_KEEN_DIE
                28, // A_KEEN_DIE_ALT
                29, // A_KEEN_SHOOT
                31, // A_KEEN_SHOOT_UP
                37, // A_KEEN_ACTION_4
                36, // A_KEEN_SLIDE
                39, // A_KEEN_ENTER_DOOR
                45, // A_KEEN_POLE
                46, // A_KEEN_POLE_CLIMB
                49, // A_KEEN_POLE_SLIDE
                53, // A_KEEN_POLE_SHOOT
                55, // A_KEEN_POLE_SHOOTUP
                57, // A_KEEN_POLE_SHOOTDOWN
                59, // A_KEEN_RUN
                63, // A_KEEN_POGO_START
                64, // A_KEEN_POGO_UP
                65, // A_KEEN_POGO_HIGH
                66, // A_KEEN_JUMP
                67, // A_KEEN_JUMP_DOWN
                68, // A_KEEN_FALL
                70, // A_KEEN_JUMP_SHOOT
                73, // A_KEEN_JUMP_SHOOTUP
                76, // A_KEEN_JUMP_SHOOTDOWN
                79, // A_KEEN_HANG
                81  // A_KEEN_CLIMB
        },

        // Episode 6
        {
                0,  // A_KEEN_STAND
                1,  // A_KEEN_ON_PLAT
                1,  // A_KEEN_BORED
                2,  // A_KEEN_QUESTION
                8,  // A_KEEN_MOON
                8,  // A_KEEN_BOOK_OPEN
                15, // A_KEEN_BOOK_READ
                16, // A_KEEN_BOOK_CLOSE
                18, // A_KEEN_LOOKUP
                20, // A_KEEN_LOOKDOWN
                23, // A_KEEN_ACTION_1
                24, // A_KEEN_ACTION_2
                25, // A_KEEN_ACTION_3
                26, // A_KEEN_DIE
                27, // A_KEEN_DIE_ALT
                28, // A_KEEN_SHOOT
                30, // A_KEEN_SHOOT_UP
                32, // A_KEEN_SLIDE_INTO_DOOR
                34, // A_KEEN_SLIDE
                36, // A_KEEN_ENTER_DOOR
                41, // A_KEEN_POLE
                42, // A_KEEN_POLE_CLIMB
                45, // A_KEEN_POLE_SLIDE
                49, // A_KEEN_POLE_SHOOT
                51, // A_KEEN_POLE_SHOOTUP
                53, // A_KEEN_POLE_SHOOTDOWN
                55, // A_KEEN_RUN
                59, // A_KEEN_POGO_START
                60, // A_KEEN_POGO_UP
                61, // A_KEEN_POGO_HIGH
                62, // A_KEEN_JUMP
                63, // A_KEEN_JUMP_DOWN
                64, // A_KEEN_FALL
                68, // A_KEEN_JUMP_SHOOT
                71, // A_KEEN_JUMP_SHOOTUP
                74, // A_KEEN_JUMP_SHOOTDOWN
                75, // A_KEEN_HANG
                77, // A_KEEN_CLIMB
                0,  // A_KEEN_RIDING_ON_FOOT (Unused)
                0   // A_KEEN_STUNNED (Unused)
        }

        // Keen Dreams
        //{}
};

CPlayerBase::
CPlayerBase(std::shared_ptr<CMap> pMap,
            const Uint16 foeID,
            Uint32 x,
            Uint32 y,
            direction_t facedir,
            CInventory &l_Inventory,
            const int playerIdx,
            const int spriteVar) :
    CGalaxySpriteObject(pMap, foeID, x, y, spriteVar),
    m_Inventory(l_Inventory),
    m_camera(pMap,x,y,this),
    mPlayerNum(playerIdx),
    mPlayerCtrlNum(playerIdx)
{
    mPlayerIdx = playerIdx;
    mActionMap[A_KEEN_DIE] = &CPlayerBase::processDying;
    mActionMap[A_KEEN_DIE_ALT] = &CPlayerBase::processDying;

    m_walktimer = 0;
    m_timer = 0;
    mDying = false;
    xDirection = facedir;

    mPlaycontrol.fill(0);
    m_camera.setPosition(m_Pos);

    mpMap->calcVisibleArea();

    mpMap->refreshVisibleArea();

    const auto fullFName = JoinPaths(gKeenFiles.gameDir, "player.lua");
    mLua.loadFile(fullFName);
}





// Processes the exiting of the player. Here all default cases are held
void CPlayerBase::processExiting()
{
    Uint32 x = getXMidPos();
    Uint32 y = getYMidPos();
    
    // Paso K4-67b: Deathmatch: the sides of the map are walls, nobody leaves the level
    if (DEATHMATCH)
    {
        const int leftEdge = 2<<CSF;
        const int rightEdge = int(mpMap->m_width-2)<<CSF;
        if (int(x) < leftEdge)
            moveToForce(getXPosition() + (leftEdge - int(x)), getYPosition());
        else if (int(x) > rightEdge)
            moveToForce(getXPosition() - (int(x) - rightEdge), getYPosition());
        return;
    }
    
    if( (((mpMap->m_width-2)<<CSF) < x || (2<<CSF) > x)  || ((2<<CSF) > y) )
      // If player leaves boundary, except for the lower part, which death
    {
        gMusicPlayer.stop();

        gEffectController.setupEffect(new CDimDark(8));

        auto evExit = new EventExitLevel(mpMap->getLevel(),
                                         true, false, mPlayerIdx);
        evExit->playSound = true;
        gEventManager.add( evExit );
        m_Inventory.Item.m_gem.clear();
        mExitTouched = true;
    }
}



void CPlayerBase::getAnotherLife(const int lc_x, const int lc_y, const bool display, const bool alt)
{
    m_Inventory.Item.m_lifes++;
    playSound( GameSound::EXTRA_LIFE );
    if(display)
    {
        const int ep = gBehaviorEngine.getEpisode();
        const int id = alt ? 12 : 10;
        CItemEffect *lifeUp = new CItemEffect(mpMap, 0, lc_x<<CSF, lc_y<<CSF, got_sprite_item_pics[ep-4][id], FADEOUT);
        gEventManager.add( new EventSpawnObject( lifeUp ) );
    }
}



void CPlayerBase::pumpEvent(const std::shared_ptr<CEvent> &evPtr)
{
    CGalaxySpriteObject::pumpEvent(evPtr);
    m_camera.pumpEvent(evPtr);
}


void CPlayerBase::processCamera()
{
    auto &relVisBlend = gVideoDriver.mpVideoEngine->mRelativeBlendVisGameArea;

    relVisBlend = 0;

    const auto &optModern = gBehaviorEngine.mOptions[GameOption::MODERN];

    if (optModern.value)
    {
        relVisBlend.pos = {scrx-16, scry-32};
        relVisBlend.dim = {48, 64};
    }

    m_camera.process();
    m_camera.processEvents();
}

bool CPlayerBase::calcVisibility()
{
    return true;
}


void CPlayerBase::moveOtherPlayersTo(const GsVec2D<int> &target)
{
// Paso K4-59c: online (or in Deathmatch) everybody has his own screen: only the Keen in the door travels
    if (DEATHMATCH || NetTest_GetServerLevel() >= 0 || NetTest_GetServerStartResult() == 1)
        return;
    gEventManager.add( new EventMoveAllPlayersBut(this->getPlayerIdx(), target) );
}


void CPlayerBase::processInput()
{
    // If player has the camlead, he can also reassign the input
    // by pressing Shift+Number
    // Paso RUN1: not online: there Shift is the RUN key and every player has his own keyboard
    if(mPlayerNum == m_camera.getLead() && gBehaviorEngine.numPlayers() > 1 && !NetTest_IsOnline())
    {
        if(gInput.getHoldedKey(KSHIFT))
        {
            if(gInput.getPressedKey(KNUM1)) mPlayerCtrlNum = 0;
            if(gInput.getPressedKey(KNUM2)) mPlayerCtrlNum = 1;
            if(gInput.getPressedKey(KNUM3)) mPlayerCtrlNum = 2;
            if(gInput.getPressedKey(KNUM4)) mPlayerCtrlNum = 3;
        }
    }


    // Entry for every player
    mPlaycontrol[PA_X] = 0;
    mPlaycontrol[PA_Y] = 0;

    const auto isAnalog = gInput.isAnalog(mPlayerCtrlNum);

    const int maxMotionVal = 100;

    auto procAnalogMovements = [&](const int player,
                                   const int command,
                                   const int maxVal) -> int
    {
        int myStick = 0;
        if(Opt_MyStick(player, command, (maxVal<0), myStick))
            return myStick;   // Paso OPT1: online
        if(!isAnalog || !gInput.isJoystickAssgmnt(player, command) )
            return maxVal;

        return gInput.getJoyValue(player, command, (maxVal<0) );
    };

    if(gInput.getHoldedCommand(mPlayerCtrlNum, IC_LEFT))
    {
        const int newval = procAnalogMovements(mPlayerCtrlNum,
                                               IC_LEFT, -maxMotionVal);
        mPlaycontrol[PA_X] += newval;
    }
    else if(gInput.getHoldedCommand(mPlayerCtrlNum, IC_RIGHT))
    {
        const int newval = procAnalogMovements(mPlayerCtrlNum,
                                               IC_RIGHT, maxMotionVal);
        mPlaycontrol[PA_X] += newval;
    }

    if(gInput.getHoldedCommand(mPlayerCtrlNum, IC_DOWN))
    {
        const int newval = procAnalogMovements(mPlayerCtrlNum,
                                               IC_DOWN, maxMotionVal);
        mPlaycontrol[PA_Y] += newval;
    }

    else if(gInput.getHoldedCommand(mPlayerCtrlNum, IC_UP))
    {
        const int newval = procAnalogMovements(mPlayerCtrlNum,
                                               IC_UP, -maxMotionVal);
        mPlaycontrol[PA_Y] += newval;
    }

    if(gInput.getHoldedCommand(mPlayerCtrlNum, IC_UPPERLEFT))
    {
        mPlaycontrol[PA_X] -= maxMotionVal;
        mPlaycontrol[PA_Y] -= maxMotionVal;
    }
    else if(gInput.getHoldedCommand(mPlayerCtrlNum, IC_UPPERRIGHT))
    {
        mPlaycontrol[PA_X] += maxMotionVal;
        mPlaycontrol[PA_Y] -= maxMotionVal;
    }
    else if(gInput.getHoldedCommand(mPlayerCtrlNum, IC_LOWERLEFT))
    {
        mPlaycontrol[PA_X] -= maxMotionVal;
        mPlaycontrol[PA_Y] += maxMotionVal;
    }
    else if(gInput.getHoldedCommand(mPlayerCtrlNum, IC_LOWERRIGHT))
    {
        mPlaycontrol[PA_X] += maxMotionVal;
        mPlaycontrol[PA_Y] += maxMotionVal;
    }

    mPlaycontrol[PA_JUMP] =
            gInput.getHoldedCommand(mPlayerCtrlNum, IC_JUMP) ? 1 : 0;
    mPlaycontrol[PA_POGO] =
            gInput.getHoldedCommand(mPlayerCtrlNum, IC_POGO) ? 1 : 0;

    mPlaycontrol[PA_RUN]  =
            (Opt_Run() && gInput.getHoldedCommand(mPlayerCtrlNum, IC_RUN)) ? 1 : 0;   // Paso RUN1

    // The possibility to charge jumps.
    // This is mainly used for the pogo. it is limited to 50
    if( mPlaycontrol[PA_JUMP] > 50) mPlaycontrol[PA_JUMP] = 50;

    // Two button firing process
    if(Opt_TwoButtonFire(mPlayerCtrlNum))
    {
        if(mPlaycontrol[PA_JUMP] && mPlaycontrol[PA_POGO])
        {
            mPlaycontrol[PA_FIRE] = 1;
            mPlaycontrol[PA_JUMP] = 0;
            mPlaycontrol[PA_POGO] = 0;
        }
        else if(mPlaycontrol[PA_FIRE])
        {
            mPlaycontrol[PA_FIRE] = 0;
            mPlaycontrol[PA_JUMP] = 0;
            mPlaycontrol[PA_POGO] = 0;
            gInput.flushCommand(IC_JUMP);
            gInput.flushCommand(IC_FIRE);
            gInput.flushCommand(IC_RUN);
            gInput.flushCommand(IC_POGO);
        }

    }
    else
    {
        mPlaycontrol[PA_FIRE] =
                gInput.getHoldedCommand(mPlayerCtrlNum, IC_FIRE) ? 1 : 0;
    }


    //// Special Keyboard Input
    // Quicksave
    if(gInput.getHoldedCommand(mPlayerCtrlNum, IC_QUICKSAVE) &&
       gSaveGameController.isQuickAllowed() )
    {
        gSaveGameController.prepareSaveGameQuick();
        galaxy::showMsg(0, "Quicksaving ...", nullptr, false, "SaveMsg.msg",
                        galaxy::CMessageBoxGalaxy::Alignment::UPPERRIGHT,
                        1000, false);
    }
    if(gInput.getHoldedCommand(mPlayerCtrlNum, IC_QUICKLOAD) )
    {
        if(gSaveGameController.hasQuickloadGame())
        {
            galaxy::showMsg(0, "Quickloading ...", nullptr, false, "LoadMsg.msg",
                            galaxy::CMessageBoxGalaxy::Alignment::UPPERRIGHT,
                            1000, false);
            gSaveGameController.prepareLoadGameQuick();
        }
    }
}






// Process the touching of certain tile, like items and hazards...
void CPlayerBase::processLevelMiscFlagsCheck()
{
    // Item which are taken must go into a data structure
    // animation should also be triggered

    stItemGalaxy &m_Item = m_Inventory.Item;

    int l_x = getXLeftPos();
    int l_y = getYUpPos();
    int l_w = getXRightPos() - getXLeftPos();
    int l_h = getYDownPos() - getYUpPos();


    // Deadly hazards! Here Keen dying routine will be triggered
    // 1.0.1: spikes, fire... also kill with the shield on (the shield is only against players and monsters)
    if(hitdetectWithTilePropertyRect(3, l_x, l_y, l_w, l_h, 2<<STC))
    {
        kill(!Cheat_God(mPlayerIdx));
        return;
    }

    // Another property of the tiles may kill keen, also in god mode
    std::vector<CTileProperties> &Tile = gBehaviorEngine.getTileProperties(1);
    // TODO: Workaround! It seems that the deadly tiles are 17 tiles behind. Not sure, why!
    const int tileIDl = mpMap->getPlaneDataAt(1, l_x, (l_y+l_h)+(1<<STC));
    const int tileIDr = mpMap->getPlaneDataAt(1, l_x+l_w, (l_y+l_h)+(1<<STC));
    if(Tile[tileIDl].bup == 9 && Tile[tileIDr].bup == 9 )
    {
        if(!Cheat_God(mPlayerIdx))
        {
            kill(true);
        }
    }


    // Paso ITM3: a dying Keen flies through the level: he takes nothing any more
    if (mDying || mIsDead)
        return;

    // Paso ITM1: Client: only our own Keen takes the blocks here. The copies of the others (also the hidden ones
    // that nobody uses, waiting at the start of the map) took them again and again: the server says who took what
    if (NetTest_GetServerLevel() >= 0 && mPlayerIdx != NetTest_GetMySlot())
        return;

    if(hitdetectWithTilePropertyRect(4, l_x, l_y, l_w, l_h, 2<<STC))
    {
      int dropanimation_sprite = 215;
      const int ep = gBehaviorEngine.getEpisode();

      if(ep == 5)
      {
        dropanimation_sprite = 225;
      }
      else if(ep == 6)
      {
        dropanimation_sprite = 224;
      }

      const int lc_x = l_x>>CSF;
      const int lc_y = l_y>>CSF;
    K4Items_Save(mpMap->getLevel(), false, lc_x, lc_y, mpMap->at(lc_x, lc_y, 1), 0, 0);   // Paso K4-57b
      mpMap->setTile( lc_x, lc_y, 0, true, 1 );
      K4Items_BlockTaken(lc_x, lc_y);   // Paso ITM1
      CItemEffect *iEffect = new CItemEffect(mpMap, 0, lc_x<<CSF, lc_y<<CSF, dropanimation_sprite, ANIMATE);
      spawnObj( iEffect );
      if (!K4_HealItem(mPlayerIdx, 100))   // Paso K4-77d: Deathmatch: +5 health, like NetKeen
        m_Item.m_drops++;

      if(m_Item.m_drops >= 100)
      {
        m_Inventory.addAchievementTask("Thirsty", 1);
        m_Item.m_drops = 0;
        getAnotherLife(lc_x, lc_y, true, true);
      }

      playSound( GameSound::GET_DROP );
    }


    if(mLua)
    {
        for( Uint32 i=21 ; i<=28 ; i++ )
        {
            if(hitdetectWithTilePropertyRect(i, l_x, l_y, l_w, l_h, 2<<STC))
            {
                int value = 0;
                mLua.runFunctionRetOneInt("defineSlipperyTile",
                                          int(i),
                                          value);

                if(value>0)
                {
                    xinertia = xDirection * 16;
                    moveXDir(xinertia*5);
                    return;
                }
            }
        }
    }

    /// Tile Items (Sprite-Items are handled in the CSpriteItem Class)
    // All the collectable items go from 21 to 28
    for( Uint32 i=21 ; i<=28 ; i++ )
    {
        if(hitdetectWithTilePropertyRect(i, l_x, l_y, l_w, l_h, 2<<STC))
        {
            const int lc_x = l_x>>CSF;
            const int lc_y = l_y>>CSF;
            const int ep = gBehaviorEngine.getEpisode();
            if (i != 27)   // Paso K4-57b: 27 = extra life, it does not come back
                K4Items_Save(mpMap->getLevel(), false, lc_x, lc_y, mpMap->at(lc_x, lc_y, 1), 0, 0);
            mpMap->setTile( lc_x, lc_y, 0, true, 1 );
            K4Items_BlockTaken(lc_x, lc_y);   // Paso ITM1
            spawnObj( new CItemEffect(mpMap, 0, lc_x<<CSF, lc_y<<CSF, got_sprite_item_pics[ep-4][4+i-21], FADEOUT) );
            // Paso K4-59b: Deathmatch: points heal
            static const int itemPoints[6] = {100, 200, 500, 1000, 2000, 5000};
            if (i <= 26 && K4_HealItem(mPlayerIdx, itemPoints[i-21]))
            {
                playSound( GameSound::GET_BONUS );
                continue;
            }
            switch(i)
            {            
            case 21: m_Item.m_points += 100;	playSound( GameSound::GET_BONUS );	break;
            case 22: m_Item.m_points += 200;	playSound( GameSound::GET_BONUS );	break;
            case 23: m_Item.m_points += 500;	playSound( GameSound::GET_BONUS );	break;
            case 24: m_Item.m_points += 1000;	playSound( GameSound::GET_BONUS );	break;
            case 25: m_Item.m_points += 2000;	playSound( GameSound::GET_BONUS );	break;
            case 26: m_Item.m_points += 5000;	playSound( GameSound::GET_BONUS );	break;
            case 27:
                getAnotherLife(lc_x, lc_y, true, false);
                m_Inventory.addAchievementTask("More than life", 100);
                break;
            case 28:
                m_Item.m_bullets += 5;
                if (DEATHMATCH && m_Item.m_bullets > 99)   // Paso K4-69d: the HUD has only 2 digits
                    m_Item.m_bullets = 99;
                playSound( GameSound::GET_AMMO );
                break;
            default: break;
            }

            if(int32_t(m_Item.m_points) >= 50000)
            {
                m_Inventory.addAchievementTask("Still not enough", 50000);
            }

            if(int32_t(m_Item.m_points) >= int32_t(m_Item.m_lifeAt))   // 1.0.1: in Deathmatch it can be below 0
            {
                getAnotherLife(lc_x, lc_y, false, true);
                m_Item.m_lifeAt *= 2;
            }

        }
    }
}



void CPlayerBase::tryToShoot( const GsVec2D<int> &pos, const int xDir, const int yDir )
{
        // Paso K4-61a: Deathmatch: triple laser: three shots that open up; it does not use the normal ammo
    if (DEATHMATCH && mPlayerIdx >= 0 && mPlayerIdx < 8 &&
        gK4LaserType[mPlayerIdx] == 1 && gK4LaserShots[mPlayerIdx] > 0)
    {
        for (int k = -1; k <= 1; k++)
        {
            CBullet *shot = new CBullet(mpMap, 0, pos.x, pos.y, xDir, yDir, mSprVar, k != 0);   // only one makes sound
            shot->setPower(DM_TRIPLE_DAMAGE, k * 20);
            spawnObj(shot);
        }
        if (NetTest_GetServerLevel() < 0)
            gK4LaserShots[mPlayerIdx]--;   // a client waits for the server's number
        mReleasedShot = true;
        return;
    }
    
    // Paso K4-62a: Deathmatch: rapid laser: weaker shots, one after another while FIRE is held
    if (DEATHMATCH && mPlayerIdx >= 0 && mPlayerIdx < 8 &&
        gK4LaserType[mPlayerIdx] == 2 && gK4LaserShots[mPlayerIdx] > 0)
    {
        CBullet *shot = new CBullet(mpMap, 0, pos.x, pos.y, xDir, yDir, mSprVar);
        shot->setPower(DM_RAPID_DAMAGE, 0);
        spawnObj(shot);
        if (NetTest_GetServerLevel() < 0)
            gK4LaserShots[mPlayerIdx]--;   // a client waits for the server's number
        mReleasedShot = true;
        return;
    }

    if(m_Inventory.Item.m_bullets > 0)
    {
        spawnObj(new CBullet(mpMap, 0, pos.x, pos.y, xDir, yDir, mSprVar));

        CPhysicsSettings &Physics = gBehaviorEngine.getPhysicsSettings();
        if(!Physics.player.infiniteAmmo)
            m_Inventory.Item.m_bullets--;

        m_Inventory.addAchievementTask("I'm not Duke!", 1);
    }
    else
    {
        playSound( GameSound::GUN_CLICK );
    }

    mReleasedShot = true;
}


// This new function will setup the sprite based on the Action format
bool CPlayerBase::processActionRoutine()
{
    mEndOfAction = false;
    setActionSprite();

    int h_mov = m_Action.h_anim_move<<1;

    const int pax = mPlaycontrol[PA_X];

    if(pax < 0)
    {
        h_mov = (h_mov*pax) / -100;
    }
    else if(pax > 0)
    {
        h_mov = (h_mov*pax) / 100;
    }

    if( m_Action.movement_param > 0 )
    {
        if(xDirection == LEFT )
            moveLeft( h_mov );
        else if(xDirection == RIGHT )
            moveRight( h_mov );

        if(yDirection == UP)
            moveUp( m_Action.v_anim_move<<1 );
        else if(yDirection == DOWN)
            moveDown( m_Action.v_anim_move<<1 );
    }

    if(mEndOfAction)
        return false;


    // Calculate this timer correctly to the applied LPS value
    if(m_Action.delay)
    {
        if( m_ActionTicker > m_Action.delay )
        {
            if(m_Action.Next_action)
            {
                m_Action.setNextActionFormat();
            }
            else
            {
                mEndOfAction = true;
            }

            m_ActionTicker = 0;
        }

        m_ActionTicker++;
    }

    return !mEndOfAction;
}

void CPlayerBase::guideToTarget(const GsVec2D<int> &speed)
{
    // Check x and y diff
    const int xDiff = mTarget.x - getXMidPos();
    const int yDiff = mTarget.y - getYMidPos();
    const int xAbsDiff = abs(xDiff);
    const int yAbsDiff = abs(yDiff);

    // obtained speed
    GsVec2D<int> obtSpeed = speed;

    while( xAbsDiff < obtSpeed.x )
        obtSpeed.x /= 2;

    while( yAbsDiff < obtSpeed.y )
        obtSpeed.y /= 2;

    // Give the speed its right direction.
    obtSpeed.x *= xDiff;
    obtSpeed.y *= yDiff;
    obtSpeed.x = (xAbsDiff != 0) ? obtSpeed.x / xAbsDiff : 0;
    obtSpeed.y = (yAbsDiff != 0) ? obtSpeed.y / yAbsDiff : 0;

    moveDir(obtSpeed);
}


const int MAX_WALKSOUNDTIMER = 27;

void CPlayerBase::playWalkSound()
{
    // Paso K4-33: online, only our own Keen makes footsteps (not the copies of the other players)
    const bool online = (NetTest_GetServerLevel() >= 0 || NetTest_GetServerStartResult() == 1);
    const int me = (NetTest_GetServerLevel() >= 0) ? NetTest_GetMySlot() : 0;
    if (online && getPlayerIdx() != me)
    {
        m_walktimer++;
        return;
    }
    // Paso K4-33b: footsteps off (a loud beat and a click). Change false to true to hear them again.
    const bool footstepsOn = false;
    if (!footstepsOn)
    {
        m_walktimer++;
        return;
    }
    const int time = m_walktimer % MAX_WALKSOUNDTIMER;

    // Process walk timer. This is only for the walking sound
    if( time == MAX_WALKSOUNDTIMER/3 || time == (2*MAX_WALKSOUNDTIMER)/3 )
        playSound( GameSound::KEEN_WALK );
    else if( time == 0 )
        playSound( GameSound::KEEN_WALK2 );

    m_walktimer++;
}


void CPlayerBase::playSwimSound(const bool moving)
{

    int time = m_walktimer;

    // More frequency of swim sound when Keen is moving to somewhere
    if(moving)
    {
        time %= (MAX_WALKSOUNDTIMER/3);
    }
    else
    {
        time %= (MAX_WALKSOUNDTIMER/2);
    }

    // Process walk timer. This is only for the walking sound
    if( time == 0 )
    {
        playSound( GameSound::KEEN_SWIM );
    }

    m_walktimer++;
}






void CPlayerBase::getEaten()
{
    // Here were prepare Keen to die, setting the action to die
    if(!Cheat_God(mPlayerIdx) && !mDying)
    {
        mDying = true;

        yinertia = 0;
        dontdraw = true;
        solid = false;
        honorPriority = false;
        m_timer = 0;
        playSound( GameSound::KEEN_DIE,
                          SoundPlayMode::PLAY_NORESTART );

        mp_processState = &CPlayerBase::processGetEaten;
    }
}



void CPlayerBase::respawnImportantItem(const int itemId)
{
    int epOffset = 0;
    int itemOffset = 0;

    int episode = gBehaviorEngine.getEpisode();

    if(episode == 4)
    {
        epOffset = 118;
        itemOffset = 57;
    }
    else if(episode == 5)
    {
        epOffset = 122;
        itemOffset = 0x39;

        if(itemId == 4)
        {
            GsVec2D<int> where = mpMap->getSpriteOrigin(105);
            spawnObj( new galaxy::CSpriteItem(mpMap, 0x46, where.x, where.y, 105, 0) );
            return;
        }
    }
    else if(episode == 6)
    {
        epOffset = 118;
        itemOffset = 0x39;
    }

    const Uint32 newsprite = epOffset+2*itemId;

    // Now respawn the item
    GsVec2D<int> where = mpMap->getSpriteOrigin(itemId+itemOffset);
    spawnObj( new galaxy::CSpriteItem(mpMap, itemId+itemOffset, where.x, where.y, newsprite, 0) );
}


bool CPlayerBase::touchedBottomOfMap()
{
    int l_x = getXLeftPos();
    int l_y = getYUpPos();
    int l_w = getXRightPos() - getXLeftPos();
    int l_h = getYDownPos() - getYUpPos();

    const int ep = gBehaviorEngine.getEpisode();

    // Some tests will force Keen to death!!
    /*if(ep == 4)
    {
        // In Keen 4 most of the levels have that block and normally can only be touched at some time
        // if in godmode. In that case, we force Keen to die.
        bool bottomTouched = false;

        bottomTouched |= hitdetectWithTile(0x03CD, l_x, l_y, l_w, l_h, 2<<STC);

        if(bottomTouched)
        {
            return true;
        }
    }
    else*/ if(ep == 6)
    {
        // In Keen 6 some levels have that block and normally can only be touched in case
        // if in godmode. In that case, we force Keen to die.
        bool bottomTouched = false;

        bottomTouched |= hitdetectWithTile(0x03F2, l_x, l_y, l_w, l_h, 2<<STC);
        bottomTouched |= hitdetectWithTile(0x03F3, l_x, l_y, l_w, l_h, 2<<STC);

        if(bottomTouched)
        {
            return true;
        }
    }

    return false;
}


void CPlayerBase::processDead()
{
    if(getActionNumber() == A_KEEN_DIE)
    {
        setActionForce(A_KEEN_DIE_ALT);
    }
    else if(getActionNumber() == A_KEEN_DIE_ALT)
    {
        setActionForce(A_KEEN_DIE);
    }



    const int levelObj = mpMap->getLevel();
    const std::string &levelName = mpMap->getLevelName();

    // Paso K4-67e: in Deathmatch the camera waits where this Keen died, it does not go to another player
    if (!DEATHMATCH)
    {
        m_camera.forbidLead(mPlayerNum);
        m_camera.cycleCamlead();
    }
    gEventManager.add( new EventDieKeenPlayer(mPlayerNum,
                                              levelObj, levelName) );
    mIsDead = false;
    mDying = false;
    exists = false;

    // Paso K4-77c: in Deathmatch the gems already come back by themselves
    if(DEATHMATCH)
        m_Inventory.Item.m_gem.clear();
    if(m_Inventory.Item.m_gem.red)
        respawnImportantItem(0);
    if(m_Inventory.Item.m_gem.yellow)
        respawnImportantItem(1);
    if(m_Inventory.Item.m_gem.blue)
        respawnImportantItem(2);
    if(m_Inventory.Item.m_gem.green)
        respawnImportantItem(3);

    if(m_Inventory.Item.m_keycards)
        respawnImportantItem(4);

    m_Inventory.Item.m_gem.clear();
    m_Inventory.Item.m_keycards = 0;
}



const int DIE_FALL_SPEED = 7;
const int DIE_FALL_MAX_INERTIA = 150;
const int DIE_RIGHT_INERTIA = 40;

void CPlayerBase::processDying()
{
    moveYDir(yinertia);
    moveRight(DIE_RIGHT_INERTIA);
    yinertia += DIE_FALL_SPEED;

    if( m_camera.outOfSight() )
    {
        mIsDead = true;
        honorPriority = true;
    }
}




const int DIE_GETEATEN_TIME = 240;

void CPlayerBase::processGetEaten()
{
    if(m_timer >= DIE_GETEATEN_TIME)
    {
        mIsDead = true;
        solid = true;
        honorPriority = true;
        m_timer = 0;
    }
    else
    {
        m_timer++;
    }
}



void CPlayerBase::kill(const bool force,
                       const bool noDieProcess)
{
    if(getActionNumber(A_KEEN_ENTER_DOOR))
        return;
    if(!force && NetDM_IsShielded(mPlayerIdx))   // Paso K4-48d2: shield on: can't die (falling off the map still kills)
        return;

    if(Cheat_God(mPlayerIdx) && !force)
        return;

    gLogging.textOut(FONTCOLORS::RED, std::string(NetTest_GetServerLevel() >= 0 ? "[NET] K4 kill CLIENT" : "[NET] K4 kill SERVER")
                     + ": player " + std::to_string(mPlayerIdx)
                     + (force ? " forced" : "") + (mDying ? " already dying" : "") + "\n");
    const auto firstTime = !mDying;

    // Paso DIE1: the camera of a player who does not have the screen stays where he appeared. Far from there the game
    // thought that he was already out of sight, and he vanished without falling. Now it waits where he died
    if(firstTime && mPlayerIdx != CCamera::getLead())
        m_camera.moveToForce(getPosition());

    mDying = true;
    if(getActionStatus(A_KEEN_DIE))
    {
        setActionForce(A_KEEN_DIE_ALT);
    }
    else
    {
        setActionForce(A_KEEN_DIE);
    }


    if(!noDieProcess)
    {
        if(mp_processState == &CPlayerBase::processDying &&
           (yinertia < 0 && !firstTime))
            return;

        yinertia = -DIE_FALL_MAX_INERTIA;

    }
    else
    {
        mIsDead = true;
    }

    solid = false;
    honorPriority = false;
    playSound( GameSound::KEEN_DIE, SoundPlayMode::PLAY_NORESTART );
}


bool CPlayerBase::checkMapBoundaryR(const int x2)
{
    if( solid && !noclipping && x2 >= (int)((mpMap->m_width-1)<<CSF) )
        return true;

    return false;
}

bool CPlayerBase::checkMapBoundaryL(const int x1)
{
    if( solid && !noclipping && x1 <= (1<<CSF) )
        return true;

    return false;
}

bool CPlayerBase::checkMapBoundaryU(const int y1)
{
    if( y1 <= (1<<CSF) )
        return true;

    return false;
}

void CPlayerBase::push(CGalaxySpriteObject& theObject)
{
    if( mIsDead )
        return;

    int obj_lx = theObject.getXLeftPos();
    int obj_midx = theObject.getXMidPos();
    int obj_rx = theObject.getXRightPos();
    int lx = getXLeftPos();
    int midx = getXMidPos();
    int rx = getXRightPos();

    if( midx < obj_midx )
    {
        moveLeft(rx - obj_lx);
    }

    if( midx > obj_midx )
    {
        moveRight(obj_rx - lx);
    }
}



bool CPlayerBase::getActionStatus(int16_t ActionNumber)
{
    const int epID = gBehaviorEngine.getEpisode()-4;
    const int relOff = mEpisodeActionNumMap[epID][ActionNumber];

    return (m_Action.getActionFormat(m_ActionBaseOffset + 30*relOff));
}


int CPlayerBase::getSpriteIDFromAction(const int16_t ActionNumber)
{
    ActionFormatType action;

    const int epID = gBehaviorEngine.getEpisode()-4;
    const int relOff = mEpisodeActionNumMap[epID][ActionNumber];

    action.setActionFormat(m_ActionBaseOffset + 30*relOff);

    if( xDirection < 0 )
        return action.spriteLeft;
    else
        return action.spriteRight;
}



void CPlayerBase::setActionForce(const size_t ActionNumber)
{
    CGalaxySpriteObject::setActionForce(ActionNumber);

    const int epID = gBehaviorEngine.getEpisode()-4;
    mEndOfAction = false;
    m_ActionNumber = ActionNumber;
    m_Action.setActionFormat(m_ActionBaseOffset + 30*mEpisodeActionNumMap[epID][m_ActionNumber]);


    if(mActionMap.empty())
        return;

    if( mActionMap.find(ActionNumber) != mActionMap.end() )
        mp_processState = mActionMap[ActionNumber];
    else
    {
        mEndOfAction = false;
        m_ActionNumber = mActionMap.begin()->first;
        m_Action.setActionFormat(m_ActionBaseOffset + 30*mEpisodeActionNumMap[epID][m_ActionNumber]);
    }
}



};
