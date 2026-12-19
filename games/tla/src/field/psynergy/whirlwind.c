// Whirlwind: radial particle rings, circling and wandering leaves and the
// Whirlwind orb.

#include "../field_psynergy_internal.h"
#include "macros.h"
#include "battle/battle.h"
#include "battle/battle_actor.h"
#include "field/field_effect.h"
#include "field/field_effect_scripts.h"
#include "field/script.h"
#include "field/stubs.h"

// Whirlwind: its leaves, their circling and wandering, the target's shrinking
// and the orb's flight, in ticks.
enum
{
    WHIRLWIND_LEAF_COUNT        = 16,
    WHIRLWIND_ORBIT_RADIUS      = toFIXED(8),
    WHIRLWIND_ORBIT_ANGLE_STEP  = TRIG_TURN / 32,
    WHIRLWIND_ORBIT_TICKS       = 121,
    WHIRLWIND_WANDER_TICKS      = 101,
    WHIRLWIND_TARGET_SCALE_STEP = toFIXED(1) / 512,
    WHIRLWIND_TARGET_MIN_SCALE  = toFIXED(1) / 2,
    WHIRLWIND_TRAVEL_TICKS      = 10
};

// The radial ring's particles, a 16th of a turn apart; the last goes where the
// first went.
#define RADIAL_RING_STEPS 16

// Spawns 17 particles that spread from origin in a flat ring, their x velocity
// 1.5 times their z velocity, so the ring is wider than deep as the field is
// drawn.
void fdEffectSpawnRadialParticleRing(ACTOR *origin)
{
    EFFECT_OPTIONS options;
    FIXED          velocity[3];
    FIXED          sine;
    Sint32         angle;
    Uint32         i;

    options.palette     = 0;
    options.update      = fdEffectAdvanceMotion;
    options.startScaleX = toFIXED(4) / 5;
    options.startScaleY = toFIXED(4) / 5;
    for (i = 0; i <= RADIAL_RING_STEPS; i++)
    {
        angle       = i * (TRIG_TURN / RADIAL_RING_STEPS);
        velocity[0] = slCos(angle) * 3 / 2;
        velocity[1] = 0;
        sine        = slSin(angle);
        velocity[2] = sine;
        fdEffectSpawnResident(origin->x.fixed,
                              origin->y.fixed,
                              origin->z.fixed,
                              velocity[0],
                              velocity[1],
                              sine,
                              EFFECT_USE_UPDATE | EFFECT_USE_START_SCALE
                                  | EFFECT_USE_PALETTE | 1,
                              &options);
    }
}

// Per-tick update: wanders away from the anchor, 2 to 3 pixels a tick, now and
// then turning sharply; after 101 ticks it hands over to the shared particle
// script.
void fdEffectWanderAroundAnchor(ACTOR *effect)
{
    FIXED  radius;
    Sint32 angle;
    FIXED  dx;
    FIXED  dz;

    radius           = slRandom() + toFIXED(2);
    angle            = effect->facing;
    dx               = slMulFX(radius, slCos(angle));
    dz               = slMulFX(radius, slSin(angle));
    effect->x.fixed += dx;
    effect->z.fixed += dz;
    // A small backwards drift, a 4096th of a turn a tick.
    effect->facing  += -(TRIG_TURN / 4096);
    if (effect->turnTicks != 0)
    {
        effect->turnTicks--;
        effect->facing += TRIG_TURN / 32;
    }
    else if (slRandomBelow(32) == 0)
    {                                              // one chance in 32
        effect->turnTicks = slRandomBelow(16) + 8; // 8 to 23 ticks
    }
    if (++effect->swirlTicks == WHIRLWIND_WANDER_TICKS)
        fdActorStartScriptStub(effect, FieldEffectReleaseScript);
}

// Per-tick update of a Whirlwind particle: circles the anchor at 8 pixels, a
// 32nd of a turn a tick; after 121 ticks it starts to wander
// (fdEffectWanderAroundAnchor) with upward speed and gravity. As The Broken
// Seal's fdEffectCircleAnchor.
void fdEffectCircleAnchor(ACTOR *effect)
{
    ACTOR *anchor;
    Sint32 angle;
    FIXED  radius;
    FIXED  dx;
    FIXED  dz;

    anchor           = &effect->watchedActor->actor;
    radius           = WHIRLWIND_ORBIT_RADIUS;
    angle            = effect->facing;
    dx               = slMulFX(radius, slCos(angle));
    dz               = slMulFX(radius, slSin(angle));
    effect->x.fixed  = anchor->x.fixed + dx;
    effect->z.fixed  = anchor->z.fixed + dz;
    effect->facing  += WHIRLWIND_ORBIT_ANGLE_STEP;
    if (++effect->swirlTicks == WHIRLWIND_ORBIT_TICKS)
    {
        effect->update     = (OBJECT_UPDATE)fdEffectWanderAroundAnchor;
        effect->swirlTicks = 0;
        effect->turnTicks  = 0;
        effect->gravity    = toFIXED(1) / 10;
        effect->velocityY  = toFIXED(3);
        effect->facing     = slRandom();
    }
}

// Per-tick update of Whirlwind's target: it shrinks a 512th a tick and, below
// half its size, is put away at the map's origin.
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

void fdWhirlwindUpdateSpentOrb(ACTOR *actor);

// Whirlwind: a whirlwind orb flies from the caster to the spot over ten ticks,
// growing from a quarter size. With nothing to blow it whooshes away; on a
// target, leaves circle it while the target shrinks away; on sprouting leaves
// the leaves scatter, and there or on a seedling the vine swings
// (fdHangingVineSwing).
void fdPsynergyWhirlwind(void)
{
    FIELD_EFFECT_STATE *scene  = RamHeapSlots->fieldEffectState;
    ACTOR              *caster = scene->caster;
    ACTOR              *target = scene->target;
    SPR                *sprite = target->sprite;
    VECTOR3             pos;
    VECTOR3             from;
    VECTOR3             to;
    ACTOR              *orb;
    ACTOR              *leaf;
    Sint32              kind = ORB_PLAIN;
    Sint32              step;
    Sint32              i;
    Sint32              ticks = WHIRLWIND_TRAVEL_TICKS + 1;

    if (scene->sceneVariant != 0)
        return;
    if (scene->aimAhead == 0)
    {
        Sint32 animation;

        kind      = ORB_ORBITING;
        animation = sprite->entries[0]->animationId;
        if (animation == SPRITE_SPROUTING_LEAVES)
            kind = ORB_WANDER;
        if (animation == SPRITE_SEEDLING)
            kind = ORB_HANDOFF;
    }

    SET_POSITION(&from, caster->x.fixed, caster->y.fixed, caster->z.fixed);
    SET_POSITION(&to, scene->x, scene->y - toFIXED(4), scene->z);
    orb = fdActorSpawn(SPRITE_WHIRLWIND, 0, 0, 0);
    if (orb == 0)
        return;

    fdPsynergyFadeToCastColor();
    fdActorSelectAnimationStub(orb, 2);
    step = 0;
    do
    {
        FIXED scale;

        SET_ACTOR_POSITION(
            orb,
            from.x + (to.x - from.x) * step / WHIRLWIND_TRAVEL_TICKS,
            from.y + (to.y - from.y) * step / WHIRLWIND_TRAVEL_TICKS,
            from.z + (to.z - from.z) * step / WHIRLWIND_TRAVEL_TICKS);
        // from 0.25 to 1.3
        scale =
            step * (toFIXED(21) / 20) / WHIRLWIND_TRAVEL_TICKS + toFIXED(1) / 4;
        orb->scaleX = scale;
        orb->scaleY = scale;
        slSynch(1);
        step++;
    } while (step < ticks);
    orb->scaleX = toFIXED(17) / 10;
    orb->scaleY = toFIXED(13) / 10;
    slSoundPlayStub(SE_RUSH);

    if (kind == ORB_PLAIN)
    {
        fdActorSelectAnimationStub(orb, 1);
        slSynch(30);
        slSoundPlayStub(SE_WHOOSH);
        fdActorWaitForTrackEndStub(orb);
        fdActorReleaseStub(orb);
    }
    else if (kind == ORB_ORBITING)
    {
        // Sixteen leaves, one every six ticks, 4 pixels above the orb and 0.8
        // higher each, 3 to 8 pixels out, circle it while the target shrinks.
        slSynch(20);
        if (target != 0)
            target->update = (OBJECT_UPDATE)fdWhirlwindUpdateTarget;
        for (i = 0; i < WHIRLWIND_LEAF_COUNT; i++)
        {
            Sint32 distance;

            SET_POSITION(&pos,
                         orb->x.fixed,
                         orb->y.fixed + i * (toFIXED(4) / 5) + toFIXED(4),
                         orb->z.fixed);
            distance = slRandom() * 5 + toFIXED(3);
            slVectorAddPolarOffset(distance, slRandom(), &pos);
            leaf = fdActorSpawn(SPRITE_LEAF, pos.x, pos.y, pos.z);
            if (leaf != 0)
            {
                leaf->update       = (OBJECT_UPDATE)fdEffectCircleAnchor;
                leaf->watchedActor = (FIELD_OBJECT *)orb;
                leaf->swirlTicks   = 0;
                leaf->turnTicks    = 0;
                leaf->facing       = slRandom();
            }
            slSynch(6);
        }
        slSynch(20);
        slSynch(120);
        fdActorSelectAnimationStub(orb, 1);
        slSynch(30);
        slSoundPlayStub(SE_WHOOSH);
        fdActorWaitForTrackEndStub(orb);
        fdActorReleaseStub(orb);
    }
    else if (kind == ORB_WANDER || kind == ORB_HANDOFF)
    {
        slSynch(5);
        fdActorSelectAnimationStub(orb, 1);
        if (kind == ORB_WANDER)
        {
            // Sixteen leaves that wander off the orb, the first handed to the
            // shared particle script soonest.
            for (i = 0; i < WHIRLWIND_LEAF_COUNT; i++)
            {
                Sint32 distance;

                SET_POSITION(&pos,
                             orb->x.fixed,
                             orb->y.fixed + i * (toFIXED(4) / 5) + toFIXED(4),
                             orb->z.fixed);
                distance  = slRandom() * 5;
                distance += toFIXED(3);
                slVectorAddPolarOffset(distance, slRandom(), &pos);
                leaf = fdActorSpawn(SPRITE_LEAF, pos.x, pos.y, pos.z);
                if (leaf != 0)
                {
                    leaf->update = (OBJECT_UPDATE)fdEffectWanderAroundAnchor;
                    leaf->swirlTicks = 20 + i * -2;
                    leaf->turnTicks  = 0;
                    leaf->gravity    = toFIXED(1) / 10;
                    leaf->velocityY  = toFIXED(3);
                    leaf->facing     = slRandom();
                }
            }
        }
        fdBattleEffectSetObjectUpdateMode(scene->caster, CASTER_LOOK_NORMAL);
        fdPsynergyFadeFromCastColor();
        orb->timer  = 0;
        orb->update = (OBJECT_UPDATE)fdWhirlwindUpdateSpentOrb;
        fdHangingVineSwing(scene->targetId);
        fdActorWaitForTrackEndStub(orb);
        fdActorReleaseStub(orb);
    }
    fdPsynergyFadeFromCastColor();
}

// Per-tick update of Whirlwind's orb once it has done its work: it whooshes on
// its 80th tick.
void fdWhirlwindUpdateSpentOrb(ACTOR *actor)
{
    if (actor->timer == 80)
    {
        actor->update = 0;
        slSoundPlayStub(SE_WHOOSH);
    }
    actor->timer++;
}
