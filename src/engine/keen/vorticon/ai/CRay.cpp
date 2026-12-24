#include <base/audio/Audio.h>

// Raygun blast, shot by keen, and by the tank robots in ep1&2.
#include "CRay.h"
#include "engine/core/spritedefines.h"
#include "engine/core/CBehaviorEngine.h"

#include <graphics/GsGraphics.h>
#include <base/GsLogging.h>
#include <string>

// Deathmatch: kills scored by each player
int gFrags[8] = {0};
bool gKilledByPlayer[8] = {false};  // Paso 127: was the last death a kill by another player?
extern bool DEATHMATCH;  // Paso 139: lives in CPlayGameLevel.cpp
extern bool gTeams;               // Paso 303: lives in CPlayGameLevel.cpp
int NetTest_GetPlayerTeam(int slot);  // Paso 303: lives in NetTest.cpp
void NetTest_SetKiller(int victim, int killer);   // Paso K4-56b: lives in NetTest.cpp
std::vector<BombBlast> gBombBlasts;  // Step F4-7: explosions of this frame

bool DM_NewItems();   // Paso K23-4: lives in CPlayerItems.cpp (true = Keen 2 or 3)

#define Sprite gGraphics.Sprite

CRay::CRay(std::shared_ptr<CMap> p_map, Uint32 x, Uint32 y,
           direction_t hdir, direction_t vdir, const int spriteVar,
           object_t byType, size_t byID,
           size_t speed) :
CVorticonSpriteObject(p_map, x, y, OBJ_RAY, spriteVar),
m_HorDir(hdir),
m_VertDir(vdir),
m_speed(speed)
{
	m_type = OBJ_RAY;
	owner.obj_type = byType;
	owner.ID = byID;

	size_t Episode = gBehaviorEngine.getEpisode();
	if(Episode == 1) mSpriteIdx = OBJ_RAY_DEFSPRITE_EP1;
	else if(Episode == 2) mSpriteIdx = OBJ_RAY_DEFSPRITE_EP2;
	else if(Episode == 3) mSpriteIdx = OBJ_RAY_DEFSPRITE_EP3;

    GsSprite &rSprite = gGraphics.getSprite(mSprVar,mSpriteIdx);
	m_BBox.x1 = rSprite.m_bboxX1;		m_BBox.x2 = rSprite.m_bboxX2;
	m_BBox.y1 = rSprite.m_bboxY1;		m_BBox.y2 = rSprite.m_bboxY2;

	state = RAY_STATE_FLY;
	inhibitfall = true;

	std::vector<CTileProperties> &TileProperty = gBehaviorEngine.getTileProperties();

	blockedl = TileProperty[mpMap->at((m_Pos.x + m_BBox.x1)>>CSF, (m_Pos.y + (m_BBox.y1+m_BBox.y2)/2)>>CSF)].bright;
	blockedr = TileProperty[mpMap->at((m_Pos.x + m_BBox.x2)>>CSF, (m_Pos.y + (m_BBox.y1+m_BBox.y2)/2)>>CSF)].bleft;

	if( blockedd || blockedr )
		getShotByRay(owner.obj_type);
}

void CRay::setOwner(object_t type, unsigned int index)
{
	owner.obj_type = type;
	owner.ID = index;
}

void CRay::setSpeed(size_t speed)
{	m_speed = speed; }

void CRay::process()
{
	switch(state)
	{
		case RAY_STATE_FLY:
			moveinAir();
			break;
		case RAY_STATE_SETZAPZOT:
			setZapped();
			// ... and fall through
			break;
		case RAY_STATE_ZAPZOT:
			gotZapped();
			break;
	}
}

void CRay::setZapped()
{
	// Step F4-7: a bomb explodes here: remember it, the level hurts the Keens around it
	if (mIsBomb)
		gBombBlasts.push_back({ getXMidPos(), getYDownPos(), (int)owner.ID, mDamage });
	state = RAY_STATE_ZAPZOT;
	zapzottimer = RAY_ZAPZOT_TIME;

	size_t Episode = gBehaviorEngine.getEpisode();
	if (Episode==1)
	{
		if (rnd()&1)
		{ mSpriteIdx = RAY_FRAME_ZAP_EP1; }
		else
		{ mSpriteIdx = RAY_FRAME_ZOT_EP1; }
	}
	else if (Episode==2)
	{
		if (rnd()&1)
		{ mSpriteIdx = RAY_FRAME_ZAP_EP2; }
		else
		{ mSpriteIdx = RAY_FRAME_ZOT_EP2; }
	}
	else
	{
		if (rnd()&1)
		{ mSpriteIdx = RAY_FRAME_ZAP_EP3; }
		else
		{ mSpriteIdx = RAY_FRAME_ZOT_EP3; }
	}

	if (m_HorDir==LEFT || m_HorDir==RIGHT)
		moveUp(2);
	else
		moveLeft(4);

	// Step G8: a bomb shows its own big explosion (sprite 116, 32x32), centered on the blast
	if (mIsBomb && gBehaviorEngine.getEpisode() == 1)
	{
		mSpriteIdx = 116;
		moveToForce(GsVec2D<int>(getXMidPos() - (16<<STC), getYDownPos() - (24<<STC)));
		zapzottimer = RAY_ZAPZOT_TIME * 2;  // Stays on screen twice as long as a laser zap
	}
	// Paso K23-4: Keen 2 and 3: the same, with the NetKeen explosion (24x23)
	if (mIsBomb && DM_NewItems())
	{
		mSpriteIdx = DM_SPR_BLAST;
		moveToForce(GsVec2D<int>(getXMidPos() - (12<<STC), getYDownPos() - (17<<STC)));
		zapzottimer = RAY_ZAPZOT_TIME * 2;
	}
}

void CRay::gotZapped()
{
	if (zapzottimer == 0) exists=false;
	else zapzottimer--;
}

void CRay::moveinAir()
{
	// Step F4-4: bomb: flies in an arc (gravity) and explodes when it touches the floor
	if (mIsBomb)
	{
	    // Step G6: the bomb uses its own sprite (slot 115, replaced in keen1_dm3)
		if (gBehaviorEngine.getEpisode() == 1) mSpriteIdx = 115;
		if (DM_NewItems()) mSpriteIdx = DM_SPR_BOMB;   // Paso K23-4: Keen 2 and 3
		mVelY += 4;                      // Gravity
		if (mVelY > 128) mVelY = 128;    // Max fall speed
		if (mVelY < 0)
		{
			if (blockedu) mVelY = 0;     // Hit a ceiling: start falling
			else moveUp(-mVelY);
		}
		else if (blockedd)
		{
			state = RAY_STATE_SETZAPZOT;  // Touched the floor: boom
			canbezapped = false;
			if (onscreen) playSound(GameSound::SHOT_HIT);
		}
		else
			moveDown(mVelY);
	}
	// Step T2: triple laser: side shots drift a little up or down while they fly
	if (mDriftY < 0)
	{
		if (blockedu) { state = RAY_STATE_SETZAPZOT; canbezapped = false; }  // Hit a ceiling
		else moveUp(-mDriftY);
	}
	else if (mDriftY > 0)
	{
		if (blockedd) { state = RAY_STATE_SETZAPZOT; canbezapped = false; }  // Hit a floor
		else moveDown(mDriftY);
	}
	if (m_HorDir == RIGHT)
	{
		// don't go through bonklethal tiles, even if they're not solid
		// (for the arms on mortimer's machine)

		if (blockedr)
		{
			state = RAY_STATE_SETZAPZOT;
			canbezapped = false;
			if (onscreen)
                playSound(GameSound::SHOT_HIT);
		}
		moveRight(m_speed);
	}
	else if (m_HorDir == LEFT)
	{
		/*if (TileProperties.at(mp_Map->at((getXPosition()-1)>>CSF, (getYPosition()+1)>>CSF)).behaviour == 1)
			hitlethal = true;
		else if (TileProperties.at(mp_Map->at((getXPosition()-1)>>CSF, ((getYPosition()>>(CSF-4))+(raysprite.getHeight()-1))>>(CSF-4))).behaviour == 1)
			hitlethal = true;
		else
			hitlethal = false;*/

		if (blockedl)
		{
			state = RAY_STATE_SETZAPZOT;
			canbezapped = false;
			if (onscreen)
                playSound(GameSound::SHOT_HIT);
		}
		moveLeft(m_speed);
	}
	else if (m_VertDir == DOWN)
	{
		if (blockedd || blockedu)
		{
			state = RAY_STATE_SETZAPZOT;
			canbezapped = false;
			if (onscreen)
                playSound(GameSound::SHOT_HIT);
		}
		moveDown(m_speed);
	}
}

void CRay::getTouchedBy(CSpriteObject &neutralObject)
{
    CVorticonSpriteObject &theObject =
            dynamic_cast<CVorticonSpriteObject&>(neutralObject);

	if( !theObject.mIsDead && !theObject.dying )
	{
		if(theObject.canbezapped && state ==  RAY_STATE_FLY )
		{
			// Check, if it's not form the same object
			if(theObject.m_type != owner.obj_type)
			{
				state = RAY_STATE_SETZAPZOT;
				canbezapped = false;
				theObject.getShotByRay(owner.obj_type);
			}
            else
            {
               // Paso 307: compare player numbers, not colors (teammates may share a color)
               CPlayer* target = dynamic_cast<CPlayer*>(&theObject);
               if(target != nullptr && (size_t)target->m_index != owner.ID)
               {
                   if (!DEATHMATCH && !gBehaviorEngine.mOptions[GameOption::ALLOWPKING].value)
                   {
                       return;
                   }
                   // Remember if the victim was alive before the shot
                   CPlayer* victim = dynamic_cast<CPlayer*>(&theObject);
				    // Paso 303: team Deathmatch: shots go through teammates (no friendly fire)
                   if (gTeams && victim != nullptr && victim->m_index < 8 &&
                       NetTest_GetPlayerTeam((int)owner.ID) == NetTest_GetPlayerTeam((int)victim->m_index))  // Paso 307
                       return;
					// Step F4-7: a bomb does not hurt on touch: it explodes and the blast does the damage
                   if (mIsBomb)
                   {
                       state = RAY_STATE_SETZAPZOT;
                       canbezapped = false;
                       return;
                   }
                   const bool wasAlive = (victim != nullptr && victim->pdie == 0);

                   state = RAY_STATE_SETZAPZOT;
                   canbezapped = false;
                    // Step F1-3: Deathmatch: a shot takes 40 health; only the hit that empties it kills
                   bool lethal = true;
                   if (DEATHMATCH && victim != nullptr && !victim->ankhtime && !victim->ankhmode)
                   {
                        victim->inventory.health -= mDamage;  // Step T2: each shot has its own damage
                       lethal = (victim->inventory.health <= 0);
                   }
                   if (lethal)
                       theObject.getShotByRay(owner.obj_type);

                   // Deathmatch: count the kill only if the shot really killed it
                   const int shooter = (int)owner.ID;  // Paso 307: the player number that fired
                   if (wasAlive && victim->pdie != 0 && shooter >= 0 && shooter < 8)
                   {
                       gFrags[shooter]++;
                       if (victim->m_index < 8)
                       {
                           gKilledByPlayer[victim->m_index] = true;  // Paso 127: not a suicide
                           NetTest_SetKiller((int)victim->m_index, shooter);   // Paso K4-56b: for the obituary
                       }
                       gLogging.textOut(FONTCOLORS::GREEN,
                           "[DM] Player " + std::to_string(shooter + 1) +
                           " kills: " + std::to_string(gFrags[shooter]) + "\n");
                   }
               }
            }
		}
	}

}

void CRay::getShotByRay(object_t &obj_type)
{
	state = RAY_STATE_SETZAPZOT;
	canbezapped = false;
}


bool CRay::isFlying()
{ return (state==RAY_STATE_FLY); }
