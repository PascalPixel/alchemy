#include "../script_commands_internal.h"
#include "../psynergy_effects.h"
#include "battle/battle.h"
#include "field/field.h"
#include "field/field_effect_scripts.h"
#include "field/field_engine_script.h"
#include "field/field_psynergy_state.h"
#include "field/scene_tables.h"
#include "field/sprite.h"
#include "game/game.h"
#include "macros.h"

// Runs Force cast on a target, through fdPsynergyForce.
void fdPsynergyForceOnTarget(Sint32 unused)
{
    fdPsynergyForce();
}

// Force's ring of particles round the caster, one every 2 ticks, and the ticks
// it waits at most for the fist to strike.
#define FORCE_RING_PARTICLES 12
#define FORCE_STRIKE_TICKS   60

// Force: a ring of particles round the caster, then a fist (SPRITE_MOVE_HAND)
// grows in front of them and strikes 56 pixels ahead, or at the target, with
// three afterimages; the target is pushed 16 pixels the way the fist flew (and
// thrown up when its option asks), and the scene's Force script runs.
void fdPsynergyForce(void)
{
    ACTOR              *copies[4];
    VECTOR3             pos;
    FIELD_EFFECT_STATE *scene;
    ACTOR              *target;
    ACTOR              *src;
    ACTOR              *actor;
    ACTOR              *copy;
    FIELD_PARTICLE     *slot;
    SPR                *resource;
    PENDING_CUE        *event;
    Sint32              scale;
    Sint32              i;
    Uint8               marker;

    scene  = RamHeapSlots->fieldEffectState;
    target = scene->target;
    fdPsynergyFadeToCastColor();
    slSoundPlayStub(SE_PSYNERGY_START);
    slot = scene->particles;

    for (i = 0; i < FORCE_RING_PARTICLES; i++)
    {
        src = scene->caster;
        SET_POSITION(
            &pos, src->x.fixed, src->y.fixed + toFIXED(16), src->z.fixed);
        fdCameraWorldToScreen(&pos);
        fdParticleInit(slot, SPRITE_PARTICLE, pos.x, pos.z);
        fdParticleSetCallback(slot, fdEffectUpdateRadialBurst);
        fdParticleSetAnimation(slot, ANIM_PARTICLE_TWINKLE);
        fdSpriteSetAnimationColorModesStub(slot->sprite,
                                           SPRITE_COLOR_BLUE_TINT);
        slot->scaleY = toFIXED(7) / 10;
        slot->scaleX = toFIXED(7) / 10;
        slSynch(2);
        slot++;
    }

    src = scene->caster;
    SET_POSITION(&pos, src->x.fixed, src->y.fixed + toFIXED(16), src->z.fixed);
    slVectorAddPolarOffset(toFIXED(8), scene->angle, &pos);
    actor = fdActorSpawn(SPRITE_MOVE_HAND, pos.x, pos.y, pos.z);
    if (actor == NULL)
    {
        fdPsynergyFadeFromCastColor();
        return;
    }
    actor->scaleY       = toFIXED(1) / 4;
    actor->scaleX       = toFIXED(1) / 4;
    actor->facing       = scene->angle;
    actor->speedLimit   = toFIXED(4);
    actor->acceleration = toFIXED(4);
    actor->motionFlags  = 0;
    fdActorSelectAnimationStub(actor, MOVE_HAND_ANIMATION_FIST);
    fdActorSetSpriteColorModeStub(actor, SPRITE_COLOR_BGR);
    scale = actor->scaleX;
    if (scale < toFIXED(1))
    {
        do
        {
            scale         += toFIXED(5) / 256;
            actor->scaleY  = scale;
            actor->scaleX  = scale;
            slSynch(1);
            scale = actor->scaleX;
        } while (scale < toFIXED(1));
    }
    slSynch(3);

    resource = NULL;
    for (i = 2; i >= 0; i--)
    {
        copy = copies[i] = fdActorSpawn(
            SPRITE_MOVE_HAND, actor->x.fixed, actor->y.fixed, actor->z.fixed);
        if (copy != NULL)
        {
            copy->scaleY       = AFTERIMAGE_SCALE;
            copy->scaleX       = AFTERIMAGE_SCALE;
            copy->facing       = scene->angle;
            copy->speedLimit   = toFIXED(4);
            copy->acceleration = toFIXED(4);
            copy->motionFlags  = 0;
            fdActorSelectAnimationStub(copy, MOVE_HAND_ANIMATION_FIST);
            fdActorSetSpriteColorModeStub(copy, SPRITE_COLOR_RBG);
            resource = fdSpriteShareVRAMCacheEntry(copy->sprite, resource);
        }
    }
    marker = resource->slot;

    if (scene->aimAhead != 0)
    {
        src = scene->caster;
        SET_POSITION(
            &pos, src->x.fixed, src->y.fixed + toFIXED(16), src->z.fixed);
        slVectorAddPolarOffset(toFIXED(56), scene->angle, &pos);
    }
    else
    {
        SET_POSITION(&pos, scene->x, scene->y + toFIXED(16), scene->z);
    }
    fdActorSetMoveTargetStub(actor, pos.x, pos.y, pos.z);
    fdActorStartScriptStub(actor, ForceFistScript);
    for (i = 0; i < 3; i++)
    {
        copy = copies[i];
        if (copy != NULL)
        {
            slSynch(3);
            fdActorSetMoveTargetStub(copy, pos.x, pos.y, pos.z);
            fdActorStartScriptStub(copy, FieldEffectReleaseScript + 1);
        }
    }

    for (i = 0; i < FORCE_STRIKE_TICKS && actor->script != NULL; i++)
        slSynch(1);

    if (target != NULL && scene->childMode == 0)
    {
        if (scene->sceneVariant != 0)
            target->velocityY = toFIXED(8);
        SET_POSITION(&pos, target->x.fixed, target->y.fixed, target->z.fixed);
        slVectorAddPolarOffset(toFIXED(16), scene->angle, &pos);
        if (fdMapGridCheckCollisionStub(target, &pos) == 0
            && fdActorScriptCheckOverlapStub(target, &pos) == 0)
        {
            target->acceleration = toFIXED(1);
            target->speedLimit   = toFIXED(1);
            fdActorSetMoveTargetStub(target, pos.x, pos.y, pos.z);
        }
    }

    event = fdFindPsynergyCue(PSYNERGY_CUE(PSYNERGY_PHASE_ACTS),
                              FIELD_PSYNERGY_FORCE,
                              fdSelectPsynergyTarget(FIELD_PSYNERGY_FORCE));
    if (event != NULL)
        fdRunPsynergyScript(event, scene->casterId, scene->targetId);
    slSynch(10);
    fdPsynergyFadeFromCastColor();
    slSynch(20);
    // VRAM_CACHE_ENTRY_COUNT: no afterimage took a cache entry.
    if (marker != VRAM_CACHE_ENTRY_COUNT)
        slVRAMCacheFreeEntry(marker);
}
