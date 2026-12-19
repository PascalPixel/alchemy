// Frost: orbiting snowflakes and freezing a puddle into a pillar.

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

struct ORBITING_PARTICLE;

// Per-tick update of a Frost glint: of every eight ticks, two show the particle
// in swapped colours (SPRITE_COLOR_RBG).
UNREAD_RESULT fdEffectUpdateFrostGlint(struct ORBITING_PARTICLE *particle)
{
    Sint32 phase = TickCount & 7;

    if (phase == 0)
    {
        fdActorSetSpriteColorModeStub((ACTOR *)particle, SPRITE_COLOR_RBG);
    }
    else if (phase == 2)
    {
        fdActorSetSpriteColorModeStub((ACTOR *)particle, SPRITE_COLOR_NORMAL);
    }
    RETURN_UNREAD(0);
}

// Per-tick update: shrinks by 1/16 a tick and is released at 1/16.
void fdEffectUpdateOrbitingParticleFade(ACTOR *particle)
{
    FIXED scale;

    if (particle != NULL)
    {
        scale             = particle->scaleX - toFIXED(1) / 16;
        particle->scaleY -= toFIXED(1) / 16;
        particle->scaleX  = scale;
        if (scale <= toFIXED(1) / 16)
            fdActorStartScriptStub(particle, FieldEffectReleaseScript);
    }
}

// Spirals anticlockwise at twice the ticks left in pixels, then fades.
void fdEffectUpdateOrbitingParticleLeft(ACTOR *particle)
{
    VECTOR3 pos;
    Sint16  life;
    Sint32  count;

    if (particle != NULL)
    {
        count                = (Uint16)particle->orbitTicks - 1;
        particle->orbitTicks = count;
        life                 = count;
        if (life != 0)
        {
            SET_POSITION(
                &pos, particle->targetX, particle->targetY, particle->targetZ);
            slVectorAddPolarOffset(life * toFIXED(2),
                                   particle->orbitAngle
                                       + life * (TRIG_TURN / 32),
                                   &pos);
            SET_ACTOR_POSITION(particle, pos.x, pos.y, pos.z);
        }
        else
        {
            particle->update =
                (OBJECT_UPDATE)fdEffectUpdateOrbitingParticleFade;
        }
    }
}

// Per-tick update: as fdEffectUpdateOrbitingParticleLeft, clockwise.
void fdEffectUpdateOrbitingParticleRight(ACTOR *particle)
{
    VECTOR3 pos;
    Sint16  life;
    Sint32  count;

    if (particle != NULL)
    {
        count                = (Uint16)particle->orbitTicks - 1;
        particle->orbitTicks = count;
        life                 = count;
        if (life != 0)
        {
            SET_POSITION(
                &pos, particle->targetX, particle->targetY, particle->targetZ);
            slVectorAddPolarOffset(life * toFIXED(2),
                                   particle->orbitAngle
                                       - life * (TRIG_TURN / 32),
                                   &pos);
            SET_ACTOR_POSITION(particle, pos.x, pos.y, pos.z);
        }
        else
        {
            particle->update =
                (OBJECT_UPDATE)fdEffectUpdateOrbitingParticleFade;
        }
    }
}

// Frost cast on a target. A target with a mode set takes only the snowflakes,
// and its flash and freezing are left to the scene.
void fdPsynergyFrostOnTarget(Sint32 unused)
{
    FIELD_EFFECT_STATE *effectState = RamHeapSlots->fieldEffectState;
    ACTOR              *target      = effectState->target;

    if (target != 0)
    {
        if (effectState->childMode != 0)
        {
            effectState->aimAhead = 1;
        }
        target->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
        fdPsynergyFrost();
    }
}

#define FROST_SNOWFLAKES 16 // circling the target

// FROST_SNOWFLAKES snowflakes, one every three ticks, spiral in on points 2 to
// 6 pixels round the Psynergy's position; a target then flashes white eight
// times, freezes (its animation 2, unless its option says otherwise), glints
// from then on, and the scene's Frost script runs.
void fdPsynergyFrost(void)
{
    VECTOR3             pos;
    FIELD_EFFECT_STATE *scene;
    ACTOR              *target;
    ACTOR              *particle;
    PENDING_CUE        *event;
    Sint32              i;

    scene  = RamHeapSlots->fieldEffectState;
    target = scene->target;
    fdPsynergyFadeToCastColor();
    slSoundPlayStub(SE_ICE);
    for (i = 0; i < FROST_SNOWFLAKES; i++)
    {
        particle = fdActorSpawn(SPRITE_SNOWFLAKE, 0, 0, 0);
        if (particle != NULL)
        {
            Uint32 scale;
            FIXED  distance;

            scale            = (slRandom() >> 1) + toFIXED(1) / 2;
            particle->scaleY = scale;
            particle->scaleX = scale;
            if ((slRandom() & 1) != 0)
                particle->update =
                    (OBJECT_UPDATE)fdEffectUpdateOrbitingParticleLeft;
            else
                particle->update =
                    (OBJECT_UPDATE)fdEffectUpdateOrbitingParticleRight;

            particle->facing     = slRandom();
            particle->orbitTicks = 60;
            particle->orbitAngle = slRandom();
            fdActorSetSpriteColorModeStub((ACTOR *)particle,
                                          SPRITE_COLOR_BLUE_TINT);

            SET_POSITION(&pos, scene->x, scene->y, scene->z);
            distance = (slRandom() << 2) + toFIXED(2);
            slVectorAddPolarOffset(distance, slRandom(), &pos);
            particle->targetX = pos.x;
            particle->targetY = pos.y;
            particle->targetZ = pos.z;
        }

        slSynch(3);
    }

    slSynch(10);
    slSoundPlayStub(SE_ICE);
    slSynch(50);

    if (target != NULL && scene->aimAhead == 0)
    {
        slSoundPlayStub(SE_POWER_UP);

        for (i = 0; i < 8; i++)
        {
            fdActorSetSpriteColorModeStub((ACTOR *)target, SPRITE_COLOR_WHITE);
            slSynch(1);
            fdActorSetSpriteColorModeStub((ACTOR *)target, SPRITE_COLOR_NORMAL);
            slSynch(4);
        }

        if (scene->sceneVariant == 0)
        {
            slSoundPlayStub(SE_SHIMMER);
            fdActorSelectAnimationStub(target, 2);
        }

        target->update = (OBJECT_UPDATE)fdEffectUpdateFrostGlint;
        event          = fdFindPsynergyCue(PSYNERGY_CUE(PSYNERGY_PHASE_ACTS),
                                  FIELD_PSYNERGY_FROST,
                                  fdSelectPsynergyTarget(FIELD_PSYNERGY_FROST));
        if (event != NULL)
            fdRunPsynergyScript(event, scene->casterId, scene->targetId);
        slSynch(20);
    }

    fdPsynergyFadeFromCastColor();
}
