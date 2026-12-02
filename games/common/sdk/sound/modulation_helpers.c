// The helpers of the sound driver's LFOS and MOD song commands (ply_lfos and
// ply_mod, clear_buffer.s), which ply_note shares: stopping a track's
// modulation and reading a command byte.

#include "system/asm.h"
#include "sdk/sound_driver.h"

// Stops the track's modulation: clears its output and phase and has its volume
// (or, for a pitch target, its pitch) worked out again.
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

// Reads the track's next command byte and moves its cursor past it, without the
// address check ld_r3_tp_adr_i makes. It gives the byte back in r3, outside C's
// calling convention, and keeps r0 to r2 (r2 the byte's address) for its
// caller.
void ld_r3_tp_adr_i_unchecked(struct MusicPlayerInfo  *player,
                              struct MusicPlayerTrack *track)
{
    ASM_REGISTER(struct MusicPlayerInfo * keptPlayer, "r0") = player;
    ASM_REGISTER(struct MusicPlayerTrack * keptTrack, "r1") = track;
    ASM_REGISTER(const u8 *cursor, "r2")                    = keptTrack->cursor;
    ASM_REGISTER(u32 byte, "r3");

    keptTrack->cursor = cursor + 1;
    byte              = *cursor;
    ASM_READ_TRIPLE(keptPlayer, keptTrack, byte);
}
