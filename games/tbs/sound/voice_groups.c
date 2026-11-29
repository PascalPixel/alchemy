// The voice groups (the sound library's ToneData): one row a voice, its kind, key, length and pan,
// then its sample, wave pattern, duty or sub-group, and its attack, decay, sustain and release.

#include "sdk/sound_driver_types.h"

#define VOICE_DIRECT(key, length, pan, sample, attack, decay, sustain, release)                    \
    {0, (key), (length), (pan), (sample), (attack), (decay), (sustain), (release)}
#define VOICE_DIRECT_FIXED(key, length, pan, sample, attack, decay, sustain, release)              \
    {TONEDATA_TYPE_FIX, (key), (length), (pan), (sample), (attack), (decay), (sustain), (release)}
#define VOICE_SQUARE1(key, length, pan, duty, attack, decay, sustain, release)                     \
    {CGB_CHANNEL_SWEEP_SQUARE,                                                                     \
     (key),                                                                                        \
     (length),                                                                                     \
     (pan),                                                                                        \
     (const void *)(u32)(duty),                                                                    \
     (attack),                                                                                     \
     (decay),                                                                                      \
     (sustain),                                                                                    \
     (release)}
#define VOICE_SQUARE1_ALT(key, length, pan, duty, attack, decay, sustain, release)                 \
    {CGB_CHANNEL_SWEEP_SQUARE | TONEDATA_TYPE_FIX,                                                 \
     (key),                                                                                        \
     (length),                                                                                     \
     (pan),                                                                                        \
     (const void *)(u32)(duty),                                                                    \
     (attack),                                                                                     \
     (decay),                                                                                      \
     (sustain),                                                                                    \
     (release)}
#define VOICE_SQUARE2_ALT(key, length, pan, duty, attack, decay, sustain, release)                 \
    {CGB_CHANNEL_SQUARE | TONEDATA_TYPE_FIX,                                                       \
     (key),                                                                                        \
     (length),                                                                                     \
     (pan),                                                                                        \
     (const void *)(u32)(duty),                                                                    \
     (attack),                                                                                     \
     (decay),                                                                                      \
     (sustain),                                                                                    \
     (release)}
#define VOICE_WAVE_ALT(key, length, pan, wave, attack, decay, sustain, release)                    \
    {CGB_CHANNEL_WAVE | TONEDATA_TYPE_FIX,                                                         \
     (key),                                                                                        \
     (length),                                                                                     \
     (pan),                                                                                        \
     (wave),                                                                                       \
     (attack),                                                                                     \
     (decay),                                                                                      \
     (sustain),                                                                                    \
     (release)}
#define VOICE_NOISE_ALT(key, length, pan, width, attack, decay, sustain, release)                  \
    {CGB_CHANNEL_NOISE | TONEDATA_TYPE_FIX,                                                        \
     (key),                                                                                        \
     (length),                                                                                     \
     (pan),                                                                                        \
     (const void *)(u32)(width),                                                                   \
     (attack),                                                                                     \
     (decay),                                                                                      \
     (sustain),                                                                                    \
     (release)}
#define VOICE_DRUMS(table) {0x80, 0, 0, 0, (table), 0, 0, 0, 0}
extern const struct WaveData SoundWaveCelesta[];
extern const struct WaveData SoundWaveNylonGuitar[];
extern const struct WaveData SoundWaveFingerBass[];
extern const struct WaveData SoundWavePizzicatoStrings[];
extern const struct WaveData SoundWaveHarp[];
extern const struct WaveData SoundWaveTimpani[];
extern const struct WaveData SoundWaveStrings[];
extern const struct WaveData SoundWaveChoir[];
extern const struct WaveData SoundWaveTrumpet[];
extern const struct WaveData SoundWaveBrass[];
extern const struct WaveData SoundWaveOboe[];
extern const struct WaveData SoundWavePiccolo[];
extern const struct WaveData SoundWaveFlute[];
extern const struct WaveData SoundWavePanFlute[];
extern const struct WaveData SoundWaveBassDrum[];
extern const struct WaveData SoundWaveSnare[];
extern const struct WaveData SoundWaveTom[];
extern const struct WaveData SoundWaveClosedHiHat[];
extern const struct WaveData SoundWaveCrashCymbal[];
extern const struct WaveData SoundWaveRideCymbal[];
extern const struct WaveData SoundWaveSwitch[];
extern const struct WaveData SoundWaveRumble[];
extern const struct WaveData SoundWaveCrash[];
extern const struct WaveData SoundWavePsynergySparkle[];
extern const struct WaveData SoundWaveRoar[];
extern const struct WaveData SoundWaveThunder[];
extern const struct WaveData SoundWaveCurse[];
extern const struct WaveData SoundWaveBoom[];
extern const struct WaveData SoundWaveBell[];
extern const struct WaveData SoundWaveDrip[];
extern const struct WaveData SoundWaveChime[];
extern const struct WaveData SoundWaveColossoLettering[];
extern const u8              SoundSynthPulse0[];
extern const u8              SoundSynthPulse1[];
extern const u8              SoundSynthPulse2[];
extern const u8              SoundSynthSaw[];
extern const u8              SoundSynthTriangle[];
extern const u8              SoundCgbWavePickBass[16];
extern const u8              SoundCgbWaveSquare[16];
extern const struct ToneData SoundDrumVoices[16];

// The music's voices, in General MIDI's program order.
const struct ToneData        SoundBgmVoices[128] = {
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveCelesta, 255, 0, 255, 165),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveNylonGuitar, 255, 0, 255, 165),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveFingerBass, 255, 0, 255, 165),
    VOICE_WAVE_ALT(60, 0, 0, SoundCgbWavePickBass, 0, 2, 3, 3),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWavePizzicatoStrings, 255, 0, 255, 165),
    VOICE_DIRECT(60, 0, 0, SoundWaveHarp, 255, 0, 255, 165),
    VOICE_DIRECT(60, 0, 0, SoundWaveTimpani, 255, 0, 255, 165),
    VOICE_DIRECT(60, 0, 0, SoundWaveStrings, 255, 0, 255, 216),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveChoir, 255, 0, 255, 165),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveTrumpet, 255, 0, 255, 165),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveBrass, 255, 0, 255, 165),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveOboe, 255, 0, 255, 165),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWavePiccolo, 255, 0, 255, 165),
    VOICE_DIRECT(60, 0, 0, SoundWaveFlute, 255, 0, 255, 165),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWavePanFlute, 255, 0, 255, 165),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse0, 85, 165, 193, 178),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse1, 85, 165, 193, 178),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse2, 85, 165, 193, 178),
    VOICE_DIRECT(60, 0, 0, SoundSynthSaw, 85, 165, 167, 178),
    VOICE_DIRECT(60, 0, 0, SoundSynthTriangle, 85, 127, 218, 165),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse0, 22, 165, 193, 195),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse1, 22, 165, 193, 195),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse2, 22, 165, 193, 195),
    VOICE_DIRECT(60, 0, 0, SoundSynthSaw, 22, 165, 167, 195),
    VOICE_DIRECT(60, 0, 0, SoundSynthTriangle, 22, 127, 218, 195),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse0, 255, 235, 90, 178),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse1, 255, 235, 90, 178),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse2, 255, 235, 90, 178),
    VOICE_DIRECT(60, 0, 0, SoundSynthSaw, 255, 235, 103, 178),
    VOICE_DIRECT(60, 0, 0, SoundSynthTriangle, 255, 235, 103, 165),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse0, 255, 127, 90, 165),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse0, 255, 127, 90, 165),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse2, 255, 127, 90, 165),
    VOICE_DIRECT(60, 0, 0, SoundSynthSaw, 255, 127, 90, 165),
    VOICE_DIRECT(60, 0, 0, SoundSynthTriangle, 255, 127, 103, 165),
    VOICE_SQUARE1_ALT(60, 0, 0, 3, 0, 1, 7, 0),
    VOICE_SQUARE2_ALT(60, 0, 0, 3, 0, 1, 7, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DRUMS(SoundDrumVoices - 36),
};

// The drum kit, one voice a key from key 35, in General MIDI's percussion order: bass drums, side
// stick, snares and clap, then the toms (one sample pitched and panned apart) among the hi-hats,
// the crash and the ride.
const struct ToneData SoundDrumVoices[16] = {
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveBassDrum, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveBassDrum, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveSnare, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveSnare, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveSnare, 255, 0, 255, 216),
    VOICE_DIRECT(55, 0, 160, SoundWaveTom, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveClosedHiHat, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveTom, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveTom, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveTom, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveTom, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveTom, 255, 0, 255, 216),
    VOICE_DIRECT(65, 0, 224, SoundWaveTom, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveCrashCymbal, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveCrashCymbal, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveRideCymbal, 255, 0, 255, 216),
};

// The sound effects' voices.
const struct ToneData SoundSeVoices[81] = {
    VOICE_SQUARE1_ALT(60, 0, 0, 2, 0, 4, 0, 4),
    VOICE_SQUARE1_ALT(60, 0, 0, 2, 0, 4, 0, 2),
    VOICE_SQUARE1_ALT(60, 0, 0, 2, 0, 4, 0, 0),
    VOICE_SQUARE1_ALT(60, 0, 0, 2, 0, 7, 15, 7),
    VOICE_SQUARE2_ALT(60, 0, 0, 2, 0, 4, 0, 4),
    VOICE_SQUARE2_ALT(60, 0, 0, 2, 0, 4, 0, 2),
    VOICE_SQUARE2_ALT(60, 0, 0, 2, 0, 4, 0, 0),
    VOICE_SQUARE2_ALT(60, 0, 0, 2, 0, 7, 15, 7),
    VOICE_SQUARE1_ALT(60, 0, 0, 3, 0, 1, 9, 4),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1_ALT(60, 0, 0, 3, 0, 4, 0, 4),
    VOICE_SQUARE1_ALT(60, 0, 0, 3, 0, 4, 0, 2),
    VOICE_SQUARE1_ALT(60, 0, 0, 3, 0, 4, 0, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_NOISE_ALT(60, 0, 0, 0, 0, 4, 0, 4),
    VOICE_NOISE_ALT(60, 0, 0, 0, 0, 4, 0, 2),
    VOICE_NOISE_ALT(60, 0, 0, 0, 0, 4, 0, 0),
    VOICE_NOISE_ALT(60, 0, 0, 0, 0, 7, 15, 7),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_NOISE_ALT(60, 0, 0, 1, 0, 4, 0, 4),
    VOICE_NOISE_ALT(60, 0, 0, 1, 0, 4, 0, 2),
    VOICE_NOISE_ALT(60, 0, 0, 1, 0, 4, 0, 0),
    VOICE_NOISE_ALT(60, 0, 0, 1, 0, 7, 15, 7),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_NOISE_ALT(60, 0, 0, 1, 0, 4, 0, 4),
    VOICE_NOISE_ALT(60, 0, 0, 1, 0, 4, 0, 2),
    VOICE_NOISE_ALT(60, 0, 0, 1, 0, 4, 0, 0),
    VOICE_NOISE_ALT(60, 0, 0, 0, 2, 0, 15, 2),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1_ALT(60, 0, 0, 2, 1, 6, 0, 6),
    VOICE_WAVE_ALT(60, 0, 0, SoundCgbWaveSquare, 0, 4, 0, 2),
    VOICE_NOISE_ALT(60, 0, 0, 0, 2, 7, 10, 7),
    VOICE_NOISE_ALT(60, 0, 0, 0, 0, 7, 4, 3),
    VOICE_NOISE_ALT(60, 0, 0, 0, 5, 2, 6, 6),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveSwitch, 255, 0, 255, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveRumble, 255, 0, 255, 204),
    VOICE_DIRECT(60, 0, 0, SoundWaveCrash, 255, 0, 255, 216),
    VOICE_DIRECT(60, 0, 0, SoundWavePsynergySparkle, 255, 0, 255, 216),
    VOICE_DIRECT(60, 0, 0, SoundWaveRoar, 255, 0, 255, 216),
    VOICE_DIRECT(60, 0, 0, SoundWaveThunder, 255, 0, 255, 188),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveCurse, 255, 0, 255, 204),
    VOICE_DIRECT(60, 0, 0, SoundWaveBoom, 255, 0, 255, 204),
    VOICE_DIRECT(60, 0, 0, SoundWaveBell, 255, 188, 154, 226),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse2, 64, 232, 0, 232),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse2, 64, 232, 0, 195),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse2, 64, 232, 0, 0),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse2, 64, 0, 255, 0),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse1, 64, 0, 255, 0),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse1, 64, 232, 0, 232),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse1, 64, 232, 0, 195),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse0, 64, 232, 0, 0),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse1, 64, 0, 255, 0),
    VOICE_DIRECT(60, 0, 0, SoundSynthPulse0, 64, 0, 255, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveDrip, 255, 0, 255, 204),
    VOICE_DIRECT(60, 0, 0, SoundWaveChime, 255, 242, 28, 165),
    VOICE_DIRECT(60, 0, 0, SoundWaveColossoLettering, 255, 0, 255, 226),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1_ALT(60, 0, 0, 0, 0, 6, 0, 3),
};

// Apparent unused key-split tables: two 72-key rows, 0 for keys 0-35 and 1 for 36-71. No voice
// references these; this edition has no key-split (0x40) voices. TLA has the same tables in the
// corresponding position.
const u8 SoundUnusedKeySplitTables[2][72] = {
    {
     0, 0, 0, 0, 0,    0,       0,       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
     0,                                                                                        0, 0, 0, 0, 0, 0,                                                                                              0,                                                                                              0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
     1,                                                                                                                                                                                                                                                                                                                                                          1, 1, 1, 1, 1, 1,                                                                                                                                                                                                                                                                                                                                                                1,                                                                                                                                                                                                                                                                                                                                                                1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
     },
    {
     0, 0,          0,       0,       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
     0, 0, 0,                                                                                              0,                                                                                              0,                                                                                              0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
     1, 1, 1,                                                                                                                                                                                                                                                                                                                                                                1,                                                                                                                                                                                                                                                                                                                                                                1,                                                                                                                                                                                                                                                                                                                                                                1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
     },
};
