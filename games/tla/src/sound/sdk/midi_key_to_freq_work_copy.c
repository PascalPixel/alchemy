// A copy of the sound driver's MidiKeyToFreq (games/common/sdk/sound/sound.c)
// that the ROM keeps 0x1a70 bytes before it, with the leftover functions of
// leftover_driver.s, which alone call it.

#include "types.h"
#include "sdk/sound_driver.h"
#include "work_copy_internal.h"

#define SCALE_TABLE_KEYS     180
#define PITCH_MAX            255
#define PITCH_FRACTION_SHIFT 24

// What the copy reaches in place of its twin's tables and multiply, as these
// symbols' addresses (ld_script.ld): the tables as 0, which no link filled in,
// and the multiply where the kept offset of its calls lands, 0x1a70 bytes
// before umul3232H32, in the zero fill before the sound module.
extern const u8  ScaleTableWorkCopy[];
extern const u32 FreqTableWorkCopy[];
u32              umul3232H32WorkCopyTarget(u32 a, u32 b);

// Unused: the work copy of MidiKeyToFreq.
s32              MidiKeyToFreqWorkCopy(struct WaveData *wave, u8 key, u8 pitch)
{
    u32 keyIndex;
    u32 pitchScale;
    u32 lowerFrequency;
    u32 upperFrequency;

    keyIndex   = key;
    pitchScale = (u32)pitch << PITCH_FRACTION_SHIFT;
    if (keyIndex > SCALE_TABLE_KEYS - 2)
    {
        keyIndex   = SCALE_TABLE_KEYS - 2;
        pitchScale = (u32)PITCH_MAX << PITCH_FRACTION_SHIFT;
    }

    lowerFrequency = ScaleTableWorkCopy[keyIndex];
    lowerFrequency =
        FreqTableWorkCopy[lowerFrequency & 0xf] >> (lowerFrequency >> 4);
    upperFrequency = ScaleTableWorkCopy[keyIndex + 1];
    upperFrequency =
        FreqTableWorkCopy[upperFrequency & 0xf] >> (upperFrequency >> 4);

    return umul3232H32WorkCopyTarget(
        wave->freq,
        lowerFrequency
            + umul3232H32WorkCopyTarget(upperFrequency - lowerFrequency,
                                        pitchScale));
}
