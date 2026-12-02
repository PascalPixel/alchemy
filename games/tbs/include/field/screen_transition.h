#ifndef ALCHEMY_FIELD_SCREEN_TRANSITION_H
#define ALCHEMY_FIELD_SCREEN_TRANSITION_H

// What the field engine's parts share with the files that define their tables:
// the item-display and Reveal scripts, the palette fade's colour curves, and
// the screen transitions' shapes, tables and window values.

#include "types.h"
#include "system/definitions.h"

struct ACTOR;

// A run of screen lines in a transition shape: one window edge pair for every
// line, or, when that is 0, edges moving from left x0 and right y0 to left x1
// and right y1 down the run.
typedef struct TRANSITION_SPAN
{
    Uint16 count; // lines; 0 for an unused run
    Uint16 value; // (left << 8 | right) pair for every line in run, or 0 for
                  // sloped edges below
    Uint8  x0;    // screen pixels: the left edge on the run's first line
    Uint8  x1;    // screen pixels: the left edge the run moves toward
    Uint8  y0;    // screen pixels: the right edge on the run's first line
    Uint8  y1;    // screen pixels: the right edge the run moves toward
} TRANSITION_SPAN;

// A window transition's value: from 0, the screen covered, it opens to
// TRANSITION_OPEN and closes again to TRANSITION_CLOSED; a mode draws the
// opening half and the closing half mirrored.
#define TRANSITION_OPEN          32
#define TRANSITION_CLOSED        64

// WININ or WINOUT showing every layer in both windows (bits 6 and 14 set too).
#define TRANSITION_SHOW_ALL      0x7f7f

// WININ or WINOUT showing every layer in its low byte (window 0, or outside
// both windows; bit 6 set too) and nothing in its high byte.
#define TRANSITION_SHOW_LOW_BYTE 0x007f

// WININ or WINOUT showing BG0 alone, in both bytes.
#define TRANSITION_SHOW_BG0      (WININ_WIN0_BG0 | WININ_WIN1_BG0)

// One step of WINDOW_TRANSITION_SHAPE, a row of ScreenTransitionShapes chosen
// by the progress: the WININ and WINOUT values, swapped as the transition opens
// or closes, and three runs of lines written one after another from the top of
// the screen.
typedef struct TRANSITION_SHAPE
{
    Uint16          first;  // WINOUT while opening, WININ while closing
    Uint16          second; // WININ while opening, WINOUT while closing
    TRANSITION_SPAN spans[3];
} TRANSITION_SHAPE;

// The found item's picture over the leader: growing in from half size, then
// pulsing to 1.5 times its size and resting, over and over.
extern const Sint32     ItemDisplayGrowInScript[];
extern const Sint32     ItemDisplayPulseScript[];

// A Reveal marker's script, which releases it once fdIsRevealActive returns 0,
// Reveal having ended.
extern const Sint32     RevealMarkerScript[];
Bool                    fdIsRevealActive(struct ACTOR *interpreter);

// Pixels: the width of WINDOW_TRANSITION_BARS' bar on each line, by progress.
extern const Uint8      ScreenTransitionBarWidths[];

// Pixels: how far each line's edge of Reveal's rippling ellipse moves out.
extern const Sint8      ScreenTransitionEdgeOffsets[];

// The window shape of each step of WINDOW_TRANSITION_SHAPE.
extern TRANSITION_SHAPE ScreenTransitionShapes[TRANSITION_OPEN];

// The order in which the dissolve sets the 64 pixels of its tile.
extern const Uint8      ScreenTransitionDitherTable[];
#endif
