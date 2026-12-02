#ifndef ALCHEMY_GROUND_MASK_H
#define ALCHEMY_GROUND_MASK_H

// The ground mask, which hides the parts of an actor that raised ground in
// front of it should cover.

#include "edition.h"
#include "static_assert.h"
#include "types.h"
#include "field/sprite.h"
#include "field/weather.h"
#include "system.h"

struct ACTOR;

// The ground mask: where the ground just south of an actor rises above its
// floor (a ledge, the rim of a sunken floor), a 16-pixel square on each side of
// it is drawn over what of it the ground should stand in front of: beside a
// ledge in the Kalay Tunnel's treasure room, Isaac shows from the waist up.
typedef struct GROUND_MASK_STATE
{
    ANIMATION_SPR_PART marks[2]; // The left and right marks: 16-pixel-wide
                                 // semi-transparent sprites drawn where the
                                 // ground beside the actor rises above its
                                 // floor.
    struct ACTOR      *actor;    // the actor tracked; null draws nothing
} GROUND_MASK_STATE;

STATIC_ASSERT(sizeof(GROUND_MASK_STATE) == 28);

// HEAP_SLOT_GROUND_MASK: the ground mask's state from fdEffectStartGroundMask
// until the next scene change.
#define GroundMaskStateWork                                                    \
    (*(GROUND_MASK_STATE **)&HeapSlots[HEAP_SLOT_GROUND_MASK])

#endif
