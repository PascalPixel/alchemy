#ifndef ALCHEMY_FIELD_PSYNERGY_CYCLONE_H
#define ALCHEMY_FIELD_PSYNERGY_CYCLONE_H

#include "field/actor.h"

// Cyclone's state (heap slot HEAP_SLOT_BATTLE_EFFECT): the particle burst
// (PARTICLE_BURST_STATE) at its start (run when kind is nonzero for a nearby
// kind-1 metatile from fdPsynergyGatherNearbyMetatiles), then the leader's ride
// on the whirlwind.
typedef struct CYCLONE_STATE
{
    Uint8  particleBurst[6920];
    Sint16 count;
    Uint8  unusedAfterCount[2]; // no code names it
    ACTOR *follower;            // the actor carried with the leader
    Sint16 state;               // the stage of the ride; 999 once it ends
    Sint16 timer;               // ticks into the ride
    Sint32 angle;               // the whirlwind's turn, 1/65536 turns
    Sint32 radius;
    FIXED  from[3];             // where the ride starts, 16.16 pixels
    FIXED  to[3];               // where it ends, 16.16 pixels
    Sint8  kind;                // nonzero runs the particle burst (nearby
                                // kind-1 metatile)
} CYCLONE_STATE;

void fdPsynergyGatherNearbyMetatiles(void);
void fdCyclonePlotArc(Sint32  radius,
                      Sint32  angle,
                      Uint16 *offsets,
                      Uint8  *pixels);
void fdParticleBurstStart(void);
void fdPsynergyRunTouchedScripts(void);

#endif
