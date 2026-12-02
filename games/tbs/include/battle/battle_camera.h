#ifndef ALCHEMY_BATTLE_CAMERA_H
#define ALCHEMY_BATTLE_CAMERA_H

// The battle camera, its view state and the battle background's affine state,
// and the stack state an action's staging keeps for its battle effect.

#include "edition.h"
#include "fixed_math.h"
#include "static_assert.h"
#include "types.h"
#include "battle/battle_action.h"
#include "battle/battle_effect_params.h"
#include "system/globals.h"

// The battle camera: its eye, the focus it turns about, and its pitch, yaw and
// distance. It lives in the HEAP_SLOT_CAMERA heap slot.
typedef struct BATTLE_CAMERA
{
    FIXED   eye[3];                  // The eye, 16.16 fixed-point pixels:
                                     // written each tick distance behind the
                                     // focus along the turned view.
    FIXED   focus[3];                // The focus, 16.16 fixed-point pixels.
    Sint32 *followEye;               // When set, fdActorSystemProjectSprites
                                     // faces the sprites from it instead of
                                     // eye; every camera setup clears it and
                                     // nothing sets it.
    Sint32 *followPos;               // When set, followed instead of focus.
    FIXED   distance;                // Eye to focus, 16.16 fixed-point pixels.
    Uint8   unusedAfterDistance[16]; // No code names it.
    Sint16  pitch;                   // 1/65536 turns.
    Sint16  yaw;                     // 1/65536 turns.
    Uint8   unusedAfterYaw[20];      // No code names it.
} BATTLE_CAMERA;

STATIC_ASSERT(sizeof(BATTLE_CAMERA) == 76);
STATIC_ASSERT(offsetof(BATTLE_CAMERA, focus) == 12);
STATIC_ASSERT(offsetof(BATTLE_CAMERA, followPos) == 28);
STATIC_ASSERT(offsetof(BATTLE_CAMERA, pitch) == 52);
STATIC_ASSERT(offsetof(BATTLE_CAMERA, yaw) == 54);

// The battle camera's distance from its focus in its default view, and the
// unzoomed projection's focal length, in 16.16 pixels (btCameraSetView).
#define BATTLE_CAMERA_DISTANCE toFIXED(510)

// The HEAP_SLOT_CAMERA heap slot during a battle: the battle camera.
#define BattleCameraWork       (*(BATTLE_CAMERA **)&HeapSlots[HEAP_SLOT_CAMERA])

// The HEAP_SLOT_BATTLE_BACKGROUND heap slot: the yaw the battle camera eases
// toward and the ticks left to ease it, and how the battle background is shown.
typedef struct BATTLE_BACKGROUND_STATE
{
    Sint32 targetYaw;               // 1/65536 turns.
    Sint32 ticks;                   // Ticks left to ease the yaw, a sixteenth a
                                    // tick.
    Sint32 mode;                    // BATTLE_BACKGROUND_MODE.
    Sint32 secondMode;              // BATTLE_BACKGROUND_FIXED also sets BG1's
                                    // scroll whatever the mode; the battle
                                    // effects' canvas layers set it.
    Sint32 busy;                    // While set, btCameraSetRange leaves BG1's
                                    // scroll.
    Sint32 keepRange;               // 0 lets the camera update set the
                                    // background's range each tick; 1 for a
                                    // critical hit's zoom and once a turn's
                                    // view is set.
    Sint32 unusedAfterKeepRange[2]; // Cleared when a battle starts; nothing
                                    // reads them.
} BATTLE_BACKGROUND_STATE;

// A presentation step's stack state: the battle effect command it builds and
// runs, and the targets' sprite colour modes saved beside it. The presentation
// steps of battle_staging.c and battle_auto_battle.c, btTransitionRun and
// btElementGlowPlay keep one as a local.
typedef struct BATTLE_STAGING_STATE
{
    BATTLE_EFFECT_PARM effect;
    Uint8              savedAnimationParams[8][4]; // Each target's sprite
                                                   // animations' SPR_COL_MODE
                                                   // (SPR_ANIMATION.colorMode),
                                                   // all but its last, saved
                                                   // before the effect; no code
                                                   // reads them back by name.
} BATTLE_STAGING_STATE;

STATIC_ASSERT(sizeof(BATTLE_BACKGROUND_STATE) == 32);
STATIC_ASSERT(offsetof(BATTLE_BACKGROUND_STATE, mode) == 8);
STATIC_ASSERT(offsetof(BATTLE_BACKGROUND_STATE, busy) == 16);
STATIC_ASSERT(sizeof(BATTLE_STAGING_STATE) == 84);
STATIC_ASSERT(offsetof(BATTLE_STAGING_STATE, effect.targets) == 36);

// BATTLE_BACKGROUND_STATE.mode and secondMode: how the battle background is
// shown.
typedef enum BATTLE_BACKGROUND_MODE
{
    BATTLE_BACKGROUND_NONE,  // Not loaded yet: the next load adds
                             // btBackgroundShowZoomedPage.
    BATTLE_BACKGROUND_FIXED, // The picture at a fixed size on BG1
                             // (BATTLE_BG1CNT), its scroll following the
                             // camera, BG2 left to a battle effect.
    BATTLE_BACKGROUND_ZOOMED // The picture zoomed and panned on BG2, an affine
                             // layer; HBlank DMA sets each line's BG2CNT to the
                             // half of the picture it reads. The depth is drawn
                             // into the picture; the hardware only zooms it.
} BATTLE_BACKGROUND_MODE;

// btBackgroundSetMode's fade that restores the saved palette instead of taking
// from each colour channel.
#define BATTLE_BACKGROUND_FADE_RESTORE 128

// The battle background's affine parameters and reference point, copied whole
// to the BG2PA registers.
typedef struct BATTLE_AFFINE
{
    Uint16 pa, pb, pc, pd; // BG2PA to BG2PD, 8.8 fixed point; btCameraSetRange
                           // writes a plain zoom (pb and pc 0, pa and pd one
                           // over the scale).
    Sint32 x, y;           // BG2X and BG2Y, 8.8 fixed-point pixels
} BATTLE_AFFINE;

// The battle background's scanline state, in HEAP_SLOT_BATTLE_SCANLINES: two
// pages of per-line BG2CNT values, swapped each tick, and the affine
// parameters.
typedef struct BATTLE_AFFINE_HDMA
{
    Uint32        page;          // The page of lines shown; the other one is
                                 // built.
    Uint8         unused[12];    // No code names it.
    BATTLE_AFFINE affine;
    Uint16        lines[2][160]; // Each scanline's BG2CNT, one page per tick:
                                 // which half of the picture a line shows, or
                                 // the plane off, with BGCNT_WRAP at a zoom of
                                 // 1 or more.
} BATTLE_AFFINE_HDMA;

STATIC_ASSERT(sizeof(BATTLE_AFFINE_HDMA) == 672);
STATIC_ASSERT(offsetof(BATTLE_AFFINE_HDMA, affine) == 16);
STATIC_ASSERT(offsetof(BATTLE_AFFINE_HDMA, lines) == 32);

#endif
