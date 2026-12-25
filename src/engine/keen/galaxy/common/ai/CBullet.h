/*
 * CBullet.h
 *
 *  Created on: 01.12.2010
 *      Author: gerstrong
 *
 *  This handles the bullets that go over the place, whenever keen shoots one.
 */

#ifndef CBULLET_H_
#define CBULLET_H_

#include "../../common/CGalaxySpriteObject.h"

namespace galaxy
{

#define A_KEENSHOT_MOVING	0
#define A_KEENSHOT_IMPACT	4

/*ACTION keenshot_actions[] = {
   //Shot moving routine
	// AZ.1738
	{	174,	174,	1,	0,
		0,	6,	64,	64,
		I:0D6A,		NULL,		I:0E32,
		&keenshot_actions[A_KEENSHOT_MOVING+1]
	},
	// AZ.1756
	{	175,	175,	1,	0,
		0,	6,	64,	64,
		I:0D6A,		NULL,		I:0E32,
		&keenshot_actions[A_KEENSHOT_MOVING+2]
	},
	// AZ.1774
	{	176,	176,	1,	0,
		0,	6,	64,	64,
		I:0D6A,		NULL,		I:0E32,
		&keenshot_actions[A_KEENSHOT_MOVING+3]
	},
	// AZ.1792
	{	177,	177,	1,	0,
		0,	6,	64,	64,
		I:0D6A, 	NULL,		I:0E32,
		&keenshot_actions[A_KEENSHOT_MOVING]
	},

  // Shot impact routine
	// AZ.17B0
	{	178,	178,	0,	0,
		0,	12,	0,	0,
		NULL,		NULL,		G:176E,
		&keenshot_actions[A_KEENSHOT_IMPACT+1]
	},
	// AZ.17CE
	{	179,	179,	0,	0,
		0,	12,	0,	0,
		NULL,		NULL,		G:176E,
		NULL
	}
};
*/

// Paso HOLE1: something that can fly up or down through the holes of the poles (bombs and shots)
class CPoleHoleFlyer : public CGalaxySpriteObject {
public:
    using CGalaxySpriteObject::CGalaxySpriteObject;

    // Paso K4-66a2: the hole of a pole is not floor nor ceiling
    int checkSolidU(int x1, int x2, int y1, const bool push_mode = false) override;
    int checkSolidD(int x1, int x2, int y2, const bool push_mode = false) override;

protected:
    int findPoleHole(const int midX, const int tileY);   // Paso BMB1
    int currentPoleHole();        // Paso BMB1
    int middleOfHole(const int hole);   // our X position when we are in the middle of that hole

    bool mUsesHoles = true;   // false = holes are like the floor around them
};

class CBullet : public CPoleHoleFlyer {
public:
    CBullet(std::shared_ptr<CMap> pMap, const Uint16 foeID, Uint32 x, Uint32 y, const int xDir, const int yDir, const int sprVar,
            const bool silent = false);   // Paso K4-60c4: silent = no shooting sound
	
	void reverse()
	{ mReversed=true; }

    // Paso K4-61a: special lasers: damage of this shot, and how much it drifts to the side while it flies
    void setPower(const int damage, const int drift) { mDamage = damage; mDrift = drift; }
	
	void getTouchedBy(CSpriteObject& theObject);
	
    bool calcVisibility();
	void process();

private:
//	Uint32 m_timer;
	bool mReversed;
    int mDamage = 0;   // Paso K4-61a: set in the constructor
    int mDrift = 0;    // Paso K4-61a
};

// Paso K4-60c3: an explosion of this frame; the level hurts the Keens close to it (CMapPlayGalaxy.cpp)
struct BombHit { int x, y, owner; };
extern std::vector<BombHit> gBombHits;
bool Bomb_HitMonster(CSpriteObject &obj, std::shared_ptr<CMap> map);   // Paso K4-60c4

// Paso K4-60c1: a bomb like the ones of NetKeen: flies in an arc, bounces and explodes
class CBomb : public CPoleHoleFlyer {
public:
    CBomb(std::shared_ptr<CMap> pMap, const int x, const int y,
          const int xDir, const int velX, const int velY, const int thrower);

    bool calcVisibility() override { return true; }   // always awake, also far from our screen
	int getThrower() const { return mThrower; }       // Paso K4-68b
    bool isExploding() const { return mExploding; }   // Paso K4-68b
    void getTouchedBy(CSpriteObject &theObject) override;   // Paso K4-60c3
    void process() override;

private:
    void moveBomb();              // Paso BMB1
    void explode();
    void showBlast(const int picture);   // draws one explosion picture around the centre

    int mVelX = 0, mVelY = 0;   // speed (512 units = 1 tile)
    int mThrower = 0;           // who threw it (0-7)
    int mTime = 0;              // frames since it was thrown, or since it exploded
    bool mExploding = false;
    int mCenterX = 0, mCenterY = 0;   // where it exploded
};

}

#endif /* CBULLET_H_ */
