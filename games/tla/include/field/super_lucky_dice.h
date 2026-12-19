#ifndef ALCHEMY_SUPER_LUCKY_DICE_H
#define ALCHEMY_SUPER_LUCKY_DICE_H

// Super Lucky Dice, Contigo's four-dice game (super_lucky_dice.c): its sprite
// state and its camera.

#include "fixed_math.h"
#include "types.h"
#include "field/lucky_dice.h"

struct WINDOW;

// The dice game's state as its drawing reads it: 128 OAM entries and its coins,
// bet and help windows.
typedef struct DICE_SPR
{
    Uint8          filler[196];
    OAM_WORDS      oam[128];
    struct WINDOW *coinsWindow;
    struct WINDOW *betWindow;
    struct WINDOW *helpWindow;
} DICE_SPR;

// The dice games' camera: the eye and the point it looks at, 16.16.
typedef struct DICE_CAMERA
{
    FIXED eye[3];
    FIXED focus[3];
} DICE_CAMERA;

// The Super Lucky Dice module's functions in the order of its stub table
// (src/field/super_lucky_dice_stubs.s). Runs Super Lucky Dice, every layer off
// until it sets up its own display, and returns 0.
Sint32 fdSuperLuckyDiceStart(void);
void   fdSuperLuckyDiceResetViewDefaults(void);
#endif
