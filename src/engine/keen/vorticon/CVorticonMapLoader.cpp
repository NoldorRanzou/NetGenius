/*
 * CVorticonMapLoader.cpp
 *
 *  Created on: 09.10.2009
 *      Author: gerstrong
 */

#include "CVorticonMapLoader.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <base/interface/FindFile.h>
#include <base/GsLogging.h>
#include <base/video/CVideoDriver.h>
#include <fileio/fileio.h>
#include "fileio/ResourceMgmt.h"
#include "fileio/compression/CRLE.h"
#include "engine/core/CBehaviorEngine.h"
#include "graphics/GsGraphics.h"
#include "engine/core/CResourceLoader.h"
#include "fileio/Oldsavegamestructs.h"

#include "ai/CYorp.h"
#include "ai/CGarg.h"
#include "ai/CAutoRay.h"
#include "ai/CVorticon.h"
#include "ai/CManglingMachine.h"
#include "ai/CVortiKid.h"
#include "ai/CVorticonElite.h"
#include "ai/CVortiMom.h"
#include "ai/CVortiNinja.h"
#include "ai/CBallJack.h"
#include "ai/CButler.h"
#include "ai/CDoor.h"
#include "ai/CFoob.h"
#include "ai/CTank.h"
#include "ai/CGuardRobot.h"
#include "ai/CTeleporter.h"
#include "ai/CMessie.h"
#include "ai/CMeep.h"
#include "ai/CPlatform.h"
#include "ai/CRope.h"
#include "ai/CScrub.h"
#include "ai/CIceCannon.h"
#include "ai/CSpark.h"

// Deathmatch: spawn points placed in the level with object number 100
const unsigned int DM_SPAWN_OBJECT = 100;
int gDMSpawnCount = 0;
int gDMSpawnX[32] = {0};
int gDMSpawnY[32] = {0};
bool gMonsters = true;  // Paso 124: Deathmatch with monsters? (the menu changes it)
extern bool DEATHMATCH;  // Paso 125: lives in CPlayGameLevel.cpp
std::string NetTest_GetDownloadedLevel(int level);  // Paso 403b: lives in NetTest.cpp
bool DM_NewItems();                  // Paso K23-4: lives in CPlayerItems.cpp (true = Keen 2 or 3)
void PowerItems_Build(CMap &map);    // Paso K23-4: lives in CPlayerItems.cpp

// Paso K23-4: Deathmatch in a level without spawn points: look for up to 8 good places, far from each other.
// Every PC reads the same map, so all of them find the same places.
static void findSpawnPoints(CMap &map)
{
	const int w = int(map.m_width);
	const int h = int(map.m_height);
	const std::vector<CTileProperties> &prop = gBehaviorEngine.getTileProperties();
	auto propAt = [&](const int x, const int y) -> const CTileProperties&
	{
		const Uint16 tile = map.at(x, y);
		return prop[tile < prop.size() ? tile : 0];
	};
	// A place where a Keen can be: not a wall, not a closed door, not deadly
	auto isFree = [&](const int x, const int y)
	{
		if (x < 2 || y < 2 || x >= w - 2 || y >= h - 2)
			return false;
		const CTileProperties &p = propAt(x, y);
		return !p.bleft && !p.bright && !p.bdown && p.behaviour != 1 && !(p.behaviour >= 2 && p.behaviour <= 5);
	};

	// Start where the level puts Keen (object 255)
	GsVec2D<int> start(-1, -1);
	for (int y = 0; y < h && start.x < 0; y++)
		for (int x = 0; x < w && start.x < 0; x++)
			if (map.getInfoData(GsVec2D<Uint32>(x, y)) == 255)
				start = GsVec2D<int>(x, y);
	if (start.x < 0)
		return;

	// Which places are connected with the start, without going through walls or closed doors
	std::vector<char> seen(size_t(w) * h, 0);
	std::vector<GsVec2D<int>> todo;
	auto visit = [&](const int x, const int y)
	{
		if (!isFree(x, y) || seen[size_t(y) * w + x])
			return;
		seen[size_t(y) * w + x] = 1;
		todo.push_back(GsVec2D<int>(x, y));
	};
	visit(start.x, start.y);
	visit(start.x, start.y + 1);
	while (!todo.empty())
	{
		const GsVec2D<int> pos = todo.back();
		todo.pop_back();
		visit(pos.x - 1, pos.y);
		visit(pos.x + 1, pos.y);
		visit(pos.x, pos.y - 1);
		if (!(pos.y + 1 < h && propAt(pos.x, pos.y + 1).bup))   // Not down through a thin floor
			visit(pos.x, pos.y + 1);
	}

	// Good places: firm floor, room for a Keen, nothing standing there and an item close by (so people go there)
	auto isSeen = [&](const int x, const int y) { return x >= 0 && y >= 0 && x < w && y < h && seen[size_t(y) * w + x]; };
	std::vector<GsVec2D<int>> good;    // with an item close by
	std::vector<GsVec2D<int>> plain;   // without items: only if there are not enough of the others
	for (int y = 2; y < h - 4; y++)
	{
		for (int x = 3; x < w - 3; x++)
		{
			bool ok = true;
			for (int k = -1; k <= 1 && ok; k++)
			{
				const CTileProperties &ground = propAt(x + k, y + 2);
				ok = isSeen(x + k, y) && isSeen(x + k, y + 1) && ground.bup == 1 && ground.behaviour != 1 &&
				     map.getInfoData(GsVec2D<Uint32>(x + k, y)) == 0 &&
				     map.getInfoData(GsVec2D<Uint32>(x + k, y + 1)) == 0;
			}
			if (!ok)
				continue;
			bool itemNear = false;
			for (int iy = y - 3; iy <= y + 1 && !itemNear; iy++)
				for (int ix = x - 5; ix <= x + 5 && !itemNear; ix++)
				{
					const int b = isSeen(ix, iy) ? int(propAt(ix, iy).behaviour) : 0;
					itemNear = (b >= 6 && b <= 16) || (b >= 18 && b <= 21) || b == 27 || b == 28;
				}
			(itemNear ? good : plain).push_back(GsVec2D<int>(x, y));
		}
	}

	// The first point is the normal start; each new one is the place farthest from all the others
	std::vector<GsVec2D<int>> chosen(1, start);
	bool usePlain = false;
	while (chosen.size() < (usePlain ? 4 : 8))
	{
		const std::vector<GsVec2D<int>> &list = usePlain ? plain : good;
		int best = -1, bestDist = 6 * 6 - 1;   // Never closer than 6 blocks
		for (size_t k = 0; k < list.size(); k++)
		{
			int nearest = 1 << 30;
			for (const auto &c : chosen)
			{
				const int dx = list[k].x - c.x, dy = list[k].y - c.y;
				nearest = std::min(nearest, dx * dx + dy * dy);
			}
			if (nearest > bestDist)
			{
				bestDist = nearest;
				best = int(k);
			}
		}
		if (best >= 0)
			chosen.push_back(list[size_t(best)]);
		else if (!usePlain)
			usePlain = true;
		else
			break;
	}

	for (const auto &c : chosen)
	{
		gDMSpawnX[gDMSpawnCount] = c.x << CSF;
		gDMSpawnY[gDMSpawnCount] = c.y << CSF;
		gDMSpawnCount++;
		gLogging.ftextOut(FONTCOLORS::GREEN, "[SPAWN] Automatic point %d at (%d,%d)<br>", gDMSpawnCount, c.x, c.y);
	}
}


CVorticonMapLoaderBase::CVorticonMapLoaderBase( std::shared_ptr<CMap> &map ) :
mpMap(map)
{}

CVorticonMapLoader::CVorticonMapLoader( std::shared_ptr<CMap> &map,
					std::vector<std::unique_ptr<CVorticonSpriteObject> > &spriteObjectContainer) :
CVorticonMapLoaderBase(map),
m_NessieAlreadySpawned(false),
mpSpriteObjectContainer(spriteObjectContainer)
{}

CVorticonMapLoaderWithPlayer::CVorticonMapLoaderWithPlayer(std::shared_ptr<CMap> &map,
			    std::vector<CPlayer> &playerContainer,
			    std::vector<std::unique_ptr<CVorticonSpriteObject> > &spriteObjectContainer) :
CVorticonMapLoader(map, spriteObjectContainer),
m_checkpointset(false),
mPlayerContainer(playerContainer)
{}



void CVorticonMapLoaderBase::blitPlaneToMap(std::vector<Uint16> &planeitems,
                                            const Uint16 planesize,
                                            const Uint16 planeID,
                                            const Uint16 tilemapID)
{
    Uint32 curmapx = 0, curmapy = 0;

    const unsigned int startOffest = planesize*planeID+17;

    // Some mods seem to incorrectly read the planes, so if there is no data left, just break wiht
    // this trick.
    const unsigned int realSize = planeitems.size()-startOffest;
    const unsigned int desiredSize = planesize;
    const unsigned int obtainedSize = std::min(realSize, desiredSize);

    for( size_t c=0 ; c<obtainedSize ; c++ ) // Check against Tilesize
    {
        int t = planeitems.at(startOffest+c);

        const GsVec2D<Uint32> pos(curmapx, curmapy);

        if(tilemapID == 2)
            mpMap->setInfoTile( pos, t);
        else
            mpMap->setTile(curmapx, curmapy, t, false, tilemapID);

        curmapx++;
        if (curmapx >= mpMap->m_width)
        {
            curmapx = 0;
            curmapy++;
            if (curmapy >= mpMap->m_height) break;
        }

        /*if(t > 255)
        {
            t=0; // If there are some invalid values in the file, set them to zero.
        }*/
    }
}



bool CVorticonMapLoaderBase::loadBase(  Uint8 episode, 
					Uint8 level, 
					const std::string& path, 
                    const bool loadNewMusic )
{  
	std::vector<Uint16> planeitems;

    // Taken from the original CloneKeen. If hard-mode chosen, swap levels 5 and 9 Episode 1
    if(episode == 1 && gBehaviorEngine.mDifficulty >= HARD)
    {
        if(level == 5)
            level = 9;
        else if(level == 9)
            level = 5;
    }
    
    std::string levelname = "level";
	if(level < 10) levelname += "0";
	levelname += itoa(level) + ".ck" + itoa(episode);

    mpMap->resetScrolls();
	mpMap->m_gamepath = path;
	mpMap->m_worldmap = (level == 80);

    auto &musPlayer = gMusicPlayer;

	// HQ Music. Load Music for a level if you have HQP
	if(loadNewMusic)
	{
        musPlayer.stop();

		// If no music from the songlist could be loaded try the normal table which
		// has another format. It is part of HQP
        if(!musPlayer.LoadfromSonglist(path, level))
        {
            musPlayer.LoadfromMusicTable(path, levelname);
        }
	}

	// decompress map RLEW data
	std::ifstream MapFile;
	// Paso 403b: online, use the server's version of this level if we downloaded it
	bool fileopen = false;
	const std::string downloaded = NetTest_GetDownloadedLevel(level);
	if (!downloaded.empty())
	{
		MapFile.open(downloaded, std::ios::binary);
		fileopen = MapFile.is_open();
	}
	if (!fileopen)  // Not downloaded (or could not open it): our own file, as always
		fileopen = OpenGameFileR(MapFile, getResourceFilename(levelname,path,true,false), std::ios::binary);

	if (!fileopen)
	{
		// only record this error message on build platforms that log errors
		// to a file and not to the screen.
		gLogging.ftextOut("MapLoader: unable to open file %s<br>", levelname.c_str());
		return false;
	}
	gLogging.ftextOut("MapLoader: file %s opened. Loading...<br>", levelname.c_str());

	MapFile.seekg (0, std::ios::beg);

	// load the compressed data into the memory
	std::vector<Uint8>	compdata;
	while( !MapFile.eof() )
	{
		compdata.push_back(static_cast<Uint8>(MapFile.get()));
	}

	MapFile.close();

	CRLE RLE;
    RLE.expandSwapped(planeitems, compdata, 0xFEFE);

	// Here goes the memory allocation function
	const Uint16 w =  planeitems.at(1);
	const Uint16 h =  planeitems.at(2);
    mpMap->setupEmptyDataPlanes(2, 16, w, h);

	unsigned int planesize = 0;
	planesize = planeitems.at(8);
	planesize /= 2; // We have two planes

	blitPlaneToMap( planeitems, planesize, 0, 0);
	blitPlaneToMap( planeitems, planesize, 0, 1);
	blitPlaneToMap( planeitems, planesize, 1, 2);

    mpMap->resetScrollBlocker();
    mpMap->collectBlockersCoordiantes();
    mpMap->setupAnimationTimer();
	return true;
}

void CVorticonMapLoaderWithPlayer::loadSprites( Uint8 episode, 
						Uint8 level )
{
	if( !mpSpriteObjectContainer.empty() )
	    mpSpriteObjectContainer.clear();
	
	mpSpriteObjectContainer.reserve(2000);
	gDMSpawnCount = 0;  // New level: forget old spawn points
	
	for( size_t curmapx = 0; curmapx<mpMap->m_width ; curmapx++ )
	{
        for( size_t curmapy = 0; curmapy<mpMap->m_height ; curmapy++ )
        {
            const size_t t = mpMap->getInfoData(
                        GsVec2D<Uint32>(curmapx, curmapy) );

            if (mpMap->m_worldmap)
                addWorldMapObject(t, curmapx, curmapy,  episode );
            else
                addSpriteObject(t, curmapx, curmapy, episode, level);
        }

	}	

	// Paso K23-4: Keen 2 and 3 have no Deathmatch maps: find spawn points and choose the power items
	if (DEATHMATCH && !mpMap->m_worldmap && DM_NewItems() && gDMSpawnCount == 0)
		findSpawnPoints(*mpMap);
	PowerItems_Build(*mpMap);
}


// Loads the map into the memory
bool CVorticonMapLoaderBase::load( Uint8 episode, 
				    Uint8 level, 
				    const std::string& path, 
				    bool loadNewMusic )
{	
	std::vector<Uint16> planeitems;
	
	if( !loadBase( episode, level, path, loadNewMusic) )
	{
	    return false;
	}
	
	// Set Map Delegation Object and refresh whole level
    mpMap->drawAll();
    const auto scroll = mpMap->getMainScrollCoords();
    gVideoDriver.updateScrollBuffer( scroll.x, scroll.y );

	return true;
}

bool CVorticonMapLoaderWithPlayer::load( Uint8 episode, 
                                         Uint8 level,
                                         const std::string& path,
                                         bool loadNewMusic,
                                         bool stategame )
{	
    if( !loadBase( episode, level, path, loadNewMusic ) )
    {
        return false;
    }

    if( !stategame )
    {
        loadSprites(episode, level );
    }

    // Set Map Delegation Object and refresh whole level
    mpMap->drawAll();
    const auto scroll = mpMap->getMainScrollCoords();
    gVideoDriver.updateScrollBuffer( scroll.x, scroll.y );

    return true;
}

void CVorticonMapLoaderWithPlayer::addWorldMapObject(unsigned int t, Uint16 x, Uint16 y, int episode)
{
    // This function add sprites on the map. Most of the objects are invisible.
    // TODO : Please convert this into ifs. There are more conditions than just switch.agree
    switch(t)
    {
    case 0: break;       // blank
    case 0xFF:            // player start point
        if(!m_checkpointset)
        {
            for( auto &player : mPlayerContainer )
            {
                player.exists = false;
                player.moveToForce(x<<CSF, y<<CSF);
            }
        }

        for( auto &player : mPlayerContainer )
        {
            player.setupforLevelPlay();
            player.noclipping = player.solid = !gBehaviorEngine.mCheatmode.noclipping;
        }

        break;
    case NESSIE_PATH:          // spawn nessie at first occurance of her path
        if (episode==3)
        {
            if (!m_NessieAlreadySpawned)
            {
                std::unique_ptr<CMessie> messie(new CMessie(mpMap, x<<CSF, y<<CSF));
                m_NessieAlreadySpawned = true;
                mpSpriteObjectContainer.push_back(move(messie));
            }
        }
        break;
    default:             // level marker

        if(!mPlayerContainer.empty())
        {

            if ((t&0x7fff) <= MAX_LEVELS_VORTICON && mPlayerContainer.front().mp_levels_completed[t&0x00ff])
            {
                // Change the level tile to a done sign
                int newtile = gBehaviorEngine.getTileProperties()[mpMap->at(x,y)].chgtile;

                // Consistency check! Some Mods have issues with that.
                if(episode == 1 || episode == 2)
                {
                    //Use default small tile
                    newtile = 77;

                    // try to guess, if it is a 32x32 (4 16x16) Tile
                    if(mpMap->at(x-1,y-1) == (unsigned int) newtile &&
                            mpMap->at(x,y-1) == (unsigned int) newtile  &&
                            mpMap->at(x-1,y) == (unsigned int) newtile)
                    {
                        mpMap->setTile(x-1, y-1, 78);
                        mpMap->setTile(x, y-1, 79);
                        mpMap->setTile(x-1, y, 80);
                        newtile = 81; // br. this one
                    }
                }
                else if(episode == 3)
                {
                    newtile = 56;
                    // try to guess, if it is a 32x32 (4 16x16) Tile
                    if(mpMap->at(x-1, y-1) == (unsigned int) newtile &&
                            mpMap->at(x, y-1) == (unsigned int) newtile  &&
                            mpMap->at(x-1, y) == (unsigned int) newtile)
                    {
                        mpMap->setTile(x-1, y-1, 52);
                        mpMap->setTile(x, y-1, 53);
                        mpMap->setTile(x-1, y, 54);
                        newtile = 55;
                    }
                }
                mpMap->setTile(x, y, newtile);
            }
        }
        break;
	}
}

void CVorticonMapLoaderWithPlayer::addSpriteObject(unsigned int t, Uint16 x, Uint16 y, int episode, int level)
{
	if(t)
	{
		if (t == DM_SPAWN_OBJECT)  // Deathmatch spawn point: save it, create nothing
		{
			if (gDMSpawnCount < 32)
			{
				gDMSpawnX[gDMSpawnCount] = x << CSF;
				gDMSpawnY[gDMSpawnCount] = y << CSF;
				gDMSpawnCount++;
				gLogging.ftextOut(FONTCOLORS::GREEN, "[SPAWN] Point %d at (%d,%d)<br>", gDMSpawnCount, x, y);
			}
			return;
		}
		if (t==255) // The player in the level!
		{
			if(x >= mpMap->m_width-2) // Edge bug. Keen would fall in some levels without this.
				x = 4;

			if(y >= mpMap->m_height-2) // Edge bug. Keen would fall in some levels without this.
				y = 4;
			
			for( auto &player : mPlayerContainer )
			{
				player.exists = false;
				player.moveToForce(x<<CSF, y<<CSF);
				player.alignToTile();
				player.setupforLevelPlay();
			}
		}
		else
		{
            CVorticonSpriteObject *enemyobject = nullptr;

			switch(t)
			{
			case 0: break;
			//case -1: break;
			case 1:  // yorp (ep1) vort (ep2&3)
				if (episode == 1)
				{
                    enemyobject = new CYorp( mpMap, x<<CSF, y<<CSF );
				}
				else if(episode == 2 || episode == 3)
				{
                    enemyobject = new CVorticon( mpMap, x<<CSF, y<<CSF);
				}
				break;
			case 2:    // garg (ep1) baby vorticon (ep2&3)
				if (episode == 1)
				{
                    enemyobject = new CGarg( mpMap, x<<CSF, y<<CSF );
				}
				else
				{
                    enemyobject = new CVortikid( mpMap, x<<CSF, y<<CSF );
				}

				break;
			case 3:    // vorticon (ep1) Vorticon Commander (ep2)
				if (episode==1)
				{
					CPhysicsSettings &Phy = gBehaviorEngine.getPhysicsSettings();

					size_t health = (level==16) ? Phy.vorticon.commander_hp : Phy.vorticon.default_hp;
                    enemyobject = new CVorticon( mpMap, x<<CSF, y<<CSF, health );
				}
				else if (episode==2)
				{
                    enemyobject = new CVorticonElite( mpMap, x<<CSF, y<<CSF);
				}
				else if (episode==3)
				{
                    enemyobject = new CVortiMom( mpMap, x<<CSF, y<<CSF);
				}
				break;
			case 4:    // butler (ep1) or scrub (ep2) or meep (ep3)
				if (episode==1)
                    enemyobject = new CButler( mpMap, x<<CSF, y<<CSF);
				else if (episode==2)
                    enemyobject = new CScrub( mpMap, x<<CSF, y<<CSF);
				else if (episode==3)
                    enemyobject = new CMeep( mpMap, x<<CSF, y<<CSF);
				break;
			case 5:    // tank robot (ep1&2) vorticon ninja (ep3)
				if (episode==1)
                    enemyobject = new CTank( mpMap, x<<CSF, y<<CSF);
				else if (episode==2)
                    enemyobject = new CGuardRobot( mpMap, x<<CSF, y<<CSF);
				else if (episode==3)
                    enemyobject = new CVortiNinja( mpMap, x<<CSF, y<<CSF);
				break;
			case 6:    // up-right-flying ice chunk (ep1) horiz platform (ep2)
				// foob (ep3)
				if (episode==1)
				{
                    enemyobject = new CIceCannon( mpMap, x<<CSF, y<<CSF, 1, -1 );
				}
				else if (episode==2)
				{
                    enemyobject = new CPlatform( mpMap,x<<CSF, (y<<CSF)-(4<<STC));
				}
				else if (episode==3)
				{
                    enemyobject = new CFoob( mpMap, x<<CSF, y<<CSF);
				}
				break;
			case 7:   // spark (ep2) ball (ep3) ice cannon upwards (ep1)
				if (episode==1)
				{
                    enemyobject = new CIceCannon( mpMap,x<<CSF, y<<CSF, 0, -1);
				}
				else if (episode==2)
				{
                    enemyobject = new CSpark( mpMap, x<<CSF, y<<CSF);
				}
				else if (episode==3)
				{
                    enemyobject = new CBallJack( mpMap, x<<CSF, y<<CSF, OBJ_BALL);
				}
				break;
			case 8:    // jack (ep3) and ice cannon down (ep1)
				if (episode==1)
				{
                    enemyobject = new CIceCannon( mpMap, x<<CSF, y<<CSF,0,1);
				}
				else if (episode==3)
				{
                    enemyobject = new CBallJack( mpMap, x<<CSF, y<<CSF, OBJ_JACK);
				}
				break;
			case 9:    // up-left-flying ice chunk (ep1) horiz platform (ep3)
				if (episode==1)
				{
                    enemyobject = new CIceCannon( mpMap, x<<CSF, y<<CSF,-1,-1);
				}
				else if (episode==3)
				{
                    enemyobject = new CPlatform( mpMap, x<<CSF, (y<<CSF)-(4<<STC));
				}
				break;
			case 10:   // rope holding the stone above the final vorticon (ep1)
				// vert platform (ep3)
				if (episode==1)
				{
                    enemyobject = new CRope( mpMap, x<<CSF, y<<CSF);
				}
				else if (episode==3)
				{
                    enemyobject = new CPlatformVert( mpMap, x<<CSF, y<<CSF);
				}
				break;
			case 11:   // jumping vorticon (ep3)
				if (episode==3)
				{
                    enemyobject = new CVorticon( mpMap, x<<CSF, y<<CSF );
				}
				break;
			case 12:   // sparks in mortimer's machine
                enemyobject = new CManglingMachine( mpMap, x<<CSF, y<<CSF,SE_MORTIMER_SPARK);
				enemyobject->solid = false;
				break;
			case 13:   // mortimer's heart
                enemyobject = new CManglingMachine( mpMap, x<<CSF, y<<CSF,SE_MORTIMER_HEART);
				enemyobject->solid = false;
				break;
			case 14:   // right-pointing raygun (ep3)
                enemyobject = new CAutoRay(mpMap, x<<CSF, y<<CSF, CAutoRay::HORIZONTAL);
				break;
			case 15:   // vertical raygun (ep3)
                enemyobject = new CAutoRay(mpMap, x<<CSF, y<<CSF, CAutoRay::VERTICAL);
				break;
			case 16:  // mortimer's arms
                enemyobject = new CManglingMachine( mpMap, x<<CSF, y<<CSF, SE_MORTIMER_ARM );
				enemyobject->solid = false;
				break;
			case 17:  // mortimer's left leg
                enemyobject = new CManglingMachine( mpMap, x<<CSF, y<<CSF, SE_MORTIMER_LEG_LEFT );
				enemyobject->solid = false;
				break;
			case 18:  // mortimer's right leg
                enemyobject = new CManglingMachine( mpMap, x<<CSF, y<<CSF, SE_MORTIMER_LEG_RIGHT );
				enemyobject->solid = false;
				break;
			default:
				gLogging.ftextOut(FONTCOLORS::PURPLE,"unknown enemy type %d at (%d,%d)<br>", t, x, y);
				break;
			}

			// Paso K23-4: Deathmatch: Mortimer's machine is left out (destroying it would start the ending)
			if (enemyobject != nullptr && DEATHMATCH && dynamic_cast<CManglingMachine*>(enemyobject))
			{
				delete enemyobject;
				enemyobject = nullptr;
			}

			// Paso 125: Deathmatch with MONSTERS OFF: no creatures (platforms, ropes and guns stay)
			if (enemyobject != nullptr && DEATHMATCH && !gMonsters)
			{
				const bool isMonster =
					dynamic_cast<CYorp*>(enemyobject) || dynamic_cast<CGarg*>(enemyobject) ||
					dynamic_cast<CVorticon*>(enemyobject) || dynamic_cast<CVortikid*>(enemyobject) ||
					dynamic_cast<CVorticonElite*>(enemyobject) || dynamic_cast<CVortiMom*>(enemyobject) ||
					dynamic_cast<CButler*>(enemyobject) || dynamic_cast<CScrub*>(enemyobject) ||
					dynamic_cast<CMeep*>(enemyobject) || dynamic_cast<CTank*>(enemyobject) ||
					dynamic_cast<CGuardRobot*>(enemyobject) || dynamic_cast<CVortiNinja*>(enemyobject) ||
					dynamic_cast<CFoob*>(enemyobject) || dynamic_cast<CBallJack*>(enemyobject);
				if (isMonster)
				{
					delete enemyobject;     // Not a monster we want: throw it away
					enemyobject = nullptr;
				}
			}
			if(enemyobject != NULL)
			{
			    std::unique_ptr<CVorticonSpriteObject> obj(enemyobject);
			    mpSpriteObjectContainer.push_back(move(obj));
			}
		}
	}
}

/**
 * \brief As the original Commander Keen games have bugs, this function will fix them. it only will trigger.
 * \param currentTile	Number of the tile that will be modified to get the bug fixed.
 * \param curmapX		X-Coordinate of the map not CSFed
 * \param curmapY		Y-Coordinate of the map not CSFed
 * \param episode		Episode of the game
 */
/*void CVorticonMapLoaderBase::fixLevelTiles(int &currentTile, const Uint16 curmapX, const Uint16 curmapY, const int episode, const int level)
{
	if( episode == 1 && level == 14 )
	{
		if( (curmapX == 14 && curmapY == 10) || (curmapX == 13 && curmapY == 13) )
			currentTile = 143;
		else if( (curmapX == 14 && curmapY == 11) || (curmapX == 13 && curmapY == 14) )
			currentTile = 331;
	}
	else if( episode == 2 && level == 15 )
	{
		if( curmapX == 50 && curmapY == 18 )
			currentTile = 187;
	}
	else if( episode == 3 && level == 8 )
	{
		if( ( curmapX == 77 && curmapY == 52 ) ||
				( ( curmapX == 94 || curmapX == 95 || curmapX == 96 ) && curmapY == 15 ) )
			currentTile = 169;
	}
	else if( episode == 3 && level == 15 )
	{
		if( ( curmapX == 32 || curmapX == 33 ) && curmapY == 113 )
			currentTile = 482;
	}
}*/
