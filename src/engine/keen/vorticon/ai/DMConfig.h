// Step C1: Deathmatch tuning values. Change a number here and rebuild.
// Server and clients must use the same build.
#ifndef DMCONFIG_H
#define DMCONFIG_H

// --- Health ---
constexpr int DM_HEALTH_START = 100;     // Health at spawn / respawn
constexpr int DM_HEALTH_MAX   = 200;     // Health items never go above this

// --- Health items (point items) ---
constexpr int DM_HEAL_ITEM7  = 5;        // Behaviour 7
constexpr int DM_HEAL_ITEM8  = 10;       // Behaviour 8
constexpr int DM_HEAL_ITEM6  = 25;       // Behaviour 6
constexpr int DM_HEAL_ITEM9  = 50;       // Behaviour 9
constexpr int DM_HEAL_ITEM10 = 100;      // Behaviour 10
constexpr int DM_HEAL_2000   = 75;       // Paso K4-59b: the 2000 points item (only Keen 4-6)

// --- Normal laser ---
constexpr int DM_LASER_DAMAGE = 40;      // Damage of one normal shot
constexpr int DM_LASER_PICKUP = 5;       // Shots given by a raygun item
constexpr int DM_LASER_MAX    = 99;      // Max shots carried

// --- Special lasers (powerups) ---
constexpr int DM_TRIPLE_DAMAGE = 20;     // Damage of each of the 3 rays
constexpr int DM_TRIPLE_SHOTS  = 10;     // Shots with the triple laser
constexpr int DM_RAPID_DAMAGE  = 25;     // Damage of one rapid shot
constexpr int DM_RAPID_SHOTS   = 15;     // Shots with the rapid laser

// --- Timed powerups (milliseconds) ---
constexpr int DM_SHIELD_MS = 8000;       // Shield (vacuum item)
constexpr int DM_DOUBLE_MS = 10000;      // Double damage (whiskey item)

// --- Bomb ---
constexpr int DM_BOMB_DAMAGE = 50;       // Damage at the blast
constexpr int DM_BOMB_PICKUP = 3;        // Bombs given by a pogo item
constexpr int DM_BOMB_MAX    = 9;        // Max bombs carried
constexpr int DM_BOMB_RANGE  = 1280;     // Blast reach (512 = 1 tile)

// --- Paso K23-4: pictures of the bomb (Keen 1, 2 and 3) and the power items ---
// Sprite numbers that no Vorticon game uses (CEGASprit.cpp fills them with the NetKeen pictures)
constexpr int DM_SPR_BOMB        = 900;  // Flying bomb
constexpr int DM_SPR_BLAST       = 901;  // Explosion
constexpr int DM_SPR_ITEM_BOMB   = 902;  // Items to pick up
constexpr int DM_SPR_ITEM_TRIPLE = 903;
constexpr int DM_SPR_ITEM_RAPID  = 904;
constexpr int DM_SPR_ITEM_SHIELD = 905;
constexpr int DM_SPR_ITEM_DOUBLE = 906;
constexpr int DM_POWER_ITEMS     = 10;   // How many power items each Keen 2/3 level gets (at most)

#endif // DMCONFIG_H