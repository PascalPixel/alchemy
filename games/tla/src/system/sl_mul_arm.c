// The ARM parts of the system library's two high multiplies, each entered in
// Thumb through its bx pc in sl_mul.s and linked straight after it, so each sits
// in a section of its own.

#include "types.h"
#include "system/mul_fx.h"

// The high word of a times b; by RECIPROCAL_OF(d), a quick a / d.
__attribute__((section(".text.multiply_high"))) Uint32
slMathUnsignedMultiplyHighArm(Uint32 a, Uint32 b)
{
    return slUnsignedMultiplyHighArm(a, b);
}

// value plus multiplier times the high word of value times magic: with magic
// RECIPROCAL_OF(d), value plus multiplier times value / d.
__attribute__((section(".text.multiply_high_add"))) Sint32
slMathUnsignedMultiplyHighAddArm(Sint32 value, Uint32 magic, Sint32 multiplier)
{
    return value + multiplier * (Sint32)slUnsignedMultiplyHighArm(value, magic);
}
