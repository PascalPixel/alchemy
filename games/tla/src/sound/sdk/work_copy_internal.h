#ifndef ALCHEMY_SOUND_WORK_COPY_INTERNAL_H
#define ALCHEMY_SOUND_WORK_COPY_INTERNAL_H

// Prototypes for the older work copy of the SDK sound driver kept alongside
// the driver in ROM.

#include "types.h"
#include "sdk/sound_driver.h"

// What the work copies reach in place of their twins' tables, addresses and
// callees, as these symbols' addresses (ld_script.ld): 0 for each table or
// address, which no link filled in, and for each call the place its kept offset
// lands, 0x1a70 bytes before the twin's callee.
extern const u8                 ScaleTableWorkCopy[];
extern const u32                FreqTableWorkCopy[];
extern u8                       RamSoundMixerWorkCopy[];
extern struct SoundInfo         SoundInfoWorkCopy;
extern struct CgbChannel        CgbChansWorkCopy[4];
extern char                     SoundModeWorkCopy[];
extern char                     NumMusicPlayersWorkCopy[];
extern const struct MusicPlayer MPlayTableWorkCopy[];
extern u8                       MPlayMemAccAreaWorkCopy[];
extern const struct MusicPlayer SongNumStartMPlayTableWorkCopy[];
extern const struct Song        SongNumStartSongTableWorkCopy[];
extern const struct MusicPlayer SongNumStartOrChangeMPlayTableWorkCopy[];
extern const struct Song        SongNumStartOrChangeSongTableWorkCopy[];

u32                             umul3232H32WorkCopyTarget(u32 a, u32 b);
void                            slSoundMainRAMRomWorkCopy(void);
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

void DummyFuncWorkCopy(void);
s32  MidiKeyToFreqWorkCopy(struct WaveData *wave, u8 key, u8 pitch);
void MPlayContinueWorkCopy(struct MusicPlayerInfo *player);
void MPlayFadeOutWorkCopy(struct MusicPlayerInfo *player, Uint16 speed);
void m4aSoundInitWorkCopy(void);
void m4aSoundMainWorkCopy(void);
void m4aSongNumStartWorkCopy(u16 songId);
void m4aSongNumStartOrChangeWorkCopy(u16 songId);

#endif
