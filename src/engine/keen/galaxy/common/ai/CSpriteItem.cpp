/*
 * CSpriteItem.cpp
 *
 *  Created on: 24.11.2010
 *      Author: gerstrong
 */

#include "CSpriteItem.h"
#include "CItemEffect.h"
#include "CPlayerBase.h"

#include <base/audio/Audio.h>
#include <engine/core/CBehaviorEngine.h>
void K4Items_Save(int level, bool isSprite, int x, int y, int pic, int foe, int sprVar);   // Paso K4-57b: lives in CPlayerBase.cpp
bool K4_HealItem(int idx, int points);   // Paso K4-59b: lives in CPlayerBase.cpp
#include "engine/keen/vorticon/ai/DMConfig.h"   // Paso K4-60b: Deathmatch values
#include "engine/keen/galaxy/res/NetKeenGfx.h"  // Paso K4-60b: bomb pictures
#include <algorithm>
extern int gNetKeenSpriteBase;   // Paso K4-60b: lives in CEGAGraphicsGalaxy.cpp
extern bool DEATHMATCH;           // Paso K4-69d
int gK4Pickups[8] = {0};          // Paso K4-69c: how many items each Keen took (the client plays the sound when it grows)
int gK4PickupSound[8] = {0};      // Paso K4-69c: the sound of the last one
extern int gHudBombs[8];         // Paso K4-60b: bombs of each player; lives in CHUD.cpp
void NetTest_SendWorldSound(int level, int snd, int owner, int x, int y);   // Paso ITM2: lives in NetTest.cpp
int NetTest_GetServerLevel();    // Paso K4-60b: lives in NetTest.cpp (-1 = we are not a client)
extern int gK4LaserType[8];      // Paso K4-61a: lives in CPlayerBase.cpp
extern int gK4LaserShots[8];     // Paso K4-61a
void NetDM_GiveShield(int idx, int ms);   // Paso K4-63a: lives in CMapPlayGalaxy.cpp
extern Uint32 gDoubleUntil[8];            // Paso K4-64a: when each player's double damage ends; lives in CPlayerItems.cpp (Keen 1)

namespace galaxy {


const int MAX_ANIMATION_TIMER = 20;

CSpriteItem::CSpriteItem(std::shared_ptr<CMap> pMap, const Uint16 foeID, Uint32 x, Uint32 y, Uint32 sprite, const int sprVar, const bool gravity) :
CGalaxySpriteObject(pMap, foeID, x, y, sprVar),
mGravity(gravity)
{
	m_basesprite = sprite;
	m_timer = (y*256+x)%MAX_ANIMATION_TIMER;
	this->mSpriteIdx = (m_timer%2 == 0) ? m_basesprite : m_basesprite+1;
	calcBoundingBoxes();
	inhibitfall = true;
	yinertia = -70;
    pMap->setSpriteOrigin(foeID, GsVec2D<int>(x, y));
}

void CSpriteItem::process()
{
    if(mGravity)
    {
        performCollisions();
        performGravityHigh();
    }
    
    // Do the animation stuff here!
    if(m_timer == 0)
    {
	this->mSpriteIdx = (m_basesprite == this->mSpriteIdx) ? m_basesprite + 1 : m_basesprite;
    }
    
    if(m_timer < MAX_ANIMATION_TIMER)
	m_timer++;
    else
	m_timer = 0;
}

void CSpriteItem::getTouchedBy(CSpriteObject &theObject)
{
	if( CPlayerBase* pPlayer = dynamic_cast<CPlayerBase*>(&theObject) )
	{
		if( pPlayer->mDying || pPlayer->mIsDead )   // Paso ITM3: a dying Keen takes nothing
			return;

		const int ep = gBehaviorEngine.getEpisode();
		stItemGalaxy &Item = pPlayer->m_Inventory.Item;
		
		int epOff = 0;
		if(ep == 5)
		{
		  epOff = -5;
		}
		else if(ep == 6)
		{
		  epOff = -1;
		}
		  
		int relBase = m_basesprite+epOff;		

		/// Calculate the right animation.
		// Point items
		Uint32 newanimsprite = got_sprite_item_pics[ep-4][0];
		if( relBase >= 103 && relBase <= 113 )
		{
			newanimsprite = got_sprite_item_pics[ep-4][4+(relBase-103)/2];
			// Paso K4-59b: Deathmatch: points heal (then the switch below is skipped)
			static const int itemPoints[6] = {100, 200, 500, 1000, 2000, 5000};
			if (!K4_HealItem(pPlayer->getPlayerIdx(), itemPoints[(relBase-103)/2]))
			switch(relBase)
			{
			case 103: Item.m_points += 100;	break;
			case 105: Item.m_points += 200;	break;
			case 107: Item.m_points += 500;	break;
			case 109: Item.m_points += 1000;	break;
			case 111: Item.m_points += 2000;	break;
			case 113: Item.m_points += 5000;	break;
			default: break;
			}
            playSound( GameSound::GET_BONUS );
		}

        if(int32_t(Item.m_points) >= int32_t(Item.m_lifeAt))   // 1.0.1: in Deathmatch it can be below 0
        {
            pPlayer->getAnotherLife(getXPosition()>>CSF, getYPosition()>>CSF, false, true);
            Item.m_lifeAt *= 2;
        }
		
		// Check for the extra life
		if ( relBase == 115 )
		{
			newanimsprite = got_sprite_item_pics[ep-4][10];
			Item.m_lifes++;
            playSound( GameSound::EXTRA_LIFE );
		}
		        // Paso K4-61a: the triple laser: 10 special shots (another one fills it up again)
        if ( m_basesprite == gNetKeenSpriteBase + NK_SPR_TRIPLE )
        {
            const int who = pPlayer->getPlayerIdx();
            if (who >= 0 && who < 8 && NetTest_GetServerLevel() < 0)
            {
                gK4LaserType[who] = 1;
                gK4LaserShots[who] = DM_TRIPLE_SHOTS;
            }
            newanimsprite = m_basesprite + 124;   // CItemEffect takes 124 away
            playSound( GameSound::GET_AMMO );
        }

		// Paso K4-62a: the rapid laser: 15 special shots
        if ( m_basesprite == gNetKeenSpriteBase + NK_SPR_RAPID )
        {
            const int who = pPlayer->getPlayerIdx();
            if (who >= 0 && who < 8 && NetTest_GetServerLevel() < 0)
            {
                gK4LaserType[who] = 2;
                gK4LaserShots[who] = DM_RAPID_SHOTS;
            }
            newanimsprite = m_basesprite + 124;   // CItemEffect takes 124 away
            playSound( GameSound::GET_AMMO );
        }

        // Paso K4-63a: the shield: nothing hurts him for 8 seconds
        if ( m_basesprite == gNetKeenSpriteBase + NK_SPR_SHIELD )
        {
            if (NetTest_GetServerLevel() < 0)
                NetDM_GiveShield(pPlayer->getPlayerIdx(), DM_SHIELD_MS);
            newanimsprite = m_basesprite + 124;   // CItemEffect takes 124 away
            playSound( GameSound::GET_AMMO );
        }
		
        // Paso K4-64a: double damage for 10 seconds
        if ( m_basesprite == gNetKeenSpriteBase + NK_SPR_DOUBLE )
        {
            const int who = pPlayer->getPlayerIdx();
            if (who >= 0 && who < 8 && NetTest_GetServerLevel() < 0)
                gDoubleUntil[who] = SDL_GetTicks() + DM_DOUBLE_MS;
            newanimsprite = m_basesprite + 124;   // CItemEffect takes 124 away
            playSound( GameSound::GET_AMMO );
        }

		// Paso K4-60b: a bomb: the server (or a local game) gives 3, up to 9
		if ( m_basesprite == gNetKeenSpriteBase + NK_SPR_ICON1 )
		{
			const int who = pPlayer->getPlayerIdx();
			if (who >= 0 && who < 8 && NetTest_GetServerLevel() < 0)
				gHudBombs[who] = std::min(DM_BOMB_MAX + 0, gHudBombs[who] + DM_BOMB_PICKUP);
			newanimsprite = gNetKeenSpriteBase + NK_SPR_ICON3 + 124;   // CItemEffect takes 124 away
			playSound( GameSound::GET_AMMO );
		}

		// keycard (Keen 5 only)
		if( ep == 5 && m_basesprite >= 105 && m_basesprite <= 106 )
		{
			Item.m_keycards++;
			newanimsprite = 231;
            playSound( GameSound::GET_CARD );
		}

        // Enable pogo if some script wishes that
        if(!Item.m_special.mCanPogo)
        {
            int enablePogo = 0;
            pPlayer->m_Inventory.mLua.runFunctionRetOneInt("enablePogo", m_basesprite, enablePogo);

            if(enablePogo)
            {
                Item.m_special.mCanPogo = true;
            }
        }

		// Now add the stuff to the inventory
		if(ep == 5)
		{
		  epOff = -4;
		}
		else
		{
		  epOff = 0;
		}
		  
		relBase = m_basesprite+epOff;
		
		// raygun
		if( relBase >= 127 && relBase <= 128 )
		{
			Item.m_bullets += 5;
			if (DEATHMATCH && Item.m_bullets > 99)   // Paso K4-69d: the HUD has only 2 digits
				Item.m_bullets = 99;
			newanimsprite = got_sprite_item_pics[ep-4][11];
            playSound( GameSound::GET_AMMO );
		}
		

		if( relBase >= 118 && relBase <= 125 )
		{
			switch(relBase)
			{
			case 118: case 119:
				Item.m_gem.red++;
				break;
			case 120: case 121:
				Item.m_gem.yellow++;
				break;
			case 122: case 123:
				Item.m_gem.blue++;
				break;
			case 124: case 125:
				Item.m_gem.green++;
				break;
			default:
				break;
			}
            playSound( GameSound::GET_GEM );
		}
		        // Paso K4-69c: Server: tell the client who took it which sound to play
        {
            const int taker = pPlayer->getPlayerIdx();
            if (taker >= 0 && taker < 8 && NetTest_GetServerLevel() < 0)
            {
                const int itemPic = m_basesprite + (ep == 5 ? -5 : ep == 6 ? -1 : 0);
                GameSound snd = GameSound::GET_AMMO;
                if (relBase >= 118 && relBase <= 125)
                    snd = GameSound::GET_GEM;
                else if (itemPic >= 103 && itemPic <= 113)
                    snd = GameSound::GET_BONUS;
                else if (itemPic == 115)
                    snd = GameSound::EXTRA_LIFE;
                gK4PickupSound[taker] = int(snd);
                gK4Pickups[taker]++;
                // Paso ITM2: the others hear it too, if it happens on their screen
                NetTest_SendWorldSound(mpMap->getLevel(), int(snd), taker, int(getXPosition()), int(getYPosition()));
            }
        }

        spawnObj(new CItemEffect(mpMap, 0, getXPosition(), getYPosition(), newanimsprite, FADEOUT));
		
        // Paso K4-57b: Deathmatch: this item comes back later (not the gems, the keycard or the extra life)
        const bool isCard = (ep == 5 && m_basesprite >= 105 && m_basesprite <= 106);
        const bool isLife = (m_basesprite == (ep == 5 ? 120 : ep == 6 ? 116 : 115));
        if (!isCard && !isLife)   // Paso K4-77c: the gems come back too
            K4Items_Save(mpMap->getLevel(), true, getXPosition(), getYPosition(), m_basesprite, mFoeID, mSprVar);

		exists = false;
	}
}

}
