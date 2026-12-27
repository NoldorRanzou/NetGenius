/*
 * CPlayerItems.cpp
 *
 *  Created on: 07.10.2009
 *      Author: gerstrong
 *
 *  Those are additional functions that
 *  aid the player when he collects something. It's
 *  mainly for goodies
 */

#include "ai/CPlayer.h"
#include "ai/DMConfig.h"  // Step C2: Deathmatch tuning values
#include <base/audio/Audio.h>
#include "graphics/GsGraphics.h"
#include "engine/core/spritedefines.h"
#include "ai/CManglingMachine.h"
#include "ai/CDoor.h"
#include "ai/CRisingPoints.h"
#include "ai/CAnkhShield.h"
#include <base/interface/StringUtils.h>
#include <base/GsEventContainer.h>

#include <fileio/KeenFiles.h>

#include <vector>
#include <algorithm>
#include <base/video/CVideoDriver.h>
#include <map>
#include <SDL.h>
#include <base/GsLogging.h>
#include <string>

// Deathmatch: picked-up items come back after a while
struct RespawnItem { int x; int y; Uint16 tile; Uint32 when; };
static std::vector<RespawnItem> gRespawnItems;
int gItemRespawnMs = 20000;  // Paso 130: time until items come back (0 = never). The menu changes it.
extern bool DEATHMATCH;  // Step F2-2: lives in CPlayGameLevel.cpp
Uint32 gDoubleUntil[8] = {0};  // Step D1: time (ms) when each player's double damage ends

// Called every frame from CPlayGameLevel.cpp: puts back items whose time has come
void RespawnItems_Update(CMap* map)
{
	const Uint32 now = SDL_GetTicks();
	for (size_t k = 0; k < gRespawnItems.size(); )
	{
		if (now >= gRespawnItems[k].when)
		{
			map->changeTile(gRespawnItems[k].x, gRespawnItems[k].y, gRespawnItems[k].tile);
						gLogging.textOut(FONTCOLORS::GREEN, "[ITEM] Restored tile " + std::to_string(gRespawnItems[k].tile) + "<br>");
			gRespawnItems.erase(gRespawnItems.begin() + k);
		}
		else
			k++;
	}
}

// Called on a new level: forget the old list
void RespawnItems_Clear()
{
	gRespawnItems.clear();
}

// Paso K4-39e: after a pause, every waiting item comes back later by the time the game was stopped
void RespawnItems_Shift(Uint32 gap)
{
	for (auto &it : gRespawnItems)
		it.when += gap;
}

// Paso K23-4: ---------- power items in Keen 2 and 3 ----------
// Those games have no items for the special lasers, the shield or the bombs. In Deathmatch, some of the
// point items of the level become power items. Every PC reads the same map, so all of them choose the same ones.
static std::map<Uint32, int> gPowerItems;   // place in the map -> what it gives (the same numbers as the Keen 1 items)

// true = this game needs the power items and the bomb pictures (Keen 2 and 3)
bool DM_NewItems()
{
	return gBehaviorEngine.getEpisode() == 2 || gBehaviorEngine.getEpisode() == 3;
}

static Uint32 powerKey(const int x, const int y)
{
	return (Uint32(y) << 16) | Uint32(x);
}

// 0 = a normal item, 11 = triple laser, 12 = rapid laser, 13 = shield, 14 = double damage, 16 = bombs
static int powerAt(const int x, const int y)
{
	const auto it = gPowerItems.find(powerKey(x, y));
	return (it == gPowerItems.end()) ? 0 : it->second;
}

static int powerSprite(const int power)
{
	switch (power)
	{
		case 11: return DM_SPR_ITEM_TRIPLE;
		case 12: return DM_SPR_ITEM_RAPID;
		case 13: return DM_SPR_ITEM_SHIELD;
		case 14: return DM_SPR_ITEM_DOUBLE;
		default: return DM_SPR_ITEM_BOMB;
	}
}

// Called by CVorticonMapLoader.cpp when a level was just read
void PowerItems_Build(CMap &map)
{
	gPowerItems.clear();
	if (!DEATHMATCH || !DM_NewItems() || map.m_worldmap)
		return;

	const std::vector<CTileProperties> &prop = gBehaviorEngine.getTileProperties();

	// Paso K23-5: the author of the level can choose: object 210 to 214 (like in Keen 4, 5 and 6) over a point item
	static const int chosen[5] = {16, 11, 12, 13, 14};   // 210 bombs, 211 triple, 212 rapid, 213 shield, 214 double
	for (int x = 0; x < int(map.m_width); x++)
	{
		for (int y = 0; y < int(map.m_height); y++)
		{
			const int object = map.getInfoData(GsVec2D<Uint32>(x, y));
			if (object < 210 || object > 214)
				continue;
			const Uint16 tile = map.at(x, y);
			if (tile < prop.size() && prop[tile].behaviour >= 6 && prop[tile].behaviour <= 10)
				gPowerItems[powerKey(x, y)] = chosen[object - 210];
		}
	}
	if (!gPowerItems.empty())
	{
		gLogging.textOut(FONTCOLORS::GREEN, "[ITEM] " + std::to_string(gPowerItems.size()) + " power items chosen by the author<br>");
		return;   // Nothing automatic in this level
	}
	// Paso K23-5: ---------- end ----------

	std::vector<GsVec2D<int>> points;   // from left to right
	for (int x = 0; x < int(map.m_width); x++)
	{
		for (int y = 0; y < int(map.m_height); y++)
		{
			const Uint16 tile = map.at(x, y);
			if (tile >= prop.size())
				continue;
			const int b = prop[tile].behaviour;
			if (b >= 11 && b <= 14)
				return;   // The author of the map already placed power items
			if (b >= 6 && b <= 10)
				points.push_back(GsVec2D<int>(x, y));
		}
	}

	// At most one of every three, spread over the whole level
	const int count = std::min(DM_POWER_ITEMS, int(points.size()) / 3);
	static const int order[5] = {16, 11, 13, 12, 14};   // bombs, triple, shield, rapid, double
	for (int k = 0; k < count; k++)
	{
		const auto &pos = points[(size_t(k) * 2 + 1) * points.size() / (size_t(count) * 2)];
		gPowerItems[powerKey(pos.x, pos.y)] = order[k % 5];
	}
	gLogging.textOut(FONTCOLORS::GREEN, "[ITEM] " + std::to_string(count) + " power items in this level<br>");
}

// Paso K1-10: Keen 1: the ship parts and the pogo stick are the power items: draw our pictures over them
static void drawKeen1Items(CMap &map)
{
	const std::vector<CTileProperties> &prop = gBehaviorEngine.getTileProperties();
	const auto scroll = map.getMainScrollCoords();
	SDL_Surface *screen = gVideoDriver.getBlitSurface();
	const int firstX = std::max(0, int(scroll.x) / 16);
	const int firstY = std::max(0, int(scroll.y) / 16);
	const int lastX = std::min(int(map.m_width) - 1, (int(scroll.x) + screen->w) / 16);
	const int lastY = std::min(int(map.m_height) - 1, (int(scroll.y) + screen->h) / 16);
	for (int y = firstY; y <= lastY; y++)
	{
		for (int x = firstX; x <= lastX; x++)
		{
			const Uint16 tile = map.at(x, y);
			if (tile >= prop.size())
				continue;
			const int b = prop[tile].behaviour;
			if ((b < 11 || b > 14) && b != 16)   // 15 = the raygun: it keeps its own picture
				continue;
			const int sx = x * 16 - int(scroll.x);
			const int sy = y * 16 - int(scroll.y);
			gGraphics.getTileMap(1).drawTile(screen, sx, sy, prop[tile].chgtile);
			GsSprite &picture = gGraphics.getSprite(0, powerSprite(b));
			picture.drawSprite(sx, sy, picture.getWidth(), picture.getHeight(), 255);
		}
	}
}

// Called by CPlayGameVorticon.cpp before it draws the Keens: the picture of each power item over the old item
void PowerItems_Draw(CMap &map)
{
	if (!DEATHMATCH || map.m_worldmap)
		return;

	// Paso K1-11: the screen can be drawn before the level is read: there is no map to look at yet
	if (map.getNumScrollingPlanes() == 0 || map.m_width == 0 || map.m_height == 0)
		return;

	if (gBehaviorEngine.getEpisode() == 1)   // Paso K1-10
	{
		drawKeen1Items(map);
		return;
	}
	if (gPowerItems.empty())
		return;

	const std::vector<CTileProperties> &prop = gBehaviorEngine.getTileProperties();
	const auto scroll = map.getMainScrollCoords();
	SDL_Surface *screen = gVideoDriver.getBlitSurface();
	for (const auto &item : gPowerItems)
	{
		const int x = int(item.first & 0xFFFF);
		const int y = int(item.first >> 16);
		const int sx = x * 16 - int(scroll.x);
		const int sy = y * 16 - int(scroll.y);
		if (sx <= -16 || sy <= -16 || sx >= screen->w || sy >= screen->h)
			continue;
		const Uint16 tile = map.at(x, y);
		if (tile >= prop.size() || prop[tile].behaviour < 6 || prop[tile].behaviour > 10)
			continue;   // Somebody took it: it comes back later
		gGraphics.getTileMap(1).drawTile(screen, sx, sy, prop[tile].chgtile);
		GsSprite &picture = gGraphics.getSprite(0, powerSprite(item.second));
		picture.drawSprite(sx, sy, picture.getWidth(), picture.getHeight(), 255);   // 255 = solid (the pickup effect fades it)
	}
}
// Paso K23-4: ---------- end ----------

#define DOOR_YELLOW        2
#define DOOR_RED           3
#define DOOR_GREEN         4
#define DOOR_BLUE          5



int NetTest_GetServerLevel();         // Paso ITM1: these two live in NetTest.cpp
bool NetTest_IsSlotActive(int slot);
bool NetTest_IsOnline();             // Paso ITM2

// Paso ITM2: online, the items that the others take are heard only if it happens on our own screen, like in NetKeen
void CPlayer::itemSound(const GameSound snd)
{
	if (!NetTest_IsOnline() || isOnOwnScreen())
		playSound(snd);
}

// let's have keen be able to pick up goodies
void CPlayer::getgoodies()
{
	// Paso ITM1: Client: a hidden Keen that nobody uses takes nothing (the server does the same).
	// If not, an item at its place would vanish here and come back again and again
	if (NetTest_GetServerLevel() >= 0 && !NetTest_IsSlotActive(int(m_index)))
		return;

	if( getGoodie((getXLeftPos())>>CSF, (getYUpPos())>>CSF) ) return;     		// Upper-Left
	else if(getGoodie((getXRightPos())>>CSF, (getYUpPos())>>CSF) ) return; 		// Upper-Right
	else if(getGoodie(((getXLeftPos())>>CSF), ((getYDownPos())>>CSF)) ) return; 	// Lower-Left
	else if(getGoodie(((getXRightPos())>>CSF), ((getYDownPos())>>CSF)) ) return; // Lower-Right
}




// have keen pick up the goodie at screen pixel position (px, py)
bool CPlayer::getGoodie(int px, int py)
{
	std::vector<CTileProperties> &TileProperty = gBehaviorEngine.getTileProperties();
	Uint16 tile = mpMap->at(px, py);
	auto behaviour = TileProperty[tile].behaviour;
	
	if (behaviour>0 && behaviour<31)
	{
		if ((TileProperty[tile].behaviour < 17 && TileProperty[tile].behaviour > 5) ||
			(TileProperty[tile].behaviour > 17 && TileProperty[tile].behaviour < 22) ||
			(TileProperty[tile].behaviour == 27 || TileProperty[tile].behaviour == 28)   ) // All pickupable items
		{  // pick up the goodie, i.e. erase it from the map
			if (gItemRespawnMs > 0)  // Paso 130: OFF = the item never comes back
				gRespawnItems.push_back({px, py, tile, SDL_GetTicks() + (Uint32)gItemRespawnMs});  // Remember it
						gLogging.textOut(FONTCOLORS::GREEN, "[ITEM] Saved tile " + std::to_string(tile) + "<br>");
			mpMap->changeTile(px, py, TileProperty[tile].chgtile);
		}
		else if (TileProperty[tile].behaviour == 1) // Lethal (Deadly) Behavoir
		{  // whoah, this "goodie" isn't so good...
			// 1.0.1: Deathmatch: spikes, fire... also kill with the shield on (the client only waits for the server)
			kill(DEATHMATCH && NetTest_GetServerLevel() < 0 && NetTest_IsSlotActive(m_index) &&
			     !ankhmode && !level_done && !Cheat_God(m_index));
		}
		// do whatever the goodie is supposed to do...
		procGoodie(tile, px, py);
		return true;
	}
	return false;
}





void CPlayer::procGoodie(int tile, int mpx, int mpy)
{
	std::vector<CTileProperties> &TileProperty = gBehaviorEngine.getTileProperties();
	Uint8 behaviour = TileProperty[tile].behaviour;
	// Paso K23-4: Keen 2 and 3 Deathmatch: this point item is a power item: treat it like the Keen 1 one
	const int power = (DEATHMATCH && behaviour >= 6 && behaviour <= 10) ? powerAt(mpx, mpy) : 0;
	if (power != 0)
	{
		behaviour = Uint8(power);
		riseBonus(powerSprite(power), mpx, mpy);
	}
	if ( (behaviour > 5 && behaviour < 11) || (behaviour > 17 && behaviour < 22) )
	{        
        itemSound(GameSound::GET_BONUS);
	}
	else if (behaviour > 10 && behaviour < 16)
    {
        itemSound(GameSound::GET_ITEM);
    }
	
	char shotInc = 5;     
    gs_byte *exeptr = gKeenFiles.exeFile.getRawData();
	// Step F3-2: Deathmatch: point items give health instead of points (max 200)
	if (DEATHMATCH && behaviour >= 6 && behaviour <= 10)
	{
		int heal = 0;
		switch (behaviour)
		{
			case 7:  heal = DM_HEAL_ITEM7;  break;  // 100 points item (lollipop in Keen 1)
			case 8:  heal = DM_HEAL_ITEM8;  break;  // 200 points item (soda)
			case 6:  heal = DM_HEAL_ITEM6;  break;  // 500 points item (pizza)
			case 9:  heal = DM_HEAL_ITEM9;  break;  // 1000 points item (book)
			case 10: heal = DM_HEAL_ITEM10; break;  // 5000 points item (teddy bear)
		}
		inventory.health += heal;  // Step C2: values from DMConfig.h
		if (inventory.health > DM_HEALTH_MAX)
			inventory.health = DM_HEALTH_MAX;
		return;  // No points in Deathmatch
	}
	switch(behaviour)
	{
			// keycards
		case 18: give_keycard(DOOR_YELLOW);
			riseBonus(PTCARDY_SPRITE, mpx, mpy);
			break;
		case 19: give_keycard(DOOR_RED);
			riseBonus(PTCARDR_SPRITE, mpx, mpy);
			break;
		case 20: give_keycard(DOOR_GREEN);
			riseBonus(PTCARDG_SPRITE, mpx, mpy);
			break;
		case 21: give_keycard(DOOR_BLUE);
			riseBonus(PTCARDB_SPRITE, mpx, mpy);
			break;
			
		case DOOR_YELLOW:
			if (inventory.HasCardYellow)
				openDoor(DOOR_YELLOW, DOOR_YELLOW_SPRITE, mpx, mpy);
			break;
		case DOOR_RED:
			if (inventory.HasCardRed)
				openDoor(DOOR_RED, DOOR_RED_SPRITE, mpx, mpy);
			break;
		case DOOR_GREEN:
			if (inventory.HasCardGreen)
				openDoor(DOOR_GREEN, DOOR_GREEN_SPRITE, mpx, mpy);
			break;
		case DOOR_BLUE:
			if (inventory.HasCardBlue)
				openDoor(DOOR_BLUE, DOOR_BLUE_SPRITE, mpx, mpy);
			break;
		case 7:    // What gives you 100 Points
			getBonuspoints(100, mpx, mpy);
			break;
		case 8:    // What gives you 200 Points
			getBonuspoints(200, mpx, mpy);
			break;
		case 6:    // What gives you 500 Points
			getBonuspoints(500, mpx, mpy);
			break;
		case 9:    // What gives you 1000 Points
			getBonuspoints(1000, mpx, mpy);
			break;
		case 10:    // What gives you 5000 Points
			getBonuspoints(5000, mpx, mpy);
			break;
		case 15:           // raygun
			riseBonus(GUNUP_SPRITE, mpx, mpy);
			if (DEATHMATCH)  // Step F2-2: like NetKeen: +5 shots, never more than 99
			{
				inventory.charges += DM_LASER_PICKUP;  // Step C2: values from DMConfig.h
				if (inventory.charges > DM_LASER_MAX)
					inventory.charges = DM_LASER_MAX;
			}
			else if (gBehaviorEngine.mDifficulty <= EASY)
			{
				inventory.charges += 8;
			}
			else 
			{			
			    if( gBehaviorEngine.getEpisode() == 2) // Keen Null
				memcpy(&shotInc, exeptr+0x728C, 1 );
			    
			    inventory.charges += shotInc;
			}
			break;
		case 16:           // the Holy Pogo Stick
			if (DEATHMATCH)  // Step F4-8: Deathmatch: the pogo item gives 3 bombs (max 9)
			{
				inventory.bombs += DM_BOMB_PICKUP;  // Step C2: values from DMConfig.h
				if (inventory.bombs > DM_BOMB_MAX)
					inventory.bombs = DM_BOMB_MAX;
				itemSound(GameSound::GET_ITEM);
				break;
			}
			inventory.HasPogo = 1;
            itemSound(GameSound::GET_PART);
			break;
			
		case 11:
			if (DEATHMATCH)  // Step T4: Deathmatch: the joystick gives the triple laser (10 special shots)
			{
				inventory.laserType = 1;
				inventory.laserShots = DM_TRIPLE_SHOTS;  // Step C2
				if (power == 0)   // Paso K23-4
				riseBonus(GUNUP_SPRITE, mpx, mpy);
				break;
			}
			inventory.canlooseitem[0] = !(inventory.HasJoystick);
			inventory.HasJoystick = true;
            itemSound(GameSound::GET_PART);
			getBonuspoints(10000, mpx, mpy);
			break;
		case 12:
			if (DEATHMATCH)  // Step R1: Deathmatch: the battery gives the rapid laser (15 special shots)
			{
				inventory.laserType = 2;
				inventory.laserShots = DM_RAPID_SHOTS;  // Step C2
				if (power == 0)   // Paso K23-4
				riseBonus(GUNUP_SPRITE, mpx, mpy);
				break;
			}
			inventory.canlooseitem[1] = !(inventory.HasBattery);
			inventory.HasBattery = true;
            itemSound(GameSound::GET_PART);
			getBonuspoints(10000, mpx, mpy);
			break;
		case 13:
			if (DEATHMATCH)  // Step E1: Deathmatch: the vacuum gives the shield for 8 seconds
			{
				extern Uint32 gProtectUntil[8];  // lives in CPlayGameLevel.cpp
				if (m_index < 8)
					gProtectUntil[m_index] = SDL_GetTicks() + DM_SHIELD_MS;  // Step C2
				itemSound(GameSound::GET_PART);
				break;
			}
			inventory.canlooseitem[2] = !(inventory.HasVacuum);
			inventory.HasVacuum = true;
            itemSound(GameSound::GET_PART);
			getBonuspoints(10000, mpx, mpy);
			break;
		case 14:
			if (DEATHMATCH)  // Step D1: Deathmatch: the whiskey gives double damage for 10 seconds
			{
				if (m_index < 8)
					gDoubleUntil[m_index] = SDL_GetTicks() + DM_DOUBLE_MS;  // Step C2
				itemSound(GameSound::GET_PART);
				break;
			}
			inventory.canlooseitem[3] = !(inventory.HasWiskey);
			inventory.HasWiskey = true;
            itemSound(GameSound::GET_PART);
			getBonuspoints(10000, mpx, mpy);
			break;
			
		case 24:
			// in-level teleporter
			// (in level13.ck1 that takes you to the bonus level)
			if (DEATHMATCH)   // Paso K23-4: nobody leaves the level in Deathmatch
				break;
			level_done = LEVEL_TELEPORTER;
			break;
			
		case 22: // Game info block (Youseein your mind or vorticon elder...)
			if (!DEATHMATCH)   // Paso K23-4: no messages in the middle of a fight
				showGameHint(mpx, mpy);
			break;
			
		case 27:
			if (DEATHMATCH)   // Paso K23-4: Deathmatch: the ankh is the 8 seconds shield
			{
				extern Uint32 gProtectUntil[8];  // lives in CPlayGameLevel.cpp
				if (m_index < 8)
					gProtectUntil[m_index] = SDL_GetTicks() + DM_SHIELD_MS;
				itemSound(GameSound::ANKH);
			}
			else
				giveAnkh();
			riseBonus(ANKHUP_SPRITE, mpx, mpy );
			break;

		case 28:
			inventory.charges++;
			if (DEATHMATCH && inventory.charges > DM_LASER_MAX)   // Paso K23-4
				inventory.charges = DM_LASER_MAX;
            itemSound(GameSound::GET_ITEM);
			riseBonus(SHOTUP_SPRITE, mpx, mpy );
			break;
			
		case 17:
			if(!pfrozentime)
				touchedExit(mpx);
			break;
			
		case 23:break;	// these are switches. They cannot not be picked up!
		case 25:break;  // Refer to JumpandPogo to check the activation code
		case 26:break;
		default:
			break;
	}
}




// make some sprite fly (Points, and items) :-)
void CPlayer::riseBonus(int spr, int x, int y)
{
     if (gBehaviorEngine.mOptions[GameOption::RISEBONUS].value)
	 {
		 CRisingPoints *GotPointsObj = new CRisingPoints(mpMap, x<<CSF, y<<CSF);
		 GotPointsObj->mSpriteIdx = spr;
		 gEventManager.add(new EventSpawnObject(GotPointsObj) );
	 }
}




// gives keycard for door doortile to player p
void CPlayer::give_keycard(const int doortile)
{
    size_t maxkeycards = (gBehaviorEngine.mOptions[GameOption::KEYSTACK].value) ? 9 : 1;
    itemSound(GameSound::GET_CARD);

	if (doortile==DOOR_YELLOW && inventory.HasCardYellow < maxkeycards)
		inventory.HasCardYellow++;
	else if (doortile==DOOR_RED && inventory.HasCardRed < maxkeycards)
		inventory.HasCardRed++;
	else if (doortile==DOOR_GREEN && inventory.HasCardGreen < maxkeycards)
		inventory.HasCardGreen++;
	else if (doortile==DOOR_BLUE && inventory.HasCardBlue < maxkeycards)
		inventory.HasCardBlue++;
}




// take away the specified keycard from the player
void CPlayer::take_keycard(const int doortile)
{
	if (doortile==DOOR_YELLOW && inventory.HasCardYellow > 0)
		inventory.HasCardYellow--;
	else if (doortile==DOOR_RED && inventory.HasCardRed > 0)
		inventory.HasCardRed--;
	else if (doortile==DOOR_GREEN && inventory.HasCardGreen > 0)
		inventory.HasCardGreen--;
	else if (doortile==DOOR_BLUE && inventory.HasCardBlue > 0)
		inventory.HasCardBlue--;
}




bool CPlayer::showGameHint(const int mpx, const int mpy)
{
	if(hintused) return false;

    const int ep = gBehaviorEngine.getEpisode();
    const int level = mpMap->getLevel();

    if(ep == 1)
	{
		if(mpMap->at(mpx, mpy) >= 435 && mpMap->at(mpx, mpy) <= 438)
		{
			// it's a garg statue
			int tile = gBehaviorEngine.getPhysicsSettings().misc.one_eyed_tile;
			mpMap->setTile(mpx, mpy, tile, true);
		}
		else // It's a yorp statue.. or something else
		{
			mpMap->setTile(mpx, mpy, 315, true);
		}

        hintstring =  "EP1_YSIYM_LVL" + itoa(level);
	}
    else if(ep == 2)
	{
		// Keen 2 seems to have a bug with those tiles.
		// On other parts on the map they can be triggered
		// This small condition should fix that bug
		int t = mpMap->at(mpx, mpy+1);
		if(t != 429) return false;

		// make the switch stop glowing
        switch(level)
		{
		case 8:
			hintstring = "EP2_VE_NOJUMPINDARK";
			break;
		case 10:
			hintstring = "EP2_VE_EVILBELTS";
			break;
		default:
			return false;
		}
		mpMap->setTile(mpx, mpy+1, 13*14, true);
	}
	hintused = true;
	return true;
}




std::string CPlayer::pollHintMessage()
{
    if(hintstring != "")
	{
		std::string text = hintstring;
		hintstring = "";
		return text;
	}
	return hintstring;
}




void CPlayer::getBonuspoints(int numpts, int mpx, int mpy)
{
    itemSound(GameSound::GET_BONUS);
	incScore(numpts);

	int spr;
	switch(numpts)
	{
		case 100: spr = PT100_SPRITE; break;
		case 200: spr = PT200_SPRITE; break;
		case 500: spr = PT500_SPRITE; break;
		case 1000: spr = PT1000_SPRITE; break;
		case 5000: spr = PT5000_SPRITE; break;
		default: spr = 0; break;
	}

    if (spr) riseBonus(spr, mpx, mpy);
}




void CPlayer::incScore(int numpts)
{
	inventory.score += numpts;
	
	// check if score is > than "extra life at"
	if (int32_t(inventory.score) >= int32_t(inventory.extralifeat))   // 1.0.1: in Deathmatch it can be below 0
	{
        gAudio.stopSound(int(GameSound::GET_BONUS));
        itemSound(GameSound::EXTRA_LIFE);
		inventory.lives++;
		inventory.extralifeat += 20000;
	}
}




void CPlayer::openDoor(int doortile, int doorsprite, int mpx, int mpy)
{
	int chgtotile;
	short tilefix=0;
	std::vector<CTileProperties> &TileProperty = gBehaviorEngine.getTileProperties();

    playSound(GameSound::DOOR_OPEN);
	take_keycard(doortile);

    const int ep = gBehaviorEngine.getEpisode();

	// erase door from map
    if (ep==3)	chgtotile = mpMap->at(mpx-1, mpy);
	else	chgtotile = TileProperty[mpMap->at(mpx ,mpy)].chgtile;

	if(TileProperty[mpMap->at(mpx ,mpy-1)].behaviour>1 &&
			TileProperty[mpMap->at(mpx ,mpy-1)].behaviour<6 ) // This happens because, sometimes the player opens the door
	{	// from a lower part.
		mpMap->setTile(mpx, mpy-1, chgtotile);
		tilefix=1;
	}
	if(TileProperty[mpMap->at(mpx ,mpy)].behaviour>1 &&
			TileProperty[mpMap->at(mpx ,mpy)].behaviour<6) // This happens because, sometimes the player opens the door
	{ // from a lower part.
		mpMap->setTile(mpx, mpy, chgtotile); // upper?
	}
	if(TileProperty[mpMap->at(mpx, mpy+1)].behaviour>1 &&
			TileProperty[mpMap->at(mpx, mpy+1)].behaviour<6) // This happens because, sometimes the player opens the door
	{ // from a lower part.
		mpMap->setTile(mpx, mpy+1, chgtotile); // When he stands in front of the door!
	}

	// replace the door tiles with a door object, which will do the animation
	CDoor *doorobj = new CDoor(mpMap, mpx<<CSF,(mpy-tilefix)<<CSF, doorsprite);
	gEventManager.add(new EventSpawnObject(doorobj) );    
}



void CPlayer::giveAnkh()
{
    itemSound(GameSound::ANKH);
	if(ankhtime == 0)
	{
	    gEventManager.add(new EventSpawnObject(new CAnkhShield(*this)) );
	}
	ankhtime = PLAY_ANKH_TIME;
}

