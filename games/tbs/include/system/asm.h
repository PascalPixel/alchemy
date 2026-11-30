#ifndef ALCHEMY_ASM_H
#define ALCHEMY_ASM_H

// Every piece of assembly the C holds, one macro to each instruction sequence, one for a local kept
// in a register and one to each statement that emits nothing, each a fake match. The helpers that
// use them are ordinary inlines in their own headers. No other file has an asm statement with
// anything in it.
//
// They are a whole set, not a scattering: the system library is built to the shape of SGL, Sega's
// engine for the Saturn, on the hardware GBATEK describes, and these are the few operations of it
// small enough to write in place. The system library's README, src/system/README.md, says what that
// rests on.

// The BIOS
//
// The two BIOS calls the game makes in place, by GBATEK's numbers: SWI 02h, Halt, and SWI 03h,
// Stop. The BIOS's arithmetic and decompression it never calls: the system library brings its own.

// DMA
//
// A channel's three registers, source, destination and control (GBATEK's DMAxSAD, DMAxDAD and
// DMAxCNT), written with one instruction. syDMAXCopy takes its arguments as SGL's slDMAXCopy does,
// in the registers a call would pass them.

// Fixed point
//
// SGL's slMulFX. The multiply itself is a function in IWRAM; these are the ways the C reaches it
// without paying for a call, or writes it out in ARM code.

// The matrix
//
// SGL's slUnitMatrix: twelve words, 1.0 on the diagonal. It destroys r0 to r4, the registers every
// function of the system library treats as scratch.

// The stack and the restart
//
// What the tick wait and the soft reset do to the processor itself.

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
