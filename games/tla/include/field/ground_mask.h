#ifndef ALCHEMY_GROUND_MASK_H
#define ALCHEMY_GROUND_MASK_H

// The ground mask, sprites kept beside an actor where the ground before it
// rises (field_engine_ground_mask.c): its state and the view of the actor it
// follows.

#include "types.h"
#include "field/sprite.h"

// The VRAM cache entry holding the ground mask's solid sprite tiles.
#define VRAM_CACHE_ENTRY_GROUND_MASK 94

// An actor (ACTOR) as the ground mask reads it: its place, its ground height's
// halves and its layer.
typedef struct GROUND_MASK_ACTOR
{
    // No code names it.
    Uint8  unused[8];
    Sint32 x;
    Sint32 y;
    Sint32 z;
    Uint16 groundHeightFraction; // ACTOR.groundHeight's fraction.
    Sint16 floor;                // ACTOR.groundHeight's whole pixels.
    Uint8  unusedAfterFloor[10]; // No code names it.
    Uint8  terrainId;            // The map layer it stands on.
} GROUND_MASK_ACTOR;

// The ground mask's state (heap slot groundMask): its two marks and the actor
// they follow.
typedef struct GROUND_MASK_STATE
{
    ANIMATION_SPR_PART marks[2];
    GROUND_MASK_ACTOR *actor;
} GROUND_MASK_STATE;

#endif
