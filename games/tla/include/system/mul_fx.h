#ifndef ALCHEMY_MUL_FX_H
#define ALCHEMY_MUL_FX_H

// syMulFXArm, the 16.16 fixed-point multiply.
//
// A file of its own, which system.h includes in place, because the units built as ARM code include
// it without the rest of system.h: another inline seen before their functions would renumber their
// labels. Its types and work areas are in system/definitions.h and system/globals.h.

#include "system/definitions.h"
#include "system/globals.h"

// Multiplies 16.16 fixed-point values, returning the middle 32 product bits: syIWRAMMulFX's three
// instructions written in place.
static __inline__ FIXED syMulFXArm(FIXED left, FIXED right)
{
    Uint32 low;
    Sint32 high;
    Sint32 result;

    /* FAKEMATCH(asm): smull with RdLo and RdHi in any two registers, even over its inputs, where
     * mulsidi3 pairs them (RdHi = RdLo + 1) apart from the inputs and smulsi3_highpart discards
     * RdLo; its orr takes a fresh output reload register beside two dying inputs and nothing is
     * scheduled across it, as only asm statements do. */
    __asm__ volatile("smull %1, %0, %3, %2" : "=r"(high), "=r"(low) : "r"(left), "r"(right));
    high = INTtoFIXED(high);
    /* FAKEMATCH(asm): syMulFXArm's next instruction. */
    __asm__ volatile("orr %0, %1, %2, lsr #16" : "=r"(result) : "r"(high), "r"(low));
    return result;
}

// The high word of a times b; by RECIPROCAL_OF(d), a quick a / d.
Uint32 syMathUnsignedMultiplyHigh(Uint32 a, Uint32 b);

#endif
