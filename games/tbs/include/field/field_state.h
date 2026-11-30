#ifndef ALCHEMY_FIELD_STATE_H
#define ALCHEMY_FIELD_STATE_H

// FIELD_STATE, the running scene's state, with its treasure spots and the raised cues the field
// engine handles itself.

#include "edition.h"
#include "fixed_math.h"
#include "static_assert.h"
#include "types.h"
#include "system/globals.h"

struct ACTOR_PLACE;
struct CUE;
struct ACTOR;
struct MAP_GRID_METATILE;
struct WINDOW;

// The actor ids FIELD_STATE.actors maps (ACTOR_ID): the party's eight characters, then the actors a
// scene places.
#define ACTOR_ID_COUNT 66

// A treasure spot placed as an actor: a chest or a Psynergy Stone.
typedef struct TREASURE_SPOT
{
    struct ACTOR *actor;  // the actor placed for it
    Uint8         id;     // the subject of its cue (TREASURE_SPOT_FIRST_ID on)
    Uint8         unused; // cleared with the slot
    Uint8         column; // its 16-pixel metatile
    Uint8         row;    // its 16-pixel metatile
} TREASURE_SPOT;

STATIC_ASSERT(sizeof(TREASURE_SPOT) == 8);
STATIC_ASSERT(offsetof(TREASURE_SPOT, id) == 4);
STATIC_ASSERT(offsetof(TREASURE_SPOT, column) == 6);
STATIC_ASSERT(offsetof(TREASURE_SPOT, row) == 7);

// The values of FIELD_STATE.raisedCue that the field engine handles itself, rather than passing
// them to the scene (fdRunRaisedCue).
typedef enum FIELD_RAISED_CUE
{
    // Party members fell to poison or hazardous ground this step.
    FIELD_RAISED_CUE_PARTY_FELL     = -1,
    // R on the world map: the map screen (fdMapScreenShow).
    FIELD_RAISED_CUE_MAP_SCREEN     = -888,
    // L on the world map: the view zooms out while L is held (fdWorldMapZoomOutWhileLHeld).
    FIELD_RAISED_CUE_WORLD_MAP_ZOOM = -889
} FIELD_RAISED_CUE;

// How long a map's screen transition takes, in ticks, unless a script or scene sets another length.
#define MAP_TRANSITION_TICKS            16
// The ticks Reveal lasts once cast, ten seconds (FIELD_STATE.revealFrame).
#define REVEAL_TICKS                    600

// A field Psynergy for FIELD_STATE.psynergy: the unit who uses it, in bits 10 to 13, and the
// Psynergy, in bits 0 to 9 (fdUsePsynergy).
#define FIELD_PSYNERGY(unit, abilityId) ((unit) << 10 | (abilityId))

// A field scene's state: fdEngineRun allocates it in heap slot HEAP_SLOT_FIELD, zeroes it and frees
// it on the way out, and the field engine, the script commands and the scene overlays all reach it
// through FieldStateWork.
typedef struct FIELD_STATE
{
    // The actor placement tables placed so far, recorded by fdScriptSpawnActorPlacements.
    struct ACTOR_PLACE       *tables[4];
    // The scene's cue table.
    const struct CUE         *cues;
    // The actors by actor id: 0 to 7 the party's characters, 8 on the placed actors.
    struct ACTOR             *actors[ACTOR_ID_COUNT];
    // The map's treasure spots (TREASURE_SPOT_MAX).
    TREASURE_SPOT             treasureSpots[10];
    // The twelve requests: each nonzero value asks the field engine for one thing; fdClearRequests
    // clears them and fdCountRequests sums them.

    // A step cue (1 to 239) for fdRunStepCueOrExit.
    Sint16                    stepCue;
    // A metatile behavior (252 to 254) for fdRunPushMetatile.
    Sint16                    pushMetatile;
    // The exit taken, which ends the scene.
    Sint16                    exit;
    // Open the field menu.
    Sint16                    fieldMenu;
    // The A button: a talk, an examine or the field menu, by what is ahead.
    Sint16                    aButton;
    // The Start button: open the Pause menu.
    Sint16                    pauseMenu;
    // An actor's talk cue, as actor id | 0x1000.
    Uint16                    talk;
    // A metatile's metatile behavior, for fdExamineMetatile.
    Sint16                    examineMetatile;
    // The formation of a random encounter.
    Sint16                    encounter;
    // A field Psynergy to use, as FIELD_PSYNERGY makes it.
    Sint16                    psynergy;
    // An item to use, packed as fdUseItem reads it.
    Sint16                    item;
    // A raised cue's number for fdRunRaisedCue, or an enum FIELD_RAISED_CUE.
    Sint16                    raisedCue;
    // The characters who fell this step.
    Sint16                    fallenCount;
    // 0 when the whole party fell.
    Sint16                    survivorCount;
    // The characters who fell, from the active party.
    Sint16                    fallenOwners[9];
    // The inventory slot fdUseItem receives.
    Sint16                    itemSlot;
    // Ticks the leader has pushed against something, counted by the player controls; step cues and
    // push metatiles need more than 12.
    Sint16                    blockedSteps;
    // An ACTOR_SYSTEM_MODE.
    Sint16                    mode;
    // Encounter zone for each kind of ground.
    Uint8                     encounterZones[8];
    // Randomized distance adjustment between battles.
    Sint32                    encounterBias;
    // Encounter steps before a battle; toFIXED(16).
    FIXED                     encounterThreshold;
    // Scales the leader's speed into walkingDistance, in 16.16 fixed point: toFIXED(1) / 160 on
    // entry, 0 in a town.
    FIXED                     walkingDistanceScale;
    // Distance walked toward the next toFIXED(1), at which the party regains PP, Djinn recover and
    // poison hurts (fdUpdateWalking).
    FIXED                     walkingDistance;
    // The metatile the leader last stepped onto.
    struct MAP_GRID_METATILE *currentMetatile;
    // The metatile before it.
    struct MAP_GRID_METATILE *prevMetatile;
    // SCENE_TRANSITION(style, variant); (1, 0) on entry.
    Sint32                    transition;
    Uint16                    unused;
    // Set once the opening transition has started.
    Uint16                    transitionActive;
    // Ticks; MAP_TRANSITION_TICKS on entry and at each script.
    Sint32                    transitionFrame;
    // Debug: skip timed script waits and actor messages.
    Sint32                    fastForward;
    Uint8                     unusedAfterFastForward[8];
    // The next message, advanced as each window opens.
    Sint16                    msg;
    // Set to 0xffff by fdScriptStart at each script; nothing reads it.
    Uint16                    unusedAfterMsg;
    // Both set to -1 by fdScriptStart at each script; nothing reads them.
    Sint16                    unusedBeforeCamera[2];
    // The actor the map view follows, which has no actor id.
    struct ACTOR             *camera;
    Uint8                     unusedAfterCamera[16];
    // The actor speaking; the leader at each script.
    Sint32                    speaker;
    // The open message window, 0 for none.
    Sint32                    msgWindow;
    // The speaker's portrait window.
    Sint32                    sideWindow;
    // The leader's two-row actor placement table (its row and an end row), which
    // fdActorResetForLeader builds through its offset.
    Uint8                     leaderPlacements[48];
    // The area name notice's window (mnAreaNameWindowShow); it may since have closed.
    struct WINDOW            *areaNameWindow;
    // Ticks left to show the area name.
    Uint16                    areaNameCountdown;
    // The palette a field Psynergy's tint fades back to, as a palette fade's target (BG half, then
    // sprite half), saved as the tint starts.
    Uint16                    savedFadeTarget[448 * 3];
    // Set while a raised or step cue runs; fdScriptStart then resets the effect counter.
    Uint16                    busy;
    // Nonzero while Reveal is active.
    Sint16                    revealActive;
    // The ticks Reveal has left, REVEAL_TICKS as cast.
    Sint16                    revealFrame;
    // Where Reveal was cast, in pixels.
    Sint16                    revealCenterX;
    Sint16                    revealCenterY;
    // Nonzero lets the Reveal countdown advance; menus and other effects pause it.
    Sint16                    effectTimerRunning;
    // The first of the two names the next yes/no choice shows in place of Yes and No
    // (mnYesNoMenuRun), 0 for those.
    Sint16                    choiceMsg;
    // The choice window's width, 0 for the default.
    Sint16                    choiceWidth;
    // Set while Psynergy takes effect.
    Sint8                     psynergyActing;
    // Set once a cast has been announced.
    Sint8                     castStarted;
    // A sound fdPlayQueuedMusic plays; -1 for none.
    Sint16                    queuedSound;
    // Set while the field menu is open (mnFieldMenuRun), which pauses Reveal's sparkles; only the
    // German, Spanish, French and Italian editions keep it.
    Sint8                     menuOpen;
} FIELD_STATE;

STATIC_ASSERT(sizeof(FIELD_STATE) == 3276);
STATIC_ASSERT(offsetof(FIELD_STATE, tables) == 0);
STATIC_ASSERT(offsetof(FIELD_STATE, cues) == 16);
STATIC_ASSERT(offsetof(FIELD_STATE, actors) == 20);
STATIC_ASSERT(offsetof(FIELD_STATE, treasureSpots) == 284);
STATIC_ASSERT(offsetof(FIELD_STATE, stepCue) == 364);
STATIC_ASSERT(offsetof(FIELD_STATE, talk) == 376);
STATIC_ASSERT(offsetof(FIELD_STATE, encounter) == 380);
STATIC_ASSERT(offsetof(FIELD_STATE, raisedCue) == 386);
STATIC_ASSERT(offsetof(FIELD_STATE, blockedSteps) == 412);
STATIC_ASSERT(offsetof(FIELD_STATE, mode) == 414);
STATIC_ASSERT(offsetof(FIELD_STATE, encounterZones) == 416);
STATIC_ASSERT(offsetof(FIELD_STATE, encounterBias) == 424);
STATIC_ASSERT(offsetof(FIELD_STATE, encounterThreshold) == 428);
STATIC_ASSERT(offsetof(FIELD_STATE, walkingDistanceScale) == 432);
STATIC_ASSERT(offsetof(FIELD_STATE, walkingDistance) == 436);
STATIC_ASSERT(offsetof(FIELD_STATE, currentMetatile) == 440);
STATIC_ASSERT(offsetof(FIELD_STATE, prevMetatile) == 444);
STATIC_ASSERT(offsetof(FIELD_STATE, transition) == 448);
STATIC_ASSERT(offsetof(FIELD_STATE, transitionActive) == 454);
STATIC_ASSERT(offsetof(FIELD_STATE, transitionFrame) == 456);
STATIC_ASSERT(offsetof(FIELD_STATE, fastForward) == 460);
STATIC_ASSERT(offsetof(FIELD_STATE, msg) == 472);
STATIC_ASSERT(offsetof(FIELD_STATE, camera) == 480);
STATIC_ASSERT(offsetof(FIELD_STATE, unusedAfterMsg) == 474);
STATIC_ASSERT(offsetof(FIELD_STATE, unusedBeforeCamera) == 476);
STATIC_ASSERT(offsetof(FIELD_STATE, speaker) == 500);
STATIC_ASSERT(offsetof(FIELD_STATE, msgWindow) == 504);
STATIC_ASSERT(offsetof(FIELD_STATE, sideWindow) == 508);
STATIC_ASSERT(offsetof(FIELD_STATE, areaNameWindow) == 560);
STATIC_ASSERT(offsetof(FIELD_STATE, savedFadeTarget) == 566);
STATIC_ASSERT(offsetof(FIELD_STATE, busy) == 3254);
STATIC_ASSERT(offsetof(FIELD_STATE, revealActive) == 3256);
STATIC_ASSERT(offsetof(FIELD_STATE, revealFrame) == 3258);
STATIC_ASSERT(offsetof(FIELD_STATE, revealCenterX) == 3260);
STATIC_ASSERT(offsetof(FIELD_STATE, revealCenterY) == 3262);
STATIC_ASSERT(offsetof(FIELD_STATE, effectTimerRunning) == 3264);
STATIC_ASSERT(offsetof(FIELD_STATE, choiceMsg) == 3266);
STATIC_ASSERT(offsetof(FIELD_STATE, choiceWidth) == 3268);
STATIC_ASSERT(offsetof(FIELD_STATE, psynergyActing) == 3270);
STATIC_ASSERT(offsetof(FIELD_STATE, castStarted) == 3271);
STATIC_ASSERT(offsetof(FIELD_STATE, queuedSound) == 3272);

// The running field scene's state, heap slot HEAP_SLOT_FIELD; fdEngineRun takes it and frees it.
#define FieldStateWork (*(FIELD_STATE **)&HeapSlots[HEAP_SLOT_FIELD])

#endif
