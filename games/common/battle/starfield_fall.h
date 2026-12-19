#ifndef ALCHEMY_BATTLE_STARFIELD_FALL_H
#define ALCHEMY_BATTLE_STARFIELD_FALL_H

// Meteor and Outer Space count the fall and burst separately. A or B
// can skip the rest of the fall from the indicated tick. The burst
// always starts at tick zero and runs to the end.
typedef enum STARFIELD_FALL_MODE
{
    STARFIELD_FALL_METEOR,     // one sprite
    STARFIELD_FALL_OUTER_SPACE // the two halves of the Fusion Dragon
} STARFIELD_FALL_MODE;

#define STARFIELD_FALL_TICKS            192
#define STARFIELD_FALL_METEOR_SKIP_TICK 5
#define STARFIELD_FALL_DRAGON_SKIP_TICK 17
#define STARFIELD_FALL_BURST_TICKS      54
#define STARFIELD_FALL_CRASH_TICK       40
#define STARFIELD_FALL_DAMAGE_TICK      48

// The dissolve uncovers a starfield on BG2. The ragged edge adds
// 64 rows to the sweep so even the last column clears.
#define STARFIELD_FALL_STARS            256
#define STARFIELD_FALL_RAGGED_EDGE      64
// The backdrop turns blue, then green, as the glow passes these levels.
#define STARFIELD_FALL_GLOW_BLUE_LEVEL  32
#define STARFIELD_FALL_GLOW_GREEN_LEVEL 80

// The fall uses the first 32 state particles as flames and the next 16 as
// landings. The burst draws all 64 as rising motes, resetting positions
// only in the flame slots.
#define STARFIELD_FALL_FLAME_COUNT      32
#define STARFIELD_FALL_LANDINGS         16

// Once the full-screen transfer stops, the map buffer holds the burst's
// flashes followed by its embers. Only the first 64 of each are drawn.
#define STARFIELD_FALL_FLASHES          128
#define STARFIELD_FALL_EMBER_COUNT      512
#define STARFIELD_FALL_FLASHES_DRAWN    64
#define STARFIELD_FALL_EMBERS_DRAWN     64
#define STARFIELD_FALL_EMBER_SIZE_MAX   9

// Three more flashes rise per tick after the flash cue. The background
// brightens from STARFIELD_FALL_BRIGHTEN_DELAY ticks after the cue.
#define STARFIELD_FALL_FLASH_TICK       16
#define STARFIELD_FALL_BRIGHTEN_DELAY   20
#define STARFIELD_FALL_FLASH_PICTURES   7
// The blast sheet has seven flash pictures followed by two sets of motes.
#define STARFIELD_FALL_MOTE_PICTURES    (16 * 16 + 32 * 32 + 5 * 48 * 48)

// FlameSheetB holds six flames, then three large and three small glows.
// The fall uses only the brightest glow of each size.
#define STARFIELD_FALL_FLAME_SIZE       32
#define STARFIELD_FALL_LARGE_GLOW_SIZE  24
#define STARFIELD_FALL_SMALL_GLOW_SIZE  8

// Where each picture begins in FlameSheetB, in bytes.
typedef enum FLAME_SHEET_B_PICTURE
{
    STARFIELD_FALL_FLAMES = 0, // The six 32x32 flames, in a row
    // The brightest 24x24 glow
    STARFIELD_FALL_LARGE_GLOW =
        STARFIELD_FALL_FLAMES
        + 6 * STARFIELD_FALL_FLAME_SIZE * STARFIELD_FALL_FLAME_SIZE
        + 2 * STARFIELD_FALL_LARGE_GLOW_SIZE * STARFIELD_FALL_LARGE_GLOW_SIZE,
    // The brightest 8x8 glow
    STARFIELD_FALL_SMALL_GLOW =
        STARFIELD_FALL_LARGE_GLOW
        + STARFIELD_FALL_LARGE_GLOW_SIZE * STARFIELD_FALL_LARGE_GLOW_SIZE
        + 2 * STARFIELD_FALL_SMALL_GLOW_SIZE * STARFIELD_FALL_SMALL_GLOW_SIZE
} FLAME_SHEET_B_PICTURE;

#endif
