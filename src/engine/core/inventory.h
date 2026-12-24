/*
 * Inventory structure.
 * Simple structure which store the stuff the Player has.
 * Some classes use it as pointer to get access to the data
 */

#ifndef inventory_h
#define inventory_h


#include <base/interface/property_tree/property_tree.h>

struct stInventory
{
    unsigned long score = 0;
    unsigned long extralifeat = 0;
    int charges = 0;        // ray gun ammo
    signed char lives = 0;
    bool HasPogo = false;
    unsigned char HasCardYellow = 0;
    unsigned char HasCardRed = 0;
    unsigned char HasCardGreen = 0;
    unsigned char HasCardBlue = 0;
	
	// ep1 normally
    bool HasJoystick = false;
    bool HasWiskey = false;
    bool HasBattery = false;
    bool HasVacuum = false;

    bool canlooseitem[4] = {0,0,0,0};

    int timeLeftSec = -1;   // Deathmatch: seconds left in the round (sent to clients)
    int health = 100;       // Step F1-1: Deathmatch: player health (0 = dead, max 200)
    int laserType = 0;      // Step T1: special laser: 0 = normal, 1 = triple, 2 = rapid
    int laserShots = 0;     // Step T1: shots left with the special laser (0 = back to normal)
    int doubleDamage = 0;   // Step D3: 1 = double damage active (sent to clients, Keen is drawn red)
    int bombs = 0;          // Step F4-1: Deathmatch: throwable bombs (max 9)

    void serialize(GsKit::ptree &node);

    void deserialize(GsKit::ptree &node);

};

#endif /* inventory_h */
