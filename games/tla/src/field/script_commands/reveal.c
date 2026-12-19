#include "../script_commands_internal.h"
#include "battle/battle.h"
#include "field/field.h"
#include "field/field_engine.h"
#include "field/field_engine_script.h"
#include "field/field_psynergy_state.h"
#include "field/field_state.h"
#include "game/game.h"
#include "graphics/display_transition.h"
#include "graphics/palette_buffers.h"

// Reveal's colour for the rocks it shows (sprite 200), given at its start and
// taken back at its end. Only the loop over the actors is left; value goes
// unused.
void fdActorSetRevealSpriteColor(Sint32 value)
{
    ACTOR *actors = RamHeapSlots->actors;
    Sint32 i;

    // DEAD: The Broken Seal's loop over the actors with what it did to a rock's
    // sprite gone, so its tests do nothing; the ROM keeps its count and its
    // branch.
    for (i = 0; i < ACTOR_COUNT; i++)
    {
        ACTOR *actor = &actors[i];

        if (actor->script != NULL)
        {
            Uint8 kind = actor->spriteStorageKind;

            if (kind == ACTOR_SPRITE_ONE)
            {
            }
        }
    }
}

// How far the leader may walk from where Reveal was cast, in screen pixels up
// and down; sideways x counts at about 0.82 of itself, so the edge is an
// ellipse about 73 pixels to either side.
#define REVEAL_RADIUS 60

// As The Broken Seal's, with this game's offsets: counts the timer down and,
// once the leader is REVEAL_RADIUS from the centre or the timer has run out,
// requests the effect's end.
void fdPsynergyWatchLeaderDistance(void)
{
    FIELD_STATE *state;
    ACTOR       *actor;
    FIXED        distanceX;
    Sint32       distanceZ;

    state = FieldStateWork;
    actor = fdActorLookup(MainRoutineStateWork.leaderActorId);
    if (state->effectTimerRunning != 0)
    {
        if (state->revealFrame != 0)
            state->revealFrame--;
    }

    // In screen pixels: y is z less the height.
    distanceX = slMulFX(state->revealCenterX - actor->x.fixed / toFIXED(1),
                        toFIXED(0.81649));
    distanceZ =
        state->revealCenterY - (actor->z.fixed - actor->y.fixed) / toFIXED(1);
    if (distanceX * distanceX + distanceZ * distanceZ
            >= REVEAL_RADIUS * REVEAL_RADIUS
        || state->revealFrame == 0)
    {
        // Raise Reveal as a Psynergy request that pays no PP (ACT_PACKED |
        // ABILITY_REVEAL), which runs its ending scripts.
        Uint16 *slot    = (Uint16 *)&state->psynergy;
        Uint32  request = ABILITY_REVEAL | ACT_PACKED;

        *slot           = request;
    }
}

#define REVEAL_TICKS 600 // ten seconds of Reveal

// Reveal: open a circle of the transition on the caster, wash the screen plain,
// run the Reveal script that matches, then show the markers nearby and watch
// how far the leader walks.
void fdPsynergyReveal(void)
{
    FIELD_EFFECT_STATE      *scene = RamHeapSlots->fieldEffectState;
    FIELD_STATE             *event;
    SCREEN_TRANSITION_STATE *state;
    ACTOR                   *caster;
    void                    *pending;
    Sint32                   frame;

    fdActorSetRevealSpriteColor(6);
    event = RamHeapSlots->fieldState;
    fdScreenTransitionStartWindowHeld(FIELD_PSYNERGY_REVEAL);
    state          = RamHeapSlots->screenTransition;
    caster         = scene->caster;
    state->centerX = caster->x.fixed;
    state->centerY = caster->z.fixed - caster->y.fixed;
    fdPaletteFadeSetSource(toFIXED(1), 0);
    fdPaletteFadeSetTarget(PALETTE_TINT_GRAYSCALE, 1);
    fdPaletteFadeStartInterpolation(1);
    event->revealActive = 0;
    slSynch(1);

    pending = fdFindPsynergyCue(PSYNERGY_CUE(PSYNERGY_PHASE_ACTS),
                                FIELD_PSYNERGY_REVEAL,
                                fdSelectPsynergyTarget(FIELD_PSYNERGY_REVEAL));
    if (pending != 0)
        fdRunPsynergyScript(pending, scene->casterId, scene->targetId);
    slSoundPlayStub(SE_PSYNERGY_SPARKLE);
    IO_WRITE8(1, &event->revealActive);
    event->revealCenterX      = state->centerX / toFIXED(1);
    event->revealCenterY      = state->centerY / toFIXED(1);
    event->revealFrame        = REVEAL_TICKS;
    event->effectTimerRunning = 1;
    fdEffectSpawnRevealMarkers();
    for (frame = 0; frame <= 18; frame++)
    {
        slSynch(1);
        state->value = frame;
    }
    if ((Sint8)scene->mode == 0)
        slSetEvent(fdPsynergyWatchLeaderDistance, EVENT_PASS_TICK);
}

// Ends Reveal if it is running: stops its watch, brings the colours back from
// black over 30 ticks and runs the scene's PSYNERGY_PHASE_FADES script.
void fdPsynergyEndReveal(void)
{
    FIELD_EFFECT_STATE      *scene = RamHeapSlots->fieldEffectState;
    SCREEN_TRANSITION_STATE *state = RamHeapSlots->screenTransition;
    FIELD_STATE             *event = RamHeapSlots->fieldState;
    void                    *pending;

    if (event->revealActive != 0)
    {
        slSoundPlayStub(SE_MAP_TRANSITION);
        slCloseEvent(fdPsynergyWatchLeaderDistance);
        event->revealActive = 0;
        event->revealFrame  = 0;
        fdActorSetRevealSpriteColor(0);
        fdPaletteFadeSetTarget(toFIXED(1), 1);
        fdPaletteFadeStartInterpolation(1);
        fdPaletteFadeSetSource(0, 0);
        fdPaletteFadeSetTarget(toFIXED(1), 0);
        fdPaletteFadeStartInterpolation(30);
        slSynch(1);
        pending =
            fdFindPsynergyCue(PSYNERGY_CUE(PSYNERGY_PHASE_FADES),
                              FIELD_PSYNERGY_REVEAL,
                              fdSelectPsynergyTarget(FIELD_PSYNERGY_REVEAL));
        if (pending != NULL)
            fdRunPsynergyScript(pending, scene->casterId, scene->targetId);
        if (scene->sceneVariant == 0)
        {
            state->nextMode = 0;
            state->duration = 1;
            state->step     = 1;
            slSynch(10);
        }
    }
}
