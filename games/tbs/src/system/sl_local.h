#ifndef ALCHEMY_SL_LOCAL_H
#define ALCHEMY_SL_LOCAL_H

// What the system library's translation units share: their includes, key-repeat
// constants, the debug text's screen block, the one call into the compiler's
// library that sl_obj.c makes, and the stack pointer moves of slSynch
// (sl_frame.c).

#include "resource_ids.h"
#include "battle/battle.h"
#include "field/engine_stubs.h"
#include "game/game.h"
#include "sdk/flash.h"
#include "sound/stubs.h"
#include "system/rom_header.h"
#include "graphics/graphics.h"
#include "window/window.h"

// Every bit of a key word, as KEYINPUT's 16 bits, and ticks a key is held
// before it first repeats (shared by sl_per.c and sl_vblank.c).
#define KEY_WORD_BITS           0xffff
#define INPUT_KEY_REPEAT_FIRST  19

// The screen block of the debug text's map, which the link test also draws on.
#define DEBUG_TEXT_SCREEN_BLOCK 4

// The compiler library's call through r3, which sl_obj.c uses to run code
// copied to RAM.
Sint32 _call_via_r3(Sint32, Sint32, Sint32, Sint32);

// The hardware stack pointer, read and moved, as slSynch sets the tick wait's
// own stack and puts the caller's back. C has no name for sp.

// Reads the hardware stack pointer into `variable`. A statement, not an inline
// function: slSynch matches only when the asm writes its local itself.
#define slStackPointerGet(variable)                                            \
    /* The sp read, which C has no name for. */                                \
    __asm__ volatile("mov %0, sp" : "=r"(variable))

// Moves the hardware stack pointer to `value`.
static __inline__ void slStackPointerSet(Uint8 *value)
{
    // The sp moved, which C has no name for.
    __asm__ volatile("mov sp, %0" : : "r"(value) : "memory");
}

#endif
