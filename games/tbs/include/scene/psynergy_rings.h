#ifndef ALCHEMY_PSYNERGY_RINGS_H
#define ALCHEMY_PSYNERGY_RINGS_H

// Vale in the storm and Venus Lighthouse's aerie each supply their own
// ring sound and static scSpawnPsynergyRings in shared/psynergy_rings.c.
#include "field/script.h"

// The plain colours and their five swaps, SPRITE_COLOR_NORMAL to
// SPRITE_COLOR_BRG.
#define SWAPPED_COLOR_MODES (SPRITE_COLOR_BRG + 1)

typedef enum PSYNERGY_RING_PALETTE
{
    RINGS_FLASH,
    RINGS_CYCLE
} PSYNERGY_RING_PALETTE;

// Flash white two ticks in four or advance the palette every other tick.
// Read the clock again after the colour change to time the rising rings.
#define DEFINE_PSYNERGY_RING_UPDATE(name, palette, interval)                   \
    static void name(ACTOR *actor)                                             \
    {                                                                          \
        if ((palette) == RINGS_FLASH)                                          \
        {                                                                      \
            if (TickCount & 2)                                                 \
                fdActorSetColorMode(actor, SPRITE_COLOR_WHITE);                \
            else                                                               \
                fdActorSetColorMode(actor, SPRITE_COLOR_NORMAL);               \
        }                                                                      \
        {                                                                      \
            const volatile Uint32 *ticks = &TickCount;                         \
            Sint32                 spawnInterval;                              \
            if ((palette) == RINGS_CYCLE && (*ticks & 1))                      \
            {                                                                  \
                Sint32 colorStep = *ticks >> 1;                                \
                fdActorSetColorMode(                                           \
                    actor,                                                     \
                    slMathRemainderUnsigned(colorStep, SWAPPED_COLOR_MODES));  \
            }                                                                  \
            spawnInterval = (interval);                                        \
            if (slMathRemainderUnsigned(*ticks, spawnInterval) == 0)           \
                scSpawnPsynergyRings(actor);                                   \
        }                                                                      \
    }

#endif
