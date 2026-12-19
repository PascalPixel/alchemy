// A Djinni's battle start and its joining the party, the field effect sprites'
// slots, and a Jupiter Djinni's light.

#include "../script_commands_internal.h"
#include "../djinni_effects.h"
#include "../psynergy_effects.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "field/emote.h"
#include "field/field.h"
#include "field/field_psynergy_state.h"
#include "field/field_state.h"
#include "field/sprite.h"
#include "flags.h"
#include "game/stubs.h"
#include "macros.h"

// fdDjinnResolvePending reads MainRoutineStateWork.pendingDjinni as a
// battle kind in bits 15..12 and a script or flag in bits 11..0.
#define DJINN_PENDING_KIND_MASK          0xf000
#define DJINN_PENDING_SCRIPT_MASK        0xfff
// A Djinni battle's script without DJINN_NO_HOP.
#define DJINN_PENDING_BATTLE_SCRIPT_MASK 0x7ff

#define DJINNI_AFTERIMAGES               8 // afterimages of the leaping Djinni

// The ticks a Jupiter Djinni's light widens, and later closes in over, so that
// it ends where it began; and the ticks it circles and drifts.
#define DJINNI_LIGHT_RADIUS_TICKS        60
#define DJINNI_LIGHT_CIRCLING_TICKS      40
#define DJINNI_LIGHT_DRIFTING_TICKS      40

// The states of a Jupiter Djinni's light particle, in order.
typedef enum DJINNI_LIGHT_STATE
{
    DJINNI_LIGHT_WIDENING = 0, // circles as its radius grows
    DJINNI_LIGHT_CIRCLING = 1,
    DJINNI_LIGHT_DRIFTING = 2, // its centre drifts toward the leader
    DJINNI_LIGHT_CLOSING  = 3, // circles as its radius shrinks
    DJINNI_LIGHT_DONE     = 4  // frees its slot
} DJINNI_LIGHT_STATE;

// Per-tick update: spins an actor 1/8 turn a tick.
void fdEffectAdvanceSpinAngle(ACTOR *actor)
{
    actor->facing += DEGtoANG(45);
}

// Per-tick update: halves the actor's distance to its watched actor along x, y
// and z.
void fdActorMoveHalfwayTowardTarget(ACTOR *actor)
{
    ACTOR *target   = (ACTOR *)actor->watchedActor;

    actor->x.fixed += (target->x.fixed - actor->x.fixed) / 2;
    {
        Sint32 pos      = actor->y.fixed;

        pos            += (target->y.fixed - pos) / 2;
        actor->y.fixed  = pos;
    }
    {
        FIXED pos       = actor->z.fixed;

        pos            += (target->z.fixed - pos) / 2;
        actor->z.fixed  = pos;
    }
}

// The sound of the Djinni's leap: SE_WHOOSH in the Japanese edition,
// SE_HIGH_JUMP from it.
#define LEAP_SOUND WHEN(DJINNI_LEAP_HIGH_JUMP_SOUND, SE_HIGH_JUMP, SE_WHOOSH)

// A Djinni's battle start: the Djinni (actor id) bounces twice, turns to face
// the leader with an anger vein over it, jumps three times where it stands,
// spinning and each time higher, then leaps 16 pixels at the leader trailing
// eight afterimages tinted for its element, and stops once it has come down
// within 20 pixels of the leader's height.
void fdDjinnRunBattleStartHop(Sint32 djinniId)
{
    ACTOR        *djinni;
    ACTOR        *leader;
    ACTOR        *copy;
    ACTOR        *prev;
    void         *sharedSprite;
    Sint32        direction;
    Sint32        back;
    Sint32        sprite;
    Sint32        tint;
    Sint32        i;
    UNUSED ACTOR *copies[DJINNI_AFTERIMAGES];

    djinni    = fdActorGetById(djinniId);
    leader    = fdActorGetById(MainRoutineStateWork.leaderActorId);
    direction = (leader->facing + DEGtoANG(45)) & TRIG_TURN * 3 / 4;
    fdScriptStart();
    slSynch(10);
    slSoundPlayStub(SE_NOTE_LOW);
    fdActorRunRepeatedMotion(djinniId, 1);
    slSoundPlayStub(SE_NOTE_HIGH);
    fdActorRunRepeatedMotion(djinniId, 1);
    slSynch(10);
    back = direction + DEGtoANG(180);
    fdActorFaceDirectionById(djinniId, back, 0);
    slSynch(10);
    djinni->facing = back;
    fdActorShowEmoteById(djinniId, EMOTE_IN_FRONT | EMOTE_ANGER_VEIN, 50);
    fdActorGetById(djinniId)->steeringFlags &= ~ACTOR_FACES_MOTION;
    djinni->motionFlags                      = ACTOR_FALLS;
    djinni->update = (OBJECT_UPDATE)fdEffectAdvanceSpinAngle;
#if DJINNI_SPIN_JUMP_SOUNDS
    slSoundPlayStub(SE_JUMP);
#endif
    djinni->gravity   = toFIXED(1) / 4;
    djinni->velocityY = toFIXED(9) / 2;
    slSynch(33);
    djinni->sprite->image.priority = 0;
#if DJINNI_SPIN_JUMP_SOUNDS
    slSoundPlayStub(SE_JUMP);
#endif
    djinni->velocityY = toFIXED(4.8);
    slSynch(35);
#if DJINNI_SPIN_JUMP_SOUNDS
    slSoundPlayStub(SE_JUMP);
#endif
    djinni->velocityY = toFIXED(4.9);
    slSynch(38);

    djinni->update = NULL;
    djinni->facing = back;
    // Afterimages of the same sprite at AFTERIMAGE_SCALE, each closing half the
    // distance to the one before it every tick, tinted by the Djinni's sprite.
    sprite         = djinni->sprite->entries[0]->animationId;
    tint           = SPRITE_COLOR_BLUE_TINT;
    if (sprite == SPRITE_VENUS_DJINNI)
        tint = SPRITE_COLOR_RBG;
    if (sprite == SPRITE_MARS_DJINNI)
        tint = SPRITE_COLOR_RED_TINT;
    // DEAD: tint is already SPRITE_COLOR_BLUE_TINT for SPRITE_MERCURY_DJINNI;
    // the ROM keeps the test and the store.
    if (sprite == SPRITE_MERCURY_DJINNI)
        tint = SPRITE_COLOR_BLUE_TINT;
    sharedSprite = NULL;
    prev         = djinni;
    for (i = 0; i < DJINNI_AFTERIMAGES; i++)
    {
        copy = fdActorCreateStub(
            sprite, djinni->x.fixed, djinni->y.fixed, djinni->z.fixed);
        // DEAD: nothing reads copies; the ROM keeps the store and its slot.
        copies[i] = copy;
        if (copy != NULL)
        {
            copy->scaleY                  = AFTERIMAGE_SCALE;
            copy->scaleX                  = AFTERIMAGE_SCALE;
            copy->motionFlags             = 0;
            copy->priorityFlags           = ACTOR_PRIORITY_UNDERFOOT;
            copy->steeringFlags          |= ACTOR_FACES_MOTION;
            copy->update                  = fdActorMoveHalfwayTowardTarget;
            copy->facing                  = djinni->facing;
            copy->sprite->image.priority  = 0;
            fdActorSetSpriteColorModeStub(copy, tint);
            fdActorSelectAnimationStub(copy, ANIM_STILL);
            fdActorSetSpriteFlagsStub(copy, 0);
            sharedSprite =
                fdSpriteShareVRAMCacheEntry(copy->sprite, sharedSprite);
            copy->watchedActor = (union FIELD_OBJECT *)prev;
            prev               = copy;
        }
    }

    djinni->speedLimit   = toFIXED(0.3);
    djinni->acceleration = toFIXED(0.3);
    fdActorSetTargetPosFromMagnitudeAngle(
        djinni, toFIXED(16), direction + DEGtoANG(180));
    slSoundPlayStub(LEAP_SOUND);
    fdActorJump(djinniId, 6, 5);
    slSynch(24);
    for (i = 0; i < 120; i++)
    {
        if (ABS(djinni->y.fixed - leader->y.fixed) < toFIXED(20))
            break;
        slSynch(1);
    }
    djinni->motionFlags = 0;
    djinni->velocityX   = 0;
    djinni->velocityZ   = 0;
    djinni->velocityY   = 0;
    djinni->targetX     = ACTOR_NO_TARGET;
    djinni->targetZ     = ACTOR_NO_TARGET;
    djinni->targetY     = ACTOR_NO_TARGET;
    fdActorSelectAnimationStub(djinni, ANIM_STILL);
    djinni->sprite->image.priority = 2;
#if DJINNI_HOP_RESTORES_GRAVITY
    djinni->gravity = toFIXED(1);
#endif
    fdScriptEnd();
}

// A Djinni joins. The element's last Djinni stands for the one of The Broken
// Seal's chosen for it (SCENE_STATE_CHOSEN_DJINN; none: nothing happens). While
// FLAG_DJINN_LESSON is set it joins the leader by its flag alone, otherwise the
// party member with the fewest; if it found one, the element's join effect
// plays at the actor (none for actor -1), the Djinni is added, and the actor's
// script slot is cleared (in every edition but the Japanese; the Japanese
// release leaves it set).
void fdDjinnJoinParty(Sint32 actor, Sint32 element, Sint32 djinni)
{
    Sint32 owner;

    if (djinni == DJINN_PER_ELEMENT - 1)
    {
        Sint32 recorded = SceneLocalState[element + SCENE_STATE_CHOSEN_DJINN];

        if (recorded == 0)
            return;
        djinni = recorded - 1;
    }
    if (slGameFlagGet(FLAG_DJINN_LESSON))
    {
        owner = MainRoutineStateWork.leaderActorId;
        slGameFlagSet(FLAG_DJINNI(element * DJINN_PER_ELEMENT + djinni));
    }
    else
    {
        owner = gmDjinnGiveToPartyStub(element, djinni);
    }
    if (owner < 0)
        return;
    fdScriptStart();
    if (actor != -1)
    {
        if (element == ELEMENT_VENUS)
            fdDjinnRunVenusJoinEffect(actor);
        else if (element == ELEMENT_MERCURY)
            fdDjinnRunMercuryJoinEffect(actor);
        else if (element == ELEMENT_MARS)
            fdDjinnRunMarsJoinEffect(actor);
        else if (element == ELEMENT_JUPITER)
            fdDjinnRunJupiterJoinEffect(actor);
    }
    fdWorldMapFreeze();
    mnDjinnShowJoinedMessageStub(owner, element, djinni);
    fdWorldMapReloadPendingAreaGraphics();
#if DJINNI_JOIN_CLEARS_ACTOR_SLOT
    FieldStateWork->actors[actor] = NULL;
#endif
    fdScriptEnd();
}

// Puts a Djinni's actor back where its battle started from: for a pending
// Djinni battle (pendingDjinni from DJINNI_BATTLE_SCRIPT_FIRST, one for each
// Djinni, FLAG_KEEP_PARTY_POSITION set, the battle over) the scene's actor
// placed for that Djinni (condition = its flag) goes back to its placement's
// position, or 32 pixels north of the leader when the script has DJINN_NO_HOP
// set, and stands. fdEngineRun calls it as it rebuilds the scene, only while a
// script is still pending after fdDjinnResolvePending's first call, that is
// after a won battle; the second call then makes this actor join the party.
void fdDjinnRestoreActorAfterBattle(void)
{
    MAIN_ROUTINE_STATE *party = &MainRoutineStateWork;
    Uint32              raw   = (Uint16)party->pendingDjinni;
    Sint32              flags = party->pendingDjinni & DJINN_PENDING_KIND_MASK;
    Uint32              scene = DJINN_PENDING_SCRIPT_MASK;
    Sint32              id;

    scene &= raw;
    if (slGameFlagGet(FLAG_KEEP_PARTY_POSITION) != 0 && flags == 0)
    {
        flags  = scene & DJINN_NO_HOP;
        scene &= DJINN_PENDING_BATTLE_SCRIPT_MASK;
        if (scene - DJINNI_BATTLE_SCRIPT_FIRST
                <= ELEMENT_COUNT * DJINN_PER_ELEMENT
            && party->engineResult > 0)
        {
            Sint32 *leaderId;

            for (id = ACTOR_FIRST_PLACED, leaderId = &party->leaderActorId;
                 id <= FIELD_ACTOR_COUNT - 1;
                 id++)
            {
                ACTOR_PLACE *placement =
                    (ACTOR_PLACE *)fdFindActorPlacement(id);
                ACTOR *actor;

                if (placement == NULL
                    || placement->condition - FLAG_DJINN_FIRST
                           != scene - DJINNI_BATTLE_SCRIPT_FIRST)
                    continue;
                actor = fdActorLookup(id);
                if (actor == NULL)
                    continue;
                if (flags == 0)
                {
                    actor->groundHeight = flags;
                    actor->motionFlags  = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
                    fdActorSetPosAndResetMotionStub(
                        actor, placement->x, placement->y, placement->z);
                }
                else
                {
                    ACTOR *leader = fdActorLookup(*leaderId);

                    fdActorSetPosAndResetMotionStub(actor,
                                                    leader->x.fixed,
                                                    leader->y.fixed,
                                                    leader->z.fixed
                                                        - toFIXED(32));
                }
                fdActorSelectAnimationStub(actor, ANIM_STAND);
            }
        }
    }
}

// Settles a pending Djinni battle as a scene loads, from the battle's result in
// engineResult (the enemies defeated, BATTLE_OUTCOME_FLED when the party fled,
// -1 when it lost), as The Broken Seal's; a mimic chest's script
// (CONDITION_FLAG_SET) falls through to the clear.
void fdDjinnResolvePending(Sint32 shown)
{
    MAIN_ROUTINE_STATE *state   = &MainRoutineStateWork;
    Sint16             *pending = &state->pendingDjinni;
    Sint32              kind    = *pending & DJINN_PENDING_KIND_MASK;
    Sint32              flag    = *pending & DJINN_PENDING_SCRIPT_MASK;

    if (shown == 0)
    {
        if (kind == 0)
        {
            flag &= DJINN_PENDING_BATTLE_SCRIPT_MASK;
            if (flag < DJINNI_BATTLE_SCRIPT_FIRST
                || flag > DJINNI_BATTLE_SCRIPT_FIRST
                              + ELEMENT_COUNT * DJINN_PER_ELEMENT)
                return;
            if (state->engineResult > 0
                && state->engineResult != BATTLE_OUTCOME_FLED)
                return;
            slGameFlagSet(
                flag - (DJINNI_BATTLE_SCRIPT_FIRST - FLAG_DJINN_HIDING_FIRST));
            *pending = kind;
            return;
        }
        else if (kind == CONDITION_FLAG_SET)
        {
            if (state->engineResult > 0
                && state->engineResult != BATTLE_OUTCOME_FLED)
                slGameFlagSet(flag);
        }
        else
            return;
    }
    else if (kind == 0)
    {
        flag &= DJINN_PENDING_BATTLE_SCRIPT_MASK;
        if (flag >= DJINNI_BATTLE_SCRIPT_FIRST
            && flag <= DJINNI_BATTLE_SCRIPT_FIRST
                           + ELEMENT_COUNT * DJINN_PER_ELEMENT)
        {
            flag &= DJINN_PENDING_BATTLE_SCRIPT_MASK;
            if (state->engineResult > 0)
            {
                Sint32 djinn   = flag - DJINNI_BATTLE_SCRIPT_FIRST;
                Sint32 element = djinn / DJINN_PER_ELEMENT;
                Sint32 index   = djinn % DJINN_PER_ELEMENT;
                Sint32 actor;

                for (actor = ACTOR_FIRST_PLACED; actor <= FIELD_ACTOR_COUNT - 1;
                     actor++)
                {
                    ACTOR_PLACE *found =
                        (ACTOR_PLACE *)fdFindActorPlacement(actor);
                    if (found != 0
                        && found->condition - FLAG_DJINN_FIRST
                               == flag - DJINNI_BATTLE_SCRIPT_FIRST)
                    {
                        slSynch(40);
                        fdDjinnJoinParty(actor, element, index);
                        break;
                    }
                }
            }
        }
    }
    MainRoutineStateWork.pendingDjinni = 0;
}

// Event: updates the field effect sprites.
void fdEffectUpdateAllSlots(void)
{
    FIELD_EFFECT_STATE *scene;
    Sint32              i;

    scene = RamHeapSlots->fieldEffectState;
    for (i = 0; i < (Sint32)ARRAY_COUNT(scene->particles); i++)
        fdParticleUpdate(&scene->particles[i]);
}

// Allocates and clears the field effect sprites (HEAP_SLOT_FIELD_EFFECT) and
// starts their update event.
void fdEffectInitSlots(void)
{
    void *state;

    state =
        slHeapSlotAllocate(HEAP_SLOT_FIELD_EFFECT, sizeof(FIELD_EFFECT_STATE));
    DMA_FILL32(0, state, sizeof(FIELD_EFFECT_STATE));
    slSetEvent(fdEffectUpdateAllSlots, EVENT_PASS_TICK);
}

// Stops the field effect sprites: removes their event, frees every slot still
// in use and releases their heap block, the field Psynergy's state with it.
void fdEffectReleaseSlots(void)
{
    FIELD_EFFECT_STATE *scene = RamHeapSlots->fieldEffectState;
    FIELD_PARTICLE     *slot;
    Sint32              i;

    slCloseEvent(fdEffectUpdateAllSlots);
    for (i = 0; i < (Sint32)ARRAY_COUNT(scene->particles); i++)
    {
        slot = &scene->particles[i];
        if (slot->active != 0)
            fdParticleFree(slot);
    }
    slHeapSlotRelease(HEAP_SLOT_FIELD_EFFECT);
    slSynch(1);
}

// Per-tick update of a joining Venus or Jupiter Djinni: spins it an eighth of a
// turn, as fdEffectAdvanceSpinAngle does.
void fdDjinnAdvanceSpinAngle(ACTOR *djinni)
{
    djinni->facing += DEGtoANG(45);
}

// Field effect sprite callback of a Jupiter Djinni's light particles: each
// circles its centre while it widens, circles, drifts toward a point 20 pixels
// over the leader and closes in, and is freed. It turns 1/32 turn a tick
// throughout, and its radius grows, then shrinks, by 1 pixel a tick. The slot's
// origin is the centre, in screen coordinates (fdCameraWorldToScreen).
void fdEffectRunAngledApproachPhases(FIELD_PARTICLE *particle)
{
    ACTOR  *target;
    VECTOR3 pos;

    target = fdActorGetById(MainRoutineStateWork.leaderActorId);
    if (particle->state == DJINNI_LIGHT_WIDENING)
    {
        particle->orbitRadius += 1;
        particle->orbitAngle  += 1;
        if ((Sint16)particle->age == DJINNI_LIGHT_RADIUS_TICKS)
        {
            particle->age    = 0;
            particle->state += 1;
        }
    }
    else if (particle->state == DJINNI_LIGHT_CIRCLING)
    {
        particle->orbitAngle += 1;
        if ((Sint16)particle->age == DJINNI_LIGHT_CIRCLING_TICKS)
        {
            particle->age    = 0;
            particle->state += 1;
        }
    }
    else if (particle->state == DJINNI_LIGHT_DRIFTING)
    {
        particle->orbitAngle += 1;
        SET_POSITION(&pos,
                     target->x.fixed,
                     target->y.fixed + toFIXED(20),
                     target->z.fixed);
        // The centre moves 1/8 of the way to the leader's screen point a tick.
        fdCameraWorldToScreen(&pos);
        particle->originX += (pos.x - particle->originX) / 8;
        particle->originZ += (pos.z - particle->originZ) / 8;
        if ((Sint16)particle->age == DJINNI_LIGHT_DRIFTING_TICKS)
        {
            particle->age    = 0;
            particle->state += 1;
        }
    }
    else if (particle->state == DJINNI_LIGHT_CLOSING)
    {
        particle->orbitRadius -= 1;
        particle->orbitAngle  += 1;
        if ((Sint16)particle->age == DJINNI_LIGHT_RADIUS_TICKS)
        {
            particle->age    = 0;
            particle->state += 1;
        }
    }
    else if (particle->state == DJINNI_LIGHT_DONE)
    {
        fdParticleFree(particle);
    }
    pos.x = particle->originX;
    pos.z = particle->originZ;
    slVectorAddPolarOffset(toFIXED(particle->orbitRadius),
                           particle->orbitAngle * (TRIG_TURN / 32),
                           &pos);
    particle->x = pos.x;
    particle->z = pos.z;
}
