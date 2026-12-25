/*
 * GsApp.cpp
 *
 *  Created on: 01.05.2009
 *      Author: gerstrong
 *  This Game-engine stripes down the main function
 *  and provides more dynamic control over the game engine itself
 *
 *  It also manages the load of drivers and main game cycle
 */
#include <string>
#include "GsApp.h"

#include <base/GsTimer.h>
#include <base/GsLogging.h>
#include <base/video/CVideoDriver.h>
#include <base/video/GsEffectController.h>
#include <base/interface/StringUtils.h>
#include <graphics/GsGraphics.h>
#include <widgets/GsMenuController.h>


#include <base/CInput.h>
#include <base/GsArguments.h>

#if __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

#include <thread>
#include <mutex>

// Network update (defined in NetTest.cpp)
void NetTest_Update();

// Paso PNG1: true = the game is only drawing or waiting: the network may answer meanwhile (defined in NetTest.cpp)
void NetTest_SetIdle(bool idle);

// Paso FPS1: pictures per second to draw, like in DOS. 0 = draw as always (defined in KeenEngine.cpp)
float K4_ClassicFPSNow();

// true while the player is writing text in a menu (used by Player Setup)
bool gTypingText = false;

std::string getArgument( int argc, char *argv[], const std::string& text )
{
    std::string argument;
    for( int i=1 ; i<argc ; i++ )
    {
        argument = argv[i];
        if( argument.find(text) == 0 ) // argument was found!
            return argument;
    }
    return "";
}

bool getBooleanArgument( int argc, char *argv[], const std::string& text )
{
    std::string argument;
    for( int i=1 ; i<argc ; i++ )
    {
        argument = argv[i];
        if( argument.find(text) == 0 ) // argument was found!
            return true;
    }
    return false;
}




GsApp::GsApp()
{
    mpSink.reset(new GsAppEventSink(this));
    gEventManager.regSink(std::move(mpSink));
}


void GsApp::setName(const std::string &appName)
{
    mAppName = appName;
}
std::string GsApp::getName()
{
    return mAppName;
}

void GsApp::ignoreLogicCounter()
{
    mIgnoreLogicCounterOnce = true;
}


///////////////////////////////
// Cleanup Game Engine here! //
///////////////////////////////
/**
 * \brief  			This function cleans up all the used engines and the singleton
 * 					classes that were used during the program.
 * 					This can happen at the end of the program
 * 					or when an engine may be changed.
 */

void GsApp::cleanup()
{
    mpSink = nullptr;
    //gInput.shutdown();
}

GsApp::~GsApp()
{
}


//////////////////////////////////
// Initialize Game Engine here! //
//////////////////////////////////

/**
 * \brief  This is the function where CG beings
 *
 * \param	argc	number of arguments
 * \param	argv	pointer to  char arrays where
 * 					where the passed arguments are stored
 * 					in the process
 * \return			If the function could setup
 * 					the game, it will return true, else it
 * 					will be false.
 */
bool GsApp::init(int argc, char *argv[])
{
    // Pass all the arguments
    gArgs.passArgs(argc, argv);

    // Setup the Hardware using the settings we have loaded
    gLogging.textOut(FONTCOLORS::GREEN,"Loading hardware settings...<br>");

    if(!loadDrivers())
    {
        gLogging.textOut(FONTCOLORS::RED,"The program cannot start, because you do not meet the hardware requirements.<br>");
        return false;
    }

    return true;
}

void GsApp::deinit()
{
    unloadDrivers();
}


void GsApp::pumpEvent(const std::shared_ptr<CEvent> &evPtr)
{
    if( const SwitchEngineEvent *swEng = dynamic_cast<const SwitchEngineEvent*>(evPtr.get()) )
    {
        SwitchEngineEvent *swEngVar = const_cast<SwitchEngineEvent*>(swEng);
        mpCurEngine.swap( swEngVar->mpEnginePtr );

        if(!mpCurEngine->start())
        {
            gEventManager.add( new GMQuit() );
        }
    }
    else if( dynamic_cast<const GMQuit*>(evPtr.get()) )
    {
        mpCurEngine.release();
    }
    else if( const InvokeFunctorEvent *iEv =
             dynamic_cast<const InvokeFunctorEvent*>(evPtr.get()) )
    {
        (*iEv)();
    }
    else if( const FunctionToEvent *iEv =
             dynamic_cast<const FunctionToEvent*>(evPtr.get())  )
    {
        iEv->runFunction();
    }
    else // none of the above, let's see if the children have events to be processed
    {
        mpCurEngine->pumpEvent(evPtr);
        gMenuController.pumpEvent(evPtr);
    }
}


void GsAppEventSink::pumpEvent(const std::shared_ptr<CEvent> &evPtr)
{
    mpApp->pumpEvent(evPtr);
}


void GsApp::pollEvents()
{
    if( gInput.getExitEvent() )
    {
      mpCurEngine.release();
      return;
    }
}




/**
 * \brief  			This function will try to load the hardware
 * 					resources, which are the video driver and the sound.
 * 					Input stuff is only loaded, when CG needs it, what mostly
 * 					happens, when it has started.
 *
 * \return			If the function could load
 * 					the drivers, it will return true, else it
 * 					will be false.
 */
// Load the driver needed to start the game
bool GsApp::loadDrivers()
{
    // Init graphics
    if (!gVideoDriver.start())
        return false;

    return true;
}

void GsApp::unloadDrivers()
{
#ifdef USE_VIRTUALPAD
    gInput.mpVirtPad = nullptr;
#endif // USE_VIRTUALPAD
    gVideoDriver.stop();
}


////
// Process Routine
////


// This function is run every time, the Timer says so, through.
void GsApp::ponder(const float deltaT)
{
    gInput.ponder();
    pollEvents();

    // Check the network mailbox every logic cycle
    NetTest_Update();

    // While the player writes text, the menu reads the keyboard FIRST,
    // so the game cannot steal the letters
    const bool menuFirst = gTypingText;

    if(menuFirst)
    {
        gMenuController.ponder(deltaT);
    }

    // Process the game control object if no effects are being processed
    if(mpCurEngine)
    {
        mpCurEngine->ponder(deltaT);
    }

    // Apply graphical effects if any. It does not render, it only prepares for the rendering task.
    gEffectController.run(deltaT);

    if(!menuFirst)
    {
        gMenuController.ponder(deltaT);
    }
}

void GsApp::render()
{
    gVideoDriver.clearSurfaces();

    if(mpCurEngine)
    {
        mpCurEngine->render();
    }

    gMenuController.render();

    gInput.render();

    // Apply graphical effects if any.
    gEffectController.render();

    // Pass all the surfaces to one. Some special surfaces are used and are collected here
    gVideoDriver.collectSurfaces();

    // Now you really render the screen
    // When enabled, it also applies filters
    NetTest_SetIdle(true);    // Paso PNG1: with VSync this waits for the screen
    gVideoDriver.updateDisplay();
    NetTest_SetIdle(false);
}



void GsApp::setEngine(GsEngine *engPtr)
{
    mpCurEngine.reset(engPtr);
}


////////////////////////////
// This is the main cycle //
////////////////////////////


#if __EMSCRIPTEN__
void runMainCycleEmscriptenExtern()
{
    gApp.runMainCycleEmscripten();
}
#endif // __EMSCRIPTEN__

void GsApp::runMainCycleNonThreaded()
{

    float acc = 0.0f;
    float start = 0.0f;
    float elapsed = 0.0f;
    float total_elapsed = 0.0f;
    float curr = 0.0f;
    int counter = 0;
    float notDrawn = 0.0f;   // Paso FPS1: game time (ms) that has no picture yet


    while(1)
    {
        const float logicLatency = gTimer.LogicLatency();

        const  bool vsyncEnabled = false; // Always the same movement speed.

        curr = timerTicks();

        if(gTimer.resetLogicSignal())
            start = curr;

        if(vsyncEnabled)
        {
            start = timerTicks();

            // Logic cycle
            {
                // Poll Inputs
                gInput.pollEvents();

                // Process App Events
                gEventManager.processSinks();

                // Ponder Game Control
                ponder(logicLatency);
            }


            mIgnoreLogicCounterOnce = false;

            // Now we render the whole GameControl Object to the blit surface
            render();

            elapsed = timerTicks() - start;
            total_elapsed += elapsed;

            if( mustShutdown() )
                break;
        }
        else
        {
            const float renderLatency = gTimer.RenderLatency();
            const float classicFPS = K4_ClassicFPSNow();   // Paso FPS1
            const bool classicMotion = (classicFPS > 0.0f);
            bool draw = !classicMotion;

            elapsed = curr - start;

            start = timerTicks();

            acc += elapsed;

            // Logic cycle
            while( acc > logicLatency )
            {
                // Poll Inputs
                gInput.pollEvents();

                // Process App Events
                gEventManager.processSinks();

                // Ponder Game Control
                ponder(logicLatency);

                acc -= logicLatency;
                notDrawn += logicLatency;

                if(mIgnoreLogicCounterOnce)
                {
                    start = timerTicks();
                    draw = true;
                    break;
                }
            }

            mIgnoreLogicCounterOnce = false;

            // Paso FPS1: the original draws fewer pictures (35 per second in Keen 4, 23 in Keen 1).
            // The game and the network still run all the steps: only the picture changes
            if(classicMotion && !draw)
            {
                const float timePerPicture = 1000.0f / classicFPS;

                if(notDrawn + 1.0f >= timePerPicture)   // 1 ms of margin for the rounding
                {
                    draw = true;
                    notDrawn -= timePerPicture;

                    if(notDrawn >= timePerPicture)   // Slow computer: do not try to catch up
                        notDrawn = 0.0f;
                }
            }
            else
            {
                notDrawn = 0.0f;
            }

            // Now we render the whole GameControl Object to the blit surface
            if(draw)
                render();

            elapsed = timerTicks() - start;
            total_elapsed += elapsed;

            if( mustShutdown() )
                break;

            // Paso FPS1: wake up for the next logic step, not for the next picture
            if(classicMotion)
            {
                const float untilNextStep = logicLatency - acc - elapsed;
                if(untilNextStep > 0.0f)
                {
                    const auto waitTime = static_cast<Uint32>(untilNextStep) + 1;
                    NetTest_SetIdle(true);    // Paso PNG1
                    timerDelay( waitTime );
                    NetTest_SetIdle(false);
                    total_elapsed += static_cast<float>(waitTime);
                }

                // Without a new picture, it does not count for the FPS display
                if(!draw)
                    continue;
            }
            else
            {
                // If renderLatency is zero or less, delays won't happens.
                // This means the system renders as much as possible
                // with violating the the LPS
                auto fWaitTime = -elapsed;

                if( renderLatency > 0.0f )
                {
                    fWaitTime = renderLatency+fWaitTime;
                }

                // wait time remaining in current loop
                if( fWaitTime > 0.0f )
                {
                    const auto waitTime = static_cast<Uint32>(fWaitTime);
                    NetTest_SetIdle(true);    // Paso PNG1
                    timerDelay( waitTime );
                    NetTest_SetIdle(false);
                    total_elapsed += static_cast<float>(waitTime);
                }
            }
        }

        // This will refresh the fps display, so it stays readable and calculates an average value.
        counter++;
        if(counter >= 100)
        {
            counter = 0;
            gTimer.setTimeforLastLoop(total_elapsed/100.0f);
            total_elapsed = 0.0f;
        }
    }
}

/**
 * \brief  	This is the main run cycle of the game,
 * 		no matter what happens in the game logic or
 * 		which engine is chosen, it always get to this point
 * 		Mainly timer and logic processes are performed here.
 */
void GsApp::runMainCycle()
{
    // I hope the engine has been set. Otherwise quit the app
    if(!mpCurEngine)
    {
        gLogging << "No Engine set. This should never happen. Please report this issue to the developers";
        return ;
    }


    mpCurEngine->start();

#if __EMSCRIPTEN__
    emscripten_set_main_loop(runMainCycleEmscriptenExtern, -1, 1);
#else

    runMainCycleNonThreaded();
#endif

    cleanup();
}


#if __EMSCRIPTEN__
void GsApp::runMainCycleEmscripten()
{

    float acc = 0.0f;
    float start = 0.0f;
    float elapsed = 0.0f;
    float total_elapsed = 0.0f;
    float curr = 0.0f;
    int counter = 0;


    const float logicLatency = gTimer.LogicLatency();

    const  bool vsyncEnabled = gVideoDriver.isVsync();

        curr = timerTicks();

        if(gTimer.resetLogicSignal())
            start = curr;

        {
            start = timerTicks();

            // Game cycle
            {
                // Poll Inputs
                gInput.pollEvents();

                // Process App Events
                gEventManager.processSinks();

                // Ponder Game Control
                ponder(logicLatency);
            }

            // Now we render the whole GameControl Object to the blit surface
            render();

            // Apply graphical effects if any.
            gEffectController.render();

            // Pass all the surfaces to one. Some special surfaces are used and are collected here
            gVideoDriver.collectSurfaces();

            // Now you really render the screen
            // When enabled, it also applies Filters
            gVideoDriver.updateDisplay();

            elapsed = timerTicks() - start;
            total_elapsed += elapsed;

            if( mustShutdown() )
                return;
        }

        // This will refresh the fps display, so it stays readable and calculates an average value.
        counter++;
        if(counter >= 100)
        {
            counter = 0;
            gTimer.setTimeforLastLoop(total_elapsed/100.0f);
            total_elapsed = 0.0f;
        }
}
#endif // __EMSCRIPTEN__
