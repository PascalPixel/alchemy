// The canvas wipe: the ragged sweep that blacks out or clears the canvas as the
// summons and the larger effects open and close.

#include "battle_effect_internal.h"

// How far a row of btEffectWipeCanvas's wipe lags behind its front, at most:
// each row lags a random 0 to WIPE_LAG_MAX pixels.
#define WIPE_LAG_MAX    63
// Where the across wipe's front stops, three ticks past CANVAS_SIZE +
// WIPE_LAG_MAX, where the wipe is finished.
#define WIPE_ACROSS_END 256

// Wipes the whole canvas to one colour with a ragged edge, a tick at a time: 23
// ticks across, 15 down.
void btEffectWipeCanvas(Sint32 direction, Sint32 fill)
{
    BATTLE_EFFECT_STATE *state;
    Uint8               *canvas;
    Uint8                delay[CANVAS_SIZE];
    Sint32               x;
    Sint32               y;
    Sint32               wipePos;

    canvas = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_CANVAS);
    state  = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_EFFECT);
    for (x = 0; x != CANVAS_SIZE; x++)
        delay[x] = slRandom() & WIPE_LAG_MAX;

    if (direction == CANVAS_WIPE_ACROSS)
    {
        Sint32 front;
        Sint32 speed;

        front = 0;
        speed = 1;
        x     = 0;
        do
        {
            front += speed;
            speed++;
            for (; x != front; x++)
            {
                for (y = 0; y != CANVAS_SIZE; y++)
                {
                    wipePos = x - delay[y];
                    if (wipePos >= 0)
                        if (wipePos < CANVAS_SIZE)
                            canvas[CANVAS_PIXEL_OFFSET(wipePos, y)] = 1 - fill;
                }
            }
            EFFECT_PRESENT_CANVAS(state);
        } while (front <= WIPE_ACROSS_END);
    }
    else
    {
        Sint32 front;
        Sint32 speed;

        front = 0;
        speed = 1;
        y     = 0;
        do
        {
            front += speed / 2;
            speed += 4;
            for (; y != front; y++)
            {
                for (x = 0; x != CANVAS_SIZE; x++)
                {
                    wipePos = y - delay[x];
                    if (wipePos >= 0)
                        if (wipePos < CANVAS_SIZE)
                            canvas[CANVAS_PIXEL_OFFSET(x, wipePos)] = 1 - fill;
                }
            }
            EFFECT_PRESENT_CANVAS(state);
        } while (front <= CANVAS_SIZE + WIPE_LAG_MAX);
    }
}

#undef WIPE_LAG_MAX
#undef WIPE_ACROSS_END
