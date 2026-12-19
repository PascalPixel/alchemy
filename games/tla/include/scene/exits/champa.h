#ifndef ALCHEMY_SCENE_EXITS_CHAMPA_H
#define ALCHEMY_SCENE_EXITS_CHAMPA_H

// SceneIdChampa's doors and entrances: a door's one number names both ways.
enum
{
    CHAMPA_CHAMPA_ROOMS_SOUTHWEST_A  = 1,
    CHAMPA_CHAMPA_ROOMS_SOUTHWEST_B  = 2,
    CHAMPA_CHAMPA_ROOMS_NORTH        = 3,
    CHAMPA_CHAMPA_ROOMS_WEST         = 4,
    CHAMPA_CHAMPA_ROOMS_NORTHEAST    = 5,
    CHAMPA_CHAMPA_ROOMS_EAST         = 6,
    CHAMPA_CHAMPA_SANCTUM            = 7,
    CHAMPA_CHAMPA_CLIFF_CAVES_LOWER  = 8,
    CHAMPA_WORLD_MAP                 = 9,
    CHAMPA_CHAMPA_CLIFF_CAVES_MIDDLE = 10,
    CHAMPA_CHAMPA_CLIFF_CAVES_UPPER  = 11,
};

// SceneIdChampaRooms's doors and entrances: a door's one number names both
// ways.
enum
{
    CHAMPA_ROOMS_CHAMPA_SOUTHWEST_A     = 1,
    CHAMPA_ROOMS_CHAMPA_SOUTHWEST_B     = 2,
    CHAMPA_ROOMS_CHAMPA_NORTH           = 3,
    CHAMPA_ROOMS_CHAMPA_WEST            = 4,
    CHAMPA_ROOMS_CHAMPA_NORTHEAST       = 5,
    CHAMPA_ROOMS_CHAMPA_EAST            = 6,
    CHAMPA_ROOMS_SOUTHEAST_ANGARA_ISLET = 8,
    CHAMPA_ROOMS_WEST_INDRA_ISLET       = 9,
};

// SceneIdChampaSanctum's doors and entrances: a door's one number names both
// ways.
enum
{
    CHAMPA_SANCTUM_CHAMPA = 1,
};

// SceneIdChampaCliffCavesLower's doors and entrances: a door's one number names
// both ways.
enum
{
    CHAMPA_CLIFF_CAVES_LOWER_CHAMPA                    = 1,
    CHAMPA_CLIFF_CAVES_LOWER_CHAMPA_CLIFF_CAVES_MIDDLE = 2,
};

// SceneIdChampaCliffCavesMiddle's doors and entrances: a door's one number
// names both ways.
enum
{
    CHAMPA_CLIFF_CAVES_MIDDLE_CHAMPA                   = 7,
    CHAMPA_CLIFF_CAVES_MIDDLE_CHAMPA_CLIFF_CAVES_LOWER = 12,
    CHAMPA_CLIFF_CAVES_MIDDLE_CHAMPA_CLIFF_CAVES_UPPER = 13,
};

// SceneIdChampaCliffCavesUpper's doors and entrances: a door's one number names
// both ways.
enum
{
    CHAMPA_CLIFF_CAVES_UPPER_CHAMPA_CLIFF_CAVES_MIDDLE = 14,
    CHAMPA_CLIFF_CAVES_UPPER_CHAMPA                    = 19,
    CHAMPA_CLIFF_CAVES_UPPER_CHAMPA_CLIFF_CAVES_FORGE  = 20,
};

// SceneIdChampaCliffCavesForge's doors and entrances: a door's one number names
// both ways.
enum
{
    CHAMPA_CLIFF_CAVES_FORGE_CHAMPA_CLIFF_CAVES_UPPER = 21,
};

#endif
