#ifndef ALCHEMY_SOUND_WORK_COPY_INTERNAL_H
#define ALCHEMY_SOUND_WORK_COPY_INTERNAL_H

// Prototypes for the older work copy of the SDK sound driver kept alongside
// the driver in ROM.

#include "types.h"

struct MusicPlayerInfo;
struct WaveData;

void DummyFuncWorkCopy(void);
s32  MidiKeyToFreqWorkCopy(struct WaveData *wave, u8 key, u8 pitch);
void MPlayContinueWorkCopy(struct MusicPlayerInfo *player);
void MPlayFadeOutWorkCopy(struct MusicPlayerInfo *player, Uint16 speed);
void m4aSoundInitWorkCopy(void);
void m4aSoundMainWorkCopy(void);
void m4aSongNumStartWorkCopy(u16 songId);
void m4aSongNumStartOrChangeWorkCopy(u16 songId);

#endif
