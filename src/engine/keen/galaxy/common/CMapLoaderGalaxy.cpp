
/*
 * CVorticonMapLoaderGalaxy.cpp
 *
 *  Created on: 29.05.2010
 *      Author: gerstrong
 *
 *	This class is responsible for loading the Sprites and Tiles of a memory into the memory.
 *	TODO: This must be split up for Episodes 4, 5, 6 and Dreams.
 */

#include "CMapLoaderGalaxy.h"
#include "engine/core/CCamera.h"
#include "fileio/KeenFiles.h"
#include <engine/core/CBehaviorEngine.h>
#include <fileio/ResourceMgmt.h>
#include <fileio/fileio.h>
#include <fileio/compression/CCarmack.h>
#include <fileio/compression/CRLE.h>
#include <base/video/CVideoDriver.h>
#include <base/GsLogging.h>
#include <base/interface/StringUtils.h>
#include <base/interface/FindFile.h>
#include <base/audio/music/CMusic.h>

#include <fstream>

std::string NetTest_GetDownloadedLevel(int level);   // Paso K4-72a: lives in NetTest.cpp ("" = use our own GAMEMAPS)

// Paso K4-48e1: "Keen start" marks found in the level (Deathmatch spawn points)
int gK4SpawnCount = 0;
int gK4SpawnTileX[32] = {0};
int gK4SpawnTileY[32] = {0};
int gK4SpawnDir[32] = {0};   // 1 = facing right, -1 = facing left

extern bool DEATHMATCH;   // Paso K4-51a: true = Deathmatch
extern bool gMonsters;    // Paso K4-51a: the MONSTERS option (lives in CVorticonMapLoader.cpp)
#include "engine/keen/galaxy/common/ai/CSpriteItem.h"   // Paso K4-60b
#include "engine/keen/galaxy/res/NetKeenGfx.h"          // Paso K4-60b: bomb pictures
extern int gNetKeenSpriteBase;                          // Paso K4-60b: lives in CEGAGraphicsGalaxy.cpp
extern bool gNetKeenPack;                               // Paso K4-76a: lives in CEGAGraphicsGalaxy.cpp
#include "engine/keen/galaxy/common/ai/Autogun.h"       // Paso K4-77b: turrets
#include "engine/keen/galaxy/common/ai/platforms.h"     // Paso K4-77b: platforms that follow arrows

// Paso K4-77b: the maps of NetKeen use the numbers of Keen 5 for turrets and special platforms
// (in Keen 4 the same numbers are other things). Returns nullptr if the number is none of them.
static CGalaxySpriteObject *K4_NetKeenObject(std::shared_ptr<CMap> map, const int id, const int x, const int y)
{
    static const direction_t horDir[4] = {CENTER, RIGHT, CENTER, LEFT};   // order: up, right, down, left
    static const direction_t verDir[4] = {UP, CENTER, DOWN, CENTER};
    const int plat = 0x316A;                                              // the platform of Keen 4

    if (id >= 45 && id <= 56)            // turrets
    {
        const int d = (id - 45) % 4;
        // Paso K5-3: they shoot the purple laser of NetKeen (the one of Keen 5), not the darts of Keen 4
        return new galaxy::AutoShot(map, id, x, y, horDir[d], verDir[d],
                                    gNetKeenSpriteBase + NK_SPR_LASER, 0, true);
    }
    if (id >= 36 && id <= 39)            // platforms that follow the arrows (red)
        return new galaxy::CVarPlatform(map, id, x, y, horDir[id - 36], verDir[id - 36], plat, 0);
    if (id >= 80 && id <= 83)            // platforms that follow the arrows (purple)
        return new galaxy::CVarPlatform(map, id, x, y, horDir[id - 80], verDir[id - 80], plat, 0);
    if (id == 40)                        // the one that runs away from you
        return new galaxy::CPlatformMoveAway(map, id, x, y, CENTER, LEFT, plat, 0);
    if (id == 84 || id == 86)            // up and down (purple)
        return new galaxy::CPlatformVertical(map, id, x, y, id == 84 ? UP : DOWN, plat, 0);
    if (id == 85 || id == 87)            // left and right (purple)
        return new galaxy::CPlatformHorizontal(map, id, id == 85 ? RIGHT : LEFT, x, y, plat, 0);
    return nullptr;
}

// Paso K4-51a: Keen 4: true = this map mark is a creature (not a platform, item, trap or friend)
static bool K4_IsMonster(const int foeID)
{
    return foeID == 0x05 ||                       // Berkeloid
           (foeID >= 0x07 && foeID <= 0x18) ||    // Wormmouth ... Sprite
           (foeID >= 0x2B && foeID <= 0x34) ||    // the same ones, for NORMAL and HARD
           foeID == 0x4A ||                       // Arachnut (HARD)
           foeID == 0x4D || foeID == 0x4E ||      // Blue bird (NORMAL and HARD)
           foeID == 0x57 || foeID == 0x58;        // Dopefish (NORMAL and HARD)
}

// Paso K56-1: the same for Keen 5 (turrets, platforms and fuses are not creatures)
static bool K5_IsMonster(const int foeID)
{
    return (foeID >= 0x04 && foeID <= 0x18) ||    // Sparky, mine, Slicestar, Robo Red, Spirogrip
           (foeID >= 0x2A && foeID <= 0x2C) ||    // Ampton
           (foeID >= 0x47 && foeID <= 0x4F) ||    // Volteface, Shelly, Spindred
           (foeID >= 0x58 && foeID <= 0x5A) ||    // Shikadi Master
           (foeID >= 0x63 && foeID <= 0x6B) ||    // Shikadi, Shockshund, Sphereful
           foeID == 0x7C;                         // Korath inhabitant
}

// Paso K56-1: and for Keen 6
static bool K6_IsMonster(const int foeID)
{
    return (foeID >= 0x04 && foeID <= 0x0E) ||    // Bloog, Blooglet
           foeID == 0x12 || foeID == 0x13 ||      // Fleex
           foeID == 0x2A || foeID == 0x2B ||      // Bobba
           (foeID >= 0x2F && foeID <= 0x34) ||    // Nospike, Gik
           (foeID >= 0x46 && foeID <= 0x48) ||    // Orbatrix
           (foeID >= 0x4A && foeID <= 0x57) ||    // Bip ship, Flect, Blorb, Ceilick, Blooguard
           (foeID >= 0x66 && foeID <= 0x68) ||    // Babobba
           foeID == 0x6C;                         // Bip
}

// Paso K56-1: Keen 5 and Keen 6 in Deathmatch: which NetKeen item goes in the place of this map mark?
// Returns its picture, 0 = the mark is not one of ours, -1 = leave the place empty.
// "turn" counts the 5000 point items: triple laser, shield, double damage, triple laser...
static int K56_ItemOfMark(const int ep, const int foeID, int &turn)
{
    static const int turnPics[3] = { NK_SPR_TRIPLE, NK_SPR_SHIELD, NK_SPR_DOUBLE };

    switch (foeID)
    {
    // Marks for new maps, the same in both games
    case 210: return NK_SPR_ICON1;
    case 211: return NK_SPR_TRIPLE;
    case 212: return NK_SPR_RAPID;
    case 213: return NK_SPR_SHIELD;
    case 214: return NK_SPR_DOUBLE;

    // Things that the maps of the game already have
    case 0x43: return NK_SPR_ICON1;             // extra life: bombs
    case 0x45: return NK_SPR_RAPID;             // emergency gun: rapid laser
    case 0x42: return turnPics[(turn++) % 3];   // 5000 points
    default: break;
    }

    if (ep == 5)
    {
        if (foeID == 0x46) return NK_SPR_SHIELD;   // the keycard
        if (foeID == 0x29) return -1;              // fuses and QED: they would end the level
    }
    else if (ep == 6)
    {
        if (foeID == 0x63) return NK_SPR_TRIPLE;   // hook, sandwich and rocket card: they would end the level
        if (foeID == 0x64) return NK_SPR_SHIELD;
        if (foeID == 0x65) return NK_SPR_DOUBLE;
        if (foeID == 0x18) return -1;              // Molly: she would end the game
    }
    return 0;
}

// Paso K4-79a: Keen 4 in Deathmatch: the marks for new maps, the same numbers as in the other games.
// Returns the picture of the item, 0 = the mark is not one of them
static int K4_ItemOfNewMark(const int foeID)
{
    switch (foeID)
    {
    case 210: return NK_SPR_ICON1;    // bombs
    case 211: return NK_SPR_TRIPLE;   // triple laser
    case 212: return NK_SPR_RAPID;    // rapid laser
    case 213: return NK_SPR_SHIELD;   // shield
    case 214: return NK_SPR_DOUBLE;   // double damage
    default:  return 0;
    }
}

namespace galaxy
{



CMapLoaderGalaxy::CMapLoaderGalaxy(std::vector< std::shared_ptr<CGalaxySpriteObject> > &ObjectPtr,
        std::vector<CInventory> &inventoryVec):
m_ObjectPtr(ObjectPtr),
mInventoryVec(inventoryVec),
mNumLoadedPlayers(0)
{}

// Gets returns the address of the datablock of the exe file, in where the
size_t CMapLoaderGalaxy::getMapheadOffset()
{
	size_t offset = 0;

    const auto ep = gKeenFiles.exeFile.getEpisode();
    const auto version = gKeenFiles.exeFile.getEXEVersion();

    switch(ep)
	{
	case 4:	offset = 0x24830; break;
	case 5:	offset = 0x25990; break;
    case 6:
    {
        if(version == 150)
            offset = 0x29AE0;
        else
            offset = gKeenFiles.exeFile.isDemo() ? 0x1F560 : 0x25080;
        break;
    }
	default:	break;
	}

	// Get the offset of the MAPHEAD. It is told that it always begins with $ABCD as word type
	return offset;
}


size_t findInStream(std::ifstream &stream, const std::string &sig)
{
  const size_t start = stream.tellg();
    
  while(!stream.eof())
  {	
	auto it = sig.begin();
	for( size_t s=0 ; it != sig.end() ; it++, s++ )
	{
	  char c = stream.get();
	  
	  if( sig[s] != c )
	    break;
	}
	
	if( it == sig.end() )
	  break;
  }
  
  size_t pos;
  
  if(stream.eof())
    pos = std::string::npos;
  else
    pos = stream.tellg();
  
  stream.seekg(start);
  
  return pos;
}


bool CMapLoaderGalaxy::gotoNextSignature(std::ifstream &MapFile)
{
  // try the original "!ID!" Sig...
	size_t pos = findInStream(MapFile, "!ID!");
	MapFile.seekg( pos, std::ios::beg );
	
	if(pos != std::string::npos)
	  return true;

	gLogging.textOut("Warning! Your are opening a map which is not correctly signed. Some Mods, using different Editors, have that issue!!");
    gLogging.textOut("If you are playing a mod it might okay though. If it's an original game, it is tainted and you should get a better copy. Continuing...");
	
	return false;	
}

// never allow more than 100 MB of uncompressed data. Anything larger is assumed too large
const size_t fileSizeLimit = 100 * 1024 * 1024;

bool CMapLoaderGalaxy::unpackPlaneData( std::ifstream &mapFile,
                                        std::shared_ptr<CMap> &map,
                                        const size_t planeNumber,
                                        longword offset,
                                        longword length,
                                        word magic_word)
{
    size_t initial_pos = mapFile.tellg();

    std::vector<word> plane;

    mapFile.seekg(offset);

	std::vector<gs_byte> Carmack_Plane;	

	for(size_t i=0 ; i<length ; i++)
    {
        const gs_byte value = mapFile.get();
        Carmack_Plane.push_back( value );
    }

	size_t decarmacksize = (Carmack_Plane.at(1)<<8)+Carmack_Plane.at(0);

	
    if(decarmacksize > fileSizeLimit)
    {
        gLogging.textOut( "\nERROR: Plane is too large at " + itoa(decarmacksize) + ".<br>");
        return false;
    }

      
	// Now use the Carmack Decompression
	CCarmack Carmack;
    std::vector<gs_byte> RLE_Plane;

    Carmack.expand(RLE_Plane, Carmack_Plane, decarmacksize);
	
    if( decarmacksize >= RLE_Plane.size() )
    {                  
    	// Now use the RLE Decompression
    	CRLE RLE;
        const size_t derlesize = (RLE_Plane[0]<<8) + RLE_Plane[1];

        if(derlesize >= 0xffff)
        {
            gLogging.textOut( "\nERROR: Map is too tall.");
            return false;
        }


        RLE.expand(plane, RLE_Plane, magic_word);

        word *mapPtr = (planeNumber == 2) ?
                          map->getInfoData() : map->getData(planeNumber);


        for(size_t y=0; y<map->m_height ; ++y)
    	{
            const int stride = y*map->m_width;

            for(size_t x=0; x<map->m_width ; ++x)
    		{
                const int offset = stride+x;
                const word tile = plane.at(offset);

                *mapPtr = tile;
                mapPtr++;
    		}
    	}

        if( derlesize/2 != plane.size() )
        {
            gLogging.textOut( "\nERROR Plane Uncompress RLE Size Failed: Actual "+ itoa(2*plane.size()) +" bytes Expected " + itoa(derlesize) + " bytes<br>");
            return false;
        }
    }
    else
    {
    	gLogging.textOut( "\nERROR Plane Uncompress Carmack Size Failed: Actual " + itoa(RLE_Plane.size()) + " bytes Expected " + itoa(decarmacksize) + " bytes<br>");
        return false;
    }

    mapFile.seekg(initial_pos);

    return true;
}


bool CMapLoaderGalaxy::loadMap(std::shared_ptr<CMap> &map, Uint8 level)
{
    bool ok = true;

    // Get the MAPHEAD Location from within the Exe File or an external file
    std::vector<char> mapHeadContainer;
    const std::string &path = gKeenFiles.gameDir;

    // Set Map position and some flags for the freshly loaded level    
    map->setLevel(level);
    map->isSecret = false;
    map->mNumFuses = 0;

    // In case no external file was read, let's use data from the embedded data
    gs_byte *Maphead = gKeenFiles.exeFile.getRawData() + getMapheadOffset();

    // In case there is an external file read it into the container and replace the pointer
    const std::string mapHeadFilename = gKeenFiles.mapheadFilename;
    std::ifstream MapHeadFile;

    if( OpenGameFileR(MapHeadFile, getResourceFilename(mapHeadFilename,path,false,false), std::ios::binary) )
    {
        // get length of file:
        MapHeadFile.seekg (0, std::ios::end);
        unsigned int length = MapHeadFile.tellg();
        MapHeadFile.seekg (0, std::ios::beg);
        mapHeadContainer.resize(length);
        MapHeadFile.read(&mapHeadContainer[0],length*sizeof(char));
        Maphead = reinterpret_cast<gs_byte*>(&mapHeadContainer[0]);
    }

    word magic_word;
    longword level_offset;

    // Get the magic number of the level data from MAPHEAD Located in the EXE-File.
    // This is used for the decompression.
    magic_word = READWORD(Maphead);

    // Get location of the level data from MAPHEAD Located in the EXE-File.
    Maphead += level*sizeof(longword);
    level_offset = READLONGWORD(Maphead);

    // Open the Gamemaps file
    std::string gamemapfile = gKeenFiles.gamemapsFilename;

    std::ifstream MapFile;
    // Paso K4-72a: Client: the server has another version of this level and we downloaded it: load that one
    const std::string downloaded = (level > 0) ? NetTest_GetDownloadedLevel(level) : std::string();
    if(!downloaded.empty())
    {
        MapFile.open(downloaded, std::ios::binary);
        const int low  = MapFile.get();      // the first 2 bytes are the key of the compression
        const int high = MapFile.get();
        magic_word = word(low | (high << 8));
        level_offset = 2;                    // the level starts right after them
        if(!MapFile)
        {
            gLogging.textOut("Error while opening the downloaded level");
            return false;
        }
    }
    else if(!OpenGameFileR(MapFile,
                      getResourceFilename(gamemapfile,path,true,false), std::ios::binary))
    {
        gLogging.ftextOut("Error while trying to open the \"%s\" file!", gamemapfile.c_str() );
        return false;
    }

    if(level_offset == 0 && mapHeadContainer.empty())
    {
        MapFile.close();
        gLogging.textOut("This Level doesn't exist in GameMaps");
        return false;
    }

    // Then jump to that location and read the level map data
    MapFile.seekg (level_offset, std::ios::beg);

    int headbegin;

    // Get the level plane header
    if(gotoNextSignature(MapFile))
    {
        /*
     *			  Plane Offsets:  Long[3]   Offset within GAMEMAPS to the start of the plane.  The first offset is for the background plane, the
     *                           second for the foreground plane, and the third for the info plane (see below).
     *			  Plane Lengths:  Word[3]   Length (in bytes) of the compressed plane data.  The first length is for the background plane, the
     *                           second for the foreground plane, and the third for the info plane (see below).
     *			  Width:          Word      Level width (in tiles).
     *			  Height:         Word      Level height (in tiles).  Together with Width, this can be used to calculate the uncompressed
     *										size of plane data, by multiplying Width by Height and multiplying the result by sizeof(Word).
     *			  Name:           Byte[16]  Null-terminated string specifying the name of the level.  This name is used only by TED5, not by Keen.
     *			  Signature:      Byte[4]   Marks the end of the Level Header.  Always "!ID!".
     */
        int jumpback = 3*sizeof(longword) + 3*sizeof(word) +
                       2*sizeof(word) + 16*sizeof(gs_byte) + 4*sizeof(gs_byte);

        headbegin = static_cast<int>(MapFile.tellg()) - jumpback;
    }
    else
    {
        MapFile.clear();
        headbegin =  level_offset;
    }

    MapFile.seekg( headbegin, std::ios_base::beg);

    // Get the header of level data
    longword Plane_Offset[3];
    longword Plane_Length[3];
    word Width, Height;
    char name[17];

    // Get the plane offsets
    Plane_Offset[0] = fgetl(MapFile);
    Plane_Offset[1] = fgetl(MapFile);
    Plane_Offset[2] = fgetl(MapFile);

    // Get the dimensions of the level
    Plane_Length[0] = fgetw(MapFile);
    Plane_Length[1] = fgetw(MapFile);
    Plane_Length[2] = fgetw(MapFile);

    Width = fgetw(MapFile);
    Height = fgetw(MapFile);


    if(Width>1024 || Height>1024)
    {
        gLogging.textOut("Sorry, but I cannot uncompress this map and must give up."
                         "Please report this to the developers and send that version to them in order to fix it.<br>" );
        return false;
    }


    for(int c=0 ; c<16 ; c++)
    {
        name[c] = MapFile.get();
    }
    name[16] = '\0';

    // Get and check the signature
    gLogging.textOut("Loading the Level \"" + static_cast<std::string>(name) + "\" (Level No. "+ itoa(level) + ")<br>" );
    map->setLevelName(name);

    mLevelName = name;

    // Then decompress the level data using rlew and carmack decompression
    gLogging.textOut("Allocating memory for the level planes ...<br>" );

    // Start with the Background
    map->setupEmptyDataPlanes(2, 16, Width, Height);

    // Start with the Background
    gLogging.textOut("Decompressing the Map... plane 0 (Background)<br>" );
    ok &= unpackPlaneData(MapFile, map, 0, Plane_Offset[0], Plane_Length[0], magic_word);

    // Continue with Foreground
    gLogging.textOut("Decompressing the Map... plane 1 (Foreground)<br>" );
    ok &= unpackPlaneData(MapFile, map, 1, Plane_Offset[1], Plane_Length[1], magic_word);

    // And finish up with the info layer
    gLogging.textOut("Decompressing the Map... plane 2 (Infolayer)<br>" );
    ok &= unpackPlaneData(MapFile, map, 2, Plane_Offset[2], Plane_Length[2], magic_word);

    map->gotoPos(0,0);

    map->resetScrollBlocker();
    map->collectBlockersCoordiantes();
    map->setupAnimationTimer();

    // Now that we have all the 3 planes (Background, Foreground, Foes) unpacked...
    // We only will show the first two of them in the screen, because the Foes one
    // is the one which will be used for spawning the foes (Keen, platforms, enemies, etc.)
    gLogging.textOut("Loading the foes ...<br>" );
    spawnFoes(map);

    if(!ok)
    {
        gLogging.textOut("Something went wrong while loading the map!" );
        return false;
    }


    // Set Scrollbuffer
    map->drawAll();
    gLogging << "Map got loaded successfully!" << CLogFile::endl;

    return true;
}


/**
 * @brief	This will setup the enemies on the map. They are pushed in a objects vector,
 * 			so they can interact all the time
 */
void CMapLoaderGalaxy::spawnFoes(std::shared_ptr<CMap> &map)
{
    word *start_data = map->getInfoData();
	word *data_ptr;
    word width = map->m_width;
    word height = map->m_height;

	// If objects are in the buffer clean them up

	if(!m_ObjectPtr.empty())
		m_ObjectPtr.clear();

    const int numPlayers = gBehaviorEngine.numPlayers();

    // Time to add the foe objects
    map->mNumFuses = 0;
    map->mFuseInLevel = false;
	data_ptr = start_data;
    gK4SpawnCount = 0;   // Paso K4-48e1: new map, no marks yet
    int itemTurn = 0;    // Paso K56-1: which NetKeen item comes next

	for(size_t y=0 ; y<height ; y++)
	{
		for(size_t x=0 ; x<width ; x++)
		{
            int foeID = *data_ptr++;

            // Paso K4-76a: in the maps of NetKeen the numbers 1 to 4 are all starting points: look to the middle of the map
            if (gNetKeenPack && map->getLevel() > 0 && foeID >= 1 && foeID <= 4)
                foeID = (x < size_t(width / 2)) ? 1 : 2;

            // Skip unused 0 foe id, as an optimisation.
            if(foeID == 0)
                continue;

            // Paso K4-48e1: remember every "Keen start" mark (1 = right, 2 = left)
            if ((foeID == 0x01 || foeID == 0x02) && gK4SpawnCount < 32)
            {
                gK4SpawnTileX[gK4SpawnCount] = int(x);
                gK4SpawnTileY[gK4SpawnCount] = int(y);
                gK4SpawnDir[gK4SpawnCount] = (foeID == 0x01) ? 1 : -1;
                gK4SpawnCount++;
            }

            // Paso K4-77b: turrets and special platforms of the maps of NetKeen
            if (gNetKeenPack && map->getLevel() > 0)
            {
                std::shared_ptr<CGalaxySpriteObject> special(K4_NetKeenObject(map, foeID, x<<CSF, y<<CSF));
                if (special)
                {
                    m_ObjectPtr.push_back(special);
                    continue;
                }
            }

            // Paso K56-1: Keen 5 and Keen 6 in Deathmatch: NetKeen items and MONSTERS OFF
            const int galaxyEp = gKeenFiles.exeFile.getEpisode();
            if (DEATHMATCH && (galaxyEp == 5 || galaxyEp == 6) && map->getLevel() > 0)
            {
                const int picture = K56_ItemOfMark(galaxyEp, foeID, itemTurn);
                if (picture > 0)
                {
                    std::shared_ptr<CGalaxySpriteObject> item(
                        new CSpriteItem(map, foeID, x<<CSF, y<<CSF, gNetKeenSpriteBase + picture, 0));
                    m_ObjectPtr.push_back(item);
                }
                if (picture != 0)
                    continue;

                if (!gMonsters && (galaxyEp == 5 ? K5_IsMonster(foeID) : K6_IsMonster(foeID)))
                {
                    // A Blooglet that carries a gem: leave the gem in its place, a door needs it
                    if (galaxyEp == 6 && foeID >= 0x0B && foeID <= 0x0E)
                    {
                        std::shared_ptr<CGalaxySpriteObject> gem( addFoe(map, foeID + 0x2E, x<<CSF, y<<CSF) );
                        if (gem)
                            m_ObjectPtr.push_back(gem);
                    }
                    continue;
                }
            }

            // Paso K4-51a: Deathmatch with MONSTERS OFF: leave the creatures out of the level
            if (DEATHMATCH && !gMonsters && gKeenFiles.exeFile.getEpisode() == 4 && K4_IsMonster(foeID))
                continue;

            // Paso K4-79a: Deathmatch: numbers 210 to 214, also in the maps of NetKeen
            if (DEATHMATCH && gKeenFiles.exeFile.getEpisode() == 4 && map->getLevel() > 0)
            {
                const int picture = K4_ItemOfNewMark(foeID);
                if (picture > 0)
                {
                    std::shared_ptr<CGalaxySpriteObject> item(
                        new CSpriteItem(map, foeID, x<<CSF, y<<CSF, gNetKeenSpriteBase + picture, 0));
                    m_ObjectPtr.push_back(item);
                    continue;
                }
            }

            // Paso K4-61a: Deathmatch: the council member (number 4) is the triple laser
            if (DEATHMATCH && gKeenFiles.exeFile.getEpisode() == 4 && foeID == 4)
            {
                std::shared_ptr<CGalaxySpriteObject> item(
                    new CSpriteItem(map, foeID, x<<CSF, y<<CSF, gNetKeenSpriteBase + NK_SPR_TRIPLE, 0));
                m_ObjectPtr.push_back(item);
                continue;
            }

            // Paso K4-62a: Deathmatch: the emergency gun (number 34) is the rapid laser
            if (DEATHMATCH && gKeenFiles.exeFile.getEpisode() == 4 && foeID == 34)
            {
                std::shared_ptr<CGalaxySpriteObject> item(
                    new CSpriteItem(map, foeID, x<<CSF, y<<CSF, gNetKeenSpriteBase + NK_SPR_RAPID, 0));
                m_ObjectPtr.push_back(item);
                continue;
            }

            // Paso K4-63a: Deathmatch: Princess Lindsey (number 6) is the shield
            if (DEATHMATCH && gKeenFiles.exeFile.getEpisode() == 4 && foeID == 6)
            {
                std::shared_ptr<CGalaxySpriteObject> item(
                    new CSpriteItem(map, foeID, x<<CSF, y<<CSF, gNetKeenSpriteBase + NK_SPR_SHIELD, 0));
                m_ObjectPtr.push_back(item);
                continue;
            }

            // Paso K4-64a: Deathmatch: the wetsuit (number 35) is the double damage
            if (DEATHMATCH && gKeenFiles.exeFile.getEpisode() == 4 && foeID == 35)
            {
                std::shared_ptr<CGalaxySpriteObject> item(
                    new CSpriteItem(map, foeID, x<<CSF, y<<CSF, gNetKeenSpriteBase + NK_SPR_DOUBLE, 0));
                m_ObjectPtr.push_back(item);
                continue;
            }

            // Paso K4-60b: Deathmatch: number 70 (the bomb of the NetKeen maps) and the extra life are bombs
            if (DEATHMATCH && gKeenFiles.exeFile.getEpisode() == 4 && (foeID == 70 || foeID == 67))
            {
                std::shared_ptr<CGalaxySpriteObject> bomb(
                    new CSpriteItem(map, foeID, x<<CSF, y<<CSF, gNetKeenSpriteBase + NK_SPR_ICON1, 0));
                m_ObjectPtr.push_back(bomb);
                continue;
            }

            if(x==39 && y==21)
            
            {
                printf("Test");
            }

            // Check if it is the player, because in multiplayer we spawn multiple keens
            if(isKeenPlayer(foeID)) // World Map only
            {
                for(int i = 0 ; i < numPlayers ; i++)
                {
                    std::shared_ptr<CGalaxySpriteObject> pNewfoe( addFoe(map, foeID, x<<CSF, y<<CSF) );

                    if(pNewfoe)
                        m_ObjectPtr.push_back(pNewfoe);
                }
            }
            else
            {
                std::shared_ptr<CGalaxySpriteObject> pNewfoe( addFoe(map, foeID, x<<CSF, y<<CSF) );

                if(pNewfoe)
                {
                    m_ObjectPtr.push_back(pNewfoe);
                }
            }
		}
	}

    // Extra Lua spawns
    GsLua lua;
    auto ok = lua.loadFile(
                        JoinPaths(gKeenFiles.gameDir, "extraSpawn.lua"));

    if(ok)
    {
        int forLevel = -1;

        ok = lua.runFunctionRetOneInt("spawnForLevel", forLevel);
        if(ok && forLevel == map->getLevel())
        {
            int numFoes = 0;

            ok = lua.runFunctionRetOneInt("howMany", numFoes);


            for(int i=1 ; i<=numFoes ; i++)
            {
                int foeIdx = -1;
                std::array<int,2> coordArray;

                lua.runFunctionRetOneInt("who", i, foeIdx);
                lua.runFunctionRetOneInt("where_x", i, coordArray[0]);
                lua.runFunctionRetOneInt("where_y", i, coordArray[1]);

                std::shared_ptr<CGalaxySpriteObject> pNewfoe(
                            addFoe(map, foeIdx,
                                   coordArray[0]<<CSF, coordArray[1]<<CSF) );

                if(pNewfoe)
                {
                    m_ObjectPtr.push_back(pNewfoe);
                }
            }
        }
    }

    gLogging.textOut("K4 spawn marks found: " + itoa(gK4SpawnCount) + "<br>");   // Paso K4-48e1
}

}
