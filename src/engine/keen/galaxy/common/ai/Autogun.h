#ifndef AUTOGUN_H
#define AUTOGUN_H

#include "../CGalaxySpriteObject.h"

namespace galaxy
{

class AutoShot : public CGalaxySpriteObject
{
  
public:
  AutoShot(std::shared_ptr<CMap> pMap, const Uint32 foeID, const Uint32 x, const Uint32 y,
    direction_t horDir, direction_t vertDir, int basesprite, const int sprVar,
    const bool laser = false);   // Paso K5-3: true = the purple laser of the maps of NetKeen
  
  void process() override;
  
  void getTouchedBy(CSpriteObject &theObject) override;

  void deserialize(GsKit::ptree &node) override;

  void serialize(GsKit::ptree &node) override;

  bool isLaser() const { return mLaser; }   // Paso K5-4
  
private:
  
  void waiting();  
  void setWaitStatus();
  void flying();
  void laserHit();              // Paso K5-3: the flash when the laser hits something
  
  void (AutoShot::*processState)();
  
  static const int FLY_SPEED = 160;
  static const int WAIT_TIME = 150;

  // Paso K5-3: the same numbers that NetKeen uses
  static const int LASER_SPEED = 128;       // 4 pixels each time
  static const int LASER_WAIT = 121;        // from one shot to the next one
  static const int LASER_ANIM = 8;          // how long each flying picture is shown
  static const int LASER_HIT_ANIM = 10;     // and each picture of the flash
  
  GsVec2D<Uint32> origin;
  int mBaseSprite;
  int mNumAnimSprites;
  int mTimer = 0;
  bool mLaser = false;          // Paso K5-3
  int mSinceShot = 0;           // Paso K5-3: time since the last laser
};

}

#endif // AUTOGUN_H
