#ifndef ALCHEMY_EFFECT_CANVAS_H
#define ALCHEMY_EFFECT_CANVAS_H

// How the battle canvas is laid out, blended and transferred to VRAM.

#include "battle/battle_effect_state.h"
#include "battle/battle_camera.h"
#include "battle_effect/battle_effect.h"

// The battle screen's display mode while an effect plays: background mode 1
// with BG0 to BG2, sprites and both windows on.
#define EFFECT_DISPCNT                                                         \
    (DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON     \
     | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON)

// The canvas added to the battle under it: both blend weights whole.
#define EFFECT_BLEND_ADD           BLEND_ALPHA(BLEND_WEIGHT_MAX, BLEND_WEIGHT_MAX)
// The canvas at `level` sixteenths over the whole battle under it.
#define EFFECT_BLEND_CANVAS(level) BLEND_ALPHA(level, BLEND_WEIGHT_MAX)
// The canvas's usual weight over the battle, in sixteenths: every canvas opens
// with it.
#define CANVAS_BLEND_LEVEL         14

// The map cell buffer as btEffectBuildWindowEdgeTable reads it: window 0's
// right edge, how far each of its lines is set in from that edge, and the right
// edge it builds for every screen line.
#define WINDOW_EDGE_RIGHT          ((Uint16 *)MapGridMetatileBuffer)
#define WINDOW_EDGE_INSETS         (RamMapMetatileBuffer + 2)
#define WINDOW_EDGE_INSET_LINES    128

// Index of DMAxCNT_H, the control half, in a channel's 16-bit registers.
#define DMA_CONTROL_HALF           5

// The canvas: 128x128 pixels, one byte each, in its heap slot and in VRAM at
// BG_CHAR_BLOCK(1) (CANVAS_BYTES).
#define CANVAS_SIZE                128
// The canvas's rows and columns of 8x8 tiles.
#define CANVAS_TILES               (CANVAS_SIZE / 8)
// The byte of canvas pixel (x, y): the canvas is laid out in 8x8 tiles, row by
// row, each tile 64 bytes row by row.
#define CANVAS_PIXEL_OFFSET(x, y)                                              \
    ((((y) / 8 * CANVAS_TILES + (x) / 8) * 8 + ((y) & 7)) * 8 + ((x) & 7))
// The bytes of one 8x8 tile of the canvas; a row of pixels steps from one tile
// to the next by CANVAS_TILE_BYTES - 8.
#define CANVAS_TILE_BYTES      (8 * 8)

// The byte of the first pixel of canvas row y, y not negative.
#define CANVAS_ROW_OFFSET(y)   ((((y) & 7) << 3) + (((y) >> 3) << 10))
// The brightest canvas level: the additive blitters and
// CANVAS_COPY_AND_BRIGHTEN stop at it.
#define CANVAS_LEVEL_BRIGHTEST 63

// The battle view, under the top window and over the menus: screen lines 16 to
// 135.
#define BATTLE_VIEW_TOP        16
#define BATTLE_VIEW_HEIGHT     120
#define BATTLE_VIEW_BOTTOM     (BATTLE_VIEW_TOP + BATTLE_VIEW_HEIGHT)
// The backdrop gradients Azul and Coatlicue write over the battle view, a
// colour a line from BATTLE_VIEW_TOP - 1: each channel a level darker every so
// many lines down, blue every 15, green every 16 and red every 17.
#define GRADIENT_BLUE_LINES    15
#define GRADIENT_GREEN_LINES   16
#define GRADIENT_RED_LINES     17

// Writes one row of BG2's map for the canvas, two tiles at a time.
#define EFFECT_WRITE_CANVAS_MAP_ROW(row, column, offset)                       \
    for ((column) = 0; (column) != 8; (column)++, (offset) += 2)               \
    {                                                                          \
        Sint32 tileIndex;                                                      \
        Sint16 pair;                                                           \
        tileIndex = (row) * 16 + (column) * 2;                                 \
        pair      = ((tileIndex + 1) << 8) | tileIndex;                        \
        *(volatile Sint16 *)((Uint8 *)BG_CANVAS_MAP + (offset)) = pair;        \
    }

// Windows 0 and 1 both cover the battle view: the full width, lines 16 to 135.
#define EFFECT_SET_BATTLE_WINDOWS()                                            \
    (REG_WIN0H = WIN_RANGE(0, DISPLAY_WIDTH),                                  \
     REG_WIN0V = WIN_RANGE(BATTLE_VIEW_TOP, BATTLE_VIEW_BOTTOM),               \
     REG_WIN1H = WIN_RANGE(0, DISPLAY_WIDTH),                                  \
     REG_WIN1V = WIN_RANGE(BATTLE_VIEW_TOP, BATTLE_VIEW_BOTTOM))
// The canvas's first BATTLE_VIEW_HEIGHT lines, which the battle view shows:
// what most of this game's effects clear and fill, leaving the last 8.
#define CANVAS_VIEW_BYTES     (CANVAS_SIZE * BATTLE_VIEW_HEIGHT)

// How far right the narrow canvas is set to show over the party: against the
// screen's right edge.
#define NARROW_CANVAS_PARTY_X (DISPLAY_WIDTH - CANVAS_SIZE)

// A sprite sheet resource opens with its 64 colours, ahead of its compressed
// pictures.
#define SHEET_PALETTE_COLORS  64
#define SHEET_PALETTE_BYTES   (SHEET_PALETTE_COLORS * 2)

// Loads a sprite sheet's colours into the background palette.
#define LOAD_BG_PALETTE(resource)                                              \
    {                                                                          \
        void *palette = slResourceGetTableEntry(resource);                     \
        slWordsCopy((void *)BG_PLTT, palette, SHEET_PALETTE_BYTES);            \
    }

// Load a summon sprite sheet's leading colours into the object palette.
// The caller steps past them to decompress the tiles. Daedalus calls
// slWordsCopy through the linked IWRAM code, the others at its fixed address.
#define LOAD_OBJ_PALETTE(sheet, resource, bytes, copy)                         \
    do                                                                         \
    {                                                                          \
        (sheet) = slResourceGetTableEntry(resource);                           \
        copy((void *)OBJ_PLTT, (sheet), (bytes));                              \
    } while (0)

// The battle background's image as BG1 shows it from BG character block 2, one
// byte a pixel.
#define BATTLE_BACKGROUND_WIDTH  256
#define BATTLE_BACKGROUND_HEIGHT 120
#define BATTLE_BACKGROUND_BYTES                                                \
    (BATTLE_BACKGROUND_WIDTH * BATTLE_BACKGROUND_HEIGHT)
// A background's scroll (BG_SCROLL) is a halfword: a negative scroll is held
// BG_SCROLL_WRAP above itself, and read back by taking it away.
#define BG_SCROLL_WRAP              (1 << 16)
// Two entries of a background map in one word: `left`, then the one to its
// right.
#define MAP_ENTRY_PAIR(left, right) ((Uint32)(right) << 16 | (left))
// The tile BG1 shows around a picture of its own, the last a map entry can
// name.
#define BG1_CLEAR_TILE              1023
// BG character block 2's first tile, counted from BG1's character base.
#define BG1_BLOCK2_FIRST_TILE       (2 * BG_CHAR_SIZE / TILE_SIZE_8BPP)
// The bytes of one 16-colour palette.
#define PALETTE_BANK_BYTES          32
// A word of two palette entries, both `color`, to fill a palette a word at a
// time.
#define COLOR_PAIR(color)           ((color) << 16 | (color))

// A colour's three levels held at RGB_LEVEL_MAX at most; CLAMP also holds them
// at 0 at least.
#define COLOR_LEVELS_CAP(red, green, blue)                                     \
    {                                                                          \
        if ((red) > RGB_LEVEL_MAX)                                             \
        {                                                                      \
            (red) = RGB_LEVEL_MAX;                                             \
        }                                                                      \
        if ((green) > RGB_LEVEL_MAX)                                           \
        {                                                                      \
            (green) = RGB_LEVEL_MAX;                                           \
        }                                                                      \
        if ((blue) > RGB_LEVEL_MAX)                                            \
        {                                                                      \
            (blue) = RGB_LEVEL_MAX;                                            \
        }                                                                      \
    }
#define COLOR_LEVELS_CLAMP(red, green, blue)                                   \
    {                                                                          \
        COLOR_LEVELS_CAP(red, green, blue);                                    \
        if ((red) < 0)                                                         \
        {                                                                      \
            (red) = 0;                                                         \
        }                                                                      \
        if ((green) < 0)                                                       \
        {                                                                      \
            (green) = 0;                                                       \
        }                                                                      \
        if ((blue) < 0)                                                        \
        {                                                                      \
            (blue) = 0;                                                        \
        }                                                                      \
    }

// A picture's dimmed copies: DIMMED_COPIES of it, copy i with every level
// capped at DIMMED_COPY_CAP(i), 7 levels lower than the copy before, copy 0 not
// at all. Thor's ring darkens through copies of the mote pictures, a stat
// reduction's shards through copies of the shard.
#define DIMMED_COPIES         8
#define DIMMED_COPY_CAP(copy) (CANVAS_LEVEL_BRIGHTEST + 1 - (copy) * 7)
// Caps a colour level at cap, and at 0 from below.
#define EFFECT_CAP_LEVEL(level, cap)                                           \
    {                                                                          \
        if ((level) > (cap))                                                   \
            (level) = (cap);                                                   \
        if ((level) < 0)                                                       \
            (level) = 0;                                                       \
    }

// Window 0 shows the battle view: BG0 to BG2, the sprites and blending.
#define EFFECT_WIN0_LAYERS                                                     \
    (WININ_WIN0_BG0 | WININ_WIN0_BG1 | WININ_WIN0_BG2 | WININ_WIN0_OBJ         \
     | WININ_WIN0_CLR)

// Outside the battle view: BG0 and blending only.
#define EFFECT_WINOUT (WINOUT_WIN01_BG0 | WINOUT_WIN01_CLR | WINOUT_WINOBJ_ALL)

// Get the running effect's canvas and state. Keep the heap table for the
// sheet and the drawing functions the effect loads into RAM.
static inline void *btEffectGetCanvas(HEAP_SLOTS          **heap,
                                      BATTLE_EFFECT_STATE **state)
{
    *heap  = RamHeapSlots;
    *state = (*heap)->battleEffect;
    return (*heap)->battleCanvas;
}

// Opens the canvas layer at its own width: BG2 shows it one pixel a pixel.
#define EFFECT_START_NARROW_CANVAS(bgControl)                                  \
    (btEffectStartCanvasLayer(bgControl), REG_BG2PA = Q_8_8(1))

// A blitter that clips its rectangles to the canvas.
#define EFFECT_CLIP_BOUNDS (COMPOSITE_CLIP_X | COMPOSITE_CLIP_Y)

// The second blitter, the drawing function in the paired heap slot.
#define ALT_BLITTER        (RamHeapSlots->ramCodePaired)

// Builds a blitter for the canvas in heap slot `slot`, for one clip, mirror and
// blend mode (BLITTER_ADDITIVE to BLITTER_COPY): where both are constants they
// go packed into one word to btEffectLoadBlitter, the shorter call, and
// otherwise to btEffectBuildBlitter as they are, as every glint draw and
// mirrored pair that picks its flags or its mode at run time needs.
#define EFFECT_LOAD_BLITTER(slot, flags, mode)                                 \
    (__builtin_constant_p((flags) | (mode) << 4)                               \
         ? btEffectLoadBlitter(slot, (flags) | (mode) << 4)                    \
         : btEffectBuildBlitter(slot, 7, 7, flags, mode))

// Sets what the canvas transfer leaves in the canvas after each copy.
#define EFFECT_SET_TRANSFER(state, mode, value)                                \
    ((state)->transferMode = (mode), (state)->transferValue = (value))

// Sets the transfer, then starts copying the canvas to VRAM once a tick.
#define EFFECT_START_TRANSFER(state, mode, value)                              \
    (EFFECT_SET_TRANSFER(state, mode, value),                                  \
     slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK))

// Presents the canvas and waits for the next tick.
#define EFFECT_PRESENT_CANVAS(state) ((state)->transferPending = 1, slSynch(1))

// Waits until a VBlank has passed since the one that last copied the canvas.
#define WAIT_TRANSFER(state)                                                   \
    /* DEAD: the first read goes unused, but the ROM keeps both loads. */      \
    while ((state)->framesSinceTransfer, (state)->framesSinceTransfer <= 1)

// The usual end of an effect's tick: counts down the targets' flash timers,
// then presents the canvas.
#define EFFECT_END_TICK(state)                                                 \
    (btEffectCountDownBattlerTints(), EFFECT_PRESENT_CANVAS(state))

// Frees the two blitters, the second first.
#define EFFECT_RELEASE_BLITTERS()                                              \
    (slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED),                             \
     slHeapSlotRelease(HEAP_SLOT_RAM_CODE))

// The usual end of a canvas effect: the transfer, the blitters, then the canvas
// layer.
#define EFFECT_FINISH_CANVAS()                                                 \
    (slCloseEvent(btEffectTransferCanvas),                                     \
     EFFECT_RELEASE_BLITTERS(),                                                \
     btEffectEndCanvasLayer())

// The same for an effect that drew through one blitter.
#define EFFECT_FINISH_CANVAS_ONE_BLITTER()                                     \
    (slCloseEvent(btEffectTransferCanvas),                                     \
     slHeapSlotRelease(HEAP_SLOT_RAM_CODE),                                    \
     btEffectEndCanvasLayer())

// The visible part of the stretched canvas is DISPLAY_WIDTH / 2 pixels wide.
// Measure x from its centre, using the sign bit to round the shift toward zero.
static inline Sint32 btEffectCenteredViewX(Sint32 screenX)
{
    Sint32 bias = (screenX & 0x80000000u) >> 31;

    return ((screenX + bias) >> 1) - DISPLAY_WIDTH / 4;
}

// A screen x in pixels from the centre of the double-width canvas. Bias
// negative positions before the shift so odd positions round towards zero.
static inline Sint32 btEffectCenteredCanvasX(Sint32 screenX)
{
    Sint32 bias = screenX < 0;

    return ((screenX + bias) >> 1) - CANVAS_SIZE / 2;
}

// Shows the canvas stretched to twice its width, `top` sixteenths of its colour
// added over what lies under it.
#define EFFECT_SHOW_WIDE_CANVAS(top)                                           \
    (REG_DISPCNT  = EFFECT_DISPCNT,                                            \
     REG_BG2PA    = Q_8_8(0.5),                                                \
     REG_BLDALPHA = EFFECT_BLEND_CANVAS(top),                                  \
     REG_BLDCNT   = BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL)

// A line's 16.16 sideways sway as its BG2X value in state->bg2xLines, which the
// wave HBlank DMA writes line by line. BG2X counts 256ths of a canvas pixel, so
// a sway of toFIXED(n) moves the line n / 4 canvas pixels: n / 2 screen pixels
// where the canvas is shown at twice its width.
#define CANVAS_WAVE_BG2X(sway) ((sway) >> 10)

// Which way btEffectWipeCanvas sweeps.
typedef enum CANVAS_WIPE_DIRECTION
{
    CANVAS_WIPE_DOWN,  // top to bottom
    CANVAS_WIPE_ACROSS // left to right
} CANVAS_WIPE_DIRECTION;

// What btEffectWipeCanvas leaves behind it.
typedef enum CANVAS_FILL
{
    CANVAS_WIPE_FILL, // colour 1, which its callers make black first
    CANVAS_WIPE_CLEAR // colour 0: the canvas cleared
} CANVAS_FILL;

void btEffectAdvanceBg2OnInterval(void);

void btEffectProcessPendingBlock2Transfer(void);
void btDisplayApplyBg2Affine(void);
// Sets up the canvas tile map on BG1.
void btEffectSetupCanvasTileMap(void);
// Marks the transition done and shows the battle view again.
void btEffectHideBg1AndRestoreBackdrop(void);
void btEffectTransferFullScreenImage(void);

void btEffectBuildCanvasTilemap(void);

void btEffectArmPaletteHBlankDMA(void);

// VBlank window-0 HBlank DMA helper (battle_effect_display.c, used by
// effects/falling.c).
void btEffectArmWin0HBlankDMA(void);

#endif
