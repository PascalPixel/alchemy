#ifndef ALCHEMY_ENGINE_WANDER_H
#define ALCHEMY_ENGINE_WANDER_H

#include "fixed_math.h"

// SC_WANDER measures each axis from home in whole pixels. Division rounds
// negative candidate coordinates toward zero before subtracting the origin.
#define WANDER_HOME_OFFSET(delta, coordinate, origin)                          \
    do                                                                         \
    {                                                                          \
        (delta) = (coordinate) / toFIXED(1) - (origin);                        \
    } while (0)

#endif
