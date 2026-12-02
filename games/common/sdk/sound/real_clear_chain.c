// RealClearChain, the driver's ClearChain (MPLAY_JUMP_CLEAR_CHAIN): takes a
// note off its track's list of notes.

#include "sdk/sound_driver.h"

// Unlinks the note from its track's list, the list's head moving on when the
// note is first in it, and leaves the note without a track. A note already off
// a list is left as it is.
void RealClearChain(struct SoundChannel *note)
{
    struct MusicPlayerTrack *track = note->track;

    if (track != NULL)
    {
        struct SoundChannel *next     = note->next;
        struct SoundChannel *previous = note->previous;

        if (previous != NULL)
            previous->next = next;
        else
            track->notes = next;
        if (next != NULL)
            next->previous = previous;
        // FAKEMATCH(temporary): next carries the NULL the note's track takes.
        next        = NULL;
        note->track = (struct MusicPlayerTrack *)next;
    }
}
