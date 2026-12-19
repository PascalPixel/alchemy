#ifndef ALCHEMY_PSYNERGY_EFFECTS_H
#define ALCHEMY_PSYNERGY_EFFECTS_H

// Particles and callbacks shared by field Psynergy and Djinn.

#include "field/field_particle.h"

struct ACTOR;
struct MAP_METATILE;
struct VECTOR3;

// The steps, one a tick, in which a Psynergy's actor, Douse's rain cloud among
// them, grows out of the caster on its way to the target or shrinks back into
// it: fdEffectInterpolate's tenths.
#define GROW_STEPS       10

// The trailing copies of a moving Djinni or of Force's hand are drawn a little
// smaller than what they follow.
#define AFTERIMAGE_SCALE (toFIXED(15) / 16)

void                 fdEffectUpdateRadialBurst(FIELD_PARTICLE *effect);
void                 fdEffectSpawnRadialParticleRing(struct ACTOR *origin);
struct MAP_METATILE *fdMapGridGetMetatileAt(Sint32 x, Sint32 z, Sint32 layer);
Sint32               fdMapGridCanScoop(Sint32 x, Sint32 z, Sint32 layer);
Sint32               fdMapGridIsHoverMetatile(Sint32 x, Sint32 z, Sint32 layer);
Sint32               fdMapGridIsCloakMetatile(Sint32 x, Sint32 z, Sint32 layer);
void                 fdBattleEffectFadeToSavedPalettes(Sint32 ticks);
void                 fdRopeGetEndNodePos(Sint32 index, struct VECTOR3 *pos);
void                 fdPsynergyShrinkToCaster(struct ACTOR *actor,
                                              Sint32        x,
                                              Sint32        y,
                                              Sint32        z);
Sint32 fdPsynergyGetCanvasPriority(struct ACTOR *actor, Sint32 facing);
void   fdPsynergyStartSceneSprite(void);
void   fdPsynergyLift(void);
void   fdPsynergyArrowOnTarget(void);
void   fdPsynergyLiftOnTarget(Sint32 targetId);
void   fdPsynergyPlyOnTarget(Sint32 targetId);
void   fdPsynergyHaltOnTarget(Sint32 unused);
void   fdPsynergyForceOnTarget(Sint32 unused);
void   fdPsynergyDouseOnTarget(Sint32 unused);
void   fdPsynergyFrostOnTarget(Sint32 unused);
void   fdPsynergyGrowthOnTarget(Sint32 unused);
void   fdPsynergyWhirlwindOnTarget(Sint32 unused);
void   fdPsynergyCatchOnTarget(Sint32 unused);
void   fdPsynergyLashOnTarget(Sint32 rope);
void   fdPsynergySandOnTarget(Sint32 unused);
void   fdPsynergyBlazeOnTarget(Sint32 unused);
void   fdPsynergyCycloneOnTarget(Sint32 unused);
void   fdPsynergyScoopOnTarget(Sint32 unused);
void   fdPsynergyTremorOnTarget(Sint32 unused);
void   fdPsynergyGrindOnTarget(Sint32 unused);
void   fdPsynergyHoverOnTarget(Sint32 unused);
void   fdPsynergyTeleportOnTarget(Sint32 unused);
void   fdPsynergyParchOnTarget(Sint32 unused);
void   fdPsynergyBurstOnTarget(Sint32 unused);
void   fdPsynergyPoundOnTarget(Sint32 unused);

#endif
