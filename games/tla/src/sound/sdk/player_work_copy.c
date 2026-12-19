// Copies of six functions of the SDK's sound library
// (games/common/sdk/sound/sound.c) that the ROM keeps beside the driver, 0x1a70
// bytes before their twins. Nothing in the build calls them.

#include "sdk/sound_driver.h"
#include "system/definitions.h"
#include "work_copy_internal.h"

// Unused: the work copy of MPlayContinue (games/common/sdk/sound/sound.c).
void MPlayContinueWorkCopy(struct MusicPlayerInfo *player)
{
    if (player->ident == ID_NUMBER)
    {
        player->ident++;
        player->status &= ~MUSICPLAYER_STATUS_PAUSE;
        player->ident   = ID_NUMBER;
    }
}

// Unused: the work copy of MPlayFadeOut (games/common/sdk/sound/sound.c).
void MPlayFadeOutWorkCopy(struct MusicPlayerInfo *player, Uint16 speed)
{
    if (player->ident == ID_NUMBER)
    {
        player->ident++;
        player->fadeCounter = speed;
        player->fadePeriod  = speed;
        player->fadeVolume  = SOUND_FADE_FULL_VOLUME;
        player->ident       = ID_NUMBER;
    }
}

// What the start-up copies below reach in place of their twins' addresses and
// callees, as these symbols' addresses (ld_script.ld): 0 for each address,
// which no link filled in, and for each call the place its kept offset lands,
// 0x1a70 bytes before the twin's callee.
void                            slSoundMainRAMRomWorkCopy(void);
extern u8                       RamSoundMixerWorkCopy[];
extern struct SoundInfo         SoundInfoWorkCopy;
extern struct CgbChannel        CgbChansWorkCopy[4];
// The sound mode and the music player count, as NumMusicPlayers is, as these
// symbols' addresses.
extern char                     SoundModeWorkCopy[];
extern char                     NumMusicPlayersWorkCopy[];
extern const struct MusicPlayer MPlayTableWorkCopy[];
extern u8                       MPlayMemAccAreaWorkCopy[];
// Each song-starting copy's own two tables, which a compiler would load once if
// they were one.
extern const struct MusicPlayer SongNumStartMPlayTableWorkCopy[];
extern const struct Song        SongNumStartSongTableWorkCopy[];
extern const struct MusicPlayer SongNumStartOrChangeMPlayTableWorkCopy[];
extern const struct Song        SongNumStartOrChangeSongTableWorkCopy[];
void BiosCpuSetWorkCopy(const void *src, void *dst, u32 control);
void SoundInitWorkCopy(struct SoundInfo *work);
void MPlayExtenderWorkCopy(struct CgbChannel *notes);
void m4aSoundModeWorkCopy(u32 mode);
void MPlayOpenWorkCopy(struct MusicPlayerInfo  *player,
                       struct MusicPlayerTrack *tracks,
                       u8                       cnt);
void SoundMainWorkCopy(void);
void MPlayStartWorkCopy(struct MusicPlayerInfo  *player,
                        const struct SongHeader *header);

// The bytes of mixer code m4aSoundInitWorkCopy copies, as m4aSoundInit does.
#define SOUND_MIXER_CODE_SIZE 1024

// Unused: the work copy of m4aSoundInit (games/common/sdk/sound/sound.c).
void m4aSoundInitWorkCopy(void)
{
    s32 playerIndex;

    BiosCpuSetWorkCopy((void *)((u32)slSoundMainRAMRomWorkCopy & ~1),
                       RamSoundMixerWorkCopy,
                       CPU_SET_32BIT | (SOUND_MIXER_CODE_SIZE / 4));
    SoundInitWorkCopy(&SoundInfoWorkCopy);
    MPlayExtenderWorkCopy(CgbChansWorkCopy);
    m4aSoundModeWorkCopy((u32)SoundModeWorkCopy);
    for (playerIndex = 0; playerIndex < (u16)(u32)NumMusicPlayersWorkCopy;
         playerIndex++)
    {
        struct MusicPlayerInfo *player = MPlayTableWorkCopy[playerIndex].info;

        MPlayOpenWorkCopy(player,
                          MPlayTableWorkCopy[playerIndex].track,
                          MPlayTableWorkCopy[playerIndex].numTracks);
        player->checkPriority = MPlayTableWorkCopy[playerIndex].checkPriority;
        player->workBytes     = MPlayMemAccAreaWorkCopy;
    }
}

// Unused: the work copy of m4aSoundMain.
void m4aSoundMainWorkCopy(void)
{
    SoundMainWorkCopy();
}

// Unused: the work copy of m4aSongNumStart.
void m4aSongNumStartWorkCopy(u16 songId)
{
    const struct MusicPlayer *mplayTable = SongNumStartMPlayTableWorkCopy;
    const struct Song        *songTable  = SongNumStartSongTableWorkCopy;
    const struct Song        *song       = &songTable[songId];

    MPlayStartWorkCopy(mplayTable[song->ms].info, song->header);
}

// Unused: the work copy of m4aSongNumStartOrChange.
void m4aSongNumStartOrChangeWorkCopy(u16 songId)
{
    const struct MusicPlayer *mplayTable =
        SongNumStartOrChangeMPlayTableWorkCopy;
    const struct Song      *songTable = SongNumStartOrChangeSongTableWorkCopy;
    const struct Song      *song      = &songTable[songId];
    struct MusicPlayerInfo *player    = mplayTable[song->ms].info;

    if (player->header != song->header)
        MPlayStartWorkCopy(player, song->header);
    else if ((player->status & MUSICPLAYER_STATUS_TRACK) == 0
             || (player->status & MUSICPLAYER_STATUS_PAUSE))
        MPlayStartWorkCopy(player, song->header);
}
