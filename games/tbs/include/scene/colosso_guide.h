#ifndef ALCHEMY_COLOSSO_GUIDE_H
#define ALCHEMY_COLOSSO_GUIDE_H

// What a stage's guide in the three Colosso finals matches shows
// (shared/colosso_guide.c): Isaac fading in on the stage to show the way
// across, and the blinking pointer that glides over the screen.

#include "fixed_math.h"
#include "types.h"

void scColossoFadeInWarrior(Sint32 id, Sint32 x, Sint32 z);
void scColossoShowPointer(Uint32 x, Uint32 y, Uint32 style);
void scColossoWalkActorToAndStand(Sint32 actorId, Sint32 x, Sint32 z);

// UB: the match scenes call these through an Sint32 function type, as a call
// with no prototype does; UBFIX calls them as declared.
#if FIX_FUNCTION_SIGNATURES
#    define COLOSSO_FADE_IN_WARRIOR         scColossoFadeInWarrior
#    define COLOSSO_SHOW_POINTER            scColossoShowPointer
#    define COLOSSO_WALK_ACTOR_TO_AND_STAND scColossoWalkActorToAndStand
#else
#    define COLOSSO_FADE_IN_WARRIOR                                            \
        ((Sint32 (*)(Sint32, Sint32, Sint32))scColossoFadeInWarrior)
#    define COLOSSO_SHOW_POINTER                                               \
        ((Sint32 (*)(Uint32, Uint32, Uint32))scColossoShowPointer)
#    define COLOSSO_WALK_ACTOR_TO_AND_STAND                                    \
        ((Sint32 (*)(Sint32, Sint32, Sint32))scColossoWalkActorToAndStand)
#endif
// Puts Isaac back where he stood before scColossoFadeInWarrior.
void scColossoRestoreWarrior(Sint32 id);

// Stops the actor where it is.
void scActorResetMotionFields(Sint32 actorId);

// Glides the pointer to screen pixel (x, y) over duration ticks.
void scColossoMovePointer(Uint32 x, Uint32 y, Uint32 duration);
// Hides the pointer.
void scColossoHidePointer(void);
// Sets the actor walking toward pixel (x, z).
void scColossoWalkActorTo(Sint32 actorId, Sint32 x, Sint32 z);

// The pointer's glide start on one axis, read signed or unsigned.
typedef union POINTER_COORDINATE
{
    Sint16 signedPixels; // screen pixels
    Uint16 pixels;       // screen pixels
} POINTER_COORDINATE;

// The pointer's sprite slot, which each match defines.
extern Sint16 ColossoPointerSlot;

#endif
