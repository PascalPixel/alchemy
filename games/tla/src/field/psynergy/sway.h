#ifndef ALCHEMY_FIELD_PSYNERGY_SWAY_H
#define ALCHEMY_FIELD_PSYNERGY_SWAY_H

#include "fixed_math.h"
#include "types.h"

// The view's sway (fdViewMoveSwing) as fdPsynergyRun casts Tremor and Grind at
// no object, in 16.16 pixels: it grows from SWAY_START to SWAY_PEAK by
// SWAY_RAMP a tick, holds for SWAY_HOLD_TICKS, and shrinks back to SWAY_START.
// Tremor's stronger sway at an object starts and ends there too.
#define SWAY_START      toFIXED(2)
#define SWAY_PEAK       toFIXED(6)
#define SWAY_RAMP       (toFIXED(3) / 20) // 0.15 pixels a tick
#define SWAY_HOLD_TICKS 10

// The stages of a sway of the view (Tremor's and Grind's): it grows, holds,
// shrinks and settles, and SWAY_DONE ends it.
enum
{
    SWAY_GROW,
    SWAY_HOLD,
    SWAY_SHRINK,
    SWAY_SETTLE,
    SWAY_DONE = 999,
};

void fdBattleEffectShiftRowsDown(Uint8 *base, Sint32 stride, Sint32 rows);

// A step of zero stops the sprite animation.
void fdSpriteSetAnimationSpeedStub(void *sprite, Sint32 value);

#endif
