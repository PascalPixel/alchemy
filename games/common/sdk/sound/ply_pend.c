// PEND, a song command of the sound driver: returns from a pattern to the
// cursor its PATT saved.

#include "system/asm.h"
#include "sdk/sound_driver.h"

// Leaves the innermost pattern entered, if any, going back to the command after
// its PATT.
void ply_pend(struct MusicPlayerInfo *player, struct MusicPlayerTrack *track)
{
    ASM_REGISTER(struct MusicPlayerInfo * keptPlayer, "r0") = player;
    ASM_REGISTER(struct MusicPlayerTrack * keptTrack, "r1") = track;
    ASM_REGISTER(u32 depth, "r2") = keptTrack->patternDepth;
    ASM_REGISTER(u8 *slot, "r3");

    if (depth != 0)
    {
        depth--;
        keptTrack->patternDepth = depth;
        slot                    = (u8 *)keptTrack + depth * sizeof(const u8 *);
        keptTrack->cursor =
            *(const u8 **)(slot
                           + offsetof(struct MusicPlayerTrack, patternReturns));
    }
    ASM_READ_PAIR(keptPlayer, keptTrack);
}
