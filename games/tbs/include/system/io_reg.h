#ifndef ALCHEMY_SYSTEM_IO_REG_H
#define ALCHEMY_SYSTEM_IO_REG_H

// GBA hardware I/O registers, DMA, timers, sound, interrupts, and memory
// bounds.

#include "types.h"
#include "static_assert.h"

// The io_reg group. The hardware's I/O registers, each `REG_` and GBATEK's name
// where GBATEK names it, and their bits.

// Mode, layers, windows.
#define REG_DISPCNT                (*(volatile Uint16 *)0x04000000)
// Blank flags and IRQs.
#define REG_DISPSTAT               (*(volatile Uint16 *)0x04000004)
// DISPSTAT's interrupt enables; each is DISPSTAT_VBLANK_INTR shifted by its
// IRQ_ number.

// At the start of each VBlank.
#define DISPSTAT_VBLANK_INTR       0x0008
// At the end of each line.
#define DISPSTAT_HBLANK_INTR       0x0010
// On the DISPSTAT_VCOUNT_LINE line.
#define DISPSTAT_VCOUNT_INTR       0x0020
// DISPSTAT's high byte: the line the VCount interrupt fires on (the LYC
// compare).
#define DISPSTAT_VCOUNT_LINE(line) ((line) << 8)
// Line being drawn, 0..227.
#define REG_VCOUNT                 (*(volatile Uint16 *)0x04000006)
// The lines REG_VCOUNT counts through in a tick: the DISPLAY_HEIGHT drawn and
// those of VBlank. A line's HBlank comes before the next line is drawn, the
// last line's before line 0.
#define DISPLAY_TOTAL_LINES        228
// Each background's control: its priority, tile and map blocks, colours and
// size, composed from the BGCNT_ values below.

// BG1.
#define REG_BG1CNT                 (*(volatile Uint16 *)0x0400000a)
// BG2.
#define REG_BG2CNT                 (*(volatile Uint16 *)0x0400000c)
// BG3.
#define REG_BG3CNT                 (*(volatile Uint16 *)0x0400000e)

// Draw order, 0 in front to 3 behind.
#define BGCNT_PRIORITY(n)          (n)
// The 16 KB character block, 0 to 3, the layer's tiles are read from.
#define BGCNT_CHAR_BASE(block)     ((block) << 2)
// Applies REG_MOSAIC's block size.
#define BGCNT_MOSAIC               0x0040
// 8bpp tiles, not 16-colour 4bpp ones.
#define BGCNT_256_COLORS           0x0080
// The 2 KB screen block, 0 to 31, the layer's map is read from.
#define BGCNT_SCREEN_BASE(block)   ((block) << 8)
// Affine backgrounds only: wrap around off the layer's area, which is otherwise
// transparent.
#define BGCNT_WRAP                 0x2000
// The background's size: for an affine one, 0 to 3 are 128, 256, 512 and 1024
// pixels square.
#define BGCNT_SIZE(n)              ((n) << 14)

// REG_DISPCNT's video modes and bits: each _ON bit shows its layer or turns its
// window on.
typedef enum DISPLAY_CONTROL
{
    DISPCNT_MODE_0     = 0x0000, // Four text backgrounds.
    DISPCNT_MODE_1     = 0x0001, // BG0 and BG1 text, BG2 affine.
    DISPCNT_MODE_2     = 0x0002, // BG2 and BG3 affine.
    // Sprite tiles in one run, not a 2D sheet.
    DISPCNT_OBJ_1D_MAP = 0x0040,
    DISPCNT_BG0_ON     = 0x0100,
    DISPCNT_BG1_ON     = 0x0200,
    DISPCNT_BG2_ON     = 0x0400,
    DISPCNT_BG3_ON     = 0x0800,
    DISPCNT_OBJ_ON     = 0x1000,
    DISPCNT_WIN0_ON    = 0x2000,
    DISPCNT_WIN1_ON    = 0x4000,
    // The sprite window OBJ_MODE_WINDOW draws.
    DISPCNT_OBJWIN_ON  = 0x8000
} DISPLAY_CONTROL;

// REG_DISPCNT's three video mode bits, which hold a DISPCNT_MODE_ value.
#define DISPCNT_MODE_MASK        0x0007

// The text backgrounds' scroll offsets, write-only: the map pixel, 0 to 511, at
// the screen's left edge (HOFS) or top edge (VOFS).
#define REG_BG1HOFS              (*(volatile Uint16 *)0x04000014) // BG1, horizontal
#define REG_BG1VOFS              (*(volatile Uint16 *)0x04000016) // BG1, vertical
#define REG_BG2HOFS              (*(volatile Uint16 *)0x04000018) // BG2, horizontal
#define REG_BG2VOFS              (*(volatile Uint16 *)0x0400001a) // BG2, vertical
#define REG_BG3HOFS              (*(volatile Uint16 *)0x0400001c) // BG3, horizontal
#define REG_BG3VOFS              (*(volatile Uint16 *)0x0400001e) // BG3, vertical

// The BG2/BG3 affine matrix entries are signed 8.8 fixed point: texels stepped
// per screen pixel.
#define Q_8_8(n)                 ((Sint16)((n) * 256))

// The affine backgrounds' matrices and origins, write-only.
#define REG_BG2PA                (*(volatile Uint16 *)0x04000020) // BG2: x step a pixel
#define REG_BG2PB                (*(volatile Uint16 *)0x04000022) // BG2: x step a line
#define REG_BG2PC                (*(volatile Uint16 *)0x04000024) // BG2: y step a pixel
#define REG_BG2PD                (*(volatile Uint16 *)0x04000026) // BG2: y step a line
#define REG_BG2X                 (*(volatile Sint32 *)0x04000028) // BG2: origin x
#define REG_BG2Y                 (*(volatile Sint32 *)0x0400002c) // BG2: origin y
#define REG_BG3PA                (*(volatile Uint16 *)0x04000030) // BG3: x step a pixel
#define REG_BG3PB                (*(volatile Uint16 *)0x04000032) // BG3: x step a line
#define REG_BG3PC                (*(volatile Uint16 *)0x04000034) // BG3: y step a pixel
#define REG_BG3PD                (*(volatile Uint16 *)0x04000036) // BG3: y step a line
#define REG_BG3X                 (*(volatile Sint32 *)0x04000038) // BG3: origin x
#define REG_BG3Y                 (*(volatile Sint32 *)0x0400003c) // BG3: origin y

// The screen's size in pixels.
#define DISPLAY_WIDTH            240
#define DISPLAY_HEIGHT           160
// The screen's size in 8-pixel tiles.
#define DISPLAY_TILE_WIDTH       (DISPLAY_WIDTH / 8)
#define DISPLAY_TILE_HEIGHT      (DISPLAY_HEIGHT / 8)

// The two windows' edges, each a WIN_RANGE value in pixels.
#define REG_WIN0H                (*(volatile Uint16 *)0x04000040) // window 0, left and right
#define REG_WIN1H                (*(volatile Uint16 *)0x04000042) // window 1, left and right
#define REG_WIN0V                (*(volatile Uint16 *)0x04000044) // window 0, top and bottom
#define REG_WIN1V                (*(volatile Uint16 *)0x04000046) // window 1, top and bottom

// A REG_WINxH or REG_WINxV value: the window covers start up to, but not
// including, end.
#define WIN_RANGE(start, end)    (((start) << 8) | (end))
// What windows 0 and 1 show.
#define REG_WININ                (*(volatile Uint16 *)0x04000048)
// What the rest shows.
#define REG_WINOUT               (*(volatile Uint16 *)0x0400004a)

// REG_WININ: the layers shown inside window 0 (low byte) and window 1 (high
// byte). CLR lets the colour effect of REG_BLDCNT apply there.
#define WININ_WIN0_BG0           0x0001 // window 0: BG0
#define WININ_WIN0_BG1           0x0002 // window 0: BG1
#define WININ_WIN0_BG2           0x0004 // window 0: BG2
#define WININ_WIN0_BG3           0x0008 // window 0: BG3
#define WININ_WIN0_OBJ           0x0010 // window 0: sprites
#define WININ_WIN0_CLR           0x0020 // window 0: the colour effect
#define WININ_WIN0_ALL           0x003f // window 0: everything
#define WININ_WIN1_BG0           0x0100 // window 1: BG0
#define WININ_WIN1_BG1           0x0200 // window 1: BG1
#define WININ_WIN1_BG2           0x0400 // window 1: BG2
#define WININ_WIN1_BG3           0x0800 // window 1: BG3
#define WININ_WIN1_OBJ           0x1000 // window 1: sprites
#define WININ_WIN1_CLR           0x2000 // window 1: the colour effect
#define WININ_WIN1_ALL           0x3f00 // window 1: everything

// REG_WINOUT: the layers shown outside both windows (low byte) and inside the
// sprite window (high byte).
#define WINOUT_WIN01_BG0         0x0001 // outside: BG0
#define WINOUT_WIN01_BG1         0x0002 // outside: BG1
#define WINOUT_WIN01_BG2         0x0004 // outside: BG2
#define WINOUT_WIN01_BG3         0x0008 // outside: BG3
#define WINOUT_WIN01_OBJ         0x0010 // outside: sprites
#define WINOUT_WIN01_CLR         0x0020 // outside: the colour effect
#define WINOUT_WIN01_ALL         0x003f // outside: everything
#define WINOUT_WINOBJ_BG0        0x0100 // sprite window: BG0
#define WINOUT_WINOBJ_BG1        0x0200 // sprite window: BG1
#define WINOUT_WINOBJ_BG2        0x0400 // sprite window: BG2
#define WINOUT_WINOBJ_BG3        0x0800 // sprite window: BG3
#define WINOUT_WINOBJ_OBJ        0x1000 // sprite window: sprites
#define WINOUT_WINOBJ_CLR        0x2000 // sprite window: the colour effect
#define WINOUT_WINOBJ_ALL        0x3f00 // sprite window: everything

// Mosaic block sizes.
#define REG_MOSAIC               (*(volatile Uint16 *)0x0400004c)
// Colour effect, targets.
#define REG_BLDCNT               (*(volatile Uint16 *)0x04000050)

// REG_BLDCNT: the first target layers, the colour effect, then the second
// target layers that a blend mixes the first ones with.
#define BLDCNT_TGT1_BG0          0x0001 // first target: BG0
#define BLDCNT_TGT1_BG1          0x0002 // first target: BG1
#define BLDCNT_TGT1_BG2          0x0004 // first target: BG2
#define BLDCNT_TGT1_BG3          0x0008 // first target: BG3
#define BLDCNT_TGT1_OBJ          0x0010 // first target: sprites
#define BLDCNT_TGT1_BD           0x0020 // first target: the backdrop
#define BLDCNT_TGT1_ALL          0x003f // first target: every layer
#define BLDCNT_EFFECT_NONE       0x0000 // no effect, the targets as drawn
#define BLDCNT_EFFECT_BLEND      0x0040 // weighted by REG_BLDALPHA
#define BLDCNT_EFFECT_LIGHTEN    0x0080 // towards white by REG_BLDY
#define BLDCNT_EFFECT_DARKEN     0x00c0 // towards black by REG_BLDY
#define BLDCNT_TGT2_BG0          0x0100 // second target: BG0
#define BLDCNT_TGT2_BG1          0x0200 // second target: BG1
#define BLDCNT_TGT2_BG2          0x0400 // second target: BG2
#define BLDCNT_TGT2_BG3          0x0800 // second target: BG3
#define BLDCNT_TGT2_OBJ          0x1000 // second target: sprites
#define BLDCNT_TGT2_BD           0x2000 // second target: the backdrop
#define BLDCNT_TGT2_ALL          0x3f00 // second target: every layer

// the blend's weights
#define REG_BLDALPHA             (*(volatile Uint16 *)0x04000052)
// A blend weight's full strength: BLEND_ALPHA(BLEND_WEIGHT_MAX, 0) shows only
// the top layer.
#define BLEND_WEIGHT_MAX         16
// A REG_BLDALPHA value: top and bottom are the two targets' weights, out of
// BLEND_WEIGHT_MAX.
#define BLEND_ALPHA(top, bottom) ((top) | ((bottom) << 8))
// Fade level, 0 to 16.
#define REG_BLDY                 (*(volatile Uint16 *)0x04000054)
// REG_BLDY's whole fade: the targets drawn all white, or all black.
#define BLEND_FADE_MAX           16

// BG0HOFS as an address for a DMA: copies of BgScrollWork over all four
// backgrounds' scroll registers start here, and Mind Read's HBlank DMA writes
// one halfword a line into it.
#define REG_BG0HOFS              ((void *)0x04000010)

// DMA channel 0's registers as halfwords, for the line scrolls that set the
// whole channel up.
#define REG_DMA0                 ((volatile Uint16 *)0x040000b0)
// A DMA channel's control, DMAxCNT_H, as a halfword after its source,
// destination and count (GBATEK "GBA DMA Transfers").
#define DMA_CNT_H_INDEX          5

// DMA channel 3's registers as words: the channel slDMAXCopy copies with.
#define REG_DMA3                 ((volatile Uint32 *)0x040000d4)

// The start of the 32 KB of IWRAM, the CPU's fast internal work memory.
#define IWRAM_START              0x03000000
// The start of the 256 KB of EWRAM, the slower external work memory.
#define EWRAM_START              0x02000000
// The end of EWRAM: the limit the EWRAM heap's allocators test.
#define EWRAM_END                0x02040000

// Timer 3's reload value and control as one word; it paces the serial
// transfers.
#define REG_TM3CNT               (*(volatile Uint32 *)0x0400010c)
// Timer 3's control.
#define REG_TM3CNT_H             (*(volatile Uint16 *)0x0400010e)

// TMxCNT_H flags.
#define TIMER_INTR_ENABLE        0x0040
// Starts the timer counting.
#define TIMER_ENABLE             0x0080
// Counts every 256 cycles, 65536 times a second.
#define TIMER_256CLK             0x0002

// DMAxCNT_H flags. A 32-bit control word takes them shifted above its count:
// (DMA_ENABLE | DMA_32BIT) << 16 | words.
#define DMA_DEST_INC             0x0000 // destination steps up
#define DMA_DEST_DEC             0x0020 // destination steps down
#define DMA_DEST_FIXED           0x0040 // destination stays, as for a register
#define DMA_DEST_RELOAD          0x0060 // steps up, back to its start each repeat
#define DMA_SRC_INC              0x0000 // source steps up
#define DMA_SRC_DEC              0x0080 // source steps down
#define DMA_SRC_FIXED            0x0100 // source stays, as for a fill
#define DMA_REPEAT               0x0200 // runs again at each start condition
#define DMA_16BIT                0x0000 // moves halfwords
#define DMA_32BIT                0x0400 // moves words
#define DMA_DREQ_ON              0x0800 // channel 3: the cartridge requests it
#define DMA_START_NOW            0x0000 // as soon as it's enabled
#define DMA_START_VBLANK         0x1000
#define DMA_START_HBLANK         0x2000
#define DMA_START_SPECIAL        0x3000 // channels 1 and 2: a sound FIFO's request
#define DMA_INTR_ENABLE          0x4000 // an interrupt when it ends
#define DMA_ENABLE               0x8000 // arms the channel

// DMA_ENABLE in a channel's 32-bit count and control word, which the hardware
// clears once the transfer is done.
#define DMA_BUSY                 ((Uint32)DMA_ENABLE << 16)
// A DMA control's start timing (bits 12 and 13), cartridge request (bit 11) and
// repeat (bit 9): the bits cleared before a channel is stopped.
#define DMA_START_TIMING_DRQ_REPEAT                                            \
    (DMA_START_SPECIAL | DMA_DREQ_ON | DMA_REPEAT)

// DMA control words: copy n words or halfwords at once, fill n words from one
// fixed source word, or one halfword or word each HBlank to a register reloaded
// every line (a scanline table that drives a window edge, a scroll or an affine
// register).
#define DMA_COPY_WORDS(n)     ((DMA_ENABLE | DMA_32BIT) << 16 | (n))
#define DMA_FILL_HALFWORDS(n) ((DMA_ENABLE | DMA_SRC_FIXED) << 16 | (n))
#define DMA_FILL_WORDS(n)     ((DMA_ENABLE | DMA_32BIT | DMA_SRC_FIXED) << 16 | (n))
#define DMA_COPY_HALFWORDS(n) (DMA_ENABLE << 16 | (n))
// n halfwords copied from the last back to the first, source and destination
// stepping down, so that a run can move up over itself.
#define DMA_COPY_HALFWORDS_DOWN(n)                                             \
    ((DMA_ENABLE | DMA_SRC_DEC | DMA_DEST_DEC) << 16 | (n))
// A halfword each HBlank, as for a scroll or a window edge.
#define DMA_HBLANK_HALFWORD_PER_LINE                                           \
    ((DMA_ENABLE | DMA_START_HBLANK | DMA_REPEAT | DMA_DEST_RELOAD) << 16 | 1)
// n words each HBlank, as for the affine registers of a background written
// together.
#define DMA_HBLANK_WORDS_PER_LINE(n)                                           \
    ((DMA_ENABLE | DMA_START_HBLANK | DMA_REPEAT | DMA_DEST_RELOAD             \
      | DMA_32BIT)                                                             \
         << 16                                                                 \
     | (n))
// A word each HBlank, as for a pair of registers written together.
#define DMA_HBLANK_WORD_PER_LINE DMA_HBLANK_WORDS_PER_LINE(1)

// BIOS CpuSet control flags, above its count.
#define CPU_SET_SRC_FIXED        0x01000000
// Words rather than halfwords.
#define CPU_SET_32BIT            0x04000000

// The system library's functions that the SDK's units call. They cannot include
// system.h, so the prototypes are here with the constants they take. The BIOS
// CpuSet call (system/bios.s): copies or fills by halfwords or words, as the
// CPU_SET_ flags above the count say.
void   BiosCpuSet(const void *src, void *dest, Uint32 control);
// The C library's signed division and remainder (system/sl_div.s), which
// `/` and `%` compile to; declared for the functions that call them by name.
Sint32 __divsi3(Sint32 numerator, Sint32 denominator);
Sint32 __modsi3(Sint32 numerator, Sint32 denominator);

// BG0's control (BGCNT_).
#define REG_BG0CNT         (*(volatile Uint16 *)0x04000008)
// BG0's vertical scroll.
#define REG_BG0VOFS        (*(volatile Uint16 *)0x04000012)
// Direct sound's mixing: volumes, speakers, timers and FIFO resets.
#define REG_SOUNDCNT_H     (*(volatile Uint16 *)0x04000082)

// SOUNDCNT_H flags: the mixing volumes, then each direct sound channel's
// speakers, timer and FIFO reset.

// Sounds 1 to 4 at full volume.
#define SOUND_CGB_MIX_FULL 0x0002
// Direct sound A at full, not half.
#define SOUND_A_MIX_FULL   0x0004
// Direct sound B at full, not half.
#define SOUND_B_MIX_FULL   0x0008
// Sounds 1 to 4 and both direct sound channels all at full volume.
#define SOUND_ALL_MIX_FULL                                                     \
    (SOUND_CGB_MIX_FULL | SOUND_A_MIX_FULL | SOUND_B_MIX_FULL)
// A to the right speaker.
#define SOUND_A_RIGHT_OUTPUT 0x0100
// A to the left speaker.
#define SOUND_A_LEFT_OUTPUT  0x0200
// A plays at timer 0's rate.
#define SOUND_A_TIMER_0      0x0000
// Empties A's FIFO.
#define SOUND_A_FIFO_RESET   0x0800
// B to the right speaker.
#define SOUND_B_RIGHT_OUTPUT 0x1000
// B to the left speaker.
#define SOUND_B_LEFT_OUTPUT  0x2000
// B plays at timer 0's rate.
#define SOUND_B_TIMER_0      0x0000
// Empties B's FIFO.
#define SOUND_B_FIFO_RESET   0x8000

// Output bias, rate.
#define REG_SOUNDBIAS        (*(volatile Uint16 *)0x04000088)
// A's samples, 4 a write.
#define REG_FIFO_A           (*(volatile Uint32 *)0x040000a0)
// B's samples, 4 a write.
#define REG_FIFO_B           (*(volatile Uint32 *)0x040000a4)

// The four DMA channels: source, destination, then the count with the control
// halfword (CNT_H, the DMA_ flags) above it.
#define REG_DMA0SAD          (*(volatile Uint32 *)0x040000b0) // channel 0: source
#define REG_DMA0DAD          (*(volatile Uint32 *)0x040000b4) // channel 0: destination
#define REG_DMA0CNT                                                            \
    (*(volatile Uint32 *)0x040000b8)                   // channel 0: count,
                                                       // control
#define REG_DMA0CNT_H (*(volatile Uint16 *)0x040000ba) // channel 0: control
#define REG_DMA1SAD   (*(volatile Uint32 *)0x040000bc) // channel 1: source
#define REG_DMA1DAD   (*(volatile Uint32 *)0x040000c0) // channel 1: destination
#define REG_DMA1CNT                                                            \
    (*(volatile Uint32 *)0x040000c4)                   // channel 1: count,
                                                       // control
#define REG_DMA1CNT_H (*(volatile Uint16 *)0x040000c6) // channel 1: control
#define REG_DMA2SAD   (*(volatile Uint32 *)0x040000c8) // channel 2: source
#define REG_DMA2DAD   (*(volatile Uint32 *)0x040000cc) // channel 2: destination
#define REG_DMA2CNT                                                            \
    (*(volatile Uint32 *)0x040000d0)                   // channel 2: count,
                                                       // control
#define REG_DMA2CNT_H (*(volatile Uint16 *)0x040000d2) // channel 2: control
#define REG_DMA3SAD   (*(volatile Uint32 *)0x040000d4) // channel 3: source
#define REG_DMA3DAD   (*(volatile Uint32 *)0x040000d8) // channel 3: destination
#define REG_DMA3CNT                                                            \
    (*(volatile Uint32 *)0x040000dc)                   // channel 3: count,
                                                       // control
#define REG_DMA3CNT_H        (*(volatile Uint16 *)0x040000de) // channel 3: control

// Timers 0 to 2: CNT_L is the reload value, and reads back the count; CNT_H
// takes the TIMER_ flags.
#define REG_TM0CNT_L         (*(volatile Uint16 *)0x04000100) // timer 0: reload
#define REG_TM0CNT_H         (*(volatile Uint16 *)0x04000102) // timer 0: control
#define REG_TM1CNT_L         (*(volatile Uint16 *)0x04000104) // timer 1: reload
#define REG_TM1CNT_H         (*(volatile Uint16 *)0x04000106) // timer 1: control
#define REG_TM2CNT_L         (*(volatile Uint16 *)0x04000108) // timer 2: reload
#define REG_TM2CNT_H         (*(volatile Uint16 *)0x0400010a) // timer 2: control

// The interrupts enabled.
#define REG_IE               (*(volatile Uint16 *)0x04000200)
// Pending; a 1 written clears.
#define REG_IF               (*(volatile Uint16 *)0x04000202)
// Cartridge wait states.
#define REG_WAITCNT          (*(volatile Uint16 *)0x04000204)
// WAITCNT's slowest SRAM wait (bits 1 and 0), 8 cycles, pret's WAITCNT_SRAM_8:
// the wait the flash functions read the chip with; programming and erasing use
// the chip's wait[0], then restore it.
#define WAITCNT_SRAM_SLOWEST 0x0003
// WAITCNT's SRAM wait bits.
#define WAITCNT_SRAM_MASK    0x0003
// All interrupts' master switch.
#define REG_IME              (*(volatile Uint16 *)0x04000208)

// ROM wait states 3 and 1 with the prefetch buffer on, SRAM at 4; written by
// the power-on set-up.
#define WAITCNT_GAME         0x4014

// The irq group. The hardware's interrupt sources and the interrupt handler
// table. The hardware's interrupt sources: each one's bit number in IE and IF,
// and its slot in IrqHandlers.
enum
{
    IRQ_VBLANK,
    IRQ_HBLANK,
    IRQ_VCOUNT,
    IRQ_TIMER0,
    IRQ_TIMER1,
    IRQ_TIMER2,
    IRQ_TIMER3,
    IRQ_SERIAL,
    IRQ_DMA0,
    IRQ_DMA1,
    IRQ_DMA2,
    IRQ_DMA3,
    IRQ_KEYPAD,
    IRQ_GAMEPAK,
    IRQ_COUNT
};

// The interrupt sources' bits in REG_IE and REG_IF.
#define INTR_FLAG_VBLANK  (1 << IRQ_VBLANK)
#define INTR_FLAG_TIMER3  (1 << IRQ_TIMER3)
#define INTR_FLAG_SERIAL  (1 << IRQ_SERIAL)
#define INTR_FLAG_KEYPAD  (1 << IRQ_KEYPAD)
#define INTR_FLAG_GAMEPAK (1 << IRQ_GAMEPAK)

// An interrupt source's handler, called by the IWRAM dispatcher.
typedef void (*INTERRUPT_HANDLER)(void);

// The dma group. DMA channel registers, and the DMA and CPU fills. A DMA
// channel's registers (DMAxSAD, DMAxDAD, DMAxCNT).
typedef struct DMA_REGISTERS
{
    Uint32 src;
    Uint32 dest;
    Uint32 control; // The count in the low half, DMAxCNT_H's flags above it.
} DMA_REGISTERS;

STATIC_ASSERT(sizeof(DMA_REGISTERS) == 12);
STATIC_ASSERT(offsetof(DMA_REGISTERS, dest) == 4);
STATIC_ASSERT(offsetof(DMA_REGISTERS, control) == 8);

// DMA3, the channel the game copies with, as its three registers.
#define DMA3 ((volatile DMA_REGISTERS *)REG_DMA3)

#endif
