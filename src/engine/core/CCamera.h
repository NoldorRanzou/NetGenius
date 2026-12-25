/*
 * CCamera.h
 *
 *  Created on: 09.03.2010
 *      Author: pizza2004 and gerstrong
 *
 *  This camera class is used for the scrolling during the "gameplay".
 *  The old values of that used that class are now a structure part of CVideoDriver
 *  This class will be another object that will following the player
 *  It has the feature to attach to any object in the game scenario and follow it.
 *  It also can detached and moved manually. That might be used for
 *  the active Level viewer feature.
 */

#include "engine/core/CSpriteObject.h"

#include <array>

#ifndef CCAMERA_H_
#define CCAMERA_H_

class CCamera : public CSpriteObject
{
public:
    CCamera(std::shared_ptr<CMap> pMap, Uint32 x, Uint32 y, CSpriteObject *p_attacher);

    /**
     * @brief cycleCamlead passes the camera lead only enables the cam which has the lead
     */
    void cycleCamlead();

    /**
     * \brief Whenever the object where the camera has to follow up is created it needs to be attached
     *        in order to follow it.
     * \return p_attacher Object Pointer like the player to which the camera will follow.
     */
    void attachObject(CSpriteObject *p_attacher);

    /**
     * \brief This will put the camera to the given coordinate
     * Normally the camera moves the player and it's not necessary to move it here normally
     * but in some cases, when the player is teleported (or going a door) and appears at another place
     * the camera might not be able to follow him (reason can be scroll-blocking). This
     * function can resolve such issues
     * \param newpos New Position for the camera as math vector
     */
    void setPosition(const GsVec2D<int>& newpos);

    /**
     * \brief
     * This is main cycle which will be called every Logic loop
     * Here it moves automatically, performs the smooth scrolling
     * and gets the controls to move when it's not attached to an object
     *
     * \param force If on the map are scrollblockers, they will be ignored when this is enabled
     */
    void process();


    /**
     * \brief
     * This function tells if the attached object is out of the camera view
     *
     * \return true if the Attached object is outside the camera, else false
     */

    /**
     * in case the map is loaded or the player warped to another point,
     * this function will adjust the camera to the proper edges in the level
     */
    void reAdjust();

    /**
     * @brief shakeVertView This will make the camera shake a bit.
     * @param time      time in milliseconds for how long the camera shakes
     * @param vAmount   amount of vertical placement which provides that effect
     */
    void shakeVertView( const unsigned int time, const unsigned int vAmount );

    bool outOfSight();

    void forbidLead(const int id);

    void allowLead(const int id);

    static int getLead()
    {
        return mCamlead;
    }

    // Network: makes the camera follow player "id"
    static void setLead(const int id)
    {
        if (mCamlead != id)
        {
            mCamlead = id;
            mCamLeadChange = true;  // Jump to the new player
        }
    }

    static void resetCamLead()
    {
        mCamlead = 0;
        mCamLeadChange = false;
    }

    const bool mAttached = true; //  Set to false, if you just want to scroll freely the map
    bool mFreeze = false;
    bool mMoving = true;


    /**
     *	Just relative structure to the camera position. This is used when the player tries to look up or down
     */
    struct
    {
        int x = 0;
        int y = 0;
    } mRelcam;

    // Paso CAM4: Keen 4-6: Keen has something under his feet: the view slides to his height by itself
    bool mSettle = false;
    // Paso CAM5: Keen 4-6: he is in the air: the view waits until he gets near the top or the bottom of the screen
    bool mInAir = false;

private:

    // Paso CAM4: slides the view up or down a bit, until the feet of Keen are at their normal height on the screen
    void settleHeight(const int maxscrolly);

    // Paso CAM5: Keen in the air: the view only moves if he would leave the screen
    void followInAir(const int maxscrolly);

    // Paso CAM5: moves the view this many pixels (more than 0 = down). Stops at the edges of the map
    void scrollHeight(const int amount, const int maxscrolly);

    int mSettleRest = 0;       // Paso CAM5: part of a pixel that is still to be moved (in 1/16)
    int mLastFeet = 0;         // Paso CAM5: height of his feet in the last frame...
    bool mWasSettling = false; // ...if the view was settling then

    CSpriteObject *mp_AttachedObject = nullptr;

    static int mCamlead;
    static bool mCamLeadChange;
    static std::array<bool, 8> mDontUseThisLead;
};

#endif /* CCAMERA_H_ */
