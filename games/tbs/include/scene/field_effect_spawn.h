#ifndef ALCHEMY_FIELD_EFFECT_SPAWN_H
#define ALCHEMY_FIELD_EFFECT_SPAWN_H

// The small effects twenty-four scenes scatter, each moving at its own
// velocity, growing and spinning (shared/field_effect_spawn.c).

#include "field/field_effect.h"
#include "types.h"

struct ACTOR;

// Sets the actor's sprite priority (0 in front of the backgrounds, 3 behind).
void  scSetActorSpritePriority(struct ACTOR *actor, Sint32 priority);
// The black, translucent mask, drawn in front of the backgrounds (priority 0).
void *scPlaceTranslucentBlackActorFX(FIXED x, FIXED y, FIXED z, Sint32 type);
// The invisible actor, at sprite priority 1, sorted under the other actors.
void *scPlaceHiddenActorFX(FIXED x, FIXED y, FIXED z, Sint32 type);

#define scPlaceTranslucentBlackActor(x, y, z, type)                            \
    scPlaceTranslucentBlackActorFX(toFIXED(x), toFIXED(y), toFIXED(z), type)
#define scPlaceHiddenActor(x, y, z, type)                                      \
    scPlaceHiddenActorFX(toFIXED(x), toFIXED(y), toFIXED(z), type)

// Moves, scales and spins a small effect by one tick.
void          scFieldEffectUpdateMotionScaleAndSpin(struct ACTOR *actor);

// Places a small field effect moving at a velocity with its duration script.
void          fdEffectSpawn(Sint32                x,
                            Sint32                y,
                            Sint32                z,
                            Sint32                velocityX,
                            Sint32                velocityY,
                            Sint32                velocityZ,
                            Uint32                flags,
                            const EFFECT_OPTIONS *options);

// The three lifetimes fdEffectSpawn gives its effects through
// FieldEffectDurationScripts (shared/field_effect_duration_scripts.c).
extern Sint32 FieldEffectShortScript[];
extern Sint32 FieldEffectMediumScript[];
extern Sint32 FieldEffectLongScript[];

// A random spin for a field effect, in 1/65536 turns a tick: up to a
// thirty-second of a turn either way, as the effect's Uint16 spin wraps it.
#define FIELD_EFFECT_RANDOM_SPIN() (slRandomBelow(4096) + (Uint16)-2048)

#endif
