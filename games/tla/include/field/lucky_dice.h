#ifndef ALCHEMY_LUCKY_DICE_H
#define ALCHEMY_LUCKY_DICE_H

// Lucky Dice, the dice game (lucky_dice.c), and the dice types and constants
// shared with Super Lucky Dice.

#include "fixed_math.h"
#include "types.h"
#include "system.h"

struct WINDOW;

// A die of the dice game: its place and velocity, 16.16, and its variant.
typedef struct DICE_PARTICLE
{
    FIXED  x;
    FIXED  y;
    FIXED  z;
    FIXED  velocityX;
    FIXED  velocityY;
    FIXED  velocityZ;
    Sint32 variant;
} DICE_PARTICLE;

// The dice game's four dice.
typedef struct DICE_STATE
{
    DICE_PARTICLE particles[4];
} DICE_STATE;

// The dice games' numbers, Lucky Dice's and Super Lucky Dice's alike: a die's
// faces.
#define DICE_FACE_COUNT       6
// A throw costs ten coins for each level of the party's average.
#define DICE_BET_PER_LEVEL    10
// The coins, and Super Lucky Dice's bet, are drawn with six digits.
#define DICE_COIN_DIGITS      6
// The dice screen fades in and out over 16 ticks, a sixteenth of full
// brightness a tick.
#define DICE_FADE_TICKS       16
// The depths from the camera a die or its shadow is drawn between: nearer or
// further is drawn as at the limit, and the nearer, the larger.
#define DICE_NEAREST_DEPTH    350
#define DICE_FARTHEST_DEPTH   650
// Where the dice's shadow starts in OBJ VRAM, in 16-colour tiles (32 bytes,
// half a 256-colour tile): after the rolling die's eighteen 256-colour views.
#define DICE_SHADOW_TILE      144
// A thrown die starts spinning at this rate, its roll angle a tick; each bounce
// takes DICE_BOUNCE_SPIN_LOSS off it.
#define DICE_THROW_SPIN       300
#define DICE_BOUNCE_SPIN_LOSS 20
// A die's roll angle (its particle's variant) crosses a face in
// DICE_TILES_PER_FACE tiles: the tile is angle / DICE_ROLL_PER_TILE and the
// face angle / DICE_ROLL_PER_FACE. It is the die's own unit, a whole roll
// DICE_ROLL_TURN, not a TRIG_TURN angle.
#define DICE_TILES_PER_FACE   3
#define DICE_ROLL_PER_TILE    1024
#define DICE_ROLL_PER_FACE    (DICE_TILES_PER_FACE * DICE_ROLL_PER_TILE)
// six faces
#define DICE_ROLL_TURN        (DICE_FACE_COUNT * DICE_ROLL_PER_FACE)
// A die's or a shadow's affine scale at DICE_NEAREST_DEPTH, in 256ths: drawn at
// twice its size, and smaller the further past it.
#define DICE_NEAREST_SCALE    128

// Lucky Dice's state as its drawing reads it: 128 OAM entries and its coins,
// winnings and help windows.
typedef struct LUCKY_DICE_SPR
{
    Uint8          filler[196];
    OAM_WORDS      oam[128];
    struct WINDOW *coinsWindow;
    struct WINDOW *winningsWindow;
    struct WINDOW *helpWindow;
} LUCKY_DICE_SPR;

// The Lucky Dice module's functions in the order of its stub table
// (src/field/lucky_dice_stubs.s). Starts the Lucky Dice minigame: leaves only
// the sprites on screen, starts the music and plays until the player quits.
// Returns 0.
Sint32 fdLuckyDiceStart(void);
Sint32 fdFixedPointMultiplyQ8(Sint32 a, Sint32 b);
Sint16 fdFixedPointDivQ8(Sint16 numerator, Sint16 denominator);
Sint16 fdFixedPointReciprocal(Sint16 value);

#endif
