#ifndef ALCHEMY_WINDOW_SUMMON_ORDER_H
#define ALCHEMY_WINDOW_SUMMON_ORDER_H

// The battle menu lists affordable summons in reverse order, followed by
// the rest in menu order. The first pass marks the entries it took so the
// second can skip them without checking the standby Djinn again.
#define SUMMON_AFFORDABLE 1
#define SUMMON_REMAINING  0

#define SUMMON_ORDER_PASS(ready, learned, count, standby, ordered, used)       \
    do                                                                         \
    {                                                                          \
        Sint32 i;                                                              \
        if (ready)                                                             \
            (used) = 0;                                                        \
        for (i  = (ready) ? (count) - 1 : 0; (ready) ? i >= 0 : i < (count);   \
             i += (ready) ? -1 : 1)                                            \
        {                                                                      \
            Sint32 summonId = (learned)[i];                                    \
            if (ready)                                                         \
            {                                                                  \
                const SUMMON_DEFINITION *definition;                           \
                Sint32                   element;                              \
                definition = gmSummonDefinitionGetNearStub(summonId);          \
                for (element = 0; element < ELEMENT_COUNT; element++)          \
                {                                                              \
                    if (definition->djinnRequired[element]                     \
                        > (standby)[element])                                  \
                        break;                                                 \
                }                                                              \
                if (element != ELEMENT_COUNT)                                  \
                    continue;                                                  \
            }                                                                  \
            else if (summonId == SUMMON_END)                                   \
                continue;                                                      \
            (ordered)[(used)++] = summonId;                                    \
            if (ready)                                                         \
                (learned)[i] = SUMMON_END;                                     \
        }                                                                      \
    } while (0)

#endif
