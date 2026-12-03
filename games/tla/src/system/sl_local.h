#ifndef ALCHEMY_SL_LOCAL_H
#define ALCHEMY_SL_LOCAL_H

// What every part of the system library's object shares: its includes, the
// debug text's screen block and the inlines only the parts call. system.c
// includes it before the parts; a part includes only what it adds.

#include "game/game.h"
#include "graphics/graphics.h"
#include "sound/sound.h"
#include "macros.h"
#include "sdk/flash.h"
#include "system/rom_header.h"
#include "sound/sound_driver_symbols.h"
#include "sdk/sound_driver.h"

// The screen block of the debug text's map, which the link test also draws on.
#define DEBUG_TEXT_SCREEN_BLOCK 4

// The system library's own inlines, which only its parts call (sl_serial.c,
// sl_matrix2.c and sl_frame.c). A unit that includes only system.h does not
// define them, which keeps its constant-pool labels numbered as the ROM's build
// numbered them (see system.h).

// status, with LINK_STATUS_ERROR set when the link's last transfer failed.
static inline Sint32 slSerialAddErrorFlag(Sint32 status)
{
    if (SerialStateWork.transferError != 0)
        status |= LINK_STATUS_ERROR;
    return status;
}

// Stores the unit matrix at `matrix`: three runs of 1.0 and three zeros, the
// rotation's diagonal and a translation of 0. The system library's own copy of
// slUnitMatrix, which builds 1.0 before the zeros.
static __inline__ void slMatrixStoreUnit(MATRIX matrix)
{
    // FAKEMATCH(asm): the unit matrix in three stmia.
    __asm__ volatile(
        "mov r0, %0\n\tmov r1, #128\n\tlsl r1, r1, #9\n\tmov r2, #0\n\t"
        "mov r3, #0\n\tmov r4, #0\n\t"
        "stmia r0!, {r1, r2, r3, r4}\n\t"
        "stmia r0!, {r1, r2, r3, r4}\n\t"
        "stmia r0!, {r1, r2, r3, r4}"
        :
        : "r"(matrix)
        : "r0", "r1", "r2", "r3", "r4", "memory");
}

// Resets the current matrix to the unit matrix: slMatrixStoreUnit's stores,
// with CurrentMatrix's address in r3, which the stores then set to 0.
// slMatrixStoreUnit itself cannot be used here: with r3 on its list of what it
// destroys the address goes to r5, which then needs saving.
static __inline__ void slUnitMatrixCurrentInline(void)
{
    // FAKEMATCH(asm): current to r3, pinned by an asm register name.
    register FIXED *current __asm__("r3") = CurrentMatrix;

    // FAKEMATCH(asm): the current matrix made the unit matrix in three stmia.
    __asm__ volatile(
        "mov r0, %0\n\tmov r1, #128\n\tlsl r1, r1, #9\n\tmov r2, #0\n\t"
        "mov r3, #0\n\tmov r4, #0\n\t"
        "stmia r0!, {r1, r2, r3, r4}\n\t"
        "stmia r0!, {r1, r2, r3, r4}\n\t"
        "stmia r0!, {r1, r2, r3, r4}"
        : "+r"(current)
        :
        : "r0", "r1", "r2", "r4", "memory");
}

// Jumps to `entry` and does not return: the cartridge restart, a bx with no
// return, which no C call compiles to. It lists what a call changes, r0 to r3,
// ip and lr, which leaves `entry` in r4.
static __inline__ void slCartJump(Uint32 entry)
{
    // FAKEMATCH(asm): a bx with no return.
    __asm__ volatile("bx %0"
                     :
                     : "r"(entry)
                     : "r0", "r1", "r2", "r3", "ip", "lr");
}

#endif
