#ifndef ALCHEMY_SUPER_LUCKY_DICE_STUBS_H
#define ALCHEMY_SUPER_LUCKY_DICE_STUBS_H

// The stub calls into the Super Lucky Dice module, as the other modules' code
// calls them.

#include "types.h"

// Plays Super Lucky Dice until the player quits, and returns the entrance the
// field takes up again by, always 0; the entrance it is given is not read.
Sint32 fdSuperLuckyDiceStartStub(Sint32 entrance);
#endif
