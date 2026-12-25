#ifndef KEENENGINE_H
#define KEENENGINE_H

#include "engine/core/GameEngine.h"
#include "engine/core/CBehaviorEngine.h"

class KeenEngine : public GameEngine
{
public:

    KeenEngine(const bool openedGamePlay,
               const int ep,
               const std::string &dataPath) :
        GameEngine(openedGamePlay, dataPath),
        mEp(ep),
        mLockedMenu(true) { mNumOpen++; }

    virtual ~KeenEngine();

    void switchToGamePlayMode(const int startLevel = -1);

    virtual void openMainMenu() = 0;

    virtual bool start() override;

    virtual void pumpEvent(const std::shared_ptr<CEvent> &evPtr) override;

    virtual void ponder(const float deltaT) override;

    virtual bool loadResources( const Uint8 flags ) = 0;

    // Paso FPS2: is a Keen open right now? (false = we are in the launcher)
    static bool isOpen() { return mNumOpen > 0; }

protected:

    // Paso RES1: online everybody sees the same piece of the map (320x200, like the original),
    // no matter what GameRes says. Returns the size to use now
    static GsRect<Uint16> fairResolution(const GsRect<Uint16> &wanted);

    // Paso RES1: called every frame. Going online: 320x200. Back offline: the GameRes of the player again
    void watchResolution();

    // Paso RES1: the picture has another size now: draw again what does not draw itself
    virtual void onResolutionChanged() {}

    enum load_states
    {
     LOADGFX=0x01,
     LOADSTR=0x02,
     LOADSND=0x04,
     LOADALL=0xFF
    };

    const int mEp;
    bool mLockedMenu;

private:

    GsRect<Uint16> mOwnRes{0, 0, 0, 0};   // Paso RES1: the size to go back to (0 = nothing to restore)

    static inline int mNumOpen = 0;   // Paso FPS2
};

// Paso FPS2: pictures per second of the original in DOS (measured in DOSBox): Keen 1-3 = 70/3, Keen 4-6 and NetKeen = 70/2
inline float ClassicFPS(const int episode)
{
    if(episode >= 1 && episode <= 3)
        return 70.0f / 3.0f;
    if(episode >= 4 && episode <= 6)
        return 35.0f;
    return 0.0f;
}

// Event pushed when all the resources have been loaded
struct FinishedLoadingResources : CEvent {};

// Invoked when New Game -> Players selected -> Difficulty selected
struct StartNewGameEvent : CEvent
{
     StartNewGameEvent(const Difficulty difficulty,
                      const int startLevel = -1,
                      const bool deathmatch = false) :
        mDifficulty(difficulty),
        mStartLevel(startLevel),
        mDeathmatch(deathmatch) {}

    const Difficulty mDifficulty = EASY;
    const int mStartLevel = -1;
    const bool mDeathmatch = false; // true = Deathmatch, false = Coop
};


// Invoked when New Game -> 1 Player-> Sprite Number
struct SelectPlayerSpriteVarEvent : CEvent
{
    SelectPlayerSpriteVarEvent(const int special) :
        mSpecialIdx(special) {}

    int mSpecialIdx = 0;
};



#endif /* KEENENGINE_H */
