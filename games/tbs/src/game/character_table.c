// The eight party members' growth curves, element bonuses, starting levels and
// starting equipment.

#include "item_ids.h"
#include "game/game.h"

// clang-format off
const CHARACTER_DEFINITION CharacterDefinitionTable[] = {
    [ISAAC] = {
        .hp = {30, 182, 334, 486, 638, 790},
        .pp = {20, 80, 130, 170, 210, 250},
        .attack = {13, 86, 162, 237, 313, 388},
        .defense = {6, 38, 69, 102, 134, 166},
        .agility = {8, 86, 163, 241, 318, 396},
        .luck = {3, 3, 3, 3, 3, 3},
        .elementBonus = {54, 3, 1, 2},
        .startingLevel = 1,
        .items = {ITEM_MACHETE, ITEM_COTTON_SHIRT, ITEM_PADDED_GLOVES, ITEM_HERB, ITEM_HERB,
                  ITEM_HERB},
    },
    [GARET] = {
        .hp = {33, 191, 351, 510, 670, 830},
        .pp = {18, 76, 124, 162, 200, 238},
        .attack = {11, 83, 156, 228, 301, 373},
        .defense = {8, 41, 75, 110, 144, 179},
        .agility = {6, 76, 144, 212, 281, 349},
        .luck = {2, 2, 2, 2, 2, 2},
        .elementBonus = {1, 2, 54, 3},
        .startingLevel = 1,
        .items = {ITEM_MACHETE, ITEM_COTTON_SHIRT, ITEM_PADDED_GLOVES, ITEM_HERB, ITEM_HERB},
    },
    [IVAN] = {
        .hp = {28, 166, 304, 442, 581, 719},
        .pp = {24, 92, 150, 196, 242, 288},
        .attack = {8, 76, 144, 211, 277, 344},
        .defense = {4, 35, 65, 95, 124, 155},
        .agility = {11, 91, 173, 255, 337, 419},
        .luck = {4, 4, 4, 4, 4, 4},
        .elementBonus = {2, 1, 3, 54},
        .startingLevel = 4,
        .items = {ITEM_WOODEN_STICK, ITEM_TRAVEL_VEST, ITEM_LEATHER_ARMLET, ITEM_CIRCLET,
                  ITEM_HERB},
    },
    [MIA] = {
        .hp = {29, 173, 317, 462, 606, 751},
        .pp = {23, 90, 146, 190, 235, 280},
        .attack = {9, 79, 150, 220, 289, 359},
        .defense = {5, 37, 68, 100, 131, 163},
        .agility = {7, 80, 152, 224, 296, 369},
        .luck = {5, 5, 5, 5, 5, 5},
        .elementBonus = {3, 54, 2, 1},
        .startingLevel = 10,
        .items = {ITEM_WITCHS_WAND, ITEM_TRAVEL_ROBE, ITEM_LEATHER_GLOVES, ITEM_WOODEN_CAP,
                  ITEM_HERB, ITEM_ANTIDOTE, ITEM_ELIXIR},
    },
    [FELIX] = {},
    [JENNA] = {
        .hp = {29, 182, 334, 486, 638, 790},
        .pp = {19, 80, 130, 170, 210, 250},
        .attack = {10, 81, 153, 224, 295, 366},
        .defense = {7, 37, 68, 100, 131, 163},
        .agility = {9, 84, 160, 236, 312, 388},
        .luck = {4, 4, 4, 4, 4, 4},
        .elementBonus = {1, 2, 54, 3},
        .startingLevel = 1,
        .items = {ITEM_WOODEN_STICK, ITEM_ONE_PIECE_DRESS, ITEM_PADDED_GLOVES, ITEM_HERB},
    },
    [SHEBA] = {},
    [PIERS] = {},
};
// clang-format on
