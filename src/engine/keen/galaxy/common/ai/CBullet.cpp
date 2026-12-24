/*
 * CBullet.cpp
 *
 *  Created on: 01.12.2010
 *      Author: gerstrong
 */

#include "CBullet.h"
#include "CPlayerLevel.h"
#include <base/audio/Audio.h>
#include <engine/core/CBehaviorEngine.h>
#include "engine/keen/vorticon/ai/DMConfig.h"   // Paso K4-59a: the same Deathmatch values as Keen 1
#include <algorithm>
extern int gHudHealth[8];         // Paso K4-59a: health of each player; lives in CHUD.cpp
bool NetDM_IsShielded(int idx);   // Paso K4-59a: lives in CMapPlayGalaxy.cpp
int NetDM_DamageOf(int shooter, int damage);   // Paso K4-64a: lives in CMapPlayGalaxy.cpp
#include <graphics/GsGraphics.h>   // Paso K4-60c1
// Paso K4-60c1: pictures of the bomb, counted from gNetKeenSpriteBase (same order as NetKeenGfx.h)
extern int gNetKeenSpriteBase;    // lives in CEGAGraphicsGalaxy.cpp
enum { NK_BOMB_FLYING = 0, NK_BOMB_SMOKE = 1, NK_BOMB_BLAST1 = 2, NK_BOMB_BLAST2 = 3 };

size_t bulletActionMap[] =
{
    0x1738,
    0x1502,
    0x153E,
    0x15A4  // k6demo
};

extern bool DEATHMATCH;   // Paso K4-48b: in Deathmatch shots always hit other Keens
extern bool gTeams;                   // Paso K4-55a: the TEAMS option
int NetTest_GetPlayerTeam(int slot);  // Paso K4-55a: lives in NetTest.cpp (0 = RED, 1 = BLUE)
extern int gFrags[8];         // Paso K4-48c: kills of each player (shared with Keen 1)
void NetTest_SetKiller(int victim, int killer);   // Paso K4-56a: lives in NetTest.cpp
int NetTest_GetServerLevel(); // Paso K4-48c: -1 = we are not a client (server or local game)

namespace galaxy
{

CBullet::CBullet(std::shared_ptr<CMap> pMap, const Uint16 foeID, const Uint32 x, const Uint32 y,
                 const int xDir, const int yDir, const int sprVar, const bool silent) :
CGalaxySpriteObject(pMap, foeID, x, y, sprVar),
mReversed(false)
{
    mMustHandleSlope = true;
    mDamage = DM_LASER_DAMAGE;   // Paso K4-61a
    xDirection = xDir;
    yDirection = yDir;
    
    // Paso K4-48d1c: safety: a shot without direction would float still forever
    if (xDirection == 0 && yDirection == 0)
        xDirection = -1;   // the Keen spawns it on his left side in that case

    const auto isDemo = gBehaviorEngine.isDemo();
    const auto ep = gBehaviorEngine.getEpisode();

    const size_t offsetIndex = isDemo ? 3 : ep - 4;

    setupGalaxyObjectOnMap(bulletActionMap[offsetIndex], A_KEENSHOT_MOVING);
    setActionSprite();
    calcBoundingBoxes();
    if (!silent)   // Paso K4-60c4
        playSound( GameSound::KEEN_FIRE );
}


void CBullet::getTouchedBy(CSpriteObject& theObject)
{
    // Paso K4-48b2: a shot that already hit something can't hit again
    // (otherwise it restarts its star animation forever over a Keen that didn't die)
    if( mIsDead || getActionNumber(A_KEENSHOT_IMPACT) )
        return;

    if( CPlayerLevel *player = dynamic_cast<CPlayerLevel*>(&theObject) )
    {
        if(mReversed) // Happens usually in Episode 6
        {
            player->stun();
            mIsDead = true;
            setAction(A_KEENSHOT_IMPACT);
        }

        // Friendly fire?
        const auto optFFire = gBehaviorEngine.mOptions[GameOption::ALLOWPKING];

        if(!optFFire.value && !DEATHMATCH)   // Paso K4-48b: Deathmatch = always on
            return;

        // Paso K4-55a: TEAMS: a shot goes through our own team
        if (DEATHMATCH && gTeams &&
            NetTest_GetPlayerTeam(player->getSpriteVariantIdx()) == NetTest_GetPlayerTeam(getSpriteVariantIdx()))
            return;

        if( player->getSpriteVariantIdx() != getSpriteVariantIdx() )
        {
            const bool wasAlive = !player->mDying;   // Paso K4-48c
            // Paso K4-59a: Deathmatch: a shot takes some health; the Keen dies when nothing is left
            const int victim = player->getSpriteVariantIdx();
            bool dies = (NetTest_GetServerLevel() < 0);   // Paso K4-68a: on a client nobody dies here, the server decides
            if (DEATHMATCH && victim >= 0 && victim < 8)
            {
                dies = false;
                if (NetTest_GetServerLevel() < 0 && wasAlive && !NetDM_IsShielded(victim))
                {
                    gHudHealth[victim] -= NetDM_DamageOf(getSpriteVariantIdx(), mDamage);   // Paso K4-64a
                    dies = (gHudHealth[victim] <= 0);
                }
            }
            if (dies)
                player->kill(false);
            if (dies && DEATHMATCH && !player->mDying && victim >= 0 && victim < 8)
                gHudHealth[victim] = std::max(1, gHudHealth[victim]);   // could not die now (entering a door)
            // Paso K4-48c: a Keen that was alive died now -> one frag for the shooter
            // (only the server or a local game counts; clients get the score from the server)
            const int shooter = getSpriteVariantIdx();
            if (DEATHMATCH && wasAlive && player->mDying &&
                NetTest_GetServerLevel() < 0 && shooter >= 0 && shooter < 8)
            {
                gFrags[shooter]++;
                NetTest_SetKiller(player->getSpriteVariantIdx(), shooter);   // Paso K4-56a: for the obituary
            }
            // Paso K4-48b: the shot stops where it hit the Keen
            setAction(A_KEENSHOT_IMPACT);
            playSound( GameSound::SHOT_HIT );
            mIsDead = true;
        }
    }
}



bool CBullet::calcVisibility()
{
    return true;
}


void CBullet::process()
{
    if( !getActionNumber(A_KEENSHOT_IMPACT) && (blockedd || blockedu || blockedl || blockedr || onslope) )
    {
        setAction(A_KEENSHOT_IMPACT);
        playSound( GameSound::SHOT_HIT );
        mIsDead = true;
    }

    // Paso K4-61a: the side shots of the triple laser open up while they fly
    if (mDrift != 0 && !mIsDead)
    {
        if (xDirection != 0)
            moveYDir(mDrift);
        else
            moveXDir(mDrift);
    }

    if(!processActionRoutine())
    {
            exists = false;
    }
}

// ---- Paso K4-60c1: the bomb ----

std::vector<BombHit> gBombHits;   // Paso K4-60c3

// Paso K4-60c4: a bomb does to a monster the same as a shot. True if it is a monster that shots can hit
bool Bomb_HitMonster(CSpriteObject &obj, std::shared_ptr<CMap> map)
{
    if (!obj.exists || obj.mIsDead || obj.cansupportplayer ||
        dynamic_cast<CPlayerBase*>(&obj) || dynamic_cast<CBullet*>(&obj) || dynamic_cast<CBomb*>(&obj))
        return false;
    CBullet shot(map, 0, obj.getXMidPos(), obj.getYMidPos(), 1, 0, 0, true);   // an invisible, silent shot
    obj.getTouchedBy(shot);
    return shot.mIsDead || shot.getActionNumber(A_KEENSHOT_IMPACT);
}

// Paso K4-60c3: touching an enemy Keen makes it explode at once (the explosion does the damage)
void CBomb::getTouchedBy(CSpriteObject &theObject)
{
    if (mExploding)
        return;
    if (Bomb_HitMonster(theObject, mpMap))   // Paso K4-60c4
    {
        explode();
        return;
    }
    auto *player = dynamic_cast<CPlayerLevel*>(&theObject);
    if (player == nullptr || player->mDying || player->dontdraw)
        return;
    const int other = player->getPlayerIdx();
    if (other == mThrower)
        return;   // not in the hand of the thrower
    if (gTeams && NetTest_GetPlayerTeam(other) == NetTest_GetPlayerTeam(mThrower))
        return;   // TEAMS: it flies through our own team
    explode();
}

CBomb::CBomb(std::shared_ptr<CMap> pMap, const int x, const int y,
             const int xDir, const int velX, const int velY, const int thrower) :
CGalaxySpriteObject(pMap, 0, x, y, 0),
mVelX(velX * xDir),
mVelY(velY),
mThrower(thrower)
{
    xDirection = xDir;
    mMustHandleSlope = false;   // it bounces on slopes, it does not slide on them
    mSpriteIdx = gNetKeenSpriteBase + NK_BOMB_FLYING;
    calcBoundingBoxes();
    if (velX != 0)
        processMove(384 * xDir, 0);   // leave the hand: 3/4 of a tile, a wall stops it
    playSound( GameSound::SPRITE_SHOT );
}

void CBomb::showBlast(const int picture)
{
    mSpriteIdx = gNetKeenSpriteBase + picture;
    GsSprite &spr = gGraphics.getSprite(0, mSpriteIdx);
    moveToForce(mCenterX - ((spr.getWidth() / 2) << STC),
                mCenterY - ((spr.getHeight() / 2) << STC));
}

void CBomb::explode()
{
    mExploding = true;
    mTime = 0;
    solid = false;
    mCenterX = getXMidPos();
    mCenterY = getYMidPos();
    showBlast(NK_BOMB_BLAST1);
    playSound( GameSound::MINE_EXPLOSION );
    gBombHits.push_back({ mCenterX, mCenterY, mThrower });   // Paso K4-60c3
}

// Paso K4-66a2: poles go through floors by a hole; the game marks that tile with a 17
static const int POLE_HOLE = 17;

// Puts the bomb in the middle of the hole, so its sides do not catch on the floor around it
void CBomb::centerOnTile(const int tileX)
{
    m_Pos.x = (tileX << CSF) + (1 << (CSF - 1)) - int(m_BBox.x1 + m_BBox.x2) / 2;
}

int CBomb::checkSolidU(int x1, int x2, int y1, const bool push_mode)
{
    const int tx = ((x1 + x2) / 2) >> CSF;
    const int ty = (y1 - COLLISION_RES) >> CSF;
    if (solid && tx >= 0 && ty >= 0 && tx < int(mpMap->m_width) && ty < int(mpMap->m_height) &&
        gBehaviorEngine.getTileProperties()[mpMap->at(tx, ty)].bdown == POLE_HOLE)
    {
        centerOnTile(tx);
        return 0;
    }
    return CGalaxySpriteObject::checkSolidU(x1, x2, y1, push_mode);
}

int CBomb::checkSolidD(int x1, int x2, int y2, const bool push_mode)
{
    const int tx = ((x1 + x2) / 2) >> CSF;
    const int ty = (y2 + COLLISION_RES) >> CSF;
    if (solid && tx >= 0 && ty >= 0 && tx < int(mpMap->m_width) && ty < int(mpMap->m_height) &&
        gBehaviorEngine.getTileProperties()[mpMap->at(tx, ty)].bup == POLE_HOLE)
    {
        centerOnTile(tx);
        return 0;
    }
    return CGalaxySpriteObject::checkSolidD(x1, x2, y2, push_mode);
}

// True while some part of the bomb is still inside the hole
bool CBomb::isInPoleHole()
{
    const int tx = int(getXPosition() + (m_BBox.x1 + m_BBox.x2) / 2) >> CSF;
    const int top = int(getYPosition() + m_BBox.y1) >> CSF;
    const int bottom = int(getYPosition() + m_BBox.y2) >> CSF;
    if (tx < 0 || tx >= int(mpMap->m_width))
        return false;
    for (int ty = std::max(0, top); ty <= bottom && ty < int(mpMap->m_height); ty++)
    {
        const CTileProperties &tile = gBehaviorEngine.getTileProperties()[mpMap->at(tx, ty)];
        if (tile.bup == POLE_HOLE || tile.bdown == POLE_HOLE)
            return true;
    }
    return false;
}

void CBomb::process()
{
    mTime++;

    if (mExploding)
    {
        if (mTime == 10)
            showBlast(NK_BOMB_BLAST2);
        else if (mTime == 22)
            showBlast(NK_BOMB_SMOKE);
        else if (mTime >= 34)
            exists = false;
        return;
    }

    // Gravity
    mVelY += 3;
    if (mVelY > 140)
        mVelY = 140;

    blockedl = blockedr = blockedu = blockedd = false;
    // Paso K4-66a2: inside the hole of a pole it only goes up or down; it keeps its side speed for later
    processMove(isInPoleHole() ? 0 : mVelX, mVelY);

    // Fell out of the map: just remove it
    if (getYPosition() > (int(mpMap->m_height) << CSF))
    {
        exists = false;
        return;
    }

    // Walls: thrown right against one it explodes, otherwise it comes back with half the speed
    if ((mVelX < 0 && blockedl) || (mVelX > 0 && blockedr))
    {
        if (mTime <= 2)
        {
            explode();
            return;
        }
        mVelX = -mVelX / 2;
    }

    // Ceiling and floor: bounces with half the speed; when it is almost still, it explodes
    if (mVelY < 0 && blockedu)
    {
        mVelY = -mVelY / 2;
    }
    else if (mVelY > 0 && blockedd)
    {
        mVelX /= 2;
        mVelY = -mVelY / 2;
        if (mVelY > -16)
        {
            explode();
            return;
        }
        playSound( GameSound::BOUNCE_LOW );
    }

    if (mTime > 700)   // safety: never longer than about 10 seconds
        explode();
}

}
