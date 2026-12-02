#ifndef ALCHEMY_SOUND_H
#define ALCHEMY_SOUND_H

// The game's sound over the development kit's sound driver
// (sdk/sound_driver.h): its state and the sound module's functions.

#include "types.h"
#include "edition.h"
#include "sdk/sound_driver.h"
#include "sound/stubs.h"

// Nonzero once SOUND_FADE_OUT_BGM has started the music's fade; further fade
// requests are ignored until the next music clears it.
extern Uint8  BgmFadeRequested;
// Set by the resident mixer whenever it clips a sample: when a sum overflows,
// its normalize step (resident_mixer.s) saturates the samples and stores the
// clip mask (0x80008000) here. Only the unused sound test reads it.
extern Sint32 SoundMixerClipped;
// An EWRAM byte slSoundInit clears and nothing else names.
extern Uint8  SoundUnreadByte;

// The sound module's functions in the order of its stub table
// (src/sound/stubs.s).
void          m4aSoundMain(void);
void          slSoundInit(void);
void          slSoundPlay(Sint32 id);
void          slSoundUpdateBGMRamps(void);
void          slSoundSetBGMTempo(Uint16 tempoScale);
void          slSoundSetBGMPitch(Uint16 pitch);
void          slSoundSetBGMTempoPitchTarget(Uint16 targetScale, Uint16 step);
void          slSoundSetBGMVolume(Sint16 volume);
void          slSoundSetBGMVolumeTarget(Uint16 targetVolume, Uint16 step);
Sint32        slSoundGetBGMRestoreDelay(void);
void          slSoundTestRun(void);
void          slSoundStopAllMusicPlayers(void);
void          slSoundResumeAllMusicPlayers(void);
void          slSoundUpdateCommandMask(Uint32 command);
Sint32        slSoundGetCurrentBGM(void);
void          slSoundWaitForBGMRestore(void);

Sint32        slSoundGetReverbCode(Sint32 command);

#endif
