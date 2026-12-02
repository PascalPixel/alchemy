#ifndef ALCHEMY_FIELD_STATE_H
#define ALCHEMY_FIELD_STATE_H

// FIELD_STATE, the running scene's state, with its treasure spots and the
// raised cues the field engine handles itself.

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

// The actor ids FIELD_STATE.actors maps (ACTOR_ID): the party's eight
// characters, then the actors a scene places.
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

// The values of FIELD_STATE.raisedCue that the field engine handles itself,
// rather than passing them to the scene (fdRunRaisedCue).
typedef enum FIELD_RAISED_CUE
{
    FIELD_RAISED_CUE_PARTY_FELL     = -1,   // Party members fell to poison or
                                            // hazardous ground this step.
    FIELD_RAISED_CUE_MAP_SCREEN     = -888, // R on the world map: the map
                                            // screen (fdMapScreenShow).
    // L on the world map: the view zooms out while L is held
    // (fdWorldMapZoomOutWhileLHeld).
    FIELD_RAISED_CUE_WORLD_MAP_ZOOM = -889
} FIELD_RAISED_CUE;

// How long a map's screen transition takes, in ticks, unless a script or scene
// sets another length.
#define MAP_TRANSITION_TICKS            16
// The ticks Reveal lasts once cast, ten seconds (FIELD_STATE.revealFrame).
#define REVEAL_TICKS                    600

// A field Psynergy for FIELD_STATE.psynergy: the unit who uses it, in bits 10
// to 13, and the Psynergy, in bits 0 to 9 (fdUsePsynergy).
#define FIELD_PSYNERGY(unit, abilityId) ((unit) << 10 | (abilityId))

// A field scene's state: fdEngineRun allocates it in heap slot HEAP_SLOT_FIELD,
// zeroes it and frees it on the way out, and the field engine, the script
// commands and the scene overlays all reach it through FieldStateWork.
typedef struct FIELD_STATE
{
    struct ACTOR_PLACE       *tables[4]; // The actor placement tables placed so
                                         // far, recorded by
                                         // fdScriptSpawnActorPlacements.
    const struct CUE         *cues;      // The scene's cue table.
    struct ACTOR             *actors[ACTOR_ID_COUNT]; // The actors by actor id:
                                                      // 0 to 7 the party's
                                                      // characters, 8 on the
                                                      // placed actors.
    TREASURE_SPOT             treasureSpots[10];      // The map's treasure
                                                      // spots
                                                      // (TREASURE_SPOT_MAX).
    // The twelve requests: each nonzero value asks the field engine for one
    // thing; fdClearRequests clears them and fdCountRequests sums them.

    Sint16                    stepCue;               // A step cue (1 to 239)
                                                     // for fdRunStepCueOrExit.
    Sint16                    pushMetatile;          // A metatile behavior (252
                                                     // to 254) for
                                                     // fdRunPushMetatile.
    Sint16                    exit;                  // The exit taken, which
                                                     // ends the scene.
    Sint16                    fieldMenu;             // Open the field menu.
    Sint16                    aButton;               // The A button: a talk, an
                                                     // examine or the field
                                                     // menu, by what is ahead.
    Sint16                    pauseMenu;             // The Start button: open
                                                     // the Pause menu.
    Uint16                    talk;                  // An actor's talk cue, as
                                                     // actor id | 0x1000.
    Sint16                    examineMetatile;       // A metatile's metatile
                                                     // behavior, for
                                                     // fdExamineMetatile.
    Sint16                    encounter;             // The formation of a
                                                     // random encounter.
    Sint16                    psynergy;              // A field Psynergy to use,
                                                     // as FIELD_PSYNERGY makes
                                                     // it.
    Sint16                    item;                  // An item to use, packed
                                                     // as fdUseItem reads it.
    Sint16                    raisedCue;             // A raised cue's number
                                                     // for fdRunRaisedCue, or
                                                     // an enum
                                                     // FIELD_RAISED_CUE.
    Sint16                    fallenCount;           // The characters who fell
                                                     // this step.
    Sint16                    survivorCount;         // 0 when the whole party
                                                     // fell.
    Sint16                    fallenOwners[9];       // The characters who fell,
                                                     // from the active party.
    Sint16                    itemSlot;              // The inventory slot
                                                     // fdUseItem receives.
    Sint16                    blockedSteps;          // Ticks the leader has
                                                     // pushed against
                                                     // something, counted by
                                                     // the player controls;
                                                     // step cues and push
                                                     // metatiles need more than
                                                     // 12.
    Sint16                    mode;                  // An ACTOR_SYSTEM_MODE.
    Uint8                     encounterZones[8];     // Encounter zone for each
                                                     // kind of ground.
    Sint32                    encounterBias;         // Randomized distance
                                                     // adjustment between
                                                     // battles.
    FIXED                     encounterThreshold;    // Encounter steps before a
                                                     // battle; toFIXED(16).
    FIXED                     walkingDistanceScale;  // Scales the leader's
                                                     // speed into
                                                     // walkingDistance, in
                                                     // 16.16 fixed point:
                                                     // toFIXED(1) / 160 on
                                                     // entry, 0 in a town.
    FIXED                     walkingDistance;       // Distance walked toward
                                                     // the next toFIXED(1), at
                                                     // which the party regains
                                                     // PP, Djinn recover and
                                                     // poison hurts
                                                     // (fdUpdateWalking).
    struct MAP_GRID_METATILE *currentMetatile;       // The metatile the leader
                                                     // last stepped onto.
    struct MAP_GRID_METATILE *prevMetatile;          // The metatile before it.
    Sint32                    transition;            // SCENE_TRANSITION(style,
                                                     // variant); (1, 0) on
                                                     // entry.
    Uint16                    unused;
    Uint16                    transitionActive;      // Set once the opening
                                                     // transition has started.
    Sint32                    transitionFrame;       // Ticks;
                                                     // MAP_TRANSITION_TICKS on
                                                     // entry and at each
                                                     // script.
    Sint32                    fastForward;           // Debug: skip timed script
                                                     // waits and actor
                                                     // messages.
    Uint8                     unusedAfterFastForward[8];
    Sint16                    msg;                   // The next message,
                                                     // advanced as each window
                                                     // opens.
    Uint16                    unusedAfterMsg;        // Set to 0xffff by
                                                     // fdScriptStart at each
                                                     // script; nothing reads
                                                     // it.
    Sint16                    unusedBeforeCamera[2]; // Both set to -1 by
                                                     // fdScriptStart at each
                                                     // script; nothing reads
                                                     // them.
    struct ACTOR             *camera;                // The actor the map view
                                                     // follows, which has no
                                                     // actor id.
    Uint8                     unusedAfterCamera[16];
    Sint32                    speaker;               // The actor speaking; the
                                                     // leader at each script.
    Sint32                    msgWindow;             // The open message window,
                                                     // 0 for none.
    Sint32                    sideWindow;            // The speaker's portrait
                                                     // window.
    Uint8                     leaderPlacements[48];  // The leader's two-row
                                                     // actor placement table
                                                     // (its row and an end
                                                     // row), which
                                                     // fdActorResetForLeader
                                                     // builds through its
                                                     // offset.
    struct WINDOW            *areaNameWindow;        // The area name notice's
                                                     // window
                                                     // (mnAreaNameWindowShow);
                                                     // it may since have
                                                     // closed.
    Uint16                    areaNameCountdown;     // Ticks left to show the
                                                     // area name.
    Uint16                    savedFadeTarget[448 * 3]; // The palette a field
                                                        // Psynergy's tint fades
                                                        // back to, as a palette
                                                        // fade's target (BG
                                                        // half, then sprite
                                                        // half), saved as the
                                                        // tint starts.
    Uint16                    busy;                     // Set while a raised or
                                                        // step cue runs;
                                                        // fdScriptStart then
                                                        // resets the effect
                                                        // counter.
    Sint16                    revealActive;             // Nonzero while Reveal
                                                        // is active.
    Sint16                    revealFrame;              // The ticks Reveal has
                                                        // left, REVEAL_TICKS as
                                                        // cast.
    Sint16                    revealCenterX;            // Where Reveal was
                                                        // cast, in pixels.
    Sint16                    revealCenterY;
    Sint16                    effectTimerRunning;       // Nonzero lets the
                                                        // Reveal countdown
                                                        // advance; menus and
                                                        // other effects pause
                                                        // it.
    Sint16                    choiceMsg;                // The first of the two
                                                        // names the next yes/no
                                                        // choice shows in place
                                                        // of Yes and No
                                                        // (mnYesNoMenuRun), 0
                                                        // for those.
    Sint16                    choiceWidth;              // The choice window's
                                                        // width, 0 for the
                                                        // default.
    Sint8                     psynergyActing;           // Set while Psynergy
                                                        // takes effect.
    Sint8                     castStarted;              // Set once a cast has
                                                        // been announced.
    Sint16                    queuedSound;              // A sound
                                                        // fdPlayQueuedMusic
                                                        // plays; -1 for none.
    Sint8                     menuOpen;                 // Set while the field
                                                        // menu is open
                                                        // (mnFieldMenuRun),
                                                        // which pauses Reveal's
                                                        // sparkles; only the
                                                        // German, Spanish,
                                                        // French and Italian
                                                        // editions keep it.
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

// The running field scene's state, heap slot HEAP_SLOT_FIELD; fdEngineRun takes
// it and frees it.
#define FieldStateWork (*(FIELD_STATE **)&HeapSlots[HEAP_SLOT_FIELD])

#endif
