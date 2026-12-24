#ifndef CCARRIER_H
#define CCARRIER_H

#include "../CVorticonSpriteObject.h"
#include "CPlayer.h"


class CCarrier : public CVorticonSpriteObject
{

public:
    CCarrier(std::shared_ptr<CMap> pMap, Uint32 x, Uint32 y, object_t type);
    
    virtual void getTouchedBy(CSpriteObject& theObject);
    
    virtual void process() = 0;
    
    void draw();
    
    std::vector<CSpriteObject*> fetchCarriedPlayer();
    void moveCarrierLeft(const int amnt);
    void moveCarrierRight(const int amnt);
    void moveCarrierUp(const int amnt);
    void moveCarrierDown(const int amnt);

    // Paso K23-1: client: the server says where this platform is. Our own Keen rides along with it
    void netMoveTo(const int x, const int y);

    // Paso K23-1: nobody stands here any more (it was shot, or it is gone)
    void releaseRiders();
    
private:

    std::vector<CPlayer*> mCarriedPlayerVec;

    // Paso K23-1: client: where we drew it the last time
    bool mHasNetPos = false;
    int mNetX = 0;
    int mNetY = 0;
};

#endif // CCARRIER_H
