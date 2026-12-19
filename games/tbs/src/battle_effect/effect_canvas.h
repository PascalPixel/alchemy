#ifndef ALCHEMY_EFFECT_CANVAS_H
#define ALCHEMY_EFFECT_CANVAS_H

// Display registers, scanline effects and pixel offsets for the battle canvas.

#include "battle_effect_internal.h"

// The battle screen's display mode while an effect plays: background mode 1
// with BG0 to BG2, sprites and both windows on.
#define EFFECT_DISPCNT                                                         \
    (DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON     \
     | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON)

// Window 0, the battle view, shows BG0 to BG2, sprites and blending. Effects
// pick window 1's layers themselves.
#define EFFECT_WIN0_LAYERS                                                     \
    (WININ_WIN0_BG0 | WININ_WIN0_BG1 | WININ_WIN0_BG2 | WININ_WIN0_OBJ         \
     | WININ_WIN0_CLR)

// Outside the battle view: BG0 and blending only.
#define EFFECT_WINOUT    (WINOUT_WIN01_BG0 | WINOUT_WIN01_CLR | WINOUT_WINOBJ_ALL)

// Index of DMAxCNT_H, the control half, in a channel's 16-bit registers.
#define DMA_CONTROL_HALF 5

// Stops a DMA channel and reads its control back, so the stop takes effect
// before the channel is set up again.
static inline void btDMAStop(volatile Uint16 *channel)
{
    channel[DMA_CONTROL_HALF] &= (Uint16)~DMA_START_TIMING_DRQ_REPEAT;
    channel[DMA_CONTROL_HALF] &= (Uint16)~DMA_ENABLE;
    (void)channel[DMA_CONTROL_HALF];
}

// The canvas's rows and columns of 8x8 tiles.
#define CANVAS_TILES (CANVAS_SIZE / 8)
// The byte of canvas pixel (x, y): the canvas is laid out in 8x8 tiles, row by
// row, each tile 64 bytes row by row.
#define CANVAS_PIXEL_OFFSET(x, y)                                              \
    ((((y) / 8 * CANVAS_TILES + (x) / 8) * 8 + ((y) & 7)) * 8 + ((x) & 7))
// The byte of pixel (x, y) of the battle background: 8x8 tiles of 256 colours,
// 64 bytes each, 32 to a row, from BG_CHAR_BLOCK(2).
#define BACKGROUND_PIXEL_OFFSET(x, y)                                          \
    (((x) & 7) + (((x) / 8) << 6) + (((y) & 7) << 3) + (((y) / 8) << 11))

// The battle view, under the top window and over the menus: screen lines 16 to
// 135.
#define BATTLE_VIEW_TOP    16
#define BATTLE_VIEW_HEIGHT 120
#define BATTLE_VIEW_BOTTOM (BATTLE_VIEW_TOP + BATTLE_VIEW_HEIGHT)

// Shows the canvas stretched to twice its width, `top` sixteenths of its colour
// added over what lies under it.
#define EFFECT_SHOW_WIDE_CANVAS(top)                                           \
    (REG_DISPCNT  = EFFECT_DISPCNT,                                            \
     REG_BG2PA    = Q_8_8(0.5),                                                \
     REG_BLDALPHA = EFFECT_BLEND_CANVAS(top),                                  \
     REG_BLDCNT   = BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL)

// The battle background's image as BG1 shows it from BG character block 2, one
// byte a pixel.
#define BATTLE_BACKGROUND_WIDTH  256
#define BATTLE_BACKGROUND_HEIGHT 120
#define BATTLE_BACKGROUND_BYTES                                                \
    (BATTLE_BACKGROUND_WIDTH * BATTLE_BACKGROUND_HEIGHT)

// RamMapGridMetatileBuffer as btEffectBuildWindowEdgeTable reads it: window 0's
// right edge, how far each of its lines is set in from that edge, and the right
// edge it builds for every screen line.
#define WINDOW_EDGE_RIGHT       ((Uint16 *)RamMapGridMetatileBuffer)
#define WINDOW_EDGE_INSETS      (RamMapGridMetatileBuffer + 2)
#define WINDOW_EDGE_INSET_LINES 128
#define WINDOW_EDGE_LINES       (WINDOW_EDGE_INSETS + WINDOW_EDGE_INSET_LINES)

// Windows 0 and 1 both cover the battle view: the full width, lines 16 to 135.
#define EFFECT_SET_BATTLE_WINDOWS()                                            \
    (REG_WIN0H = WIN_RANGE(0, DISPLAY_WIDTH),                                  \
     REG_WIN0V = WIN_RANGE(BATTLE_VIEW_TOP, BATTLE_VIEW_BOTTOM),               \
     REG_WIN1H = WIN_RANGE(0, DISPLAY_WIDTH),                                  \
     REG_WIN1V = WIN_RANGE(BATTLE_VIEW_TOP, BATTLE_VIEW_BOTTOM))

// BG2 shows the canvas from screen line 16 down (BG2Y is -16.0), stretched to
// twice its width: the 128x128 canvas across the battle view.
#define EFFECT_SET_CANVAS_AFFINE()                                             \
    (REG_BG2X  = 0,                                                            \
     REG_BG2Y  = -(BATTLE_VIEW_TOP << 8),                                      \
     REG_BG2PA = Q_8_8(0.5),                                                   \
     REG_BG2PB = 0,                                                            \
     REG_BG2PC = 0,                                                            \
     REG_BG2PD = Q_8_8(1))

// Set BG2's horizontal origin in whole canvas pixels. BG2X uses 256ths
// of a pixel, including for negative offsets on the party side.
#define EFFECT_SET_CANVAS_X(x)                                                 \
    do                                                                         \
    {                                                                          \
        REG_BG2X = (x) * 256;                                                  \
    } while (0)

// A line's sideways sway as its BG2X value in state->bg2xLines, which the wave
// HBlank DMA writes line by line. BG2X counts 256ths of a canvas pixel, so a
// sway of toFIXED(n) moves the line n / 4 canvas pixels: n / 2 screen pixels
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

#endif
