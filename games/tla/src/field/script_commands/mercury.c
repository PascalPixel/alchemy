// A Mercury Djinni joining the party.

#include "../script_commands_internal.h"
#include "../djinni_effects.h"
#include "../psynergy_effects.h"
#include "battle/battle.h"
#include "field/field_psynergy_state.h"
#include "field/scene_tables.h"
#include "field/sprite.h"
#include "graphics/palette_buffers.h"
#include "macros.h"
#include "shop/stubs.h"

#define MERCURY_AFTERIMAGE_MAX 8  // afterimages of the rising Djinni
#define MERCURY_RISE_TICKS     15 // ticks the Djinni rises, 8 pixels each

// Moves the actor halfway to the actor it watches; a copy of
// fdActorMoveHalfwayTowardTarget.
void fdActorMoveHalfwayTowardTargetCopy(ACTOR *actor)
{
    ACTOR *target   = (ACTOR *)actor->watchedActor;

    actor->x.fixed += (target->x.fixed - actor->x.fixed) / 2;
    actor->y.fixed += (target->y.fixed - actor->y.fixed) / 2;
    actor->z.fixed += (target->z.fixed - actor->z.fixed) / 2;
}

// A Mercury Djinni joins the party: the screen is tinted blue, the Djinni
// bounces twice and hops three times ever higher, then rises 120 pixels out of
// sight trailing eight afterimages; the leader turns to the camera and raises
// its arms, and droplets fall about it.
void fdDjinnRunMercuryJoinEffect(Sint32 djinniId)
{
    ACTOR              *djinni;
    ACTOR              *copy;
    ACTOR              *prev;
    SPR                *sharedSprite;
    FIELD_EFFECT_STATE *effectState;
    ACTOR             **cursor;
    ACTOR             **list;
    FIELD_PARTICLE     *effect;
    Sint32              sprite;
    Sint32              i;
    Sint32              sharedEntry;
    ACTOR              *copies[MERCURY_AFTERIMAGE_MAX];
    VECTOR3             pos;

    djinni = fdActorGetById(djinniId);
    if (djinni == NULL)
        return;

    fdEffectInitSlots();
    effectState = RamHeapSlots->fieldEffectState;
    mnShopSaveAndTintFieldPaletteStub(PALETTE_TINT_CUSTOM | RGB(4, 4, 16));
    slSynch(30);
    // Unpause the Djinni, so its script and motion run.
    djinni->paused = 0;
    slSoundPlayStub(SE_NOTE_LOW);
    fdActorRunRepeatedMotion(djinniId, 1);
    slSoundPlayStub(SE_NOTE_HIGH);
    fdActorRunRepeatedMotion(djinniId, 1);
    slSynch(20);

    // Three hops, at 3, 5 and 7 pixels a tick.
    slSoundPlayStub(SE_JUMP);
    fdActorJump(djinniId, 3, 14);
    slSoundPlayStub(SE_JUMP);
    fdActorJump(djinniId, 5, 16);
    slSoundPlayStub(SE_JUMP);
    fdActorJump(djinniId, 7, 18);
    slSynch(20);

    // MERCURY_AFTERIMAGE_MAX afterimages of the same sprite at 15/16 size, each
    // closing half the distance to the one before it every tick, sharing one
    // VRAM cache entry, as in fdDjinnRunBattleStartHop.
    sprite       = ((SPR *)djinni->sprite)->entries[0]->animationId;
    sharedSprite = NULL;
    prev         = djinni;
    cursor       = copies;
    for (i = 0; i < MERCURY_AFTERIMAGE_MAX; i++)
    {
        copy = fdActorCreateStub(
            sprite, djinni->x.fixed, djinni->y.fixed, djinni->z.fixed);
        *cursor++ = copy;
        if (copy != NULL)
        {
            copy->scaleY         = AFTERIMAGE_SCALE;
            copy->scaleX         = AFTERIMAGE_SCALE;
            copy->motionFlags    = 0;
            copy->priorityFlags  = ACTOR_PRIORITY_UNDERFOOT;
            copy->steeringFlags |= ACTOR_FACES_MOTION;
            copy->update = (OBJECT_UPDATE)fdActorMoveHalfwayTowardTargetCopy;
            copy->facing = djinni->facing;
            fdActorSetSpriteColorModeStub(copy, SPRITE_COLOR_BLUE_TINT);
            fdActorSelectAnimationStub(copy, ANIM_STILL);
            fdActorSetSpriteFlagsStub(copy, 0);
            sharedSprite =
                fdSpriteShareVRAMCacheEntry(copy->sprite, sharedSprite);
            copy->watchedActor = (union FIELD_OBJECT *)prev;
            prev               = copy;
        }
    }

    sharedEntry = sharedSprite->slot;
    slSoundPlayStub(SE_HIGH_JUMP);
    djinni->motionFlags = 0;
    for (i = 0; i < MERCURY_RISE_TICKS; i++)
    {
        djinni->y.fixed += toFIXED(8);
        slSynch(1);
    }
    fdActorReleaseStub(djinni);
    list = copies;
    for (i = 0; i < MERCURY_AFTERIMAGE_MAX; i++)
        fdActorReleaseStub((*list++));
    if (sharedEntry != VRAM_CACHE_ENTRY_COUNT)
        slVRAMCacheFreeEntry(sharedEntry);
    slSynch(10);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_SOUTH, 0);
    slSynch(20);
    fdActorSelectAnimationStub(
        fdActorGetById(MainRoutineStateWork.leaderActorId),
        ANIM_LEADER_ARMS_RAISED);
    slSynch(20);

    // The droplets (SPRITE_DROPLET), one a tick, from where the Djinni was on
    // screen (fdEffectUpdateRandomTargetParticle moves them).
    SET_POSITION(&pos, djinni->x.fixed, djinni->y.fixed, djinni->z.fixed);
    fdCameraWorldToScreen(&pos);

    effect = effectState->particles;
    for (i = 0; i < (Sint32)ARRAY_COUNT(effectState->particles); i++)
    {
        fdParticleInit(effect, SPRITE_DROPLET, pos.x, pos.z);
        fdParticleSetCallback(effect,
                              (void *)fdEffectUpdateRandomTargetParticle);
        // SPRITE_DROPLET has two animations and no twinkle, so the droplet
        // keeps its first (fdSpriteStartAnimation passes over a number past the
        // sheet's).
        fdParticleSetAnimation(effect, ANIM_PARTICLE_TWINKLE);
        fdSpriteSetAnimationColorModesStub(effect->sprite,
                                           SPRITE_COLOR_BLUE_TINT);
        slSynch(1);
        effect++;
    }

    // After 120 ticks every droplet still in use takes its last fall.
    slSynch(120);
    for (i = 0; i < PSYNERGY_EFFECT_SLOT_COUNT; i++)
    {
        if (effectState->particles[i].active)
            effectState->particles[i].state = MERCURY_DROPLET_LAST_FALL;
    }

    slSynch(50);
    mnShopRestoreFieldPaletteStub();
    fdEffectReleaseSlots();
}
