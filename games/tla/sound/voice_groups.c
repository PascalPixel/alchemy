// The voice groups (the sound library's ToneData): one row a voice, its kind, key, length and pan,
// then its sample, wave pattern, duty or sub-group, and its attack, decay, sustain and release.

#include "sdk/sound_driver_types.h"

#define VOICE_DIRECT(key, length, pan, target, attack, decay, sustain, release)                    \
    {0, key, length, pan, target, attack, decay, sustain, release}
#define VOICE_DIRECT_FIXED(key, length, pan, target, attack, decay, sustain, release)              \
    {TONEDATA_TYPE_FIX, key, length, pan, target, attack, decay, sustain, release}
#define VOICE_SQUARE1(key, length, pan, duty, attack, decay, sustain, release)                     \
    {CGB_CHANNEL_SWEEP_SQUARE,                                                                     \
     key,                                                                                          \
     length,                                                                                       \
     pan,                                                                                          \
     (const void *)(u32)(duty),                                                                    \
     attack,                                                                                       \
     decay,                                                                                        \
     sustain,                                                                                      \
     release}
#define VOICE_SQUARE1_ALT(key, length, pan, duty, attack, decay, sustain, release)                 \
    {CGB_CHANNEL_SWEEP_SQUARE | TONEDATA_TYPE_FIX,                                                 \
     key,                                                                                          \
     length,                                                                                       \
     pan,                                                                                          \
     (const void *)(u32)(duty),                                                                    \
     attack,                                                                                       \
     decay,                                                                                        \
     sustain,                                                                                      \
     release}
#define VOICE_SQUARE2_ALT(key, length, pan, duty, attack, decay, sustain, release)                 \
    {CGB_CHANNEL_SQUARE | TONEDATA_TYPE_FIX,                                                       \
     key,                                                                                          \
     length,                                                                                       \
     pan,                                                                                          \
     (const void *)(u32)(duty),                                                                    \
     attack,                                                                                       \
     decay,                                                                                        \
     sustain,                                                                                      \
     release}
#define VOICE_WAVE_ALT(key, length, pan, target, attack, decay, sustain, release)                  \
    {CGB_CHANNEL_WAVE | TONEDATA_TYPE_FIX,                                                         \
     key,                                                                                          \
     length,                                                                                       \
     pan,                                                                                          \
     target,                                                                                       \
     attack,                                                                                       \
     decay,                                                                                        \
     sustain,                                                                                      \
     release}
#define VOICE_NOISE_ALT(key, length, pan, width, attack, decay, sustain, release)                  \
    {CGB_CHANNEL_NOISE | TONEDATA_TYPE_FIX,                                                        \
     key,                                                                                          \
     length,                                                                                       \
     pan,                                                                                          \
     (const void *)(u32)(width),                                                                   \
     attack,                                                                                       \
     decay,                                                                                        \
     sustain,                                                                                      \
     release}
#define VOICE_DRUMS(target) {0x80, 0, 0, 0, target, 0, 0, 0, 0}
extern const u8              SoundCgbWavePickBass[16];
extern const u8              SoundCgbWaveSquare[16];
extern const u8              SoundSynthPulse0[];
extern const u8              SoundSynthPulse1[];
extern const u8              SoundSynthPulse2[];
extern const u8              SoundSynthSaw[];
extern const u8              SoundSynthTriangle[];
extern const u8              SoundWaveAcousticBassDrum[];
extern const u8              SoundWaveAcousticSnare[];
extern const u8              SoundWaveAgogo[];
extern const u8              SoundWaveBagpipe[];
extern const u8              SoundWaveBanjo[];
extern const u8              SoundWaveBassDrum[];
extern const u8              SoundWaveBell[];
extern const u8              SoundWaveBirdCall[];
extern const u8              SoundWaveBloop[];
extern const u8              SoundWaveBoom[];
extern const u8              SoundWaveBrass[];
extern const u8              SoundWaveCelesta[];
extern const u8              SoundWaveChime[];
extern const u8              SoundWaveChoir[];
extern const u8              SoundWaveClosedHiHat[];
extern const u8              SoundWaveColossoLettering[];
extern const u8              SoundWaveCrackle[];
extern const u8              SoundWaveCrash[];
extern const u8              SoundWaveCrashCymbal[];
extern const u8              SoundWaveCurrent[];
extern const u8              SoundWaveCurse[];
extern const u8              SoundWaveDoubleThud[];
extern const u8              SoundWaveDrip[];
extern const u8              SoundWaveElectricSnare[];
extern const u8              SoundWaveEyesGlow[];
extern const u8              SoundWaveFiddle[];
extern const u8              SoundWaveFingerBass[];
extern const u8              SoundWaveFlute[];
extern const u8              SoundWaveHandClap[];
extern const u8              SoundWaveHarp[];
extern const u8              SoundWaveHighDrone[];
extern const u8              SoundWaveHiss[];
extern const u8              SoundWaveHowl[];
extern const u8              SoundWaveIceCrack[];
extern const u8              SoundWaveJawsOpen[];
extern const u8              SoundWaveKalimba[];
extern const u8              SoundWaveKoto[];
extern const u8              SoundWaveNylonGuitar[];
extern const u8              SoundWaveOboe[];
extern const u8              SoundWaveOpenHiHat[];
extern const u8              SoundWavePanFlute[];
extern const u8              SoundWavePiccolo[];
extern const u8              SoundWavePizzicatoStrings[];
extern const u8              SoundWavePound[];
extern const u8              SoundWavePsynergySparkle[];
extern const u8              SoundWaveRideCymbal[];
extern const u8              SoundWaveRing[];
extern const u8              SoundWaveRoar[];
extern const u8              SoundWaveRumble[];
extern const u8              SoundWaveSeaOfTimeOpens[];
extern const u8              SoundWaveShamisen[];
extern const u8              SoundWaveShanai[];
extern const u8              SoundWaveSideStick[];
extern const u8              SoundWaveSparks[];
extern const u8              SoundWaveSpinAway[];
extern const u8              SoundWaveSpiral[];
extern const u8              SoundWaveStatueRise[];
extern const u8              SoundWaveStatueStirs[];
extern const u8              SoundWaveSteelDrums[];
extern const u8              SoundWaveStrings[];
extern const u8              SoundWaveSurf[];
extern const u8              SoundWaveSwitch[];
extern const u8              SoundWaveTaikoDrum[];
extern const u8              SoundWaveThunder[];
extern const u8              SoundWaveTimpani[];
extern const u8              SoundWaveTinkleBell[];
extern const u8              SoundWaveTom[];
extern const u8              SoundWaveTrumpet[];
extern const u8              SoundWaveWade[];
extern const u8              SoundWaveWail[];
extern const u8              SoundWaveWhoosh[];
extern const struct ToneData SoundDrumVoices[17];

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
    VOICE_DIRECT(60, 0, 0, SoundWaveBanjo, 255, 235, 103, 178),
    VOICE_DIRECT(60, 0, 0, SoundWaveShamisen, 255, 242, 103, 178),
    VOICE_DIRECT(60, 0, 0, SoundWaveKoto, 255, 0, 255, 165),
    VOICE_DIRECT(60, 0, 0, SoundWaveKalimba, 255, 0, 255, 165),
    VOICE_DIRECT(60, 0, 0, SoundWaveBagpipe, 255, 0, 255, 165),
    VOICE_DIRECT(60, 0, 0, SoundWaveFiddle, 255, 235, 103, 178),
    VOICE_DIRECT(60, 0, 0, SoundWaveShanai, 255, 0, 255, 165),
    VOICE_DIRECT(60, 0, 0, SoundWaveTinkleBell, 255, 0, 255, 165),
    VOICE_DIRECT(60, 0, 0, SoundWaveAgogo, 255, 0, 255, 165),
    VOICE_DIRECT(60, 0, 0, SoundWaveSteelDrums, 255, 235, 103, 178),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(80, 0, 0, SoundWaveTaikoDrum, 255, 0, 255, 0),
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
    VOICE_DRUMS(SoundDrumVoices - 35),
};

// The drum kit, one voice a key from key 35, in General MIDI's percussion order: bass drums, side
// stick, snares and clap, then the toms (one sample pitched and panned apart) among the hi-hats,
// the crash and the ride.
const struct ToneData SoundDrumVoices[17] = {
    VOICE_DIRECT(60, 0, 192, SoundWaveAcousticBassDrum, 255, 0, 255, 165),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveBassDrum, 255, 0, 255, 216),
    VOICE_DIRECT(60, 0, 197, SoundWaveSideStick, 255, 0, 255, 165),
    VOICE_DIRECT_FIXED(60, 0, 197, SoundWaveAcousticSnare, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveHandClap, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 197, SoundWaveElectricSnare, 255, 0, 255, 216),
    VOICE_DIRECT(50, 0, 152, SoundWaveTom, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 202, SoundWaveClosedHiHat, 128, 0, 255, 216),
    VOICE_DIRECT(55, 0, 172, SoundWaveTom, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveTom, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveTom, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 202, SoundWaveOpenHiHat, 255, 0, 255, 165),
    VOICE_DIRECT_FIXED(60, 0, 192, SoundWaveTom, 255, 0, 255, 216),
    VOICE_DIRECT(65, 0, 212, SoundWaveTom, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 202, SoundWaveCrashCymbal, 255, 252, 0, 165),
    VOICE_DIRECT(70, 0, 232, SoundWaveTom, 255, 0, 255, 216),
    VOICE_DIRECT_FIXED(60, 0, 172, SoundWaveRideCymbal, 255, 249, 0, 165),
};

// The sound effects' voices.
const struct ToneData SoundSeVoices[124] = {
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
    VOICE_DIRECT(60, 0, 0, SoundWaveSparks, 255, 0, 255, 204),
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
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveEyesGlow, 255, 0, 255, 226),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveRing, 255, 0, 255, 226),
    VOICE_DIRECT(60, 0, 0, SoundWaveSpiral, 255, 0, 255, 226),
    VOICE_DIRECT(60, 0, 0, SoundWaveBloop, 255, 0, 255, 226),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveDoubleThud, 255, 0, 255, 226),
    VOICE_DIRECT(60, 0, 0, SoundWavePound, 255, 0, 255, 226),
    VOICE_DIRECT(60, 0, 0, SoundWaveSeaOfTimeOpens, 255, 0, 255, 226),
    VOICE_DIRECT(60, 0, 0, SoundWaveHiss, 255, 0, 255, 226),
    VOICE_DIRECT(60, 0, 0, SoundWaveHighDrone, 255, 0, 255, 226),
    VOICE_DIRECT(60, 0, 0, SoundWaveHowl, 255, 0, 255, 226),
    VOICE_DIRECT(60, 0, 0, SoundWaveJawsOpen, 255, 0, 255, 226),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveHiss, 255, 0, 255, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveHiss, 255, 0, 255, 204),
    VOICE_DIRECT(60, 0, 0, SoundWaveHiss, 255, 0, 255, 226),
    VOICE_DIRECT(60, 0, 0, SoundWaveSurf, 255, 0, 255, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveSurf, 255, 0, 255, 204),
    VOICE_DIRECT(60, 0, 0, SoundWaveSurf, 255, 0, 255, 226),
    VOICE_DIRECT(60, 0, 0, SoundWaveIceCrack, 255, 0, 255, 226),
    VOICE_DIRECT(60, 0, 0, SoundWaveStatueStirs, 255, 0, 255, 226),
    VOICE_DIRECT(60, 0, 0, SoundWaveCurrent, 255, 0, 255, 226),
    VOICE_DIRECT(60, 0, 0, SoundWaveCrackle, 255, 0, 255, 226),
    VOICE_DIRECT(60, 0, 0, SoundWaveWail, 255, 0, 255, 226),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveWhoosh, 255, 0, 255, 226),
    VOICE_DIRECT(60, 0, 0, SoundWaveStatueRise, 255, 0, 255, 226),
    VOICE_DIRECT(60, 0, 0, SoundWaveSpinAway, 255, 0, 255, 226),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_SQUARE1(60, 0, 0, 2, 0, 0, 15, 0),
    VOICE_DIRECT(60, 0, 0, SoundWaveBirdCall, 255, 0, 255, 226),
    VOICE_DIRECT(60, 0, 0, SoundWaveWade, 128, 0, 255, 226),
};

// What look like two keysplit tables, unused: keys 0-35 take 0 and 36-71 take 1, twice over. No
// voice refers to them; The Broken Seal has the same tables in the same place.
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
