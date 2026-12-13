#ifndef ALCHEMY_WINDOW_TARGET_CONDITIONS_H
#define ALCHEMY_WINDOW_TARGET_CONDITIONS_H

#include "window/window.h"

static inline void CountCondition(Sint32 active, Sint32 *count)
{
    if (active)
        (*count)++;
}

// Draws one condition and returns the next row.
static inline Sint32
DrawCureCondition(WINDOW *window, Sint32 message, Sint32 row)
{
    mnTextDrawMessageAsTiles(message, window, 0, row * 8);
    return row + 1;
}

#endif
