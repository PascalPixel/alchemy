#ifndef ALCHEMY_SYSTEM_INTERNAL_H
#define ALCHEMY_SYSTEM_INTERNAL_H

// What every part of the system library's object shares: its includes. system.c includes it before
// the parts; a part includes only what it adds.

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

// The system library's own inlines, which only its parts call (system_serial.c and
// system_matrix.c). A unit that includes only system.h does not define them, which keeps its
// constant-pool labels numbered as the ROM's build numbered them (see system.h).

// status, with LINK_STATUS_ERROR set when the link's last transfer failed.
static inline Sint32 sySerialAddErrorFlag(Sint32 status)
{
    if (SerialStateWork.transferError != 0)
        status |= LINK_STATUS_ERROR;
    return status;
}

// Resets the current matrix to the unit matrix: syMatrixStoreUnit's stores, with CurrentMatrix's
// address in r3, which the stores then set to 0. syMatrixStoreUnit itself cannot be used here:
// with r3 on its list of what it destroys the address goes to r5, which then needs saving.
static __inline__ void syUnitMatrixCurrentInline(void)
{
    ASM_REGISTER(FIXED *current, "r3") = CurrentMatrix;

    /* FAKEMATCH(asm): three stmia no C store or copy compiles to. */
    __asm__ volatile("mov r0, %0\n\tmov r1, #128\n\tlsl r1, r1, #9\n\tmov r2, #0\n\t"
                     "mov r3, #0\n\tmov r4, #0\n\t"
                     "stmia r0!, {r1, r2, r3, r4}\n\t"
                     "stmia r0!, {r1, r2, r3, r4}\n\t"
                     "stmia r0!, {r1, r2, r3, r4}"
                     : "+r"(current)
                     :
                     : "r0", "r1", "r2", "r4", "memory");
}

// Jumps to `entry` and does not return: the cartridge restart.
static __inline__ void syCartJump(Uint32 entry)
{
    /* FAKEMATCH(asm): the cartridge restart transfers control without returning; the target is
     * in r4 because the jump lists r0 to r2 as changed while r3 holds REG_IME, which no C call
     * gives. */
    __asm__ volatile("bx %0" : : "r"(entry) : "r0", "r1", "r2", "r3", "ip", "lr");
}

#endif
