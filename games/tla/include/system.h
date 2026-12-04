#ifndef ALCHEMY_SYSTEM_H
#define ALCHEMY_SYSTEM_H

// The system library's one header: its types, its functions and its macros. A
// file that uses the system library includes this and nothing else of it, as a
// Saturn program includes SGL's sgl.h. The name is the staff roll's: under
// Programming, its first heading is `System`.
//
// As SGL's sgl.h takes its types from sl_def.h, this takes the system library's
// types and constants from system/definitions.h and its variables from
// system/globals.h, and keeps the functions: the io_reg, event and irq groups'
// first, then the stub table's prototypes, then each other group's inlines and
// macros in turn.
//
// The inlines only the system library's own parts call are in
// src/system/sl_local.h, not here. Two of them, slSerialAddErrorFlag and
// slUnitMatrixCurrentInline, name a variable's address, and each such inline
// takes a constant-pool label where it is defined; a unit's later functions
// number theirs after it. The game's units never defined those two, and
// gmMainRoutineStateInitDefaults (game/game_units.c) compiles as the ROM has it
// only with its labels numbered as they were.

#include "types.h"
#include "fixed_math.h"
#include "edition.h"
#include "system/definitions.h"
#include "system/globals.h"

// The io_reg group. The hardware's I/O registers and their bits. Stores an RGB
// colour, built in a local of its own, as the palette functions several scenes
// copy store each colour (scene/shared/palette_cycle_fade.c and its kin).
#define SET_RGB(lvalue, r, g, b)                                               \
    do                                                                         \
    {                                                                          \
        int rgb  = RGB(r, g, b);                                               \
        (lvalue) = rgb;                                                        \
    } while (0)

// The event group. Events, their priorities and the event table, with room for
// 24 events.
void   fdPaletteCycleStart(void);

void   slCopyEventWords(Uint32 *dest, Uint32 *src, Uint32 byteCount);
void   slSortEvents(void);
void   slEventNoOperationA(void);
void   slEventNoOperationB(void);
Sint32 slSuspendOverlayEvents(void);
Sint32 slResumeOverlayEvents(void);
void   mnResumeFieldEvents(void);
Sint32 mnSuspendFieldEvents(void);

Sint32 slCountEventsInPass(Sint32 pass);
void   slRunPassBeforeTickEvents(Sint32 pass);

// The irq group. The interrupt sources, their handler table and the resident
// IWRAM code the interrupts enter through.
void   slInstallIWRAMAndIRQs(void);
void   slIRQIgnore(void);

struct AFFINE_TRANSFORM;
struct UNIT;

// The system library's functions in the order of its stub table
// (src/system/stubs.s).
void   slSynch(Sint32 ticks);
void   slInitEvent(void);
Sint32 slSetEvent(EVENT_FUNC callback, Sint32 priority);
Sint32 slCloseEvent(EVENT_FUNC callback);
Sint32 slSuspendEvent(EVENT_FUNC callback);
Sint32 slResumeEvent(EVENT_FUNC callback);
void   slExecuteEvent(Sint32 pass);
Uint32 slRandom(void);
ANGLE  slAtan(FIXED x, FIXED y);
// Returns the integer square root of `value`, rounded down.
Sint32 slSquart(Sint32 value);
FIXED  slSquartFX(FIXED value);
// The sine of `angle`, a whole turn being TRIG_TURN, in 16.16.
FIXED  slSin(ANGLE angle);
// The cosine of `angle`, a whole turn being TRIG_TURN, in 16.16; it falls
// through into slSin a quarter turn on.
FIXED  slCos(ANGLE angle);
void   slVectorAddPolarOffset(FIXED radius, ANGLE angle, FIXED *pos);
void   slIntFunction(Uint32 irq, Sint32 vcount, INTERRUPT_HANDLER handler);
void   slHeapInit(void);
void  *slHeapSlotAllocate(Sint32 slot, Sint32 size);
void  *slHeapSlotAllocateEWRAM(Sint32 slot, Sint32 size);
// Releases heap slot `slot`'s block, and with it every later block of the same
// pool, by setting the pool's next free address back to the block's start.
void   slHeapSlotRelease(Sint32 slot);
// Returns the EWRAM bytes left to allocate, up to the end of EWRAM.
Sint32 slHeapGetRemainingEWRAM(void);
void  *slHeapAllocate(Sint32 size);
void  *slHeapAllocateEWRAM(Sint32 size);
// Releases `buf`, a block taken with no heap slot, and every later block of its
// pool, as slHeapSlotRelease does.
void   slHeapRelease(void *buf);
void   slPrint(const Uint8 *src);
// Prints the last `digits` hexadecimal digits of `value`.
void   slPrintHex(Uint32 value, Sint32 digits);
// Prints the last `digits` characters of `value` in signed decimal.
void   slPrintDecimal(Sint32 value, Sint32 digits);
// Writes `count` blank characters at the debug text cursor and moves it on.
void   slPrintBlanks(Uint32 count);
// As slDecompressTaggedLZ, with the byte LZ decoder.
Sint32 slDecompressByteLZ(const void *src, void *dest);
Sint32 slDecompressTaggedLZ(const void *src, void *dest);
void   slVRAMCacheReset(void);
Sint32 slVRAMCacheFreeEntry(Uint32 no);
Sint32 slVRAMCacheReleaseVRAM(Uint32 no);
Sint32 slVRAMCacheLoad(Uint32 no, Uint32 size, const void *src);
Sint32 slVRAMCacheFindFreeEntry(void);
void   slPrintClear(void);
Sint32 slOAMMatrixAllocateFromTransform(AFFINE_TRANSFORM *src);
void   slOAMAddSpriteAtDepthClamped(void *entry, Sint32 slot);
void   slWindowLoadGraphics(void);
void   slPaletteLoadBasicSpriteColors(void);
// Sets up the one-level matrix stack and makes the current matrix the unit
// matrix.
void   slInitMatrix(void);
void   slUnitMatrixCurrent(void);
void   slPushMatrix(void);
void   slPopMatrix(void);
// Rotates CurrentMatrix about the X, Y and Z axes by `angles`, in that order.
void   slMatrixRotate(Sint32 *angles);
void   slRotX(ANGLE angle);
void   slRotY(ANGLE angle);
void   slRotZ(ANGLE angle);
void   slMatrixTranslateVector(const FIXED *pos);
// Scales CurrentMatrix by `scale` (x, y, z factors in 16.16).
void   slMatrixScaleVector(const VECTOR scale);
// Rotates CurrentMatrix by `angles` and translates it by `pos`.
void   slMatrixRotateTranslate(Sint32 *angles, POINT pos);
// Rotates by `angles`, scales the rows by `scale`, translates by `pos`.
void   slMatrixRotateTranslateScale(Sint32 *angles, POINT pos, VECTOR scale);
void   slLookAtLoad(POINT camera, POINT target);
// Projects `point` through CurrentMatrix into `screen`; returns its scale.
Sint32 slConvert3Dto2D(const FIXED *point, struct PROJECTED_POINT *screen);
// Sets the projection from a vertical field of view (1/65536 turns).
void   slPerspective(Sint32 fieldOfView, FIXED nearDepth, FIXED farDepth);
void   slSetScreenDist(Uint32 focal, Uint32 nearDepth, Uint32 farDepth);
void   slCopyBuildStamp(void);
Sint32 slDummyReturnZero(Sint32 resourceId, const Uint8 *table);
void  *slResourceGetTableEntry(Sint32 resourceId);
void   slResourceReservedNoOperation(Sint32 unused);
void   slOverlayLoad(Uint32 index, void *dest);
void   slScreenFadeToBlack(Sint32 frames);
void   slScreenFadeFromBlack(Sint32 frames);
void   slScreenFadeToWhite(Sint32 frames);
void   slScreenFadeFromWhite(Sint32 frames);
// Starts a fade of any layers, toward white when `bright` is 1, black when 0.
void   slScreenFadeStart(
      Sint8 bright, Sint32 layer, Uint32 start, Sint32 target, Sint32 frames);
void               slScreenFadeWait(void);
// Unused: five empty exports the stub table reserves.
void               slDummyReservedNoOperationA(void);
void               slDummyReservedNoOperationB(void);
void               slDummyReservedNoOperationC(void);
void               slDummyReservedNoOperationD(void);
void               slDummyReservedNoOperationE(void);
void               slSerialInit(void);
// Looks for the link partner and, once connected, does one exchange.
Sint32             slSerialPollAndTransfer(void *send, void *receive);
void               slIOWriteQueueStore8(Uint32 addr, Uint32 value);
void               slIOWriteQueueStore16(Uint32 addr, Uint32 value);
void               slIOWriteQueueStore32(Uint32 addr, Uint32 value);
void               slIOWriteQueueSetBits8(Uint32 addr, Uint32 value);
void               slIOWriteQueueSetBits16(Uint32 addr, Uint32 value);
void               slIOWriteQueueSetBits32(Uint32 addr, Uint32 value);
void               slIOWriteQueueClearBits8(Uint32 addr, Uint32 value);
void               slIOWriteQueueClearBits16(Uint32 addr, Uint32 value);
void               slIOWriteQueueClearBits32(Uint32 addr, Uint32 value);
void               slInputResetKeyRepeat(void);
void               slLookAt(POINT camera, POINT target);
// Waits for the status bits in `mask`; returns this console's multiplayer id.
Uint32             slSerialWaitForStatusMask(Sint32 mask);
void               slSerialRemoveIRQHandlers(void);
// Checks reverb code `code`'s range and returns 0, loading nothing.
Sint32             slSoundLoadReverbCode(Sint32 code);
Sint32             slSerialStartSend(void *src, Sint32 size);
Sint32             slSerialStartReceive(void *dest);
void               slSerialWaitForSend(void);
void               slSerialWaitForReceive(void);
void               slSerialWaitForTransfers(void);
Sint32             slSerialGetActiveTransfers(void);
void               slSerialStepBlockTransfer(void);
Sint32             slSetEventFlags(EVENT_FUNC callback, Uint32 mask);
struct UNIT       *gmUnitGet(Uint32 unitId);
Sint32             slGameFlagGet(Sint32 flag);
#if FIX_FUNCTION_SIGNATURES
Sint32 slGameFlagSet(Sint32 flag);
#endif
void               slGameFlagClear(Sint32 flag);
Uint32             slGameFlagToggle(Sint32 flag);
Sint32             slGameFlagGetByte(Sint32 flag);
#if FIX_FUNCTION_SIGNATURES
Uint32 slGameFlagSetByte(Sint32 flag, Sint32 value);
#endif
Uint8              slGameFlagIncrementByte(Sint32 flag);
Uint8              slGameFlagDecrementByte(Sint32 flag);
Sint32             slGameFlagGetNibble(Uint32 flag);
void               slGameFlagSetNibble(Sint32 flag, Sint32 value);
Sint32             slFindEvent(EVENT_FUNC callback);
// Counts the free blocks of the sprite VRAM cache.
Sint32             slVRAMCacheCountFreeBlocks(void);

// The system library's own functions and globals, by the part each belongs to:
// the tick, random numbers, events, engines and overlays, sprites, matrices,
// fades, resources, windows, the debug text and the link cable.

// The tick and the console: waiting, interrupts, sleep, the cartridge's
// language and its build stamp.
void               slWaitForVBlankInterrupt(void);
void               slVBlankHandler(void);
// The Game Pak interrupt's handler, in IWRAM: stops the console for good once
// the cartridge is pulled (the BIOS's Stop, again after any wake).
void               slHalt(void);
// The BIOS's SoundBias: Off ramps the sound output's bias down before the
// console sleeps, On back up once it wakes, so the speaker does not click.
void               BiosSoundBiasOff(void);
void               BiosSoundBiasOn(void);
// 1 while the CPU is stopped for sleep, until L and R wake it.
extern Uint16      SleepActive;
// The cartridge's first byte, as the link places it: the start of RomStart
// (rom_start.c).
extern const Uint8 RomStart[];

// The cartridge's language, from its header (slGetLanguage).
typedef enum CARTRIDGE_LANGUAGE
{
    CARTRIDGE_LANGUAGE_ENGLISH = 1,
    CARTRIDGE_LANGUAGE_GERMAN,
    CARTRIDGE_LANGUAGE_FRENCH,
    CARTRIDGE_LANGUAGE_ITALIAN,
    CARTRIDGE_LANGUAGE_SPANISH
} CARTRIDGE_LANGUAGE;

Sint32 slGetLanguage(void);

// Random numbers. A random number from 0 to n - 1: n times a 16-bit random
// draw, over 65536.
#define slRandomBelow(n) (slRandom() * (n) >> 16)
// slRandom's seed; Lucky Wheels seeds it with the play time, and a link
// battle's parent sends it as the turn's BattleRandomSeed.
extern Uint32 RandWork;
// The function that runs the queued register writes, which
// slIOWriteQueueFlushPending copies onto its stack and runs.
extern Uint8  slResourceExecuteTransferCode[];
// The size of slResourceExecuteTransferCode.
extern Uint8  slResourceExecuteTransferCodeSize[];

// The engines the main routine runs, how the game starts, and the overlays it
// loads. Engine ids above the scene table's rows, as The Broken Seal's ENGINE_
// values (where 507 is ENGINE_NONE, running nothing): the engines other than
// the field engine, which gmMainRoutineRun runs in place of a scene.
enum
{
    ENGINE_SUPER_LUCKY_DICE = 507, // Super Lucky Dice (fdSuperLuckyDiceRun),
                                   // from Contigo's dealer
    ENGINE_LUCKY_WHEELS     = 508, // Lucky Wheels (fdLuckyWheelsRun)
    ENGINE_LUCKY_DICE       = 509, // Lucky Dice (fdLuckyDiceRun)
    ENGINE_BATTLE           = 510  // a battle; the entrance is the formation
};

Sint32             btRunStub(Sint32 entrance);
void               fdLuckyDiceRun(void);
// The ARM function that resolves a loaded overlay's long branches, run from a
// heap copy by slOverlayLoad.
extern const Uint8 slResourcePatchThumbBranch[];
// The size of slResourcePatchThumbBranch (decompress_tagged_lz.s).
extern Uint8       slResourcePatchThumbBranchCodeSize[];

// Sprites: their depth slots, affine matrices, VRAM and colours.
void               slOAMResetTick(void);
// Queues a sprite at a depth slot of this tick's OAM list (the OAM_DEPTH_ slots
// below). A unit whose ROM code is compiled against another form defines
// OWN_slOAMAddSpriteAtDepth and declares that form itself.
#ifndef OWN_slOAMAddSpriteAtDepth
void slOAMAddSpriteAtDepth(void *entry, Sint32 slot);
#endif
// Builds this tick's OAM list in buffer, a scratch block of OAM_SIZE bytes,
// running its ARM function from a copy on the stack.
void         slOAMBuildBuffer(void *buf);
// Which of the 256 depth slots of OamDepthLists hold sprites this tick, a bit a
// slot; slOAMResetTick clears it.
extern Uint8 OamDepthMasks[];
// The 256 depth slots' list heads that every drawn sprite is linked into
// (slOAMAddSpriteAtDepth); slOAMResetTick empties them each tick.
extern void *OamDepthLists[];
// Depth slots of slOAMAddSpriteAtDepth: a higher slot is drawn in front. The
// windows' sprites, icons and cursors take the slots from OAM_DEPTH_WINDOW up,
// in front of the field engine's and the battle engine's, and OAM_DEPTH_FRONT
// is in front of everything.
#define OAM_DEPTH_WINDOW          240
#define OAM_DEPTH_FRONT           255
// The depth slot the field Psynergy's effect sprites take: in front of every
// actor, whose slots are clamped below OAM_DEPTH_WINDOW, and among the window
// sprites' slots.
#define EFFECT_SPRITE_FRONT_DEPTH 250
struct SPR_ANIMATION;
struct SPR_ANIMATION *fdSpriteAnimationAllocate(Sint32 id);
Sint32                fdSpritePictureCacheFindByTag(Sint32 key);
// Five tables that map a picture's 256 colour indices onto a sprite's palette,
// one for each palette a field sprite can take (field/sprite_color_tables.c).
extern Uint8          SpriteColorTables[][256];
Sint32                slPaletteGetBasicSpriteColors(void);
// Two 16-entry colour maps for 4bpp pixels: the first draws colour 1 as colour
// 10, the second leaves every colour as it is.
extern Uint16         GraphicsExpandNibbleTable[];
Sint32                slVRAMCacheAllocateBlocks(Uint32 id, Uint32 size);
Sint32                slVRAMCacheFreeBlocks(Sint32 id);
Sint32                slVRAMCacheAllocateEntry(Sint32 size);
Sint32                slVRAMCacheReload(Sint32 id, const void *src);

// Matrices and the projection.
void                  slMatrixSetRotateY(ANGLE angle);
// The basic sprite palettes, loaded for the debug text
// (slPaletteGetBasicSpriteColors).
extern const Uint8    SystemBasicColorPalette[];

void                  slTranslate(FIXED x, FIXED y, FIXED z);
// Sets the current matrix's translation and keeps its rotation.
void                  slMatrixSetTranslation(const POINT pos);
void                  slMatrixScaleUniform(FIXED scale);
void                  slScale(FIXED x, FIXED y, FIXED z);
// The far depth well past the battlefield: the largest whole 16.16 number.
#define BATTLE_FAR_DEPTH toFIXED(32767)

// Screen fades.
void                slScreenFadeUpdate(void);

// Resources and decompression. Each resource's ROM address by resource id
// (slResourceGetTableEntry).
extern void        *ResourceDirectoryTable[];
void                slDecompressHalfwords(const void *src, void *dest);
// The halfword LZ decoder that slDecompressHalfwords runs from its stack.
extern const Uint8  slDecompressHalfwordLZ[];
// The size of slDecompressHalfwordLZ, copied onto the stack by
// slDecompressHalfwords.
extern Uint8        slDecompressHalfwordsCodeSize[];
Sint32              slDecompressMoveToFrontLZ(const void *src, void *dest);
Sint32              mnAbilityIconLoadIntoSlot(Sint32 resource, Sint32 index);

// Windows and their text. The window font's 16 colours, loaded as BG palette 15
// (slWindowLoadGraphics).
extern const Uint16 WindowPalette[];

// The link battle timer's heading: `TIME`; `TMPO.` in Spanish, `TEMPS` in
// French.
extern Uint8        LinkTimeLabelString[];

// The debug text and the number strings it prints. Nonzero lets slPrint write;
// the power-on set-up and the credits clear it.
extern Uint8        DebugTextEnabled;
// Where the debug text writes next on its screen in BG0.
extern Uint16      *DebugTextCursor;
// The digits slStringFormatHex and slStringFormatDecimal write, right-aligned
// up to NumberTextHexEnd and NumberTextDecimalEnd.
extern Uint8        NumberTextBuffer[];
// Writes a value to NumberTextBuffer right-aligned: spaces, a sign and its
// decimal digits.
void                slStringFormatDecimal(Sint32);
void                slStringFormatHex(Uint32);
// The hexadecimal digits 0 to F, which slStringFormatHex writes from.
extern const Uint8  StringHexDigits[];
// The end of slStringFormatDecimal's digits: slPrintDecimal prints the last
// places before it.
extern Uint8        NumberTextDecimalEnd[];
// The end of slStringFormatHex's digits: slPrintHex prints the last places
// before it.
extern Uint8        NumberTextHexEnd[];

// Declarations other modules' code shares.
Sint32              fdTilesetAnimationResumeAllStub(void);
Sint32              fdTilesetAnimationSuspendAllStub(void);
void               *memcpy(void *dest, const void *src, unsigned long size);

// The system library's groups.

// The affine group. Sprite rotation and scaling: a sprite's transform and the
// OAM matrices this tick hands out for it.
Sint32 slAffineMatrixBuild(Sint32 angle, Sint32 xScale, Sint32 yScale);

// The dma group. DMA and the BIOS copy service: fills, and one transfer on a
// channel. The BIOS CpuSet service (bios.s).
void   BiosCpuSet(const void *src, void *dest, Uint32 control);

// Stops DMA 0, which a scene may have left copying a line each HBlank: drops
// its start timing and repeat, then its enable, and reads the control back.
#define DMA0_STOP()                                                            \
    {                                                                          \
        volatile Uint16 *dma0  = REG_DMA0;                                     \
        dma0[DMA0_CONTROL]    &= ~DMA_START_TIMING_DRQ_REPEAT;                 \
        dma0[DMA0_CONTROL]    &= ~DMA_ENABLE;                                  \
        dma0[DMA0_CONTROL];                                                    \
    }

// Fills `size` bytes at `destination` with the halfword `value` by DMA3, from a
// volatile copy of it on the stack.
#define DMA_FILL16(value, destination, size)                                   \
    {                                                                          \
        volatile Uint16 fill_ = (value);                                       \
        slDMAXCopy((const void *)&fill_,                                       \
                   (destination),                                              \
                   DMA_FILL_HALFWORDS((size) / 2),                             \
                   REG_DMA3);                                                  \
    }

// Fills `size` bytes at `destination` with the word `value` by DMA3.
#define DMA_FILL32(value, destination, size)                                   \
    {                                                                          \
        volatile Uint32 fill_ = (value);                                       \
        slDMAXCopy((const void *)&fill_,                                       \
                   (destination),                                              \
                   DMA_FILL_WORDS((size) / 4),                                 \
                   REG_DMA3);                                                  \
    }

// DMA_FILL32 through `cell`, a word the caller declares, so that a function
// filling several blocks sets one word before each (fdActorSystemInit's two
// fills).
#define DMA_FILL32_CELL(cell, value, destination, size)                        \
    {                                                                          \
        (cell) = (value);                                                      \
        slDMAXCopy((const void *)&(cell),                                      \
                   (destination),                                              \
                   DMA_FILL_WORDS((size) / 4),                                 \
                   REG_DMA3);                                                  \
    }

// pret's CpuFill32: repeats one word through the BIOS CpuSet service.
#define CPU_FILL32(value, destination, size)                                   \
    {                                                                          \
        volatile Uint32 fill_ = (value);                                       \
        BiosCpuSet((const void *)&fill_,                                       \
                   (destination),                                              \
                   CPU_SET_32BIT | CPU_SET_SRC_FIXED | ((size) / 4));          \
    }

// The BIOS's Stop (SWI 03h): stops the CPU and the screen until an enabled
// interrupt wakes them. The one BIOS call the game makes in place, a swi, which
// no C compiles to; the BIOS's arithmetic and decompression it never calls: the
// system library brings its own.
static __inline__ void BiosStop(void)
{
    // The BIOS's Stop, a swi.
    __asm__ volatile("swi 3");
}

// Starts a transfer on DMA channel `channel`: its source, destination and
// control written in one store. A channel's three registers, source,
// destination and control (GBATEK's DMAxSAD, DMAxDAD and DMAxCNT), take one
// stmia of three registers, which no agscc pattern emits without an ldmia to
// pair it. The arguments are in the registers a call would pass them, as SGL's
// slDMAXCopy takes them.
static __inline__ void slDMAXCopy(const volatile void *src,
                                  volatile void       *dest,
                                  Uint32               control,
                                  volatile Uint32     *channel)
{
    // In the registers its instructions use: dma to r3, srcReg to r0,
    // destReg to r1 and count to r2.
    register volatile Uint32 *dma __asm__("r3")     = channel;
    register Uint32           srcReg __asm__("r0")  = (Uint32)src;
    register Uint32           destReg __asm__("r1") = (Uint32)dest;
    register Uint32           count __asm__("r2")   = control;
    // The channel's three registers in one stmia.
    __asm__ volatile("stmia %2!, {%0, %3, %1}\n\tsub %2, #12"
                     : "+r"(srcReg), "+r"(count)
                     : "r"(dma), "r"(destReg)
                     : "memory", "cc");
}

// Copies `count` words, a constant from 2 to 4, from `source` to `destination`
// with one block load and store: the pointers in r0 and r1, as slDMAXCopy takes
// them, and the words in r2 up. agscc's own block moves leave the pointers to
// the allocator and stop at three words: a 16-byte struct copy compiles to 12
// and 4, and a struct copy of two or three words does not match either.
static __inline__ void slCopyWords(volatile void       *destination,
                                   const volatile void *source,
                                   Sint32               count)
{
    // In the registers its instructions use: from to r0 and to to r1.
    register const volatile void *from __asm__("r0") = source;
    register volatile void       *to __asm__("r1")   = destination;

    if (count == 2)
        // Two words in one ldmia and stmia.
        __asm__ volatile("ldmia %0!, {r2, r3}\n\tstmia %1!, {r2, r3}"
                         : "+r"(from), "+r"(to)
                         :
                         : "r2", "r3", "memory");
    else if (count == 3)
        // Three words in one ldmia and stmia.
        __asm__ volatile("ldmia %0!, {r2, r3, r4}\n\tstmia %1!, {r2, r3, r4}"
                         : "+r"(from), "+r"(to)
                         :
                         : "r2", "r3", "r4", "memory");
    else
        // Four words in one ldmia and stmia.
        __asm__ volatile(
            "ldmia %0!, {r2, r3, r4, r5}\n\tstmia %1!, {r2, r3, r4, r5}"
            : "+r"(from), "+r"(to)
            :
            : "r2", "r3", "r4", "r5", "memory");
}

// The tick group. The tick loop's globals: the frames a tick takes, the CPU
// load display and the VBlank flags, which slSynch() (system/sl_frame.c) and
// the VBlank handler (system/sl_vblank.c) share. Stops the sound DMA and its
// timer.
void slSoundSuspendDirectSoundStub(void);

// The resident mixer in IWRAM, which the tick wait runs after
// SoundDriverEnterVBlankUpdate returns
// 0. It never reads its argument; the callers pass 8.
#if defined(__arm__)
void IwramSoundRenderVBlank(Sint32);
#else
void IwramSoundRenderVBlank(Sint32) __attribute__((long_call));
#endif

// The heap_release group. The heap's allocators (system/sl_mem.c) and releases
// (system/sl_memfast.s).
void                    slHeapFillFreeWords(Uint32 value);

// A block of size bytes from the allocator given (slHeapAllocate or
// slHeapAllocateEWRAM), with no heap slot.
static __inline__ void *slHeapCallAlternatePool(void  *(*allocate)(Sint32),
                                                Sint32 size)
{
    return allocate(size);
}

// The input group. The keypad state the VBlank interrupt keeps.
//
// The VBlank handler (system/sl_vblank.c) reads the keypad into PerWork, and
// slInputUpdateKeyRepeatAndDirection turns it into repeats after each tick
// (system/sl_per.c). data, push, repeat and repeatTimer are volatile because
// the VBlank handler sets them while the code it interrupts reads them;
// direction and prevDirection the key repeat rebuilds and reads each tick.
void slInputUpdateKeyRepeatAndDirection(void);
// The keypad interrupt's handler (system/sl_vblank.c).
void slInputHandleKeyInterrupt(void);

// The io_write group. The register writes and reads the whole game makes
// through a local. Writes a value to a 16-bit register or memory location,
// through a local of its own.
#define IO_WRITE16(v, reg)                                                     \
    do                                                                         \
    {                                                                          \
        Uint32 value_ = (v);                                                   \
        *(reg)        = value_;                                                \
    } while (0)

// Writes a value to a 32-bit register or memory location, in IO_WRITE16's
// shape.
#define IO_WRITE32(v, reg)        IO_WRITE16(v, reg)

// Writes a value to an 8-bit register or memory location, in IO_WRITE16's
// shape.
#define IO_WRITE8(v, reg)         IO_WRITE16(v, reg)

// Reads a 16-bit register or memory location into the variable at `variable`:
// the battle engine's mosaic fade saves its background controls so, and Gaia
// Rock's slate and Anemos Inner Sanctum's symbol their blend levels.
#define slIORead16(reg, variable) (*(variable) = *(reg))

// The irq_lock group. Turning interrupts off around a change the interrupt
// handlers also make, and back on as they were. Saves IME through `ime`, a
// pointer to REG_IME, into `saved`.
#define IME_SAVE(ime, saved)                                                   \
    do                                                                         \
    {                                                                          \
        (saved) = *(ime);                                                      \
    } while (0)

// Disables interrupts by writing the pointer's own low halfword through it:
// REG_IME's address ends in 0x208, whose bit 0 is clear.
#define IME_DISABLE(ime)                                                       \
    do                                                                         \
    {                                                                          \
        *(ime) = (Uint16)(Uint32)(ime);                                        \
    } while (0)

// Restores IME from saved.
#define IME_RESTORE(ime, saved)                                                \
    do                                                                         \
    {                                                                          \
        *(ime) = (saved);                                                      \
    } while (0)

// Disables interrupts and saves IME in saved; IRQ_UNLOCK restores it.
#define IRQ_LOCK(saved)                                                        \
    do                                                                         \
    {                                                                          \
        volatile Uint16 *ime_;                                                 \
        IME_SAVE((ime_ = &REG_IME), saved);                                    \
        IME_DISABLE(ime_);                                                     \
    } while (0)

// Restores the IME value saved by IRQ_LOCK.
#define IRQ_UNLOCK(saved)                                                      \
    do                                                                         \
    {                                                                          \
        REG_IME = (saved);                                                     \
    } while (0)

// Disables interrupts, keeping IME in a variable of the caller's that an
// interrupt may read.
static inline void slIRQLock(volatile Uint32 *saved)
{
    Uint16 *ime;

    IME_SAVE((ime = (Uint16 *)&REG_IME), *saved);
    IME_DISABLE(ime);
}

// Restores the IME that slIRQLock kept.
static inline void slIRQUnlock(volatile Uint32 *saved)
{
    Uint32 value = *saved;

    REG_IME      = value;
}

// The io_write_queue group. The I/O write queue: register writes held until
// VBlank.
void slIOWriteQueueFlushPending(void);

// Queues one register write with interrupts off; a write to a full queue is
// dropped. `control` is an IO_WRITE_ width, with IO_WRITE_SET or
// IO_WRITE_CLEAR, to write `value` to `address`; or a DMA control word, to copy
// by DMA 3 from `value` to `address`.
#define IO_WRITE_QUEUE_PUSH(address, value, control)                           \
    {                                                                          \
        IO_WRITE_QUEUE *q = &IoWriteQueueWork;                                 \
        Uint32          saved;                                                 \
        Sint32          count;                                                 \
        IRQ_LOCK(saved);                                                       \
        count = *&q->count;                                                    \
        if (count < IO_WRITE_QUEUE_SIZE)                                       \
        {                                                                      \
            Uint32 *entry = q->entries[count];                                 \
            *&q->count    = count + 1;                                         \
            *entry++      = (value);                                           \
            *entry++      = (address);                                         \
            *entry        = (control);                                         \
        }                                                                      \
        IRQ_UNLOCK(saved);                                                     \
    }

// Like IO_WRITE_QUEUE_PUSH, but keeps IME's address in the caller's ime
// variable while disabling and restoring interrupts.
#define IO_WRITE_QUEUE_PUSH_IME(ime, address, value, control)                  \
    {                                                                          \
        IO_WRITE_QUEUE *q;                                                     \
        Uint32          saved;                                                 \
        Sint32          count;                                                 \
        q = &IoWriteQueueWork;                                                 \
        IME_SAVE(ime, saved);                                                  \
        IME_DISABLE(ime);                                                      \
        count = *&q->count;                                                    \
        if (count < IO_WRITE_QUEUE_SIZE)                                       \
        {                                                                      \
            Uint32 *entry = q->entries[count];                                 \
            *&q->count    = count + 1;                                         \
            *entry++      = (value);                                           \
            *entry++      = (address);                                         \
            *entry        = (control);                                         \
        }                                                                      \
        IME_RESTORE(ime, saved);                                               \
    }

// The iwram_call group. The functions resident in IWRAM, called at their fixed
// addresses: the fixed-point multiply and divides, the square root, word fills
// and copies, the matrix multiply and the picture decoder. The 16.16 product of
// two 16.16 numbers (slMulFX), written as a call.
static inline FIXED slMathMulFX(FIXED a, FIXED b)
{
    return slMulFX(a, b);
}

// value * toFIXED(1) / divisor: the 16.16 ratio of two 16.16 numbers.
static inline FIXED slDivFX(FIXED divisor, FIXED value)
{
    return slFixedDivEntry(divisor, value);
}

// The integer square root, rounded down, of a value from 0; 0 for a negative
// one. A 16.16 square comes back as 8.8.
static inline Sint32 slSquartIWRAM(Sint32 value)
{
    return slSquartEntry(value);
}

// Multiplies matrix, a 3 by 3 matrix and a translation in 16.16 fixed point,
// into the current transform.
static inline void slMultiMatrix(const MATRIX matrix)
{
    slMultiMatrixEntry(matrix);
}

// Writes to result the 16.16 point vector moved by the current matrix: turned
// by its 3 by 3 part, then offset by its translation.
static inline Sint32 slCalcPoint(const FIXED *vector, FIXED *result)
{
    return slVectorTransformEntry(vector, result);
}

// The quotient, rounded toward zero.
static inline Sint32 slIntegerDivide(Sint32 dividend, Sint32 divisor)
{
    return slIntegerDivideEntry(dividend, divisor);
}

// The unsigned quotient, rounded down.
static inline Uint32 slIntegerDivideUnsigned(Uint32 dividend, Uint32 divisor)
{
    return slIntegerDivideUnsignedEntry(dividend, divisor);
}

// Unpacks a PICTURE_FORMAT_COMPRESSED picture into destination, a byte above
// 223 leaving that many less 223 bytes there untouched, and returns NULL; one
// whose first halfword is 0 is not packed, and comes back as the data after
// that halfword for the caller to decode.
static inline void *slDecompressSpritePicture(const void *src, void *dest)
{
    return slDecompressSpritePictureEntry(src, dest);
}

// Clears size bytes, rounded down to whole words, from destination. Returns the
// address after the last word.
static inline Sint32 slWordsClear(void *dest, Sint32 size)
{
    return slWordsClearEntry(dest, size);
}

// As slWordsClear, filling with value.
static inline Sint32 slWordsFill(void *dest, Sint32 size, Uint32 value)
{
    return slWordsFillEntry(dest, size, value);
}

// Copies size bytes, rounded down to whole words, from source to destination.
static inline void
slWordsCopy(volatile void *dest, const volatile void *src, Sint32 size)
{
    slWordsCopyEntry((void *)dest, (const void *)src, size);
}

// slWordsFill as a statement of its own, as twelve fills in the battle engine,
// its effects and the field engine's Psynergy are written: among them the
// battle camera's and the transition's curtain tiles, which The Broken Seal
// fills by DMA with DMA_FILL32_CELL.
#define IWRAM_FILL_WORDS(destination, size, value)                             \
    do                                                                         \
    {                                                                          \
        slWordsFill(destination, size, value);                                 \
    } while (0)

// slWordsCopy as a statement of its own, as IWRAM_FILL_WORDS is: the link code
// copies the Djinn recovery table into its send buffer so, in the lobby and in
// the battle, as The Broken Seal's does.
#define IWRAM_COPY_WORDS(destination, source, size)                            \
    do                                                                         \
    {                                                                          \
        slWordsCopy(destination, source, size);                                \
    } while (0)

// The IWRAM function behind slMulFX, called by its linked name.
#if defined(__arm__)
FIXED slIWRAMMulFX(FIXED a, FIXED b);
#else
FIXED slIWRAMMulFX(FIXED a, FIXED b) __attribute__((long_call));
#endif
// The compiler library's signed division and remainder, which the overlays
// import from the IWRAM functions (system/sl_div.s).
Sint32 __divsi3(Sint32 numerator, Sint32 denominator);
Sint32 __modsi3(Sint32 numerator, Sint32 denominator);
#include "game/main_routine.h"

// The matrix group. The current 3D matrix, its one-deep stack, and the unit
// matrix.
void                   slMatrixRewindStack(void);
void                   slGetMatrix(MATRIX dest);
void                   slLoadMatrix(const MATRIX src);
void                   slMatrixBuildLookAt(POINT eye, POINT target, MATRIX out);

// Sets a twelve-word matrix to the unit matrix: toFIXED(1) (1.0) on the
// rotation's diagonal, the rest 0. SGL's slUnitMatrix: three stmia of four
// registers, which no C store or copy compiles to. It destroys r0 to r4, the
// registers every function of the system library treats as scratch.
static __inline__ void slUnitMatrix(MATRIX matrix)
{
    // The unit matrix in three stmia.
    __asm__ volatile(
        "mov r0, %0\n\tmov r1, #128\n\tmov r2, #0\n\tmov r3, #0\n\t"
        "mov r4, #0\n\tlsl r1, r1, #9\n\t"
        "stmia r0!, {r1, r2, r3, r4}\n\t"
        "stmia r0!, {r1, r2, r3, r4}\n\t"
        "stmia r0!, {r1, r2, r3, r4}"
        :
        : "r"(matrix)
        : "r0", "r1", "r2", "r3", "r4", "memory");
}

#include "system/mul_fx.h"

// The ram_code group. Copying an ARM function to RAM to run it there: the
// decoders, the overlay loader's branch patcher and the battle effects' canvas
// functions. Copies the function `code`, `bytes` long (its linked size), into a
// block taken with slHeapAllocate and points `to` at it; slHeapRelease frees
// it.
#define RAM_CODE_LOAD(to, code, bytes)                                         \
    do                                                                         \
    {                                                                          \
        Uint32 size_;                                                          \
        size_ = (Uint32)(bytes);                                               \
        (to)  = slHeapAllocate(size_);                                         \
        slDMAXCopy(                                                            \
            (const void *)(code), (to), DMA_COPY_WORDS(size_ >> 2), REG_DMA3); \
    } while (0)

// As RAM_CODE_LOAD, into heap slot `slot`'s block; slHeapSlotRelease frees it.
#define RAM_CODE_LOAD_SLOT(slot, code, bytes)                                  \
    do                                                                         \
    {                                                                          \
        Uint32 size_;                                                          \
        size_ = (Uint32)(bytes);                                               \
        slDMAXCopy((const void *)(code),                                       \
                   slHeapSlotAllocate((slot), size_),                          \
                   DMA_COPY_WORDS(size_ >> 2),                                 \
                   REG_DMA3);                                                  \
    } while (0)

// The colour buffer functions (system/sl_palcode.s), each of which copies its
// ARM kernel onto the stack by DMA and runs it there. Copies `size` bytes of
// colour levels, halving each.
void   slColorBufferHalve(void *src, void *dest, Sint32 size);
// Copies `size` bytes of colour levels at three quarters of each, returning
// what the kernel leaves in r0.
Sint32 slColorBufferScaleThreeQuarters(void *src, void *dest, Sint32 size);
// Copies `size` bytes of colour levels, each lowered by `amount`.
void   slColorBufferDarken(void *src, Sint32 amount, void *dest, Sint32 size);
// Copies `size` bytes of colour levels, each raised by `amount`.
void   slColorBufferBrighten(void *src, Sint32 amount, void *dest, Sint32 size);
// Copies size bytes of 8-bit pixels from source to destination, then halves
// each colour number left in source, so a drawing fades as it is shown: Lucky
// Wheels' trails (CANVAS_FADE_HALF).
void   slColorBufferHalveNonzero(Uint8 *src, Uint8 *dest, Sint32 size);
// slColorBufferHalveNonzero, taking each colour number to three quarters, for
// the trails that fade more slowly.
void   slColorBufferScaleNonzeroThreeQuarters(Uint8 *src,
                                              Uint8 *dest,
                                              Sint32 size);
// value plus multiplier times the high word of value times magic: a division by
// a constant (system/sl_mul.s, its ARM part in system/sl_mul_arm.c).
Sint32
slMathUnsignedMultiplyHighAdd(Sint32 value, Uint32 magic, Sint32 multiplier);

// The save group. The save in flash: its sectors, parts and summaries, and the
// save's state.
Uint32 slBupFindLatestSector(Sint32 partId);
Uint32 slBupReadPart(Sint32 partId, void *dest);
Uint32 slBupDeletePart(Sint32 partId);

// The save in flash.
Sint32 slBupCompareBytes(Uint8 *left, Uint8 *right, Sint32 count);
Sint32 slBupChecksumSector(void);
Sint32 slBupReadSector(Sint32 index);
Uint32 slBupWriteSector(Sint32 sector);
Bool   slBupInvalidateSector(Sint32 index);
Uint32 slBupSelectWriteSector(Sint32 partId);
Uint32 slBupGetLatestCounter(Sint32 partId);
void   slBupSetProgressCallback(void (*progress)(Sint32 step));
Sint32 slBupWritePart(Sint32 partId, void *src);
Bool   slBupInitState(void);
Sint32 slBupLoadFileSummaries(void);
void   slBupReleaseState(void);

// The scene group. The running scene's overlay area, a field position, and the
// area name a scene and entrance show.
Sint32 fdAreaGetNameIndexStub(Sint32 scene, Sint32 entrance);

// The serial group. The link cable's runtime: serial packets, registers and
// transfer state.
Sint32 slSerialPollStatus(void);
Sint32 slSerialExchangePayloads(void *send, void *receive);
void   slSerialPrepareSendPacket(void *payload);
Uint8  slSerialCollectReceivedPayloads(void *payload);
void   slSerialEnableTransferTimer(void);
void   slSerialDisableTransfer(void);
void   slLinkBattleResetTransferState(void);
void   slSerialHandleTransferInterrupt(void);

#endif
