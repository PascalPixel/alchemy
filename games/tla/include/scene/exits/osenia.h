#ifndef ALCHEMY_SCENE_EXITS_OSENIA_H
#define ALCHEMY_SCENE_EXITS_OSENIA_H

// SceneIdOseniaCliffs's doors and entrances: a door's one number names both
// ways.
enum
{
    OSENIA_CLIFFS_WORLD_MAP_WEST = 1,
    OSENIA_CLIFFS_WORLD_MAP_EAST = 2,
};

// SceneIdMikasalla's doors and entrances: a door's one number names both ways.
enum
{
    MIKASALLA_MIKASALLA_ROOMS_HOUSES_NORTHEAST = 1,
    MIKASALLA_MIKASALLA_ROOMS_HOUSES_NORTHWEST = 2,
    MIKASALLA_MIKASALLA_ROOMS_HOUSES_EAST      = 3,
    MIKASALLA_MIKASALLA_ROOMS_HOUSES_SOUTHWEST = 4,
    MIKASALLA_MIKASALLA_ROOMS_SANCTUM          = 5,
    MIKASALLA_WORLD_MAP                        = 6,
    MIKASALLA_MIKASALLA_NORTH_NORTH            = 11,
    MIKASALLA_MIKASALLA_NORTH_SOUTH            = 12,
};

// SceneIdMikasallaNorth's doors and entrances: a door's one number names both
// ways.
enum
{
    MIKASALLA_NORTH_MIKASALLA_SOUTH = 1,
    MIKASALLA_NORTH_MIKASALLA_NORTH = 4,
};

// SceneIdMikasallaRoomsHouses's doors and entrances: a door's one number names
// both ways.
enum
{
    MIKASALLA_ROOMS_HOUSES_MIKASALLA_NORTHEAST = 1,
    MIKASALLA_ROOMS_HOUSES_MIKASALLA_NORTHWEST = 2,
    MIKASALLA_ROOMS_HOUSES_MIKASALLA_EAST      = 3,
    MIKASALLA_ROOMS_HOUSES_MIKASALLA_SOUTHWEST = 4,
    MIKASALLA_ROOMS_HOUSES_EAST_TUNDARIA_ISLET = 5,
};

// SceneIdMikasallaRoomsSanctum's doors and entrances: a door's one number names
// both ways.
enum
{
    MIKASALLA_ROOMS_SANCTUM_MIKASALLA      = 1,
    MIKASALLA_ROOMS_SANCTUM_YALLAM         = 4,
    MIKASALLA_ROOMS_SANCTUM_APOJII_ISLANDS = 5,
};

// SceneIdGaroh's doors and entrances: a door's one number names both ways.
enum
{
    GAROH_GAROH_ROOMS_HOUSES_SOUTH     = 1,
    GAROH_GAROH_ROOMS_SHOP             = 2,
    GAROH_GAROH_ROOMS_HOUSES_NORTHWEST = 3,
    GAROH_GAROH_ROOMS_HOUSES_SOUTHWEST = 4,
    GAROH_GAROH_ROOMS_HOUSES_SOUTHEAST = 5,
    GAROH_GAROH_ROOMS_SANCTUM          = 6,
    GAROH_GAROH_TUNNELS_NORTHEAST      = 7,
    GAROH_GAROH_TUNNELS_WEST           = 8,
    GAROH_GAROH_TUNNELS_SOUTH          = 9,
    GAROH_GAROH_PATH_EAST              = 10,
    GAROH_GAROH_PATH_WEST              = 11,
    GAROH_GAROH_WEREWOLF_CAVE          = 12,
};

// SceneIdGarohPath's doors and entrances: a door's one number names both ways.
enum
{
    GAROH_PATH_GAROH_ENTRANCE = 1,
    GAROH_PATH_GAROH_EAST     = 2,
    GAROH_PATH_GAROH_WEST     = 3,
};

// SceneIdGarohEntrance's doors and entrances: a door's one number names both
// ways.
enum
{
    GAROH_ENTRANCE_WORLD_MAP  = 1,
    GAROH_ENTRANCE_GAROH_PATH = 2,
};

// SceneIdGarohTunnels's doors and entrances: a door's one number names both
// ways.
enum
{
    GAROH_TUNNELS_GAROH_WEST              = 1,
    GAROH_TUNNELS_GAROH_NORTHEAST         = 4,
    GAROH_TUNNELS_GAROH_ROOMS_SHOP_WEST   = 5,
    GAROH_TUNNELS_GAROH_ROOMS_SHOP_EAST   = 6,
    GAROH_TUNNELS_GAROH_ROOMS_HOUSES_EAST = 7,
    GAROH_TUNNELS_GAROH_ROOMS_HOUSES_WEST = 8,
    GAROH_TUNNELS_GAROH_SOUTH             = 11,
};

// SceneIdGarohWerewolfCave's doors and entrances: a door's one number names
// both ways.
enum
{
    GAROH_WEREWOLF_CAVE_GAROH = 1,
};

// SceneIdGarohWerewolfCave's exits that no entrance shares a number with.
enum
{
    GAROH_WEREWOLF_CAVE_TO_GAROH_ROOMS_HOUSES = 11,
};

// SceneIdGarohRoomsHouses's doors and entrances: a door's one number names both
// ways.
enum
{
    GAROH_ROOMS_HOUSES_GAROH_SOUTH              = 1,
    GAROH_ROOMS_HOUSES_GAROH_NORTHWEST          = 3,
    GAROH_ROOMS_HOUSES_GAROH_SOUTHWEST          = 4,
    GAROH_ROOMS_HOUSES_GAROH_SOUTHEAST          = 5,
    GAROH_ROOMS_HOUSES_GAROH_TUNNELS_EAST       = 6,
    GAROH_ROOMS_HOUSES_GAROH_TUNNELS_WEST       = 7,
    GAROH_ROOMS_HOUSES_FROM_GAROH_WEREWOLF_CAVE = 99,
};

// SceneIdGarohRoomsShop's doors and entrances: a door's one number names both
// ways.
enum
{
    GAROH_ROOMS_SHOP_GAROH_TUNNELS_WEST = 3,
    GAROH_ROOMS_SHOP_GAROH              = 4,
    GAROH_ROOMS_SHOP_GAROH_TUNNELS_EAST = 5,
};

// SceneIdGarohRoomsSanctum's doors and entrances: a door's one number names
// both ways.
enum
{
    GAROH_ROOMS_SANCTUM_GAROH = 2,
};

#endif
