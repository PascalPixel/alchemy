#include "../script_commands_internal.h"
#include "../psynergy_effects.h"
#include "battle/battle.h"
#include "field/field_effect_scripts.h"
#include "field/field_engine_script.h"
#include "field/field_psynergy_state.h"
#include "field/scene_tables.h"
#include "field/sprite.h"
#include "game/game.h"
#include "macros.h"

// The drops Douse rains: cast at nothing, cast on a target, and cast on a
// target where they sway down (FIELD_EFFECT_STATE.lit).
#define DOUSE_DROPS_AT_NOTHING        10
#define DOUSE_DROPS_ON_TARGET         24
#define DOUSE_SWAYING_DROPS_ON_TARGET 30
// The drop after which the target's Douse cue runs.
#define DOUSE_TARGET_DROP             12

// A Douse drop's per-tick update: once it reaches its ground it starts the
// shared particle script and stops updating.
void fdEffectLandDouseDrop(ACTOR *actor)
{
    if (actor->y.fixed <= actor->groundHeight)
    {
        actor->wait = 2;
        fdActorStartScriptStub(actor, FieldEffectReleaseScript);
        actor->update = 0;
    }
}

// Per-tick update: drifts from side to side, up to a pixel a tick, as it falls
// 0.3 pixels a tick, and is released on reaching its ground height.
void fdEffectUpdateDriftingFallActor(ACTOR *particle)
{
    Sint32 drift;

    particle->y.fixed -= toFIXED(3) / 10;
    drift              = slRandom();
    particle->x.fixed += drift - slRandom();
    if (particle->y.fixed <= particle->groundHeight)
    {
        fdActorStartScriptStub(particle, FieldEffectReleaseScript);
    }
}

// Runs Douse cast on a target, through fdPsynergyDouse.
void fdPsynergyDouseOnTarget(Sint32 unused)
{
    fdPsynergyDouse();
}

// A rain cloud rises from 16 pixels above the caster to 32 pixels above the
// destination (80 with childOption, 32 more over a Moai) over GROW_STEPS ticks,
// growing as it goes, rains drops, and returns.
void fdPsynergyDouse(void)
{
    VECTOR3             pos;
    VECTOR3             start;
    VECTOR3             end;
    FIELD_EFFECT_STATE *state  = RamHeapSlots->fieldEffectState;
    ACTOR              *target = state->target;
    ACTOR              *caster = state->caster;
    Sint32              count;
    ACTOR              *cloud;
    Sint32              raised;
    Sint32              i;
    Sint32              steps = GROW_STEPS + 1;
    Sint32              y;
    Sint32              n;
    ACTOR              *particle;
    PENDING_CUE        *cue;

    cloud = fdActorSpawn(SPRITE_RAIN_CLOUD, i = raised = 0, 0, 0);
    if (cloud == 0)
        return;
    fdPsynergyFadeToCastColor();
    slSoundPlayStub(SE_ITEM_BREAK);
    if (state->target == 0)
    {
        state->x = caster->x.fixed;
        state->z = caster->z.fixed;
        slVectorAddPolarOffset(toFIXED(16), state->angle, (VECTOR3 *)&state->x);
    }
    SET_POSITION(&start,
                 caster->x.fixed,
                 caster->y.fixed + toFIXED(16),
                 caster->z.fixed);
    end.x = state->x;
    y     = state->y;
    end.y = y + toFIXED(32);
    end.z = state->z;
    if ((Sint8)state->sceneVariant != 0)
        end.y = y + toFIXED(80);
    if (fdActorGetSpriteIdStub(target) == SPRITE_MOAI)
    {
        end.y  += toFIXED(32);
        raised  = 1;
    }

    for (; i < steps; i++)
    {
        Sint32 scale;

        SET_ACTOR_POSITION(cloud,
                           start.x + (end.x - start.x) * i / GROW_STEPS,
                           start.y + (end.y - start.y) * i / GROW_STEPS,
                           start.z + (end.z - start.z) * i / GROW_STEPS);
        scale         = fdEffectInterpolate(toFIXED(1), toFIXED(1) / 4, i);
        cloud->scaleX = scale;
        cloud->scaleY = scale;
        slSynch(1);
    }
    slSynch(10);

    if ((Sint8)state->lit == 0)
    {
        count = DOUSE_DROPS_AT_NOTHING;
        if ((Sint8)state->aimAhead == 0)
            count = DOUSE_DROPS_ON_TARGET;
        for (n = 0; n < count; n++)
        {
            SET_POSITION(&pos, cloud->x.fixed, cloud->y.fixed, cloud->z.fixed);
            slVectorAddPolarOffset(
                slRandom() * 5 + toFIXED(3), slRandom(), &pos);
            if (n == count - 1)
            {
                slSynch(20);
                SET_POSITION(
                    &pos, cloud->x.fixed, cloud->y.fixed, cloud->z.fixed);
            }
            particle = fdActorSpawn(SPRITE_DROPLET, pos.x, pos.y, pos.z);
            if (particle != 0)
            {
                ACTOR *ground = state->target;

                if (ground != 0)
                {
                    particle->groundHeight = ground->y.fixed;
                    if (raised == 1)
                        particle->groundHeight = ground->y.fixed + toFIXED(32);
                }
                else
                {
                    particle->groundHeight = pos.y - toFIXED(32);
                }
                particle->update      = (OBJECT_UPDATE)fdEffectLandDouseDrop;
                particle->motionFlags = ACTOR_FALLS;
                particle->priorityFlags =
                    ACTOR_PRIORITY_AUTOMATIC | ACTOR_PRIORITY_OVERHEAD;
            }
            slSoundPlayStub(SE_WATER);
            slSynch(6);
            if (n == DOUSE_TARGET_DROP)
            {
                cue = fdFindPsynergyCue(
                    PSYNERGY_CUE(PSYNERGY_PHASE_ACTS),
                    FIELD_PSYNERGY_DOUSE,
                    fdSelectPsynergyTarget(FIELD_PSYNERGY_DOUSE));
                if (cue != 0)
                    fdRunPsynergyScript(cue, state->casterId, state->targetId);
            }
        }
        slSynch(10);
    }
    else
    {
        if ((Sint8)state->aimAhead != 0)
            count = DOUSE_DROPS_AT_NOTHING;
        else
            count = DOUSE_SWAYING_DROPS_ON_TARGET;
        for (n = 0; n < count; n++)
        {
            SET_POSITION(&pos, cloud->x.fixed, cloud->y.fixed, cloud->z.fixed);
            slVectorAddPolarOffset(
                slRandom() * 5 + toFIXED(3), slRandom(), &pos);
            particle = fdActorSpawn(SPRITE_PARTICLE, pos.x, pos.y, pos.z);
            if (particle != 0)
            {
                particle->update =
                    (OBJECT_UPDATE)fdEffectUpdateDriftingFallActor;
                particle->motionFlags                     = 0;
                ((SPR *)particle->sprite)->image.priority = 2;
                fdActorSelectAnimationStub(particle, 8);
                fdActorSetSpriteColorModeStub((ACTOR *)particle,
                                              SPRITE_COLOR_WHITE);
            }
            slSynch(6);
        }
        slSynch(70);
    }

    i = 0;
    do
    {
        Sint32 scale;

        SET_ACTOR_POSITION(cloud,
                           end.x + (start.x - end.x) * i / GROW_STEPS,
                           end.y + (start.y - end.y) * i / GROW_STEPS,
                           end.z + (start.z - end.z) * i / GROW_STEPS);
        scale         = fdEffectInterpolate(toFIXED(1) / 4, toFIXED(1), i);
        cloud->scaleX = scale;
        cloud->scaleY = scale;
        slSynch(1);
        i++;
    } while (i < steps);
    fdActorReleaseStub((ACTOR *)cloud);
    fdPsynergyFadeFromCastColor();
}
