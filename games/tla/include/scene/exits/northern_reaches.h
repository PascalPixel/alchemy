#ifndef ALCHEMY_SCENE_EXITS_NORTHERN_REACHES_H
#define ALCHEMY_SCENE_EXITS_NORTHERN_REACHES_H

// SceneIdLoho's doors and entrances: a door's one number names both ways.
enum
{
    LOHO_LOHO_ROOMS_NORTHEAST = 1,
    LOHO_LOHO_ROOMS_WEST      = 2,
    LOHO_LOHO_ROOMS_NORTHWEST = 3,
    LOHO_LOHO_ROOMS_SOUTHWEST = 4,
    LOHO_LOHO_ROOMS_EAST      = 5,
    LOHO_LOHO_ROOMS_SOUTH_A   = 6,
    LOHO_WORLD_MAP            = 7,
};

// SceneIdLoho's exits that no entrance shares a number with.
enum
{
    LOHO_TO_LOHO_ROOMS_SOUTH_B = 8,
    LOHO_TO_LOHO_ROOMS_SOUTH_C = 9,
};

// SceneIdLohoRooms's doors and entrances: a door's one number names both ways.
enum
{
    LOHO_ROOMS_LOHO_NORTHEAST = 1,
    LOHO_ROOMS_LOHO_WEST      = 2,
    LOHO_ROOMS_LOHO_NORTHWEST = 3,
    LOHO_ROOMS_LOHO_SOUTHWEST = 4,
    LOHO_ROOMS_LOHO_EAST      = 5,
    LOHO_ROOMS_LOHO_SOUTH     = 6,
};

// SceneIdNorthernReaches's doors and entrances: a door's one number names both
// ways.
enum
{
    NORTHERN_REACHES_WORLD_MAP_SOUTH = 1,
    NORTHERN_REACHES_WORLD_MAP_NORTH = 4,
};

// SceneIdProxSouthGate's doors and entrances: a door's one number names both
// ways.
enum
{
    PROX_SOUTH_GATE_WORLD_MAP = 1,
    PROX_SOUTH_GATE_PROX      = 2,
};

// SceneIdProxSouthGate's exits that no entrance shares a number with.
enum
{
    PROX_SOUTH_GATE_TO_STAFF_CREDIT = 3,
};

// SceneIdProx's doors and entrances: a door's one number names both ways.
enum
{
    PROX_PROX_SOUTH_GATE       = 1,
    PROX_PROX_HOUSES_SOUTHWEST = 2,
    PROX_PROX_HOUSES_SOUTH     = 3,
    PROX_PROX_HOUSES_EAST_A    = 4,
    PROX_PROX_HOUSES_WEST      = 5,
    PROX_PROX_HOUSES_NORTHWEST = 6,
    PROX_PROX_HOUSES_EAST_B    = 7,
    PROX_PROX_SANCTUM          = 8,
    PROX_PROX_NORTH_EAST       = 9,
    PROX_PROX_CAVE_HOMES       = 10,
    PROX_PROX_NORTH_WEST       = 11,
};

// SceneIdProxNorth's doors and entrances: a door's one number names both ways.
enum
{
    PROX_NORTH_PROX_WEST   = 1,
    PROX_NORTH_PROX_EAST   = 2,
    PROX_NORTH_WORLD_MAP   = 3,
    PROX_NORTH_PROX_HOUSES = 4,
};

// SceneIdProxHouses's doors and entrances: a door's one number names both ways.
enum
{
    PROX_HOUSES_PROX_SOUTH            = 1,
    PROX_HOUSES_PROX_EAST_B           = 2,
    PROX_HOUSES_PROX_CAVE_HOMES_NORTH = 3,
    PROX_HOUSES_PROX_WEST             = 4,
    PROX_HOUSES_PROX_NORTHWEST        = 5,
    PROX_HOUSES_PROX_CAVE_HOMES_WEST  = 6,
    PROX_HOUSES_PROX_NORTH            = 7,
    PROX_HOUSES_PROX_SOUTHWEST        = 8,
    PROX_HOUSES_PROX_CAVE_HOMES_SOUTH = 9,
    PROX_HOUSES_PROX_EAST_A           = 10,
    PROX_HOUSES_FROM_MARS_LIGHTHOUSE_AERIE =
        20, // Once the Mars beacon is lit: Puelle and the elder thank Felix,
            // Isaac and Kraden for it.
};

// SceneIdProxCaveHomes's doors and entrances: a door's one number names both
// ways.
enum
{
    PROX_CAVE_HOMES_PROX_HOUSES_NORTH = 6,
    PROX_CAVE_HOMES_PROX_HOUSES_WEST  = 7,
    PROX_CAVE_HOMES_PROX_HOUSES_SOUTH = 8,
    PROX_CAVE_HOMES_PROX              = 9,
};

// SceneIdProxSanctum's doors and entrances: a door's one number names both
// ways.
enum
{
    PROX_SANCTUM_PROX = 7,
};

#endif
