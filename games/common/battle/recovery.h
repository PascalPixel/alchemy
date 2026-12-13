#ifndef ALCHEMY_BATTLE_RECOVERY_H
#define ALCHEMY_BATTLE_RECOVERY_H

// A Djinni restores a share of max HP or PP. Clamp the updated local value
// to the signed stat before measuring the gain. A healing formula reports
// even a zero gain, while a secondary effect skips it.
#define APPLY_STAT_RECOVERY(                                                   \
    unitId, stat, before, maximum, value, showZero, fullMessage, gainMessage)  \
    do                                                                         \
    {                                                                          \
        Sint32 maximum_ = (maximum);                                           \
        Sint32 restored_;                                                      \
        if ((value) > (Sint16)maximum_)                                        \
            (value) = (Sint16)maximum_;                                        \
        restored_ = (value) - (Sint16)(before);                                \
        if (restored_ != 0 || (showZero))                                      \
        {                                                                      \
            if ((value) == (Sint16)maximum_)                                   \
                PUSH_MESSAGE(fullMessage);                                     \
            else                                                               \
            {                                                                  \
                btPlaybackPush(PLAYBACK_NUMBER, restored_);                    \
                PUSH_MESSAGE(gainMessage);                                     \
            }                                                                  \
            (stat) = (value);                                                  \
            gmUnitRecalculateGaugesStub(unitId);                               \
        }                                                                      \
    } while (0)

#endif
