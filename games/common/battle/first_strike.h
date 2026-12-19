#ifndef ALCHEMY_FIRST_STRIKE_H
#define ALCHEMY_FIRST_STRIKE_H

// BATTLE_STATE.firstStrike determines who can act on the opening turn.
// btRun chooses it before the transition and clears it after that turn.
typedef enum BATTLE_FIRST_STRIKE
{
    FIRST_STRIKE_NONE    = 0,
    FIRST_STRIKE_PARTY   = 1, // No enemy acts in the first turn, and running
                              // away cannot fail.
    // In the first turn the party chooses no commands. A failed flee sets it
    // for the rest of its turn.
    FIRST_STRIKE_ENEMIES = 2
} BATTLE_FIRST_STRIKE;

#endif
