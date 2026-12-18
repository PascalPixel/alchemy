#ifndef ALCHEMY_WINDOW_GRID_H
#define ALCHEMY_WINDOW_GRID_H

#include "types.h"

// Pixel offset of a cell from the top left of a window's grid. Read both
// coordinates before writing the offsets so the conversion can be in place.
#define WINDOW_GRID_OFFSET(x, y, column, row, cellWidth, cellHeight)           \
    do                                                                         \
    {                                                                          \
        Sint32 gridColumn_ = (column);                                         \
        Sint32 gridRow_    = (row);                                            \
        (x)                = gridColumn_ * (cellWidth);                        \
        (y)                = gridRow_ * (cellHeight);                          \
    } while (0)

#endif
