// Whirlwind: an orb flies from the caster and spins up a ring of leaves that
// blows its target away.

#include "../script_commands_internal.h"
#include "field/field_effect_scripts.h"
#include "field/field_psynergy_state.h"

// Whirlwind's particles: the ring that spreads from the caster, the leaves that
// circle the orb 8 pixels out, a 32nd of a turn a tick, for 121 ticks before
// they wander off for 101, the target shrinking to half its size, and the orb's
// 10 ticks from caster to target.
enum
{
    WHIRLWIND_RADIAL_DIRECTIONS = 16,
    WHIRLWIND_ORBIT_PARTICLES   = 16,
    WHIRLWIND_ORBIT_RADIUS      = toFIXED(8),
    WHIRLWIND_ORBIT_ANGLE_STEP  = TRIG_TURN / 32,
    WHIRLWIND_ORBIT_TICKS       = 121,
    WHIRLWIND_WANDER_TICKS      = 101,
    WHIRLWIND_TARGET_SCALE_STEP = toFIXED(1) / 512,
    WHIRLWIND_TARGET_MIN_SCALE  = toFIXED(1) / 2,
    WHIRLWIND_TRAVEL_TICKS      = 10
};

// The shared effect-spawning source, at its place in the ROM.
#define EFFECT_SPAWN_RESIDENT
#include "../../scene/shared/field_effect_spawn.c"
#include "../../scene/shared/field_effect_advance.c"
#undef EFFECT_SPAWN_RESIDENT

// Spawns 17 particles that spread from origin in a flat ring, their x velocity
// 1.5 times their z velocity, so the ring is wider than deep as the field is
// drawn.
void fdEffectSpawnRadialParticleRing(ACTOR *origin)
{
    EFFECT_OPTIONS opt;
    FIXED          velocity[3];
    FIXED          vz;
    Sint32         angle;
    Uint32         i;

    opt.palette     = 0;
    opt.update      = scFieldEffectAdvanceMotion;
    opt.startScaleX = toFIXED(4) / 5;
    opt.startScaleY = toFIXED(4) / 5;
    for (i = 0; i <= WHIRLWIND_RADIAL_DIRECTIONS; i++)
    {
        angle       = i * (TRIG_TURN / WHIRLWIND_RADIAL_DIRECTIONS);
        velocity[0] = slCos(angle) * 3 / 2;
        velocity[1] = 0;
        vz          = slSin(angle);
        velocity[2] = vz;
        fdEffectSpawnResident(origin->x.fixed,
                              origin->y.fixed,
                              origin->z.fixed,
                              velocity[0],
                              velocity[1],
                              vz,
                              EFFECT_USE_UPDATE | EFFECT_USE_START_SCALE
                                  | EFFECT_USE_PALETTE | EFFECT_SCRIPT_MEDIUM,
                              &opt);
    }
}

// Per-tick update: wanders away from the anchor, 2 to 3 pixels a tick, now and
// then turning sharply; after 101 ticks it hands over to the shared particle
// script.
void fdEffectWanderAroundAnchor(ACTOR *effect)
{
    FIXED  len;
    Sint32 angle;
    FIXED  dx;
    FIXED  dz;

    // slRandom is 0 to 1 in 16.16, so 2 to 3 pixels.
    len              = slRandom() + toFIXED(2);
    angle            = effect->facing;
    dx               = slMulFX(len, slCos(angle));
    dz               = slMulFX(len, slSin(angle));
    effect->x.fixed += dx;
    effect->z.fixed += dz;
    // A small backwards drift, a 4096th of a turn a tick.
    effect->facing  += -(TRIG_TURN / 4096);
    if (effect->turnTicks != 0)
    {
        effect->turnTicks--;
        effect->facing += TRIG_TURN / 32;
    }
    else if (slRandom16Below(32) == 0)
    {
        effect->turnTicks = slRandom16Below(16) + 8; // 8 to 23 ticks
    }
    if (++effect->swirlTicks == WHIRLWIND_WANDER_TICKS)
        fdActorStartScriptStub(effect, FieldEffectSharedParticleScript);
}

// Per-tick update: circles the anchor at 8 pixels; after 121 ticks it starts to
// wander (fdEffectWanderAroundAnchor).
void fdEffectCircleAnchor(ACTOR *effect)
{
    ACTOR *anchor;
    Sint32 angle;
    FIXED  dx;
    FIXED  dz;

    anchor = (ACTOR *)effect->watchedActor;
    {
        FIXED radius     = WHIRLWIND_ORBIT_RADIUS;

        angle            = effect->facing;
        dx               = slMulFX(radius, slCos(angle));
        dz               = slMulFX(radius, slSin(angle));
        effect->x.fixed  = anchor->x.fixed + dx;
        effect->z.fixed  = anchor->z.fixed + dz;
        effect->facing  += WHIRLWIND_ORBIT_ANGLE_STEP;
        if (++effect->swirlTicks == WHIRLWIND_ORBIT_TICKS)
        {
            // The field engine integrates height after this update function.
            effect->update     = fdEffectWanderAroundAnchor;
            effect->swirlTicks = 0;
            effect->turnTicks  = 0;
            effect->gravity    = toFIXED(1) / 10;
            effect->velocityY  = toFIXED(3);
            effect->facing     = slRandom();
        }
    }
}

// Shrinks an event-selected Whirlwind target each tick; below half size, moves
// it to the origin, stops it and removes the update.
void fdWhirlwindUpdateTarget(ACTOR *actor)
{
    Sint32 scale;

    scale         = actor->scaleX - WHIRLWIND_TARGET_SCALE_STEP;
    actor->scaleY = scale;
    actor->scaleX = scale;
    if (scale < WHIRLWIND_TARGET_MIN_SCALE)
    {
        fdActorSetPosAndResetMotionStub(actor, 0, 0, 0);
        actor->update = 0;
    }
}

// Runs Whirlwind cast on a target, using the target already stored in the field
// effect.
void fdPsynergyWhirlwindOnTarget(Sint32 unused)
{
    fdPsynergyWhirlwind();
}

// Whirlwind: an orb grows as it flies from the caster to 4 pixels below the
// Psynergy's position in 10 ticks, swells and gusts; cast at a target a cue
// names, it shrinks the target away and sends 16 leaves circling, then it
// whooshes off.
void fdPsynergyWhirlwind(void)
{
    FIELD_EFFECT_STATE *effectState = FieldEffectStateWork;
    ACTOR              *caster      = effectState->caster;
    ACTOR              *target      = effectState->target;
    VECTOR3             pos;
    VECTOR3             from;
    VECTOR3             to;
    ACTOR              *orb;
    Sint32              step;
    ACTOR              *leaf;
    Sint32              steps = WHIRLWIND_TRAVEL_TICKS + 1;

    step                      = 0;
    from.x                    = caster->x.fixed;
    from.y                    = caster->y.fixed;
    from.z                    = caster->z.fixed;
    to.x                      = effectState->x;
    to.y                      = effectState->y - toFIXED(4);
    to.z                      = effectState->z;
    orb                       = fdActorSpawn(SPRITE_WHIRLWIND, 0, 0, 0);
    if (orb == 0)
    {
        return;
    }
    fdPsynergyFadeToCastColor();
    fdActorSelectAnimationStub(orb, 2);
    // Both ends of the ten-tick flight.
    for (; step < steps; step++)
    {
        FIXED scale;
        orb->x.fixed = from.x + step * (to.x - from.x) / WHIRLWIND_TRAVEL_TICKS;
        orb->y.fixed = from.y + step * (to.y - from.y) / WHIRLWIND_TRAVEL_TICKS;
        orb->z.fixed = from.z + step * (to.z - from.z) / WHIRLWIND_TRAVEL_TICKS;
        // from 0.25 to 1.3
        scale =
            toFIXED(1) / 4 + step * (toFIXED(21) / 20) / WHIRLWIND_TRAVEL_TICKS;
        orb->scaleX = scale;
        orb->scaleY = scale;
        slSynch(1);
    }
    orb->scaleX = toFIXED(17) / 10; // wide
    orb->scaleY = toFIXED(13) / 10; // high
    slSoundPlayStub(SE_RUSH);
    slSynch(20);
    // Cleared by fdPsynergyDispatch: cast on a target a cue names, the target
    // is blown away.
    if (effectState->aimAhead == 0)
    {
        if (target != 0)
            target->update = fdWhirlwindUpdateTarget;

        // Leaves from 4 pixels above the orb, each 0.8 pixel higher, 3 to 8
        // pixels away.
        for (step = 0; step < WHIRLWIND_ORBIT_PARTICLES; step++)
        {
            FIXED distance;

            pos.x    = orb->x.fixed;
            pos.y    = orb->y.fixed + step * (toFIXED(4) / 5) + toFIXED(4);
            pos.z    = orb->z.fixed;
            distance = slRandom() * 5 + toFIXED(3);
            slVectorAddPolarOffset(distance, slRandom(), (FIXED *)&pos);
            leaf = fdActorSpawn(SPRITE_LEAF, pos.x, pos.y, pos.z);
            if (leaf != 0)
            {
                leaf->update       = fdEffectCircleAnchor;
                leaf->watchedActor = (ACTOR_OR_EFFECT *)orb;
                leaf->timer        = 0;
                leaf->userValue    = 0;
                leaf->facing       = slRandom();
            }
            slSynch(6);
        }
        slSynch(20);
        slSynch(120);
    }
    fdActorSelectAnimationStub(orb, 1);
    slSynch(30);
    slSoundPlayStub(SE_WHOOSH);
    slSynch(20);
    // Every leaf has left its orbit by now.
    fdActorReleaseStub(orb);
    fdPsynergyFadeFromCastColor();
}
