#ifndef ALCHEMY_SCENE_EXITS_ALHAFRA_H
#define ALCHEMY_SCENE_EXITS_ALHAFRA_H

// SceneIdAlhafra's doors and entrances: a door's one number names both ways.
enum
{
    ALHAFRA_ALHAFRA_ROOMS_NORTH     = 1,
    ALHAFRA_ALHAFRA_ROOMS_SOUTH     = 2,
    ALHAFRA_ALHAFRA_ROOMS_NORTHWEST = 5,
    ALHAFRA_ALHAFRA_ROOMS_EAST      = 6,
    ALHAFRA_ALHAFRA_ROOMS_WEST      = 7,
    ALHAFRA_ALHAFRA_JAIL            = 8,
    ALHAFRA_WORLD_MAP               = 9,
    ALHAFRA_EASTERN_ALHAFRA         = 11,
    ALHAFRA_ALHAFRAN_CAVE           = 12,
    ALHAFRA_ALHAFRA_MANOR           = 14,
};

// SceneIdAlhafraRooms's doors and entrances: a door's one number names both
// ways.
enum
{
    ALHAFRA_ROOMS_ALHAFRA_NORTH     = 1,
    ALHAFRA_ROOMS_ALHAFRA_SOUTH     = 2,
    ALHAFRA_ROOMS_ALHAFRA_NORTHWEST = 5,
    ALHAFRA_ROOMS_ALHAFRA_EAST      = 6,
    ALHAFRA_ROOMS_ALHAFRA_WEST      = 7,
};

// SceneIdAlhafraManor's doors and entrances: a door's one number names both
// ways.
enum
{
    ALHAFRA_MANOR_ALHAFRA = 1,
    ALHAFRA_MANOR_FROM_WORLD_MAP_VIEW =
        80, // Back from the view of Air's Rock on the World Map, beside the man
            // who showed it (world_map.c's scWorldMapShowAirsRockFromAlhafra).
};

// SceneIdEasternAlhafra's doors and entrances: a door's one number names both
// ways.
enum
{
    EASTERN_ALHAFRA_ALHAFRA              = 1,
    EASTERN_ALHAFRA_EASTERN_ALHAFRA_SHIP = 2,
};

// SceneIdEasternAlhafraShip's doors and entrances: a door's one number names
// both ways.
enum
{
    EASTERN_ALHAFRA_SHIP_EASTERN_ALHAFRA = 1,
};

// SceneIdAlhafranCave's doors and entrances: a door's one number names both
// ways.
enum
{
    ALHAFRAN_CAVE_ALHAFRA           = 1,
    ALHAFRAN_CAVE_ALHAFRA_JAIL_WEST = 4,
    ALHAFRAN_CAVE_ALHAFRA_JAIL_EAST = 5,
};

// SceneIdAlhafraJail's doors and entrances: a door's one number names both
// ways.
enum
{
    ALHAFRA_JAIL_ALHAFRAN_CAVE_WEST = 6,
    ALHAFRA_JAIL_ALHAFRAN_CAVE_EAST = 7,
    ALHAFRA_JAIL_ALHAFRA            = 8,
};

#endif
