#ifndef ALCHEMY_COLOSSO_LETTERING_H
#define ALCHEMY_COLOSSO_LETTERING_H

// The large lettering of the three Colosso finals matches
// (shared/colosso_lettering.c).

#include "fixed_math.h"
#include "scene/colosso_guide.h"
#include "types.h"

// The lettering moves by a script of 16-bit words, a command and its values:
typedef enum COLOSSO_LETTERING_COMMAND
{
    COLOSSO_LETTERING_PLACE      = 0x4000, // x, speed: put the lettering at x
                                           // pixels from the centre, moving
                                           // speed /
                                           // COLOSSO_LETTERING_SUBPIXELS pixels
                                           // a tick
    COLOSSO_LETTERING_ACCELERATE = 0x3000, // speed, ticks: change the speed
                                           // over that many ticks
    COLOSSO_LETTERING_SCALE      = 0x1000, // scale, ticks: grow or shrink to
                                           // scale (256 is its own size)
    COLOSSO_LETTERING_FADE       = 0x2000, // weight, ticks: fade to weight
                                           // sixteenths over the screen
    COLOSSO_LETTERING_WAIT       = 0x7fff, // ticks: run the moves for that many
                                           // ticks before the next command
    // remove the lettering and free its VRAM block
    COLOSSO_LETTERING_END        = -1
} COLOSSO_LETTERING_COMMAND;

// scColossoShowOpeningLettering's match for the friends' turns, which open with
// `Lend a Hand!`; the race opens with its match, 1 to 3, as `The 1st Match` to
// `The 3rd Match` read.
#define LETTERING_LEND_A_HAND 0

// The lettering's tables and scripts (shared/colosso_lettering_tables.c and
// shared/colosso_lettering_scripts.c), and the sprite slot it is drawn in,
// which each match defines.
extern const Uint8        ColossoLetteringPaletteOffsets[];
extern const Sint16       ColossoLetteringDigit[];
extern const Sint16       ColossoLetteringLose[];
extern Sint16             ColossoLetteringTitle[];
extern Sint16             ColossoLetteringGo[];
extern Sint16             ColossoLetteringWin[];
extern Sint16             ColossoLetteringSlot;
// Shared Colosso match state (shared/colosso_state.c).
extern Sint16             ColossoPointerStep;
extern Sint16             ColossoLetteringScaleDuration;
extern Sint16             ColossoPointerFlip;
extern FIXED              ColossoWarriorStartZ;
extern Sint16             ColossoPointerEndX;
extern Sint16             ColossoLetteringParameter;
extern Sint16             ColossoLetteringScaleStart;
extern Sint16             ColossoLetteringMoveDuration;
extern Sint32             ColossoLetteringPosition;
extern Sint16             ColossoPointerBlink;
extern Sint16             ColossoLetteringScaleTarget;
extern Sint16             ColossoLetteringMoveStep;
extern Sint16             ColossoPointerY;
extern Sint16             ColossoLetteringFadeStep;
extern Sint32             ColossoWarriorStartAngle;
extern Sint16             ColossoPointerSteps;
extern Sint16             ColossoLetteringMode;
extern Sint16             ColossoLetteringFadeTarget;
extern Sint16             ColossoLetteringFadeStart;
extern Sint16             ColossoLetteringTimer;
extern Sint16            *ColossoLetteringScript;
extern POINTER_COORDINATE ColossoPointerStartX;
extern Sint16             ColossoLetteringFadeDuration;
extern Sint32             ColossoPointerOam[3];
extern POINTER_COORDINATE ColossoPointerStartY;
extern Uint32             ColossoLetteringSprites[12];
extern Sint16             ColossoLetteringMoveStart;
extern Sint16             ColossoPointerX;
extern Sint16             ColossoLetteringMoveTarget;
extern Sint16             ColossoLetteringScaleStep;
extern Sint16             ColossoPointerEndY;
extern FIXED              ColossoWarriorStartX;

#endif
