#include "Autogun.h"
#include "CPlayerBase.h"

#include <base/interface/property_tree/property_tree.h>
#include <engine/core/CBehaviorEngine.h>
#include <algorithm>

extern bool DEATHMATCH;           // Paso K4-77b
extern bool gNetKeenPack;         // Paso K4-77b: true = maps of NetKeen; lives in CEGAGraphicsGalaxy.cpp
extern int gHudHealth[8];         // Paso K4-77b: health of each player; lives in CHUD.cpp
bool NetDM_IsShielded(int idx);   // Paso K4-77b: lives in CMapPlayGalaxy.cpp
int NetTest_GetServerLevel();     // Paso K4-77b: -1 = we are not a client

namespace galaxy
{  


AutoShot::AutoShot(std::shared_ptr<CMap> pMap, const Uint32 foeID, const Uint32 x, const Uint32 y,
         direction_t horDir, direction_t vertDir, int basesprite, const int sprVar,
         const bool laser) :
CGalaxySpriteObject(pMap, foeID, x, y, sprVar),
mLaser(laser)
{
    // Coding for autogun. It covers Keen 4 Darts in Pyramids and the auto shooting guns in Keen 5

    const int ep = gBehaviorEngine.getEpisode();

    xDirection = horDir;
    yDirection = vertDir;

    mBaseSprite = basesprite;

    if(ep == 4 && !mLaser)   // Paso K5-3: the laser starts exactly on its mark
    {
        if(xDirection == LEFT && yDirection == CENTER)
        {
            m_Pos.x += (7<<STC);
            m_Pos.y += (7<<STC);
        }
        else if(xDirection == CENTER && yDirection == UP)
        {
            m_Pos.y -= (7<<STC);
            m_Pos.x += (7<<STC);
        }
        else if(xDirection == RIGHT && yDirection == CENTER)
        {
            m_Pos.x -= (7<<STC);
            m_Pos.y += (7<<STC);
        }
        else if(xDirection == CENTER && yDirection == DOWN)
        {
            m_Pos.x += (7<<STC);
        }
    }

    if(ep > 4)
    {
        mNumAnimSprites = 4;
    }
    else
    {
        mNumAnimSprites = 2;
        dontdraw = true;
    }

    processState = &AutoShot::waiting;
    mSpriteIdx = mBaseSprite;

    origin = getPosition();

    performCollisions();
}

void AutoShot::deserialize(GsKit::ptree &node)
{
    mTimer = node.get<int>("<xmlattr>.timer", mTimer);
    auto &posNode = node.put("pos", "");
    m_Pos.x = posNode.get<Uint32>("<xmlattr>.x", m_Pos.x);
    m_Pos.y = posNode.get<Uint32>("<xmlattr>.y", m_Pos.y);
    auto &originNode = node.put("origin", "");
    origin.x = originNode.get<Uint32>("<xmlattr>.x", origin.x);
    origin.y = originNode.get<Uint32>("<xmlattr>.y", origin.y);
}

void AutoShot::serialize(GsKit::ptree &node)
{
    node.put("<xmlattr>.timer", mTimer);
    auto &posNode = node.put("pos", "");
    posNode.put("<xmlattr>.x", m_Pos.x);
    posNode.put("<xmlattr>.y", m_Pos.y);
    auto &originNode = node.put("origin", "");
    originNode.put("<xmlattr>.x", origin.x);
    originNode.put("<xmlattr>.y", origin.y);
}

void AutoShot::waiting()
{
    const auto ep = gBehaviorEngine.getEpisode();
    if(ep > 4)
    {
        if(mSpriteIdx < mBaseSprite + mNumAnimSprites + 1)
            mSpriteIdx++;
        else
        {
            mSpriteIdx = mBaseSprite;
            dontdraw = true;
        }
    }
    
    if( mLaser )   // Paso K5-3
    {
        if( mSinceShot < LASER_WAIT )
            return;
        mSinceShot = 0;
    }
    else if( mTimer < WAIT_TIME )
    {
        mTimer++;
        return;
    }

    if(m_Pos != origin)
    {
        moveToForce(origin);
        onslope = ( blockedd = ( blockedl = ( blockedr = (blockedu = false) ) ) );
    }

    dontdraw = false;
    mSpriteIdx = mBaseSprite;
    mTimer = 0;
    processState = &AutoShot::flying;

    if(mLaser)
    {
        playSound(GameSound::ROBORED_SHOOT);   // Paso K5-4: the sound of NetKeen
    }
    else if(ep == 4)
    {
        playSound(GameSound::DARTGUN_SHOOT);
    }
    else if(ep == 5)
    {
        playSound(GameSound::ROBORED_SHOOT); // Yeah, it is the same sound!
    }
    else // keen 6
    {
        playSound(GameSound::AUTOGUN);
    }

    dontdraw = false;
}


void AutoShot::getTouchedBy(CSpriteObject &theObject)
{
    if(processState != &AutoShot::flying)
        return;
    
    if(CPlayerBase *Player = dynamic_cast<CPlayerBase*>(&theObject))
    {
        // Paso K4-77b: maps of NetKeen: a turret takes 60 points of health, and its shot ends there
        const int victim = Player->getPlayerIdx();
        if(gNetKeenPack && DEATHMATCH && victim >= 0 && victim < 8)
        {
            if(NetTest_GetServerLevel() >= 0 || Player->mDying)
                return;   // clients: the server decides
            if(!NetDM_IsShielded(victim))
            {
                gHudHealth[victim] -= 60;
                if(gHudHealth[victim] <= 0)
                {
                    Player->kill(false);
                    if(!Player->mDying)
                        gHudHealth[victim] = 1;   // could not die now (entering a door)
                }
            }
            playSound(GameSound::SHOT_HIT);
            setWaitStatus();
            return;
        }
        Player->kill(false);
    }
}



void AutoShot::setWaitStatus()
{        
    // Paso K5-3: the laser shows its flash first
    if(mLaser)
    {
        if(processState == &AutoShot::flying)
        {
            mTimer = 0;
            mSpriteIdx = mBaseSprite + 4;
            processState = &AutoShot::laserHit;
        }
        return;
    }

    // wait! in keen 4 it has to return
    processState = &AutoShot::waiting;
    if(gBehaviorEngine.getEpisode() > 4)
    {
        mSpriteIdx = mBaseSprite + mNumAnimSprites;
    }
    
    dontdraw = true;
}



// Paso K5-3: the flash of the laser: two pictures, then it is hidden until the next shot
void AutoShot::laserHit()
{
    if(mTimer >= 2*LASER_HIT_ANIM)
    {
        dontdraw = true;
        processState = &AutoShot::waiting;
        return;
    }
    mSpriteIdx = mBaseSprite + 4 + mTimer / LASER_HIT_ANIM;
}


// When autogun is waiting to shoot!
void AutoShot::flying()
{    
  const int speed = mLaser ? LASER_SPEED : FLY_SPEED;   // Paso K5-3
  moveXDir(xDirection*speed);
  moveYDir(yDirection*speed);
    
  if(mLaser)
    mSpriteIdx = mBaseSprite + (mTimer / LASER_ANIM) % 4;
  else
    mSpriteIdx = mBaseSprite + (mTimer % mNumAnimSprites);
  
  if(yDirection == DOWN && blockedd)
    setWaitStatus();
  else if(yDirection == UP && blockedu)
    setWaitStatus();

  if(xDirection == LEFT && blockedl)
    setWaitStatus();
  else if(xDirection == RIGHT && blockedr)
    setWaitStatus();  
  
  if(onslope)
      setWaitStatus();
}

// When autoguns bullet is flying over the screen!
void AutoShot::process()
{
    mTimer++;
    mSinceShot++;   // Paso K5-3
    
    (this->*processState)();
}

};
