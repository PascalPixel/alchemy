#ifndef ALCHEMY_LUCKY_WHEELS_STUBS_H
#define ALCHEMY_LUCKY_WHEELS_STUBS_H

// The stub calls into the Lucky Wheels module, as the other modules' code calls
// them.

#include "types.h"

// Plays Lucky Wheels until the player quits, and returns the entrance the field
// takes up again by, always 0; the entrance it is given is not read.
Sint32 fdLuckyWheelsStartStub(Sint32 entrance);
#endif
