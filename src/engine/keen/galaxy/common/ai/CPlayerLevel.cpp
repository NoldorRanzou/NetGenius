/*
 * CPlayerLevel.cpp
 *
 *  Created on: 06.08.2010
 *      Author: gerstrong
 */

#include "CPlayerLevel.h"
#include "platform/CPlatform.h"
#include "../CGalaxySpriteObject.h"
#include "CSecurityDoor.h"

#include <base/audio/Audio.h>
#include <graphics/CColorMerge.h>

#include <base/CInput.h>
#include <base/GsTimer.h>
#include <base/GsLogging.h>
#include <base/interface/property_tree/property_tree.h>
#include <engine/core/CBehaviorEngine.h>


#include "../dialog/CMessageBoxBitmapGalaxy.h"
// Paso K4-27h: these live in NetTest.cpp
int NetTest_GetServerLevel();
int NetTest_GetMySlot();
int NetTest_GetPlayerPing(int slot);
bool NetTest_IsDedicated();   // Paso K4-69b: lives in NetTest.cpp
void NetWM_IJump(int milliseconds);   // 1.0.1: lives in CMapPlayGalaxy.cpp
void NetTest_SendGemPlaced(int tx, int ty);
int NetTest_GetServerStartResult();   // Paso K4-59c3: 1 = we are hosting
#include "CBullet.h"                  // Paso K4-60c1: CBomb
#include <algorithm>                  // Paso K4-78b: std::min, std::max
extern bool DEATHMATCH;               // Paso K4-60c1
extern bool gNetKeenPack;             // Paso K4-76b: true = maps of NetKeen; lives in CEGAGraphicsGalaxy.cpp
extern int gHudBombs[8];              // Paso K4-60c1: bombs of each player; lives in CHUD.cpp

// Paso K4-60c2: the throwing animation of each player
extern int gNetKeenSpriteBase;                   // lives in CEGAGraphicsGalaxy.cpp
static const int THROW_FIRST_PICTURE = 7;        // NK_SPR_THROW in NetKeenGfx.h
enum { THROW_NONE = 0, THROW_GROUND, THROW_AIR, THROW_AIR_DOWN, THROW_POLE, THROW_POLE_DOWN };
bool NetDM_IsShielded(int idx);                  // lives in CMapPlayGalaxy.cpp
int NetTest_GetPlayerFlags(int player);          // lives in NetTest.cpp
static int  sThrowKind[8] = {0};                 // which animation is playing
static int  sThrowTime[8] = {0};                 // frames since it started
static bool sThrowDone[8] = {false};             // the bomb already left the hand
static int  sThrowRealSprite[8] = {0};           // Keen's normal picture
static bool sThrowDrawn[8] = {false};            // the normal picture is replaced right now
static bool sBombHeld[8] = {false};
static int  sLastX[8] = {0};                     // LEFT/RIGHT just before the bomb key (a client's bomb key hides them)
// Paso K4-62a: rapid laser: holding FIRE keeps shooting
extern int gK4LaserType[8];      // lives in CPlayerBase.cpp
extern int gK4LaserShots[8];
static int sRapidTick[8] = {0};
static bool HasRapidLaser(int p)
{
    return DEATHMATCH && p >= 0 && p < 8 && gK4LaserType[p] == 2 && gK4LaserShots[p] > 0;
}
bool Cheat_Jump(int p);     // Paso K4-44b: lives in NetTest.cpp
bool Cheat_Noclip(int p);   // Paso K4-44b: lives in NetTest.cpp

// Paso K4-75g: Server: switches that the clients pressed on their PCs (place in the map); the next Keen presses them here
static std::vector<std::pair<int, int>> sNetSwitches;
void K4Door_Add(int tx, int ty);     // Paso K4-77c: lives in CMapPlayGalaxy.cpp
void NetSwitch_Add(int tx, int ty)   // CMapPlayGalaxy.cpp calls this
{
    sNetSwitches.push_back({tx, ty});
}

// Paso K5-2b: Server: a client opened the door that needs the security card (Keen 5): his copy here does it too
struct NetCardDoor { int slot, tx, ty; };
static std::vector<NetCardDoor> sNetCardDoors;
void NetCard_Add(int slot, int tx, int ty)   // CMapPlayGalaxy.cpp calls this
{
    sNetCardDoors.push_back({slot, tx, ty});
}
void NetCard_Started();                      // lives in CMapPlayGalaxy.cpp
void NetTest_Notice(const std::string& text);   // lives in NetTest.cpp
// Is this Keen only a copy of somebody who plays on another PC?
static bool IsNetCopy(const int idx)
{
    if (NetTest_GetServerLevel() >= 0)
        return idx != NetTest_GetMySlot();
    return (idx != 0 || NetTest_IsDedicated()) && NetTest_GetPlayerPing(idx) >= 0;
}

void NetSwitch_Tell();   // Paso BRG1: lives in CMapPlayGalaxy.cpp

// Paso K6-1: Server: the big switch that is being used now was hit by a client on his PC
static bool sSwitchFromNet = false;

// Paso K4-78b: Deathmatch: while a look key is held the view moves away from our Keen, like in NetKeen
// (two keys together = diagonal). Only the picture on this PC changes: Keen and the network notice nothing.
bool Chat_IsTyping();           // lives in CInput.cpp
bool NetTest_IsSpectator();     // lives in NetTest.cpp
bool NetTest_IsOffline();       // Paso CAM2: lives in NetTest.cpp
bool K4_GetUpDownView();        // Paso CAM3: lives in CMapPlayGalaxy.cpp
bool Opt_AutoGun(int p);   // Paso OPT1: lives in NetTest.cpp
bool Opt_ImpossiblePogo(int p);   // Paso OPT1: lives in NetTest.cpp
bool Opt_SuperPogo(int p);   // Paso OPT1: lives in NetTest.cpp
static int sLookX = 0, sLookY = 0;   // how far the view is from Keen right now
static bool LookKey(int command)
{
    // the keyboard is read directly, because on a client the network moves the normal commands
    return gInput.getRawKeyCommand(0, command) || gInput.getHoldedCommand(0, command);
}
static int LookStep(int now, int target)
{
    const int step = 10 << STC;      // 10 pixels each time: fast
    if (now < target) return std::min(now + step, target);
    return std::max(now - step, target);
}
// Moves the view of our own Keen a bit; any other Keen gets false
static bool LookKeys_Process(int player, bool alive)
{
    // Paso CAM2: not in a local game: everybody shares one screen, so player 1 may not move it alone
    if (NetTest_IsOffline())
        return false;
    const int mySlot = (NetTest_GetServerLevel() >= 0) ? NetTest_GetMySlot() : 0;
    if (!DEATHMATCH || player != mySlot || NetTest_IsDedicated() || NetTest_IsSpectator())
        return false;

    int targetX = 0, targetY = 0;
    if (alive && !Chat_IsTyping())
    {
        if (LookKey(IC_LOOKLEFT))  targetX -= 128 << STC;   // pixels
        if (LookKey(IC_LOOKRIGHT)) targetX += 128 << STC;
        if (LookKey(IC_LOOKUP))    targetY -= 96 << STC;
        if (LookKey(IC_LOOKDOWN))  targetY += 96 << STC;
    }
    sLookX = LookStep(sLookX, targetX);
    sLookY = LookStep(sLookY, targetY);
    return true;
}


namespace galaxy {


//const int MAX_JUMPHEIGHT = 10;
//const int MIN_JUMPHEIGHT = 5;

//const int MAX_POGOHEIGHT = 20;
//const int MIN_POGOHEIGHT = 5;
//const int POGO_SLOWDOWN = 4;

// 48 In K5 Disassemble. Paso POGO2: it was -125, and the bounces with the jump key held were 6.84 blocks high:
// 2 pixels short of a platform 7 blocks above the floor
constexpr int POGO_START_INERTIA = -128;
//const int POGO_START_INERTIA_VERT = -100;
//const int POGO_START_INERTIA_MAX_VERT = -168;
constexpr int POGO_START_INERTIA_IMPOSSIBLE_VERT = -180;
constexpr int POGO_FIRST_PUSH = 6*48*2; // Paso POGO1: 6 * 48 in the original, whose blocks measure half of ours
//const int POGO_INERTIA_HOR_MAX = 64;
//const int POGO_INERTIA_HOR_REACTION = 2;

const int FIRE_RECHARGE_TIME = 5;

// Paso POLE1: on a pole Keen does not move while he fires. NetKeen: 9 + 6 ticks of 1/70 s, here 13 frames of 1/60 s
const int POLE_SHOT_TIME = 13;

const int MAX_POLE_GRAB_TIME = 10;

const int MAX_SCROLL_VIEW = (8<<CSF);

const int BELT_SPEED = 16;

const int STUN_TIME = 30;


CPlayerLevel::CPlayerLevel(std::shared_ptr<CMap> pMap, const Uint16 foeID, Uint32 x, Uint32 y,
                        std::vector< std::shared_ptr<CGalaxySpriteObject> > &ObjectPtrs, direction_t facedir,
                        CInventory &l_Inventory,
                        const size_t offset, const int playerIdx, const int spriteTableIdx) :
CPlayerBase(pMap, foeID, x, y, facedir, l_Inventory, playerIdx, spriteTableIdx),
mObjectPtrs(ObjectPtrs)
{
    mActionMap[A_KEEN_STAND] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processStanding);
    mActionMap[A_KEEN_ON_PLAT] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processStanding);
    mActionMap[A_KEEN_QUESTION] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processStanding);
    mActionMap[A_KEEN_BORED] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processStanding);
    mActionMap[A_KEEN_BOOK_OPEN] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processReadingBook);
    mActionMap[A_KEEN_BOOK_READ] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processReadingBook);
    mActionMap[A_KEEN_BOOK_CLOSE] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processReadingBook);
    mActionMap[A_KEEN_MOON] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processPants);
    mActionMap[A_KEEN_LOOKUP] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processLookingUp);
    mActionMap[A_KEEN_LOOKDOWN] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processLookingDown);
    mActionMap[A_KEEN_SHOOT] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processShootWhileStanding);
    mActionMap[A_KEEN_SHOOT_UP] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processShootWhileStanding);
    mActionMap[A_KEEN_SLIDE] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processSliding);
    mActionMap[A_KEEN_ENTER_DOOR] = static_cast<void (CPlayerBase::*)()>(&CPlayerLevel::processEnterDoor);
    mActionMap[A_KEEN_POLE] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processPoleClimbingSit);
    mActionMap[A_KEEN_POLE_CLIMB] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processPoleClimbingUp);
    mActionMap[A_KEEN_POLE_SLIDE] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processPoleSlidingDown);
    mActionMap[A_KEEN_POLE_SHOOT] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processPoleClimbingSit);
    mActionMap[A_KEEN_POLE_SHOOTUP] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processPoleClimbingUp);
    mActionMap[A_KEEN_POLE_SHOOTDOWN] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processPoleSlidingDown);
    mActionMap[A_KEEN_RUN] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processRunning);
    mActionMap[A_KEEN_POGO_START] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processPogoBounce);
    mActionMap[A_KEEN_POGO_UP] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processPogo);
    mActionMap[A_KEEN_POGO_HIGH] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processPogo);
    mActionMap[A_KEEN_JUMP] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processJumping);
    mActionMap[A_KEEN_JUMP_DOWN] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processJumping);
    mActionMap[A_KEEN_FALL] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processJumping);
    mActionMap[A_KEEN_JUMP_SHOOT] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processJumping);
    mActionMap[A_KEEN_JUMP_SHOOTUP] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processJumping);
    mActionMap[A_KEEN_JUMP_SHOOTDOWN] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processJumping);
    mActionMap[A_KEEN_HANG] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processCliffHanging);
    mActionMap[A_KEEN_CLIMB] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processCliffClimbingUp);
    mActionMap[A_KEEN_STUNNED] = static_cast<void (CPlayerBase::*)()> (&CPlayerLevel::processStunned);

    setupGalaxyObjectOnMap(offset, A_KEEN_STAND);

    performCollisions();
    if(!processActionRoutine())
    {
            exists = false;
    }
}


void
CPlayerLevel::
deserialize(GsKit::ptree &node)
{
  mIsClimbing = node.get<bool>("isClimbing", false);
  mActionState =  KeenState();
}

void
CPlayerLevel::
serialize(GsKit::ptree &node)
{
  node.put("isClimbing", mIsClimbing);
}



bool CPlayerLevel::verifyforPole()
{
    // Timeout before Keen can grab again after he jumped off.
    if ( mPoleGrabTime < MAX_POLE_GRAB_TIME )
    {
        return false;
    }

    mPoleGrabTime = 0;

    auto l_x_r = getXRightPos();
    auto l_x_l = getXLeftPos();
    const int l_y_up = ( getYUpPos() ) + (4<<STC);
    const int l_y_down = ( ( getYDownPos() >> CSF ) + 1 ) << CSF;

    const int yDir = (mPlaycontrol[PA_Y] < 0) ? -1 : 1;

    // Now check if Player has the chance to climb a pole or something similar
    // 1 = this tile is a pole (Property)

    if(yDir == 0) return false;

    const auto firstX = l_x_l-(1<<CSF);
    const auto lastX  = l_x_r+(1<<CSF);
    bool foundPole = false;
    auto xTarget = firstX;

    for(int x = firstX ; x<=lastX ; x+=(1<<CSF))
    {
        if( ( yDir < 0 && hitdetectWithTileProperty(1, x, l_y_up)  ) ||
            ( yDir > 0 && hitdetectWithTileProperty(1, x, l_y_down)  ) )
        {
            // first pole found
            if(!foundPole)
            {
                xTarget = x;
                foundPole = true;
            }
            else // Is there another pole closer to the player?
            {
                const auto xdiffTarget = std::abs(getXMidPos()-xTarget);
                const auto xdiffNewTarget = std::abs(getXMidPos()-x);

                if(xdiffNewTarget<xdiffTarget)
                {
                   xTarget = x;
                }
            }
        }
    }

    if(foundPole)
    {
        cancelAllMoveTasks();

        // Move to the proper X Coordinates, so Keen really grabs it!
        const auto polePosX = (xTarget>>CSF)<<CSF;
        const auto centeredX = polePosX-((1<<CSF)/2);
        moveTo(GsVec2D<int>(centeredX, getYPosition()));

        xinertia = 0;

        //next.x = 0;
        //next.y = 64*yDir;

        // Set Keen in climb mode
        setAction(A_KEEN_POLE);
        mPoleShotTime = 0;   // Paso POLE1
        mIsClimbing = true;
        mClipped = false;
        solid = false;
        return true;
    }

    return false;
}


void CPlayerLevel::makeHimStand()
{
    const auto ep = gBehaviorEngine.getEpisode();
    if(pSupportedbyobject && ep == 5)
        setAction(A_KEEN_ON_PLAT);
    else
        setAction(A_KEEN_STAND);
}


int CPlayerLevel::evalVertPogoInertia()
{
    // If Super Pogo is enabled
    if( Opt_SuperPogo(mPlayerCtrlNum) )
    {
        return POGO_START_INERTIA_IMPOSSIBLE_VERT;
    }
    if( Opt_ImpossiblePogo(mPlayerCtrlNum) )
    {
        // Or if the player triggered the impossible pogo trick
        if(mActionState.jumpIsPressed && mActionState.pogoIsPressed)
        {
            return POGO_START_INERTIA_IMPOSSIBLE_VERT;
        }
    }

    return POGO_START_INERTIA;
}


void CPlayerLevel::processRunning()
{
    prepareToShoot();

    int px = mPlaycontrol[PA_X];
    int py = mPlaycontrol[PA_Y];

    // Most of the walking routine is done by the action script itself

    // Center the view after Keen looked up or down
    centerView();

    // He could stand again, if player doesn't move the dpad
    if( px == 0 )
    {
        makeHimStand();
        yDirection = 0;
        handleInputOnGround();
        return;
    }
    else if( !blockedl && !blockedr )
    {
        playWalkSound();
    }


    if ( py == -1)
    {
        if ( verifyforPole() ) return;
    }
    else if ( py == 1)
    {
        if ( verifyforPole() ) return;
    }


    xDirection = 0;
    if( px < 0 )
    {
        xDirection = -1;
    }
    else if( px > 0 )
    {
        xDirection = 1;
    }


    if (mActionState.jumpIsPressed && !mActionState.jumpWasPressed)
    {
        mActionState.jumpWasPressed = true;

        // If you pressed run, perform a long jump
        if(mPlaycontrol[PA_RUN])
        {
            xinertia = xDirection * 32;
        }
        else
        {
            xinertia = xDirection * 16;
        }

        yinertia = -90;
        /*nextX = */nextY = 0;
        mActionState.jumpTimer = 18;
        mMustHandleSlope = true;
        setAction(A_KEEN_JUMP);
        playSound( GameSound::KEEN_JUMP );
        return;
    }

    if(m_Inventory.Item.m_special.mCanPogo)
    {
        if (mActionState.pogoIsPressed && !mActionState.pogoWasPressed)
        {
            mActionState.pogoWasPressed = true;

            // If you pressed run, perform a long jump
            if(mPlaycontrol[PA_RUN])
            {
                xinertia = xDirection * 32;
            }
            else
            {
                xinertia = xDirection * 16;
            }

            yinertia = evalVertPogoInertia();
            //		nextX = 0;
            mActionState.jumpTimer = 24;
            mMustHandleSlope = true;
            playSound( GameSound::KEEN_POGO );
            setAction(A_KEEN_POGO_START);
            return;
        }
    }


    if (verifyForFalling())
    {
        xinertia = xDirection * 8;
        yinertia = 0;
        setAction(A_KEEN_FALL);

        playSound( GameSound::KEEN_FALL );

        mActionState.jumpTimer = 0;
        mMustHandleSlope = true;
    }
    else if ( (blockedl && xDirection == -1) || (blockedr && xDirection == 1))
    {
        makeHimStand();
        yDirection = 0;
    }

    // Paso K4-27h: online, only the Keen played on this PC places gems
    const int netIdx = getPlayerIdx();
    bool gemHere = true;
    if (NetTest_GetServerLevel() >= 0)
        gemHere = (netIdx == NetTest_GetMySlot());          // client: only my own Keen
    else if ((netIdx != 0 || NetTest_IsDedicated()) && NetTest_GetPlayerPing(netIdx) >= 0)   // Paso K4-69b
        gemHere = false;                                     // server: a client's Keen, that client tells us

    // He could place a gem
    for( Uint32 i=7 ; gemHere && i<=10 ; i++ )
    {
        const int l_x = getXMidPos();
        const int l_y = getYDownPos()-(3<<STC);

        // This will change the gemholder to a holder with the gem
        if( hitdetectWithTileProperty(i, l_x, l_y) )
        {
            stItemGalaxy &m_Item = m_Inventory.Item;

            if(i == 7 && m_Item.m_gem.red > 0)
            {
                m_Item.m_gem.red--;
                m_Inventory.addAchievementTask("Open Sesame!", 1);
            }
            else if(i == 8 && m_Item.m_gem.yellow > 0)
            {
                m_Item.m_gem.yellow--;
                m_Inventory.addAchievementTask("Open Sesame!", 1);
            }
            else if(i == 9 && m_Item.m_gem.blue > 0)
            {
                m_Item.m_gem.blue--;
                m_Inventory.addAchievementTask("Open Sesame!", 1);
            }
            else if(i == 10 && m_Item.m_gem.green > 0)
            {
                m_Item.m_gem.green--;
                m_Inventory.addAchievementTask("Open Sesame!", 1);
            }
            else
                break;
            if (NetTest_GetServerLevel() >= 0)
                NetTest_SendGemPlaced(l_x >> CSF, l_y >> CSF);   // Paso K4-27h: the server must place it too
            else if (DEATHMATCH)
                K4Door_Add(l_x >> CSF, l_y >> CSF);              // Paso K4-77c: a door that closes again
            moveToHorizontal((l_x>>CSF)<<CSF);
            mPlacingGem = true;
            setAction(A_KEEN_SLIDE);
        }
    }

}


void CPlayerLevel::prepareToShoot()
{
    // He could shoot
    if( mPlaycontrol[PA_FIRE] && !m_fire_recharge_time )
    {
        setAction(A_KEEN_SHOOT);
        mReleasedShot = false;
        mp_processState = (void (CPlayerBase::*)()) &CPlayerLevel::processShootWhileStanding;
        m_fire_recharge_time = FIRE_RECHARGE_TIME;
        return;
    }
}

void CPlayerLevel::handleInputOnGround()
{
    int px = mPlaycontrol[PA_X];
    int py = mPlaycontrol[PA_Y];


    if(px)
    {
        setAction(A_KEEN_RUN);
        processRunning();

        //nextX = (xDirection * m_Action.h_anim_move)/4;
        return;
    }

    // Paso K4-77e: DOWN and JUMP at the same time on a hole: go down instead of jumping
    if( py > 0 && mActionState.jumpIsPressed && !mActionState.jumpWasPressed && canFallThroughTile() )
    {
        if(verifyforPole()) return;   // a pole: grab it, as always

        setAction(A_KEEN_LOOKDOWN);
        processLookingDown();
        return;
    }

    if( mActionState.jumpIsPressed && !mActionState.jumpWasPressed)
    {
        mActionState.jumpWasPressed = true;
        xinertia = 0;
        yinertia = -90;
        nextY = 0;
        mActionState.jumpTimer = 18;
        mMustHandleSlope = true;
        setAction(A_KEEN_JUMP);
        playSound( GameSound::KEEN_JUMP );
        return;
    }

    if(m_Inventory.Item.m_special.mCanPogo)
    {
        if( mActionState.pogoIsPressed && !mActionState.pogoWasPressed)
        {
            mActionState.pogoWasPressed = true;
            xinertia = 0;
            yinertia = evalVertPogoInertia();
            setAction(A_KEEN_POGO_START);
            playSound( GameSound::KEEN_POGO );
            nextY = 0;
            mActionState.jumpTimer = 24;
            mMustHandleSlope = true;
            return;
        }
    }

    // He could duck or use the pole
    if( py > 0 )
    {
        if(verifyforPole()) return;

        setAction(A_KEEN_LOOKDOWN);
        return;
    }

    // He could press up and do further actions
    if( py < 0 )
    {
        processPressUp();
    }


}


bool CPlayerLevel::moonTiledetected()
{
    if( gBehaviorEngine.getEpisode() != 4 )
    return false;

    int lx = getXLeftPos()-(1<<STC);
    int ly = getYUpPos()-(1<<STC);
    int lw = getXRightPos()-getXLeftPos()+(2<<STC);
    int lh = getYDownPos()+getYUpPos()+(2<<STC);

    if( hitdetectWithTilePropertyRect(16, lx, ly, lw, lh, 1<<STC) )
    return true;

    return false;
}



/// Keen standing routine
void CPlayerLevel::processStanding()
{
    prepareToShoot();

    verifyFalling();

    int px = mPlaycontrol[PA_X];
    int py = mPlaycontrol[PA_Y];

    if( px || py || mActionState.jumpIsPressed || mActionState.pogoIsPressed )
    {
        user1 = user2 = 0;
        handleInputOnGround();

        return;
    }

    if( getActionStatus(A_KEEN_STAND) && !pSupportedbyobject )
    {
        user1++;

        if (user2 == 0 && user1 > 200)
        {
            user2++;
            setAction(A_KEEN_QUESTION);
            user1 = 0;
            return;
        }

        if (user2 == 1 && user1 > 300)
        {
            user2++;
            setAction(A_KEEN_BORED);
            user1 = 0;
            return;
        }

        if (user2 == 2 && user1 > 700)
        {
            user2++;

            if(moonTiledetected())
            {
                setAction(A_KEEN_MOON);
            }
            else
            {
                setAction(A_KEEN_BOOK_OPEN);
            }
            user1 = 0;
            return;
        }
    }

    // Center the view after Keen looked up or down
    centerView();
}



void CPlayerLevel::processReadingBook()
{
    if( mPlaycontrol[PA_X] )
    {
    user1 = user2 = 0;
    setAction(A_KEEN_BOOK_CLOSE);
    return;
    }

    if( getActionStatus(A_KEEN_STAND) )
    setAction(A_KEEN_STAND);
}


void CPlayerLevel::processPants()
{
    if( getActionStatus(A_KEEN_STAND) )
    setAction(A_KEEN_STAND);
}



void CPlayerLevel::processLookingDown()
{
    verifyFalling();

    //Try to jump down
    if (mActionState.jumpIsPressed && !mActionState.jumpWasPressed && (blockedd&7) == 1)
    {
        mActionState.jumpWasPressed = true;

        //If the tiles below the player are blocking on any side but the top, they cannot be jumped through
        /*int tile1 = CA_TileAtPos(obj->clipRects.tileXmid, obj->clipRects.tileY2, 1);
        int tile2 = CA_TileAtPos(obj->clipRects.tileXmid, obj->clipRects.tileY2+1, 1);

        if (TI_ForeLeft(tile1) || TI_ForeBottom(tile1) || TI_ForeRight(tile1))
            return;

        if (TI_ForeLeft(tile2) || TI_ForeBottom(tile2) || TI_ForeRight(tile2))
            return;

        #define max(a,b) ((a>b)?a:b)

        int deltay = max(gTimer.getTicksPerFrame(),4) << 4;

        //TODO: Moving platforms

        clipRects.unitY2 += deltay;
        posY += deltay;
        nextX = 0;
        nextY = 0;
        setAction(A_KEEN_FALL);
        xinertia = yinertia = 0;*/
        //playSound( GameSound::KEEN_FALL );
        // Paso K4-77e: no "return" here: he goes down right now, in the same frame

        // One line in the log for each try, to see what the game thinks of this floor
        const int tx = (getXLeftPos() + getXRightPos()) / 2, ty = getYDownPos() + (5<<STC);
        const int tile = mpMap->getPlaneDataAt(1, tx, ty);
        const CTileProperties &prop = gBehaviorEngine.getTileProperties(1)[tile];
        gLogging.textOut(FONTCOLORS::GREEN, "[DOWN] player " + std::to_string(mPlayerIdx + 1) +
                         " tile " + std::to_string(tile) + " at " + std::to_string(tx >> CSF) + "," + std::to_string(ty >> CSF) +
                         " up " + std::to_string(int(prop.bup)) + " down " + std::to_string(int(prop.bdown)) +
                         " slope " + std::to_string(int(onslope)) + " x " + std::to_string(getXLeftPos()) + "\n");
    }


    if ( mPlaycontrol[PA_Y] <= 0 || mPlaycontrol[PA_X] != 0
            || (mActionState.jumpIsPressed && !mActionState.jumpWasPressed)
            || (mActionState.pogoIsPressed && !mActionState.pogoWasPressed))
    {
        makeHimStand();
        yDirection = 0;
        return;
    }


    if( mPlaycontrol[PA_Y]>0 )
    {
        const bool jumpdowntile = canFallThroughTile();
        if ( mPlaycontrol[PA_JUMP] > 0 && (!onslope || jumpdowntile) )
        {
            // Paso K4-77e: like in NetKeen, only the middle of Keen must be over the hole:
            // if a side of him is still over the solid floor, move him a bit into the hole
            if( jumpdowntile && !pSupportedbyobject )
            {
                auto isHole = [&](const int tx)
                {
                    const int t = mpMap->getPlaneDataAt(1, tx << CSF, getYDownPos() + (5<<STC));
                    const CTileProperties &p = gBehaviorEngine.getTileProperties(1)[t];
                    return p.bup != 0 && p.bdown == 0;
                };
                const int left = getXLeftPos(), right = getXRightPos();
                const int mid = ((left + right) / 2) >> CSF;
                if( !isHole(left >> CSF) )
                    processMove((mid << CSF) - left, 0);
                else if( !isHole(right >> CSF) )
                    processMove(((mid + 1) << CSF) - 1 - right, 0);
            }

            if( pSupportedbyobject || jumpdowntile )
            {
                m_jumpdown = jumpdowntile;
                blockedd = false;

                yinertia = 0;

                // This is for platform which might be going way down...
                if( (m_jumpdownfromobject = (pSupportedbyobject != nullptr)) == true )
                {
                    if(pSupportedbyobject->yDirection == DOWN )
                    {
                        yinertia = 60;
                    }
                }

                xinertia = 0;

                pSupportedbyobject = nullptr;
                setAction( A_KEEN_JUMP_DOWN );
                playSound( GameSound::KEEN_FALL );
            }
        }

        // Paso CAM1 + CAM3: in Deathmatch only if UP/DOWN VIEW is ON in PLAYER SETUP (NetKeen had its look speed for this)
        if( (!DEATHMATCH || K4_GetUpDownView()) && m_camera.mRelcam.y < MAX_SCROLL_VIEW )
            m_camera.mRelcam.y += (2<<STC);

        return;
    }

    makeHimStand();
}


// This special code is important, so platforms in all cases will catch Keen when he is falling on them
void CPlayerLevel::processMoveBitDown()
{
    auto obj = mObjectPtrs.begin();
    for(  ; obj != mObjectPtrs.end() ; obj++ )
    {
        if( CPlatform *platform = dynamic_cast<CPlatform*>(obj->get()) )
        {
            if(platform->hitdetect(*this))
            {
                platform->getTouchedBy(*this);
            }
        }
    }

    CSpriteObject::processMoveBitDown();
}



void CPlayerLevel::getTouchedBy(CSpriteObject &theObject)
{
    // Paso K4-68c: Deathmatch: nobody can stand on another Keen
    if (DEATHMATCH)
        return;

    if( CPlayerBase *player = dynamic_cast<CPlayerBase*>(&theObject) )
    {
        if(player->getYDownPos() < getYUpPos()+(6<<STC) )
        {
            // The other keen might be able use this one to reach higher places
            const int myAction = getActionNumber();

            if( (myAction < A_KEEN_BOOK_OPEN ||  myAction > A_KEEN_BOOK_CLOSE) &&
                (myAction < A_KEEN_POLE ||  myAction > A_KEEN_POLE_SHOOTDOWN))

            {
               player->blockedd = true;
            }
        }
    }
}


void CPlayerLevel::processInput()
{
    CPlayerBase::processInput();

    if(mPlaycontrol[PA_Y] >= 0)
    {
        m_EnterDoorAttempt = false;
    }

    mActionState.jumpWasPressed = mActionState.jumpIsPressed;
    mActionState.pogoWasPressed = mActionState.pogoIsPressed;

    mActionState.jumpIsPressed = mPlaycontrol[PA_JUMP];
    mActionState.pogoIsPressed = mPlaycontrol[PA_POGO];

    if (!mActionState.jumpIsPressed) mActionState.jumpWasPressed = false;
    if (!mActionState.pogoIsPressed) mActionState.pogoWasPressed = false;
}


void CPlayerLevel::shootInAir()
{
    // process simple shooting
    if( mPlaycontrol[PA_Y] < 0 )
    {
        setActionForce(A_KEEN_JUMP_SHOOTUP);
        const GsVec2D<int> newVec(getXMidPos()-(3<<STC), getYUpPos()-(16<<STC));
        tryToShoot(newVec, 0, -1);
    }
    else if( mPlaycontrol[PA_Y] > 0 )
    {
        setActionForce(A_KEEN_JUMP_SHOOTDOWN);
        const GsVec2D<int> newVec(getXMidPos()-(3<<STC), getYDownPos());
        tryToShoot(newVec, 0, 1);
    }
    else
    {
        setActionForce(A_KEEN_JUMP_SHOOT);

        const GsVec2D<int> newVec(getXPosition() + ((xDirection < 0) ? -(16<<STC) : (16<<STC)),
                                    getYPosition()+(4<<STC));
        tryToShoot(newVec, xDirection, 0);
    }
    m_fire_recharge_time = FIRE_RECHARGE_TIME;
}





const int MAX_CLIFFHANG_TIME = 10;

bool CPlayerLevel::checkandtriggerforCliffHanging()
{
    if(PoleCollision())
        return false;

    if(mp_processState == (void (CPlayerBase::*)()) &CPlayerLevel::processPogo)
        return false;

    std::vector<CTileProperties> &TileProperty = gBehaviorEngine.getTileProperties();

    const bool floorNearBy = TileProperty[mpMap->at((getXMidPos()>>CSF), (getYDownPos()>>CSF)+1)].bup;

    if(floorNearBy)
        return false;

    const int yUp = getYUpPos()>>CSF;

    if( mPlaycontrol[PA_X]<0 && blockedl )
    {
        // Paso HNG1: the column of the wall. Against a wall on the left, Keen is already a hair inside its tile,
        // so "the tile of his left side, minus one" was the one behind it, and he did not hold on to many corners
        const int xLeft = (getXLeftPos()-(2<<STC))>>CSF;

        bool check_block = false;
        for(int i=1 ; i<3 ; i++)
        {
            const auto left = mpMap->at(xLeft, yUp-i);
            check_block |= TileProperty[left].bup;
            check_block |= TileProperty[left].bright;
        }

        const auto mapLowerOff = mpMap->at(xLeft, yUp);
        const bool check_block_lower = TileProperty[mapLowerOff].bright;

        if( !check_block && check_block_lower )
        {
            setAction(A_KEEN_HANG);
            setActionSprite();
            calcBoundingBoxes();

            Uint32 x = (xLeft+1)<<CSF;
            Uint32 y = yUp<<CSF;

            x -= m_BBox.x1;

            bool check_block_rhs = true;

            do
            {
                // Additional check so player does move too much into the tile
                const auto rightBlockIdx = mpMap->at(x>>CSF, y>>CSF);
                bool check_block_rhs = TileProperty[rightBlockIdx].bright;

                if(!check_block_rhs)
                    break;

                x += (1<<STC);
            } while(check_block_rhs);

            x -= (4<<STC);
            y -= m_BBox.y1;

            moveTo(x,y);
            solid = false;
            xinertia = 0;
            yinertia = 0;
            m_hangtime = MAX_CLIFFHANG_TIME;
            mHangEdgeX = (xLeft+1)<<CSF;   // Paso HNG1
            return true;
        }
    }
    else if( mPlaycontrol[PA_X]>0 && blockedr )
    {
        const int xRight = (getXRightPos()>>CSF)+1;

        bool check_block = false;
        for(int i=1 ; i<3 ; i++)
        {
            const auto mapUpperOff = mpMap->at(xRight, yUp-i);
            check_block |= TileProperty[mapUpperOff].bup;
            check_block |= TileProperty[mapUpperOff].bleft;
        }

        const auto mapLower1Off = mpMap->at(xRight, yUp);
        bool check_block_lower = TileProperty[mapLower1Off].bleft;

        if( !check_block && check_block_lower )
        {
            setAction(A_KEEN_HANG);
            setActionSprite();
            calcBoundingBoxes();

            Uint32 x = (xRight)<<CSF;
            Uint32 y = yUp<<CSF;

            x -= m_BBox.x2;
            y -= m_BBox.y1;


            moveTo(x,y);
            solid = false;
            xinertia = 0;
            yinertia = 0;
            m_hangtime = MAX_CLIFFHANG_TIME;
            return true;
        }
    }
    return false;
}


void CPlayerLevel::processCliffHanging()
{
    const int yUp = (getYUpPos()+(5<<STC))>>CSF;
    const int xLeft = getXLeftPos()>>CSF;
    const int xRight = getXRightPos()>>CSF;

    std::vector<CTileProperties> &TileProperty = gBehaviorEngine.getTileProperties();

    if( xDirection == LEFT )
    {
        bool check_block = TileProperty[mpMap->at(xLeft-1, yUp)].bup;
        check_block |= TileProperty[mpMap->at(xLeft, yUp)].bup;

        if( !check_block )
        {
            setAction(A_KEEN_FALL);
            playSound( GameSound::KEEN_FALL );
            solid = true;
            return;
        }
    }
    else if( xDirection == RIGHT )
    {
        bool check_block = TileProperty[mpMap->at(xRight+1, yUp)].bup;
        check_block |= TileProperty[mpMap->at(xRight, yUp)].bup;

        if( !check_block )
        {
            setAction(A_KEEN_FALL);
            playSound( GameSound::KEEN_FALL );
            solid = true;
            return;
        }
    }


    // In case you released the direction
    if( mPlaycontrol[PA_Y] == 0 && mPlaycontrol[PA_X] == 0)
    {
        m_hangtime = 0;
    }

    if(m_hangtime > 0)
    {
        m_hangtime--;
        return;
    }

    // If you want to climb up
    if( ((xDirection == LEFT)  && (mPlaycontrol[PA_X] < 0)) ||
            ((xDirection == RIGHT) && (mPlaycontrol[PA_X] > 0))  )
    {
        // This will reset the target whenever the process object of climbing is launched
        mTarget.x = -1;
        mTarget.y = -1;
        setAction(A_KEEN_CLIMB);
    }

    // If you want to fall down.
    else if( mPlaycontrol[PA_Y] > 0 ||
        ((xDirection == LEFT) && (mPlaycontrol[PA_X] > 0)) ||
        ((xDirection == RIGHT) && (mPlaycontrol[PA_X] < 0))  )
    {
        setAction( A_KEEN_FALL );
        playSound( GameSound::KEEN_FALL );
        solid = true;
        const int dx = 8<<STC;
        moveXDir( (xDirection == LEFT) ? dx : -dx, true);
        setActionSprite();
        calcBoundingBoxes();
    }
}




const int PLAYER_CLIMB_SPEED_Y = 15;

void CPlayerLevel::processCliffClimbingUp()
{
    if(mTarget.x < 0 || mTarget.y < 0)
    {
        std::vector<CTileProperties> &TileProperty = gBehaviorEngine.getTileProperties();
        const int spriteID = getSpriteIDFromAction(A_KEEN_STAND);
        GsSprite &standSpr = gGraphics.getSprite(mSprVar,spriteID);


        if( xDirection < 0 ) // left upper
        {
            const int height = (standSpr.getHeight() << (CSF-STC)) - (5<<STC);

            mClimbSpeedX = (5*PLAYER_CLIMB_SPEED_Y)/8;

            const int xMove = (((xDirection)<<CSF)*6)/6;
            int yPos = getYPosition();

            mTarget.x = getXMidPos() + xMove;
            // Paso HNG1: with some pictures of Keen he stopped next to the floor and fell down again
            if(mHangEdgeX > 0)
                mTarget.x = std::min(int(mTarget.x), mHangEdgeX - (6<<STC));
            mHangEdgeX = 0;
            mTarget.y = ((yPos>>CSF)<<CSF);

            int block = TileProperty[mpMap->at((mTarget.x>>CSF), (mTarget.y>>CSF))].bup;

            if(block)
                mTarget.y -= (1<<CSF);

            mTarget.y -= height;
        }
        else // right upper
        {
            const int height = (standSpr.getHeight() << (CSF-STC)) - (8<<STC);

            mClimbSpeedX = (3*PLAYER_CLIMB_SPEED_Y)/8;

            const int xMove = (((xDirection)<<CSF)*2)/6;
            const int yPos = getYPosition();

            mTarget.x = getXMidPos() + xMove;
            mTarget.y = ((yPos>>CSF)<<CSF);

            int block = TileProperty[mpMap->at((mTarget.x>>CSF), (mTarget.y>>CSF))].bup;

            if(block)
                mTarget.y -= (1<<CSF);

            mTarget.y -= height;
        }

        return;
    }

    // This is where Keen climbs the cliff up.
    guideToTarget( GsVec2D<int>(0, 4*PLAYER_CLIMB_SPEED_Y) );

    yDirection = 0;
    const int yDiff = mTarget.y - getYMidPos();

    const int abs_y = abs(yDiff);
    if( abs_y < 24 )
    {
        mp_processState = (void (CPlayerBase::*)()) &CPlayerLevel::processCliffClimbingOntoFloor;
    }
}


void CPlayerLevel::processCliffClimbingOntoFloor()
{
    // This is where Keen climbs the cliff towards the floor.
    guideToTarget( GsVec2D<int>(10*mClimbSpeedX, PLAYER_CLIMB_SPEED_Y) );

    if( getActionStatus(A_KEEN_STAND) || getActionStatus(A_KEEN_ON_PLAT) )
    {
        yDirection = 0;
        const int xDiff = mTarget.x - getXMidPos();

        const int abs_x = abs(xDiff);
        if(abs_x < mClimbSpeedX)
        {
            solid = true;
            setActionSprite();
            calcBoundingBoxes();
            makeHimStand();
            calcBoundingBoxes();
            processMove(0,-(1<<CSF));
            processMove(0,(1<<CSF));
        }
    }
}

bool CPlayerLevel::stun()
{
    bool rejectCriteria = false;

    rejectCriteria |= !blockedd;
    rejectCriteria |= getActionStatus(A_KEEN_SLIDE);

    if(rejectCriteria)
        return false;

    setAction(A_KEEN_STUNNED);
    playSound(GameSound::KEEN_STUNNED);

    mEndOfAction = false;
    m_Action.setActionFormat(gBehaviorEngine.isDemo() ? 0x1862 : 0x1868);

    mStunTimer = 0;
    return true;
}


void CPlayerLevel::processStunned()
{
    mStunTimer++;

    if(mStunTimer < STUN_TIME)
    return;

    mStunTimer = 0;

    setAction(A_KEEN_STAND);
}


void CPlayerLevel::processMovingHorizontal()
{
    // Verify facing directions
    if(  mPlaycontrol[PA_X]<0  ) // left
        xDirection = LEFT;
    else if( mPlaycontrol[PA_X]>0  ) // right
        xDirection = RIGHT;

    moveXDir(mPlaycontrol[PA_X]>>1);
}


void CPlayerLevel::processPogoCommon()
{
    if (blockedl && xDirection == -1)
        xinertia = 0;
    if (blockedr && xDirection == 1)
        xinertia = 0;


    if (blockedu)
    {
        //TODO: Something to do with poles (push keen into the centre)
        if (blockedu == 17)	//Pole
        {
            //obj->posY -= 32;
            //obj->clipRects.unitY1 -= 32;
            xinertia = 0;
            //obj->posX = (obj->clipRects.tileXmid << 8) - 32;
        }
        else
        {
            playSound( GameSound::KEEN_BUMPHEAD );
            if (blockedu > 1)
            {
                yinertia += 16;
                if (yinertia < 0)
                    yinertia = 0;
            }
            else
            {
                if( yinertia < 0 )
                {
                    yinertia = 0;
                }
            }
            mActionState.jumpTimer = 0;
        }
    }



    // Houston, we've landed!
    if(m_Inventory.Item.m_special.mCanPogo)
    {
        if(blockedd)
        {
            //yinertia = 0; // Not sure if that's correct
            if (mActionState.jumpTimer == 0)
            {
                yinertia = evalVertPogoInertia();
                playSound( GameSound::KEEN_POGO );
                mActionState.jumpTimer = 24;
                setAction(A_KEEN_POGO_UP);
            }
        }
    }

    // Let's see if Keen breaks the fuse
    // Paso K5-2b: online, only the PC of each player decides that he breaks a fuse, and it tells the server
    if(mpMap->mFuseInLevel && !IsNetCopy(mPlayerIdx))
    {
        int x = getXMidPos();
        int y = getYDownPos();
        const int tileID = mpMap->getPlaneDataAt(1, x, y);

        if(tileID == 0x078A)
        {
            const int t1 = mpMap->getPlaneDataAt(1, 0, 0);
            const int t2 = mpMap->getPlaneDataAt(1, 0, (1<<CSF));

            x >>= CSF; y >>= CSF;

            mpMap->setTile(x, y, t1, true);
            mpMap->setTile(x, y+1, t2, true);
            if (NetTest_GetServerLevel() >= 0)
                NetTest_SendGemPlaced(x, y);   // Paso K5-2b: the server counts the fuses
            else
                mpMap->mNumFuses--;
        }
    }
}


void CPlayerLevel::processPogoBounce()
{
    processPogoCommon();

    yinertia = evalVertPogoInertia();
    mActionState.jumpTimer = 24;

    if( !getActionStatus(A_KEEN_POGO_START) )
    {
        // Paso POGO1: like the original (6 times its speed of 48), the first jump from the floor starts with one
        // big push, a bit more than one block. Without it he could not reach a platform 7 blocks above him.
        // The bounces that follow do not have it, and the impossible pogo is high enough already
        if( blockedd && yinertia == POGO_START_INERTIA )
            moveUp(POGO_FIRST_PUSH);

        setAction(A_KEEN_POGO_UP);
    }
}



// Here all the pogo code is processed
void CPlayerLevel::processPogo()
{
    processPogoCommon();

    if (!mActionState.jumpTimer)
    {
        if (gBehaviorEngine.mDifficulty == EASY)
        {
            performGravityMid();
        }
        else
        {
            performGravityHigh();
        }
    }
    else
    {
        if (mActionState.jumpIsPressed || mActionState.jumpTimer <= 9)
            performGravityLow();
        else
            performGravityHigh();

        if (mActionState.jumpTimer < 2)
            mActionState.jumpTimer = 0;
        else
            mActionState.jumpTimer--;

        if (!mActionState.jumpTimer && m_Action.Next_action )
        {
            setAction(A_KEEN_POGO_HIGH);
        }
    }


    if (mPlaycontrol[PA_X])
    {
        //if (!xinertia)
        {
            if(mPlaycontrol[PA_X]<0)
                xDirection = -1;
            else if(mPlaycontrol[PA_X]>0)
                xDirection = 1;
        }
        //performPhysAccelHor(xDirection, 48); // This value was in omnispeak. 56 might fit better. Please report in case of problems!
        performPhysAccelHor(xDirection, 56);
    }
    else
    {
        //obj->nextX += obj->velX * CK_GetTicksPerFrame();
        if (xinertia < 0) xDirection = -1;
        else if (xinertia > 0) xDirection = 1;
    }



    std::vector<CTileProperties> &TileProperty = gBehaviorEngine.getTileProperties();

    const bool ceilNearBy = TileProperty[mpMap->at((getXMidPos()>>CSF), (getYUpPos()>>CSF)-1)].bup;


    if (mActionState.pogoIsPressed && !mActionState.pogoWasPressed)
    {
        mActionState.pogoWasPressed = true;
        setAction(A_KEEN_FALL);

        if(blockedu || ceilNearBy) // This might fix some collision issues
        {
            yinertia = 0;
            blockedu = true;
        }
    }

    moveXDir(xinertia);

    // process Shooting in air
    if( mPlaycontrol[PA_FIRE] && !m_fire_recharge_time )
    {
        xinertia = 0;
        shootInAir();
        if(blockedu || ceilNearBy) // This might fix some collision issues
        {
            yinertia = 0;
            //moveDown(1<<CSF);
            blockedu = true;
        }

        return;
    }
}





void CPlayerLevel::verifyJumpAndFall()
{
    if ( blockedl && xDirection == -1)
    {
        xinertia = 0;
    }
    if ( blockedr && xDirection == 1)
    {
        xinertia = 0;
    }

    // Did we hit our head on the ceiling?
    if (blockedu)
    {
        //TODO: Something to do with poles (push keen into the centre)
        if (blockedu == 17)	//Pole
        {
            /*obj->posY -= 32;
            obj->clipRects.unitY1 -= 32;*/
            xinertia = 0;
            //obj->posX = (obj->clipRects.tileXmid << 8) - 32;
        }
        else if(!Cheat_Jump(mPlayerIdx))
        {
            playSound( GameSound::KEEN_BUMPHEAD );

            if (blockedu > 1)
            {
                yinertia += 16;
                if (yinertia < 0)
                    yinertia = 0;
            }
            else
            {
                if( yinertia<0 )
                    yinertia = 0;
            }
            mActionState.jumpTimer = 0;
            mMustHandleSlope = false;
        }
    }


    // If keen is jumping down, not because he did from an object like a platform,
    // but a tile where Keen can fall through, process this part of code and
    // check if Keen is still jumpinto through any object
    if(!pSupportedbyobject && m_jumpdown)
    {
        if(!canFallThroughTile())
            m_jumpdown = false;
    }

    // Have we landed?
    if (blockedd)
    {
        //obj->deltaPosY = 0;
        //TODO: Check if deadly.

        //TODO: Check if fuse.

        mMustHandleSlope = false;

        if (mActionState.jumpTimer == 0) // Or standing on a platform.
        {
            user1 = user2 = 0;	// Being on the ground is boring.
            yDirection = 0;
            playSound( GameSound::KEEN_LAND );

            //TODO: Finish these
            if( mPlaycontrol[PA_X] != 0 )
            {
                setAction(A_KEEN_RUN);
            }
            else
            {
                makeHimStand();
            }

        }
    }
    /*else if (deltaPosY > 0)
    {
        int temp6 = obj->clipRects.unitY1 - obj->deltaPosY;
        int temp8 = ((obj->clipRects.unitY1 - 64) & 0xFF00) + 64;
        int temp10 = (temp8 >> 8) -1;

        if (temp6 < temp8 && obj->clipRects.unitY1 >= temp8)
        {
            printf("Preparing to hang!\n");
            if (ck_inputFrame.xDirection == -1)
            {
                int tileX = obj->clipRects.tileX1 - ((obj->rightTI)?1:0);
                int tileY = temp10;
                int upperTile = CA_TileAtPos(tileX, tileY, 1);
                int lowerTile = CA_TileAtPos(tileX, tileY+1, 1);
                printf("[%d,%d]: RightTI: %d, UpperTile = %d [%d], LowerTile = %d, [%d]\n",tileX, tileY, obj->rightTI, upperTile, TI_ForeRight(upperTile), lowerTile, TI_ForeRight(lowerTile));
                if ( (!TI_ForeLeft(upperTile) && !TI_ForeRight(upperTile) && !TI_ForeTop(upperTile) && !TI_ForeBottom(upperTile)) &&
                    TI_ForeRight(lowerTile) && TI_ForeTop(lowerTile))
                {
                    obj->xDirection = -1;
                    obj->clipped = false;
                    obj->posX = (obj->posX & 0xFF00) + 128;
                    obj->posY = (temp8 - 64);
                    obj->velY = obj->deltaPosY = 0;
                    CK_SetAction2(obj, &CK_ACT_keenHang1);
                    printf("Hung left!\n");
                } else printf("Couldn't hang left!\n");
            }
            else if (ck_inputFrame.xDirection == 1)
            {
                int tileX = obj->clipRects.tileX2 + ((obj->leftTI)?1:0);
                int tileY = temp10;
                int upperTile = CA_TileAtPos(tileX, tileY, 1);
                int lowerTile = CA_TileAtPos(tileX, tileY+1, 1);

                if (!TI_ForeLeft(upperTile) && !TI_ForeRight(upperTile) && !TI_ForeTop(upperTile) && !TI_ForeBottom(upperTile) &&
                    TI_ForeLeft(lowerTile) && TI_ForeTop(lowerTile))
                {
                    obj->xDirection = 1;
                    obj->clipped = false;
                    obj->posX = (obj->posX & 0xFF00) + 256;
                    obj->posY = (temp8 - 64);
                    obj->velY = obj->deltaPosY = 0;
                    CK_SetAction2(obj, &CK_ACT_keenHang1);
                }
            }
        }
    }*/

    //RF_AddSpriteDraw(&obj->sde, obj->posX, obj->posY, obj->gfxChunk, 0, obj->zLayer);
}


// Processes the jumping of the player
void CPlayerLevel::processJumping()
{
    if(checkandtriggerforCliffHanging())
        return;

    verifyJumpAndFall();
    if (mActionState.jumpTimer)
    {
        if(mActionState.jumpTimer > 0 && !Cheat_Jump(mPlayerIdx))
            mActionState.jumpTimer--;

        // Stop moving up if we've let go of control.
        if (!mActionState.jumpIsPressed)
        {
            mActionState.jumpTimer = 0;
            mMustHandleSlope = false;
        }

        moveYDir(yinertia);

    }
    else
    {
        if(gBehaviorEngine.mDifficulty == EASY)
        {
            performGravityMid();
        }
        else	// Normal or Hard
        {
            performGravityHigh();
        }

        if( yinertia >0 && !getActionStatus(A_KEEN_FALL) && !getActionStatus(A_KEEN_FALL+1)  )
        {
            m_Action.setNextActionFormat();
        }
    }

    //Move horizontally
    if ( mPlaycontrol[PA_X] != 0 )
    {
        xDirection = (mPlaycontrol[PA_X] < 0) ? -1 : 1;

        // Jump further if run is pressed
        if(mPlaycontrol[PA_RUN])
        {
            performPhysAccelHor(xDirection*5, 75);
        }
        else
        {
            performPhysAccelHor(xDirection*4, 56);
        }
    }
    else performPhysDampHorz();

    moveXDir(xinertia);

    if(m_Inventory.Item.m_special.mCanPogo)
    {
        if (mActionState.pogoIsPressed && !mActionState.pogoWasPressed)
        {
            mActionState.pogoWasPressed = true;
            setAction(A_KEEN_POGO_UP);
            mActionState.jumpTimer = 0;
            mMustHandleSlope = false;
            return;
        }
    }

    if (mPlaycontrol[PA_Y] < 0)
    {
        verifyforPole();
    }


    if( Cheat_Jump(mPlayerIdx) && (mActionState.jumpIsPressed && !mActionState.jumpWasPressed) )
    {
        mActionState.jumpWasPressed = true;
        yinertia = -90;
        mActionState.jumpTimer = 18;
        mMustHandleSlope = true;
        setAction(A_KEEN_JUMP);
        return;
    }

    // process Shooting in air
    if( mPlaycontrol[PA_FIRE] && !m_fire_recharge_time )
    {
        shootInAir();
    }
}






bool CPlayerLevel::canFallThroughTile()
{
    // Paso K4-77e: the real middle of Keen (getXMidPos is 4 pixels off to the left)
    const int midX = (getXLeftPos() + getXRightPos()) / 2;
    const int tile = mpMap->getPlaneDataAt(1, midX, getYDownPos()+(5<<STC));
    const CTileProperties &TileProp = gBehaviorEngine.getTileProperties(1)[tile];
    if ( TileProp.bup >= 2 && TileProp.bup <= 7 )   // a slope: never
        return false;
    return ( TileProp.bdown == 0 && TileProp.bup != 0 );
}






void CPlayerLevel::processLookingUp()
{
    // While looking up, Keen could shoot up!
    if( mPlaycontrol[PA_FIRE] && !m_fire_recharge_time )
    {
        setActionForce(A_KEEN_SHOOT_UP);
        mReleasedShot = false;
        m_fire_recharge_time = FIRE_RECHARGE_TIME;
        return;
    }

    if( (!DEATHMATCH || K4_GetUpDownView()) && m_camera.mRelcam.y > -MAX_SCROLL_VIEW )   // Paso CAM1
        m_camera.mRelcam.y -= (2<<STC);

    if( mPlaycontrol[PA_Y]<0 )
        return;

    makeHimStand();
    yDirection = 0;
}






#define		MISCFLAG_SWITCHPLATON 5
#define 	MISCFLAG_SWITCHPLATOFF 6
#define		MISCFLAG_SWITCHBRIDGE 15
#define		MISCFLAG_DOOR		2
#define		MISCFLAG_KEYCARDDOOR		32

/**
 * Paso K23-0: the picture that a switch gets after being pressed.
 * The blocks know their partner (nextTile). In some map packs it is two blocks away, not the one beside it
 */
static int switchPartnerTile(const std::vector<CTileProperties> &Tile, const int tile)
{
    const int count = int(Tile.size());
    auto isSwitch = [&](const int t)
    {
        return t > 0 && t < count &&
               (Tile[t].behaviour == MISCFLAG_SWITCHPLATON ||
                Tile[t].behaviour == MISCFLAG_SWITCHPLATOFF ||
                Tile[t].behaviour == MISCFLAG_SWITCHBRIDGE);
    };

    const int partner = tile + Tile[tile].nextTile;
    if (partner != tile && isSwitch(partner))
        return partner;
    return isSwitch(tile + 1) ? tile + 1 : tile - 1;
}

// Paso K23-0: each Keen has to let go of UP before pressing a switch again (holding it turned the switch on and off)
static bool sSwitchUpHeld[8] = {false};

bool CPlayerLevel::verifySwitches()
{
    std::vector<CTileProperties> &Tile = gBehaviorEngine.getTileProperties(1);
    const int x_left = getXLeftPos();
    const int x_right = getXRightPos();
    const int x_mid = (x_left+x_right)/2;
    const int up_y = getYUpPos()+(3<<STC);

    Uint32 tile_no = mpMap->getPlaneDataAt(1, x_mid, up_y);
    int flag = Tile[tile_no].behaviour;

    // pressing a switch
    if (flag == MISCFLAG_SWITCHPLATON ||
        flag == MISCFLAG_SWITCHPLATOFF ||
        flag == MISCFLAG_SWITCHBRIDGE)
    {
      if (mPlayerIdx >= 0 && mPlayerIdx < 8)   // Paso K23-0
      {
          if (sSwitchUpHeld[mPlayerIdx])
              return true;
          sSwitchUpHeld[mPlayerIdx] = true;
      }

      // Paso K4-75g: online, only the PC of each player decides when he presses a switch, and it tells the server.
      // The copies of the others never press it (before, the server's copy could miss it)
      const bool isClient = (NetTest_GetServerLevel() >= 0);
      if (isClient)
      {
          if (mPlayerIdx != NetTest_GetMySlot())
              return true;
          NetTest_SendGemPlaced(x_mid >> CSF, up_y >> CSF);   // "I used the thing at this place"
      }
      else if ((mPlayerIdx != 0 || NetTest_IsDedicated()) && NetTest_GetPlayerPing(mPlayerIdx) >= 0)
          return true;

      NetOwnTiles own(*mpMap);   // Paso BRG1
      NetSwitch_Tell();

      playSound( GameSound::GUN_CLICK );

      const int newtile = switchPartnerTile(Tile, int(tile_no));   // Paso K23-0

      if(flag == MISCFLAG_SWITCHBRIDGE  || flag == 18 )
      {
            PressBridgeSwitch(x_mid, up_y);
      }
      else
      {
            PressPlatformSwitch(x_mid, up_y);
      }


      mpMap->setTile( x_mid>>CSF, up_y>>CSF, newtile, true, 1); // Wrong tiles, those are for the info plane


      setAction(A_KEEN_SLIDE);
      m_timer = 0;
      return true;
    }

    return false;
}

void CPlayerLevel::processPressUp()
{
    // If a switch is being pressed
    if(verifySwitches())
    {
        return;
    }

    std::vector<CTileProperties> &Tile = gBehaviorEngine.getTileProperties(1);
    const int x_left = (getXLeftPos()>>CSF)<<CSF;
    const int x_right = (getXRightPos()>>CSF)<<CSF;
    const int x_mid = (x_left+x_right)/2;
    const int up_y = getYUpPos()+(3<<STC);

    int entranceFlag = 0;

    if ( !m_EnterDoorAttempt )
    {
        /// Test if keen may enter a door.
        /// Note: They are usually larger
        const size_t tile_from_left  = mpMap->getPlaneDataAt(1, x_left, up_y);
        const size_t tile_from_right = mpMap->getPlaneDataAt(1, x_right, up_y);

        int flag_left  = Tile[tile_from_left].behaviour;
        int flag_right = Tile[tile_from_right].behaviour;

        auto tile_no = tile_from_right;

        bool entranceDetected = false;
        auto x_pos_door = x_mid;

        if ( flag_left == MISCFLAG_DOOR || flag_left == MISCFLAG_KEYCARDDOOR )
        {
            x_pos_door = x_left;
            tile_no = tile_from_left;
            entranceFlag = flag_left;
            entranceDetected = true;
        }

        if ( flag_right == MISCFLAG_DOOR || flag_right == MISCFLAG_KEYCARDDOOR )
        {
            x_pos_door = x_right;
            tile_no = tile_from_right;
            entranceFlag = flag_right;
            entranceDetected = true;
        }

        const int info = mpMap->getPlaneDataAt(2, x_pos_door, up_y);

        // Paso K4-67b: Deathmatch: a door that leaves the level stays closed (doors inside the level still work)
        if (entranceDetected && DEATHMATCH)
        {
            Uint32 to = info;
            for (int dy = 1; dy <= 4 && to == 0; dy++)
                for (int dx = -2; dx <= 2 && to == 0; dx++)
                    to = mpMap->getPlaneDataAt(2, getXMidPos() + dx*(1<<CSF), getYDownPos() - dy*(1<<CSF));
            if (to == 0 || to == 0xB1B1)
                entranceDetected = false;
        }


        if(entranceDetected)
        {
            int x_entr_left  = x_pos_door;
            int x_entr_right = x_pos_door+(1<<CSF);

            // Calculate entrace width so player will be centered appropiately
            for(int i=0 ; i<10 ; i++)
            {
                const size_t entr_tile  = mpMap->getPlaneDataAt(1, x_pos_door+(i<<CSF), up_y);
                int entr_flag  = Tile[entr_tile].behaviour;

                if(entr_flag == MISCFLAG_DOOR || entr_flag == MISCFLAG_KEYCARDDOOR )
                    x_entr_right = x_pos_door+((i+1)<<CSF);
                else
                    break;
            }
            for(int i=0 ; i<10 ; i++)
            {
                const size_t entr_tile  = mpMap->getPlaneDataAt(1, x_pos_door-(i<<CSF), up_y);
                int entr_flag  = Tile[entr_tile].behaviour;

                if(entr_flag == MISCFLAG_DOOR || entr_flag == MISCFLAG_KEYCARDDOOR )
                    x_entr_left = x_pos_door-(i<<CSF);
                else
                    break;
            }

            x_pos_door = (x_entr_right+x_entr_left) / 2;

            if (entranceFlag == MISCFLAG_KEYCARDDOOR)
            {
                // Paso K5-2b: online, the PC of each player opens it and tells the server
                if (IsNetCopy(mPlayerIdx))
                {
                    m_EnterDoorAttempt = true;
                    return;
                }
                if (m_Inventory.Item.m_keycards)
                {
                    NetTest_SendGemPlaced(x_pos_door >> CSF, up_y >> CSF);   // (does nothing if we are not a client)
                    NetCard_Started();
                    m_Inventory.Item.m_keycards = 0;
                    playSound(GameSound::OPEN_EXIT_DOOR);
                    //GetNewObj(0);
                    //new_object->xpos = o->boxTXmid-2;
                    //new_object->ypos = o->boxTY2-4;
                    //new_object->active = 2;
                    //new_object->clipping = 0;
                    //new_object->type = 1;
                    //new_object->action = ACTION_SECURITYDOOROPEN;
                    //check_ground(new_object, ACTION_SECURITYDOOROPEN);
                    //o->action = ACTION_KEENENTERDOOR0;
                    //o->int16 = 0;
                    spawnObj( new CSecurityDoor(getMapPtr(), 0, x_pos_door-(1<<CSF), up_y-(3<<CSF) ) );

                    mTarget = getPosition();
                    mTarget.y -= (1<<CSF);

                    setAction(A_KEEN_ENTER_DOOR);

                    setActionSprite();
                    GsSprite &rSprite = gGraphics.getSprite(mSprVar, mSpriteIdx);
                    const auto xPosCenteredKeen = x_pos_door - ((rSprite.getWidth()<<STC)/2);

                    //moveToHorizontal(xPosCenteredKeen);
                    mTarget.x = xPosCenteredKeen;

                    mExitDoorTimer = 110;

                    m_EnterDoorAttempt = true;
                    return;
                }
                else
                {
                    playSound(GameSound::CANT_DO);
                    //SD_PlaySound(GameSound::NOOPENSECURITYDOOR);
                    setAction(A_KEEN_STAND);
                    m_EnterDoorAttempt = true;
                    return;
                }
            }
            else
            {
                mTarget = getPosition();
                mBeforeDoorY = mTarget.y;   // 1.0.1

                // Illusion for going into the background does not apply on teleporters
                if(info || tile_no != 0x401)
                {
                    mTarget.y -= (1<<CSF);
                }

                solid = false;

                setAction(A_KEEN_ENTER_DOOR);

                setActionSprite();
                GsSprite &rSprite = gGraphics.getSprite(mSprVar, mSpriteIdx);
                const auto sprHalfWidth = ((rSprite.getWidth()<<STC)/2);
                const auto xPosCenteredKeen = x_pos_door - sprHalfWidth;

                //moveToHorizontal(xPosCenteredKeen);
                mTarget.x = xPosCenteredKeen;

                m_EnterDoorAttempt = true;

                return;
            }
        }
    }

    if(verifyforPole())
    {
       return;
    }

    // If the above did not happen, then just look up
    setAction(A_KEEN_LOOKUP);

    return;
}













void CPlayerLevel::processSliding()
{
    if(mPlacingGem && !DEATHMATCH)   // Paso K4-77c: in Deathmatch the server moves the door
    {
        if(m_timer == 0 || m_timer == 5 || m_timer == 8)
        {
            openDoorsTile();
        }
    }

    if(m_timer < 10)
    {
        m_timer++;
        return;
    }


    m_timer = 0;

    if(mPlacingGem && DEATHMATCH)   // Paso K4-77c
    {
        mPlacingGem = false;
        playSound( GameSound::DOOR_OPEN );
    }

    if(mPlacingGem)
    {
        const auto lx1 = getXLeftPos();
        const auto lx2 = getXRightPos();
        const auto ly1 = getYUpPos();
        const auto ly2 = getYDownPos();

        std::vector<CTileProperties> &Tile = gBehaviorEngine.getTileProperties(1);

        bool foundHolder = false;

        for(auto x = lx1 ; x<=lx2 ; x += (1<<CSF) )
        {
            for(auto y = ly1 ; y<=ly2 ; y += (1<<CSF) )
            {
                Uint32 tile_no = mpMap->getPlaneDataAt(1, x, y);
                int flag = Tile[tile_no].behaviour;

                if(flag >= 7 && flag <= 10)
                {
                    NetOwnTiles own(*mpMap);   // Paso BRG1: the holder of the gem
                    mpMap->setTile(x>>CSF, y>>CSF, tile_no+18, true, 1);
                    mPlacingGem = false;
                    playSound( GameSound::DOOR_OPEN );

                    foundHolder = true;
                    break;
                }

            }

            if(foundHolder) break;
        }
    }

    makeHimStand();
}

void CPlayerLevel::processEnterDoor()
{
    playWalkSound();

    if( getActionStatus(A_KEEN_STAND) )
        dontdraw = true;

    int xdiff = m_Pos.x-mTarget.x;

    const int enterDoorSpeedX = 64;
    const int enterDoorSpeedY = 16;

    if( xdiff > enterDoorSpeedX )
    {
        moveLeft(enterDoorSpeedX);
        return;
    }
    if( xdiff < -enterDoorSpeedX )
    {
        moveRight(enterDoorSpeedX);
        return;
    }

    // This happens in Keen 5 when Players enters the exit door and it still has to open.
    if(mExitDoorTimer > 0)
    {
        mExitDoorTimer--;
        return;
    }

    moveUp(enterDoorSpeedY);

    if( m_Pos.y-mTarget.y > enterDoorSpeedY )
        return;

    moveToForce(mTarget);

    yDirection = 0;
    setAction(A_KEEN_STAND);
    solid = true;

    dontdraw = false;

    int xmid = getXMidPos();
    int y1 = getYDownPos();

    Uint32 t = mpMap->getPlaneDataAt(2, xmid, y1);

    for(int x = -(2<<CSF) ; x<=(2<<CSF) ; x+=(1<<CSF))
    {
        if(t==0)
            t = mpMap->getPlaneDataAt(2, xmid+x, y1-(1<<CSF));

        if(t==0)
            t = mpMap->getPlaneDataAt(2, xmid+x, y1-(2<<CSF));

        if(t==0)
            t = mpMap->getPlaneDataAt(2, xmid+x, y1-(3<<CSF));
    }

    // Paso K4-67b: Deathmatch: never leave the level by a door (just in case)
    if (DEATHMATCH && (t == 0 || t == 0xB1B1))
        return;

    if (t == 0)
    {
        bool mustTeleportOnMap = false;

        auto &frontTileProperties = gBehaviorEngine.getTileProperties(1);

        // Check if there is a teleporter. In Keen 5 there might be one!
        if(gBehaviorEngine.getEpisode() == 5)
        {
            Uint32 teletile = mpMap->getPlaneDataAt(1, xmid, y1);

            if(teletile==0)
                teletile = mpMap->getPlaneDataAt(1, xmid, y1-(1<<CSF));

            if(teletile==0)
                teletile = mpMap->getPlaneDataAt(1, xmid, y1-(2<<CSF));

            if(teletile==0)
                teletile = mpMap->getPlaneDataAt(1, xmid, y1-(3<<CSF));

            // Code for the teleport tile
            //if(teletile == 0x0401)
            const auto &tile = frontTileProperties[teletile];

            // Teleport to the secret level
            if(tile.behaviour == 0x02)
            {
                // There is one!
                mustTeleportOnMap = true;
            }

        }

        //level_state = 13;
        //o->action = ACTION_KEENENTEREDDOOR;
        // TODO: Figure out what this does
        gMusicPlayer.stop();

        gEffectController.setupEffect(new CDimDark(8));

        auto evExit = new EventExitLevel(mpMap->getLevel(), true,
                                         mustTeleportOnMap, mPlayerIdx);
        evExit->playSound = true;
        gEventManager.add( evExit );

        dontdraw = true;
        m_Inventory.Item.m_gem.clear();
        return;
    }

    if (t == 0xB1B1)
    {
        //level_state = 2;
        //o->action = ACTION_KEENENTEREDDOOR;
        gEffectController.setupEffect(new CDimDark(8));
        gMusicPlayer.stop();

        auto evExit = new EventExitLevel(mpMap->getLevel(), true, false, mPlayerIdx);
        evExit->playSound = true;
        gEventManager.add( evExit );


        dontdraw = true;
        m_Inventory.Item.m_gem.clear();
        return;
    }

    // Paso K4-59c3: Server: a client's Keen goes where his own PC says (see K4-59c2), so his copy waits here
    if (NetTest_GetServerStartResult() == 1 && NetTest_GetServerLevel() < 0 &&
        (mPlayerIdx != 0 || NetTest_IsDedicated()))   // Paso K4-69b
    {
        // 1.0.1: wait standing on the floor. Going through a door lifts him one block: with UP still pressed
        // he took it again and again, one block higher every time, and ended over the roof of the house
        if (DEATHMATCH)
            moveToForce(GsVec2D<int>(m_Pos.x, mBeforeDoorY));
        return;
    }

    NetWM_IJump(3000);   // 1.0.1: Client: the server needs a moment to follow us: do not go back to the old place

    int ypos = (t &  0xFF)<<CSF;
    const int xpos = (t >> 0x08)<<CSF;

    // Paso K4-76b: the maps of NetKeen say in which block Keen's feet must be, not his head
    if (gNetKeenPack)
    {
        setActionSprite();       // measure him standing, not walking through the door
        calcBoundingBoxes();

        // Some doors point inside the floor: go up until there is a free block
        std::vector<CTileProperties> &tileProps = gBehaviorEngine.getTileProperties();
        const int feetX = xpos + (m_BBox.x1 + m_BBox.x2)/2;
        for (int i = 0; i < 3 && ypos > (3<<CSF); i++)
        {
            if (!tileProps[mpMap->at(feetX>>CSF, ypos>>CSF)].bup)
                break;
            ypos -= (1<<CSF);
        }

        ypos += (1<<CSF) - 1 - m_BBox.y2;   // the feet at the bottom of that block
    }

    GsVec2D<int> new_pos(xpos, ypos);
    moveToForce(new_pos);
    moveOtherPlayersTo(new_pos);

    new_pos.x += ((m_BBox.x2-m_BBox.x1)/2);
    new_pos.y += ((m_BBox.y2/*-m_BBox.y1*/)/2);

    mpMap->mGamePlayPos = new_pos;
    m_camera.setPosition(new_pos);

    //o->ypos = TILE2MU(*t%256 - 1) + 15;
    //o->xpos = (*t >> 8 << 8);
    //o->int16 = 1;
    //o->clipping = 0;
    //set_sprite_action(o, (o->action)->next);
    //o->clipping = 1;
    //sub_183F1(o);
    return;
}

void CPlayerLevel::toggleBridge(const Uint32 newX, const Uint32 newY)
{
    const int start_tile = mpMap->getPlaneDataAt(1, newX<<CSF, newY<<CSF)-1;

    // This is usual for Keen 4. The last tile comes three tiles later
    int end_tile = start_tile+3;

    const int ep = gBehaviorEngine.getEpisode();
    std::vector<CTileProperties> &tileProp = gBehaviorEngine.getTileProperties(1);

    int x = newX;

    if(ep > 4) // In keen 5 and 6 if there is no bridge property found anymore we found end_tile
    {
        for(int t = start_tile+1 ;  ; x++ )
        {
            t = mpMap->getPlaneDataAt(1, x<<CSF, newY<<CSF);

            if(tileProp[t].behaviour != 18)
            {
                end_tile = mpMap->getPlaneDataAt(1, (x-1)<<CSF, newY<<CSF);;
                break;
            }
        }
    }


    if(mLua)
    {
        int value = 0;
        mLua.runFunctionRetOneInt("defineEndBridgeTile", value);
        end_tile = start_tile+value;
    }

    x = newX-1;

    for(int t = start_tile ; mpMap->m_width  ; x++ )
    {
        // Now decide whether the tile is a piece or borders of the bridge
        t = mpMap->getPlaneDataAt(1, x<<CSF, newY<<CSF);

        if(t == 0)
            break;

        if(t == end_tile)
            break;

        // We have two rows
        for(int y = newY ; y<int(newY+2) ; y++)
        {
            t = mpMap->getPlaneDataAt(1, x<<CSF, y<<CSF);
            const auto NewTile = t+tileProp[t].nextTile;

            mpMap->setTile(x, y, NewTile, true, 1);
        }

    }

    // Last column
    for(int y = newY ; y<int(newY+2) ; y++)
    {
        int t = mpMap->getPlaneDataAt(1, x<<CSF, y<<CSF);
        const auto NewTile = t+tileProp[t].nextTile;

        mpMap->setTile(x, y, NewTile, true, 1);
    }

}




/**
 * This function checks whether a bridge must be opened or closed and does this kind of work
 * I'm not really happy with that part of the code and I know that it works for Keen 4. Not sure about the
 * other episodes, but it's well though and should...
 */

void CPlayerLevel::PressBridgeSwitch(const Uint32 lx, const Uint32 ly)
{
    Uint32 targetXY = mpMap->getPlaneDataAt(2, lx, ly);

    Uint32 startX = targetXY >> 8;
    Uint32 startY = targetXY & 0xFF;

    toggleBridge(startX, startY);
}




/**
 * This function will put/release the blockers of some platforms used in Keen Galaxy
 */
void CPlayerLevel::PressPlatformSwitch(const Uint32 lx, const Uint32 ly)
{
  Uint32 targetXY = mpMap->getPlaneDataAt(2, lx, ly);

  Uint32 newX = targetXY >> 8;
  Uint32 newY = targetXY & 0xFF;

  const int oldInfoTile = mpMap->getPlaneDataAt(2, newX<<CSF, newY<<CSF);
  int newTile = 0x0;

  if(oldInfoTile == 31) // 31 stands for the plat blocker
  {
    newTile = 0;
  }
  else if(oldInfoTile >= 0x5B && oldInfoTile <= 0x62 )
  {
    switch( oldInfoTile )
    {
      case 0x5B:
    newTile = 0x5D; break;
      case 0x5C:
    newTile = 0x5E; break;
      case 0x5D:
    newTile = 0x5B; break;
      case 0x5E:
    newTile = 0x5C; break;
      case 0x5F:
    newTile = 0x61; break;
      case 0x60:
    newTile = 0x62; break;
      case 0x61:
    newTile = 0x5F; break;
      case 0x62:
    newTile = 0x60; break;
      default:
    break;
    }
  }
  else if(oldInfoTile == 0)
  {
    newTile = 31;
  }

  mpMap->setInfoTile({newX, newY}, newTile);

  return;
}



void CPlayerLevel::exchangeZapper(const int mapx, const int mapy, const int offset, const int stopZapperTile)
{
    // Exchange the tiles until stopTile makes the operation cancelling
    int nextTile = 0;
    int x = mapx;
    int y = mapy;
    while( nextTile != stopZapperTile )
    {
      const int curTile = mpMap->at(x,y);
      nextTile = curTile + offset;
      mpMap->setTile(x, y, nextTile, true);
      y++;
    }
}



void CPlayerLevel::disableZapper(const Uint32 lx, const Uint32 ly)
{
    // Find the inactive zapper tile, if you don't find it, cancel the operation!
    int startZapTile = mpMap->at(lx, ly);
    int iZapperTile = startZapTile;
    for( ; iZapperTile < startZapTile+4 ; iZapperTile++ )
    {
      if(iZapperTile == 0xA6B) // The inactive Zapper
    break;
    }

    if(iZapperTile >= startZapTile+4) // Did not find that zapper. I have to quit sorry!
      return;

    // Get the tile where exchanging stops. It's just 3 rows down the tilemap. The width of the tilemap is 18!
    const int stopZapperTile = iZapperTile+2*18;

    // Disable all the zapping vertically until the stopping zap tile is exchanged being the last one
    const int offset = iZapperTile-startZapTile;
    exchangeZapper(lx, ly, offset, stopZapperTile);
}


void CPlayerLevel::enableZapper(const Uint32 lx, const Uint32 ly)
{
    // Find the active zapper tile, if you don't find it, cancel the operation!
    int startZapTile = mpMap->at(lx, ly);
    int iZapperTile = startZapTile;
    for( ; iZapperTile > startZapTile-4 ; iZapperTile-- )
    {
      if(iZapperTile == 0xA68) // The inactive Zapper
    break;
    }

    if(iZapperTile <= startZapTile-4) // Did not find that zapper. I have to quit sorry!
      return;

    // Get the tile where exchanging stops. It's just 3 rows down the tilemap. The width of the tilemap is 18!
    const int stopZapperTile = iZapperTile+2*18;

    // Disable all the zapping vertically until the stopping zap tile is exchanged being the last one
    const int offset = iZapperTile-startZapTile;
    exchangeZapper(lx, ly, offset, stopZapperTile);
}


void CPlayerLevel::openDoorsTile()
{
    int lx = getXMidPos();
    int ly = getYDownPos()-(3<<STC);
    Uint32 targetXY = mpMap->getPlaneDataAt(2, lx, ly);

    Uint32 newX = targetXY >> 8;
    Uint32 newY = targetXY & 0xFF;
    Uint32 tileno, next_tileno;

    NetOwnTiles own(*mpMap);   // Paso BRG1
    NetSwitch_Tell();

    while(1)
    {
        tileno = mpMap->getPlaneDataAt(1, newX<<CSF, newY<<CSF);
        mpMap->setTile(newX, newY, tileno+1, true, 1);
        newY++;
        next_tileno = mpMap->getPlaneDataAt(1, newX<<CSF, newY<<CSF);

        //const int freeTileno = mpMap->getPlaneDataAt(1, (newX+1)<<CSF, newY<<CSF);
        //const bool isBlock = tilePropVec[freeTileno].bup;

        /*if( isBlock ) // Freeshot for some doors, which might have strange
            continue;   // tiles setup. v.g. Keen 7 Krodacia        */ // Disabled, because not sure how valid this is.
        // It would break some doors in Keen 6.

        if( next_tileno != tileno && next_tileno != tileno+18 && next_tileno != tileno+2*18)
            break;
    }
}




/*

void CK_KeenHangThink(CK_object *obj)
{
    printf("Just hangin'...\n");
    if (ck_inputFrame.yDirection == -1 || ck_inputFrame.xDirection == obj->xDirection)
    {
        printf("Goin' up!\n");
        obj->currentAction = &CK_ACT_keenPull1;

        obj->clipped = false;

        if(obj->xDirection == 1)
        {
            obj->nextY = -256;
        }
        else
        {
            obj->nextY = -128;
        }
        //TODO: Set keen->zlayer 3

        //if (obj->xDirection == 1)
        //{


    }
    else if (ck_inputFrame.yDirection == 1 || (ck_inputFrame.xDirection && ck_inputFrame.xDirection != obj->xDirection))
    {
        printf("Goin' Down!\n");
        // Drop down.
        obj->currentAction = &CK_ACT_keenFall1;
        obj->clipped = true;
    }
}

void CK_KeenPullThink1(CK_object *obj)
{
    if (obj->xDirection == 1)
        obj->nextX = 128;
    else
        obj->nextY = -128;
}

void CK_KeenPullThink2(CK_object *obj)
{
    printf("PullThink2\n");
    obj->nextX = obj->xDirection * 128;
    obj->nextY = -128;
}

void CK_KeenPullThink3(CK_object *obj)
{
    printf("PullThink3\n");
    obj->nextY = -128;
}

void CK_KeenPullThink4(CK_object *obj)
{
    printf("PullThink4\n");
    obj->nextY = 128;
    obj->clipped = true;
    obj->zLayer = 1;
}

 */


void CPlayerLevel::performPoleHandleInput()
{
    const int px = mPlaycontrol[PA_X];
    const int py = mPlaycontrol[PA_Y];

    if ( px )
    {
        xDirection = (px>0) ? 1 : -1;
    }

    // Shooting things. *ZAP!*
    // Paso HOLE1: shots up and down go along the pole itself (a shot is as wide as a tile):
    // a bit to the side they hit the walls of the narrow shafts
    const int poleShotX = ((getXPosition() + int(m_BBox.x1 + m_BBox.x2)/2)>>CSF)<<CSF;

    if( py < 0 )
    {
        // First check player pressed shoot button
        if( mPlaycontrol[PA_FIRE] && !m_fire_recharge_time )
        {
            m_fire_recharge_time = FIRE_RECHARGE_TIME;
            setActionForce(A_KEEN_POLE_SHOOTUP);
            mPoleShotTime = POLE_SHOT_TIME;   // Paso POLE1
            yDirection = 0;
            const GsVec2D<int> newVec(poleShotX, getYUpPos()-(16<<STC));
            tryToShoot(newVec, 0, -1);
            return;
        }

    }
    else if( py > 0 )
    {
        // First check player pressed shoot button
        if( mPlaycontrol[PA_FIRE] && !m_fire_recharge_time )
        {
            m_fire_recharge_time = FIRE_RECHARGE_TIME;
            setActionForce(A_KEEN_POLE_SHOOTDOWN);
            mPoleShotTime = POLE_SHOT_TIME;   // Paso POLE1
            yDirection = 0;
            const GsVec2D<int> newVec(poleShotX, getYDownPos());
            tryToShoot(newVec, 0, 1);
            return;
        }
    }
    else if(!m_fire_recharge_time)
    {
        // First check player pressed shoot button
        if( mPlaycontrol[PA_FIRE] )
        {
            m_fire_recharge_time = FIRE_RECHARGE_TIME;
            setActionForce(A_KEEN_POLE_SHOOT);
            mPoleShotTime = POLE_SHOT_TIME;   // Paso POLE1
            yDirection = 0;
            const GsVec2D<int> newVec(getXPosition(),
                                        getYPosition()+(4<<STC));
            tryToShoot(newVec, xDirection, yDirection);
            return;
        }

        if( mPoleShotTime <= 0 )
            setAction(A_KEEN_POLE);
        yDirection = 0;
    }


    if (mActionState.jumpIsPressed && !mActionState.jumpWasPressed)
    {
        mActionState.jumpWasPressed = false;

        if ( px )
            xinertia = 8*xDirection;
        else
            xinertia = 0;

        yinertia = -80;
        mActionState.jumpTimer = 10;
        mMustHandleSlope = true;
        setAction(A_KEEN_JUMP);
        playSound( GameSound::KEEN_JUMP );
        yDirection = 1;
        mIsClimbing = false;
        m_jumped = true;
        mPoleGrabTime = 0;
        solid = true;
        mActionState.poleGrabTime = 0;
    }

    return;
}


// Paso POLE1: after a shot Keen stays still for a moment, like in NetKeen. He can fire again or jump off
bool CPlayerLevel::processPoleShot()
{
    if( mPoleShotTime <= 0 )
        return false;

    mPoleShotTime--;
    yDirection = 0;

    if( mPoleShotTime > 0 )
        performPoleHandleInput();
    else
        setAction(A_KEEN_POLE);   // the next frame he climbs or slides again, if the key is held

    return true;
}


void CPlayerLevel::processPoleClimbingSit()
{
    if( processPoleShot() )
        return;

    const int px = mPlaycontrol[PA_X];
    const int py = mPlaycontrol[PA_Y];

    Uint32 l_x_l = getXLeftPos();
    Uint32 l_x = getXMidPos();
    Uint32 l_x_r = getXRightPos();
    Uint32 l_y_up = getYUpPos()-(2<<STC);
    Uint32 l_y_down = getYDownPos();


    if ( py > 0 ) // pressed down
    {
        setAction(A_KEEN_POLE_SLIDE);
        yDirection = 1;
        processPoleSlidingDown();
        return;
    }
    else if ( py < 0 ) // pressed up
    {

        // Check for the upper side and don't let him move if the pole ends
        if( hitdetectWithTileProperty(1, l_x_l, l_y_up) ||
            hitdetectWithTileProperty(1, l_x, l_y_up) ||
            hitdetectWithTileProperty(1, l_x_r, l_y_up) )
        {
            setAction(A_KEEN_POLE_CLIMB);
            yDirection = UP;
        }
        else
        {
            setAction(A_KEEN_POLE);
            yDirection = 0;
        }

        return;
    }


    if ( px )
    {
        // This will check three points and avoid that keen falls on sloped tiles
        const int fall1 = mpMap->getPlaneDataAt(1, l_x, l_y_down+(1<<CSF));
        const CTileProperties &TileProp1 = gBehaviorEngine.getTileProperties(1)[fall1];
        const bool leavePole = (TileProp1.bup != 0);

        if ( leavePole )
        {
            mActionState.jumpWasPressed = false;
            mActionState.jumpIsPressed = true;

            int dir = 0;
            if(px < 0)
                dir = -1;
            else if(px > 0)
                dir = 1;

            xinertia = 8*dir;
            yinertia = -20;
            mActionState.jumpTimer = 10;
            mMustHandleSlope = false;
            solid = true;
            setAction(A_KEEN_JUMP);
            yDirection = 1;
            mIsClimbing = false;
            m_jumped = true;
            mPoleGrabTime = 0;
            mActionState.poleGrabTime = 0;

            return;
        }

    }

    performPoleHandleInput();
}



void CPlayerLevel::processPoleClimbingUp()
{
    if( processPoleShot() )
        return;

    Uint32 l_x_l = getXLeftPos();
    Uint32 l_x = getXMidPos();
    Uint32 l_x_r = getXRightPos();
    Uint32 l_y_up = getYUpPos()-(2<<STC);

    // Check for the upper side and don't let him move if the pole ends
    if( hitdetectWithTileProperty(1, l_x_l, l_y_up) ||
        hitdetectWithTileProperty(1, l_x, l_y_up) ||
        hitdetectWithTileProperty(1, l_x_r, l_y_up) )
    {
        setAction(A_KEEN_POLE_CLIMB);
        yDirection = UP;
    }
    else
    {
        setAction(A_KEEN_POLE);
        yDirection = 0;
    }

    performPoleHandleInput();
}



void CPlayerLevel::processPoleSlidingDown()
{
    if( processPoleShot() )
        return;

    auto l_x_l = getXLeftPos();
    auto l_x = getXMidPos();
    auto l_x_r = getXRightPos();
    auto l_y_up = getYUpPos()+(16<<STC);
    auto l_y_down = getYDownPos()+(16<<STC);

    // Check for the upper and lower side collision with the pole element.

    bool lower = false;

    lower |= hitdetectWithTileProperty(1, l_x_l, l_y_down);
    lower |= hitdetectWithTileProperty(1, l_x, l_y_down);
    lower |= hitdetectWithTileProperty(1, l_x_r, l_y_down);

    if(!lower)
    {
        solid = true;
    }
    else
    {
        solid = false;
    }

    // upper must be considered because the hand can touch the edge in that case
    bool upper = false;
    upper |= hitdetectWithTileProperty(1, l_x_l, l_y_up);
    upper |= hitdetectWithTileProperty(1, l_x, l_y_up);
    upper |= hitdetectWithTileProperty(1, l_x_r, l_y_up);
    if( upper && !blockedd )
    {
        // Slide down if there is more of the pole
        setAction(A_KEEN_POLE_SLIDE);
        yDirection = DOWN;
    }
    else
    {
        // Fall down if there isn't any pole to slide down
        mIsClimbing = false;
        yDirection = 0;
        yinertia = 0;
        solid = true;

        bool down = false;
        down |= mpMap->at(l_x_l>>CSF, l_y_down>>CSF);
        down |= mpMap->at(l_x>>CSF, l_y_down>>CSF);
        down |= mpMap->at(l_x_r>>CSF, l_y_down>>CSF);


        // Check if keen is trying to climb through the floor.
        // It's quite a strange clipping error if he succeeds.
        if( !blockedd && !down )
        {
            mActionState.jumpTimer = 0;
            mMustHandleSlope = false;
            xinertia = 8*xDirection;
            yinertia = 0;

            setAction(A_KEEN_FALL);
            playSound( GameSound::KEEN_FALL );
        }
        else
        {
            blockedd = true;
            moveUp(1<<CSF);
            moveDown(1<<CSF);

            makeHimStand();
            yDirection = 0;

            /*int yReset = -(obj->clipRects.unitY2 & 255) - 1;
            obj->posY += yReset;
            obj->clipRects.unitY2 += yReset;
            obj->clipRects.tileY2 += -1;
            obj->clipped = true;*/
            setAction(A_KEEN_LOOKDOWN);
            //CK_SetAction2(obj, &CK_ACT_keenLookDown1);

        }

        return;
    }

    if (mPlaycontrol[PA_Y] == 0)
    {
        setAction(A_KEEN_POLE);
        yDirection = 0;
    }
    else if (mPlaycontrol[PA_Y] < 0)
    {
        setAction(A_KEEN_POLE_CLIMB);
        yDirection = -1;
    }

    performPoleHandleInput();

}



void CPlayerLevel::processShootWhileStanding()
{
    if(!mReleasedShot)
    {
        if( getActionNumber(A_KEEN_SHOOT) && !getActionStatus(A_KEEN_SHOOT) )
        {
            int newx = getXPosition();

            if(xDirection > 0)
                newx = getXRightPos();
            else
                newx = getXLeftPos()-(1<<CSF);

            const int newy = getYPosition()+(6<<STC);
            const GsVec2D<int> newVec(newx, newy);
            tryToShoot(newVec, xDirection, yDirection);
        }

        if( getActionNumber(A_KEEN_SHOOT_UP) && !getActionStatus(A_KEEN_SHOOT_UP) )
        {
            const GsVec2D<int> newVec(getXMidPos()-(3<<STC), getYUpPos()-(16<<STC));
            tryToShoot(newVec, 0, -1);
        }
    }
    else
    {
        // wait until player releases the button and get back to stand status
        if( !mPlaycontrol[PA_FIRE] || Opt_AutoGun(mPlayerIdx) || HasRapidLaser(mPlayerIdx) )   // Paso K4-62a
        {
            yDirection = 0;
            if(getActionNumber(A_KEEN_SHOOT_UP))
            {
                setAction(A_KEEN_LOOKUP);
            }
            else
            {
                makeHimStand();
            }
        }
    }
}

void CPlayerLevel::verifyFalling()
{
    if (CSpriteObject::verifyForFalling())
    {
        xinertia = xDirection * 16;
        yinertia = 0;
        setAction(A_KEEN_FALL);
        playSound( GameSound::KEEN_FALL );
        mActionState.jumpTimer = 0;
        mMustHandleSlope = false;
    }
}




// Falling code
void CPlayerLevel::processFalling()
{
    // Check Keen could hang on a cliff and do so if possible
    if(checkandtriggerforCliffHanging())
        return;


    // If keen is jumping down, not because he did from an object like a platform,
    // but a tile where Keen can fall through, process this part of code and
    // check if Keen is still jumpinto through any object
    if(!pSupportedbyobject && m_jumpdown)
    {
        if(!canFallThroughTile())
            m_jumpdown = false;
    }

    if(blockedd)
    {
        playSound( GameSound::KEEN_LAND );
        makeHimStand();
        yDirection = 0;
    }

    processMovingHorizontal();

    // If Jump mode is enabled he can jump again
    // This will cancel the pole process and make Keen jump
    if( Cheat_Jump(mPlayerIdx) && mPlaycontrol[PA_JUMP] > 0 )
    {
        setAction(A_KEEN_JUMP);
        mIsClimbing = false;
        m_jumped = true;
        yinertia = 0;
        yDirection = 0;
        return;
    }

    if(m_Inventory.Item.m_special.mCanPogo)
    {

        /// While falling Keen could switch to pogo again anytime
        // but first the player must release the pogo button
        if( !mPlaycontrol[PA_POGO] )
            m_pogotoggle = false;

        // Now we can check if player wants to use it again
        if( !m_pogotoggle && mPlaycontrol[PA_POGO] )
        {
            m_jumpheight = 0;
            yinertia = 0;
            setAction(A_KEEN_POGO_START);
            m_pogotoggle = true;
        }
    }

    // Check if keen should stick to the pole
    if( mPlaycontrol[PA_Y] < 0 )
    {
        verifyforPole();
    }

    if( mPlaycontrol[PA_FIRE] && !m_fire_recharge_time )
        shootInAir();
}



void CPlayerLevel::centerView()
{
    // If keen looked up or down, this will return the camera to initial position
    if( m_camera.mRelcam.y < 0 )
    {
        m_camera.mRelcam.y += (4<<STC);
        if( m_camera.mRelcam.y > 0 )
            m_camera.mRelcam.y = 0;
    }
    else if( m_camera.mRelcam.y > 0 )
    {
        m_camera.mRelcam.y -= (4<<STC);
        if( m_camera.mRelcam.y < 0 )
            m_camera.mRelcam.y = 0;
    }
}

void CPlayerLevel::push(CGalaxySpriteObject& theObject)
{
  if(dying ||
     m_EnterDoorAttempt ||
     getActionStatus(A_KEEN_SLIDE) ||
     getActionStatus(A_KEEN_ENTER_DOOR) )
    return;

  CPlayerBase::push(theObject);

  if(onPole())
  {
    mIsClimbing = false;
    yDirection = 0;
    yinertia = 0;
    solid = true;
    setAction(A_KEEN_FALL);
  }
}


int CPlayerLevel::checkConveyorBelt()
{
    auto l_x_l = getXLeftPos();
    auto l_x = getXMidPos();
    auto l_x_r = getXRightPos();
    auto l_y_down = getYDownPos()+(1<<STC);

    int tileID1 = mpMap->getPlaneDataAt(1, l_x_l, l_y_down);
    int tileID2 = mpMap->getPlaneDataAt(1, l_x, l_y_down);
    int tileID3 = mpMap->getPlaneDataAt(1, l_x_r, l_y_down);

    std::vector<CTileProperties> &tileProp = gBehaviorEngine.getTileProperties(1);

    const CTileProperties &TileProp1 = tileProp[tileID1];
    const CTileProperties &TileProp2 = tileProp[tileID2];
    const CTileProperties &TileProp3 = tileProp[tileID3];


    if( TileProp1.bup == 0x29 || TileProp2.bup == 0x29 || TileProp3.bup == 0x29)
    {
        return RIGHT;
    }
    else if( TileProp1.bup == 0x31 || TileProp2.bup == 0x31 || TileProp3.bup == 0x31)
    {
        return LEFT;
    }

    return 0;
}



void CPlayerLevel::process()
{
    // Paso K4-78b: moves the camera; with a look key held it aims a bit away from Keen, and only for this moment
    auto processCameraWithLook = [&](const bool alive)
    {
        const auto normal = m_camera.mRelcam;
        if (LookKeys_Process(mPlayerIdx, alive))
        {
            const int limitX = int(mpMap->m_width << CSF);
            const int limitY = int(mpMap->m_height << CSF);
            const int x = getXPosition(), y = getYPosition();
            // never outside the map, and not farther than the normal look up/down
            const int relY = std::max(-MAX_SCROLL_VIEW, std::min(normal.y + sLookY, MAX_SCROLL_VIEW));
            if (sLookX != 0)
                m_camera.mRelcam.x = std::max(0, std::min(x + normal.x + sLookX, limitX)) - x;
            if (sLookY != 0)
                m_camera.mRelcam.y = std::max(0, std::min(y + relY, limitY)) - y;
        }
        // Paso CAM4: on the floor, on a platform, hanging or on a pole. In the air the view waits, like in the original
        // Paso CAM5: the first frame of a jump counts as air
        const bool jumpsOff = (yinertia < 0 && !pSupportedbyobject);
        m_camera.mSettle = alive && !mDying && ((blockedd && !jumpsOff) || pSupportedbyobject || onPole() ||
                                                getActionNumber(A_KEEN_HANG));
        m_camera.mInAir = alive && !m_camera.mSettle;   // Paso CAM5
        processCamera();
        m_camera.mSettle = false;
        m_camera.mInAir = false;
        m_camera.mRelcam = normal;
    };

    // Paso K23-0: this Keen let go of UP: the switches work again
    if (mPlayerIdx >= 0 && mPlayerIdx < 8 && mPlaycontrol[PA_Y] >= 0)
        sSwitchUpHeld[mPlayerIdx] = false;

    // Paso K4-75g: Server: press the switches that the clients used
    if (!sNetSwitches.empty())
    {
        const auto presses = sNetSwitches;
        sNetSwitches.clear();
        NetSwitch_Tell();   // Paso BRG1: before, the others saw the bridge move up to 1 second later
        std::vector<CTileProperties> &Tile = gBehaviorEngine.getTileProperties(1);
        for (const auto &press : presses)
        {
            const int tile = mpMap->at(press.first, press.second, 1);
            if (tile <= 0 || tile + 1 >= (int)Tile.size())
                continue;
            if (gBehaviorEngine.getEpisode() == 6 && (tile == 0x439 || tile == 0x43C))   // Paso K6-1: a big switch of Keen 6
            {
                const auto oldInertia = yinertia;
                yinertia = 0;
                sSwitchFromNet = true;
                if (tile == 0x439)
                    TurnGiantSwitchOn(press.first, press.second);
                else
                    TurnGiantSwitchOff(press.first, press.second);
                sSwitchFromNet = false;
                yinertia = oldInertia;
                continue;
            }
            const int flag = Tile[tile].behaviour;
            if (flag != MISCFLAG_SWITCHPLATON && flag != MISCFLAG_SWITCHPLATOFF && flag != MISCFLAG_SWITCHBRIDGE)
                continue;   // there is no switch there

            playSound( GameSound::GUN_CLICK );
            if (flag == MISCFLAG_SWITCHBRIDGE)
                PressBridgeSwitch(press.first << CSF, press.second << CSF);
            else
                PressPlatformSwitch(press.first << CSF, press.second << CSF);

            // the picture of the switch, like in verifySwitches()
            mpMap->setTile(press.first, press.second, switchPartnerTile(Tile, tile), true, 1);   // Paso K23-0
        }
    }

    // Paso K5-2b: Server: this Keen's player opened the security door on his PC: do it here too
    for (size_t k = 0; k < sNetCardDoors.size(); k++)
    {
        const NetCardDoor door = sNetCardDoors[k];
        if (door.slot != mPlayerIdx)
            continue;
        sNetCardDoors.erase(sNetCardDoors.begin() + k);
        const int tile = mpMap->at(door.tx, door.ty, 1);
        const auto &props = gBehaviorEngine.getTileProperties(1);
        if (mDying || mIsDead || m_Inventory.Item.m_keycards <= 0 || tile <= 0 || tile >= (int)props.size() ||
            props[tile].behaviour != MISCFLAG_KEYCARDDOOR)
            break;
        m_Inventory.Item.m_keycards = 0;
        playSound(GameSound::OPEN_EXIT_DOOR);
        spawnObj( new CSecurityDoor(getMapPtr(), 0, (door.tx-1)<<CSF, (door.ty-3)<<CSF) );
        NetCard_Started();
        mTarget = getPosition();   // his own PC moves him to the middle of the door
        setAction(A_KEEN_ENTER_DOOR);
        mExitDoorTimer = 110;
        m_EnterDoorAttempt = true;
        break;
    }
    if (mExitDoorTimer > 0 && IsNetCopy(mPlayerIdx))
        mTarget = getPosition();   // his own PC walks him to the middle of the door: here we only wait

    // Paso K4-60c2: give Keen his normal picture back before anything else looks at it
    const int me = mPlayerIdx;
    const bool canThrow = DEATHMATCH && gBehaviorEngine.getEpisode() >= 4 && me >= 0 && me < 8;   // Paso K56-1: also Keen 5 and 6
    if (me >= 0 && me < 8)
    {
        if (sThrowDrawn[me])
            mSpriteIdx = sThrowRealSprite[me];
        sThrowDrawn[me] = false;
        if (!canThrow || mDying || mIsDead || mExitTouched)
            sThrowKind[me] = THROW_NONE;
    }

    if(mDying)
    {
        setActionSprite();
    }

    if(mIsDead) // If this player is dead, the camera still runs,
    {       // in case a second player inherits the camera lead
        processCameraWithLook(false);   // Paso K4-78b
        return;
    }

    if(mExitTouched)
    {
        return;
    }

    if(!mDying)
    {
        processInput();

        // If no clipping was triggered change solid state of keen
        noclipping = Cheat_Noclip(mPlayerIdx);

        if(pSupportedbyobject)
        {
            blockedd = true;
        }


        if ( mPoleGrabTime < MAX_POLE_GRAB_TIME )
        {
            mPoleGrabTime++;
        }

        // Paso K4-60c2: the bomb key starts the throwing animation (also on the client, for his own Keen)
        if (canThrow)
        {
            const bool held = gInput.getHoldedCommand(mPlayerCtrlNum, IC_BOMB);
            const bool pressed = held && !sBombHeld[me];
            sBombHeld[me] = held;
            if (!held)
                sLastX[me] = mPlaycontrol[PA_X];

            // Paso BMB2: "dontdraw" does not always mean that he is away: on a platform it is the platform that
            // draws him, and with the shield he blinks. There he can throw
            const bool blinks = NetDM_IsShielded(me) || (NetTest_GetPlayerFlags(me) & 4);
            const bool away = dontdraw && pSupportedbyobject == nullptr && !blinks;

            if (pressed && sThrowKind[me] == THROW_NONE && !away && !mExitDoorTimer)
            {
                const bool onPole = isOneOfActionNumbers(A_KEEN_POLE, A_KEEN_RUN);
                const bool inAir = isOneOfActionNumbers(A_KEEN_POGO_START, A_KEEN_HANG);
                const bool onGround = isOneOfActionNumbers(A_KEEN_STAND, A_KEEN_DIE) ||
                                      isOneOfActionNumbers(A_KEEN_SHOOT, A_KEEN_ACTION_4) ||
                                      getActionNumber(A_KEEN_RUN);
                const bool down = (mPlaycontrol[PA_Y] > 0);

                if (!onPole && !inAir && !onGround)
                {
                    // hanging, climbing, crossing a door...: he can't throw now
                }
                else if (gHudBombs[me] <= 0)
                {
                    playSound( GameSound::GUN_CLICK );
                }
                else
                {
                    sThrowTime[me] = 0;
                    sThrowDone[me] = false;
                    if (onPole)
                    {
                        sThrowKind[me] = down ? THROW_POLE_DOWN : THROW_POLE;
                        yDirection = 0;
                        setAction(A_KEEN_POLE);
                    }
                    else if (inAir)
                    {
                        sThrowKind[me] = down ? THROW_AIR_DOWN : THROW_AIR;
                        if (isOneOfActionNumbers(A_KEEN_POGO_START, A_KEEN_JUMP))
                        {
                            setAction(A_KEEN_FALL);    // he puts the pogo away
                            m_pogotoggle = true;
                        }
                    }
                    else
                    {
                        sThrowKind[me] = THROW_GROUND;
                        xinertia = 0;
                        yDirection = 0;
                        makeHimStand();
                    }
                }
            }
        }

        // Paso K4-60c2: on the floor or on a pole Keen stops until the animation ends; in the air he keeps moving
        const int throwKind = canThrow ? sThrowKind[me] : int(THROW_NONE);
        if (throwKind == THROW_GROUND)
            verifyFalling();   // the floor may be gone (a platform)
        else if (throwKind != THROW_POLE && throwKind != THROW_POLE_DOWN)
            (this->*mp_processState)();
    }
    else // Otherwise keen is dying
    {
        // Might happen if dopefish eats keen
        if(mp_processState == &CPlayerBase::processGetEaten)
        {
            processGetEaten();
        }
        else
        {
            processDying();
        }
    }


    if(mpMap->mFuseInLevel && mpMap->mNumFuses == 0)
    {
        // TODO: Need to spawn other messages here!
        gMusicPlayer.stop();

        m_Inventory.Item.m_gem.clear();
        m_Inventory.Item.fuse_levels_completed++;
        mpMap->mFuseInLevel = false;
        NetTest_Notice("ALL FUSES BROKEN!");   // Paso K5-2b: only the host sees the box, so tell everybody

        std::vector<CMessageBoxGalaxy*> msgs;

        bool specialLevel = false;

        const auto level = mpMap->getLevel();

        if(level == 13)
        {
            specialLevel = true;
            m_Inventory.Item.fuse_level_secret_completed = true;
        }

        const std::string fuse_msg = gBehaviorEngine.getString( (specialLevel) ? "FUSE_WONDER" : "FUSE_CASUAL");

        playSound( GameSound::FUSE_BREAK, SoundPlayMode::PLAY_PAUSEALL );

        gEffectController.setupEffect(new CDimDark(8));

        auto evExit = new EventExitLevel(level, true, false, mPlayerIdx);
        evExit->playSound = true;


        msgs.push_back( new CMessageBoxBitmapGalaxy( mSprVar,
                            fuse_msg,
                            *gGraphics.getBitmapFromStr(mSprVar, "KEENTHUMBSUP"),
                            LEFT,
                            false,
                            evExit) );

        showMsgVec( msgs );

        return;
    }


    // Make the fire recharge time decreased if player
    // is not pressing firing button
    // or AutoGun feature is enabled
    if(m_fire_recharge_time)
    {
        // Paso K4-62a: the rapid laser also shoots while FIRE is held, but waits twice as long as AutoGun
        const auto autofire = Opt_AutoGun(mPlayerIdx) ||
                              (HasRapidLaser(mPlayerIdx) && (++sRapidTick[mPlayerIdx] % 2) == 0);
        if(!mPlaycontrol[PA_FIRE] || autofire)
        {
            m_fire_recharge_time--;
        }
    }

    processLevelMiscFlagsCheck();

    if(mDying)
    {
        return;
    }

    // Paso K4-60c2: Deathmatch: the throwing animation goes on; at the right moment the bomb leaves the hand
    if (canThrow && sThrowKind[me] != THROW_NONE)
    {
        const bool onPole = isOneOfActionNumbers(A_KEEN_POLE, A_KEEN_RUN);
        const bool inAir = isOneOfActionNumbers(A_KEEN_POGO_START, A_KEEN_HANG);
        const bool onGround = isOneOfActionNumbers(A_KEEN_STAND, A_KEEN_DIE) || getActionNumber(A_KEEN_RUN);
        int &kind = sThrowKind[me];
        int &time = sThrowTime[me];
        time++;

        // Did he land, fall or grab a pole in the middle of it?
        const bool wasAir = (kind == THROW_AIR || kind == THROW_AIR_DOWN);
        if (wasAir && onGround)
        {
            if (sThrowDone[me])
                kind = THROW_NONE;
            else
            {
                kind = THROW_GROUND;   // finish it standing
                xinertia = 0;
                makeHimStand();
            }
        }
        else if (wasAir && onPole)
            kind = sThrowDone[me] ? THROW_NONE : THROW_POLE;
        else if (kind == THROW_GROUND && inAir)
            kind = THROW_AIR;
        else if (!onPole && !inAir && !onGround)
            kind = THROW_NONE;         // grabbed a ledge: no throw, the bomb is not spent

        const int releaseTime = (kind == THROW_GROUND) ? 12 : 9;
        const int endTime     = (kind == THROW_GROUND) ? 22 : 19;

        if (kind != THROW_NONE && !sThrowDone[me] && time >= releaseTime)
        {
            sThrowDone[me] = true;
            const bool isClient = (NetTest_GetServerLevel() >= 0);
            if (isClient && (me != NetTest_GetMySlot() || gHudBombs[me] <= 0))
            {
                playSound( GameSound::SPRITE_SHOT );   // client: the server throws the real bomb
            }
            else if (gHudBombs[me] > 0)
            {
                // Paso K4-68b: a client sees its own bomb right away; the server counts the bombs and does the damage
                if (!isClient)
                    gHudBombs[me]--;
                const int dir = (xDirection < 0) ? -1 : 1;
                const int keyX = (mPlaycontrol[PA_X] != 0) ? mPlaycontrol[PA_X] : sLastX[me];

                // How it is thrown: 0 = straight, 1 = forward, 2 = UP, 3 = UP and forward
                int how = 0;
                if (mPlaycontrol[PA_Y] < 0) how += 2;
                if (keyX * dir > 0)         how += 1;
                static const int groundX[4] = { 50, 120, 40, 100 };
                static const int airX[4]    = { 50, 100, 40, 100 };
                static const int poleX[4]   = { 50, 120, 0, 100 };
                static const int groundY[4] = { 0, -30, -170, -90 };   // also on a pole
                static const int airY[4]    = { 0, -30, -170, -70 };
                int velX = (kind == THROW_AIR) ? airX[how] : (kind == THROW_POLE) ? poleX[how] : groundX[how];
                int velY = (kind == THROW_AIR) ? airY[how] : groundY[how];
                const int x = getXMidPos() - (8<<STC);
                int y = getYUpPos() + (2<<STC);
                if (kind == THROW_AIR_DOWN || kind == THROW_POLE_DOWN)   // straight down
                {
                    velX = 0;
                    velY = 140;
                    y = getYMidPos();
                }
                spawnObj( new CBomb(mpMap, x, y, dir, velX, velY, me) );
            }
        }
        if (time >= endTime)
            kind = THROW_NONE;
    }

    if(!mExitDoorTimer)
    {
        // Run very fast
        if(mPlaycontrol[PA_RUN])
        {
            if(xDirection == LEFT )
                moveLeft( m_Action.h_anim_move<<1 );
            else if(xDirection == RIGHT )
                moveRight( m_Action.h_anim_move<<1 );
        }


        // Paso K4-59c2: a Keen who is still crossing a door must not vanish when the animation ends
        if(!processActionRoutine() && !getActionNumber(A_KEEN_ENTER_DOOR))
        {
            exists = false;
        }
    }


    if(!mDying && !mExitTouched)
    {
        processExiting();

        processCameraWithLook(true);   // Paso K4-78b

        performCollisions();

        void (CPlayerBase::*PogoProcess)() = static_cast<void (CPlayerBase::*)()>(&CPlayerLevel::processPogo);
        void (CPlayerBase::*FallProcess)() = static_cast<void (CPlayerBase::*)()>(&CPlayerLevel::processFalling);

        // It's not always desired to push out
        if( (mp_processState != PogoProcess) &&
            (mp_processState != FallProcess) )
        {
            processPushOutCollision();
        }
    }


    // Paso K4-60c2: while he throws, Keen is drawn with the pictures of NetKeen
    if (canThrow && sThrowKind[me] != THROW_NONE && !mDying && !mExitTouched)
    {
        const bool left = (xDirection < 0);
        const int t = sThrowTime[me];
        const int second = (t < 8) ? 0 : 1;
        int pic = 0;
        switch (sThrowKind[me])
        {
            case THROW_GROUND:    pic = (left ? 0 : 3) + ((t < 4) ? 0 : (t < 8) ? 1 : 2); break;
            case THROW_AIR:       pic = (left ? 6 : 8) + second;   break;
            case THROW_AIR_DOWN:  pic = 10 + second;               break;
            case THROW_POLE:      pic = (left ? 12 : 14) + second; break;
            case THROW_POLE_DOWN: pic = (left ? 18 : 16) + second; break;
        }
        sThrowRealSprite[me] = mSpriteIdx;
        sThrowDrawn[me] = true;
        mSpriteIdx = gNetKeenSpriteBase + THROW_FIRST_PICTURE + pic;
    }

    // Conveyor Belt in Keen 6 (but can work in 4 and 5)
    const auto conveyorBeltDir = checkConveyorBelt();
    if(conveyorBeltDir)
    {
        moveXDir(conveyorBeltDir*BELT_SPEED);
    }
}

bool CPlayerLevel::verifyAndToggleZapper(const int lx, const int ly)
{
    Uint32 targetXY = mpMap->getPlaneDataAt(2, lx, ly);

    Uint32 newX = targetXY >> 8;
    Uint32 newY = targetXY & 0xFF;

    const int zapperTile = mpMap->getPlaneDataAt(1, newX<<CSF, newY<<CSF);

    if(zapperTile >= 0xA68 && zapperTile <= 0xA6A )
    {
    disableZapper(newX, newY);
    }
    else if(zapperTile == 0xA6B ) // On Keen 6 this seems to be the zapper
    {
    enableZapper(newX, newY);
    }
    else
    {
      return false;
    }

    return true;
}

bool CPlayerLevel::verifyAndToggleBridge(const int lx, const int ly)
{
    Uint32 targetXY = mpMap->getPlaneDataAt(2, lx, ly);

    Uint32 newX = targetXY >> 8;
    Uint32 newY = targetXY & 0xFF;

    auto &Tile = gBehaviorEngine.getTileProperties(1);
    const int zapperTile = mpMap->getPlaneDataAt(1, newX<<CSF, newY<<CSF);
    const int flag = Tile[zapperTile].behaviour;

    if(flag == 18 )
    {
      toggleBridge(newX, newY);
    }
    else
    {
      return false;
    }

    return true;
}



void CPlayerLevel::TurnGiantSwitchOff(const int x, const int y)
{
    const int tile = mpMap->at(x, y);

    if(tile != 0x43C || yinertia > 0)
    return;

    // Paso K6-1: online, only the PC of each player decides that he hits a big switch, and it tells the server
    if (!sSwitchFromNet)
    {
        if (IsNetCopy(mPlayerIdx))
            return;
        NetTest_SendGemPlaced(x, y);   // (does nothing if we are not a client)
    }
    NetOwnTiles own(*mpMap);   // Paso BRG1
    NetSwitch_Tell();

    for(int i=-1 ; i<=0 ; i++)
    {
    for(int j=-1 ; j<=1 ; j++)
    {
        const int tile = mpMap->at(x+i, y+j);
        mpMap->setTile( x+i, y+j, tile-3, true );
    }
    }

    std::vector<CTileProperties> &Tile = gBehaviorEngine.getTileProperties(1);
    const int x_csf = x<<CSF;
    const int y_csf = y<<CSF;

    Uint32 tile_no = mpMap->getPlaneDataAt(1, x_csf, y_csf);
    int flag = Tile[tile_no].behaviour;

    // pressing a switch
    playSound( GameSound::GUN_CLICK );

    if(flag == 18)
    {
        PressBridgeSwitch(x_csf, y_csf);
    }
    else
    {
        if( verifyAndToggleZapper(x_csf, y_csf) )
        {
            return;
        }

        if( verifyAndToggleBridge(x_csf, y_csf) )
        {
            return;
        }

        PressPlatformSwitch(x_csf, y_csf);
    }
}

void CPlayerLevel::TurnGiantSwitchOn(const int x, const int y)
{
    const int tile = mpMap->at(x, y);

    if(tile != 0x439 || yinertia < 0)
    return;

    // Paso K6-1: online, only the PC of each player decides that he hits a big switch, and it tells the server
    if (!sSwitchFromNet)
    {
        if (IsNetCopy(mPlayerIdx))
            return;
        NetTest_SendGemPlaced(x, y);   // (does nothing if we are not a client)
    }
    NetOwnTiles own(*mpMap);   // Paso BRG1
    NetSwitch_Tell();

    playSound( GameSound::GUN_CLICK );

    for(int i=-1 ; i<=0 ; i++)
    {
    for(int j=-1 ; j<=1 ; j++)
    {
        const int tile = mpMap->at(x+i, y+j);
        mpMap->setTile( x+i, y+j, tile+3, true );
    }
    }

    std::vector<CTileProperties> &Tile = gBehaviorEngine.getTileProperties(1);
    const int x_csf = x<<CSF;
    const int y_csf = y<<CSF;

    Uint32 tile_no = mpMap->getPlaneDataAt(1, x_csf, y_csf);
    int flag = Tile[tile_no].behaviour;

    // pressing a switch
    playSound( GameSound::GUN_CLICK );

    if(flag == 18 )
    {
    PressBridgeSwitch(x_csf, y_csf);
    }
    else
    {
      if( verifyAndToggleZapper(x_csf, y_csf) )
    return;

      if( verifyAndToggleBridge(x_csf, y_csf) )
      return;

      PressPlatformSwitch(x_csf, y_csf);
    }
}



int CPlayerLevel::checkSolidU(int x1, int x2, int y1, const bool push_mode )
{
    if(mDying)  return 0;

    if(hitdetectWithTilePropertyHor(1, x1, x2, y1-COLLISION_RES, 1<<CSF))
        return 0;

    std::vector<CTileProperties> &TileProperty = gBehaviorEngine.getTileProperties();

    y1 -= COLLISION_RES;

    // Check for sloped tiles here. They must be handled differently
    if(solid && !noclipping)
    {
        int8_t blocked;

        if(mIsClimbing)
        {
            x1 += 4*COLLISION_RES;
            x2 -= 4*COLLISION_RES;
        }

        for(int c=x1 ; c<=x2 ; c += COLLISION_RES)
        {
            blocked = TileProperty[mpMap->at(c>>CSF, y1>>CSF)].bdown;

            if(blocked == 33)
            {
                TurnGiantSwitchOff(c>>CSF, y1>>CSF);

                if(!Cheat_Jump(mPlayerIdx))
                {
                    playSound( GameSound::KEEN_BUMPHEAD );

                    if (blockedu > 1)
                    {
                        yinertia += 16;
                        if (yinertia < 0)
                            yinertia = 0;
                    }
                    else
                    {
                        if( yinertia<0 )
                            yinertia = 0;
                    }
                    mActionState.jumpTimer = 0;
                    mMustHandleSlope = false;
                }

                return 1;
            }

            if(blocked == 17 && mIsClimbing)
                return 0;

            if( blocked >= 2 && blocked <= 7 && checkslopedU(c, y1, blocked))
                return blocked;
        }

        blocked = TileProperty[mpMap->at(x2>>CSF, y1>>CSF)].bdown;

        if( blocked >= 2 && blocked <= 7 && checkslopedU(x2, y1, blocked ))
            return 1;

        if(blocked == 17 && mIsClimbing)
            return 0;
    }

    return CSpriteObject::checkSolidU(x1, x2, y1+COLLISION_RES, push_mode);
}


int CPlayerLevel::checkSolidD( int x1, int x2, int y2, const bool push_mode )
{
    std::vector<CTileProperties> &TileProperty = gBehaviorEngine.getTileProperties();

    // Negativ values not allowed
    if(y2 < 0)
        return 0;


    if(mDying)  return 0;

    y2 += COLLISION_RES;

    // Check for sloped tiles here. They must be handled differently
    if(solid && !noclipping)
    {
        int8_t blockedu;

        if(mIsClimbing)
        {
            x1 += 4*COLLISION_RES;
            x2 -= 4*COLLISION_RES;
        }

        for(int c=x1 ; c<=x2 ; c += COLLISION_RES)
        {
            blockedu = TileProperty[mpMap->at(c>>CSF, y2>>CSF)].bup;

            if(blockedu == 33)
            {
                TurnGiantSwitchOn(c>>CSF, y2>>CSF);

                const int action = getActionNumber();

                if ( action >= A_KEEN_POGO_START && action <= A_KEEN_POGO_HIGH && mActionState.jumpTimer == 0)
                {
                    yinertia = evalVertPogoInertia();
                    playSound( GameSound::KEEN_POGO );
                    mActionState.jumpTimer = 24;
                    mMustHandleSlope = true;
                    setAction(A_KEEN_POGO_UP);
                    return 1;
                }
            }

            if( blockedu == 17 && mIsClimbing)
                return 0;

            if( blockedu >= 2 && blockedu <= 7 && checkslopedD(c, y2, blockedu) )
                return blockedu;
        }

        blockedu = TileProperty[mpMap->at(x2>>CSF, y2>>CSF)].bup;

        if(blockedu == 17 && mIsClimbing)
            return 0;

        if( blockedu >= 2 && blockedu <= 7 && checkslopedD(x2, y2, blockedu)  )
            return blockedu;
    }


    if( ( (y2>>STC) != ((y2>>CSF)<<TILE_S) ) && !push_mode )
        return 0;


    // Check for down from the object
    if(solid && !noclipping)
    {
        int8_t blocked;
        for(int c=x1 ; c<=x2 ; c += COLLISION_RES)
        {
            blocked = TileProperty[mpMap->at(c>>CSF, y2>>CSF)].bup;

            if(blocked)
            {
                if( blocked < 2 || blocked > 7 )
                {
                    int8_t blockedd = TileProperty[mpMap->at(c>>CSF, y2>>CSF)].bdown;

                    if(blockedd == 0 && m_jumpdown)
                        return 0;

                    if(blockedd == 33) // keen 6 Giant switch
                        return 0;

                    return blocked;
                }
            }
        }

        blocked = TileProperty[mpMap->at((x2-(1<<STC))>>CSF, y2>>CSF)].bup;
        if(blocked)
        {
            if( blocked < 2 || blocked > 7 )
                return blocked;
        }
    }


    if( (Uint32)y2 > ((mpMap->m_height)<<CSF) )
    {
        kill(true, true);
    }

    return 0;
}



}
