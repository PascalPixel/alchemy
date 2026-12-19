#ifndef ALCHEMY_SCENE_EXITS_SETTLEMENTS_H
#define ALCHEMY_SCENE_EXITS_SETTLEMENTS_H

// SceneIdGondowanSettlement's doors and entrances: a door's one number names
// both ways.
enum
{
    GONDOWAN_SETTLEMENT_WORLD_MAP                        = 1,
    GONDOWAN_SETTLEMENT_GONDOWAN_SETTLEMENT_HOUSES_NORTH = 2,
    GONDOWAN_SETTLEMENT_GONDOWAN_SETTLEMENT_CAVE_A       = 3,
};

// SceneIdGondowanSettlement's exits that no entrance shares a number with.
enum
{
    GONDOWAN_SETTLEMENT_TO_GONDOWAN_SETTLEMENT_CAVE_B = 4,
};

// SceneIdGondowanSettlementHouses's doors and entrances: a door's one number
// names both ways.
enum
{
    GONDOWAN_SETTLEMENT_HOUSES_FROM_GONDOWAN_SETTLEMENT_SOUTH = 11,
};

// SceneIdGondowanSettlementHouses's exits that no entrance shares a number
// with.
enum
{
    GONDOWAN_SETTLEMENT_HOUSES_TO_GONDOWAN_SETTLEMENT_NORTH = 1,
};

// SceneIdGondowanSettlementCave's doors and entrances: a door's one number
// names both ways.
enum
{
    GONDOWAN_SETTLEMENT_CAVE_GONDOWAN_SETTLEMENT = 1,
};

// SceneIdGondowanSettlementCave's exits that no entrance shares a number with.
enum
{
    GONDOWAN_SETTLEMENT_CAVE_TO_HESPERIA_SETTLEMENT = 2,
};

// SceneIdHesperiaSettlement's doors and entrances: a door's one number names
// both ways.
enum
{
    HESPERIA_SETTLEMENT_WORLD_MAP                          = 1,
    HESPERIA_SETTLEMENT_HESPERIA_SETTLEMENT_HOUSES_NORTH   = 2,
    HESPERIA_SETTLEMENT_HESPERIA_SETTLEMENT_HOUSES_SOUTH_A = 3,
    HESPERIA_SETTLEMENT_FROM_CAVES                         = 4,
};

// SceneIdHesperiaSettlement's exits that no entrance shares a number with.
enum
{
    HESPERIA_SETTLEMENT_TO_HESPERIA_SETTLEMENT_HOUSES_SOUTH_B = 4,
    HESPERIA_SETTLEMENT_TO_HESPERIA_SETTLEMENT_HOUSES_SOUTH_C = 5,
    HESPERIA_SETTLEMENT_TO_HESPERIA_SETTLEMENT_CAVE           = 6,
};

// SceneIdHesperiaSettlementHouses's doors and entrances: a door's one number
// names both ways.
enum
{
    HESPERIA_SETTLEMENT_HOUSES_HESPERIA_SETTLEMENT_NORTH = 11,
    HESPERIA_SETTLEMENT_HOUSES_HESPERIA_SETTLEMENT_SOUTH = 14,
};

// SceneIdHesperiaSettlementCave's doors and entrances: a door's one number
// names both ways.
enum
{
    HESPERIA_SETTLEMENT_CAVE_HESPERIA_SETTLEMENT = 2,
};

// SceneIdKaltIsland's doors and entrances: a door's one number names both ways.
enum
{
    KALT_ISLAND_WORLD_MAP          = 1,
    KALT_ISLAND_KALT_ISLAND_HOUSES = 2,
};

// SceneIdKaltIslandHouses's doors and entrances: a door's one number names both
// ways.
enum
{
    KALT_ISLAND_HOUSES_KALT_ISLAND = 1,
};

// SceneIdSouthwestAttekaIslet's doors and entrances: a door's one number names
// both ways.
enum
{
    SOUTHWEST_ATTEKA_ISLET_WORLD_MAP                           = 1,
    SOUTHWEST_ATTEKA_ISLET_SOUTHWEST_ATTEKA_ISLET_HOUSES_NORTH = 2,
};

// SceneIdSouthwestAttekaIsletHouses's doors and entrances: a door's one number
// names both ways.
enum
{
    SOUTHWEST_ATTEKA_ISLET_HOUSES_FROM_SOUTHWEST_ATTEKA_ISLET_SOUTH = 11,
};

// SceneIdSouthwestAttekaIsletHouses's exits that no entrance shares a number
// with.
enum
{
    SOUTHWEST_ATTEKA_ISLET_HOUSES_TO_SOUTHWEST_ATTEKA_ISLET_NORTH = 1,
};

#endif
