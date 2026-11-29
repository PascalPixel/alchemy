// The windows' outline for a screen transition: for each scan line, the left and right edge of the
// windows on it, read off the UI tilemap by ARM code that mnScanlineWindowFillSpans copies into RAM
// for each call. The windows' rounded corners cut a pixel off each end of a window's top and bottom
// line.

#include "window/glyph_arm.h"
#include "edition.h"
#include "types.h"
#include "system/definitions.h"
#include "window/window.h"

// Builds the screen transition's window 1 edges for each of the screen's 160 scanlines from the
// window borders in the UI tilemap at `tilemap` (BG_SCREEN_WIDTH tiles a row, DISPLAY_TILE_WIDTH
// shown), so the windows stay in view while the transition covers the rest: each line takes a pair
// of halfwords in `scanlineBounds`, the second (left << 8) | right, and a corner's line is a pixel
// narrower.
void mnScanlineWindowBuildEdges(Uint16 *scanlineBounds, Uint16 *tilemap)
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
        left          = bottomLeft;
        topLeft       = bottomLeft;
        bottomRight   = bottomLeft;
        right         = bottomRight;
        topRight      = bottomRight;
        foundLeftEdge = bottomRight;
        tileColumn    = bottomRight;
        scanlineBounds++;
        for (; tileColumn < DISPLAY_TILE_WIDTH; tileColumn++)
        {
            Uint16 tile = *tilemap++;

            if (tile == 0)
                continue;
            // The first border tile establishes the left edge and a one-tile span. A later right
            // border tile extends that span.
            if (foundLeftEdge == 0)
            {
                switch (tile)
                {
                    case WINDOW_TILE_BORDER_TOP_LEFT:
                        left        = tileColumn * 8;
                        right       = left + 8;
                        topLeft     = left + 1;
                        bottomLeft  = left;
                        topRight    = bottomLeft + 7;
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
                    // Outside Japanese the left edge meeting a divider counts as a side too. XXX
                    // (no evidence): why tile 7 counts as a side; it is blank in every edition's
                    // window tiles and no code writes it into the UI tilemap, so no screen shows
                    // it.
                    case WINDOW_TILE(7):
                    case WINDOW_TILE_BORDER_LEFT:
#if TRANSITION_MASK_COUNTS_SIDE_TEES
                    case WINDOW_TILE_BORDER_LEFT_TEE:
#endif
                        left        = tileColumn * 8;
                        right       = left + 8;
                        bottomLeft  = left;
                        topLeft     = bottomLeft;
                        bottomRight = right;
                        topRight    = bottomRight;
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
#if TRANSITION_MASK_COUNTS_SIDE_TEES
                    case WINDOW_TILE_BORDER_RIGHT_TEE:
#endif
                        bottomRight = tileColumn * 8 + 8;
                        right       = bottomRight;
                        topRight    = bottomRight;
                        break;
                }
            }
        }
        // The tile row's eight scanlines, the second halfword of each pair: its top line, six
        // middle lines and its bottom line.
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
}
