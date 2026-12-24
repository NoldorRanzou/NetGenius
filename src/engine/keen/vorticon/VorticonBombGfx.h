/*
 * VorticonBombGfx.h
 *
 * Paso K1-10, K123-1: the bomb pictures of NetGenius for Keen 1, 2 and 3, so the game folder does not need modified graphics.
 * Same format as NetKeenGfx.h: '.' = transparent, 0-F = one of the 16 EGA colours.
 */
#ifndef VORTICONBOMBGFX_H_
#define VORTICONBOMBGFX_H_

#include "engine/keen/galaxy/res/NetKeenGfx.h"

// Flying bomb
static const NetKeenPic gVorticonBomb =
    { "K123_BOMB", 16, 8, 0, 0, 0, 0, 240, 112,
      "...........E...."
      "..........EFE..."
      "........006E...."
      ".......08780...."
      "......08F7880..."
      "......0878880..."
      "......0888880..."
      ".......00000...." };

// Explosion
static const NetKeenPic gVorticonBlast =
    { "K123_BLAST", 32, 32, 0, 0, 0, 0, 496, 496,
      "................................"
      "................................"
      ".................4.............."
      "...............4.44444.........."
      ".............444CCCCE44........."
      "...........444CCCCCCCC44........"
      ".........4444ECCC666CCC4........"
      "........44CCCC6666666CE4........"
      ".......444CC666666666CC44......."
      "......4CCCEE66666EE666EC44......"
      "....444CE66666EEEEEE66CCC4......"
      "....44CC6E666EEEEEEE666CCC4....."
      "....4CC6666EEEEEEEEEE66ECC44...."
      "....4CCC66EEEEEFFFEEEE66ECC4...."
      "....44C666EEEFFFFFFEEE6E6CC44..."
      ".....4CC6EEEEFFFFFFEEE666CC4...."
      "....44CC66EEEFFFFFFEEE6E6CC4...."
      "....4CC666EEEFFFFFFEEE666C44...."
      "....4CC666EEEEFFFFEEE666CC4....."
      "....4CC6666EEEEEEEEEE6E6CC4....."
      "....4ECC6666EEEEEEEEE666C44....."
      ".....44CE666E6EEEE66666CC44....."
      "......44EEC6666EEE66666CC44....."
      "......444CCC66666E66E6CCC4......"
      ".........4CEC666E6CCCCECE4......"
      ".........44CCEC6CCCC44444......."
      ".........444CCCCECC4.44........."
      "...........444CC4444............"
      ".............44444.............."
      "................................"
      "................................"
      "................................" };

// Bomb to pick up
static const NetKeenPic gVorticonItemBomb =
    { "K123_ITEM_BOMB", 16, 16, 0, 0, 0, 0, 240, 240,
      "...........00E0."
      "..........0EFE0."
      "...........0E0.."
      "......0000060..."
      ".....0877860...."
      ".....088880....."
      "....08888880...."
      "...08F7888880..."
      "..087788888880.."
      "..087888888880.."
      "..088888888880.."
      "..088888888880.."
      "..088888888880.."
      "...0888888880..."
      "....08888880...."
      ".....088880....." };

#endif /* VORTICONBOMBGFX_H_ */
