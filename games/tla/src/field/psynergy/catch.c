// Catch: throwing a hand at a distant item to pull it back.

#include "../field_psynergy_internal.h"
#include "macros.h"
#include "battle/battle.h"
#include "field/script.h"
#include "field/stubs.h"

// Catch cast on a target: runs fdPsynergyCatch.
void fdPsynergyCatchOnTarget(Sint32 unused)
{
    fdPsynergyCatch();
}

// The value `step` tenths of the way from `from` to `to`.
static __inline__ Sint32 fdCatchInterpolate(Sint32 from, Sint32 to, Sint32 step)
{
    return from + (to - from) * step / CAST_THROW_STEPS;
}

// The ticks Catch's hand presses down, 2 pixels a tick, and rises again, 1.5
// pixels a tick.
#define CATCH_PRESS_TICKS 10
#define CATCH_RISE_TICKS  13

// Catch: carries the hand (SPRITE_MOVE_HAND) from 16 pixels above the caster to
// the goal in 10 steps, growing from a quarter to full size, presses down 20
// pixels and puts what it caught away off the map, at (-9, -9), then rises 19.5
// pixels and shrinks back to the caster.
void fdPsynergyCatch(void)
{
    FIELD_EFFECT_STATE *scene  = RamHeapSlots->fieldEffectState;
    ACTOR              *caster = scene->caster;
    ACTOR              *caught = scene->target;
    ACTOR              *actor;
    VECTOR3             spawn;
    VECTOR3             origin;
    VECTOR3             goal;
    Sint32              step;
    Sint32              i;
    Sint32              steps = CAST_THROW_STEPS + 1;

    SET_POSITION(&origin,
                 caster->x.fixed,
                 caster->y.fixed + toFIXED(16),
                 caster->z.fixed);
    if (scene->aimAhead)
    {
        SET_POSITION(&goal,
                     caster->x.fixed,
                     caster->y.fixed + toFIXED(32),
                     caster->z.fixed);
        slVectorAddPolarOffset(toFIXED(32), scene->angle, &goal.x);
    }
    else
    {
        SET_POSITION(&goal, scene->x, scene->y + toFIXED(32), scene->z);
    }
    SET_POSITION(&spawn, scene->x, scene->y + toFIXED(32), scene->z);
    actor = fdActorSpawn(SPRITE_MOVE_HAND, spawn.x, spawn.y, spawn.z);
    if (actor == 0)
        return;
    fdPsynergyFadeToCastColor();
    slSoundPlayStub(SE_ITEM_BREAK);
    actor->facing      = caster->facing;
    actor->speedLimit  = toFIXED(13) / 10;
    actor->motionFlags = 0;
    fdActorSelectAnimationStub(actor, MOVE_HAND_ANIMATION_FIST);
    fdActorSetSpriteColorModeStub(actor, SPRITE_COLOR_GRB);
    step = 0;
    do
    {
        Sint32 scale;

        SET_ACTOR_POSITION(
            actor,
            origin.x + (goal.x - origin.x) * step / CAST_THROW_STEPS,
            origin.y + (goal.y - origin.y) * step / CAST_THROW_STEPS,
            origin.z + (goal.z - origin.z) * step / CAST_THROW_STEPS);
        scale         = fdCatchInterpolate(toFIXED(1) / 4, toFIXED(1), step);
        actor->scaleX = scale;
        actor->scaleY = scale;
        slSynch(1);
        step++;
    } while (step < steps);
    slSynch(10);
    fdActorSelectAnimationStub(actor, MOVE_HAND_ANIMATION_CLENCH);
    slSynch(15);
    for (i = 0; i < CATCH_PRESS_TICKS; i++)
    {
        actor->y.fixed -= toFIXED(2);
        slSynch(1);
    }
    fdActorSelectAnimationStub(actor, MOVE_HAND_ANIMATION_FIST);
    slSoundPlayStub(SE_WATER);
    if (caught != 0)
        fdActorSetPosAndResetMotionStub(
            caught, -toFIXED(9), caught->y.fixed, -toFIXED(9));
    slSynch(20);
    for (i = 0; i < CATCH_RISE_TICKS; i++)
    {
        actor->y.fixed += toFIXED(3) / 2;
        slSynch(1);
    }
    slSynch(10);
    slSoundPlayStub(SE_MENU_ERROR);
    step = 0;
    do
    {
        Sint32 scale;

        SET_ACTOR_POSITION(
            actor,
            goal.x + (origin.x - goal.x) * step / CAST_THROW_STEPS,
            goal.y + (origin.y - goal.y) * step / CAST_THROW_STEPS,
            goal.z + (origin.z - goal.z) * step / CAST_THROW_STEPS);
        scale         = fdCatchInterpolate(toFIXED(1), toFIXED(1) / 4, step);
        actor->scaleX = scale;
        actor->scaleY = scale;
        slSynch(1);
        step++;
    } while (step < steps);
    fdActorReleaseStub(actor);
    fdPsynergyFadeFromCastColor();
}
