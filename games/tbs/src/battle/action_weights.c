// The enemies' action weights.

#include "battle/battle.h"
#include "game/character.h"

// btAIChooseAction's rolls for the first three action strategies, a row each: the chance in 256 of
// each place in the enemy's actions.
const Uint8 BattleAIActionWeights[3][8] = {
    [ACTION_STRATEGY_EVEN]           = {32,  32, 32, 32, 32, 32, 32, 32},
    [ACTION_STRATEGY_FALLING]        = {53,  47, 41, 35, 29, 23, 17, 11},
    [ACTION_STRATEGY_FIRST_FAVOURED] = {113, 56, 31, 20, 14, 10, 7,  5 },
};
