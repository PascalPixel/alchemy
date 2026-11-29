// The characters a new game sets up with their starting equipment, class and level.

#include "game/starting_equipment.h"
#include "game/character_ids.h"

// The characters a new game sets up, ended by -1: the four who fight in this game, and Jenna, who
// never does. gmPartyInitCharacters equips each with their definition's items and raises them to
// their starting level; Felix, Sheba and Piers are left out.
// clang-format off
const Sint32 CharacterNewGameIds[6] = {
    ISAAC, GARET, IVAN, MIA, JENNA, -1,
};
// clang-format on
