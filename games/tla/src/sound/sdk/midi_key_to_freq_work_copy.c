// A copy of the sound driver's MidiKeyToFreq (games/common/sdk/sound/sound.c)
// that the ROM keeps 0x1a70 bytes before it, with the leftover functions of
// leftover_driver.s, which alone call it.

#include "types.h"
#include "sdk/sound_driver.h"
#include "work_copy_internal.h"

#define SCALE_TABLE_KEYS     180
#define PITCH_MAX            255
#define PITCH_FRACTION_SHIFT 24

// Unused: the work copy of MidiKeyToFreq.
s32 MidiKeyToFreqWorkCopy(struct WaveData *wave, u8 key, u8 pitch)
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
