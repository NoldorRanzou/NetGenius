#include "CGrabbiter.h"
#include "../../common/ai/CPlayerBase.h"
#include "../../common/dialog/CMessageBoxGalaxy.h"

#include <engine/core/CBehaviorEngine.h>

// Paso K6-1: CO-OP online: these live in NetTest.cpp
int NetTest_GetServerLevel();
int NetTest_GetServerStartResult();
int NetTest_GetMySlot();
int NetTest_GetPlayerPing(int slot);
bool NetTest_IsDedicated();
void NetTest_SendGemPlaced(int tx, int ty);   // "I used the thing at this place"

namespace galaxy
{
    

enum GRABBITERACTIONS
{
    A_GRABBITER_HUNGRY = 0,    
    A_GRABBITER_NAPPING = 2
};


CGrabbiter::CGrabbiter(std::shared_ptr<CMap> pMap, const Uint16 foeID, const Uint32 x, const Uint32 y) :
CStunnable(pMap, foeID, x, y)
{
	mActionMap[A_GRABBITER_HUNGRY] = (GASOFctr) &CGrabbiter::processHungry;
	mActionMap[A_GRABBITER_NAPPING] = (GASOFctr) &CGrabbiter::processNapping;
	
	setupGalaxyObjectOnMap(0x1A90, A_GRABBITER_HUNGRY);
	honorPriority = false;
}


void
CGrabbiter::
deserialize(CSaveGameController &savedGame)
{
    savedGame.decodeData(m_Pos.x);
    savedGame.decodeData(m_Pos.y);
}

void
CGrabbiter::
serialize(CSaveGameController &savedGame)
{
    savedGame.encodeData(m_Pos.x);
    savedGame.encodeData(m_Pos.y);
}


void
CGrabbiter::serialize(GsKit::ptree &node)
{
    auto &posNode = node.put("pos", "");
    posNode.put("<xmlattr>.x", m_Pos.x);
    posNode.put("<xmlattr>.y", m_Pos.y);
}
void
CGrabbiter::deserialize(GsKit::ptree &node)
{
    auto &posNode = node.put("pos", "");
    m_Pos.x = posNode.get<Uint32>("<xmlattr>.x", m_Pos.x);
    m_Pos.y = posNode.get<Uint32>("<xmlattr>.y", m_Pos.y);
}



void CGrabbiter::processHungry()
{

}


void CGrabbiter::processNapping()
{

}


void CGrabbiter::getTouchedBy(CSpriteObject& theObject)
{
    if(getActionNumber(A_GRABBITER_NAPPING))
    {
        return;
    }
    
    
    if( CPlayerBase *player = dynamic_cast<CPlayerBase*>(&theObject) )
    {
        // Paso K6-1: online, he only talks to the player of this PC (each PC stops its own Keen)
        const int idx = player->getPlayerIdx();
        if (NetTest_GetServerLevel() >= 0 ? idx != NetTest_GetMySlot()
                                          : (NetTest_GetServerStartResult() == 1 && (idx != 0 || NetTest_IsDedicated()) &&
                                             NetTest_GetPlayerPing(idx) >= 0))
            return;

        const int diffX = getXMidPos()-player->getXMidPos();
        player->moveXDir(-diffX/4);

        const int sprVar = player->getSpriteVariantIdx();

        if(player->m_Inventory.Item.m_special.sandwich > 0)
        {
            player->m_Inventory.Item.m_special.sandwich--;
            NetTest_SendGemPlaced(getXMidPos()>>CSF, getYMidPos()>>CSF);   // Paso K6-1: the server's one sleeps too

            // Show grabbiter message
            showMsg(sprVar, gBehaviorEngine.getString("KEEN_GRABBITER_SLEEPY") );

            setAction(A_GRABBITER_NAPPING);
            playSound(GameSound::GRABBITER_SLEEP);
        }
        else
        {
            // Sound play
            playSound(GameSound::GRABBITER_HUNGRY, SoundPlayMode::PLAY_PAUSEALL);

            // Show grabbiter message
            showMsg(sprVar, gBehaviorEngine.getString("KEEN_GRABBITER_HUNGRY") );
        }
    }
}


void CGrabbiter::process()
{
	performCollisions();
	
	if(!processActionRoutine())
	    exists = false;
	
	(this->*mp_processState)();    
}

}
