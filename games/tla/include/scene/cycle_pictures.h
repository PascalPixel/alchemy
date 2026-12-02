#ifndef ALCHEMY_CYCLE_PICTURES_H
#define ALCHEMY_CYCLE_PICTURES_H

// The field sprite scActorCyclePictures (scene/shared/actor_cycle_pictures.c)
// flashes white as an actor gathers power: Lunpa before he charges the door in
// Lemuria, and the leader as Hover wakes Jupiter Lighthouse.

#include "types.h"

struct SPR_ANIMATION;

// A field sprite (FIELD_SPR) a byte at a time, with what the flash sets named:
// the flag that redraws it, its sprite flags and its animation, whose colour
// mode turns white and back.
typedef struct ANIMATED_SPR
{
    Uint8                 link[4];
    Uint8                 attr0[2];
    Uint8                 attr1[2];
    Uint8                 attr2[2];
    Uint8                 attr3[2];
    Uint8                 scale[4];
    Uint8                 vramBlock;     // VRAM cache entry holding its tiles
    Uint8                 cacheFlags;
    Sint16                rotation;      // 1/65536 turns
    Uint8                 size[4];       // width, height and the x and y
                                         // offsets
    Uint8                 lastAnimation; // the animation number last selected
    Uint8                 dirty;         // nonzero redraws its pixels
    Uint8                 flags;         // the sprite flags (SPR_FLAG)
    Uint8                 shadow[13];    // The layer count, then the shadow's
                                         // link and attributes
    struct SPR_ANIMATION *animation;
} ANIMATED_SPR;

#endif
