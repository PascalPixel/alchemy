#ifndef ALCHEMY_SOUND_H
#define ALCHEMY_SOUND_H

// The game's sound: slSoundPlay and the music's volume and tempo ramps
// (sound.c), the sound test and the heard-sound flags (sound_test.c), over the
// development kit's sound driver (sdk/sound_driver.h).

#include "types.h"
#include "edition.h"
#include "sdk/sound_driver.h"
#include "sound/stubs.h"
#include "system.h"

// The sound module's functions, in the order of its stub table.

// Runs the sound driver for one VBlank through SoundMain.
void   m4aSoundMain(void);
// Starts the sound driver at power-on: no music, the volume and tempo ramps at
// rest, no player's last sound, and the fixed 31536 Hz output rate. As The
// Broken Seal's, but here no music is MUS_SILENCE, sound 0.
void   slSoundInit(void);
// Plays a sound number, the game's one way of playing a sound: a fade control,
// a sound effect, a jingle or music, as The Broken Seal's with this game's
// ranges (enum SoundControl). Every sound is first marked as heard
// (slSoundFlagSet), and none plays while the tick wait runs the driver's
// update.
void   slSoundPlay(Sint32 id);
// Runs the sound driver's VBlank work: the DMA restart count The Broken Seal's
// slSoundUpdateBGMRamps ran at its end. Reached through the stub call slot that
// function had.
void   slSoundVSync(void);
// Sets the music's tempo at once; BGM_UNITY_SCALE is the song's own.
void   slSoundSetBGMTempo(Uint16 tempoScale);
// Applies a pitch offset, in 1/256 semitone, to the music's tracks 0 to 7.
void   slSoundSetBGMPitch(Uint16 pitch);
// Sets the target and per-VBlank step of the combined BGM tempo/pitch ramp
// (BGM_UNITY_SCALE the music's own).
void   slSoundSetBGMTempoPitchTarget(Uint16 targetScale, Uint16 step);
// Sets the music's volume (BGM_UNITY_SCALE full) at once and cancels any volume
// ramp under way.
void   slSoundSetBGMVolume(Sint16 volume);
// Sets the BGM volume target (BGM_UNITY_SCALE full) and its per-VBlank step.
void   slSoundSetBGMVolumeTarget(Uint16 targetVolume, Uint16 step);
// Returns nonzero while a jingle holds the music: from its start until its
// player falls silent and the music begins to fade back in.
Uint8  slSoundGetBGMRestoreDelay(void);
// Unused: the sound test, which never returns. Up and Down choose a selector
// (music, jingles, sound effects), Left and Right step its sound by 1 and L and
// R by 10, A plays it, B silences the music and Start fades it, and Select
// fades the action sounds and steps the reverb code, from SOUND_REVERB_LONG,
// which this game's slSoundLoadReverbCode ignores.
void   slSoundTestRun(void);
// Stops every sound player while preserving its state for a later resume.
void   slSoundStopAllMusicPlayers(void);
// Resumes every player, each from where m4aMPlayAllStop stopped it.
void   slSoundResumeAllMusicPlayers(void);
// Unused: replaces SoundCommandMask, or flips the bits named with
// AUDIO_COMMAND_TOGGLE. Nothing calls it and nothing reads the mask.
void   slSoundUpdateCommandMask(Uint32 command);
// Returns the music slSoundPlay last started: MUS_SILENCE before any and after
// a fade.
Uint16 slSoundGetCurrentBGM(void);
// Waits until a jingle has ended and the music has begun to come back, giving
// up after BGM_WAIT_TIMEOUT_TICKS.
void   slSoundWaitForBGMRestore(void);
// Stops the sound DMA and its timer; the soft reset calls it first.
void   slSoundSuspendDirectSound(void);
// Restores BGM after a jingle and steps its volume and combined tempo/pitch
// ramps once per frame, clamping each ramp when it crosses its target, as The
// Broken Seal's without the DMA restart count (slSoundVSync here).
void   slSoundUpdateBGMRamps(void);
// Returns whether `sound` has been heard: its bit in SoundFlags, one for each
// of the SOUND_FLAG_COUNT sound ids.
Bool   slSoundFlagTest(Sint32 sound);
// Marks `sound` as heard.
void   slSoundFlagSet(Sint32 sound);
// Marks `sound` as not yet heard.
void   slSoundFlagClear(Sint32 sound);
// Unused: does nothing; the stub table exports it.
void   slSoundNoOperation(void);

// Returns the reverb code slSoundPlay gives music `sound`: SOUND_REVERB_LONG
// for every one.
Sint32 slSoundGetReverbCode(Sint32 sound);

// The three sounds the sound test's selectors start on.
typedef struct SOUND_TEST_SOUNDS
{
    Sint32 sound[3];
} SOUND_TEST_SOUNDS;

enum
{
    BGM_UNITY_SCALE          = 256,  // Full volume, and the song's own tempo
                                     // and pitch: 1.0 in the ramps' 8.8 fixed
                                     // point.
    BGM_DEFAULT_RAMP_STEP    = 4,    // A ramp's step a frame: a full fade in or
                                     // out takes 64 frames.
    TRACKS_ALL               = 0xff, // The track mask of every music command
                                     // here: tracks 0 to 7.
    MUSIC_PLAYER_COUNT       = 8,    // MusicPlayerLastSound's entries, one a
                                     // player.
    BGM_RESTORE_DELAY_FRAMES = 10,   // Frames after a jingle starts before the
                                     // music waits for it to end.
    // slSoundWaitForBGMRestore gives up after this many ticks, about five
    // seconds.
    BGM_WAIT_TIMEOUT_TICKS   = 300
};

// Sets direct sound to its fixed output rate, keeping `mode`'s rate nibble,
// clears the PCM buffers and restarts the sound DMAs and timer 0 on them
// (sound_test.c).
void slSoundSetFixedSampleFrequency(Uint32 mode);

// The byte `member` of the sound driver's state `info` (struct SoundInfo), read
// through SoundInfoPointer's bytes without the struct's volatile.
#define SOUND_INFO_BYTE(info, member)                                          \
    ((info)[offsetof(struct SoundInfo, member)])
// SoundMain as the tick wait runs it: steps the music players and the CGB
// channels and starts the IWRAM mixer on this VBlank's PCM, returning 0; it
// returns 1 with nothing done when the stack is too deep or the driver busy.
Sint32 SoundDriverEnterVBlankUpdate(void);
// The VBlank handler's sound step, as m4aSoundVSync: counts down the PCM
// buffer's frames and, as it wraps, restarts the two sound DMAs, which then
// read from the buffer's start again.
void   SoundDriverVSyncRefresh(void);
void   slSoundTestUnusedDummyFunction(void);

#endif
