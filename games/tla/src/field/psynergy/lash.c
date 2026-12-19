// Lash: tying and untying ropes between posts.

#include "../field_psynergy_internal.h"
#include "macros.h"
#include "battle/battle.h"
#include "field/field_state.h"
#include "field/script.h"

void fdRopeGetEndNodePos(Sint32 target, VECTOR3 *pos);

// The stages of Lash's hand on a rope (SCATTER_STATE.phase).
typedef enum LASH_PHASE
{
    LASH_HAND_SHAKES = 0, // trembling over the rope's end
    LASH_HAND_STILL  = 1,
    LASH_HAND_PULLS  = 2, // on the rope's end until the rope is tied
    LASH_HAND_RISES  = 3,
    LASH_HAND_GONE   = 4  // its sparkles die away
} LASH_PHASE;

// Each tick of Lash on a rope: the hand trembles, takes the rope's end and
// rises away, scattering sparkles all the while.
void fdPsynergyUpdateLash(void)
{
    SCATTER_STATE      *state = (SCATTER_STATE *)RamHeapSlots->battleEffect;
    FIELD_EFFECT_STATE *scene = RamHeapSlots->fieldEffectState;
    FIELD_STATE        *field = RamHeapSlots->fieldState;
    ACTOR              *actor = state->actor;
    VECTOR3             pos;
    EFFECT_SPR         *sprite;
    FIELD_PSYNERGY_PARTICLE *particle;
    Sint32                   i;

    state->flash = 0;
    for (i = 0; i < state->spawnCount; i++)
    {
        FIXED  distance;
        Sint32 speed;

        particle = &state->particles[state->next];
        SET_POSITION(particle, actor->x.fixed, actor->y.fixed, actor->z.fixed);
        distance = slRandom() * 12 + toFIXED(4);
        slVectorAddPolarOffset(distance, slRandom(), particle);
        particle->velocityX = 0;
        particle->velocityY = toFIXED(2) - slRandom() * 2;
        particle->velocityZ = 0;
        speed               = slRandom() + toFIXED(3) / 2;
        slVectorAddPolarOffset(speed, slRandom(), &particle->velocityX);
        particle->timer = 0;
        state->next++;
        state->next &= SCATTER_PARTICLE_COUNT - 1;
    }

    for (i = 0, particle = state->particles; i < SCATTER_PARTICLE_COUNT;
         i++, particle++)
    {
        Sint32 timer = particle->timer;

        if (timer >= 0)
        {
            sprite = &state->sprites[i];
            if (i & 1)
                sprite->oam.index = state->tileA + (timer & 3) * 2;
            else
                sprite->oam.index = state->tileB + (timer & 3) * 2;
            fdEffectSpriteDrawAtWorldPos(sprite, particle);
            fdAdvanceWithGravity3D(&particle->x, 63, -(toFIXED(5) / 64));
            if (++particle->timer == 32)
                particle->timer = -1;
        }
    }

    switch (state->phase)
    {
        case LASH_HAND_SHAKES:
        {
            Sint32 left  = slRandom();
            Sint32 right = slRandom();
            Sint32 up, down;

            pos.x = scene->x + left * 3 - right * 3;
            up    = slRandom();
            down  = slRandom();
            pos.y = scene->y + up * 3 - down * 3;
            pos.z = scene->z;
            fdActorSetPosAndResetMotionStub(actor, pos.x, pos.y, pos.z);
            if (state->timer == 20)
            {
                state->phase++;
                state->timer = -1;
            }
            break;
        }
        case LASH_HAND_STILL:
            fdActorSetPosAndResetMotionStub(
                actor, scene->x, scene->y, scene->z);
            if (state->timer == 6)
            {
                state->phase++;
                state->timer = -1;
            }
            break;
        case LASH_HAND_PULLS:
            if (state->timer == 0)
                state->flash = 1;
            fdRopeGetEndNodePos(field->targetX, &pos);
            SET_ACTOR_POSITION(actor, pos.x, pos.y - toFIXED(4), pos.z);
            if (state->hit != 0)
            {
                state->phase++;
                state->timer = -1;
            }
            if (state->timer == 90)
            {
                state->phase++;
                state->timer = -1;
            }
            break;
        case LASH_HAND_RISES:
            fdActorSelectAnimationStub(actor, 3);
            state->spawnCount  = 3;
            actor->y.fixed    += state->timer * toFIXED(2);
            if (state->timer == 10)
            {
                state->phase++;
                state->timer = -1;
            }
            break;
        case LASH_HAND_GONE:
            actor->scaleX     = 0;
            state->spawnCount = 0;
            if (state->timer == 30)
                state->phase = FIELD_PSYNERGY_FINISHED;
            break;
    }
    state->timer++;
}

// Lash cast on a rope: finds the rope's two ends (fdRopeFindById); with none,
// Lash runs as if cast on nothing, else the field state keeps the rope and its
// ends. Then runs fdPsynergyLash.
void fdPsynergyLashOnTarget(Sint32 rope)
{
    FIELD_STATE        *field = RamHeapSlots->fieldState;
    FIELD_EFFECT_STATE *state = RamHeapSlots->fieldEffectState;
    Sint32              second;
    Sint32              first;

    if (fdRopeFindById(rope, &first, &second))
    {
        state->aimAhead = 1;
    }
    else
    {
        field->targetY = rope;
        field->targetZ = first;
        field->targetX = second;
    }
    fdPsynergyLash();
}

// The ticks Lash's hand comes down, 2 pixels a tick, and the sparkles it bursts
// into with no target.
#define LASH_FALL_TICKS 16
#define LASH_SPARKLES   16

// Lash: a hand forms over the spot and comes down on it. With no target it
// bursts into sparkles; cast on a rope's end it whips out and ties the rope
// (fdRopeLash) at the script's target.
void fdPsynergyLash(void)
{
    SCATTER_STATE *state =
        slHeapSlotAllocate(HEAP_SLOT_BATTLE_EFFECT, sizeof(SCATTER_STATE));
    FIELD_EFFECT_STATE      *scene  = RamHeapSlots->fieldEffectState;
    FIELD_STATE             *field  = RamHeapSlots->fieldState;
    ACTOR                   *caster = scene->caster;
    ACTOR                   *actor;
    EFFECT_SPR              *sprite;
    FIELD_PSYNERGY_PARTICLE *particle;
    Sint32                   slotA;
    Sint32                   slotB;
    Sint32                   tileA;
    Sint32                   i;

    if (scene->target != 0)
    {
        scene->y += toFIXED(4);
        scene->z += toFIXED(4);
    }
    fdPsynergyFadeToCastColor();
    actor = fdActorSpawn(SPRITE_LASH_HAND, 0, 0, 0);
    if (actor != 0)
    {
        actor->facing      = caster->facing;
        actor->motionFlags = 0;
        if (caster->priorityFlags & ACTOR_PRIORITY_IGNORES_RISES)
            actor->priorityFlags |= ACTOR_PRIORITY_IGNORES_RISES;
        fdActorSelectAnimationStub(actor, 0);
        slSoundPlayStub(SE_ITEM_BREAK);
        slDecompressTaggedLZ(slResourceGetTableEntry(RESOURCE_SPARKLE_FADE),
                             state);
        slotA        = slVRAMCacheFindFreeEntry();
        tileA        = slVRAMCacheLoad(slotA, 256, state);
        state->tileA = tileA;
        slDecompressTaggedLZ(
            slResourceGetTableEntry(RESOURCE_STAR_SPARKLE_FADE), state);
        slotB        = slVRAMCacheFindFreeEntry();
        state->tileB = slVRAMCacheLoad(slotB, 256, state);

        particle     = state->particles;
        sprite       = state->sprites;
        for (i = 0; i < SCATTER_PARTICLE_COUNT; i++)
        {
            fdEffectSpriteInit(sprite, 4, 4, 0, tileA);
            sprite->depth         = EFFECT_SPRITE_FRONT_DEPTH;
            sprite->oam.priority  = 0;
            sprite->oam.fullColor = 1;
            sprite->oam.palette   = 0;
            SET_POSITION(
                particle, actor->x.fixed, actor->y.fixed, actor->z.fixed);
            slVectorAddPolarOffset(toFIXED(12), slRandom(), particle);
            particle->timer = -1;
            sprite++;
            particle++;
        }

        fdPsynergyGrowFromCaster(
            actor, scene->x, scene->y + toFIXED(32), scene->z);
        fdActorSelectAnimationStub(actor, 1);
        slSynch(10);
        for (i = 0; i < LASH_FALL_TICKS; i++)
        {
            actor->y.fixed += -toFIXED(2);
            slSynch(1);
        }
        slSoundPlayStub(SE_WATER);
        if (scene->aimAhead != 0)
        {
            for (i = 0; i < LASH_SPARKLES; i++)
                fdBattleEffectSpawnScatterParticle(
                    actor->x.fixed, actor->y.fixed, actor->z.fixed);
            slSynch(1);
        }
        else
        {
            slSynch(6);
            state->actor      = actor;
            state->phase      = LASH_HAND_SHAKES;
            state->timer      = 0;
            state->next       = 0;
            state->spawnCount = 1;
            state->hit        = 0;
            slSetEvent(fdPsynergyUpdateLash, EVENT_PASS_TICK);
            while (state->phase != FIELD_PSYNERGY_FINISHED)
            {
                if (state->flash == 1)
                {
                    slSoundPlayStub(SE_LASH);
                    fdRopeLash(field->targetX, field->targetY, field->targetZ);
                    state->hit = 1;
                    slSoundPlayStub(SOUND_FADE_OUT_EXIT_SE);
                }
                slSynch(1);
            }
            slCloseEvent(fdPsynergyUpdateLash);
        }
        slVRAMCacheFreeEntry(slotA);
        slVRAMCacheFreeEntry(slotB);
        fdActorReleaseStub(actor);
    }
    fdPsynergyFadeFromCastColor();
    slHeapSlotRelease(HEAP_SLOT_BATTLE_EFFECT);
}
