#ifndef ALCHEMY_SCENE_EXITS_ISLETS_H
#define ALCHEMY_SCENE_EXITS_ISLETS_H

// SceneIdWestIndraIslet's doors and entrances: a door's one number names both
// ways.
enum
{
    WEST_INDRA_ISLET_WORLD_MAP    = 1,
    WEST_INDRA_ISLET_CHAMPA_ROOMS = 2,
};

// SceneIdEastTundariaIslet's doors and entrances: a door's one number names
// both ways.
enum
{
    EAST_TUNDARIA_ISLET_WORLD_MAP              = 1,
    EAST_TUNDARIA_ISLET_MIKASALLA_ROOMS_HOUSES = 2,
};

// SceneIdNorthOseniaIslet's doors and entrances: a door's one number names both
// ways.
enum
{
    NORTH_OSENIA_ISLET_WORLD_MAP_A        = 1,
    NORTH_OSENIA_ISLET_DAILA_ROOMS_HOUSES = 3,
};

// SceneIdNorthOseniaIslet's exits that no entrance shares a number with.
enum
{
    NORTH_OSENIA_ISLET_TO_WORLD_MAP_B = 2,
    NORTH_OSENIA_ISLET_TO_WORLD_MAP_C = 4,
};

// SceneIdSoutheastAngaraIslet's doors and entrances: a door's one number names
// both ways.
enum
{
    SOUTHEAST_ANGARA_ISLET_WORLD_MAP    = 10,
    SOUTHEAST_ANGARA_ISLET_CHAMPA_ROOMS = 11,
};

// SceneIdSeaOfTimeIslet's doors and entrances: a door's one number names both
// ways.
enum
{
    SEA_OF_TIME_ISLET_WORLD_MAP            = 1,
    SEA_OF_TIME_ISLET_APOJII_ISLANDS_SHOPS = 2,
    SEA_OF_TIME_ISLET_ISLET_CAVE_HALLS     = 5,
};

// SceneIdIsletCaveHalls's doors and entrances: a door's one number names both
// ways.
enum
{
    ISLET_CAVE_HALLS_SEA_OF_TIME_ISLET    = 1,
    ISLET_CAVE_HALLS_ISLET_CAVE_CORRIDORS = 8,
};

// SceneIdIsletCaveCorridors's doors and entrances: a door's one number names
// both ways.
enum
{
    ISLET_CAVE_CORRIDORS_ISLET_CAVE_HALLS    = 1,
    ISLET_CAVE_CORRIDORS_ISLET_CAVE_SENTINEL = 10,
};

// SceneIdIsletCaveSentinel's doors and entrances: a door's one number names
// both ways.
enum
{
    ISLET_CAVE_SENTINEL_ISLET_CAVE_CORRIDORS = 1,
};

#endif
