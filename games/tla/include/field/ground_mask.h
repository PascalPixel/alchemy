#ifndef ALCHEMY_GROUND_MASK_H
#define ALCHEMY_GROUND_MASK_H

// The ground mask, sprites kept beside an actor where the ground before it rises
// (field_engine_ground_mask.c), in its fade overlay form: its state and the view of the actor it
// follows.

#include "types.h"
#include "field/sprite.h"

// The VRAM cache entry holding the ground mask's solid sprite tiles.
#define VRAM_CACHE_ENTRY_FADE_OVERLAY 94

// An actor (ACTOR) as the ground mask reads it: its place, its ground height's halves and its
// layer.
typedef struct FADE_ACTOR
{
    // No code names it.
    Uint8  unused[8];
    Sint32 x;
    Sint32 y;
    Sint32 z;
    // ACTOR.groundHeight's fraction.
    Uint16 groundHeightFraction;
    // ACTOR.groundHeight's whole pixels.
    Sint16 floor;
    // No code names it.
    Uint8  unusedAfterFloor[10];
    Uint8  terrainId;
} FADE_ACTOR;

// The fade overlay's state (heap slot fadeOverlay): its two marks and the actor they follow.
typedef struct FADE_OVERLAY_STATE
{
    ANIMATION_SPR_PART marks[2];
    FADE_ACTOR        *actor;
} FADE_OVERLAY_STATE;

#endif
