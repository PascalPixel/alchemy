#ifndef ALCHEMY_SYSTEM_RAM_ADDRESSES_H
#define ALCHEMY_SYSTEM_RAM_ADDRESSES_H

// Resident IWRAM entry points and fixed EWRAM/IWRAM buffer addresses.

#include "types.h"
#include "fixed_math.h"
#include "edition.h"

#ifdef MODERN
extern Uint8 slIWRAMIRQMain[];
extern Uint8 slIWRAMWordsClear[];
extern Uint8 slIWRAMWordsFill[];
#    if defined(__arm__)
FIXED slIWRAMMulFX(FIXED a, FIXED b);
#    else
FIXED slIWRAMMulFX(FIXED a, FIXED b) __attribute__((long_call));
#    endif
extern Uint8 slIWRAMDivFX[];
extern Uint8 slIWRAMSquart[];
extern Uint8 slIWRAMExpandBitRuns[];
extern Uint8 slIWRAMMultiMatrix[];
extern Uint8 slIWRAMTransformVector[];
extern Uint8 slIWRAMSignedDivide[];
extern Uint8 slIWRAMUnsignedDivide[];
extern Uint8 slIWRAMDecompress[];
extern Uint8 slIWRAMWordsCopy[];
#endif

// Where slInstallIWRAMAndIRQs copies the resident IWRAM code.
#define RamIwramIrqMain FIXED_ADDRESS((Uint8 *), 0x03000100, slIWRAMIRQMain)
// The BIOS's interrupt vector at the top of IWRAM.
#define RamIrqVector    FIXED_ADDRESS((void **), 0x03007ffc, IrqVector)

// The iwram_call group. The functions resident in IWRAM, called at their fixed
// addresses: the fixed-point multiply and divides, the square root, word fills
// and copies, the matrix multiply and the picture decoder. Fixed addresses of
// the functions resident in IWRAM.
#define slWordsClearEntry                                                      \
    FIXED_ADDRESS(                                                             \
        (Sint32 (*)(void *dest, Sint32 size)), 0x03000258, slIWRAMWordsClear)
#define slWordsFillEntry                                                       \
    FIXED_ADDRESS((Sint32 (*)(void *dest, Sint32 size, Uint32 value)),         \
                  0x03000260,                                                  \
                  slIWRAMWordsFill)
// (left * right) >> 16 with a 64-bit product: the 16.16 product of two 16.16
// numbers.
#define slMulFX                                                                \
    FIXED_ADDRESS((Sint32 (*)(Sint32 a, Sint32 b)), 0x0300021c, slIWRAMMulFX)
// value / divisor as a 16.16 number: value times 2^30 / divisor, shifted down
// 14.
#define slFixedDivEntry                                                        \
    FIXED_ADDRESS(                                                             \
        (Sint32 (*)(Sint32 divisor, Sint32 value)), 0x03000230, slIWRAMDivFX)
// The square root of value, rounded down; 0 for a negative value.
#define slSquartEntry                                                          \
    FIXED_ADDRESS((Sint32 (*)(Sint32 value)), 0x030002d4, slIWRAMSquart)
// Paints value into destination's 16-pixel rows of bytes wherever a glyph's
// rows of bits, a halfword each, are set, as a glyph's shadow is drawn: twelve
// rows, fourteen outside the Japanese edition.
#define slDecompressBitRuns                                                    \
    FIXED_ADDRESS(                                                             \
        (Sint32 (*)(const void *bits, void *destination, Sint32 value)),       \
        0x03000314,                                                            \
        slIWRAMExpandBitRuns)
// Multiplies the current matrix by matrix.
#define slMultiMatrixEntry                                                     \
    FIXED_ADDRESS(                                                             \
        (void (*)(const FIXED *matrix)), 0x030003c8, slIWRAMMultiMatrix)
// Reads all three word-aligned coordinates before writing the result. Input may
// be an array or a record's coordinate prefix; output may overlap it.
#define slVectorTransformEntry                                                 \
    FIXED_ADDRESS((Sint32 (*)(const void *vector, Sint32 *result)),            \
                  0x03000354,                                                  \
                  slIWRAMTransformVector)
#define slIntegerDivideEntry                                                   \
    FIXED_ADDRESS((Sint32 (*)(Sint32 dividend, Sint32 divisor)),               \
                  0x03000528,                                                  \
                  slIWRAMSignedDivide)
#define slIntegerDivideUnsignedEntry                                           \
    FIXED_ADDRESS((Uint32 (*)(Uint32 dividend, Uint32 divisor)),               \
                  0x03000534,                                                  \
                  slIWRAMUnsignedDivide)
#define slDecompressSpritePictureEntry                                         \
    FIXED_ADDRESS((void *(*)(const void *src, void *dest)),                    \
                  0x03000694,                                                  \
                  slIWRAMDecompress)
#define slWordsCopyEntry                                                       \
    FIXED_ADDRESS((Sint32 (*)(void *dest, const void *src, Sint32 size)),      \
                  0x03000730,                                                  \
                  slIWRAMWordsCopy)

// slWordsCopy's offset from slIWRAMIRQMain, for the callers that reach it from
// the linked IWRAM code rather than at its fixed address.
#define slWordsCopyOffset FIXED_OFFSET(1584, slIWRAMWordsCopy, slIWRAMIRQMain)
// slWordsCopy reached through the linked IWRAM code's symbol, slIWRAMIRQMain,
// at its offset rather than at its fixed address (slWordsCopyEntry): the same
// function at the same address.
#define slWordsCopyLinked                                                      \
    ((Sint32 (*)(void *dest, const void *src, Sint32 size))(                   \
        slIWRAMIRQMain + slWordsCopyOffset))

// The ram_buffer group. EWRAM's and IWRAM's buffers at fixed addresses, named
// by their address where a function reaches them so (FIXED_ADDRESS, with the
// linked symbol beside it), and the scene's own state. EWRAM's buffers at fixed
// addresses: the map's metatiles, the decode buffer, the map's collision
// shapes, its scene points and the BG tiles.
#define RamMapMetatileBuffer                                                   \
    FIXED_ADDRESS((Uint8 *), 0x02010000, MapGridMetatileBuffer)
#define RamDecodeBuffer   FIXED_ADDRESS((Uint8 *), 0x0201c000, DecodeBuffer)
#define RamMapCollision   FIXED_ADDRESS((Uint8 *), 0x0202c000, MapGridShapes)
#define RamMapScenePoints FIXED_ADDRESS((Uint8 *), 0x0202e008, MapScenePoints)
#define RamBgTileBuffer   FIXED_ADDRESS((Uint8 *), 0x02038000, BgTileBuffer)
// The metatile tiles table (MetatileTiles), as fdMapGridRenderMetatileTilesRow
// reads it.
#define RamMapBlocks      FIXED_ADDRESS((Uint8 *), 0x02020000, MetatileTiles)
#define RamMapShapeGrid   FIXED_ADDRESS((Uint8 *), 0x02024000, MapShapeGrid)

// The end of the IWRAM heap, which the allocators test against, and the bottom
// of the stacks.
#define RamIwramHeapEnd                                                        \
    FIXED_ADDRESS((Uint8 *), 0x03006fc0, IwramSoundMixWorkspace)

// The tick counter, as the overlays of Airs Rock, Atteka Inlet and Ancient
// Lemuria read it.
#define RamTickCount FIXED_ADDRESS((Uint32 *), 0x0300122c, TickCount)

// The map screen's scroll (x, then y, 16.16 pixels), as fdMapScreenUpdateScroll
// reads it.
#define RamWorldMapScroll                                                      \
    FIXED_ADDRESS((Sint32 *), 0x0202a630, MapScreenScrollX)

// The map screen's state, as its setup (fdMapScreenInit) reaches it.
#define RamWorldMapState                                                       \
    FIXED_ADDRESS((struct WORLD_MAP_STATE *), 0x0202a000, WorldMapStateWork)
// Where fdMapScreenUpdateScroll reads the cursor from (x, then y, 16.16
// pixels): the setup points it at the state's cursor.
#define RamWorldMapCursor                                                      \
    FIXED_ADDRESS((Sint32 **), 0x0202a62c, MapScreenCursor)
// The cursor's place when the screen opens (x, then y, 16.16 pixels).
#define RamWorldMapCursorStart                                                 \
    FIXED_ADDRESS((Sint32 *), 0x0202a64c, MapScreenCursorStartX)
// Where SceneLocalState keeps, by element, the Djinni gmPartyAddIsaacsParty
// picked at random from The Broken Seal's Djinn the party lacks: its place in
// its element plus one, or 0 when the party has them all. An element's last
// Djinni stands for it in actor placements and Djinni battles.
#define SCENE_STATE_CHOSEN_DJINN 6480

#endif
