#ifndef ALCHEMY_ASM_H
#define ALCHEMY_ASM_H

// The matching devices: the asm statements the C holds for the compiler, not for the program, each
// a fake match. One keeps a local in a register; the rest emit nothing and only steer what the
// compiler keeps where across them.
//
// The asm that is the program is not here. It lives in the function that does the work, in the
// header that declares it, as SGL's headers have it: the system library is built to the shape of
// SGL, Sega's engine for the Saturn, on the hardware GBATEK describes, and the functions below are
// the few of its operations small enough to write in place. The system library's README,
// src/system/README.md, says what that rests on.
//
// - system.h: BiosHalt and BiosStop, syDMAXCopy, syCallReturnIp (syMulFX), syUnitMatrix and
//   syUnitMatrixCurrentInline
// - system/mul_fx.h: syMulFXArm
// - src/system/system_internal.h: syStackPointerGet and syStackPointerSet

// Registers and calls C cannot name

// Keeps a local in the register named.
#define ASM_REGISTER(declaration, name)                                                            \
    /* FAKEMATCH(asm): a local pinned to a register by an asm register name.                       \
     */                                                                                            \
    register declaration __asm__(name)

// Statements that emit nothing

// The statement in the starfield fall's backdrop loop: it emits nothing, but takes `input` in a
// register, leaves `output` in one with no value set, and destroys r1 and r6, so what lives
// across it is kept out of those two.
#define ASM_CLOBBER_R1_R6(output, input)                                                           \
    /* FAKEMATCH(barrier): an empty asm that reads input, sets output                              \
     * and clobbers r1 and r6; as no asm, 197 of 1532 instructions                                 \
     * differ in tbs-en. */                                                                        \
    __asm__("" : "=r"(output) : "r"(input) : "r1", "r6")

// The statement that ends a menu sprite's set-up: it emits nothing, and the compiler counts four
// bytes for it when it places the next literal pool.
#define ASM_NOTHING()                                                                              \
    /* FAKEMATCH(barrier): an empty asm; the literal pools after a menu                            \
     * sprite's two stores sit where the ROM has them only with four bytes                         \
     * counted that no instruction emits, which nothing else in this compiler                      \
     * does; as no asm. */                                                                         \
    __asm__ volatile("")

#endif
