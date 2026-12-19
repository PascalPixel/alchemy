#ifndef ALCHEMY_LUCKY_WHEELS_H
#define ALCHEMY_LUCKY_WHEELS_H

// Lucky Wheels, Contigo's game of chance (lucky_wheels.c): its reels, its
// effect state and its saved prizes.

#include "fixed_math.h"
#include "types.h"
#include "edition_values.h"
#include "field/particle.h"

// A Lucky Wheels reel: its turn, its 21 symbols, whether it is held and where
// it stops.
typedef struct REEL
{
    Sint32 pos;
    Uint8  symbols[21];
    Uint8  held;
    Sint8  stop;
} REEL;

// Lucky Wheels' effect state: the title letters' particles, the BG and OBJ
// shades, and its transfer to the screen.
typedef struct REEL_EFFECT_STATE
{
    PARTICLE particles[LUCKY_WHEELS_TITLE_LETTERS];
    // No code names it.
    Uint8    unusedAfterParticles[1792
                               - LUCKY_WHEELS_TITLE_LETTERS * sizeof(PARTICLE)];
    Uint16   bgShade[256];
    Uint16   spriteShade[256];
    // No code names it.
    Uint8    unusedAfterSpriteShade[27776];
    Sint32   transferMode;
    Sint32   transferValue;
    Uint8    unusedAfterTransferValue[4]; // No code names it.
    Sint32   frame;
    Uint8    unusedAfterFrame[344];       // No code names it.
    Sint32   transferPending;
} REEL_EFFECT_STATE;

// The main routine's state from PartyDjinnRecovery on, as Lucky Wheels reads
// it: the prizes won, kept after the spring game's prize weights.
typedef struct REEL_SAVE
{
    Uint8 unused[320]; // summons, coins, Djinn recovery, shops, prize weights
    Sint8 wonPrizes[16];
} REEL_SAVE;

// The Lucky Wheels module's functions in the order of its stub table
// (src/field/lucky_wheels_stubs.s). Plays Lucky Wheels: blanks the screen,
// seeds the random numbers with the play time and runs the game. Returns 0.
Sint32 fdLuckyWheelsStart(void);
Sint32
fdLuckyWheelsScaleRGB555(Uint16 *src, Uint16 *dest, FIXED scale, Sint32 count);
void fdLuckyWheelsTransferCanvas(void);
void fdLuckyWheelsDarkenStep(void);
void fdLuckyWheelsStepSparkColors(Sint32 resource);
void fdLuckyWheelsDrawCanvasLine(
    Sint32 x0, Sint32 y0, Sint32 x1, Sint32 y1, Sint32 color);
void fdLuckyWheelsUpdate(void);
void fdLuckyWheelsFinishTick(void);
void fdLuckyWheelsSetUpBetting(void);
#endif
