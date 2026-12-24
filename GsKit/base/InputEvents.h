/*
 * InputEvents.h
 *
 *  Created on: 20.11.2011
 *      Author: gerstrong
 *
 *  Input Events are defined here, for now we only have events for the mouse,
 *  but more stuff will come.
 */

#include "GsEvent.h"
#include "Vector2D.h"

#ifndef INPUTEVENTS_H_
#define INPUTEVENTS_H_


enum InpCmd
{
	IC_LEFT = 0,
	IC_RIGHT,
	IC_UP,
	IC_DOWN,
	IC_UPPERLEFT,
	IC_UPPERRIGHT,
	IC_LOWERLEFT,
	IC_LOWERRIGHT,
	IC_JUMP,
	IC_POGO,
	IC_FIRE,
    IC_RUN,
	IC_STATUS,
	IC_CAMLEAD,
	IC_HELP,
    IC_BACK,
    IC_QUICKSAVE,
    IC_QUICKLOAD,
    IC_CHAT,       // Paso 214: open chat (T)
    IC_TEAMCHAT,   // Paso 214: open team chat (Y)
    IC_FREECAM,    // Paso 181b: spectator free camera (F)
    IC_JOINWATCH,  // Paso 182a: spectator <-> player (J)
    IC_SCOREBOARD, // Paso TAB2: show the scoreboard while held (TAB)
    IC_BOMB,       // Step K1: throw a bomb (B)
    IC_LOOKUP,     // Paso K4-78b: Deathmatch: move the view while held (W)
    IC_LOOKDOWN,   // Paso K4-78b: (S)
    IC_LOOKLEFT,   // Paso K4-78b: (A)
    IC_LOOKRIGHT,  // Paso K4-78b: (D)
    MAX_COMMANDS
};

const int MID_COMMANDS_OFFSETS = 8;

enum PointingDevEventTypes
{
    PDE_MOVED = 0,
    PDE_BUTTONDOWN,
    PDE_BUTTONUP
};

struct PointingDevEvent : CEvent
{
    GsVec2D<float> Pos;
    PointingDevEventTypes Type;
    PointingDevEvent(const GsVec2D<float> &New_Pos, PointingDevEventTypes New_Type ) :
		Pos(New_Pos), Type(New_Type) {}
};


struct MouseWheelEvent : CEvent
{
    GsVec2D<float> amount;
    MouseWheelEvent(const GsVec2D<float> &newAmount ) :
        amount(newAmount) {}
};


struct CommandEvent : public CEvent
{
    CommandEvent(const InpCmd command) :
		mCommand(command) {}

    InpCmd mCommand;
};



#endif /* INPUTEVENTS_H_ */
