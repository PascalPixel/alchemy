#ifndef ALCHEMY_SYSTEM_HEAP_H
#define ALCHEMY_SYSTEM_HEAP_H

// The IWRAM/EWRAM heap slots and named slot accessors.

#include "types.h"
#include "static_assert.h"

// The heap group. The heap's slots and HEAP_STATE.
//
// The heap is two stacks of blocks, one in IWRAM and one in EWRAM; "The heap"
// in the system library's README gives the allocators and the lifetime rule.
// Every scene change resets both pools and clears every slot (slHeapInit, from
// the main routine in game/main_routine.c), so no block outlives the scene,
// battle or minigame that took it. Slot n's block, or null before it is
// allocated.
#define HEAP_SLOT_BLOCK(n)                (*(HeapSlots + (n)))

// Heap slot `slot` read through `slots`, a pointer to slot `from` of HeapSlots:
// code that holds one slot's address reaches its neighbours by their distance
// from it.
#define HEAP_SLOT_FROM(slots, from, slot) ((slots)[(slot) - (from)])

// The heap's 64 slots, the first two holding the next free EWRAM and IWRAM
// addresses.
typedef union HEAP_STATE
{
    struct
    {
        void *nextEwram;  // the EWRAM pool's next free byte, up to EWRAM_END
        void *nextIwram;  // the IWRAM pool's next free byte, up to the heap's
                          // end
        void *blocks[62]; // heap slots 2 to 63
    } heap;

    void *slots[64]; // Each slot's block once allocated, else null; slots 0 and
                     // 1 are the pool pointers.
} HEAP_STATE;

STATIC_ASSERT(sizeof(HEAP_STATE) == 256);
STATIC_ASSERT(offsetof(HEAP_STATE, heap.nextIwram) == 4);
STATIC_ASSERT(offsetof(HEAP_STATE, heap.blocks) == 8);

// The heap slots shared across folders, by index into HeapSlots.
typedef enum HEAP_SLOT
{
    HEAP_SLOT_MATRIX_STACK       = 2,  // The 3D transform's one saved level.
    HEAP_SLOT_SPRITE_ANIMATIONS  = 3,  // The sprite animations (SPR_ANIMATION)
                                       // of the actor system's sprites
                                       // (SpriteAnimations).
    HEAP_SLOT_SPRITES            = 4,  // The actor system's sprite pool (SPR).
    HEAP_SLOT_ACTORS             = 5,  // The 64 actors (ACTOR).
    HEAP_SLOT_ACTOR_SYSTEM       = 6,  // The actor system's state
                                       // (ACTOR_SYSTEM_STATE,
                                       // ActorSystemStateWork), taken by
                                       // fdActorSystemInit.
    HEAP_SLOT_WORLD_MAP_AFFINE   = 7,  // The world map's affine state
                                       // (WORLD_MAP_AFFINE_STATE).
    HEAP_SLOT_MAP_GRID           = 8,  // The field map's scrolling state
                                       // (MAP_GRID_SCROLL_STATE), or on the
                                       // world map its perspective view
                                       // (WORLD_MAP_VIEW); MapGridState.
    HEAP_SLOT_BATTLE             = 9,  // A battle's BATTLE_STATE
                                       // (BattleStateWork), from btRun to the
                                       // next scene change.
    HEAP_SLOT_BATTLE_SCANLINES   = 10, // The battle background's scanline state
                                       // (BATTLE_AFFINE_HDMA).
    HEAP_SLOT_BATTLE_UNUSED      = 11, // Unused: 640 bytes btRun allocates with
                                       // the battle's other blocks, which
                                       // nothing reads or writes.
    HEAP_SLOT_CAMERA             = 12, // The 3D camera (BATTLE_CAMERA,
                                       // BattleCameraWork) of a battle, the
                                       // world map or Lucky Dice.
    HEAP_SLOT_TILE_SCRATCH       = 14, // A scratch buffer, usually 1 KB, that a
                                       // picture is decoded into and released
                                       // as soon as its tiles are in VRAM.
    HEAP_SLOT_WINDOW             = 15, // The window renderer's state
                                       // (WIN_STATE, WindowStateWork).
    HEAP_SLOT_PARTY_STATUS       = 16, // The party status window's layout
                                       // (PARTY_STAT_WINDOW).
    HEAP_SLOT_ICON_TRANSFER      = 17, // The buffers an icon or portrait is
                                       // decoded through (ICON_TRANSFER).
    HEAP_SLOT_SELECTION_MENU     = 18, // The selection screen's state
                                       // (SELECTION_MENU_STATE).
    HEAP_SLOT_SELECTION_STATE    = 19, // The selection state
                                       // mnAllocateSelectionState allocates,
                                       // which nothing calls.
    HEAP_SLOT_SETTINGS_MENU      = 20, // The settings menu's state
                                       // (SETTINGS_MENU_STATE,
                                       // OptionMenuState).
    HEAP_SLOT_MIND_READ          = 22, // Mind Read's wave state
                                       // (MIND_READ_STATE, MindReadStateWork).
    HEAP_SLOT_FIELD              = 27, // A field scene's FIELD_STATE, which
                                       // scenes read as FIELD_STATE
                                       // (FieldStateWork); fdEngineRun takes it
                                       // and frees it on the way out.
    HEAP_SLOT_PALETTE_CYCLES     = 28, // The palette cycles
                                       // (PALETTE_CYCLE_STATE).
    HEAP_SLOT_WEATHER            = 29, // The running ground particles, motes or
                                       // sparkles (struct WEATHER_STATE).
    HEAP_SLOT_FIELD_BLEND        = 30, // The field's colour blend state
                                       // (FieldBlendStateWork): the struct
                                       // FIELD_BLEND_STATE the storm's
                                       // lightning and
                                       // fdWeatherStartLightningFlash allocate.
    HEAP_SLOT_SCREEN_TRANSITION  = 31, // The screen transition
                                       // (SCREEN_TRANSITION_STATE,
                                       // ScreenTransitionStateWork): the window
                                       // edges and dissolve of a scene change.
    HEAP_SLOT_PALETTE_FADE       = 32, // The palette fade (PaletteFadeState)
                                       // that moves the BG and sprite palettes
                                       // toward target colours: the
                                       // PALETTE_FADE fdPaletteFadeInit
                                       // allocates on scene load, or the title
                                       // intro's TITLE_PALETTE_FADE.
    HEAP_SLOT_SOL_SANCTUM_LIGHTS = 33, // The floating lights of Sol Sanctum's
                                       // Elemental Star room (struct
                                       // SOL_SANCTUM_LIGHT_LIST,
                                       // sol_sanctum_elemental_star_lights.c).
    HEAP_SLOT_LINE_SCROLL        = 34, // The line scroll's state
                                       // (LINE_SCROLL_STATE).
    HEAP_SLOT_MERCURY_LIGHTHOUSE_LIGHTS = 35, // Where Mercury Lighthouse keeps
                                              // a pointer to the state of the
                                              // lights that carry the leader
                                              // over its pools
                                              // (MERCURY_LIGHTHOUSE_LIGHTS).
    HEAP_SLOT_GROUND_MASK               = 36, // The ground mask's state
                                              // (GROUND_MASK_STATE).
    HEAP_SLOT_BATTLE_MESSAGE            = 37, // The battle message window's
                                              // state (BATTLE_MESSAGE_STATE).
    HEAP_SLOT_BATTLE_EFFECT             = 39, // The running battle effect's own
                                              // state (BattleEffectStateWork).
                                              // Lucky Dice keeps its own state
                                              // in this slot and the next two.
    HEAP_SLOT_BATTLE_CANVAS             = 40, // The running battle effect's
                                              // pixel canvas.
    HEAP_SLOT_BATTLE_SHEET              = 41, // The running battle effect's
                                              // tile sheet, or its set of mote
                                              // metatiles.
    HEAP_SLOT_BATTLE_ENTRY_TIMER        = 42, // The battle's entry transition
                                              // timer, in ticks
                                              // (BattleEntryTimer).
    HEAP_SLOT_TITLE_INTRO               = 43, // The title intro's state
                                              // (INTRO_STATE).
    HEAP_SLOT_BATTLE_BACKGROUND         = 44, // The battle background's view
                                              // and entry transition (32
                                              // bytes), from btRun.
    HEAP_SLOT_LUCKY_GAME                = 45, // Lucky Dice's sprites (1,560
                                              // bytes), for as long as the game
                                              // runs.
    HEAP_SLOT_RAM_CODE                  = 46, // A function run from RAM: the
                                              // canvas drawing function
                                              // btEffectBuildBlitter writes,
                                              // called as a DRAW_RECTANGLE and
                                              // released before its canvas, or
                                              // the world map's copy of
                                              // fdWorldMapUpdateAffineLines.
    HEAP_SLOT_RAM_CODE_PAIRED           = 47, // A second function as
                                              // HEAP_SLOT_RAM_CODE, released
                                              // before it: always a
                                              // btEffectBuildBlitter function,
                                              // the second of a pair whose
                                              // first is in HEAP_SLOT_RAM_CODE.
    HEAP_SLOT_RAM_CODE_TEMP             = 49, // Copied field row drawer or
                                              // window tile decoder, released
                                              // after each call.
    HEAP_SLOT_MESSAGE_DECODER           = 50, // The message decoder function
                                              // (TextDecodeSymbol), copied here
                                              // to run for the length of one
                                              // message's decoding
                                              // (mnMessageDecode), or of one
                                              // mnMessageDecodeRaw call when
                                              // the slot is empty.
    HEAP_SLOT_BUP                       = 51, // The save state (BUP_STATE),
                                              // from slBupInitState to
                                              // slBupReleaseState around each
                                              // save, load, copy or delete and
                                              // each scan of the files, as the
                                              // main menu's
                                              // (mnSaveScanFileSummaries).
    HEAP_SLOT_TICK_SCRATCH              = 52, // Lives for one tick: slSynch()
                                              // builds the OAM list in it, and
                                              // the field sprite decoder keeps
                                              // its code there between its own
                                              // uses.
    HEAP_SLOT_PICTURE_UPLOADER          = 53, // A RAM copy of
                                              // fdTileCopyStrided, which
                                              // uploads field sprite pictures
                                              // to VRAM; loaded with the
                                              // animation pools.
    HEAP_SLOT_ENEMY_UNITS               = 54, // Each linked console's party
                                              // (ENEMY_UNITS_SIZE bytes), from
                                              // the Battle Arena and btRun.
    HEAP_SLOT_MENU                      = 55, // The menu state (MENU_STATE_SIZE
                                              // bytes) shared by the field
                                              // menu's screens and the shop;
                                              // each takes it on opening and
                                              // releases it on closing.
    HEAP_SLOT_FIELD_EFFECT              = 56, // The Psynergy effect's state
                                              // (FIELD_EFFECT_STATE,
                                              // FieldEffectStateWork).
    HEAP_SLOT_BATTLE_MENU               = 57, // The battle command menus' state
                                              // (BATTLE_MENU_STATE).
    HEAP_SLOT_ICON_MENU                 = 58, // A command icon menu's state
                                              // (ICON_MENU_STATE).
    // The Colosso finals' race state (COLOSSO_RACE_STATE), which ColossoState
    // reads by its own name.
    HEAP_SLOT_COLOSSO_RACE              = 59
} HEAP_SLOT;

// The room an effect gives its glow pictures: HEAP_SLOT_BATTLE_SHEET's size,
// and where an effect's own pictures start in a sheet whose glow pictures come
// first. The largest glow sheet, BlueGlowSheet's ten flares from 2x2 to 20x20,
// takes 1540 bytes of it.
#define GLOW_SHEET_ROOM 1550

// The heap_slots group. The heap slots of HeapSlots, read through their own
// names.
struct SCREEN_TRANSITION_STATE;

// The heap slots from HEAP_SLOT_MAP_GRID on: MapGridState[0] is the map's state
// (MAP_GRID_SCROLL_STATE, or the world map's WORLD_MAP_VIEW).
#define MapGridState        (*(void *(*)[]) & HeapSlots[HEAP_SLOT_MAP_GRID])
// The menu state, heap slot HEAP_SLOT_MENU: each menu screen and the shop read
// it through their own struct while they are open.
#define MenuState           (*(void **)&HeapSlots[HEAP_SLOT_MENU])

// The heap slots from HEAP_SLOT_FIELD_BLEND on: FieldBlendStateWork[0] is the
// field's colour blend state.
#define FieldBlendStateWork (*(void *(*)[]) & HeapSlots[HEAP_SLOT_FIELD_BLEND])
// The screen transition's state, heap slot HEAP_SLOT_SCREEN_TRANSITION.
#define ScreenTransitionStateWork                                              \
    (*(struct SCREEN_TRANSITION_STATE *                                        \
           *)&HeapSlots[HEAP_SLOT_SCREEN_TRANSITION])
// HEAP_SLOT_BATTLE_ENTRY_TIMER: the battle's entry transition timer in ticks.
#define BattleEntryTimer     (*(Sint32 **)&HeapSlots[HEAP_SLOT_BATTLE_ENTRY_TIMER])
// The running Psynergy effect's state (FIELD_EFFECT_STATE), heap slot
// HEAP_SLOT_FIELD_EFFECT.
#define FieldEffectStateWork (*(void **)&HeapSlots[HEAP_SLOT_FIELD_EFFECT])

#endif
