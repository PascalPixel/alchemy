#ifndef ALCHEMY_SYSTEM_INTERNAL_H
#define ALCHEMY_SYSTEM_INTERNAL_H

// What every part of the system library's object shares: its includes and the one call into the
// compiler's library that two parts make. system.c includes it before the parts.

#include "resource_ids.h"
#include "battle/battle.h"
#include "field/engine_stubs.h"
#include "game/game.h"
#include "sdk/flash.h"
#include "sound/stubs.h"
#include "system/rom_header.h"
#include "graphics/graphics.h"
#include "window/window.h"

// The compiler library's call through r3, which system_oam.c uses to run code copied to RAM.
Sint32 _call_via_r3(Sint32, Sint32, Sint32, Sint32);

// The hardware stack pointer, read and moved, as sySynch sets the tick wait's own stack and puts
// the caller's back. C has no name for sp.

// Reads the hardware stack pointer into `variable`. A statement, not an inline function: sySynch
// matches only when the asm writes its local itself.
#define syStackPointerGet(variable)                                                                \
    /* FAKEMATCH(asm): sp read, which C has no name for. */                                        \
    __asm__ volatile("mov %0, sp" : "=r"(variable))

// Moves the hardware stack pointer to `value`.
static __inline__ void syStackPointerSet(Uint8 *value)
{
    // FAKEMATCH(asm): sp moved, which C has no name for.
    __asm__ volatile("mov sp, %0" : : "r"(value) : "memory");
}

#endif
