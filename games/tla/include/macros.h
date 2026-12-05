#ifndef ALCHEMY_MACROS_H
#define ALCHEMY_MACROS_H

// Small statement macros both games use for positions, velocities and bounds.

// Sets the x, y and z of a three-part vector: a position about to be projected,
// a per-tick step, a camera point or a scale.
#define SET_VECTOR(v, x, y, z) ((v)[0] = (x), (v)[1] = (y), (v)[2] = (z))

// Sets the position or the velocity of a particle, a piece of debris or an
// actor in one statement.
#define SET_POSITION(p, newX, newY, newZ)                                      \
    ((p)->x = (newX), (p)->y = (newY), (p)->z = (newZ))
#define SET_VELOCITY(p, vx, vy, vz)                                            \
    ((p)->velocityX = (vx), (p)->velocityY = (vy), (p)->velocityZ = (vz))

// Keeps `v` within low to high, the low bound tested first. A plain block, so
// it cannot stand before an `else`.
#define CLAMP(v, low, high)                                                    \
    {                                                                          \
        if ((v) < (low))                                                       \
            (v) = (low);                                                       \
        if ((v) > (high))                                                      \
            (v) = (high);                                                      \
    }

// The magnitude of v. v is read twice.
#define ABS(v)             ((v) < 0 ? -(v) : (v))

// The entries of an array whose size is declared, as pret's global.h has it.
#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

// One more than `i` as a signed halfword, the step taken in the high half of a
// word: the scenes step the halfword counters of their short searches so, as
// scPushTargetFillRectangle does.
#define NEXT_HALFWORD(i)   ((Sint32)(((i) << 16) + (1 << 16)) >> 16)

// A scene's data that its overlay places after pictures linked between its
// tables: the overlay's linker script places .data.late after the first of them
// and .data.last after the next.
#define LATE_DATA          __attribute__((section(".data.late")))
#define LAST_DATA          __attribute__((section(".data.last")))

// Data aligned as the ROM places it, where its own type would not.
#define ALIGNED(n)         __attribute__((aligned(n)))

// A global kept in its object's .bss in the order written, where a plain one
// would be a common symbol the linker places in an order of its own.
#define BSS_DATA           __attribute__((section(".bss")))

// Globals placed in EWRAM or IWRAM (NOLOAD sections in ld_script.ld), in the
// order written.
#define EWRAM_DATA         __attribute__((section(".ewram")))
#define IWRAM_DATA         __attribute__((section(".iwram")))
#define IWRAM_SLOTS_DATA   __attribute__((section(".iwram_slots")))
#define IWRAM_HIGH_DATA    __attribute__((section(".iwram_high")))

#endif
