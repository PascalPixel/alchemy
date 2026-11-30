// The helpers of the sound driver's LFOS and MOD song commands (ply_lfos and ply_mod,
// clear_buffer.s), which ply_note shares: stopping a track's modulation.

#include "system/asm.h"
#include "sdk/sound_driver.h"

// Stops the track's modulation: clears its output and phase and has its volume (or, for a pitch
// target, its pitch) worked out again.
void clear_modM(struct MusicPlayerInfo *player, struct MusicPlayerTrack *track)
{
    ASM_REGISTER(struct MusicPlayerInfo * keptPlayer, "r0") = player;
    ASM_REGISTER(struct MusicPlayerTrack * keptTrack, "r1") = track;
    ASM_REGISTER(u32 change, "r2")                          = 0;
    ASM_REGISTER(u32 flags, "r3");

    keptTrack->modAmount = change;
    keptTrack->lfoPhase  = change;
    change               = keptTrack->modTarget;
    if (change == 0)
        change = MPT_FLG_PITCHG;
    else
        change = MPT_FLG_VOLCHG;
    flags             = keptTrack->flags;
    flags            |= change;
    keptTrack->flags  = flags;
    ASM_READ_PAIR(keptPlayer, keptTrack);
}
