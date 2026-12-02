#ifndef ALCHEMY_SOUND_STUBS_H
#define ALCHEMY_SOUND_STUBS_H

// The sound module's stub calls: playing sounds and music, and the driver's
// update each frame.

#include "types.h"

void   m4aSoundMainStub(void);
void   slSoundInitStub(void);
void   slSoundPlayStub(Sint32 id);
void   slSoundUpdateBGMRampsStub(void);
void   slSoundSetBGMTempoStub(Uint16 tempoScale);
Sint32 slSoundGetBGMRestoreDelayStub(void);
Sint32 slSoundGetCurrentBGMStub(void);
void   slSoundWaitForBGMRestoreStub(void);

#endif
