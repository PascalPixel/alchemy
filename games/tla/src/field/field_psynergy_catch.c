// Catch: throwing a hand at a distant item to pull it back. Part of field_psynergy.c.

// Catch cast on a target: runs fdPsynergyCatch.
void fdPsynergyCatchOnTarget(Sint32 unused)
{
    fdPsynergyCatch();
}

// The value step tenths of the way from from to to.
static __inline__ Sint32 Interpolate(Sint32 from, Sint32 to, Sint32 step)
{
    return from + (to - from) * step / CAST_THROW_STEPS;
}

// The ticks Catch's hand presses down, 2 pixels a tick, and rises again, 1.5 pixels a tick.
#define CATCH_PRESS_TICKS 10
#define CATCH_RISE_TICKS  13

// Catch: carries the hand (SPRITE_MOVE_HAND) from 16 pixels above the caster to the goal in 10
// steps, growing from a quarter to full size, presses down 20 pixels moving the target to (-9, -9),
// rises 19.5 pixels and shrinks back.
void fdPsynergyCatch(void)
{
    FIELD_EFFECT_STATE *scene     = RamHeapSlots->fieldEffectState;
    ACTOR              *mainActor = scene->caster;
    ACTOR              *secondary = scene->target;
    ACTOR              *actor;
    VECTOR3             spawn;
    VECTOR3             origin;
    VECTOR3             target;
    Sint32              step;
    Sint32              index;
    Sint32              steps = CAST_THROW_STEPS + 1;

    SET_POSITION(&origin, mainActor->x.fixed, mainActor->y.fixed + toFIXED(16), mainActor->z.fixed);
    if (scene->aimAhead)
    {
        SET_POSITION(
            &target, mainActor->x.fixed, mainActor->y.fixed + toFIXED(32), mainActor->z.fixed);
        syVectorAddPolarOffset(toFIXED(32), scene->angle, &target.x);
    }
    else
    {
        SET_POSITION(&target, scene->x, scene->y + toFIXED(32), scene->z);
    }
    SET_POSITION(&spawn, scene->x, scene->y + toFIXED(32), scene->z);
    actor = fdActorSpawn(SPRITE_MOVE_HAND, spawn.x, spawn.y, spawn.z);
    if (actor == 0)
        return;
    fdPsynergyFadeToCastColor();
    sySoundPlayStub(SE_ITEM_BREAK);
    actor->facing      = mainActor->facing;
    actor->speedLimit  = toFIXED(13) / 10;
    actor->motionFlags = 0;
    fdActorSelectAnimationStub(actor, MOVE_HAND_ANIMATION_FIST);
    fdActorSetSpriteColorModeStub(actor, SPRITE_COLOR_GRB);
    step = 0;
    do
    {
        Sint32 scale;

        SET_ACTOR_POSITION(actor,
                           origin.x + (target.x - origin.x) * step / CAST_THROW_STEPS,
                           origin.y + (target.y - origin.y) * step / CAST_THROW_STEPS,
                           origin.z + (target.z - origin.z) * step / CAST_THROW_STEPS);
        scale         = Interpolate(toFIXED(1) / 4, toFIXED(1), step);
        actor->scaleX = scale;
        actor->scaleY = scale;
        sySynch(1);
        step++;
    } while (step < steps);
    sySynch(10);
    fdActorSelectAnimationStub(actor, MOVE_HAND_ANIMATION_CLENCH);
    sySynch(15);
    for (index = 0; index < CATCH_PRESS_TICKS; index++)
    {
        actor->y.fixed -= toFIXED(2);
        sySynch(1);
    }
    fdActorSelectAnimationStub(actor, MOVE_HAND_ANIMATION_FIST);
    sySoundPlayStub(SE_WATER);
    if (secondary != 0)
        fdActorSetPosAndResetMotionStub(secondary, -toFIXED(9), secondary->y.fixed, -toFIXED(9));
    sySynch(20);
    for (index = 0; index < CATCH_RISE_TICKS; index++)
    {
        actor->y.fixed += toFIXED(3) / 2;
        sySynch(1);
    }
    sySynch(10);
    sySoundPlayStub(SE_MENU_ERROR);
    step = 0;
    do
    {
        Sint32 scale;

        SET_ACTOR_POSITION(actor,
                           target.x + (origin.x - target.x) * step / CAST_THROW_STEPS,
                           target.y + (origin.y - target.y) * step / CAST_THROW_STEPS,
                           target.z + (origin.z - target.z) * step / CAST_THROW_STEPS);
        scale         = Interpolate(toFIXED(1), toFIXED(1) / 4, step);
        actor->scaleX = scale;
        actor->scaleY = scale;
        sySynch(1);
        step++;
    } while (step < steps);
    fdActorReleaseStub(actor);
    fdPsynergyFadeFromCastColor();
}
