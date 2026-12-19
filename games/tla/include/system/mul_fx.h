#ifndef ALCHEMY_MUL_FX_H
#define ALCHEMY_MUL_FX_H

// slMulFXArm, the 16.16 fixed-point multiply: SGL's slMulFX written out for the
// C compiled as ARM, where the Thumb C calls the same multiply in IWRAM.
//
// A file of its own, which system.h includes in place, because the units built
// as ARM code include it without the rest of system.h: another inline seen
// before their functions would renumber their labels. Its types and work areas
// are in system/definitions.h and system/globals.h.

#include "system/definitions.h"
#include "system/globals.h"

// Multiplies 16.16 fixed-point values, returning the middle 32 product bits:
// slIWRAMMulFX's three instructions written in place.
static __inline__ FIXED slMulFXArm(FIXED left, FIXED right)
{
    Uint32 low;
    Sint32 high;
    Sint32 result;

    // smull with RdLo and RdHi in any two registers, even over its inputs,
    // where the compiler's mulsidi3 pairs them (RdHi = RdLo + 1) apart from the
    // inputs and its smulsi3_highpart discards RdLo. An smull into
    // any two registers.
    __asm__ volatile("smull %1, %0, %3, %2"
                     : "=r"(high), "=r"(low)
                     : "r"(left), "r"(right));
    high = INTtoFIXED(high);
    // slIWRAMMulFX's orr: a fresh output register beside two dying inputs, with
    // nothing scheduled across it. The halves joined in one
    // orr.
    __asm__ volatile("orr %0, %1, %2, lsr #16"
                     : "=r"(result)
                     : "r"(high), "r"(low));
    return result;
}

// The high word of a times b, by umulls: the ARM parts of
// slMathUnsignedMultiplyHigh and slMathUnsignedMultiplyHighAdd (sl_mul_arm.c)
// written in place. The low word goes to a register of its own, apart from the
// inputs.
static __inline__ Uint32 slUnsignedMultiplyHighArm(Uint32 a, Uint32 b)
{
    Uint32 low;
    Uint32 high;

    // GCC 2.95.2 prints umull and never umulls, whose flags nothing here reads:
    // likely asm written by hand in Camelot's own library, rather than a
    // device for the compiler. An umulls, the high word kept.
    __asm__("umulls %0, %1, %2, %3" : "=&r"(low), "=r"(high) : "r"(b), "r"(a));
    return high;
}

// The high word of a times b; by RECIPROCAL_OF(d), a quick a / d.
Uint32 slMathUnsignedMultiplyHigh(Uint32 a, Uint32 b);
Uint32 slMathUnsignedMultiplyHighArm(Uint32 a, Uint32 b);
Sint32
slMathUnsignedMultiplyHighAddArm(Sint32 value, Uint32 magic, Sint32 multiplier);

#endif
