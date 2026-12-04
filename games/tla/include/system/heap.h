#ifndef ALCHEMY_SYSTEM_HEAP_H
#define ALCHEMY_SYSTEM_HEAP_H

// The IWRAM/EWRAM heap slots and offset table.

#include "types.h"
#include "edition.h"
#include "static_assert.h"

// The heap group. The heap's slots.
//
// The heap is two stacks of blocks, one in IWRAM and one in EWRAM, as in The
// Broken Seal; the system library README's "The heap" gives the allocators and
// the lifetime rule. Every scene change resets both pools and clears every slot
// (slHeapInit), so no block outlives the scene, battle or minigame that took
// it. The Lost Age's slot functions (slHeapSlotAllocate,
// slHeapSlotAllocateEWRAM, slHeapSlotRelease) take a slot by its byte offset
// into HeapSlotsWork, so each HEAP_SLOT_ name below is that offset.
struct BATTLE_BACKGROUND_STATE;
struct BATTLE_STATE;
struct BATTLE_MESSAGE_STATE;
struct ACTOR;
struct ACTOR_SYSTEM_STATE;
struct SCREEN_TRANSITION_STATE;
struct ROPE_WORK;
struct TIGHTROPE_WORK;

// The heap's 64 words in IWRAM (HeapSlotsWork, 0x03000000): the two pools' next
// free addresses, then each slot's block once allocated, else null.
typedef struct HEAP_SLOTS
{
    void                      *nextEwram;                // The EWRAM pool's
                                                         // next free byte.
    void                      *nextIwram;                // The IWRAM pool's
                                                         // next free byte.
    Uint8                     *matrixStack;              // slPushMatrix's save
                                                         // area, one matrix
                                                         // deep.
    void                      *spriteAnimations;         // The actor system's
                                                         // sprite animations.
    void                      *sprites;                  // The actor system's
                                                         // sprite pool.
    struct ACTOR              *actors;                   // The 64 actors.
    struct ACTOR_SYSTEM_STATE *actorSystem;              // The actor system's
                                                         // state.
    void                      *worldMapAffine;           // The world map's
                                                         // affine state.
    void                      *mapGrid;                  // The field map's
                                                         // scrolling state, or
                                                         // on the world map its
                                                         // perspective view
                                                         // (WORLD_MAP_VIEW).
    struct BATTLE_STATE       *battleState;              // A battle's state,
                                                         // from btRun on.
    void                      *battleScanlines;          // The battle
                                                         // background's
                                                         // scanline state.
    void                      *battleUnused;             // Unused: 640 bytes
                                                         // btRun allocates with
                                                         // the battle's other
                                                         // blocks, which
                                                         // nothing reads or
                                                         // writes.
    void                      *cameraState;              // The 3D camera
                                                         // (BATTLE_CAMERA) of a
                                                         // battle, the world
                                                         // map or the dice
                                                         // games.
    void                      *unusedAfterCamera;        // No code allocates or
                                                         // reads this slot.
    void                      *tileScratch;              // A scratch buffer,
                                                         // usually 1 KB, that a
                                                         // picture is decoded
                                                         // into and released as
                                                         // soon as its tiles
                                                         // are in VRAM.
    Uint8                     *windowState;              // The window
                                                         // renderer's state
                                                         // (WIN_STATE).
    void                      *partyStatus;              // The party status
                                                         // window's layout.
    void                      *glyphTransfer;            // The buffers an icon
                                                         // or portrait is
                                                         // decoded through.
    void                      *selectionMenu;            // The selection
                                                         // screen's state.
    void                      *unusedAfterSelectionMenu; // No code allocates or
                                                         // reads this slot.
    void                      *frameScratch;             // Lives for one tick:
                                                         // slSynch() builds the
                                                         // OAM list in it, and
                                                         // the field sprite
                                                         // decoder keeps its
                                                         // code there between
                                                         // its own uses.
    void                      *pictureUploader;          // A RAM copy of
                                                // fdRenderCopyStridedCode,
                                                // which uploads field sprite
                                                // pictures to VRAM.
    void                      *mindRead;     // Mind Read's wave state.
    void                      *battleEffect; // The running battle effect's own
                                             // state. The dice games keep their
                                             // own state in this slot and the
                                             // next two.
    void                      *battleCanvas; // The running battle effect's
                                             // pixel canvas.
    void                      *battleSheet;  // The running battle effect's tile
                                             // sheet.
    // A function run from RAM: the canvas drawing function btEffectBuildBlitter
    // writes (a DRAW_RECTANGLE), or the world map's copy of
    // fdWorldMapUpdateAffineLines, which the world map calls as its own.
    Sint32                     (*ramCode)(void       *destination,
                                          const void *source,
                                          Sint32      x,
                                          Sint32      y,
                                          Sint32      width,
                                          Sint32      height);
    void                      *fieldState;               // A field scene's
                                                         // FIELD_STATE.
    void                      *paletteCycles;            // The palette cycles.
    void                      *weather;                  // The running ground
                                                         // particles, motes or
                                                         // sparkles.
    void                      *fieldBlend;               // The field's colour
                                                         // blend state.
    struct SCREEN_TRANSITION_STATE *screenTransition;    // The screen
                                                         // transition: the
                                                         // window edges and
                                                         // dissolve of a scene
                                                         // change.
    void                           *paletteFade;         // The palette fade
                                                         // that moves the BG
                                                         // and sprite palettes
                                                         // toward target
                                                         // colours
                                                         // (PALETTE_FADE).
    void                        *unusedAfterPaletteFade; // No code allocates or
                                                         // reads this slot.
    void                        *lineScroll;             // The line scroll's
                                                         // state.
    void                        *unusedAfterLineScroll;  // No code allocates or
                                                         // reads this slot.
    void                        *groundMask;             // The ground mask's
                                                         // state
                                                         // (GROUND_MASK_STATE).
    struct BATTLE_MESSAGE_STATE *battleMsg;              // The battle message
                                                         // window.
    void                        *unusedAfterBattleMsg;   // No code allocates or
                                                         // reads this slot.
    struct ROPE_WORK            *rope;                   // A rope's state.
    struct TIGHTROPE_WORK       *tightrope;              // A tightrope's state.
    void                        *hangingVine;            // A hanging vine's
                                                         // state
                                                         // (HANGING_VINE_WORK).
    void                        *battleEntryTimer;       // The battle's entry
                                                         // transition timer, in
                                                         // ticks.
    void                        *titleIntro;             // The title intro's
                                                         // state.
    struct BATTLE_BACKGROUND_STATE *battleBg;            // The battle
                                                         // background's view
                                                         // and entry transition
                                                         // (32 bytes), from
                                                         // btRun.
    Uint16                         *canvasMap;           // The dice games'
                                                         // sprites, or a field
                                                         // Psynergy's canvas
                                                         // map.
    void                           *unusedAfterCanvasMap; // No code allocates
                                                          // this slot.
    // A second function as ramCode, released before it: always a
    // btEffectBuildBlitter function, the second of a pair.
    Sint32                          (*ramCodePaired)(void       *destination,
                                                     const void *source,
                                                     Sint32      x,
                                                     Sint32      y,
                                                     Sint32      width,
                                                     Sint32      height);
    void   *unusedAfterRamCodePaired; // No code allocates or reads this slot.
    void   *unusedBeforeMsgDecoder;   // No code allocates or reads this slot.
    void   *msgDecoder;               // The message decoder function
                                      // (TextDecodeSymbol), copied here to run
                                      // for the length of one message's
                                      // decoding.
    void   *bupState;                 // The save workspace, around each save or
                                      // load.
    void   *settingsMenu;             // The settings menu's state.
    void   *unusedAfterSettingsMenu;  // No code allocates or reads this slot.
    void   *enemyUnits;               // Each linked console's party, from
                                      // btRun.
    void   *menuState;                // The menu state shared by the field
                                      // menu's screens and the shop; each takes
                                      // it on opening and releases it on
                                      // closing.
    void   *fieldEffectState;         // The Psynergy effect's state.
    void   *battleMenuState;          // The battle menus' BATTLE_MENU_STATE.
    void   *iconMenu;                 // A command icon menu's state.
    void   *trialRoadLink;            // The Trial Road's link state.
    void   *canvasSprite;             // A field Psynergy's canvas sprite.
    void   *unusedAfterCanvasSprite;  // No code allocates or reads this slot.
    void   *arcEffect;                // A field Psynergy's arc state.
    Sint32 *djinniHints;              // The Djinn the Naribwe fortune teller
                                      // may hint at, 320 bytes, while she picks
                                      // one (naribwe_rooms.c).
} HEAP_SLOTS;

STATIC_ASSERT(sizeof(HEAP_SLOTS) == 256);
STATIC_ASSERT(offsetof(HEAP_SLOTS, fieldState) == 27 * 4);
STATIC_ASSERT(offsetof(HEAP_SLOTS, menuState) == 55 * 4);

// The heap slots shared across folders, by byte offset into HeapSlotsWork.
typedef enum HEAP_SLOT
{
    HEAP_SLOT_MATRIX_STACK       = offsetof(HEAP_SLOTS, matrixStack),
    HEAP_SLOT_SPRITE_ANIMATIONS  = offsetof(HEAP_SLOTS, spriteAnimations),
    HEAP_SLOT_SPRITES            = offsetof(HEAP_SLOTS, sprites),
    HEAP_SLOT_ACTORS             = offsetof(HEAP_SLOTS, actors),
    HEAP_SLOT_ACTOR_SYSTEM       = offsetof(HEAP_SLOTS, actorSystem),
    HEAP_SLOT_WORLD_MAP_AFFINE   = offsetof(HEAP_SLOTS, worldMapAffine),
    HEAP_SLOT_MAP_GRID           = offsetof(HEAP_SLOTS, mapGrid),
    HEAP_SLOT_BATTLE             = offsetof(HEAP_SLOTS, battleState),
    HEAP_SLOT_BATTLE_SCANLINES   = offsetof(HEAP_SLOTS, battleScanlines),
    HEAP_SLOT_BATTLE_UNUSED      = offsetof(HEAP_SLOTS, battleUnused),
    HEAP_SLOT_CAMERA             = offsetof(HEAP_SLOTS, cameraState),
    HEAP_SLOT_TILE_SCRATCH       = offsetof(HEAP_SLOTS, tileScratch),
    HEAP_SLOT_WINDOW             = offsetof(HEAP_SLOTS, windowState),
    HEAP_SLOT_PARTY_STATUS       = offsetof(HEAP_SLOTS, partyStatus),
    HEAP_SLOT_ICON_TRANSFER      = offsetof(HEAP_SLOTS, glyphTransfer),
    HEAP_SLOT_SELECTION_MENU     = offsetof(HEAP_SLOTS, selectionMenu),
    HEAP_SLOT_TICK_SCRATCH       = offsetof(HEAP_SLOTS, frameScratch),
    HEAP_SLOT_PICTURE_UPLOADER   = offsetof(HEAP_SLOTS, pictureUploader),
    HEAP_SLOT_MIND_READ          = offsetof(HEAP_SLOTS, mindRead),
    HEAP_SLOT_BATTLE_EFFECT      = offsetof(HEAP_SLOTS, battleEffect),
    HEAP_SLOT_BATTLE_CANVAS      = offsetof(HEAP_SLOTS, battleCanvas),
    HEAP_SLOT_BATTLE_SHEET       = offsetof(HEAP_SLOTS, battleSheet),
    HEAP_SLOT_RAM_CODE           = offsetof(HEAP_SLOTS, ramCode),
    HEAP_SLOT_FIELD              = offsetof(HEAP_SLOTS, fieldState),
    HEAP_SLOT_PALETTE_CYCLES     = offsetof(HEAP_SLOTS, paletteCycles),
    HEAP_SLOT_WEATHER            = offsetof(HEAP_SLOTS, weather),
    HEAP_SLOT_FIELD_BLEND        = offsetof(HEAP_SLOTS, fieldBlend),
    HEAP_SLOT_SCREEN_TRANSITION  = offsetof(HEAP_SLOTS, screenTransition),
    HEAP_SLOT_PALETTE_FADE       = offsetof(HEAP_SLOTS, paletteFade),
    HEAP_SLOT_LINE_SCROLL        = offsetof(HEAP_SLOTS, lineScroll),
    HEAP_SLOT_GROUND_MASK        = offsetof(HEAP_SLOTS, groundMask),
    HEAP_SLOT_BATTLE_MESSAGE     = offsetof(HEAP_SLOTS, battleMsg),
    HEAP_SLOT_ROPE               = offsetof(HEAP_SLOTS, rope),
    HEAP_SLOT_TIGHTROPE          = offsetof(HEAP_SLOTS, tightrope),
    HEAP_SLOT_HANGING_VINE       = offsetof(HEAP_SLOTS, hangingVine),
    HEAP_SLOT_BATTLE_ENTRY_TIMER = offsetof(HEAP_SLOTS, battleEntryTimer),
    HEAP_SLOT_TITLE_INTRO        = offsetof(HEAP_SLOTS, titleIntro),
    HEAP_SLOT_BATTLE_BACKGROUND  = offsetof(HEAP_SLOTS, battleBg),
    HEAP_SLOT_CANVAS_MAP         = offsetof(HEAP_SLOTS, canvasMap),
    HEAP_SLOT_RAM_CODE_PAIRED    = offsetof(HEAP_SLOTS, ramCodePaired),
    HEAP_SLOT_MESSAGE_DECODER    = offsetof(HEAP_SLOTS, msgDecoder),
    HEAP_SLOT_BUP                = offsetof(HEAP_SLOTS, bupState),
    HEAP_SLOT_SETTINGS_MENU      = offsetof(HEAP_SLOTS, settingsMenu),
    HEAP_SLOT_ENEMY_UNITS        = offsetof(HEAP_SLOTS, enemyUnits),
    HEAP_SLOT_MENU               = offsetof(HEAP_SLOTS, menuState),
    HEAP_SLOT_FIELD_EFFECT       = offsetof(HEAP_SLOTS, fieldEffectState),
    HEAP_SLOT_BATTLE_MENU        = offsetof(HEAP_SLOTS, battleMenuState),
    HEAP_SLOT_ICON_MENU          = offsetof(HEAP_SLOTS, iconMenu),
    HEAP_SLOT_TRIAL_ROAD_LINK    = offsetof(HEAP_SLOTS, trialRoadLink),
    HEAP_SLOT_CANVAS_SPRITE      = offsetof(HEAP_SLOTS, canvasSprite),
    HEAP_SLOT_ARC_EFFECT         = offsetof(HEAP_SLOTS, arcEffect),
    HEAP_SLOT_DJINNI_HINTS       = offsetof(HEAP_SLOTS, djinniHints)
} HEAP_SLOT;

#ifdef MODERN
extern HEAP_SLOTS HeapSlotsWork;
#endif

#define RamHeapSlots FIXED_ADDRESS((HEAP_SLOTS *), 0x03000000, HeapSlotsWork)

// Heap slot `kind` of the heap's words `state`, by its byte offset (enum
// HEAP_SLOT): the block, or null while none is allocated.
#define HEAP_SLOT_AT(state, kind) (*(void **)((Uint8 *)(state) + (kind)))

#endif
