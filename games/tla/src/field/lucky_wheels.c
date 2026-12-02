// Lucky Wheels, Contigo's game of chance: the player trades game tickets for
// lines, pulls the lever up to five times and locks wheels to line up matching
// icons. It draws its own wheels and lines, and keeps an unused LZ packer.

#include "macros.h"
#include "sounds.h"
#include "edition.h"
#include "field/lucky_wheels_lzpack.h"
#include "game/stubs.h"
#include "window/stubs.h"
#include "field/lucky_wheels.h"
#include "field/field_engine.h"
#include "battle/blitter.h"
#include "battle/battle_effect_state.h"
#include "item_ids.h"

extern char MsgSlotsBet[];        // "Bet"
extern char MsgSlotsStop[];       // "{button_icon:4}:Stop slots"
extern char MsgSlotsChooseHeld[]; // "When you've chosen which slots"
extern char MsgSlotsPullLever[];  // "to lock, pull the lever!"
extern char MsgSlotsHold[];       // "{button_icon:1}:Stop"
extern char MsgSlotsRelease[];    // "{button_icon:1}:Spin"
extern char MsgSlotsStart[];      // "{button_icon:1}:Start machine"
extern char MsgSlotsAllHeld[];    // "If you lock all the slots,"
extern char MsgSlotsCannotPull[]; // "you can't pull the lever!"
extern char MsgSlotsChangeBet[];  // "Press up or down to change value"
// "{button_icon:1}:Start machine {button_icon:2}:Quit"
extern char MsgSlotsControls[];

// The paylines' canvas: 256 x 128 pixels of 8-bit colour, shown on BG2 from its
// tile 212 in the rows of its map from LUCKY_WHEELS_CANVAS_TOP_ROW to
// LUCKY_WHEELS_CANVAS_BOTTOM_ROW; the rows above and below show a clear tile,
// in the part of BG1's map below the screen that fdLuckyWheelsRun clears.
#define LUCKY_WHEELS_CANVAS_SIZE       (256 * 128)
#define LUCKY_WHEELS_CANVAS_FIRST_TILE 212
#define LUCKY_WHEELS_CANVAS_TOP_ROW    2
#define LUCKY_WHEELS_CANVAS_BOTTOM_ROW 16
#define LUCKY_WHEELS_CANVAS_TILES                                              \
    (BG_CHAR_BLOCK(0) + LUCKY_WHEELS_CANVAS_FIRST_TILE * TILE_SIZE_8BPP)
#define LUCKY_WHEELS_CANVAS_CLEAR_TILE 191
// The canvas's first 64 colours, its sparks', from a Djinn sprite sheet's
// palette and cycled through others while a win shows.
#define LUCKY_WHEELS_SPARK_COLORS      64
// The paylines' green on the canvas, colour 64, and its lighter centre.
#define LUCKY_WHEELS_LINE_COLOR        64
#define LUCKY_WHEELS_LINE_LIGHT        (LUCKY_WHEELS_LINE_COLOR + 1)
// The machine's picture: its 16 colours in BG palette 10, and its tiles from
// tile 424 of BG1's characters, all but those of the opening the wheels show
// through, which BG1's map fills with a clear tile.
#define LUCKY_WHEELS_MACHINE_PALETTE   10
#define LUCKY_WHEELS_MACHINE_TILE      424
#define LUCKY_WHEELS_CLEAR_TILE        422
// The machine's opening, in BG1's map tiles: columns 5 to 24 and rows 3 to 13.
#define LUCKY_WHEELS_IN_OPENING(column, row)                                   \
    ((column) >= 5 && (column) <= 24 && (row) > 2 && (row) <= 13)
// The icons' picture begins with its 240 colours, the sprites' first 240.
#define LUCKY_WHEELS_ICON_COLORS        240
// The jackpot banner's and the title letters' sprite palette.
#define LUCKY_WHEELS_JACKPOT_PALETTE    15
// The machine's five wheels; the cursor's next place, past the last wheel, is
// the lever.
#define LUCKY_WHEELS_REEL_COUNT         5
#define LUCKY_WHEELS_LEVER              LUCKY_WHEELS_REEL_COUNT
// Pulling the lever: 48 ticks down and back up, then 8 settling; only then can
// the wheels be stopped.
#define LUCKY_WHEELS_LEVER_PULL_TICKS   48
#define LUCKY_WHEELS_LEVER_SETTLE_TICKS 8
#define LUCKY_WHEELS_LEVER_TICKS                                               \
    (LUCKY_WHEELS_LEVER_PULL_TICKS + LUCKY_WHEELS_LEVER_SETTLE_TICKS)
// The lever sprite's place at rest, in screen pixels, and how far it is pulled
// down.
#define LUCKY_WHEELS_LEVER_X            208
#define LUCKY_WHEELS_LEVER_Y            40
#define LUCKY_WHEELS_LEVER_PULL         64
// Left alone, the spinning wheels stop one every 32 ticks; R stops one at once.
#define LUCKY_WHEELS_AUTO_STOP_TICKS    32
// The pause after a winning spin before the win is shown, and after the last
// spin loses before the game ends.
#define LUCKY_WHEELS_WIN_PAUSE          60
#define LUCKY_WHEELS_LOSS_PAUSE         45
// The stop prompt's window opens this many ticks into a spin, and its sound
// plays at LUCKY_WHEELS_STOP_PROMPT_TICK.
#define LUCKY_WHEELS_STOP_WINDOW_TICK   4
#define LUCKY_WHEELS_STOP_PROMPT_TICK   16
// Where each picture of icons.png starts in sprite tiles, in OAM's 32-byte
// steps (a 256-colour tile is two): the sprite sheet is 32 pixels wide, so a
// picture starts at the tile numbered as its row. The six symbols are 16 apart
// from 0. A wheel's lamp, not locked.
#define LUCKY_WHEELS_LAMP_TILES         96
// A locked wheel's lamp.
#define LUCKY_WHEELS_LOCKED_LAMP_TILES  128
#define LUCKY_WHEELS_CORNER_LIGHT_TILES 224
#define LUCKY_WHEELS_FRAME_LIGHT_TILES  232
#define LUCKY_WHEELS_LEVER_TILES        256
// A payline's gem, not bet on.
#define LUCKY_WHEELS_LINE_TILES         272
// A payline's gem, bet on.
#define LUCKY_WHEELS_LIT_LINE_TILES     464
// The slot the lever runs in, drawn in eight pieces 16 pixels tall down beside
// the wheels from (LUCKY_WHEELS_LEVER_SLOT_X, LUCKY_WHEELS_LEVER_SLOT_Y).
#define LUCKY_WHEELS_LEVER_SLOT_TILES   320
#define LUCKY_WHEELS_LEVER_SLOT_PIECES  8
#define LUCKY_WHEELS_LEVER_SLOT_X       206
#define LUCKY_WHEELS_LEVER_SLOT_Y       12
// The cursor's hand.
#define LUCKY_WHEELS_HAND_TILES         496
// A pull's number, the current one large.
#define LUCKY_WHEELS_PULL_TILES         528
// The cursor's blinking arrows.
#define LUCKY_WHEELS_ARROW_TILES        688
// The symbols round a wheel, each 16 pixels tall: a wheel turns once in 336
// pixels, 8 a tick, and stops only with a symbol centred on a line.
#define LUCKY_WHEELS_REEL_SYMBOLS       21
#define LUCKY_WHEELS_SYMBOL_HEIGHT      16
#define LUCKY_WHEELS_REEL_TURN                                                 \
    (LUCKY_WHEELS_REEL_SYMBOLS * LUCKY_WHEELS_SYMBOL_HEIGHT)
#define LUCKY_WHEELS_SPIN_SPEED     8
// The seven paylines: the two diagonals (0 and 6) and the five rows between.
#define LUCKY_WHEELS_PAYLINES       7
#define LUCKY_WHEELS_MIDDLE_LINE    3
#define LUCKY_WHEELS_BET_MAX        4
// The pulls of the lever after the first, before betting again.
#define LUCKY_WHEELS_RESPINS        4
// The places on each wheel given the symbols 0 to 4 and three wilds.
#define LUCKY_WHEELS_PLACED_SYMBOLS 8

// The wheels' symbols, in icons.png's order.
typedef enum LUCKY_WHEELS_SYMBOL
{
    LUCKY_WHEELS_SHIRT,
    LUCKY_WHEELS_HEART,
    LUCKY_WHEELS_BOOT,
    LUCKY_WHEELS_STAR,
    LUCKY_WHEELS_RING,
    LUCKY_WHEELS_MOON
} LUCKY_WHEELS_SYMBOL;

// The symbol that matches any other on a payline.
#define LUCKY_WHEELS_WILD_SYMBOL LUCKY_WHEELS_MOON

// What a line of each symbol wins, as the prize sign reads it: "Shirts win
// undershirts, Rings win rings, Boots win boots, Stars and Hearts win you
// items..." and Moons "can win you anything." Contigo then gives one of three
// items of the kind.
typedef enum LUCKY_WHEELS_PRIZE
{
    LUCKY_WHEELS_PRIZE_UNDERSHIRT, // a Mythril, Silk or Running Shirt
    LUCKY_WHEELS_PRIZE_BOOTS,      // Hyper, Quick or Fur Boots
    LUCKY_WHEELS_PRIZE_RING,       // an Adept, War or Sleep Ring
    LUCKY_WHEELS_PRIZE_HEART_ITEM, // a Potion, Vial or Nut
    LUCKY_WHEELS_PRIZE_STAR_ITEM,  // a Water of Life, Psy Crystal or Elixir
    LUCKY_WHEELS_PRIZE_ANYTHING    // one of the five kinds above
} LUCKY_WHEELS_PRIZE;

// The machine fades in and out over 16 ticks, a sixteenth of full brightness a
// tick; the win flashes the screen darker over as many.
#define LUCKY_WHEELS_FADE_TICKS         16
// The win cycles the background through five palettes, 16 ticks each.
#define LUCKY_WHEELS_CYCLE_TICKS        16
#define LUCKY_WHEELS_CYCLE_PALETTES     5
// The jackpot sparks: four bursts of 256 in turn, one every eight ticks.
#define LUCKY_WHEELS_BURST_SPARKS       256
#define LUCKY_WHEELS_SPARK_COUNT        (4 * LUCKY_WHEELS_BURST_SPARKS)
// A spark's size steps down every 12 ticks of its life, from 2 or 3 to 1.
#define LUCKY_WHEELS_SPARK_SHRINK_TICKS 12
// A held direction moves the cursor once, waits 12 ticks, then moves it again
// with 4 ticks between each move.
#define LUCKY_WHEELS_REPEAT_DELAY       12
#define LUCKY_WHEELS_REPEAT_INTERVAL    4

// Lucky Wheels' stages (LUCKY_WHEELS_STATE.stage).
typedef enum LUCKY_WHEELS_STAGE
{
    LUCKY_WHEELS_BETTING        = 0,  // Up and Down change the bet, A spins, B
                                      // leaves
    LUCKY_WHEELS_SPINNING       = 1,  // the wheels spin until R or time stops
                                      // each
    LUCKY_WHEELS_WON            = 2,  // a payline won: a pause
    LUCKY_WHEELS_SHOWING_WIN    = 3,  // the win is shown until A
    LUCKY_WHEELS_CHOOSING_LOCKS = 5,  // choose wheels to lock, or pull the
                                      // lever
    LUCKY_WHEELS_DONE           = 10, // the game ends
    LUCKY_WHEELS_NO_WIN         = 11, // no payline won: A to choose locks
    LUCKY_WHEELS_OUT_OF_SPINS   = 20, // the last pull lost: a pause, then the
                                      // end
} LUCKY_WHEELS_STAGE;

// The machine's lights, its four corners first and then the lights along its
// frame.
#define LUCKY_WHEELS_MACHINE_LIGHTS 14
#define LUCKY_WHEELS_CORNER_LIGHTS  4

// Lucky Wheels' tables, the same in both games.

// Where each spark picture (a square 2 to 20 pixels on a side) starts: size s
// (1 to 10) is a square 2s pixels a side, after the smaller squares' pixels.
const Uint16 LuckyWheelsSparkPictureOffsets[] = {
    0, 4, 20, 56, 120, 220, 364, 560, 816, 1140};

// The prize of each wheel symbol (LUCKY_WHEELS_PRIZE), kept in
// REEL_SAVE.wonPrizes for each winning line.
const Uint8 LuckyWheelsSymbolPrizes[] = {
    [LUCKY_WHEELS_SHIRT] = LUCKY_WHEELS_PRIZE_UNDERSHIRT,
    [LUCKY_WHEELS_HEART] = LUCKY_WHEELS_PRIZE_HEART_ITEM,
    [LUCKY_WHEELS_BOOT]  = LUCKY_WHEELS_PRIZE_BOOTS,
    [LUCKY_WHEELS_STAR]  = LUCKY_WHEELS_PRIZE_STAR_ITEM,
    [LUCKY_WHEELS_RING]  = LUCKY_WHEELS_PRIZE_RING,
    [LUCKY_WHEELS_MOON]  = LUCKY_WHEELS_PRIZE_ANYTHING,
};

// The tile of each title letter.
const Uint8 LuckyWheelsTitleLetterTiles[LUCKY_WHEELS_TITLE_LETTERS] = {
#if LANGUAGE == LANGUAGE_JAPANESE
    0, 1, 2, 3, 4, 2, 5, 6
#elif LANGUAGE == LANGUAGE_SPANISH
    7, 0, 1, 2, 3, 4, 5, 6, 7
#else
    0, 1, 2, 3, 4, 5, 6, 7
#endif
};

// The positions of the machine's lights, in screen pixels: its four corners
// first, then the lights along its frame.
const Uint8 LuckyWheelsMachineSpriteX[LUCKY_WHEELS_MACHINE_LIGHTS] = {
    2, 0, 232, 232, 32, 32, 200, 200, 28, 28, 208, 208, 219, 219};
const Uint8 LuckyWheelsMachineSpriteY[LUCKY_WHEELS_MACHINE_LIGHTS] = {
    2, 152, 0, 152, 8, 104, 8, 104, 118, 140, 118, 140, 6, 108};

// The advance of each title letter.
const Uint8 LuckyWheelsTitleLetterWidths[LUCKY_WHEELS_TITLE_LETTERS] = {
#if LANGUAGE == LANGUAGE_JAPANESE
    32, 24, 22, 28, 28, 22, 18
#elif LANGUAGE == LANGUAGE_SPANISH
    16, 28, 28, 26, 26, 28, 28, 20, 24
#else
    28, 28, 26, 26, 28, 28, 20, 24
#endif
};

void   fdLuckyWheelsRun(void);

// Plays Lucky Wheels: blanks the screen, seeds the random numbers with the play
// time and runs the game. Returns 0.
Sint32 fdLuckyWheelsStart(void)
{
    REG_DISPCNT = DISPCNT_OBJ_1D_MAP;
    RandWork    = MainRoutineStateWork.playTime;
    sySoundPlayStub(MUS_TRY_YOUR_LUCK);
    fdLuckyWheelsRun();
    return 0;
}

// Writes count RGB555 colours from src to dest scaled by scale (16.16,
// toFIXED(1) keeps them). Returns 0.
Sint32
fdLuckyWheelsScaleRGB555(Uint16 *src, Uint16 *dest, FIXED scale, Sint32 count)
{
    Sint32 remaining;
    Uint32 color;
    Uint32 red;
    Uint32 green;
    Uint32 blue;

    if (count > 0)
    {
        Uint32 redMask   = RGB(31, 0, 0);
        Uint32 greenMask = RGB(0, 31, 0);
        Uint32 blueMask  = RGB(0, 0, 31);

        // Each channel is scaled where it stands, and keeps the top 16 bits.
        remaining        = count;
        do
        {
            color  = *src;
            red    = color & redMask;
            green  = color & greenMask;
            blue   = blueMask & color;
            red   *= scale;
            green *= scale;
            blue  *= scale;
            color =
                (FIXEDtoINT(red) & redMask) | (FIXEDtoINT(green) & greenMask);
            color |= FIXEDtoINT(blue) & blueMask;
            *dest  = color;
            src++;
            dest++;
            remaining--;
        } while (remaining != 0);
    }
    return 0;
}

// A VBlank-pass event: on a VBlank after the canvas is ready (transferPending),
// sends the canvas to its tiles in VRAM (LUCKY_WHEELS_CANVAS_TILES), then
// clears it or fades it into trails as transferMode says.
void fdLuckyWheelsTransferCanvas(void)
{
    BATTLE_EFFECT_STATE *state;
    Uint8               *buf;

    state = RamHeapSlots->battleEffect;
    if (state->transferPending == 1)
    {
        buf = RamHeapSlots->battleCanvas;
        switch (state->transferMode)
        {
            case CANVAS_COPY_AND_CLEAR:
                syDMAXCopy(buf,
                           (void *)LUCKY_WHEELS_CANVAS_TILES,
                           DMA_COPY_WORDS(LUCKY_WHEELS_CANVAS_SIZE / 4),
                           REG_DMA3);
                syWordsFill(
                    buf, LUCKY_WHEELS_CANVAS_SIZE, state->transferValue);
                break;
            case CANVAS_COPY_AND_FADE:
                // Trails: nonzero colour numbers drop to 1/2 or 3/4.
                if (state->transferValue == CANVAS_FADE_HALF)
                    syColorBufferHalveNonzero(
                        buf,
                        (Uint8 *)LUCKY_WHEELS_CANVAS_TILES,
                        LUCKY_WHEELS_CANVAS_SIZE);
                else
                    syColorBufferScaleNonzeroThreeQuarters(
                        buf,
                        LUCKY_WHEELS_CANVAS_TILES,
                        LUCKY_WHEELS_CANVAS_SIZE);
                break;
        }
        state->transferPending     = 0;
        state->framesSinceTransfer = 1;
    }
    else
    {
        (state->framesSinceTransfer)++;
    }
}

// Darkens the screen one step: lowers each channel of the machine's 16 colours
// and of the icons' by 1.
void fdLuckyWheelsDarkenStep(void)
{
    Uint16 *color;
    Sint32  i;

    color = (Uint16 *)&BG_PLTT_COLOR(LUCKY_WHEELS_MACHINE_PALETTE, 0);
    for (i = 0; i != PALETTE_COLORS; i++)
    {
        Sint32 b = RGB_BLUE(*color);
        Sint32 g = RGB_GREEN(*color);
        Sint32 r = RGB_RED(*color);

        b--;
        g--;
        r--;

        if (b < 0)
            b = 0;
        if (g < 0)
            g = 0;
        if (r < 0)
            r = 0;
        *color++ = RGB(r, g, b);
    }
    color = (Uint16 *)&OBJ_PLTT[1];
    for (i = 0; i != LUCKY_WHEELS_ICON_COLORS - 1; i++)
    {
        Sint32 b = RGB_BLUE(*color);
        Sint32 g = RGB_GREEN(*color);
        Sint32 r = RGB_RED(*color);

        b--;
        g--;
        r--;

        if (b < 0)
            b = 0;
        if (g < 0)
            g = 0;
        if (r < 0)
            r = 0;
        *color++ = RGB(r, g, b);
    }
}

// Moves the sparks' colours one step toward the palette of resource; the
// backdrop colour is not written back.
void fdLuckyWheelsStepSparkColors(Sint32 resource)
{
    Uint16  dest[LUCKY_WHEELS_SPARK_COLORS];
    Uint16 *color = (Uint16 *)BG_PLTT;
    Sint32  i;

    syDMAXCopy(syResourceGetTableEntry(resource),
               dest,
               DMA_COPY_WORDS(sizeof dest / 4),
               REG_DMA3);
    for (i = 0; i != LUCKY_WHEELS_SPARK_COLORS; i++, color++)
    {
        Sint32 r           = RGB_RED(*color);
        Sint32 g           = RGB_GREEN(*color);
        Sint32 b           = RGB_BLUE(*color);
        Sint32 targetRed   = RGB_RED(dest[i]);
        Sint32 targetGreen = RGB_GREEN(dest[i]);
        Sint32 targetBlue  = RGB_BLUE(dest[i]);

        if (r < targetRed)
            r++;
        else if (r > targetRed)
            r--;
        if (g < targetGreen)
            g++;
        else if (g > targetGreen)
            g--;
        if (b < targetBlue)
            b++;
        else if (b > targetBlue)
            b--;
        dest[i] = RGB(r, g, b);
    }
    syDMAXCopy(dest + 1,
               (void *)&BG_PLTT[1],
               DMA_COPY_HALFWORDS(LUCKY_WHEELS_SPARK_COLORS - 1),
               REG_DMA3);
}

// A line's step along its shorter axis, in 256ths of a pixel.
#define LINE_STEP_ONE (1 << 8)

// Draws a line from (x0, y0) to (x1, y1) on the 256 x 128 8bpp canvas (32 tiles
// across), writing only over lower colour numbers.
void fdLuckyWheelsDrawCanvasLine(
    Sint32 x0, Sint32 y0, Sint32 x1, Sint32 y1, Sint32 color)
{
    Sint32 dx       = x1 - x0;
    Sint32 dy       = y1 - y0;
    Sint32 fraction = LINE_STEP_ONE / 2;
    Uint8 *canvas   = RamHeapSlots->battleCanvas;
    Sint32 step;
    Sint32 i;
    Sint32 x;
    Sint32 y;
    Sint32 swap;
    Uint32 offset;

    if (ABS(dx) < ABS(dy))
    {
        if (dy < 0)
        {
            swap = x0;
            x0   = x1;
            x1   = swap;
            swap = y0;
            y0   = y1;
            y1   = swap;
            dx   = x1 - x0;
            // LEFTOVER(template): dy recomputed after the swap and never read
            // * again, as the shallow arm's swap below recomputes both deltas
            //   and
            // * reads dy for its y step; as the line removed.
            dy   = y1 - y0;
        }
        step = ABS(x1 - x0) * LINE_STEP_ONE / ABS(y1 - y0);
        x    = x0;
        for (i = y0; i != y1; i++)
        {
            offset =
                (((((Uint32)i >> 3) << 5) + ((Uint32)x >> 3)) << 3) + (i & 7);
            offset = (offset << 3) + (x & 7);
            if (canvas[offset] < color)
                canvas[offset] = color;
            fraction += step;
            if (fraction & LINE_STEP_ONE)
            {
                if (dx > 0)
                    x++;
                else
                    x--;
                fraction &= ~LINE_STEP_ONE;
            }
        }
    }
    else
    {
        if (dx < 0)
        {
            swap = x0;
            x0   = x1;
            x1   = swap;
            swap = y0;
            y0   = y1;
            y1   = swap;
            // LEFTOVER(template): dx recomputed after the swap and never read
            // * again, as the steep arm's swap above recomputes both deltas and
            // * reads dx for its x step; as the line removed.
            dx   = x1 - x0;
            dy   = y1 - y0;
        }
        step = ABS(y1 - y0) * LINE_STEP_ONE / ABS(x1 - x0);
        y    = y0;
        for (i = x0; i != x1; i++)
        {
            offset =
                (((((Uint32)y >> 3) << 5) + ((Uint32)i >> 3)) << 3) + (y & 7);
            offset = (offset << 3) + (i & 7);
            if (canvas[offset] < color)
                canvas[offset] = color;
            fraction += step;
            if (fraction & LINE_STEP_ONE)
            {
                if (dy > 0)
                    y++;
                else
                    y--;
                fraction &= ~LINE_STEP_ONE;
            }
        }
    }
}

// The prompt windows (all locked, start, lock and spin a wheel, stop the slots,
// choose the slots to lock) and the ticket count's digits, placed and sized for
// each language's words. Lock reads "Stop", and Japanese shows it and Spin in
// one window.
#define LUCKY_WHEELS_ALL_LOCKED_X     BY_LANGUAGE(12, 11, 11, 6, 11, 10)
#define LUCKY_WHEELS_ALL_LOCKED_WIDTH BY_LANGUAGE(18, 19, 19, 24, 19, 20)
#define LUCKY_WHEELS_START_X          BY_LANGUAGE(18, 16, 16, 22, 16, 21)
#define LUCKY_WHEELS_START_WIDTH      BY_LANGUAGE(12, 14, 14, 8, 14, 9)
#if LANGUAGE == LANGUAGE_JAPANESE
#    define LUCKY_WHEELS_LOCK_X     18
#    define LUCKY_WHEELS_LOCK_WIDTH 12
#elif LANGUAGE == LANGUAGE_GERMAN
#    define LUCKY_WHEELS_LOCK_X     22
#    define LUCKY_WHEELS_LOCK_WIDTH 8
#    define LUCKY_WHEELS_SPIN_X     21
#    define LUCKY_WHEELS_SPIN_WIDTH 9
#elif LANGUAGE == LANGUAGE_ITALIAN
#    define LUCKY_WHEELS_LOCK_X     21
#    define LUCKY_WHEELS_LOCK_WIDTH 9
#    define LUCKY_WHEELS_SPIN_X     21
#    define LUCKY_WHEELS_SPIN_WIDTH 9
#elif LANGUAGE == LANGUAGE_SPANISH
#    define LUCKY_WHEELS_LOCK_X     22
#    define LUCKY_WHEELS_LOCK_WIDTH 8
#    define LUCKY_WHEELS_SPIN_X     22
#    define LUCKY_WHEELS_SPIN_WIDTH 8
#else
#    define LUCKY_WHEELS_LOCK_X     23
#    define LUCKY_WHEELS_LOCK_WIDTH 7
#    define LUCKY_WHEELS_SPIN_X     23
#    define LUCKY_WHEELS_SPIN_WIDTH 7
#endif
#define LUCKY_WHEELS_TICKET_DIGITS                                             \
    WHEN(LUCKY_WHEELS_THREE_DIGIT_TICKET_COUNT, 3, 2)
#define LUCKY_WHEELS_TICKET_X                                                  \
    WHEN(LUCKY_WHEELS_THREE_DIGIT_TICKET_COUNT, 56, 64)
#define LUCKY_WHEELS_STOP_X              BY_LANGUAGE(23, 18, 18, 21, 18, 18)
#define LUCKY_WHEELS_STOP_WIDTH          BY_LANGUAGE(7, 12, 12, 9, 12, 12)
#define LUCKY_WHEELS_CHOOSE_LOCKED_X     JAPANESE_OR(7, 3)
#define LUCKY_WHEELS_CHOOSE_LOCKED_WIDTH JAPANESE_OR(16, 24)
// The Spanish title's first letter is its last letter's tile turned over both
// ways, drawn 16 pixels left and 8 down.
#define LUCKY_WHEELS_TITLE_FIRST_TURNED  (LANGUAGE == LANGUAGE_SPANISH)
// The first tile of the title's letters: the Japanese letters take fewer tiles,
// so they start later and end at the same place.
#define LUCKY_WHEELS_TITLE_TILES         JAPANESE_OR(896, 880)

// Lucky Wheels' state: the five reels, the game's stage, cursor, spins and bet,
// the keys read, the winning lines, the reel sprites, the windows and the
// scanline offsets that bend the reels.
typedef struct LUCKY_WHEELS_STATE
{
    REEL           reels[LUCKY_WHEELS_REEL_COUNT];
    Sint32         stage;
    Sint32         cursor;
    Sint32         spins;
    Sint32         bet;
    Uint16         keys;
    Uint16         direction;
    Uint16         pressed;
    Uint16         repeat;
    Sint32         timer;
    Sint32         spriteCount;
    Sint32         winningLines[LUCKY_WHEELS_PAYLINES];
    OAM_WORDS      oam[128];
    struct WINDOW *window;
    struct WINDOW *subWindow;
    Uint8          unusedAfterSubWindow[8]; // no code names it
    Uint16         scanlineOffsets[160];
#if LUCKY_WHEELS_PROMPT_DRAWN_ONCE
    Sint32 prompt;                          // The prompt shown while choosing
                                            // locks (LUCKY_WHEELS_PROMPT), so
                                            // it is drawn once; the Japanese
                                            // release has none and closes and
                                            // reopens its prompt window every
                                            // tick.
#endif
} LUCKY_WHEELS_STATE;

// The prompt window LUCKY_WHEELS_STATE.prompt says is open, so that it is drawn
// once rather than every tick. The all-locked prompt draws its two lines on two
// ticks; after a losing spin the first value says the "pull the lever" line is
// drawn.
typedef enum LUCKY_WHEELS_PROMPT
{
    LUCKY_WHEELS_PROMPT_NONE,
    LUCKY_WHEELS_PROMPT_ALL_LOCKED_FIRST_LINE,
    LUCKY_WHEELS_PROMPT_PULL_LEVER = LUCKY_WHEELS_PROMPT_ALL_LOCKED_FIRST_LINE,
    LUCKY_WHEELS_PROMPT_ALL_LOCKED,
    LUCKY_WHEELS_PROMPT_START,
    LUCKY_WHEELS_PROMPT_LOCK,
    LUCKY_WHEELS_PROMPT_SPIN,
} LUCKY_WHEELS_PROMPT;

// Lucky Wheels' VBlank event: reads the keys, runs the game's state (betting,
// spinning and stopping the wheels, scoring the paylines, choosing wheels to
// lock, showing a win) and builds all 128 sprites: the cursor, the title
// letters of a win, the frame, the lock lamps, the spin counter, the paylines,
// the wheel symbols, the lever and the bottom bar.
void fdLuckyWheelsUpdate(void)
{
    REEL_EFFECT_STATE  *reelEffect;
    Sint32              objectMode;
    Uint16              keys;
    Uint32              dpad;
    Sint32              tickets;
    Sint32              allLocked;
    Sint32              stoppedReels;
    Sint32              line;
    Sint32              arrowFrame;
    Sint32              x;
    Sint32              y;
    Sint32              lever;
    Sint32              k;
    Sint32              i;
    LUCKY_WHEELS_STATE *state;

    state              = (LUCKY_WHEELS_STATE *)RamHeapSlots->canvasMap;
    reelEffect         = (REEL_EFFECT_STATE *)RamHeapSlots->battleEffect;
    objectMode         = OBJ_MODE(OBJ_MODE_SEMI_TRANSPARENT);
    state->spriteCount = 0;

    syRandom();

    keys             = PerWork.data;
    dpad             = PerWork.data & KEYS_DPAD;
    state->pressed   = keys & ~state->keys;
    state->direction = dpad;
    if ((state->keys & KEYS_DPAD) == state->direction)
    {
        if (state->repeat > LUCKY_WHEELS_REPEAT_DELAY)
            state->repeat = LUCKY_WHEELS_REPEAT_DELAY;
        if (state->repeat == 0)
        {
            state->repeat = LUCKY_WHEELS_REPEAT_INTERVAL;
        }
        else
        {
            state->repeat--;
            state->direction = 0;
        }
    }
    else
    {
        state->repeat = LUCKY_WHEELS_REPEAT_DELAY;
    }
    state->keys = keys;

    if (DebugPaused == 0)
    {
        if (state->stage == LUCKY_WHEELS_BETTING)
        {
            tickets = gmPartyInventoryCountItemStub(ITEM_GAME_TICKET);
            mnTextDrawNumberInWindowStub(tickets - state->bet,
                                         LUCKY_WHEELS_TICKET_DIGITS,
                                         state->subWindow,
                                         LUCKY_WHEELS_TICKET_X,
                                         0);
            mnTextDrawNumberInWindowStub(
                state->bet, 2, state->subWindow, 64, 8);
            if (state->pressed & KEY_B)
            {
                REEL_SAVE *save    = (REEL_SAVE *)PartyDjinnRecovery;

                state->stage       = LUCKY_WHEELS_DONE;
                // The player quit while betting.
                save->wonPrizes[0] = WHEELS_PRIZES_NONE_TO_HAND_OUT;
                mnWindowCloseStub(state->window, 1);
            }
            else
            {
                if (state->pressed & KEY_UP)
                {
                    if (state->bet < LUCKY_WHEELS_BET_MAX
                        && tickets > state->bet)
                    {
                        state->bet++;
                        sySoundPlayStub(SE_MENU_CURSOR_MOVE);
                    }
                    else
                    {
                        sySoundPlayStub(SE_MENU_CANCEL);
                    }
                }
                if (state->pressed & KEY_DOWN)
                {
                    if (state->bet > 1)
                    {
                        state->bet--;
                        sySoundPlayStub(SE_MENU_CURSOR_MOVE);
                    }
                    else
                    {
                        sySoundPlayStub(SE_MENU_CANCEL);
                    }
                }
                REG_BLDCNT =
                    BLDCNT_TGT1_OBJ | BLDCNT_EFFECT_DARKEN | BLDCNT_TGT2_ALL;
                REG_BLDALPHA = BLEND_ALPHA(16, 0);
                if (state->pressed & KEY_A)
                {
                    state->stage      = LUCKY_WHEELS_SPINNING;
                    reelEffect->frame = 0;
                    mnWindowCloseStub(state->window, 1);
                    for (k = 0; k != state->bet; k++)
                        gmPartyInventoryRemoveStub(ITEM_GAME_TICKET);
                    mnWindowCloseStub(state->subWindow, 1);
                    sySoundPlayStub(SE_LUCKY_WHEELS_SPIN);
                }
            }
        }
        else if (state->stage == LUCKY_WHEELS_CHOOSING_LOCKS)
        {
            allLocked = 0;
            state->timer++;
            for (k = 0;
                 k != LUCKY_WHEELS_REEL_COUNT && state->reels[k].held != 0;
                 k++)
                ;
            if (k == LUCKY_WHEELS_REEL_COUNT)
                allLocked = 1;
            if (state->pressed & KEY_A)
            {
                state->timer      = 0;
                reelEffect->frame = 0;
                if (state->spins == LUCKY_WHEELS_RESPINS)
                {
                    state->spins  = 0;
                    state->cursor = 0;
                    state->stage  = LUCKY_WHEELS_BETTING;
                    for (i = 0; i != LUCKY_WHEELS_REEL_COUNT; i++)
                    {
                        state->reels[i].held = 0;
                        state->reels[i].stop = -1;
                    }
                }
                else if (state->cursor < LUCKY_WHEELS_LEVER)
                {
                    sySoundPlayStub(SE_LUCKY_WHEELS_HOLD);
                    state->reels[state->cursor].held ^= 1;
                }
                else if (allLocked == 0)
                {
                    sySoundPlayStub(SE_LUCKY_WHEELS_SPIN);
                    state->stage  = LUCKY_WHEELS_SPINNING;
                    state->cursor = 0;
                    for (i = 0; i != LUCKY_WHEELS_REEL_COUNT; i++)
                        state->reels[i].stop = -1;
                    state->spins++;
                }
                else
                {
                    sySoundPlayStub(SE_MENU_CANCEL);
                }
            }
            else
            {
                if (state->direction & KEY_RIGHT)
                {
                    state->cursor =
                        (state->cursor + 1) % (LUCKY_WHEELS_LEVER + 1);
                    sySoundPlayStub(SE_MENU_CURSOR_MOVE);
                }
                if (state->direction & KEY_LEFT)
                {
                    state->cursor = (state->cursor + LUCKY_WHEELS_LEVER)
                                  % (LUCKY_WHEELS_LEVER + 1);
                    sySoundPlayStub(SE_MENU_CURSOR_MOVE);
                }
            }

            if (state->stage == LUCKY_WHEELS_CHOOSING_LOCKS)
            {
#if LUCKY_WHEELS_PROMPT_DRAWN_ONCE
                if (state->cursor == LUCKY_WHEELS_LEVER)
                {
                    if (allLocked != 0)
                    {
                        if (state->prompt
                                != LUCKY_WHEELS_PROMPT_ALL_LOCKED_FIRST_LINE
                            && state->prompt != LUCKY_WHEELS_PROMPT_ALL_LOCKED)
                        {
                            mnWindowCloseStub(state->window, 1);
                            state->window = mnWindowCreateStub(
                                LUCKY_WHEELS_ALL_LOCKED_X,
                                0,
                                LUCKY_WHEELS_ALL_LOCKED_WIDTH,
                                4,
                                6);
                            mnTextDrawMessageAsTilesStub(
                                (Sint32)MsgSlotsAllHeld, state->window, 0, 0);
                            state->prompt =
                                LUCKY_WHEELS_PROMPT_ALL_LOCKED_FIRST_LINE;
                        }
                        else if (state->prompt
                                 == LUCKY_WHEELS_PROMPT_ALL_LOCKED_FIRST_LINE)
                        {
                            mnTextDrawMessageAsTilesStub(
                                (Sint32)MsgSlotsCannotPull,
                                state->window,
                                0,
                                8);
                            state->prompt = LUCKY_WHEELS_PROMPT_ALL_LOCKED;
                        }
                    }
                    else
                    {
                        if (state->prompt != LUCKY_WHEELS_PROMPT_START)
                        {
                            mnWindowCloseStub(state->window, 1);
                            state->window =
                                mnWindowCreateStub(LUCKY_WHEELS_START_X,
                                                   0,
                                                   LUCKY_WHEELS_START_WIDTH,
                                                   3,
                                                   6);
                            mnTextDrawMessageAsTilesStub(
                                (Sint32)MsgSlotsStart, state->window, 0, 0);
                        }
                        state->prompt = LUCKY_WHEELS_PROMPT_START;
                    }
                }
                else if (state->reels[state->cursor].held == 0)
                {
                    if (state->prompt != LUCKY_WHEELS_PROMPT_LOCK)
                    {
                        mnWindowCloseStub(state->window, 1);
                        state->window =
                            mnWindowCreateStub(LUCKY_WHEELS_LOCK_X,
                                               0,
                                               LUCKY_WHEELS_LOCK_WIDTH,
                                               3,
                                               6);
                        mnTextDrawMessageAsTilesStub(
                            MsgSlotsHold, state->window, 0, 0);
                    }
                    state->prompt = LUCKY_WHEELS_PROMPT_LOCK;
                }
                else
                {
                    if (state->prompt != LUCKY_WHEELS_PROMPT_SPIN)
                    {
                        mnWindowCloseStub(state->window, 1);
                        state->window =
                            mnWindowCreateStub(LUCKY_WHEELS_SPIN_X,
                                               0,
                                               LUCKY_WHEELS_SPIN_WIDTH,
                                               3,
                                               6);
                        mnTextDrawMessageAsTilesStub(
                            (Sint32)MsgSlotsRelease, state->window, 0, 0);
                    }
                    state->prompt = LUCKY_WHEELS_PROMPT_SPIN;
                }
#else
                mnWindowCloseStub(state->window, 1);
                if (state->cursor == LUCKY_WHEELS_LEVER)
                {
                    if (allLocked != 0)
                    {
                        state->window =
                            mnWindowCreateStub(LUCKY_WHEELS_ALL_LOCKED_X,
                                               0,
                                               LUCKY_WHEELS_ALL_LOCKED_WIDTH,
                                               3,
                                               6);
                        mnTextDrawMessageAsTilesStub(
                            (Sint32)MsgSlotsAllHeld, state->window, 0, 0);
                    }
                    else
                    {
                        state->window =
                            mnWindowCreateStub(LUCKY_WHEELS_START_X,
                                               0,
                                               LUCKY_WHEELS_START_WIDTH,
                                               3,
                                               6);
                        mnTextDrawMessageAsTilesStub(
                            (Sint32)MsgSlotsStart, state->window, 0, 0);
                    }
                }
                else
                {
                    state->window = mnWindowCreateStub(
                        LUCKY_WHEELS_LOCK_X, 0, LUCKY_WHEELS_LOCK_WIDTH, 3, 6);
                    if (state->reels[state->cursor].held == 0)
                        mnTextDrawMessageAsTilesStub(
                            MsgSlotsHold, state->window, 0, 0);
                    else
                        mnTextDrawMessageAsTilesStub(
                            (Sint32)MsgSlotsRelease, state->window, 0, 0);
                }
#endif
            }
            else
            {
                mnWindowCloseStub(state->window, 1);
            }
        }
        else if (state->stage == LUCKY_WHEELS_WON)
        {
            state->timer++;
            objectMode = 0;
            if (state->timer == LUCKY_WHEELS_WIN_PAUSE)
            {
                state->stage = LUCKY_WHEELS_SHOWING_WIN;
                sySoundPlayStub(MUS_SUPER_LUCKY);
                state->timer = 0;
                REG_BLDCNT =
                    BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
                REG_BLDALPHA              = BLEND_ALPHA(16, 16);
                reelEffect->transferMode  = CANVAS_COPY_AND_FADE;
                reelEffect->transferValue = CANVAS_FADE_THREE_QUARTERS;
            }
        }
        else if (state->stage == LUCKY_WHEELS_SHOWING_WIN)
        {
            state->timer++;
            objectMode = 0;
            if (state->pressed & KEY_A)
            {
                state->stage = LUCKY_WHEELS_DONE;
                sySoundPlayStub(SE_MENU_CONFIRM);
            }
        }
        else if (state->stage == LUCKY_WHEELS_NO_WIN)
        {
#if LUCKY_WHEELS_PROMPT_DRAWN_ONCE
            if (state->prompt == LUCKY_WHEELS_PROMPT_NONE)
            {
                state->prompt = LUCKY_WHEELS_PROMPT_PULL_LEVER;
                mnTextDrawMessageAsTilesStub(
                    MsgSlotsPullLever, state->window, 0, 8);
            }
#endif
            if (state->pressed & KEY_A)
            {
                state->stage = LUCKY_WHEELS_CHOOSING_LOCKS;
#if LUCKY_WHEELS_PROMPT_DRAWN_ONCE
                state->prompt = LUCKY_WHEELS_PROMPT_NONE;
#endif
                sySoundPlayStub(SE_MENU_CONFIRM);
                mnWindowCloseStub(state->window, 1);
            }
        }
        else if (state->stage == LUCKY_WHEELS_OUT_OF_SPINS)
        {
            state->timer++;
            if (state->timer == LUCKY_WHEELS_LOSS_PAUSE)
                state->stage = LUCKY_WHEELS_DONE;
        }
        else if (state->stage != LUCKY_WHEELS_DONE)
        {
            if (state->timer == LUCKY_WHEELS_STOP_WINDOW_TICK)
            {
                state->window = mnWindowCreateStub(
                    LUCKY_WHEELS_STOP_X, 17, LUCKY_WHEELS_STOP_WIDTH, 3, 6);
                mnTextDrawMessageAsTilesStub(MsgSlotsStop, state->window, 0, 0);
            }
            if (state->timer == LUCKY_WHEELS_STOP_PROMPT_TICK)
                sySoundPlayStub(SE_LUCKY_WHEELS_STOP_PROMPT);
            if (state->timer > LUCKY_WHEELS_LEVER_TICKS)
            {
                if (reelEffect->frame >= LUCKY_WHEELS_AUTO_STOP_TICKS
                    || (state->pressed & KEY_R))
                {
                    reelEffect->frame = 0;
                    for (i = 0; i != LUCKY_WHEELS_REEL_COUNT; i++)
                    {
                        if (state->reels[i].held == 0
                            && state->reels[i].stop == -1)
                        {
                            // It stops 4 to 7 ticks on, at the next symbol
                            // centred on a line.
                            state->reels[i].stop = (syRandom() & 3) + 4;
                            sySoundPlayStub(SE_LUCKY_WHEELS_STOP);
                            break;
                        }
                    }
                }
            }

            for (i = 0; i != LUCKY_WHEELS_REEL_COUNT; i++)
            {
                if (state->reels[i].stop > 0)
                    state->reels[i].stop--;
            }

            stoppedReels = 0;
            for (i = 0; i != LUCKY_WHEELS_REEL_COUNT; i++)
            {
                if (state->reels[i].held == 1)
                    stoppedReels++;
                else if (state->reels[i].stop == 0
                         && (state->reels[i].pos
                             & (LUCKY_WHEELS_SYMBOL_HEIGHT - 1))
                                == LUCKY_WHEELS_SYMBOL_HEIGHT / 2)
                    stoppedReels++;
            }

            if (stoppedReels == LUCKY_WHEELS_REEL_COUNT)
            {
                REEL_SAVE *save = (REEL_SAVE *)PartyDjinnRecovery;
                Sint32     hits = 0;

                for (line = 0; line != LUCKY_WHEELS_PAYLINES; line++)
                {
                    Sint32 mixed;
                    Sint32 lineSymbol;

                    lineSymbol                = -1;
                    mixed                     = 0;
                    state->winningLines[line] = 0;
                    // A bet of one plays the middle line, each more the two
                    // lines either side of those, the diagonals last.
                    if (line > LUCKY_WHEELS_MIDDLE_LINE - state->bet
                        && line < state->bet + LUCKY_WHEELS_MIDDLE_LINE)
                    {
                        for (i = 0; i != LUCKY_WHEELS_REEL_COUNT; i++)
                        {
                            Sint32 symbol;

                            // Line 0 runs down from the second row of the first
                            // wheel to the sixth of the last, line 6 back up;
                            // the others are rows.
                            if (line == 0)
                                symbol =
                                    state->reels[i].symbols
                                        [(i
                                          - state->reels[i].pos
                                                / LUCKY_WHEELS_SYMBOL_HEIGHT
                                          + LUCKY_WHEELS_REEL_SYMBOLS + 1)
                                         % LUCKY_WHEELS_REEL_SYMBOLS];
                            else if (line == LUCKY_WHEELS_PAYLINES - 1)
                                symbol =
                                    state->reels[i].symbols
                                        [(-i
                                          - state->reels[i].pos
                                                / LUCKY_WHEELS_SYMBOL_HEIGHT
                                          + LUCKY_WHEELS_REEL_SYMBOLS + 5)
                                         % LUCKY_WHEELS_REEL_SYMBOLS];
                            else
                                symbol =
                                    state->reels[i].symbols
                                        [(line
                                          - state->reels[i].pos
                                                / LUCKY_WHEELS_SYMBOL_HEIGHT
                                          + LUCKY_WHEELS_REEL_SYMBOLS)
                                         % LUCKY_WHEELS_REEL_SYMBOLS];
                            if (symbol != LUCKY_WHEELS_WILD_SYMBOL)
                            {
                                if (lineSymbol == -1)
                                    lineSymbol = symbol;
                                else if (lineSymbol != symbol)
                                    mixed = 1;
                            }
                        }
                        if (mixed == 0)
                        {
                            state->winningLines[line] = 1;
                            save->wonPrizes[hits] =
                                LuckyWheelsSymbolPrizes[lineSymbol];
                            hits++;
                        }
                    }
                }
                state->timer = 0;
                if (hits != 0)
                {
                    save->wonPrizes[hits] = WHEELS_PRIZES_END;
                    state->stage          = LUCKY_WHEELS_WON;
                    sySoundPlayStub(SE_THUNDER);
                    reelEffect->transferMode  = CANVAS_COPY_AND_CLEAR;
                    reelEffect->transferValue = 0;
                    REG_BLDCNT                = 0;
                    mnWindowCloseStub(state->window, 1);
                }
                else
                {
                    state->stage = LUCKY_WHEELS_NO_WIN;
#if LUCKY_WHEELS_PROMPT_DRAWN_ONCE
                    state->prompt = LUCKY_WHEELS_PROMPT_NONE;
#endif
                    mnWindowCloseStub(state->window, 1);
                    if (state->spins < LUCKY_WHEELS_RESPINS)
                    {
                        Sint32 msg;

                        state->window =
                            mnWindowCreateStub(LUCKY_WHEELS_CHOOSE_LOCKED_X,
                                               16,
                                               LUCKY_WHEELS_CHOOSE_LOCKED_WIDTH,
                                               4,
                                               6);
                        msg = (Sint32)MsgSlotsChooseHeld;
                        mnTextDrawMessageAsTilesStub(msg, state->window, 0, 0);
                        mnTextDrawMessageAsTilesStub(
                            msg + 1, state->window, 0, 8);
                    }
                    if (state->spins == LUCKY_WHEELS_RESPINS)
                    {
                        Sint32 left =
                            gmPartyInventoryCountItemStub(ITEM_GAME_TICKET);
                        struct WINDOW *window;
                        Sint32         msg;

                        // DEAD: both arms set the out-of-spins state, so the
                        // ticket count cannot change it; the ROM keeps the
                        // compare and both stores.
                        if (left > 0)
                            state->stage = LUCKY_WHEELS_OUT_OF_SPINS;
                        else
                            state->stage = LUCKY_WHEELS_OUT_OF_SPINS;
                        if (state->bet > left)
                            state->bet = left;
                        state->spins  = 0;
                        state->cursor = 0;
                        for (i = 0; i != LUCKY_WHEELS_REEL_COUNT; i++)
                        {
                            state->reels[i].held = 0;
                            state->reels[i].stop = -1;
                        }
                        reelEffect->transferMode  = CANVAS_COPY_AND_CLEAR;
                        reelEffect->transferValue = 0;
                        REG_BLDCNT                = 0;
                        window           = mnWindowCreateStub(18, 0, 12, 4, 6);
                        state->subWindow = window;
                        // "Game ticket" above "Bet".
                        msg              = MsgSlotsBet;
                        mnTextDrawMessageAsTilesStub(msg, window, 0, 8);
                        mnTextDrawMessageAsTilesStub(
                            msg - 1, state->subWindow, 0, 0);
                    }
                }
            }

            if (state->stage == LUCKY_WHEELS_SPINNING)
            {
                for (i = 0; i != LUCKY_WHEELS_REEL_COUNT; i++)
                {
                    REEL *reel = &state->reels[i];

                    if (reel->held == 0)
                    {
                        if (reel->stop != 0)
                            reel->pos += LUCKY_WHEELS_SPIN_SPEED;
                        else if ((reel->pos & (LUCKY_WHEELS_SYMBOL_HEIGHT - 1))
                                 != LUCKY_WHEELS_SYMBOL_HEIGHT / 2)
                            reel->pos += LUCKY_WHEELS_SPIN_SPEED;
                        if (reel->pos == LUCKY_WHEELS_REEL_TURN)
                            reel->pos = 0;
                    }
                }
            }
            (reelEffect->frame)++;
            state->timer++;
        }
    }

    if (state->stage == LUCKY_WHEELS_CHOOSING_LOCKS)
    {
        x          = state->cursor * 36 + 36;
        y          = 128;
        arrowFrame = 0;
        if ((state->timer & 15) <= 7)
            arrowFrame = 1;
        if (state->cursor == LUCKY_WHEELS_LEVER)
        {
            x = LUCKY_WHEELS_LEVER_X;
            y = 32;
        }
        state->oam[state->spriteCount].attr01 = OBJ_X(x - 12) | objectMode
                                              | (y + 8) | OBJ_SIZE_32X16
                                              | OBJ_256_COLORS;
        state->oam[state->spriteCount].attr2 =
            arrowFrame * SPRITE_TILES_8BPP(32, 16) + LUCKY_WHEELS_ARROW_TILES;
        state->spriteCount++;
        state->oam[state->spriteCount].attr01 = OBJ_X(x + 12) | objectMode
                                              | (y + 8) | OBJ_SIZE_32X16
                                              | OBJ_256_COLORS | OBJ_HFLIP;
        state->oam[state->spriteCount].attr2 =
            arrowFrame * SPRITE_TILES_8BPP(32, 16) + LUCKY_WHEELS_ARROW_TILES;
        state->spriteCount++;
        state->oam[state->spriteCount].attr01 =
            OBJ_X(x) | objectMode | y | OBJ_SIZE_32X32 | OBJ_256_COLORS;
        state->oam[state->spriteCount].attr2 = LUCKY_WHEELS_HAND_TILES;
        state->spriteCount++;
    }

    if (state->stage == LUCKY_WHEELS_SHOWING_WIN)
    {
        for (i = 0; i != LUCKY_WHEELS_TITLE_LETTERS; i++)
        {
            PARTICLE *letter = &reelEffect->particles[i];

            if (LUCKY_WHEELS_TITLE_FIRST_TURNED && i == 0)
                state->oam[state->spriteCount].attr01 =
                    OBJ_X((PIXEL_PART(letter->x) + 512 - 16) & OBJ_X_MASK)
                    | objectMode
                    | ((PIXEL_PART(letter->y) + 256 + 8) & OBJ_Y_MASK)
                    | OBJ_SIZE_32X32 | OBJ_HFLIP | OBJ_VFLIP;
            else
                state->oam[state->spriteCount].attr01 =
                    OBJ_X(PIXEL_PART(letter->x)) | objectMode
                    | ((PIXEL_PART(letter->y) + 256) & OBJ_Y_MASK)
                    | OBJ_SIZE_32X32;
            state->oam[state->spriteCount].attr2 =
                (LuckyWheelsTitleLetterTiles[i] * SPRITE_TILES(32, 32)
                 + LUCKY_WHEELS_TITLE_TILES)
                | OBJ_PALETTE(LUCKY_WHEELS_JACKPOT_PALETTE);
#if LUCKY_WHEELS_TITLE_MOVES_TWICE_A_TICK
            // The Japanese release draws the letters without moving them.
            letter->y         += letter->velocityY;
            letter->velocityY += toFIXED(1) / 4;
            if (state->timer % 256 == i * 4 + 200)
            {
                letter->velocityY = toFIXED(6);
                letter->variant   = 0;
            }
            if (letter->y > toFIXED(64))
            {
                letter->y = toFIXED(64);
                if (letter->variant <= 1)
                    letter->velocityY = -letter->velocityY / 2;
                letter->variant++;
            }
#endif
            state->spriteCount++;
        }
    }

    for (k = 0; k != LUCKY_WHEELS_MACHINE_LIGHTS; k++)
    {
        state->oam[state->spriteCount].attr01 =
            OBJ_X(LuckyWheelsMachineSpriteX[k]) | objectMode
            | LuckyWheelsMachineSpriteY[k] | OBJ_SIZE_32X16 | OBJ_256_COLORS;
        if (k < LUCKY_WHEELS_CORNER_LIGHTS)
            state->oam[state->spriteCount].attr2 =
                OBJ_PRIORITY(1) | LUCKY_WHEELS_CORNER_LIGHT_TILES;
        else
            state->oam[state->spriteCount].attr2 =
                OBJ_PRIORITY(1) | LUCKY_WHEELS_FRAME_LIGHT_TILES;
        state->spriteCount++;
    }

    for (i = 0; i != LUCKY_WHEELS_REEL_COUNT; i++)
    {
        if (state->reels[i].held == 0)
        {
            state->oam[state->spriteCount].attr01 =
                objectMode | OBJ_X(i * 36 + 32) | 124 | OBJ_SIZE_32X32
                | OBJ_256_COLORS;
            state->oam[state->spriteCount].attr2 =
                OBJ_PRIORITY(1) | LUCKY_WHEELS_LAMP_TILES;
        }
        else
        {
            state->oam[state->spriteCount].attr01 =
                objectMode | OBJ_X(i * 36 + 32) | 124 | OBJ_SIZE_32X32
                | OBJ_256_COLORS;
            state->oam[state->spriteCount].attr2 =
                OBJ_PRIORITY(1) | LUCKY_WHEELS_LOCKED_LAMP_TILES;
        }
        state->spriteCount++;
    }

    // One sprite for each pull of the lever, the first and its re-pulls; the
    // current pull's takes other tiles.
    for (i = 0; i != LUCKY_WHEELS_RESPINS + 1; i++)
    {
        state->oam[state->spriteCount].attr01 = objectMode | OBJ_X(i * 16 + 32)
                                              | 3 | OBJ_SIZE_32X16
                                              | OBJ_256_COLORS;
        if (i == state->spins)
            state->oam[state->spriteCount].attr2 =
                (i * 2 * SPRITE_TILES_8BPP(32, 16) + LUCKY_WHEELS_PULL_TILES)
                | OBJ_PRIORITY(1);
        else
            state->oam[state->spriteCount].attr2 =
                (i * 2 * SPRITE_TILES_8BPP(32, 16) + LUCKY_WHEELS_PULL_TILES
                 + SPRITE_TILES_8BPP(32, 16))
                | OBJ_PRIORITY(1);
        state->spriteCount++;
    }

    for (line = 0; line != LUCKY_WHEELS_PAYLINES; line++)
    {
        state->oam[state->spriteCount].attr01 =
            OBJ_X((516 - ((line & 1) << 3)) & OBJ_X_MASK) | objectMode
            | (line * LUCKY_WHEELS_SYMBOL_HEIGHT + 5) | OBJ_SIZE_32X32
            | OBJ_256_COLORS;
        if (line > LUCKY_WHEELS_MIDDLE_LINE - state->bet
            && line < state->bet + LUCKY_WHEELS_MIDDLE_LINE)
            state->oam[state->spriteCount].attr2 =
                OBJ_PRIORITY(1) | LUCKY_WHEELS_LIT_LINE_TILES;
        else
            state->oam[state->spriteCount].attr2 =
                OBJ_PRIORITY(1) | LUCKY_WHEELS_LINE_TILES;
        state->spriteCount++;
    }

    for (i = 0; i != LUCKY_WHEELS_REEL_COUNT; i++)
    {
        REEL *reel = &state->reels[i];

        for (line = 0; line != LUCKY_WHEELS_PAYLINES; line++)
        {
            Sint32 symbolY  = line * LUCKY_WHEELS_SYMBOL_HEIGHT
                            + reel->pos % LUCKY_WHEELS_SYMBOL_HEIGHT;
            Sint32 index    = state->spriteCount;

            symbolY        += 4;
            state->oam[index].attr01 =
                symbolY | OBJ_X(i * 32 + 40) | OBJ_SIZE_32X16 | OBJ_256_COLORS;
            state->oam[state->spriteCount].attr2 =
                reel->symbols[(line - reel->pos / LUCKY_WHEELS_SYMBOL_HEIGHT
                               + LUCKY_WHEELS_REEL_SYMBOLS)
                              % LUCKY_WHEELS_REEL_SYMBOLS]
                    * SPRITE_TILES_8BPP(32, 16)
                | OBJ_PRIORITY(2);
            state->spriteCount++;
        }
    }

    // The lever, pulled down and let back up, then bouncing as it settles.
    lever = LUCKY_WHEELS_LEVER_Y;
    if (state->stage == LUCKY_WHEELS_SPINNING)
    {
        if (state->timer < LUCKY_WHEELS_LEVER_PULL_TICKS)
            lever = FIXEDtoINT(
                        sySin(state->timer
                              * (DEGtoANG(180) / LUCKY_WHEELS_LEVER_PULL_TICKS))
                        * LUCKY_WHEELS_LEVER_PULL)
                  + LUCKY_WHEELS_LEVER_Y;
        else if (state->timer < LUCKY_WHEELS_LEVER_TICKS)
            lever =
                FIXEDtoINT(
                    sySin(state->timer * (TRIG_TURN / 16) - TRIG_TURN * 3) * 4)
                + LUCKY_WHEELS_LEVER_Y;
    }
    state->oam[state->spriteCount].attr01 = lever | objectMode
                                          | OBJ_X(LUCKY_WHEELS_LEVER_X)
                                          | OBJ_SIZE_32X16 | OBJ_256_COLORS;
    state->oam[state->spriteCount].attr2 =
        OBJ_PRIORITY(1) | LUCKY_WHEELS_LEVER_TILES;
    state->spriteCount++;

    // The lever's slot, in eight pieces from its top: two of its own, four
    // alike and two for its bottom.
    for (k = 0; k != LUCKY_WHEELS_LEVER_SLOT_PIECES; k++)
    {
        state->oam[state->spriteCount].attr01 =
            objectMode | (k * 16 + LUCKY_WHEELS_LEVER_SLOT_Y)
            | OBJ_X(LUCKY_WHEELS_LEVER_SLOT_X) | OBJ_SIZE_32X16
            | OBJ_256_COLORS;
        if (k == 0)
            state->oam[state->spriteCount].attr2 =
                OBJ_PRIORITY(1) | LUCKY_WHEELS_LEVER_SLOT_TILES;
        else if (k == 1)
            state->oam[state->spriteCount].attr2 =
                OBJ_PRIORITY(1)
                | (LUCKY_WHEELS_LEVER_SLOT_TILES + SPRITE_TILES_8BPP(32, 16));
        else if (k == 6)
            state->oam[state->spriteCount].attr2 =
                OBJ_PRIORITY(1)
                | (LUCKY_WHEELS_LEVER_SLOT_TILES
                   + 3 * SPRITE_TILES_8BPP(32, 16));
        else if (k == 7)
            state->oam[state->spriteCount].attr2 =
                OBJ_PRIORITY(1)
                | (LUCKY_WHEELS_LEVER_SLOT_TILES
                   + 4 * SPRITE_TILES_8BPP(32, 16));
        else
            state->oam[state->spriteCount].attr2 =
                OBJ_PRIORITY(1)
                | (LUCKY_WHEELS_LEVER_SLOT_TILES
                   + 2 * SPRITE_TILES_8BPP(32, 16));
        state->spriteCount++;
    }

    while (state->spriteCount != OAM_SIZE / sizeof(OAM_WORDS))
    {
        state->oam[state->spriteCount].attr01 =
            OBJ_X(DISPLAY_WIDTH) | OBJ_SIZE_16X16 | OBJ_256_COLORS;
        state->oam[state->spriteCount].attr2 = 0;
        state->spriteCount++;
    }
}

// The title letters fdLuckyWheelsFinishTick bounces in every edition: the
// Japanese title's eight. The other editions also bounce every letter as
// fdLuckyWheelsUpdate draws it, so there the first eight move twice a tick and
// the Spanish title's ninth once: its last letter falls in and bounces at half
// the others' pace, each fall taking twice as many ticks, and drops again last.
#define LUCKY_WHEELS_BOUNCED_LETTERS 8

// The end of Lucky Wheels' tick: while a win shows it bounces the title
// letters, then restarts the HBlank DMA of the scanline offsets into BLDY and
// copies the tick's sprites to OAM.
void fdLuckyWheelsFinishTick(void)
{
    LUCKY_WHEELS_STATE *state;
    REEL_EFFECT_STATE  *reelEffect;
    volatile Uint16    *dma;
    Sint32              i;

    state      = (LUCKY_WHEELS_STATE *)RamHeapSlots->canvasMap;
    reelEffect = (REEL_EFFECT_STATE *)RamHeapSlots->battleEffect;
    if (state->stage == LUCKY_WHEELS_SHOWING_WIN)
    {
        for (i = 0; i != LUCKY_WHEELS_BOUNCED_LETTERS; i++)
        {
            PARTICLE *letter   = &reelEffect->particles[i];

            letter->y         += letter->velocityY;
            letter->velocityY += toFIXED(1) / 4;
            if (state->timer % 256 == i * 4 + 200)
            {
                letter->velocityY = toFIXED(6);
                letter->variant   = 0;
            }
            if (letter->y > toFIXED(64))
            {
                letter->y = toFIXED(64);
                if (letter->variant <= 1)
                    letter->velocityY = -letter->velocityY / 2;
                letter->variant++;
            }
        }
    }

    // dma[5] is DMA 0's control, DMA0CNT_H.
    dma     = REG_DMA0;
    dma[5] &= ~DMA_START_TIMING_DRQ_REPEAT;
    dma[5] &= ~DMA_ENABLE;
    (void)dma[5];
    // One halfword at each HBlank (repeating, destination reloaded).
    syDMAXCopy(state->scanlineOffsets,
               (void *)&REG_BLDY,
               DMA_HBLANK_HALFWORD_PER_LINE,
               (volatile Uint32 *)dma);
    if (state->spriteCount > 0)
        syDMAXCopy(
            state->oam, OAM, DMA_COPY_WORDS(state->spriteCount * 2), REG_DMA3);
}

// The left edge of the title's first letter: the Spanish title has nine letters
// and starts further left.
#define LUCKY_WHEELS_TITLE_X       SPANISH_OR(8, 24)

// The sparks of the jackpot, kept in the map metatile buffer.
#define LUCKY_WHEELS_SPARKS        ((PARTICLE *)RamMapMetatileBuffer)

// The screen lines of the wheels' top and bottom edges, and the lines from each
// that fdLuckyWheelsSetUpBetting shades.
#define LUCKY_WHEELS_WHEELS_TOP    23
#define LUCKY_WHEELS_WHEELS_BOTTOM 110
#define LUCKY_WHEELS_SHADE_LINES   40
// The darkening at the wheels' very edges, in BLDY's sixteenths.
#define LUCKY_WHEELS_SHADE_LEVEL   6

// Sets up the bouncing title letters of a win, the brightness wave of the
// screen's lines and the betting window, and starts at betting.
void fdLuckyWheelsSetUpBetting(void)
{
    LUCKY_WHEELS_STATE *state;
    REEL_EFFECT_STATE  *reelEffectState;
    PARTICLE           *letter;
    Sint32              letterX;
    Sint32              i;
    Sint32              angle;
    struct WINDOW      *window;
    Sint32              msg;

    state           = (LUCKY_WHEELS_STATE *)RamHeapSlots->canvasMap;
    reelEffectState = (REEL_EFFECT_STATE *)RamHeapSlots->battleEffect;
    letterX         = 0;
    // Twice the sparks the win uses are cleared.
    for (i = 0; i != 2 * LUCKY_WHEELS_SPARK_COUNT; i++)
        LUCKY_WHEELS_SPARKS[i].variant = 0;

    letter = reelEffectState->particles;
    for (i = 0; i != LUCKY_WHEELS_TITLE_LETTERS; i++)
    {
        letter[i].x          = INTtoFIXED(letterX + LUCKY_WHEELS_TITLE_X);
        letterX             += LuckyWheelsTitleLetterWidths[i];
        letter[i].y          = -toFIXED(32) - i * toFIXED(8);
        letter[i].velocityY  = 0;
        letter[i].variant    = 0;
    }

    for (i = 0; i != DISPLAY_HEIGHT; i++)
        state->scanlineOffsets[i] = 0;

    // The wheels darken toward their top and bottom edges, as a drum turns
    // away: BLDY falls from LUCKY_WHEELS_SHADE_LEVEL at each edge to 0 over a
    // quarter turn of the cosine.
    for (i = 0; i != LUCKY_WHEELS_SHADE_LINES; i++)
    {
        angle = i * (DEGtoANG(90) / LUCKY_WHEELS_SHADE_LINES);
        state->scanlineOffsets[LUCKY_WHEELS_WHEELS_TOP + i] =
            FIXEDtoINT((Uint32)(syCos(angle) * LUCKY_WHEELS_SHADE_LEVEL));
        state->scanlineOffsets[LUCKY_WHEELS_WHEELS_BOTTOM - i] =
            FIXEDtoINT((Uint32)(syCos(angle) * LUCKY_WHEELS_SHADE_LEVEL));
    }

    state->spins                   = 0;
    state->stage                   = LUCKY_WHEELS_BETTING;
    state->cursor                  = 0;
    reelEffectState->transferMode  = CANVAS_COPY_AND_CLEAR;
    reelEffectState->transferValue = 0;
    REG_BLDCNT                     = 0;
    window                         = mnWindowCreateStub(18, 0, 12, 4, 6);
    state->subWindow               = window;
    // "Game ticket" above "Bet".
    msg                            = MsgSlotsBet;
    mnTextDrawMessageAsTilesStub(msg, window, 0, 8);
    mnTextDrawMessageAsTilesStub(msg - 1, state->subWindow, 0, 0);
}

// The help window is narrower in Japanese, and one row shorter there when it
// shows only the controls. The jackpot banner's tiles are the title's.
#define LUCKY_WHEELS_HELP_WINDOW_X          JAPANESE_OR(6, 2)
#define LUCKY_WHEELS_HELP_WINDOW_WIDTH      JAPANESE_OR(18, 26)
#define LUCKY_WHEELS_CONTROLS_WINDOW_HEIGHT JAPANESE_OR(3, 4)
#define LUCKY_WHEELS_JACKPOT_COPY                                              \
    JAPANESE_OR(DMA_COPY_WORDS(1024), DMA_COPY_WORDS(1152))
#define LUCKY_WHEELS_JACKPOT_TILES                                             \
    (OBJ_VRAM0 + LUCKY_WHEELS_TITLE_TILES * TILE_SIZE_4BPP)

// Lucky Wheels: loads its backgrounds, sprites and palettes, fills each of the
// five wheels with 21 random symbols (eight places on each given symbols 0 to 4
// and three Moons), then runs until the player leaves: fading in, drawing the
// paylines on the canvas while betting or winning, and the jackpot's sparks and
// colour cycle while showing a win. Then fades out and frees its memory.
void fdLuckyWheelsRun(void)
{
    Sint32              picks[LUCKY_WHEELS_PLACED_SYMBOLS];
    Sint32              litLines[LUCKY_WHEELS_PAYLINES];
    DRAW_RECTANGLE      draw[2];
    Uint8              *sheet;
    void               *canvas;
    REEL_EFFECT_STATE  *reelEffectState;
    LUCKY_WHEELS_STATE *state;
    REEL_SAVE          *save;
    Uint8              *entry;
    Uint8              *tiles;
    Sint32              frame;
    Uint32              count;
    Sint32              i;
    Sint32              j;
    Sint32              k;

    sheet = syHeapSlotAllocate(HEAP_SLOT_BATTLE_SHEET, 1550);
    canvas =
        syHeapSlotAllocate(HEAP_SLOT_BATTLE_CANVAS, LUCKY_WHEELS_CANVAS_SIZE);
    reelEffectState = syHeapSlotAllocateEWRAM(HEAP_SLOT_BATTLE_EFFECT, 31612);
    state           = syHeapSlotAllocateEWRAM(HEAP_SLOT_CANVAS_MAP,
                                              sizeof(LUCKY_WHEELS_STATE));
    tiles           = RamMapMetatileBuffer;
    save            = (REEL_SAVE *)PartyDjinnRecovery;
    syResourceReservedNoOperation(RESOURCE_BATTLE_EFFECT_STUBS);
    save->wonPrizes[0] = WHEELS_PRIZES_END;
    state->repeat      = 0;
    state->bet         = 1;
    syInitEvent();
    OamCopyEnabled = 0;

    // BG1 is the machine, its tiles in order but for the opening's.
    count          = 0;
    j              = 0;
    for (k = 0; k != DISPLAY_TILE_HEIGHT; k++)
    {
        for (i = 0; i != BG_SCREEN_WIDTH; i++, j += 2)
        {
            if (LUCKY_WHEELS_IN_OPENING(i, k))
            {
                *(volatile Uint16 *)(BG_SCREEN_BLOCK(5) + j) =
                    BG_TILE_PALETTE(LUCKY_WHEELS_MACHINE_PALETTE)
                    | LUCKY_WHEELS_CLEAR_TILE;
            }
            else if (i >= DISPLAY_TILE_WIDTH)
            {
                *(volatile Uint16 *)(BG_SCREEN_BLOCK(5) + j) = 0;
            }
            else
            {
                *(volatile Uint16 *)(BG_SCREEN_BLOCK(5) + j) =
                    (BG_TILE_PALETTE(LUCKY_WHEELS_MACHINE_PALETTE)
                     | LUCKY_WHEELS_MACHINE_TILE)
                    + count;
                count++;
            }
        }
    }
    syDecompressTaggedLZ(syResourceGetTableEntry(RESOURCE_BLUE_GLOW_SHEET),
                         sheet);
    entry = syResourceGetTableEntry(RESOURCE_SLOTS_MACHINE_PICTURE);
    syDMAXCopy(entry,
               (void *)&BG_PLTT_COLOR(LUCKY_WHEELS_MACHINE_PALETTE, 0),
               DMA_COPY_WORDS(8),
               REG_DMA3);
    entry += PALETTE_BYTES;
    syDecompressTaggedLZ(entry, tiles);
    j = 0;
    for (k = 0; k != DISPLAY_TILE_HEIGHT; k++)
    {
        for (i = 0; i != DISPLAY_TILE_WIDTH; i++)
        {
            if (!LUCKY_WHEELS_IN_OPENING(i, k))
            {
                syDMAXCopy(
                    tiles + (k * DISPLAY_TILE_WIDTH + i) * TILE_SIZE_4BPP,
                    (void *)(BG_CHAR_BLOCK(2)
                             + LUCKY_WHEELS_MACHINE_TILE * TILE_SIZE_4BPP + j),
                    DMA_COPY_WORDS(8),
                    REG_DMA3);
                j += TILE_SIZE_4BPP;
            }
        }
    }
    // Clear BG1's map below the screen, then show the canvas on BG2.
    syWordsClear(BG_SCREEN_BLOCK(5)
                     + DISPLAY_TILE_HEIGHT * BG_SCREEN_WIDTH * sizeof(Uint16),
                 BG_SCREEN_SIZE
                     - DISPLAY_TILE_HEIGHT * BG_SCREEN_WIDTH * sizeof(Uint16));
    j = 0;
    for (k = 0; k != DISPLAY_TILE_HEIGHT; k++)
    {
        for (i = 0; i != BG_SCREEN_WIDTH; i++, j += 2)
        {
            if (k < LUCKY_WHEELS_CANVAS_TOP_ROW
                || k > LUCKY_WHEELS_CANVAS_BOTTOM_ROW)
                *(volatile Uint16 *)(BG_SCREEN_BLOCK(6) + j) =
                    LUCKY_WHEELS_CANVAS_CLEAR_TILE;
            else
                *(volatile Uint16 *)(BG_SCREEN_BLOCK(6) + j) =
                    (k - LUCKY_WHEELS_CANVAS_TOP_ROW) * BG_SCREEN_WIDTH + i
                    + LUCKY_WHEELS_CANVAS_FIRST_TILE;
        }
    }
    REG_BG1CNT = BGCNT_SCREEN_BASE(5) | BGCNT_CHAR_BASE(2) | BGCNT_PRIORITY(1);
    REG_BG2CNT = BGCNT_256_COLORS | BGCNT_SCREEN_BASE(6);
    BgScrollWork[0].x = 0;
    BgScrollWork[0].y = 0;
    BgScrollWork[1].x = 0;
    BgScrollWork[1].y = 0;
    BgScrollWork[2].x = 0;
    BgScrollWork[2].y = 0;
    REG_WININ         = WININ_WIN0_BG0 | WININ_WIN0_BG1 | WININ_WIN0_BG2
                      | WININ_WIN0_OBJ | WININ_WIN0_CLR | WININ_WIN1_BG0
                      | WININ_WIN1_BG1 | WININ_WIN1_BG2 | WININ_WIN1_OBJ
                      | WININ_WIN1_CLR;
    REG_WINOUT        = WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_BG2
                      | WINOUT_WIN01_CLR | WINOUT_WINOBJ_BG0 | WINOUT_WINOBJ_BG1
                      | WINOUT_WINOBJ_BG2 | WINOUT_WINOBJ_CLR;
    REG_BLDCNT        = BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
    REG_BLDALPHA      = BLEND_ALPHA(16, 16);
    REG_BG1HOFS       = 0;
    REG_BG2HOFS       = 0;
    REG_BG1VOFS       = -DISPLAY_HEIGHT;
    REG_BG2VOFS       = -DISPLAY_HEIGHT;
    // DEAD: a window round the opening, replaced at once by the whole screen;
    // the ROM keeps both stores.
    REG_WIN0H         = WIN_RANGE(40, 200);
    REG_WIN0V         = WIN_RANGE(24, 120);
    REG_WIN0H         = WIN_RANGE(0, DISPLAY_WIDTH);
    REG_WIN0V         = WIN_RANGE(0, DISPLAY_HEIGHT);
    REG_WIN1H         = WIN_RANGE(0, DISPLAY_WIDTH);
    REG_WIN1V         = WIN_RANGE(0, DISPLAY_HEIGHT);

    {
        Uint16 *bgShade        = reelEffectState->bgShade;
        Uint16 *shade          = reelEffectState->spriteShade;
        Sint32  size           = LUCKY_WHEELS_CANVAS_SIZE;

        state->stage           = LUCKY_WHEELS_BETTING;
        state->cursor          = 0;
        state->spins           = 0;
        reelEffectState->frame = 0;
        state->timer           = 0;
        syDMAXCopy(syResourceGetTableEntry(RESOURCE_JUPITER_DJINN_SHEET),
                   (void *)BG_PLTT,
                   DMA_COPY_WORDS(LUCKY_WHEELS_SPARK_COLORS / 2),
                   REG_DMA3);
        *(Uint16 *)&BG_PLTT[LUCKY_WHEELS_LINE_COLOR] = RGB(11, 28, 11);
        *(Uint16 *)&BG_PLTT[LUCKY_WHEELS_LINE_LIGHT] = RGB(22, 31, 22);
        entry = syResourceGetTableEntry(RESOURCE_SLOTS_ICONS);
        syDMAXCopy(entry,
                   (void *)OBJ_PLTT,
                   DMA_COPY_WORDS(LUCKY_WHEELS_ICON_COLORS / 2),
                   REG_DMA3);
        entry += LUCKY_WHEELS_ICON_COLORS * 2;
        syDecompressTaggedLZ(entry, tiles);
        syDMAXCopy(tiles, (void *)OBJ_VRAM0, DMA_COPY_WORDS(6960), REG_DMA3);
        entry = syResourceGetTableEntry(RESOURCE_SLOTS_JACKPOT_BANNER);
        syDMAXCopy(entry,
                   (void *)&OBJ_PLTT_COLOR(LUCKY_WHEELS_JACKPOT_PALETTE, 0),
                   DMA_COPY_WORDS(8),
                   REG_DMA3);
        entry += PALETTE_BYTES;
        syDecompressTaggedLZ(entry, tiles);
        syDMAXCopy(tiles,
                   (void *)LUCKY_WHEELS_JACKPOT_TILES,
                   LUCKY_WHEELS_JACKPOT_COPY,
                   REG_DMA3);
        mnWindowSystemInitFieldStub();
        fdLuckyWheelsSetUpBetting();

        for (i = 0; i != LUCKY_WHEELS_REEL_COUNT; i++)
        {
            REEL *reel = &state->reels[i];

            reel->pos  = LUCKY_WHEELS_SYMBOL_HEIGHT / 2;
            reel->held = 0;
            reel->stop = -1;
            for (k = 0; k != LUCKY_WHEELS_REEL_SYMBOLS; k++)
                // One of the plain symbols, all numbered below the wild one.
                reel->symbols[k] = syRandom() % LUCKY_WHEELS_WILD_SYMBOL;
        }
        // Then eight different places on each wheel take symbols 0 to 4 and
        // three wilds, so every symbol is on every wheel.
        for (i = 0; i != LUCKY_WHEELS_REEL_COUNT; i++)
        {
            REEL *reel = &state->reels[i];

            for (j = 0; j != LUCKY_WHEELS_PLACED_SYMBOLS; j++)
            {
                picks[j] = syRandom() % LUCKY_WHEELS_REEL_SYMBOLS;
                for (k = 0; k != j; k++)
                {
                    if (picks[j] == picks[k])
                    {
                        j--;
                        break;
                    }
                }
            }
            for (k = 0; k != LUCKY_WHEELS_PLACED_SYMBOLS; k++)
            {
                Sint32 rank = k;

                if (rank > LUCKY_WHEELS_WILD_SYMBOL)
                    rank = LUCKY_WHEELS_WILD_SYMBOL;
                reel->symbols[picks[k]] = rank;
            }
        }

        // The sparks' two blitters for the 256 by 128 canvas (1 << 8 by 1 <<
        // 7), clipped at its edges: every other spark keeps the brighter
        // colour, the rest add theirs.
        btEffectBuildBlitterStub(HEAP_SLOT_RAM_CODE,
                                 8,
                                 7,
                                 COMPOSITE_CLIP_X | COMPOSITE_CLIP_Y,
                                 BLITTER_MAX);
        draw[0] = RamHeapSlots->ramCode;
        btEffectBuildBlitterStub(HEAP_SLOT_RAM_CODE_PAIRED,
                                 8,
                                 7,
                                 COMPOSITE_CLIP_X | COMPOSITE_CLIP_Y,
                                 BLITTER_ADDITIVE);
        draw[1] = RamHeapSlots->ramCodePaired;
        syWordsFillEntry(canvas, size, 0);
        syDMAXCopy(canvas,
                   (void *)LUCKY_WHEELS_CANVAS_TILES,
                   DMA_COPY_WORDS(LUCKY_WHEELS_CANVAS_SIZE / 4),
                   REG_DMA3);
        syDMAXCopy((void *)BG_PLTT,
                   bgShade,
                   DMA_COPY_WORDS(BG_PLTT_SIZE / 4),
                   REG_DMA3);
        syDMAXCopy((void *)OBJ_PLTT,
                   shade,
                   DMA_COPY_WORDS(BG_PLTT_SIZE / 4),
                   REG_DMA3);
        fdLuckyWheelsScaleRGB555(shade, (Uint16 *)OBJ_PLTT, 0, BG_PLTT_COLORS);
        fdLuckyWheelsScaleRGB555(bgShade, (Uint16 *)BG_PLTT, 0, BG_PLTT_COLORS);
        REG_DISPCNT = DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON
                    | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
        if (gmPartyInventoryCountItemStub(ITEM_GAME_TICKET) == 1)
        {
            struct WINDOW *window =
                mnWindowCreateStub(LUCKY_WHEELS_HELP_WINDOW_X,
                                   16,
                                   LUCKY_WHEELS_HELP_WINDOW_WIDTH,
                                   LUCKY_WHEELS_CONTROLS_WINDOW_HEIGHT,
                                   6);

            state->window = window;
            mnTextDrawMessageAsTilesStub(MsgSlotsControls, window, 0, 0);
        }
        else
        {
            struct WINDOW *window =
                mnWindowCreateStub(LUCKY_WHEELS_HELP_WINDOW_X,
                                   16,
                                   LUCKY_WHEELS_HELP_WINDOW_WIDTH,
                                   4,
                                   6);
            Sint32 msg;

            state->window = window;
            msg           = MsgSlotsChangeBet;
            mnTextDrawMessageAsTilesStub(msg, window, 0, 0);
            mnTextDrawMessageAsTilesStub(msg + 1, state->window, 0, 8);
        }
        reelEffectState->transferPending = 0;
        sySetEvent(fdLuckyWheelsUpdate, EVENT_PASS_TICK);
        sySetEvent(fdLuckyWheelsFinishTick, EVENT_PASS_VBLANK);
        sySetEvent(fdLuckyWheelsTransferCanvas, EVENT_PASS_VBLANK);

        for (frame = 0; state->stage != LUCKY_WHEELS_DONE; frame++)
        {
            if (frame <= LUCKY_WHEELS_FADE_TICKS)
            {
                fdLuckyWheelsScaleRGB555(
                    shade,
                    (Uint16 *)OBJ_PLTT,
                    frame * (toFIXED(1) / LUCKY_WHEELS_FADE_TICKS),
                    BG_PLTT_COLORS);
                fdLuckyWheelsScaleRGB555(
                    bgShade,
                    (Uint16 *)BG_PLTT,
                    frame * (toFIXED(1) / LUCKY_WHEELS_FADE_TICKS),
                    BG_PLTT_COLORS);
            }
            if (state->stage == LUCKY_WHEELS_SHOWING_WIN)
            {
                Sint32 phase =
                    frame
                    % (LUCKY_WHEELS_CYCLE_PALETTES * LUCKY_WHEELS_CYCLE_TICKS);

                if (phase < LUCKY_WHEELS_CYCLE_TICKS)
                    fdLuckyWheelsStepSparkColors(RESOURCE_MERCURY_DJINN_SHEET);
                else if (phase < LUCKY_WHEELS_CYCLE_TICKS * 2)
                    fdLuckyWheelsStepSparkColors(RESOURCE_VENUS_DJINN_SHEET);
                else if (phase < LUCKY_WHEELS_CYCLE_TICKS * 3)
                    fdLuckyWheelsStepSparkColors(RESOURCE_EMBER_STREAK_SHEET);
                else if (phase < LUCKY_WHEELS_CYCLE_TICKS * 4)
                    fdLuckyWheelsStepSparkColors(RESOURCE_LIME_PALETTE);
                else
                    fdLuckyWheelsStepSparkColors(RESOURCE_JUPITER_DJINN_SHEET);
                if (state->timer < LUCKY_WHEELS_FADE_TICKS)
                    fdLuckyWheelsDarkenStep();
                if (state->timer > LUCKY_WHEELS_FADE_TICKS && (frame & 7) == 0)
                {
                    Sint32    x = (syRandom() & 127) + 56;
                    Sint32    y = (syRandom() & 31) + 48;
                    PARTICLE *spark =
                        &LUCKY_WHEELS_SPARKS[(frame / 8 & 3)
                                             * LUCKY_WHEELS_BURST_SPARKS];

                    for (j = 0; j != LUCKY_WHEELS_BURST_SPARKS; j++)
                    {
                        Sint32 speed;
                        Sint32 angle;

                        speed            = (syRandom() & 255) + 64;
                        angle            = syRandom() & TRIG_ANGLE_MASK;
                        spark->x         = toFIXED(x);
                        spark->y         = toFIXED(y);
                        spark->velocityX = sySin(angle) * speed >> 6;
                        spark->velocityY = -(syCos(angle) * speed) >> 6;
                        spark->variant   = (syRandom() & 15) + 16;
                        spark++;
                    }
                }
                for (j = 0; j != LUCKY_WHEELS_SPARK_COUNT; j++)
                {
                    PARTICLE *spark = &LUCKY_WHEELS_SPARKS[j];

                    if (spark->variant > 0)
                    {
                        Sint32 x;

                        spark->variant--;
                        x = spark->x;
                        if (x >= 0 && x <= toFIXED(256) - 1)
                        {
                            Sint32 y = spark->y;

                            if (y <= toFIXED(128) - 1)
                            {
                                if (y >= 0)
                                {
                                    Sint32 drawX = FIXEDtoINT(x);
                                    Sint32 drawY = FIXEDtoINT(y);
                                    Sint32 size =
                                        spark->variant
                                            / LUCKY_WHEELS_SPARK_SHRINK_TICKS
                                        + 1;

                                    draw[j & 1](
                                        canvas,
                                        sheet
                                            + LuckyWheelsSparkPictureOffsets
                                                [size - 1],
                                        drawX - size,
                                        drawY - size,
                                        size * 2,
                                        size * 2);
                                }
                            }
                        }
                        spark->x += spark->velocityX;
                        spark->y += spark->velocityY;
                        spark->velocityX =
                            spark->velocityX * 60 / DAMPING_SCALE;
                        spark->velocityY =
                            spark->velocityY * 60 / DAMPING_SCALE;
                    }
                }
            }
            // The paylines bet on while betting, or those won, blinking.
            if (state->stage == LUCKY_WHEELS_BETTING
                || state->stage == LUCKY_WHEELS_WON)
            {
                for (j = 0; j != LUCKY_WHEELS_PAYLINES; j++)
                    litLines[j] = 0;
                if (state->stage == LUCKY_WHEELS_BETTING)
                {
                    litLines[LUCKY_WHEELS_MIDDLE_LINE] = 1;
                    if (state->bet > 1)
                    {
                        litLines[LUCKY_WHEELS_MIDDLE_LINE + 1] = 1;
                        litLines[LUCKY_WHEELS_MIDDLE_LINE - 1] = 1;
                    }
                    if (state->bet > 2)
                    {
                        litLines[LUCKY_WHEELS_MIDDLE_LINE + 2] = 1;
                        litLines[LUCKY_WHEELS_MIDDLE_LINE - 2] = 1;
                    }
                    if (state->bet > 3)
                    {
                        litLines[LUCKY_WHEELS_MIDDLE_LINE + 3] = 1;
                        litLines[LUCKY_WHEELS_MIDDLE_LINE - 3] = 1;
                    }
                }
                else if ((frame & 7) <= 3)
                {
                    for (j = 0; j != LUCKY_WHEELS_PAYLINES; j++)
                        litLines[j] = state->winningLines[j];
                }
                // Each three pixels thick, its middle the lighter green.
                for (j = 0; j != 3; j++)
                {
                    Sint32 color = j != 1;

                    color        = LUCKY_WHEELS_LINE_LIGHT - color;
                    if (litLines[1])
                        fdLuckyWheelsDrawCanvasLine(
                            20, j + 19, 200, j + 19, color);
                    if (litLines[2])
                        fdLuckyWheelsDrawCanvasLine(
                            28, j + 35, 200, j + 35, color);
                    if (litLines[3])
                        fdLuckyWheelsDrawCanvasLine(
                            20, j + 51, 200, j + 51, color);
                    if (litLines[4])
                        fdLuckyWheelsDrawCanvasLine(
                            28, j + 67, 200, j + 67, color);
                    if (litLines[5])
                        fdLuckyWheelsDrawCanvasLine(
                            20, j + 83, 200, j + 83, color);
                    if (litLines[0])
                        fdLuckyWheelsDrawCanvasLine(
                            28, j + 5, 200, j + 91, color);
                    if (litLines[6])
                        fdLuckyWheelsDrawCanvasLine(
                            28, j + 97, 200, j + 11, color);
                }
            }
            reelEffectState->transferPending = 1;
            sySynch(1);
        }

        for (j = 0; j != LUCKY_WHEELS_FADE_TICKS + 1; j++)
        {
            fdLuckyWheelsScaleRGB555(
                shade,
                (Uint16 *)OBJ_PLTT,
                toFIXED(1) - j * (toFIXED(1) / LUCKY_WHEELS_FADE_TICKS),
                BG_PLTT_COLORS);
            fdLuckyWheelsScaleRGB555(
                bgShade,
                (Uint16 *)BG_PLTT,
                toFIXED(1) - j * (toFIXED(1) / LUCKY_WHEELS_FADE_TICKS),
                BG_PLTT_COLORS);
            sySynch(1);
        }
        syHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
        syHeapSlotRelease(HEAP_SLOT_RAM_CODE);
        syCloseEvent(fdLuckyWheelsTransferCanvas);
        syCloseEvent(fdLuckyWheelsUpdate);
        syCloseEvent(fdLuckyWheelsFinishTick);
        syHeapSlotRelease(HEAP_SLOT_CANVAS_MAP);
        syHeapSlotRelease(HEAP_SLOT_BATTLE_CANVAS);
        syHeapSlotRelease(HEAP_SLOT_BATTLE_EFFECT);
        syHeapSlotRelease(HEAP_SLOT_BATTLE_SHEET);
    }
}

// The LZ packer: a window of PACK_WINDOW_SIZE bytes with a hash chain for each
// byte value, PACK_LOOKAHEAD bytes read ahead of the one being packed and the
// PACK_HISTORY behind it kept in the chains, and matches of up to
// PACK_MATCH_MAX bytes at most PACK_DISTANCE_MAX back.
#define PACK_WINDOW_SIZE        1024
#define PACK_WINDOW_MASK        (PACK_WINDOW_SIZE - 1)
#define PACK_BYTE_VALUES        256
#define PACK_LOOKAHEAD          672
#define PACK_HISTORY            60
#define PACK_DISTANCE_MAX       63
// A match of up to 16 bytes takes two bytes; a longer one three, its length
// less 17 in the third, up to PACK_MATCH_MAX.
#define PACK_SHORT_MATCH_MAX    16
#define PACK_MATCH_MAX          272
// A group's flag byte is read from its top bit down, a bit an item.
#define PACK_FIRST_FLAG         (1 << 7)
// A match's code, a halfword written high byte first: its distance's bits from
// 8 up in bits 12 to 15, its length less one in bits 8 to 11 for a short match,
// and its distance's low byte.
#define PACK_CODE_DISTANCE_HIGH (~0xfff)
#define PACK_CODE_LENGTH        0xf00
#define PACK_CODE_DISTANCE_LOW  0xff

// Empties the LZ packer's hash chains and numbers its window nodes.
void fdLZPackResetSlotBuckets(void)
{
    Sint32         index;
    LZ_PACK_NODE **bucket;

    for (index = 0; index < PACK_WINDOW_SIZE; index++)
    {
        LzPackStateWork->nodes[index].slot = index;
        LzPackStateWork->nodes[index].prev = NULL;
    }
    bucket = LzPackStateWork->bucket;
    for (index = 0; index < PACK_BYTE_VALUES; index++)
    {
        *bucket++ = NULL;
    }
}

// Adds window position index to the chain of the byte it holds.
void fdLZPackInsertSlotNode(Sint32 index)
{
    LZ_PACK_STATE *state = LzPackStateWork;

    state->nodes[index].prev =
        (LZ_PACK_NODE *)&state->bucket[state->windowBytes[index]];
    state->nodes[index].next = state->bucket[state->windowBytes[index]];
    state->bucket[state->windowBytes[index]] = &state->nodes[index];
    if (state->nodes[index].next != NULL)
        state->nodes[index].next->prev = &state->nodes[index];
}

// Removes window position slot from its chain.
void fdLZPackRemoveSlotNode(Sint32 slot)
{
    if (LzPackStateWork->nodes[slot].prev != NULL)
    {
        if (LzPackStateWork->nodes[slot].next != NULL)
            LzPackStateWork->nodes[slot].next->prev =
                LzPackStateWork->nodes[slot].prev;
        LzPackStateWork->nodes[slot].prev->next =
            LzPackStateWork->nodes[slot].next;
    }
}

// Reads count more input bytes into the window from position start, dropping
// the bytes they replace from their chains; past the end of the input the
// positions are marked empty (-1).
void fdLZPackConsumeSlotBytes(Sint32 start, Sint32 count, const Uint8 *input)
{
    Sint32 limit   = count;
    Sint32 current = 0;

    if (current < count)
    {
        Uint32 mask = PACK_WINDOW_MASK;
        // The byte PACK_HISTORY behind the one being packed leaves its chain.
        Uint32 removal =
            start + PACK_WINDOW_SIZE - PACK_LOOKAHEAD - PACK_HISTORY;

        do
        {
            Uint32         slot = start + current;
            LZ_PACK_STATE *state;
            Uint32         readOffset;
            Uint32         nextOffset;
            Uint8          value;

            fdLZPackRemoveSlotNode(removal & mask);
            state              = LzPackStateWork;
            readOffset         = state->inputCursor;
            value              = input[readOffset];
            nextOffset         = readOffset + 1;
            state->inputCursor = nextOffset;
            if (nextOffset == state->inputLimit)
            {
                state->windowBytes[slot & mask] = -1;
                break;
            }

            state->windowBytes[slot & mask] = value;
            current++;
            fdLZPackInsertSlotNode(slot & mask);
            removal++;
        } while (current < count);
    }

    current++;
    if (current < limit)
    {
        Uint32 mask = PACK_WINDOW_MASK;

        do
        {
            Uint32         slot = (start + current) & mask;
            LZ_PACK_STATE *state;

            fdLZPackRemoveSlotNode(slot);
            state = LzPackStateWork;
            current++;
            state->windowBytes[slot] = -1;
        } while (current < count);
    }
}

// Appends the finished group (a flag byte and up to eight items) to the output.
void fdLZPackCopyBufferedBytes(Uint8 *dest)
{
    LZ_PACK_STATE *state = LzPackStateWork;
    Sint32         index;

    for (index = 0; index != state->outCount; index++)
    {
        dest[state->outTotal] = state->outBuf[index];
        state->outTotal++;
    }
}

// Finds the longest earlier match (up to PACK_MATCH_MAX bytes, at most
// PACK_DISTANCE_MAX back) for the bytes at window position start; matchLen
// stays 1 for none.
static __inline__ void fdLZPackFindWindowMatch(Sint32 start)
{
    LZ_PACK_NODE *node;
    Sint32        len;

    LzPackStateWork->matchLen = 1;
    if (LzPackStateWork->windowBytes[start] == -1)
    {
        return;
    }
    node = LzPackStateWork->bucket[LzPackStateWork->windowBytes[start]];
    if (start + PACK_MATCH_MAX > PACK_WINDOW_MASK)
    {
        while (node != NULL)
        {
            Sint32 distance = (start - node->slot) & PACK_WINDOW_MASK;

            if (distance > 0 && distance <= PACK_DISTANCE_MAX)
            {
                for (len = 1; len < PACK_MATCH_MAX; len++)
                {
                    if (LzPackStateWork
                            ->windowBytes[(start + len) & PACK_WINDOW_MASK]
                        != LzPackStateWork->windowBytes[(node->slot + len)
                                                        & PACK_WINDOW_MASK])
                    {
                        break;
                    }
                }
                if (LzPackStateWork->matchLen < len)
                {
                    LzPackStateWork->matchOffset = distance;
                    LzPackStateWork->matchLen    = len;
                    if (len == PACK_MATCH_MAX)
                    {
                        return;
                    }
                }
            }
            node = node->next;
        }
    }
    else
    {
        while (node != NULL)
        {
            Sint32 distance = (start - node->slot) & PACK_WINDOW_MASK;

            if (distance > 0 && distance <= PACK_DISTANCE_MAX)
            {
                for (len = 1; len < PACK_MATCH_MAX; len++)
                {
                    if (LzPackStateWork->windowBytes[start + len]
                        != LzPackStateWork->windowBytes[(node->slot + len)
                                                        & PACK_WINDOW_MASK])
                    {
                        break;
                    }
                }
                if (LzPackStateWork->matchLen < len)
                {
                    LzPackStateWork->matchOffset = distance;
                    LzPackStateWork->matchLen    = len;
                    if (len == PACK_MATCH_MAX)
                    {
                        return;
                    }
                }
            }
            node = node->next;
        }
    }
}

// Unused: packs size bytes of input into dest with a small LZ scheme and
// returns the packed size. Each group starts with a flag byte, a set bit
// marking a match: two bytes of distance and length (lengths 2 to 16), or three
// for lengths up to 272; a match is put off by one byte when the next position
// matches further. A zero match ends the stream.
UNUSED Sint32 fdLZPackPackStream(const Uint8 *input, Uint8 *dest, Sint32 size)
{
    Sint32 defer;
    Sint32 len;
    Sint32 saveOffset;
    Sint32 saveLen;
    Sint32 reach[2];
    Sint16 code;

    defer           = 0;
    LzPackStateWork = (LZ_PACK_STATE *)RamMapMetatileBuffer;
    fdLZPackResetSlotBuckets();
    LzPackStateWork->inputLimit  = size;
    LzPackStateWork->pos         = 0;
    LzPackStateWork->inputCursor = 0;
    LzPackStateWork->outTotal    = 0;
    LzPackStateWork->flagMask    = PACK_FIRST_FLAG;
    LzPackStateWork->outBuf[0]   = 0;
    LzPackStateWork->outCount    = 1;
    fdLZPackConsumeSlotBytes(0, PACK_LOOKAHEAD, input);

    while (LzPackStateWork->windowBytes[LzPackStateWork->pos] != -1)
    {
        fdLZPackFindWindowMatch(LzPackStateWork->pos);
        if (defer == 0)
        {
            len = LzPackStateWork->matchLen;
            if (LzPackStateWork->matchLen > 1)
            {
                saveOffset = LzPackStateWork->matchOffset;
                saveLen    = len;
                fdLZPackFindWindowMatch((LzPackStateWork->pos + 1)
                                        & PACK_WINDOW_MASK);
                if (LzPackStateWork->matchLen > 2)
                {
                    reach[0] = LzPackStateWork->matchLen + 1;
                    fdLZPackFindWindowMatch((LzPackStateWork->pos + len)
                                            & PACK_WINDOW_MASK);
                    reach[1] = LzPackStateWork->matchLen + len;
                    if (reach[0] >= reach[1])
                    {
                        saveLen = 1;
                        defer   = 1;
                    }
                }
                LzPackStateWork->matchOffset = saveOffset;
                LzPackStateWork->matchLen    = saveLen;
            }
        }

        if (LzPackStateWork->matchLen > 1)
        {
            defer                       = 0;
            LzPackStateWork->outBuf[0] |= LzPackStateWork->flagMask;
            if (LzPackStateWork->matchLen <= PACK_SHORT_MATCH_MAX)
            {
                code = ((LzPackStateWork->matchOffset << 4)
                        & PACK_CODE_DISTANCE_HIGH)
                     | (LzPackStateWork->matchOffset & PACK_CODE_DISTANCE_LOW)
                     | (((LzPackStateWork->matchLen - 1) << 8)
                        & PACK_CODE_LENGTH);
                LzPackStateWork->outBuf[LzPackStateWork->outCount++] =
                    (Uint16)code >> 8;
                LzPackStateWork->outBuf[LzPackStateWork->outCount++] = code;
            }
            else
            {
                code = ((LzPackStateWork->matchOffset << 4)
                        & PACK_CODE_DISTANCE_HIGH)
                     | (LzPackStateWork->matchOffset & PACK_CODE_DISTANCE_LOW);
                LzPackStateWork->outBuf[LzPackStateWork->outCount++] =
                    (Uint16)code >> 8;
                LzPackStateWork->outBuf[LzPackStateWork->outCount++] = code;
                LzPackStateWork->outBuf[LzPackStateWork->outCount++] =
                    LzPackStateWork->matchLen - (PACK_SHORT_MATCH_MAX + 1);
            }
        }
        else
        {
            LzPackStateWork->outBuf[LzPackStateWork->outCount++] =
                LzPackStateWork->windowBytes[LzPackStateWork->pos];
            LzPackStateWork->matchLen = 1;
        }

        fdLZPackConsumeSlotBytes(LzPackStateWork->pos + PACK_LOOKAHEAD,
                                 LzPackStateWork->matchLen,
                                 input);
        LzPackStateWork->pos =
            (LzPackStateWork->pos + LzPackStateWork->matchLen)
            & PACK_WINDOW_MASK;
        LzPackStateWork->flagMask >>= 1;
        if (LzPackStateWork->flagMask == 0)
        {
            fdLZPackCopyBufferedBytes(dest);
            LzPackStateWork->flagMask  = PACK_FIRST_FLAG;
            LzPackStateWork->outBuf[0] = 0;
            LzPackStateWork->outCount  = 1;
        }
    }

    LzPackStateWork->outBuf[0] |= LzPackStateWork->flagMask;
    LzPackStateWork->outBuf[LzPackStateWork->outCount++] = 0;
    LzPackStateWork->outBuf[LzPackStateWork->outCount++] = 0;
    fdLZPackCopyBufferedBytes(dest);
    return LzPackStateWork->outTotal;
}
