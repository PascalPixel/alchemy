#ifndef ALCHEMY_DJINN_PREVIEW_H
#define ALCHEMY_DJINN_PREVIEW_H

// The Djinn preview's stat arrow tiles.

#include "types.h"

// The OAM entry of a window sprite, as the Djinn preview places its stat arrows
// (mnDjinnMenuDrawStatArrow): from the output's byte 16 on.
typedef struct PREVIEW_SPR
{
    Uint32 link; // the output's depth-queue link (WINDOW_SPR.link)

    union        // OAM attributes 0 and 1, written whole as 0x40000400 first.
    {
        Uint32 word;

        struct
        {
            unsigned y     : 8; // screen pixels
            unsigned flags : 8; // attribute 0's high byte: 0x04,
                                // semi-transparent
            unsigned x     : 9; // screen pixels
            unsigned high  : 7; // attribute 1's flip and size bits: 16 by 16
        } bits;
    } attributes;

    union // OAM attribute 2: the arrow's VRAM tile.
    {
        Uint32 value;

        struct
        {
            unsigned index : 10; // the tile in object VRAM
            unsigned high  : 6;  // priority and palette, 0 here
        } bits;

        struct
        {
            Uint16 low;  // attribute 2
            Uint16 high; // the following affine parameter
        } half;
    } tile;
} PREVIEW_SPR;

// The up arrow a Djinni preview shows beside a stat that would rise, 16 by 16
// pixels (graphics/ui/pointing_hand.list.tsv).
extern const Uint8 DjinnMenuArrowUpTiles[];
// The down arrow, beside a stat that would fall.
extern const Uint8 DjinnMenuArrowDownTiles[];

#endif
