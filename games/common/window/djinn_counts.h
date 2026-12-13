#ifndef ALCHEMY_WINDOW_DJINN_COUNTS_H
#define ALCHEMY_WINDOW_DJINN_COUNTS_H

// A row of set or standby Djinn counts, two tiles per element. The caller
// supplies the count for the current element as a tile or a font character.
#define DRAW_DJINN_COUNTS(                                                     \
    window, x, y, element, first, icon, putTile, putCount, count)              \
    do                                                                         \
    {                                                                          \
        for ((element) = (first); (element) < ELEMENT_COUNT; (element)++)      \
        {                                                                      \
            putTile(window, (icon) + (element), (x) + (element) * 2, y, 0);    \
            putCount(window, count, (x) + (element) * 2 + 1, y, 0);            \
        }                                                                      \
    } while (0)

#endif
