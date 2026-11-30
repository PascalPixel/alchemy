// The older copies of the LFOS and MOD commands' helpers that the cartridge keeps with the leftover
// driver functions of leftover_driver.s, which alone call them: their bytes are those of
// clear_modM and ld_r3_tp_adr_i_unchecked (games/common/sdk/sound/modulation_helpers.c).

#include "system/asm.h"
#include "sdk/sound_driver.h"

// Unused: clear_modM's copy. Stops the track's modulation: clears its output and phase and has its
// volume (or, for a pitch target, its pitch) worked out again.
void MusicTrackClearModulationStateLeftover(struct MusicPlayerInfo  *player,
                                            struct MusicPlayerTrack *track)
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
