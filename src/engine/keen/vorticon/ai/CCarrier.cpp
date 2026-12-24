#include "CCarrier.h"
#include <base/video/CVideoDriver.h>

#include <graphics/GsGraphics.h>

#include <algorithm>
#include <cstdlib>

int NetTest_GetServerLevel();   // Paso K23-1: lives in NetTest.cpp (0 or more = we are a client)
int NetTest_GetMySlot();        // Paso K23-1: lives in NetTest.cpp

CCarrier::CCarrier(std::shared_ptr<CMap> pMap, Uint32 x, Uint32 y, object_t type) : 
CVorticonSpriteObject(pMap, x, y, type, 0)
{}

void CCarrier::getTouchedBy(CSpriteObject& theObject)
{                
    if(CPlayer *player = dynamic_cast<CPlayer*>(&theObject))
    {
        //const int m_py2 = player->getYMidPos();
        const int playerFeetY = player->getYDownPos()-(4<<STC); // works better with scrubs
        const int headY = getYUpPos()+(4<<STC);

        if(playerFeetY > headY)
        {
            if( (player->getXMidPos() < getXMidPos() && yDirection >= 0) || yDirection <= 0 )
            {
                player->push(*this);
                player->yinertia = 0;
            }
        }
        else
        {
            bool playerFound = false;

            for(auto &carriedPlayer : mCarriedPlayerVec)
            {
                if(carriedPlayer == player)
                    playerFound = true;
            }

            if(!playerFound)
            {
                mCarriedPlayerVec.push_back(player);
                player->pSupportedbyobject = this;
            }
        }
    }
}

void CCarrier::process()
{
    // check if someone is still standing on the platform
    for(auto &carriedPlayer : mCarriedPlayerVec)
    {
        if(!carriedPlayer)
            continue;

        if(!hitdetect(*carriedPlayer) || carriedPlayer->blockedu)
        {
            carriedPlayer->pSupportedbyobject = nullptr;
            carriedPlayer = nullptr;
        }
    }

    // Paso K23-1: forget the ones that left
    mCarriedPlayerVec.erase(std::remove(mCarriedPlayerVec.begin(), mCarriedPlayerVec.end(), nullptr),
                            mCarriedPlayerVec.end());
}

void CCarrier::releaseRiders()
{
    for(auto &carriedPlayer : mCarriedPlayerVec)
    {
        if(carriedPlayer && carriedPlayer->pSupportedbyobject == this)
            carriedPlayer->pSupportedbyobject = nullptr;
    }

    mCarriedPlayerVec.clear();
}

void CCarrier::netMoveTo(const int x, const int y)
{
    const int dx = x - mNetX;
    const int dy = y - mNetY;

    // The first time, or too far away: jump there
    if(!mHasNetPos || std::abs(dx) > (4<<CSF) || std::abs(dy) > (4<<CSF))
    {
        mHasNetPos = true;
        mNetX = x;
        mNetY = y;
        moveToForce(GsVec2D<int>(x, y));
        return;
    }

    // Glide: each time a quarter of the way
    const int stepX = (std::abs(dx) < 4) ? dx : dx/4;
    const int stepY = (std::abs(dy) < 4) ? dy : dy/4;

    mNetX += stepX;
    mNetY += stepY;
    moveToForce(GsVec2D<int>(mNetX, mNetY));

    // Only our own Keen: the server moves the others
    const int mySlot = NetTest_GetMySlot();
    for(auto &carriedPlayer : mCarriedPlayerVec)
    {
        if(!carriedPlayer || carriedPlayer->m_index != mySlot)
            continue;

        if(!carriedPlayer->pdie && !carriedPlayer->m_jumpdownfromobject)
            carriedPlayer->processMove(GsVec2D<int>(stepX, stepY));
    }
}


void CCarrier::draw()
{
    if( dontdraw )
        return;
    
    GsSprite &Sprite = gGraphics.getSprite(mSprVar,mSpriteIdx);
    
    const auto scroll = mpMap->getMainScrollCoords();

    scrx = (m_Pos.x>>STC)-scroll.x;
    scry = (m_Pos.y>>STC)-scroll.y;
    
    SDL_Rect gameres = gVideoDriver.getGameResolution().SDLRect();
    
    if( scrx < gameres.w && scry < gameres.h && exists )
    {
        auto showX = Uint16(scrx+Sprite.getXOffset());
        auto showY = Uint16(scry+Sprite.getYOffset());
        if(m_blinktime > 0)
        {
            Sprite.drawBlinkingSprite( showX, showY );
            m_blinktime--;
        }
        else
        {
            const int w = Sprite.getWidth();
            const int h = Sprite.getHeight();

            // Paso K23-1: the Keens on top draw themselves (before, they were drawn here with the colours of player 1)
            Sprite.drawSprite( showX, showY, w, h, (255-transluceny) );
        }
        hasbeenonscreen = true;
    }
}

std::vector<CSpriteObject*> CCarrier::fetchCarriedPlayer()
{
    std::vector<CSpriteObject*> carriedSO;

    // Paso K23-1: client: netMoveTo() moves our Keen, not this copy of the platform
    if(NetTest_GetServerLevel() >= 0)
        return carriedSO;

    for( auto &player : mCarriedPlayerVec)
    {
        if(player == nullptr)
            continue;

        if( !player->mIsDead || !player->dying )
            carriedSO.push_back( static_cast<CSpriteObject*>(player) );
    }

    return carriedSO;
}


void CCarrier::moveCarrierLeft(const int amnt)
{
    // If the Player is standing on the plat move him with it!
    if(amnt <= 0)
        return;

    std::vector<CSpriteObject*> carriedSO = fetchCarriedPlayer();

    if(!mCarriedPlayerVec.empty())
    {
        mMoveTasks.push_back(new ObjMoveCouples(-amnt,0, carriedSO));
        return;
    }
    moveLeft(amnt);
}


void CCarrier::moveCarrierRight(const int amnt)
{
    // If the Player is standing on the plat move him with it!
    if(amnt <= 0)
        return;

    std::vector<CSpriteObject*> carriedSO = fetchCarriedPlayer();

    if(!mCarriedPlayerVec.empty())
    {
        mMoveTasks.push_back(new ObjMoveCouples(amnt,0, carriedSO));
        return;
    }
    
    // Now move the platform itself.
    moveRight(amnt);
}

void CCarrier::moveCarrierUp(const int amnt)
{
    std::vector<CSpriteObject*> carriedSO = fetchCarriedPlayer();

    // First move the object on platform if any
    if(!mCarriedPlayerVec.empty())
    {
        mMoveTasks.push_back(new ObjMoveCouples(0,-amnt, carriedSO));
        return;
    }
    
    // Now move the platform itself.
    moveUp(amnt);
}

void CCarrier::moveCarrierDown(const int amnt)
{
    std::vector<CSpriteObject*> carriedSO = fetchCarriedPlayer();

    // First move the object on platform if any
    if(!mCarriedPlayerVec.empty())
    {
        mMoveTasks.push_back(new ObjMoveCouples(0,amnt, carriedSO));
        return;
    }

    // Now move the platform itself.
    moveDown(amnt);
}
