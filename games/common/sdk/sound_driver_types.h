#ifndef ALCHEMY_SOUND_DRIVER_TYPES_H
#define ALCHEMY_SOUND_DRIVER_TYPES_H

// The sound driver's types, registers and work: MusicPlayer2000, the SDK's
// sound library that pret calls m4a, under the names pret gives it
// (include/gba/m4a_internal.h).

#include "static_assert.h"
#include "types.h"

// SoundInfo.ident and MusicPlayerInfo.ident when free; its bytes spell `Smsh`
// in memory order.
#define ID_NUMBER                    0x68736D53

// The sound work, through the pointer the BIOS keeps at the end of IWRAM.
#define SOUND_INFO_PTR               (*(struct SoundInfo **)0x03007FF0)

// The PCM buffer's size in samples, one byte each; pret calls it
// PCM_DMA_BUF_SIZE.
#define SOUND_PCM_BUFFER_SIZE        1584
// CPU cycles from one VBlank to the next: 228 lines of 1232 cycles, which timer
// 0's reload divides by a frame's samples.
#define SOUND_CYCLES_PER_VBLANK      (228 * 1232)
// 1.0 in the 24-bit fixed point SampleFreqSet takes the rate's reciprocal in.
#define SOUND_RATE_STEP_ONE          (1 << 24)

// A sound mode word, as m4aSoundMode and a song header's mode byte take it,
// under pret's names (include/gba/m4a_internal.h); a zero field leaves its
// setting unchanged.

// The reverb level.
#define SOUND_MODE_REVERB_VAL        0x0000007F
// Sets the reverb level.
#define SOUND_MODE_REVERB_SET        0x00000080
// PCM notes in use.
#define SOUND_MODE_MAXCHN            0x00000F00
#define SOUND_MODE_MAXCHN_SHIFT      8
// PCM volume.
#define SOUND_MODE_MASVOL            0x0000F000
#define SOUND_MODE_MASVOL_SHIFT      12
// Rate 4, 13379 samples a second: the rate SoundInit starts the driver at
// (pret's SOUND_MODE_FREQ_13379).
#define SOUND_MODE_FREQ_INITIAL      0x00040000
// The rate.
#define SOUND_MODE_FREQ              0x000F0000
#define SOUND_MODE_FREQ_SHIFT        16
// The sound bias's resolution.
#define SOUND_MODE_DA_BIT            0x00B00000
// The resolution itself, SOUNDBIAS_H's bits 7..6 (SOUNDBIAS_H_RESOLUTION) at
// bit SOUND_MODE_DA_BIT_SHIFT; bit 23 lets a mode ask for resolution 0.
#define SOUND_MODE_DA_BIT_RESOLUTION 0x00300000
#define SOUND_MODE_DA_BIT_SHIFT      20

#define REG_NR10                     (*(volatile u8 *)0x04000060)
#define REG_NR11                     (*(volatile u8 *)0x04000062)
#define REG_NR12                     (*(volatile u8 *)0x04000063)
#define REG_NR13                     (*(volatile u8 *)0x04000064)
#define REG_NR14                     (*(volatile u8 *)0x04000065)
#define REG_NR21                     (*(volatile u8 *)0x04000068)
#define REG_NR22                     (*(volatile u8 *)0x04000069)
#define REG_NR23                     (*(volatile u8 *)0x0400006c)
#define REG_NR24                     (*(volatile u8 *)0x0400006d)
#define REG_NR30                     (*(volatile u8 *)0x04000070)
#define REG_NR31                     (*(volatile u8 *)0x04000072)
#define REG_NR32                     (*(volatile u8 *)0x04000073)
#define REG_NR33                     (*(volatile u8 *)0x04000074)
#define REG_NR34                     (*(volatile u8 *)0x04000075)
#define REG_NR41                     (*(volatile u8 *)0x04000078)
#define REG_NR42                     (*(volatile u8 *)0x04000079)
#define REG_NR43                     (*(volatile u8 *)0x0400007c)
#define REG_NR44                     (*(volatile u8 *)0x0400007d)
#define REG_NR51                     (*(volatile u8 *)0x04000081)

// The CGB channels' register bits, as GBATEK gives them.

// NRx2: the envelope counts the volume up.
#define NRX2_ENVELOPE_UP             0x08
// NRx2: the envelope's direction and its step time, below the start volume.
#define NRX2_ENVELOPE                0x0F
// NR10: the sweep lowers the frequency; with no shift or time, no sweep.
#define NR10_SWEEP_DOWN              0x08
// NR43: the noise counter is 7 bits wide, not 15.
#define NR43_WIDTH_7BIT              0x08
// NRx4: the length counter stops the sound.
#define NRX4_LENGTH_STOP             0x40
// NRx4: (re)starts the channel's sound.
#define NRX4_RESTART                 0x80
// NR30: plays wave RAM's second bank, so the CPU writes the first.
#define NR30_SECOND_BANK             0x40
// NR30: channel 3 plays.
#define NR30_PLAY                    0x80
// NR51: the four channels to the right speaker.
#define NR51_RIGHT_ALL               0x0F
// NR51: the four channels to the left speaker.
#define NR51_LEFT_ALL                0xF0
// NR51: CGB channel n, 1 to 4, to both speakers (bit n - 1 for the right, n + 3
// for the left).
#define NR51_CHANNEL_BOTH(n)         (0x11 << ((n) - 1))
// NR50: the master volume at its loudest, 7, on both speakers.
#define NR50_VOLUME_FULL             0x77

#define REG_NR50                     (*(volatile u8 *)0x04000080)
#define REG_SOUNDCNT_L               (*(volatile u16 *)0x04000080)
#define REG_SOUNDCNT_X               (*(volatile u16 *)0x04000084)
#define SOUNDCNT_X_ENABLE            0x80
#define SOUNDCNT_X_ALL_TONES_ON      0x0f
#define REG_SOUNDBIAS_H              (*(volatile u8 *)0x04000089)
// SOUNDBIAS_H's bits below the resolution: the bias level's top two and four
// unused, kept as the resolution changes.
#define SOUNDBIAS_H_LEVEL            0x3F
// SOUNDBIAS_H's bits 7..6, the amplitude resolution: 0 is 9 bits at 32768
// samples a second, each step one bit fewer at twice the rate.
#define SOUNDBIAS_H_RESOLUTION       0xC0
#define SOUNDBIAS_H_RESOLUTION_SHIFT 6
// 8 bits at 65536 a second.
#define SOUNDBIAS_H_RESOLUTION_8BIT  0x40
// 7 bits at 131072 a second.
#define SOUNDBIAS_H_RESOLUTION_7BIT  0x80
#define REG_WAVE_RAM                 ((volatile u32 *)0x04000090)

struct SoundChannel;
struct CgbChannel;
struct MusicPlayerInfo;
struct MusicPlayerTrack;

// A jump table entry: the driver calls it with the music player and the track.
typedef void (*MPlayFunc)(struct MusicPlayerInfo  *player,
                          struct MusicPlayerTrack *track);
// Converts between MPlayFunc and a table entry that takes other parameters,
// through the generic function type so neither cast warns.
#define MPLAY_FUNC_CAST(type, routine) ((type)(void (*)(void))(routine))

// Entries of MPlayJumpTable, in MPlayJumpTableTemplate's order. Byte 0xB1: ends
// the track, releasing and unlinking its notes.
#define MPLAY_JUMP_FINE                0
// Byte 0xB2: jumps to the address after it.
#define MPLAY_JUMP_GOTO                1
// Byte 0xB9, installed by MPlayExtender: an operation, a work byte and an
// operand; sets, adds to or compares a byte of the player's workBytes
// (MemAccOp), jumping like GOTO when a comparison holds.
#define MPLAY_JUMP_MEMACC              8
// Byte 0xC2: sets lfoSpeed from the next byte; 0 clears the modulation.
#define MPLAY_JUMP_LFOS                17
// Byte 0xC4: sets modDepth from the next byte; 0 clears the modulation.
#define MPLAY_JUMP_MOD                 19
// Byte 0xCD, installed by MPlayExtender: runs the entry of XcmdTable the next
// byte names (voice fields, echo level and length).
#define MPLAY_JUMP_XCMD                28
// Byte 0xCE: releases the track's sounding note of the key given (or of its
// last key when no key byte follows).
#define MPLAY_JUMP_EOT                 29
#define MPLAY_JUMP_SAMPLE_FREQ_SET     30
// TrackStop: silences the track's notes and empties its list.
#define MPLAY_JUMP_TRACK_STOP          31
// FadeOutBody: a fade's step a frame.
#define MPLAY_JUMP_FADE_OUT_BODY       32
#define MPLAY_JUMP_TRK_VOL_PIT_SET     33
// RealClearChain: unlinks a note from its track's list (ClearChain).
#define MPLAY_JUMP_CLEAR_CHAIN         34
// SoundMainBTM: zeroes the first 64 bytes of a player or track (Clear64byte).
#define MPLAY_JUMP_CLEAR_64BYTE        35

enum SoundDriverLimit
{
    MAX_DIRECTSOUND_CHANNELS = 12, // The PCM notes in SoundInfo.pcmNotes; mode
                                   // changes and SoundClear clear all 12,
                                   // though only pcmNoteCount play.
    SOUND_CGB_CHANNEL_COUNT  = 4,  // CGB channels, one per enum CgbChannelId.
    // Most tracks a player takes; MPlayOpen caps its count here, and the track
    // masks of the m4aMPlay control functions are 16 bits.
    MAX_MUSICPLAYER_TRACKS   = 16
};

// The four CGB channels, numbered as the hardware's NR registers are.
enum CgbChannelId
{
    CGB_CHANNEL_SWEEP_SQUARE = 1, // a square wave with a sweep (NR10 to NR14)
    CGB_CHANNEL_SQUARE       = 2, // a square wave (NR21 to NR24)
    CGB_CHANNEL_WAVE         = 3, // a pattern from wave RAM (NR30 to NR34)
    CGB_CHANNEL_NOISE        = 4  // noise (NR41 to NR44)
};

// What a track's vibrato moves (MODT).
enum SoundModulationTarget
{
    SOUND_MODULATION_PITCH,
    SOUND_MODULATION_VOLUME,
    SOUND_MODULATION_PAN
};

// The low bits of MusicPlayerInfo.fadeVolume: a fade out that only pauses the
// song, so it can go on, and a fade in.
enum MusicPlayerFadeFlag
{
    TEMPORARY_FADE = 1,
    FADE_IN        = 2
};

// A fade's volume at full (MusicPlayerInfo.fadeVolume), and the step it moves
// by at each of its periods.
#define SOUND_FADE_FULL_VOLUME   256
#define SOUND_FADE_STEP          16

// The tempo count that runs one song tick (MusicPlayerInfo.tempoCount), and so
// the tempo a song starts at: a song tick a frame.
#define SOUND_TEMPO_PER_TICK     150
// MusicPlayerInfo.tempoScale that plays a song at its own tempo.
#define SOUND_TEMPO_SCALE_NORMAL 256

// ToneData.kind's bit 3, under pret's name: a PCM voice plays at a fixed rate,
// whatever the key, and a CGB voice's frequency is rounded to the sound bias's
// resolution.
#define TONEDATA_TYPE_FIX        0x08

// A voice a track plays its notes with: its kind and base key, the sample or
// wave it plays, and its attack, decay, sustain and release.
struct ToneData
{
    u8          kind;       // bits: 7 rhythm | 6 key split | 3 fixed rate for
                            // PCM, bias rounding for CGB | 2..0 CGB channel (0
                            // PCM).
    u8          baseKey;    // Key a rhythm entry plays every note at.
    u8          length;     // CGB sound length (NRx1); 0 plays until released.
    u8          panOrSweep; // CGB_CHANNEL_SWEEP_SQUARE's sweep (NR10) when bit
                            // 7 is clear and bits 6..4 are not; else no sweep.
    const void *target;     // The PCM sample, the CGB wave pattern, duty or
                            // noise width, or for a rhythm or split voice its
                            // voice table.
    u8          attack;     // PCM: added to the envelope each VBlank until 255.
                            // CGB: frames a step. In a split voice, these four
                            // bytes are a pointer to its key map.
    u8          decay;      // PCM: envelope * decay / 256 a frame. CGB: frames
                            // a step.
    u8          sustain;    // Level decay stops at: 0 to 255 for PCM, 0 to 15
                            // for CGB.
    u8          release;    // PCM: envelope * release / 256 a frame. CGB:
                            // frames a step.
};

// A PCM sample's header, before its bytes.
struct WaveData
{
    u16 type;
    u16 status;
    u32 freq; // The rate it plays at for its base key.
    u32 loopStart;
    u32 size;
    s8  data[1];
};

// A PCM note, one of 12 the mixer renders: its state and envelope, its output
// levels, and its links to the other notes of its track.
struct SoundChannel
{
    u8                       state;               // 0 when free. bits: 7 start
                                                  // | 6 released | 4 looping |
                                                  // 2 echo | 1..0 phase (3
                                                  // attack, 2 decay, 1 sustain,
                                                  // 0 release).
    u8                       kind;                // The voice's kind; bits 2..0
                                                  // nonzero for a CGB note.
    u8                       outRight;            // Velocity and track volume
                                                  // to the right, 0 to 255.
    u8                       outLeft;             // Velocity and track volume
                                                  // to the left, 0 to 255.
    u8                       attack;              // The voice's attack.
    u8                       decay;               // The voice's decay.
    u8                       sustain;             // The voice's sustain level.
    u8                       release;             // The voice's release.
    u8                       key;                 // The key played.
    u8                       level;               // The envelope level, 0 to
                                                  // 255.
    u8                       peak;                // For a PCM note, the mixer
                                                  // writes the envelope's right
                                                  // level here each VBlank; the
                                                  // name comes from
                                                  // CgbChannel.peak.
    u8                       levelLeft;           // The envelope's left level,
                                                  // written by the mixer.
    u8                       echoLevel;           // After release, the level
                                                  // held.
    u8                       echoLength;          // Frames the echo lasts.
    u8                       paddingAfterEcho[2]; // Unused by this driver
                                                  // (pret's dummy1, dummy2).
    u8                       gate;                // Ticks until the note is
                                                  // released.
    u8                       songKey;             // The key as the song wrote
                                                  // it.
    u8                       velocity;            // 0 to 127, from the note
                                                  // command.
    u8                       priority;            // A new note of higher
                                                  // priority takes this one's
                                                  // place.
    u8                       rhythmPan;           // A rhythm voice's pan.
    u8                       paddingAfterPan[3];  // Unused by this driver
                                                  // (pret's dummy3).
    u8                       samplesLeftLow;      // For a PCM note, this byte
                                                  // and the three after it are
                                                  // one word, the samples left,
                                                  // which the mixer keeps; for
                                                  // a CGB note, they are
                                                  // CgbChannel's. The driver's
                                                  // C, built by old_agbcc,
                                                  // cannot name the word in an
                                                  // unnamed union, which that
                                                  // compiler leaves out of the
                                                  // struct.
    u8                       sustainLevel;        // CgbChannel.sustainLevel;
                                                  // inside the samples-left
                                                  // word for a PCM note.
    u8                       cue;                 // CgbChannel.cue; inside the
                                                  // samples-left word for a PCM
                                                  // note.
    u8                       panBits;             // CgbChannel.panBits; inside
                                                  // the samples-left word for a
                                                  // PCM note.
    u8                       channelBits;         // CgbChannel.channelBits; for
                                                  // a PCM note, this byte and
                                                  // the three after it are one
                                                  // word, the mixer's fraction
                                                  // of a sample position.
    u8                       modified;            // CgbChannel.modified.
    u8                       length;              // CgbChannel.length.
    u8                       sweep;               // CgbChannel.sweep.
    u32                      frequency;           // The note's frequency, as in
                                                  // CgbChannel.
    const void              *sample;              // The voice's target: the
                                                  // sample it plays.
    const s8                *nextSample;          // The next sample byte the
                                                  // mixer reads.
    struct MusicPlayerTrack *track;               // The track whose list holds
                                                  // this note; NULL once
                                                  // detached.
    struct SoundChannel     *previous;            // The note started after this
                                                  // one in the track's list
                                                  // (nearer its head); NULL at
                                                  // the head.
    struct SoundChannel     *next;                // The note started before
                                                  // this one in the track's
                                                  // list; NULL at the end.
    u32                      paddingAfterNext;    // Unused by this driver
                                                  // (pret's dummy4).
    u16                      xpi;                 // pret's later mixer keeps
                                                  // the index of the
                                                  // compressed-sample block it
                                                  // last decoded here; this
                                                  // driver plays no compressed
                                                  // samples and never touches
                                                  // it.
    u16                      xpc;                 // Unused by this driver, as
                                                  // in pret's.
};

// A note on one of the four CGB channels of the hardware: its state and
// envelope, its levels and pan, its frequency and its wave.
struct CgbChannel
{
    u8                       state;               // SoundChannelFlag and
                                                  // SoundChannelEnvelope; 0
                                                  // when the channel is free.
    u8                       kind;                // Its enum CgbChannelId at
                                                  // setup, then the voice's
                                                  // kind; bit 3 rounds the
                                                  // frequency to the sound
                                                  // bias's resolution on every
                                                  // channel but
                                                  // CGB_CHANNEL_NOISE.
    u8                       outRight;            // Velocity and track volume
                                                  // to the right, 0 to 255.
    u8                       outLeft;             // Velocity and track volume
                                                  // to the left, 0 to 255.
    u8                       attack;              // Frames per attack step.
    u8                       decay;               // Frames per decay step.
    u8                       sustain;             // Sustain level 0 to 15,
                                                  // scaled by peak.
    u8                       release;             // Frames per release step.
    u8                       key;                 // The key played, before the
                                                  // track's pitch.
    u8                       level;               // Envelope level 0 to 15
                                                  // written to the channel.
    u8                       peak;                // Top of the envelope:
                                                  // (outRight + outLeft) / 16,
                                                  // at most 15 when one side
                                                  // plays.
    u8                       counter;             // Frames left in the current
                                                  // envelope step.
    u8                       echoLevel;           // After release, the level
                                                  // held is peak * echoLevel /
                                                  // 256.
    u8                       echoLength;          // Frames the echo lasts.
    u8                       paddingAfterEcho[2]; // Unused by this driver
                                                  // (pret's dummy1, dummy2).
    u8                       gate;                // Ticks until the note is
                                                  // released.
    u8                       songKey;             // The key as the song wrote
                                                  // it.
    u8                       velocity;            // 0 to 127, from the note
                                                  // command.
    u8                       priority;            // A new note of higher
                                                  // priority takes the channel.
    u8                       rhythmPan;           // A rhythm voice's pan.
    u8                       paddingAfterPan[4];  // Unused by this driver
                                                  // (pret's dummy3 and dummy5).
    u8                       sustainLevel;        // (peak * sustain + 15) / 16.
    u8                       cue;                 // Value for NRx4: 7 restart,
                                                  // 6 length on, 2..0
                                                  // frequency.
    u8                       panBits;             // NR51 bits this note sets:
                                                  // one side or both.
    u8                       channelBits;         // This channel's NR51 bits,
                                                  // NR51_CHANNEL_BOTH(n).
    u8                       modified;            // CgbChannelModify: what to
                                                  // write to the channel.
    u8                       length;              // The voice's length.
    u8                       sweep;               // CGB_CHANNEL_SWEEP_SQUARE's
                                                  // NR10 sweep; 8 when none.
    u32                      frequency;           // Tone frequency from
                                                  // MidiKeyToCgbFreq (2048
                                                  // added), or
                                                  // CGB_CHANNEL_NOISE's NR43
                                                  // value.
    u32                     *wave;                // CGB_CHANNEL_WAVE: the
                                                  // 16-byte wave pattern. The
                                                  // square channels: the duty,
                                                  // into NRx1's bits 7..6.
                                                  // CGB_CHANNEL_NOISE: the
                                                  // width, into NR43's bit 3.
    u32                     *loadedWave;          // CGB_CHANNEL_WAVE: the
                                                  // pattern last copied into
                                                  // wave RAM.
    struct MusicPlayerTrack *track;               // As in SoundChannel.
    struct SoundChannel     *previous;            // As in SoundChannel.
    struct SoundChannel     *next;                // As in SoundChannel.
    u8                       paddingAfterNext[8]; // Unused by this driver
                                                  // (pret's dummy4).
};

// A sound channel's status bits: its envelope phase (SOUND_CHANNEL_SF_ENV),
// echo, and a note asked to stop or to start.
enum SoundChannelFlag
{
    SOUND_CHANNEL_SF_ENV   = 0x03,
    SOUND_CHANNEL_SF_IEC   = 0x04,
    SOUND_CHANNEL_SF_STOP  = 0x40,
    SOUND_CHANNEL_SF_START = 0x80,
    SOUND_CHANNEL_SF_ON    = SOUND_CHANNEL_SF_START | SOUND_CHANNEL_SF_STOP
        | SOUND_CHANNEL_SF_IEC | SOUND_CHANNEL_SF_ENV
};

// The envelope phase in a sound channel's status, from release to attack.
enum SoundChannelEnvelope
{
    SOUND_CHANNEL_SF_ENV_RELEASE,
    SOUND_CHANNEL_SF_ENV_SUSTAIN,
    SOUND_CHANNEL_SF_ENV_DECAY,
    SOUND_CHANNEL_SF_ENV_ATTACK
};

// What a CGB channel rewrites in its registers this frame: its volume, its
// pitch.
enum CgbChannelModify
{
    CGB_CHANNEL_MO_VOL = 1,
    CGB_CHANNEL_MO_PIT = 2
};

// A track's flags: the volume and pitch its notes must be given again, a track
// to reset, a track that plays.
enum MusicPlayerTrackFlag
{
    MPT_FLG_VOLSET = 1,
    MPT_FLG_VOLCHG = 3,
    MPT_FLG_PITSET = 4,
    MPT_FLG_PITCHG = 12,
    MPT_FLG_START  = 0x40,
    MPT_FLG_EXIST  = 0x80
};

// A music player's status: which tracks play, and the song paused.
enum MusicPlayerStatus
{
    MUSICPLAYER_STATUS_TRACK = 0x0000ffff, // the tracks active after the last
                                           // tick
    MUSICPLAYER_STATUS_PAUSE = 0x80000000
};

// The operations of MEMACC (ply_memacc) on the work bytes all music players
// share: set, add or subtract a value or another byte, or jump on comparing
// with one.
enum MemAccOp
{
    MEMACC_SET = 0,
    MEMACC_ADD,
    MEMACC_SUB,
    MEMACC_MEM_SET,
    MEMACC_MEM_ADD,
    MEMACC_MEM_SUB,
    MEMACC_BEQ,
    MEMACC_BNE,
    MEMACC_BHI,
    MEMACC_BHS,
    MEMACC_BLS,
    MEMACC_BLO,
    MEMACC_MEM_BEQ,
    MEMACC_MEM_BNE,
    MEMACC_MEM_BHI,
    MEMACC_MEM_BHS,
    MEMACC_MEM_BLS,
    MEMACC_MEM_BLO
};

// A track of a playing song: the song commands it runs, its voice and notes,
// and the pitch, volume, pan and modulation it gives them.
struct MusicPlayerTrack
{
    u8                   flags;             // MusicPlayerTrackFlag. bits: 7
                                            // active | 6 reset | 3..2 pitch to
                                            // update | 1..0 volume to update.
    u8                   wait;              // Ticks until the next command.
    u8                   patternDepth;      // Patterns entered and not yet
                                            // left, 0 to 3.
    u8                   repeatCount;       // Times the current repeat has run.
    u8                   gate;              // The last note's gate in ticks.
    u8                   key;               // The last note's key.
    u8                   velocity;          // The last note's velocity.
    u8                   lastCommand;       // The last command byte from 0xBD
                                            // up, which a byte below 0x80
                                            // repeats.
    u8                   pitchHi;           // Whole semitones of the track's
                                            // pitch, read as signed and added
                                            // to each note's key (a sum below 0
                                            // plays key 0).
    u8                   pitchLo;           // The pitch's fraction, 0 to 255 in
                                            // 1/256 semitone, passed as the
                                            // fine pitch to the
                                            // key-to-frequency step.
    s8                   keyOffsetA;        // Semitones, from the song's
                                            // key-shift command.
    s8                   keyOffsetB;        // Semitones, from
                                            // m4aMPlayPitchControl.
    s8                   tune;              // The tune command's byte - 64:
                                            // 1/64 semitone.
    u8                   fine;              // 1/256 semitone, from
                                            // m4aMPlayPitchControl.
    s8                   bend;              // The bend command's byte - 64:
                                            // full bend is bendRange.
    u8                   bendRange;         // Semitones a full bend reaches; 2
                                            // at reset.
    u8                   outVolumeA;        // Right volume: (pan + 128) *
                                            // scaled volume / 256.
    u8                   outVolumeB;        // Left volume: (127 - pan) * scaled
                                            // volume / 256.
    u8                   volume;            // The song's volume command, scaled
                                            // by volumeScale / 32.
    u8                   volumeScale;       // 0 to 64 (full, the reset value):
                                            // a player volume or fade level of
                                            // 0 to 256 divided by 4.
    s8                   pan;               // The pan command's byte - 64, -64
                                            // to 63; doubled for output.
    s8                   panOffset;         // Added to the doubled pan, from
                                            // m4aMPlayPanpotControl.
    s8                   modAmount;         // The LFO's output, modDepth * wave
                                            // / 64: added to the pitch in 1/16
                                            // semitone, to the pan, or scaling
                                            // the volume by (amount + 128) /
                                            // 128.
    u8                   modDepth;          // 0 to 255, from the modulation
                                            // command or m4aMPlayModDepthSet; 0
                                            // stops the LFO and clears
                                            // modAmount.
    u8                   modTarget;         // SoundModulationTarget.
    u8                   lfoSpeed;          // LFO phase step a tick, 22 at
                                            // reset; 0 stops the LFO and clears
                                            // modAmount.
    u8                   lfoPhase;          // 0 to 255, wrapping; the wave is
                                            // phase over 0 to 63, 128 - phase
                                            // over 64 to 191 and phase - 256
                                            // over 192 to 255, so -64 to 64.
    u8                   lfoDelay;          // Ticks before the LFO starts, from
                                            // the song.
    u8                   lfoDelayCounter;   // lfoDelay's countdown, reloaded by
                                            // each note.
    u8                   priority;          // Added to the player's priority
                                            // for its notes.
    u8                   echoLevel;         // Each new note's echo level.
    u8                   echoLength;        // Each new note's echo length in
                                            // frames.
    struct SoundChannel *notes;             // The notes this track started,
                                            // newest first, linked through
                                            // SoundChannel.next; PCM notes from
                                            // SoundInfo.pcmNotes and CGB notes.
    struct ToneData      voice;             // Copied from the player's voice
                                            // table by the voice command, or
                                            // set a field at a time by extended
                                            // commands.
    u8                   gap[10];           // Unused by this driver, as in
                                            // pret's; the track's reset clears
                                            // it with the rest of its first 64
                                            // bytes.
    u16                  timer;
    u32                  paddingAfterTimer; // pret's later ply_note copies it
                                            // into a new note's samples left
                                            // (its unk_3C); this driver's never
                                            // reads it.
    const u8            *cursor;            // The next command byte in the
                                            // song's data, from the header's
                                            // track pointer; a track's commands
                                            // end at a finish command (0xB1).
    const u8            *patternReturns[3]; // Cursors to return to after each
                                            // of up to three nested patterns.
};

// A song's header: its track count, priority and mode, its voices, and where
// each track's commands start.
struct SongHeader
{
    u8                     trackCount; // At most 16; 0 in the empty songs.
    u8                     blockCount; // 0 in every song; ags-music refuses
                                       // another.
    u8                     priority;   // Becomes the player's priority.
    u8                     mode;       // Bit 7: to m4aSoundMode (6..0 reverb);
                                       // ags-music reverb.
    const struct ToneData *voices;     // The voice table its tracks choose
                                       // from.
    const u8              *tracks[1];  // Each track's first command, trackCount
                                       // of them.
};

// A trackless song header (8 bytes): used by silence and stop-SE songs.
struct EmptySongHeader
{
    u8                     trackCount;
    u8                     blockCount;
    u8                     priority;
    u8                     mode;
    const struct ToneData *voices;
};

// A music player, which plays one song: its header and status, its tracks, its
// tempo and fade.
struct MusicPlayerInfo
{
    const struct SongHeader *header;        // The song playing or last played.
    u32                      status;        // bits: 31 paused | 15..0 tracks
                                            // active after the last tick. Set
                                            // to MUSICPLAYER_STATUS_PAUSE alone
                                            // when no track is left.
    u8                       trackCount;    // Tracks this player owns, at most
                                            // 16.
    u8                       priority;      // The song's priority.
    u8                       lastCommand;   // The last command run: its byte -
                                            // 0xB1.
    u8                       checkPriority; // Nonzero: a song of lower priority
                                            // does not replace a playing one.
                                            // From MPlayTable, 0 for every
                                            // player.
    u32                      clock;         // Song ticks played since the song
                                            // started.
    u8                       gap[8];        // Unused by this driver, as in
                                            // pret's.
    u8                      *workBytes;     // MPlayMemAccArea, which the
                                            // work-byte command uses.
    u16                      tempo;         // Twice the tempo command's byte;
                                            // SOUND_TEMPO_PER_TICK at start.
    u16                      tempoScale;    // SOUND_TEMPO_SCALE_NORMAL plays at
                                            // the song's tempo.
    u16                      tempoStep;     // tempo * tempoScale / 256, added
                                            // to tempoCount each VBlank.
    u16                      tempoCount;    // Each SOUND_TEMPO_PER_TICK in it
                                            // runs one tick.
    u16                      fadePeriod;    // Frames between fade steps; 0 when
                                            // not fading.
    u16                      fadeCounter;   // Frames left until the next fade
                                            // step.
    u16                      fadeVolume;    // bits: 8..4 level, 0 to 256 in
                                            // steps of 16 | 1 fade in | 0 pause
                                            // at the end (MusicPlayerFadeFlag).
    u8                       padding[2];    // Up to the word tracks starts on;
                                            // implicit in pret's.
    struct MusicPlayerTrack *tracks;        // trackCount tracks.
    const struct ToneData   *voices;        // The song's voice table.
    u32                      ident;         // ID_NUMBER when free; raised while
                                            // the music player is changed or
                                            // run.
    void (*MPlayMainNext)(struct MusicPlayerInfo *player); // The MPlayMain
                                                           // function and
                                                           // player that were
                                                           // first in the chain
                                                           // before this player
                                                           // was added; this
                                                           // player's MPlayMain
                                                           // runs them first.
    struct MusicPlayerInfo *musicPlayerNext; // Passed to MPlayMainNext.
};

// The sound driver's work: its ident, the mixer's rate and buffers, the PCM and
// CGB notes, and the functions the driver calls.
struct SoundInfo
{
    u32                ident;               // ID_NUMBER when free; raised while
                                            // the driver changes it.
    volatile u8        transferCountdown;   // Frames until the DMA restart,
                                            // which reloads it from
                                            // transferPeriod; also picks which
                                            // VBlank's part of the buffers is
                                            // mixed. volatile, as pret's
                                            // pcmDmaCounter is: m4aSoundVSyncOn
                                            // clears it while the game's VBlank
                                            // handler reads it, so it is no
                                            // device.
    u8                 reverb;              // 0 to 127 (mode bits 6..0); 0
                                            // skips the reverb pass.
    u8                 pcmNoteCount;        // PCM notes in use, 8 at start
                                            // (mode bits 11..8).
    u8                 volume;              // PCM volume 0 to 15, 15 at start
                                            // (mode bits 15..12).
    u8                 rate;                // 1 to 12, indexes
                                            // PcmSamplesPerVBlankTable (mode
                                            // bits 19..16).
    u8                 mode;                // Unused by this driver, as in
                                            // pret's.
    u8                 c15;                 // Counts 14 down to 0 once a CGB
                                            // update; at 0 the envelopes take
                                            // an extra step.
    u8                 transferPeriod;      // Frames the buffers hold:
                                            // SOUND_PCM_BUFFER_SIZE /
                                            // pcmSamplesPerVBlank.
    u8                 lineLimit;           // Nonzero: the mixer stops taking
                                            // notes once the scanline passes
                                            // this many lines after its start.
                                            // MaxLines, 0.
    u8                 gap[3];              // Unused by this driver, as in
                                            // pret's.
    u32                pcmSamplesPerVBlank; // Samples mixed a frame, from
                                            // PcmSamplesPerVBlankTable.
    u32                outputRate;          // Samples a second:
                                            // pcmSamplesPerVBlank * 59.7275,
                                            // rounded.
    u32                rateStep;            // 2^23 / outputRate, rounded; a
                                            // note's frequency times it is its
                                            // step a sample.
    struct CgbChannel *cgbNotes;            // CgbChans; NULL before CGB setup.
    void (*MPlayMainHead)(struct MusicPlayerInfo *player); // First of the chain
                                                           // of MPlayMain
                                                           // functions run each
                                                           // VBlank; NULL for
                                                           // none.
    struct MusicPlayerInfo *musicPlayerHead;        // Passed to MPlayMainHead.
    void                    (*cgbUpdate)(void);     // Run each VBlank:
                                                    // CgbSound.
    void                    (*cgbMute)(u8 channel); // CgbOscOff, by enum
                                                    // CgbChannelId.
    s32        (*cgbFrequency)(u8 kind, u8 key, u8 fine); // MidiKeyToCgbFreq.
    MPlayFunc *commands;                                  // MPlayJumpTable.
    void (*noteOn)(u32                      command,
                   struct MusicPlayerInfo  *player,
                   struct MusicPlayerTrack *track); // ply_note, run for song
                                                    // bytes from 0xCF up with
                                                    // the byte - 0xCF.
    void (*externalVolumePitch)(void);              // The hook pret's
                                                    // MusicPlayer2000 calls
                                                    // ExtVolPit; set to
                                                    // DummyFunc by SoundInit,
                                                    // and no code calls it.
    u8   paddingBeforeNotes[16];                    // Unused by this driver
                                                    // (pret's gap2).
    struct SoundChannel pcmNotes[12];               // pcmNoteCount of them
                                                    // play.
    s8 buffers[2][SOUND_PCM_BUFFER_SIZE];           // Right (0, DMA 1 to FIFO
                                                    // A) and left (1, DMA 2 to
                                                    // FIFO B) samples,
                                                    // transferPeriod frames of
                                                    // pcmSamplesPerVBlank each.
};

// An entry of the music player table: a music player, its tracks and track
// count, and its priority check.
struct MusicPlayer
{
    struct MusicPlayerInfo  *info;
    struct MusicPlayerTrack *track;         // numTracks tracks for the music
                                            // player.
    u8                       numTracks;
    u8                       padding;       // 0 in every entry, before the
                                            // halfword.
    u16                      checkPriority; // Copied to the player's
                                            // checkPriority; 0 everywhere.
};

// An entry of the song table: a song's header and the music player that plays
// it.
struct Song
{
    const struct SongHeader *header;
    u16                      ms; // The row of MPlayTable that plays it (enum
                                 // MusicPlayerId); sySoundPlay gives a song on
                                 // MUSIC_PLAYER_SE_LAST the first music player
                                 // from 7 down to 4 with no active track, else
                                 // 7.
    u16                      me; // The same value as ms in every entry; nothing
                                 // reads it.
};

STATIC_ASSERT(sizeof(struct ToneData) == 12);
STATIC_ASSERT(sizeof(struct EmptySongHeader) == 8);
STATIC_ASSERT(sizeof(struct SoundChannel) == 64);
STATIC_ASSERT(sizeof(struct CgbChannel) == 64);
STATIC_ASSERT(offsetof(struct CgbChannel, frequency) == 0x20);
STATIC_ASSERT(offsetof(struct CgbChannel, wave) == 0x24);
STATIC_ASSERT(sizeof(struct MusicPlayerTrack) == 80);
STATIC_ASSERT(offsetof(struct MusicPlayerTrack, voice) == 0x24);
STATIC_ASSERT(offsetof(struct MusicPlayerTrack, cursor) == 0x40);
STATIC_ASSERT(sizeof(struct MusicPlayerInfo) == 64);
STATIC_ASSERT(offsetof(struct SoundInfo, cgbNotes) == 0x1c);
STATIC_ASSERT(sizeof(struct SoundInfo) == 0xfb0);

#endif
