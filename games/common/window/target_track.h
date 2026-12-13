#ifndef ALCHEMY_WINDOW_TARGET_TRACK_H
#define ALCHEMY_WINDOW_TARGET_TRACK_H

#include "types.h"

// Slots for the main cursor and the other units in its range.
#define TARGET_MARKERS 6

// Eligible unit IDs for one side, including removed slots and the end
// marker. The units covered by the current spread are kept separately.
typedef struct TARGET_CANDIDATES
{
    Uint16 ids[8];
} TARGET_CANDIDATES;

static inline Sint32
AppendCandidate(TARGET_CANDIDATES *candidates, Sint32 count, Uint16 id)
{
    candidates->ids[count] = id;
    return count + 1;
}

// One of the target cursor's markers: where it stands, its state flags and
// which listed unit it marks.
typedef struct TARGET_TRACK
{
    Uint8 x;     // Screen position in pixels.
    Uint8 y;
    Uint8 flags; // bits: 7..2 ticks to stay put (CURSOR_HOLD_TICK each) | 1
                 // CURSOR_IN_SPREAD | 0 CURSOR_EASING
    Sint8 index; // The place it follows from the aimed one; TARGET_MARKERS when
                 // unused.
} TARGET_TRACK;

// TARGET_TRACK.flags: easing halfway to its unit each tick, in the current
// spread, and one tick of staying put.
#define CURSOR_EASING    (1 << 0)
#define CURSOR_IN_SPREAD (1 << 1)
#define CURSOR_HOLD_TICK (1 << 2)

// A marker starts following a new target at the main cursor.
static inline void
SetTargetTrack(TARGET_TRACK *tracks, Sint32 slot, Sint32 index, Uint8 flags)
{
    TARGET_TRACK *track  = &tracks[slot];

    track->flags        |= flags;
    if (track->index != index)
    {
        track->flags &= ~CURSOR_EASING;
        track->index  = index;
    }
}

#endif
