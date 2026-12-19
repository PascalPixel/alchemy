#ifndef ALCHEMY_FIELD_PSYNERGY_BLAZE_H
#define ALCHEMY_FIELD_PSYNERGY_BLAZE_H

#include "field/field_psynergy_state.h"

// What Blaze does (BLAZE_STATE.mode).
typedef enum BLAZE_MODE
{
    BLAZE_FLICKER     = 0, // cast at nothing with no torch in reach: a flicker
    BLAZE_LIGHT_TORCH = 1, // cast at nothing: lights the nearest torch in reach
    BLAZE_SPRAY       = 2, // cast at a target: the jet of flame
    BLAZE_LONG_SPRAY  = 3  // the jet, faster and longer
                           // (FIELD_STATE.blazeLongSpray)
} BLAZE_MODE;

// The flames of Blaze's jet, and the smoke puffs they leave.
#define BLAZE_FLAMES 16

// Blaze's state (heap slot HEAP_SLOT_BATTLE_EFFECT): the flame tiles, 16 flames
// and 16 smoke puffs with their motion, where the jet starts and where it
// points, and the actor it has reached.
typedef struct BLAZE_STATE
{
    // No code names it.
    Uint8                   unused[4096];
    EFFECT_SPR              flames[BLAZE_FLAMES];
    FIELD_PSYNERGY_PARTICLE flameMotion[BLAZE_FLAMES];
    EFFECT_SPR              puffs[BLAZE_FLAMES];
    FIELD_PSYNERGY_PARTICLE puffMotion[BLAZE_FLAMES];
    Sint32                  origin[3];
    Uint16                  flameTile;
    Uint16                  puffTile;
    Uint16                  angle;
    Uint16                  targetAngle;
    Sint16                  hitObject;
    Sint8                   hit;
    Sint8                   emitting;
    Sint32                  speed;
    Sint32                  lifetime;
    Sint32                  gravity;
    Sint8                   mode; // BLAZE_MODE.
} BLAZE_STATE;

// Blaze tick callback defined in psynergy/cyclone.c and used by
// psynergy/blaze.c.
void fdBlazeUpdateSpray(void);

#endif
