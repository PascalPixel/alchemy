// The windows' outline for a screen transition: for each scan line, the left
// and right edge of the windows on it, read off the UI tilemap by ARM code that
// mnScanlineWindowFillSpans copies into RAM for each call. The windows' rounded
// corners cut a pixel off each end of a window's top and bottom line.

#include "edition.h"
#include "types.h"
#include "system/definitions.h"
#include "window/window.h"

// Writes the hardware window's horizontal extent, (left << 8) | right, into the
// second halfword of each of the screen's 160 lines' pairs at scanlineBounds,
// from the window borders on the UI tilemap at tilemap (BG_SCREEN_WIDTH tiles a
// row, DISPLAY_TILE_WIDTH shown), and returns the end of what it wrote. The
// left edge is the first border tile on the row, the right edge the last.
Uint16 *mnScanlineWindowBuildSpans(Uint16 *scanlineBounds, Uint16 *tilemap)
{
    Uint32 tileRow;
    Uint32 tileColumn;
    Sint32 left;
    Sint32 right;
    Sint32 topLeft;
    Sint32 bottomLeft;
    Sint32 topRight;
    Sint32 bottomRight;
    Sint32 foundLeftEdge;
    Sint32 horizontalBounds;

    for (tileRow = 0; tileRow < DISPLAY_TILE_HEIGHT; tileRow++)
    {
        bottomLeft    = 0;
        left          = 0;
        topLeft       = 0;
        bottomRight   = 0;
        right         = 0;
        topRight      = 0;
        foundLeftEdge = 0;
        tileColumn    = 0;
        scanlineBounds++;
        for (; tileColumn < DISPLAY_TILE_WIDTH; tileColumn++)
        {
            Uint16 tile = *tilemap++;

            if (tile == 0)
                continue;
            // The first border tile sets the left edge and a one-tile span; a
            // later right border tile carries the right edge out to it.
            if (foundLeftEdge == 0)
            {
                switch (tile)
                {
                    case WINDOW_TILE_BORDER_TOP_LEFT:
                        left        = tileColumn * 8;
                        right       = left + 8;
                        topLeft     = left + 1;
                        bottomLeft  = left;
                        topRight    = left + 7;
                        bottomRight = right;
                        foundLeftEdge++;
                        break;
                    case WINDOW_TILE_BORDER_BOTTOM_LEFT:
                        left        = tileColumn * 8;
                        right       = left + 8;
                        topLeft     = left;
                        bottomLeft  = left + 1;
                        topRight    = right;
                        bottomRight = left + 7;
                        foundLeftEdge++;
                        break;
                    // A side, or a side meeting a divider. Blank tile 7 in
                    // palette 15 counts as either straight edge. XXX: what
                    // places it there? The opening through Venus Lighthouse
                    // never used it in the tilemap trace (see README.md).
                    case WINDOW_TILE(7):
                    case WINDOW_TILE_BORDER_LEFT:
                    case WINDOW_TILE_BORDER_LEFT_TEE:
                        left        = tileColumn * 8;
                        right       = left + 8;
                        bottomLeft  = left;
                        topLeft     = left;
                        bottomRight = right;
                        topRight    = right;
                        foundLeftEdge++;
                }
            }
            else
            {
                switch (tile)
                {
                    case WINDOW_TILE_BORDER_TOP_RIGHT:
                        right       = tileColumn * 8 + 8;
                        topRight    = tileColumn * 8 + 7;
                        bottomRight = right;
                        break;
                    case WINDOW_TILE_BORDER_BOTTOM_RIGHT:
                        right       = tileColumn * 8 + 8;
                        topRight    = right;
                        bottomRight = tileColumn * 8 + 7;
                        break;
                    case WINDOW_TILE(7):
                    case WINDOW_TILE_BORDER_RIGHT:
                    case WINDOW_TILE_BORDER_RIGHT_TEE:
                        bottomRight = tileColumn * 8 + 8;
                        right       = bottomRight;
                        topRight    = bottomRight;
                        break;
                }
            }
        }
        // The tile row's eight scanlines: its top line, six middle lines and
        // its bottom line.
        horizontalBounds  = topRight + (topLeft << 8);
        *scanlineBounds++ = horizontalBounds;
        horizontalBounds  = right + (left << 8);
        scanlineBounds++;
        *scanlineBounds++ = horizontalBounds;
        scanlineBounds++;
        *scanlineBounds++ = horizontalBounds;
        scanlineBounds++;
        *scanlineBounds++ = horizontalBounds;
        scanlineBounds++;
        tilemap           += BG_SCREEN_WIDTH - DISPLAY_TILE_WIDTH;
        *scanlineBounds++  = horizontalBounds;
        scanlineBounds++;
        *scanlineBounds++ = horizontalBounds;
        scanlineBounds++;
        *scanlineBounds++ = horizontalBounds;
        horizontalBounds  = bottomRight + (bottomLeft << 8);
        scanlineBounds++;
        *scanlineBounds++ = horizontalBounds;
    }
    return scanlineBounds;
}
