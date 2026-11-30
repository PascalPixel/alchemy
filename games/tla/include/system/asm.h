#ifndef ALCHEMY_ASM_H
#define ALCHEMY_ASM_H

// Every piece of assembly the C holds, one macro to each instruction sequence, one for a local kept
// in a register and one to each statement that emits nothing, each a fake match. The helpers that
// use them are ordinary inlines in their own headers. No other file has an asm statement with
// anything in it.
//
// They are one set, not a scattering: the system library is built to the shape of SGL, Sega's
// engine for the Saturn, on the hardware GBATEK describes, and these are the few operations of it
// small enough to write in place. The system library's README, src/system/README.md, says what that
// rests on.

// The BIOS
//
// The BIOS call the game makes in place, by GBATEK's number: SWI 03h, Stop. The BIOS's arithmetic
// and decompression it never calls: the system library brings its own.

// DMA
//
// A channel's three registers, source, destination and control (GBATEK's DMAxSAD, DMAxDAD and
// DMAxCNT), written with one instruction. syDMAXCopy takes its arguments as SGL's slDMAXCopy does,
// in the registers a call would pass them.

// Fixed point
//
// SGL's slMulFX. The multiply itself is a function in IWRAM, which the Thumb C calls; this is the
// same multiply written out for the C compiled as ARM.

// The matrix
//
// SGL's slUnitMatrix: twelve words, 1.0 on the diagonal. It destroys r0 to r4, the registers every
// function of the system library treats as scratch.

// The stack and the restart
//
// The soft reset's jump to the cartridge's start.

// Registers and calls C cannot name

// Keeps a local in the register named.
#define ASM_REGISTER(declaration, name)                                                            \
    /* FAKEMATCH(asm): a local pinned to a register by an asm register name.                       \
     */                                                                                            \
    register declaration __asm__(name)

// Calls a stub table slot in Thumb through fdMatrixCallInThumb, with its target in ip, and leaves
// the low half of what it returns in `angle`.
#define ASM_THUMB_CALL_ARCTAN(angle, xValue, yValue, slot)                                         \
    /* FAKEMATCH(asm): x pinned to r0 by an asm register name. */                                  \
    register Sint32 x __asm__("r0") = (xValue);                                                    \
    /* FAKEMATCH(asm): y pinned to r1 by an asm register name. */                                  \
    register Sint32 y __asm__("r1") = (yValue);                                                    \
    /* FAKEMATCH(asm): result pinned to r0 by an asm register name. */                             \
    register Sint32 result __asm__("r0");                                                          \
                                                                                                   \
    /* FAKEMATCH(asm): ldr ip from the table and bl                                                \
     * fdMatrixCallInThumb, a call through ip that returns in Thumb, which no                      \
     * C call compiles to; its list is the call's: r2 to r4, ip, lr, flags and                     \
     * memory. */                                                                                  \
    __asm__ volatile("ldr\tip, %3\n\tbl\tfdMatrixCallInThumb"                                      \
                     : "=r"(result)                                                                \
                     : "r"(x), "r"(y), "m"(slot)                                                   \
                     : "r2", "r3", "r4", "ip", "lr", "cc", "memory");                              \
    (angle) = (Uint16)result

// Statements that emit nothing

// The statement in the starfield fall's backdrop loop: it emits nothing, but takes `input` in a
// register, leaves `output` in one with no value set, and destroys r1 and r6, so what lives
// across it is kept out of those two.
#define ASM_CLOBBER_R1_R6(output, input)                                                           \
    /* FAKEMATCH(barrier): an empty asm that reads input, sets output                              \
     * and clobbers r1 and r6; as no asm, 192 of 1580 instructions                                 \
     * differ in tla-en. */                                                                        \
    __asm__("" : "=r"(output) : "r"(input) : "r1", "r6")

// The statement after Megiddo's corona model takes its kind: it emits nothing, but takes a zero in
// a register and gives `value` back as if it were new, so the texture's address is set up before
// the model is moved from r0.
#define ASM_REWRITE_READING_ZERO(value)                                                            \
    /* FAKEMATCH(barrier): an empty asm that rewrites value and reads a                            \
     * zero; as no asm, 1 of 1425 instructions moves in tla-en. */                                 \
    __asm__("" : "+r"(value) : "r"(0))

// The statement before Garoh's night path ripple loop: it emits nothing, but gives `counter` and
// `pointer` back as if they were new and reads `pointer`, so the loop's first test of the counter
// stays in.
#define ASM_REWRITE_PAIR(counter, pointer)                                                         \
    /* FAKEMATCH(barrier): an empty asm that rewrites counter and pointer                          \
     * and reads pointer; as no asm, 35 of 114 instructions differ in                              \
     * tla-en. */                                                                                  \
    __asm__("" : "+r"(counter), "+r"(pointer) : "r"(pointer))

// The statement that ends a sprite's set-up, a menu sprite's or a battle effect's: it emits
// nothing, the compiler counts four bytes for it when it places the next literal pool, and nothing
// is scheduled across it.
#define ASM_NOTHING()                                                                              \
    /* FAKEMATCH(barrier): an empty asm; the literal pools after a menu                            \
     * sprite's two stores sit where the ROM has them only with four bytes                         \
     * counted that no instruction emits, which nothing else in this compiler                      \
     * does, and Daedalus's missile sprite needs the same statement; as no                         \
     * asm. */                                                                                     \
    __asm__ volatile("")

#endif
