#ifndef ALCHEMY_SL_LOCAL_H
#define ALCHEMY_SL_LOCAL_H

// What the system library's translation units share: their includes, key-repeat
// and OAM affine-matrix constants, the debug text's screen block, and the
// inlines only the system library calls. Each sl_*.c unit includes this header
// and adds only what it needs.

#include "game/game.h"
#include "graphics/graphics.h"
#include "sound/sound.h"
#include "macros.h"
#include "sdk/flash.h"
#include "system/rom_header.h"
#include "sound/sound_driver_symbols.h"
#include "sdk/sound_driver.h"

// Every bit of a key word, as KEYINPUT's 16 bits, and ticks a key is held
// before it first repeats (shared by sl_per.c and sl_vblank.c).
#define KEY_WORD_BITS           0xffff
#define INPUT_KEY_REPEAT_FIRST  19

// The OAM's rotation-scaling matrices (shared by sl_obj.c and sl_objvram.c).
#define OBJ_AFFINE_MATRIX_COUNT 32

// The screen block of the debug text's map, which the link test also draws on.
#define DEBUG_TEXT_SCREEN_BLOCK 4

// The cosine: the sine a quarter turn on (shared by sl_matrix2.c and
// sl_projset.c).
#define COS(a)                  slSin((a) + DEGtoANG(90))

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
    // The unit matrix in three stmia.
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
    // In the registers its instructions use: current to r3.
    register FIXED *current __asm__("r3") = CurrentMatrix;

    // The current matrix made the unit matrix in three stmia.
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
    // A bx with no return.
    __asm__ volatile("bx %0"
                     :
                     : "r"(entry)
                     : "r0", "r1", "r2", "r3", "ip", "lr");
}

// Internal system library functions across sl_*.c.
Bool   slBupLoadExtraSummary(void);
void   slHeapReservedNoOperation(void);
void   slCodeResolveLongBranches(Uint16 *pair, Sint32 byteLength);
Sint32 slVRAMCacheGetLongestFreeRun(void);
void   slSerialTestDelay(void);
void   slSerialTestRun(void);
void   slInit(void);
void   slIdleForever(void);
void   slSoundReservedNoOperationA(void);
void   slSoundReservedNoOperationB(void);

#endif
