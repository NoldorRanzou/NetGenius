/*
 * CPlayGameLevel.cpp
 *
 *  Created on: 05.11.2009
 *      Author: gerstrong
 */

#include "CPlayGameVorticon.h"
#include "../ai/CManglingMachine.h"
#include "engine/core/objenums.h"
#include "engine/core/VGamepads/vgamepadsimple.h"
#include <base/audio/Audio.h>
#include "../finale/CTantalusRay.h"
#include <base/video/CVideoDriver.h>
#include <base/CInput.h>
#include <widgets/GsMenuController.h>  // Paso K4-38e: to know if our menu is open
#include "../ai/CRay.h"  // Step F4-7: bomb blasts
#include "../ai/DMConfig.h"  // Step C4: Deathmatch tuning values

// Deathmatch: dead Keens come back at the level start (always on for now)
bool DEATHMATCH = true;  // Deathmatch on/off switch (the menu will change it)
int gSpawnLevel = -1;   // Level where spawn points were saved (Paso 134: init() resets it)
extern bool gWaitNextLevel;  // Paso 116i: lives in NetTest.cpp (true = we only watch this level)
static int gSpawnX[8] = {0};   // Start position of each player
static int gSpawnY[8] = {0};
extern int gFrags[8];  // Kills of each player (lives in CRay.cpp)
extern bool gKilledByPlayer[8];  // Paso 127: lives in CRay.cpp
bool gSuicidePenalty = true;     // Paso 127: dying by a pit, trap or monster costs 1 kill (the menu will change it)
int gDMLives = 0;  // Paso 137: lives per round in Deathmatch (0 = infinite). The menu changes it.
bool gTeams = false;  // Paso 141: team Deathmatch (red vs blue)? The menu changes it.
bool Net_IsKeenOfThisWindow(int i);   // Paso K23-3: lives in CPlayGameVorticon.cpp
extern bool gHostReading;             // Paso K23-3: the host reads a message and the game goes on behind it
extern bool gNetTriggerNow;           // Paso K23-3: true while the client copies something the server already did
extern bool gTantalusFired;           // Paso K23-3
extern Uint32 gLightTouchedAt;        // Paso K23-3
int NetTest_GetServerLevel();  // Paso 137: lives in NetTest.cpp (-1 = we are the server or offline)
int NetTest_GetPlayerTeam(int slot);  // Paso 304: lives in NetTest.cpp (0 = RED, 1 = BLUE)
void NetTest_SetKiller(int victim, int killer);   // Paso K4-56b: lives in NetTest.cpp
void NetTest_TrackDeath(int slot, bool dead);     // Paso K4-56b: lives in NetTest.cpp
extern Uint32 gDoubleUntil[8];  // Step D2: lives in CPlayerItems.cpp

#include <SDL.h>
Uint32 gProtectUntil[8] = {0};       // Time (ms) when protection ends (Step E1: not static, CPlayerItems.cpp uses it)
Uint32 PROTECT_TIME_MS = 3000; // Paso 136: shield time after coming back (the menu changes it)
int FRAG_LIMIT = 0;  // Kills needed to win a round (0 = no limit). The menu changes it. Paso 502c: starts at 0
int gTimeLimitMin = 0;  // Round time in minutes (0 = no limit). The menu changes it.
int gStartAmmo = 5;  // Paso 121: shots a Keen has after coming back (like NetKeen)
bool gMenuDeathmatch = false;  // Mode chosen in New Game (menu only)
static Uint32 gRoundStart = 0;  // When the current round started (0 = not started)
int gTimeLeftSec = -1;  // Seconds left in the round (-1 = no clock). The HUD shows it.

void RespawnItems_Update(CMap* map);  // Lives in CPlayerItems.cpp
void RespawnItems_Clear();
void RespawnItems_Shift(Uint32 gap);  // Paso K4-39e: lives in CPlayerItems.cpp

extern int gDMSpawnCount;   // Spawn points found in the level (CVorticonMapLoader.cpp)
extern int gDMSpawnX[32];
extern int gDMSpawnY[32];
static int gRespawnTimes[8] = {0};  // How many times each player came back
static bool gWasActive[8] = {false};  // Who was connected last frame (to detect joins)
bool NetTest_IsSlotActive(int slot);
int NetTest_GetServerStartResult();
std::string NetTest_GetPlayerName(int slot);  // lives in NetTest.cpp
void NetTest_Notice(const std::string& text);  // Paso 209: lives in NetTest.cpp
void NetTest_SetMatchOver(int seconds, const int* scores);  // Paso K4-40b: lives in NetTest.cpp
bool NetTest_IsMatchOver();     // Paso K4-48f9: lives in NetTest.cpp
bool NetTest_IsDedicated();     // Paso K4-48f9
int NetTest_NextCycleLevel(int current);  // Paso 115b: lives in NetTest.cpp (-1 = no cycle)
int gCycleNextLevel = -1;   // Paso 115b: level the server will change to (-1 = none)
Uint32 gCycleAt = 0;        // Paso 115b: when it changes (ms)
#include <string>
std::string gNetNotice;        // Message like "PLAYER 2 JOINED" (VorticonEngine draws it)
Uint32 gNetNoticeUntil = 0;    // When the message disappears

void CPlayGameVorticon::processInLevel()
{
#ifdef USE_VIRTUALPAD
    if( gVideoDriver.VGamePadEnabled() )
    {
        VirtualKeenControl *vkc = dynamic_cast<VirtualKeenControl*>(gInput.mpVirtPad.get());
        assert(vkc);
        vkc->hideAllButtons();
        vkc->mDPad.invisible = false;
        vkc->mJumpButton.invisible = false;
        vkc->mPogoButton.invisible = false;
        vkc->mShootButton.invisible = false;
        vkc->mStatusButton.invisible = false;
        vkc->mMenuButton.invisible = false;
    }
#endif



	// Paso K4-39d: after a pause, move every running timer forward by the time we were stopped
	{
		static Uint32 lastRun = 0;
		const Uint32 now = SDL_GetTicks();
		if (lastRun != 0 && now - lastRun > 500)   // the level did not run for more than half a second
		{
			const Uint32 gap = now - lastRun;
			if (gRoundStart != 0)
				gRoundStart += gap;          // round clock
			for (int j = 0; j < 8; j++)
			{
				if (gProtectUntil[j] != 0)
					gProtectUntil[j] += gap;  // shield after coming back
				if (gDoubleUntil[j] != 0)
					gDoubleUntil[j] += gap;   // double damage
			}
			if (gCycleAt != 0)
				gCycleAt += gap;             // next map of the cycle
			RespawnItems_Shift(gap);         // Paso K4-39e: items waiting to come back
		}
		lastRun = now;
	}

	if(m_gameover)
		return;
	// Paso 426: CO-OP: the "!vote restart" vote passed (server only): everyone back to the world map, no lives lost
	extern bool gCoopRestart;  // lives in NetTest.cpp
	if (gCoopRestart)
	{
		gCoopRestart = false;
		if (!DEATHMATCH && m_Level != WORLD_MAP_LEVEL_VORTICON)
		{
			goBacktoMap();
			return;
		}
	}
    const int numPlayers = gBehaviorEngine.numPlayers();

    // Deathmatch: remember where each player starts on a new level
    if (gSpawnLevel != m_Level)
    {
        for (int i = 0; i < numPlayers && i < 8; i++)
        {
            gSpawnX[i] = m_Player[i].getXPosition();
            gSpawnY[i] = m_Player[i].getYPosition();
            // Paso 185a: Deathmatch: start at one of the level's spawn points, not all in a row
            if (DEATHMATCH && gDMSpawnCount > 0)
            {
                const int p = i % gDMSpawnCount;  // Player 1 -> point 1, player 2 -> point 2...
                gSpawnX[i] = gDMSpawnX[p];
                gSpawnY[i] = gDMSpawnY[p];
                m_Player[i].moveToForce(GsVec2D<int>(gSpawnX[i], gSpawnY[i]));
            }
			gFrags[i] = 0;  // New level: everyone starts with 0 kills
			if (DEATHMATCH)
			 m_Player[i].inventory.charges = gStartAmmo;  // Paso 122: everyone starts with the same ammo
			if (DEATHMATCH)
			{
			 m_Player[i].inventory.health = DM_HEALTH_START;  // Step F1-2 / C4: everyone starts with full health
			 m_Player[i].inventory.laserType = 0;  // Step T1: normal laser at the start
			 m_Player[i].inventory.laserShots = 0;
			 m_Player[i].inventory.bombs = 0;     // Step F4-1: no bombs at the start, like NetKeen
			gDoubleUntil[i] = 0;  // Step D2: double damage is lost on death
			}
			if (DEATHMATCH && gDMLives > 0)
			 m_Player[i].inventory.lives = gDMLives;  // Paso 137: everyone starts with the chosen lives
			gRoundStart = 0;  // New level: the round clock starts again			
        }
		// Paso 120: Deathmatch has no score items, ship parts or pogo
		if (DEATHMATCH)
		{
			std::vector<CTileProperties> &tileProp = gBehaviorEngine.getTileProperties();
			for (int y = 0; y < (int)mMap->m_height; y++)
			{
				for (int x = 0; x < (int)mMap->m_width; x++)
				{
					const Uint16 tile = mMap->at(x, y);
					if (tile >= tileProp.size())
						continue;  // Safety: unknown tile, leave it alone
					const int b = tileProp[tile].behaviour;
					// 6-10: points   11-14: ship parts   16: pogo
					if (b == -1)  // Step F4-8: never true, so nothing is removed now (pogo gives bombs)
						mMap->changeTile(x, y, tileProp[tile].chgtile);
				}
			}
		}
		RespawnItems_Clear();  // New level: no pending items
		for (int j = 0; j < 8; j++)
		  gWasActive[j] = NetTest_IsSlotActive(j);  // Players already here: no "joined" message
        gSpawnLevel = m_Level;
    }

	    // Deathmatch: put back items whose time has come
    if (DEATHMATCH)
    {
        RespawnItems_Update(mMap.get());
    }

		// Step F4-7: bomb blasts (server or offline only): hurt every Keen close to an explosion
	if (DEATHMATCH && NetTest_GetServerLevel() < 0)
	{
		for (const BombBlast &b : gBombBlasts)
		{
			for (int i = 0; i < numPlayers && i < 8; i++)
			{
				CPlayer &p = m_Player[i];
				if (p.pdie != PDIE_NODIE || p.ankhtime || p.ankhmode || !NetTest_IsSlotActive(i))
					continue;  // Dead, protected (shield) or empty seat
				const bool self = (i == b.owner);
				if (!self && gTeams && b.owner >= 0 && b.owner < 8 &&
				    NetTest_GetPlayerTeam(i) == NetTest_GetPlayerTeam(b.owner))
					continue;  // Teams: no friendly fire
				int dx = p.getXMidPos() - b.x;
				int dy = (p.getYUpPos() + p.getYDownPos()) / 2 - b.y;
				if (dx < 0) dx = -dx;
				if (dy < 0) dy = -dy;
				if (dx > DM_BOMB_RANGE || dy > DM_BOMB_RANGE)  // Step C4
					continue;  // Farther than 40 pixels (1 pixel = 32 units)
				p.inventory.health -= self ? b.damage / 2 : b.damage;  // Half damage to yourself
				if (p.inventory.health <= 0)
				{
					p.kill();
					if (!self && b.owner >= 0 && b.owner < 8)
					{
						gFrags[b.owner]++;           // Kill for the thrower
						gKilledByPlayer[i] = true;   // Not a suicide
						NetTest_SetKiller(i, b.owner);   // Paso K4-56b: killed by a bomb
					}
				}
			}
		}
	}
	gBombBlasts.clear();  // Every PC empties the list, so it never grows

	// Perform player Objects...
    for( int i=0 ; i<numPlayers ; i++ )
	{
		// Paso 310: TEAMS ON -> red (8) or blue (9) Keen; otherwise its own color
		if (i < 8)
		{
			int wantVar = (DEATHMATCH && gTeams) ? (8 + NetTest_GetPlayerTeam(i)) : i;
			// Step D3: server (or offline) writes the double damage state; clients get it in the inventory
			if (NetTest_GetServerLevel() < 0)
				m_Player[i].inventory.doubleDamage = (DEATHMATCH && SDL_GetTicks() < gDoubleUntil[i]) ? 1 : 0;
			// Step D4: double damage = a white flash twice per second, in every mode (keeps the player's color)
			if (DEATHMATCH && m_Player[i].inventory.doubleDamage && (SDL_GetTicks() % 500) < 40)
				m_Player[i].blink(6);
			if (m_Player[i].getSpriteVariantIdx() != wantVar)
				m_Player[i].setSpriteVariantId(wantVar);
		}
				// Network: a player just joined -> show its Keen (in Deathmatch, spawn it with shield)
		const bool activeNow = NetTest_IsSlotActive(i);
		if (i < 8 && activeNow && !gWasActive[i])
		{
			m_Player[i].dontdraw = false;
			if (DEATHMATCH)
			{
				m_Player[i].pdie = PDIE_DEAD;     // Reuse the respawn code below
				if (gDMLives == 0)
					m_Player[i].inventory.lives--;    // The respawn gives this life back (Paso 137: only with infinite lives)
			}
		}
		if (i < 8)
			gWasActive[i] = activeNow;

		// Deathmatch: bring a dead Keen back to life at its start point
		if (DEATHMATCH && i < 8 && m_Player[i].pdie == PDIE_DEAD &&
			(gDMLives == 0 || m_Player[i].inventory.lives > 0))  // Paso 137: no lives left -> stay out
		{
			m_Player[i].pdie = PDIE_NODIE;
			m_Player[i].solid = true;
			m_Player[i].dontdraw = false;
			if (gDMLives == 0)
				m_Player[i].inventory.lives++;  // Give back the life it lost (Paso 137: only with infinite lives)
			m_Player[i].inventory.charges = gStartAmmo;  // Paso 121: fixed ammo, old shots are lost
			m_Player[i].inventory.health = DM_HEALTH_START;  // Step F1-2 / C4: back to full health after respawn
			m_Player[i].inventory.laserType = 0;  // Step T1: special laser is lost on death
			m_Player[i].inventory.laserShots = 0;
			gDoubleUntil[i] = 0;  // Step D2: double damage is lost on death
			m_Player[i].inventory.bombs = 0;     // Step F4-1: bombs are lost on death
			// Paso 127: died without another player's shot -> lose 1 kill (never below 0)
			if (gSuicidePenalty && !gKilledByPlayer[i] && gFrags[i] > 0)
				gFrags[i]--;
			gKilledByPlayer[i] = false;
			if (gDMSpawnCount > 0)
			{
				// Rotate through the level's spawn points (same result on every PC)
				const int p = (i + gRespawnTimes[i] * 3) % gDMSpawnCount;
				m_Player[i].moveToForce(GsVec2D<int>(gDMSpawnX[p], gDMSpawnY[p]));
				gRespawnTimes[i]++;
			}
			else
				m_Player[i].moveToForce(GsVec2D<int>(gSpawnX[i], gSpawnY[i]));
			gProtectUntil[i] = SDL_GetTicks() + PROTECT_TIME_MS;  // Start protection
			if (m_Player[i].mpCamera)
				m_Player[i].mpCamera->allowLead(i);  // Camera can follow it again
		}
		
		// Paso K4-56b: obituaries: tell everybody when this Keen dies
		if (i < 8)
			NetTest_TrackDeath(i, activeNow && m_Player[i].pdie != PDIE_NODIE);

		// Deathmatch: the score shows the kills
		if (DEATHMATCH && i < 8)
			m_Player[i].inventory.score = gFrags[i];
			
		// Deathmatch: every Keen always has the pogo stick (like NetKeen)
		if (DEATHMATCH)
			m_Player[i].inventory.HasPogo = true;
	
		// Deathmatch: put the round clock in the inventory, so clients get it
		m_Player[i].inventory.timeLeftSec = gTimeLeftSec;

		// Deathmatch: protected for a while after coming back
		if (DEATHMATCH && i < 8 && gProtectUntil[i] != 0)
		{
			if (SDL_GetTicks() < gProtectUntil[i])
			{
				m_Player[i].ankhtime = 1;   // Shield on: can't be killed
				m_Player[i].dontdraw = ((SDL_GetTicks() / 100) % 2) == 0;  // Blink
			}
			else
			{
				m_Player[i].ankhtime = 0;   // Shield off
				m_Player[i].dontdraw = false;  // Visible again
				gProtectUntil[i] = 0;
			}
		}

		// Step F1-3b: Deathmatch: flash white when this Keen loses health (works on clients too)
		static int sLastHealth[8] = {100, 100, 100, 100, 100, 100, 100, 100};
		if (DEATHMATCH && i < 8)
		{
			const int hpNow = m_Player[i].inventory.health;
			if (hpNow < sLastHealth[i] && m_Player[i].pdie == PDIE_NODIE)
				m_Player[i].blink(10);  // About 10 frames of white flashing
			sLastHealth[i] = hpNow;
			extern int gHudHealth[8];  // Step F1-5: lives in CHUD.cpp
			gHudHealth[i] = hpNow;     // Step F1-5: the HUD draws this number
			extern int gHudBombs[8];  // Step F4-2: lives in CHUD.cpp
			gHudBombs[i] = m_Player[i].inventory.bombs;
		// Paso K4-65b: active effects, for the icons next to the HUD box
			extern int gHudLaser[8];    // these three live in CHUD.cpp
			extern bool gHudDouble[8];
			extern bool gHudShield[8];
			const bool aliveNow = (m_Player[i].pdie == PDIE_NODIE);
			gHudLaser[i] = (aliveNow && m_Player[i].inventory.laserShots > 0) ? m_Player[i].inventory.laserType : 0;
			gHudDouble[i] = aliveNow && m_Player[i].inventory.doubleDamage != 0;
			gHudShield[i] = aliveNow && SDL_GetTicks() < gProtectUntil[i];
		}
		
		// check if someone has lives
        if(m_Player[i].inventory.lives==0 &&
           m_Player[i].pdie==PDIE_DEAD)
			continue;
		
			// Paso 116i: we only watch this level (joined late): the server moves every Keen, no physics here
		if (gWaitNextLevel)
			continue;
		// Step T5: server: an empty seat (nobody connected) does nothing: no walking, no items, no shots
		if (NetTest_GetServerStartResult() == 1 && i > 0 && i < 8 && !NetTest_IsSlotActive(i))
			continue;
		// Process the other stuff like, items, jump, etc.
		// Paso K4-38e: while the host's menu is open, the host's own Keen waits (the menu uses the same keys)
		// Paso K23-3: ...and also while the host reads a message
		if (!(i == 0 && (gMenuController.active() || gHostReading) && NetTest_GetServerStartResult() == 1))
			m_Player[i].processInLevel();
		
		// If the player touched a hint trigger in which we have to show a Message, do it so
        std::string hinttext = m_Player[i].pollHintMessage();
        if( hinttext != "" && Net_IsKeenOfThisWindow(i) )   // Paso K23-3: only the player who touched it reads it
		{
		    std::unique_ptr<CMessageBoxVort> msg( new CMessageBoxVort(gBehaviorEngine.getString(hinttext), false, true) );
		    mMessageBoxes.push_back( move(msg) );
		}

		// Check if the first player is dead, and if the others also are...
		// Paso 116p: on the server, a seat where nobody is connected counts as dead
		
		extern bool gServerSlotWaiting[8];  // Paso 116aa: lives in CPlayGameVorticon.cpp
		const bool emptySeat = (NetTest_GetServerStartResult() == 1 && i < 8 &&
		                        (!NetTest_IsSlotActive(i) || gServerSlotWaiting[i]));  // Empty seat or waiting
		const bool outOfPlay = (m_Player[i].pdie == PDIE_DEAD) || emptySeat;
		if(i==0) m_alldead = outOfPlay;
		else m_alldead &= outOfPlay;

		// Now draw the player to the screen
		m_Player[i].SelectFrame();

		// If Player has toggled a switch for platform extend it!
		LEVEL_TRIGGER trigger = m_Player[i].pollLevelTrigger();
		if( trigger != LVLTRIG_NONE )
		{
			processLevelTrigger(trigger);
		}

		// finished the level
		if(m_Player[i].level_done == LEVEL_COMPLETE)
		{	
			// Paso K23-4: client: the server takes everybody back to the map. Only if it has not done it
			// after 3 seconds (it did not see our Keen leave), go on as before
			if (NetTest_GetServerLevel() == m_Level)
			{
				static Uint32 waitSince = 0, lastSeen = 0;
				const Uint32 now = SDL_GetTicks();
				if (now - lastSeen > 500)
					waitSince = now;
				lastSeen = now;
				if (now - waitSince < 3000)
					continue;
			}
		    if(!mSpriteObjectContainer.empty())
            {
                mSpriteObjectContainer.clear();
            }
			mpLevelCompleted[m_Level] = true;
			goBacktoMap();
			break;
		}
		else if(m_Player[i].level_done == LEVEL_TELEPORTER)
		{	// This happens, when keen used the inlevel teleporter...
			goBacktoMap();
			teleportPlayerFromLevel(m_Player[i], m_checkpoint_x, m_checkpoint_y);
			break;
		}
	}

	// Deathmatch: someone reached the kill limit -> show winner, new round
	if (DEATHMATCH)
	{
		// Round clock: has the time run out?
		if (gRoundStart == 0)
			gRoundStart = SDL_GetTicks();
		const bool timeUp = gTimeLimitMin > 0 &&
			SDL_GetTicks() - gRoundStart >= (Uint32)gTimeLimitMin * 60000u;
			
		// Seconds left, for the HUD clock
		if (gTimeLimitMin > 0)
		{
			const Uint32 elapsed = SDL_GetTicks() - gRoundStart;
			const Uint32 total = (Uint32)gTimeLimitMin * 60000u;
			gTimeLeftSec = (elapsed >= total) ? 0 : (int)((total - elapsed) / 1000);
		}
		else
			gTimeLeftSec = -1;

		// Who has the most kills right now
		int best = 0;
		for (int i = 1; i < numPlayers && i < 8; i++)
			if (gFrags[i] > gFrags[best]) best = i;
	
		// Is there a tie for the most kills?
		bool tie = false;
		for (int i = 0; i < numPlayers && i < 8; i++)
			if (i != best && gFrags[i] == gFrags[best]) tie = true;

		// Paso 137: lives mode (server only): the round ends when only one Keen still has lives
		int lastStanding = -1;
		bool livesDraw = false;
		if (gDMLives > 0 && !gTeams && NetTest_GetServerLevel() < 0)  // Paso 313: not with teams
		{
			int active = 0, alive = 0, who = -1;
			for (int i = 0; i < numPlayers && i < 8; i++)
			{
				if (!NetTest_IsSlotActive(i))
					continue;
				active++;
				if (m_Player[i].inventory.lives > 0) { alive++; who = i; }
			}
			if (active >= 2 && alive <= 1)
			{
				livesDraw = (alive == 0);              // Nobody left: draw
				lastStanding = (who >= 0) ? who : 0;
			}
		}

		// Paso 304: team Deathmatch (server only): kills are added up per team
		std::string teamText;  // Not empty = the round ends this frame with this message
		if (gTeams && NetTest_GetServerLevel() < 0)
		{
			int teamFrags[2] = {0, 0};
			for (int i = 0; i < numPlayers && i < 8; i++)
				if (NetTest_IsSlotActive(i))
					teamFrags[NetTest_GetPlayerTeam(i) == 1 ? 1 : 0] += gFrags[i];
			if (FRAG_LIMIT > 0 && teamFrags[0] >= FRAG_LIMIT)
				teamText = "RED TEAM WINS THE ROUND";
			else if (FRAG_LIMIT > 0 && teamFrags[1] >= FRAG_LIMIT)
				teamText = "BLUE TEAM WINS THE ROUND";
			else if (timeUp)
				teamText = (teamFrags[0] > teamFrags[1]) ? "RED TEAM WINS THE ROUND"
				         : (teamFrags[1] > teamFrags[0]) ? "BLUE TEAM WINS THE ROUND" : "DRAW";
		}

		// Paso 313: TEAMS + LIVES (server only): a team with no lives left loses the round
		if (gTeams && gDMLives > 0 && teamText.empty() && NetTest_GetServerLevel() < 0)
		{
			int teamActive[2] = {0, 0};  // Players connected in each team
			int teamAlive[2] = {0, 0};   // Players with lives left in each team
			for (int i = 0; i < numPlayers && i < 8; i++)
			{
				if (!NetTest_IsSlotActive(i))
					continue;
				const int t = (NetTest_GetPlayerTeam(i) == 1) ? 1 : 0;
				teamActive[t]++;
				if (m_Player[i].inventory.lives > 0)
					teamAlive[t]++;
			}
			if (teamActive[0] > 0 && teamActive[1] > 0)  // Only when both teams have players
			{
				if (teamAlive[0] == 0 && teamAlive[1] == 0)
					teamText = "DRAW";
				else if (teamAlive[1] == 0)
					teamText = "RED TEAM WINS THE ROUND";
				else if (teamAlive[0] == 0)
					teamText = "BLUE TEAM WINS THE ROUND";
			}
		}
		for (int i = 0; i < numPlayers && i < 8; i++)
		{
			if ((!gTeams && ((FRAG_LIMIT > 0 && gFrags[i] >= FRAG_LIMIT) || (timeUp && i == best))) ||
			    i == lastStanding || (!teamText.empty() && i == 0))
			{
				// Paso 209: a chat notice instead of a box that paused the game
				std::string text = NetTest_GetPlayerName(i) + " WINS THE ROUND";
				if (timeUp && tie)
					text = "DRAW";
				if (livesDraw)
					text = "DRAW";  // Paso 137
				if (!teamText.empty())
					text = teamText;  // Paso 304
				NetTest_Notice(text);
				// Paso K4-40b: show the final scores to everybody for 8 seconds (nothing moves meanwhile)
				NetTest_SetMatchOver(8, gFrags);
				// Paso 115b: dedicated map cycle: announce the next map, change in 5 seconds
				if (NetTest_GetServerLevel() < 0 && gCycleNextLevel < 0)
				{
					const int next = NetTest_NextCycleLevel(m_Level);
					if (next > 0 && next != m_Level)
					{
						gCycleNextLevel = next;
						gCycleAt = SDL_GetTicks() + 1000;  // Paso K4-40d: the 8 s of final scores are added on top: the map changes 1 s after the board closes
						NetTest_Notice("NEXT MAP: LEVEL " + std::to_string(next));
					}
				}

				for (int j = 0; j < 8; j++)
					gFrags[j] = 0;  // Everyone back to 0 for the next round
				if (gDMLives > 0)
					for (int j = 0; j < numPlayers && j < 8; j++)
						m_Player[j].inventory.lives = gDMLives;  // Paso 137: all lives back (Keens that were out come back too)
					
				// Everyone goes back to its start point, protected
				// Paso K4-48f9: not when the match ends with the final scores (everybody goes back to the menu)
				const bool toLobby = NetTest_IsMatchOver() && !NetTest_IsDedicated();
				for (int j = 0; !toLobby && j < numPlayers && j < 8; j++)
				{
					if (m_Player[j].pdie != PDIE_NODIE)
						continue;  // Dying Keens will come back on their own
					m_Player[j].moveToForce(GsVec2D<int>(gSpawnX[j], gSpawnY[j]));
					m_Player[j].inventory.health = DM_HEALTH_START;  // Step F1-2 / C4: new round, full health
					m_Player[j].inventory.laserType = 0;  // Step T1: new round, normal laser
					m_Player[j].inventory.bombs = 0;     // Step F4-1: new round, no bombs
					m_Player[j].inventory.laserShots = 0;
					gProtectUntil[j] = SDL_GetTicks() + PROTECT_TIME_MS;
				}
				break;
			}
		}
	}
	
	if (DEATHMATCH)
		m_alldead = false;  // Paso 137: in Deathmatch, rounds handle deaths (never back to the map)
	
		// Check if all players are dead. In that case, go back to map
	if(m_alldead)
	{
		gMusicPlayer.stop();
		m_gameover = true; // proof contrary case
        for( int i=0 ; i<numPlayers ; i++ )
			m_gameover &= ( m_Player[i].inventory.lives < 0 );

		if(!m_gameover) // Check if no player has lives left and must go in game over mode.
			goBacktoMap();
	}
}

// called when a switch is flipped. mx,my is the pixel coords of the switch,
// relative to the upper-left corner of the map.
// TODO: Should be part of an object
void CPlayGameVorticon::processLevelTrigger(int trigger)
{
	if (trigger == LVLTRIG_TANTALUS_RAY)
	{
		// Paso K23-3: Deathmatch: this lever does nothing. Online: only the server fires the ray, the clients copy it
		if (DEATHMATCH || (NetTest_GetServerLevel() >= 0 && !gNetTriggerNow))
			return;
		gTantalusFired = true;
		mMap->m_Dark = false;
		gMusicPlayer.stop();
		gGraphics.Palette.setdark(mMap->m_Dark);
        mpFinale.reset( new CTantalusRay( mMessageBoxes, mMap,
                                          mSpriteObjectContainer, mpObjectAI ) );

        if (!NetTest_IsDedicated())   // Paso K23-3: nobody can close a message on a dedicated server
        {
            std::shared_ptr<CMessageBoxVort> msg(new CMessageBoxVort("Uh-Oh"));
            mMessageBoxes.push_back( msg );
        }
        gInput.flushKeys();
		
		for (auto &player : m_Player)   // Paso K23-3: no Keen is drawn over the scene
			player.dontdraw = true;
		m_gameover = true;
	}
	else if (trigger == LVLTRIG_BRIDGE)
	{	// it's a moving platform switch--don't allow player to hit it again while
		// the plat is still moving as this will glitch

		// The spawning of the plat extension is defined in the CPlayer class
	}
	else if (trigger == LVLTRIG_LIGHT)
	{
		mMap->m_Dark = !mMap->m_Dark;
		gLightTouchedAt = SDL_GetTicks();   // Paso K23-3: a client waits a moment before it listens to the server
		gGraphics.Palette.setdark(mMap->m_Dark);
	}
}

