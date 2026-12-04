#ifndef ALCHEMY_SYSTEM_RAM_ADDRESSES_H
#define ALCHEMY_SYSTEM_RAM_ADDRESSES_H

// Resident IWRAM entry points and fixed EWRAM/IWRAM buffer addresses.

#include "types.h"
#include "fixed_math.h"
#include "edition.h"
#include "system/heap.h"

#ifdef MODERN
extern Uint8 slIWRAMIRQMain[];
extern Uint8 slIWRAMDivFX[];
extern Uint8 slIWRAMWordsClear[];
extern Uint8 slIWRAMWordsFill[];
extern Uint8 slIWRAMSquart[];
extern Uint8 slIWRAMExpandBitRuns[];
extern Uint8 slIWRAMTransformVector[];
extern Uint8 slIWRAMMultiMatrix[];
extern Uint8 slIWRAMSignedDivide[];
extern Uint8 slIWRAMUnsignedDivide[];
extern Uint8 slIWRAMDecompress[];
extern Uint8 slIWRAMWordsCopy[];
extern Uint8 TickWaitStackTop[];
#endif

// The iwram_call group. The IWRAM call layer: the functions the game keeps
// resident in IWRAM, each at its fixed address, and one typed inline per
// function that every call goes through. The IWRAM-resident functions at their
// fixed addresses, each called through the inline below it.
#define slFixedDivEntry                                                        \
    FIXED_ADDRESS(                                                             \
        (Sint32 (*)(Sint32 divisor, Sint32 value)), 0x0300013c, slIWRAMDivFX)
#define slWordsClearEntry                                                      \
    FIXED_ADDRESS(                                                             \
        (Sint32 (*)(void *dest, Sint32 size)), 0x03000164, slIWRAMWordsClear)
#define slWordsFillEntry                                                       \
    FIXED_ADDRESS((Sint32 (*)(void *dest, Sint32 size, Uint32 value)),         \
                  0x03000168,                                                  \
                  slIWRAMWordsFill)
#define slSquartEntry                                                          \
    FIXED_ADDRESS((Sint32 (*)(Sint32 value)), 0x030001d8, slIWRAMSquart)
#define slDecompressBitRuns                                                    \
    FIXED_ADDRESS(                                                             \
        (Sint32 (*)(const void *bits, void *destination, Sint32 value)),       \
        0x03000214,                                                            \
        slIWRAMExpandBitRuns)
// Reads all three word-aligned coordinates before writing the result. Input may
// be an array or a record's coordinate prefix; output may overlap it.
#define slVectorTransformEntry                                                 \
    FIXED_ADDRESS((Sint32 (*)(const void *vector, Sint32 *result)),            \
                  0x03000250,                                                  \
                  slIWRAMTransformVector)
#define slMultiMatrixEntry                                                     \
    FIXED_ADDRESS(                                                             \
        (void (*)(const FIXED *matrix)), 0x030002c0, slIWRAMMultiMatrix)
#define slIntegerDivideEntry                                                   \
    FIXED_ADDRESS((Sint32 (*)(Sint32 dividend, Sint32 divisor)),               \
                  0x03000380,                                                  \
                  slIWRAMSignedDivide)
#define slIntegerDivideUnsignedEntry                                           \
    FIXED_ADDRESS((Uint32 (*)(Uint32 dividend, Uint32 divisor)),               \
                  0x030003f0,                                                  \
                  slIWRAMUnsignedDivide)
#define slDecompressSpritePictureEntry                                         \
    FIXED_ADDRESS((void *(*)(const void *src, void *dest)),                    \
                  0x030005c0,                                                  \
                  slIWRAMDecompress)
#define slWordsCopyEntry                                                       \
    FIXED_ADDRESS((Sint32 (*)(void *dest, const void *src, Sint32 size)),      \
                  0x03001388,                                                  \
                  slIWRAMWordsCopy)

// Three IWRAM functions' distances in bytes from slIWRAMIRQMain, for code that
// calls them from the interrupt handler's address.
#define slWordsCopyOffset FIXED_OFFSET(5000, slIWRAMWordsCopy, slIWRAMIRQMain)
#define slDivFXOffset     FIXED_OFFSET(316, slIWRAMDivFX, slIWRAMIRQMain)
#define slSquartOffset    FIXED_OFFSET(472, slIWRAMSquart, slIWRAMIRQMain)
// slWordsCopy reached through the linked IWRAM code's symbol, slIWRAMIRQMain,
// at its offset rather than at its fixed address (slWordsCopyEntry): the same
// function at the same address.
#define slWordsCopyLinked                                                      \
    ((Sint32 (*)(void *dest, const void *src, Sint32 size))(                   \
        slIWRAMIRQMain + slWordsCopyOffset))

// The ram_buffer group. The buffers and IWRAM variables the code reaches at
// fixed addresses, and the state pointers of HeapSlots by name. The map and
// decode buffers, from here to RamBgTileBuffer, follow the overlay area at
// fixed addresses because code reaches across their boundaries by arithmetic:
// the map grid's metatiles fill 64 KB from RamMapGridMetatileBuffer, through
// the sprite slots and the decode buffer.
#define RamMapGridMetatileBuffer                                               \
    FIXED_ADDRESS((Uint8 *), 0x02010000, MapGridMetatileBuffer)
#define RamDecodeBuffer  FIXED_ADDRESS((Uint8 *), 0x0201c000, DecodeBuffer)
#define RamMetatileTiles FIXED_ADDRESS((Uint8 *), 0x02020000, MetatileTiles)
#define RamMapGridShapes FIXED_ADDRESS((Uint8 *), 0x0202c000, MapGridShapes)
#define RamBgTileBuffer  FIXED_ADDRESS((Uint8 *), 0x02038000, BgTileBuffer)

// The battle's enemy sprite slots, 16 KB each, inside the map grid's metatiles.
#define RamEnemySpriteSlots                                                    \
    FIXED_ADDRESS((Uint8 *), 0x02018000, ActorSpriteSlots)

// The end of the IWRAM heap, which the allocators test against, and the bottom
// of the stacks.
#define RamIWRAMHeapEnd                                                        \
    FIXED_ADDRESS((Uint8 *), 0x03007800, CartridgeResetMarker)

// The stack top slSynch() runs its ticks from: the 512 bytes below it are what
// the tick loop, its events and the VBlank work always have.
#define RamTickWaitStackTop                                                    \
    FIXED_ADDRESS((Uint8 *), 0x03007a00, TickWaitStackTop)

// IWRAM variables the code reaches as constants; German moves them 16 bytes up.
#if IWRAM_LAYOUT_SHIFT
#    define RamVramCacheEntries                                                \
        FIXED_ADDRESS((Uint8 *), 0x03001b20, VramCacheEntries)
#else
#    define RamVramCacheEntries                                                \
        FIXED_ADDRESS((Uint8 *), 0x03001b10, VramCacheEntries)
#endif

// State pointers in HeapSlots, by name, from the heap group's slot numbers.
#define RamMapGridState     ((void **)&HeapSlots[HEAP_SLOT_MAP_GRID])
#define RamFieldState       ((void **)&HeapSlots[HEAP_SLOT_FIELD])
#define RamDisplayState     ((void **)&HeapSlots[HEAP_SLOT_SCREEN_TRANSITION])
#define RamFieldEffectState ((void **)&HeapSlots[HEAP_SLOT_FIELD_EFFECT])

#endif
