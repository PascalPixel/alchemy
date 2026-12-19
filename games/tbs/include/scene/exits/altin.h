#ifndef ALCHEMY_SCENE_EXITS_ALTIN_H
#define ALCHEMY_SCENE_EXITS_ALTIN_H

// SceneIdAltin's doors and entrances: a door's one number names both ways.
enum
{
    ALTIN_WORLD_MAP                    = 1,
    ALTIN_COTTAGE_ROOMS_D_INN          = 2,
    ALTIN_SANCTUM                      = 3,
    ALTIN_COTTAGE_ROOMS_D_EAST_HOUSE   = 4,
    ALTIN_COTTAGE_ROOMS_D_CLIFF_HOUSE  = 5,
    ALTIN_COTTAGE_ROOMS_D_SOUTH_HOUSE  = 6,
    ALTIN_COTTAGE_ROOMS_D_ITEM_SHOP    = 7,
    ALTIN_COTTAGE_ROOMS_D_ARMOR_SHOP   = 8,
    ALTIN_COTTAGE_ROOMS_D_WEAPON_SHOP  = 9,
    ALTIN_ALTIN_PEAK_FIRST_WATER_BEAST = 10,
    ALTIN_ALTIN_PEAK_SOUTH_ENTRANCE    = 11,
    ALTIN_ALTIN_PEAK_JUNCTION          = 12,
    ALTIN_ALTIN_PEAK_SPRITZ            = 13,
};

// SceneIdCottageRoomsD's doors and entrances: a door's one number names both
// ways.
enum
{
    COTTAGE_ROOMS_D_EAST_HOUSE_ALTIN  = 1,
    COTTAGE_ROOMS_D_CLIFF_HOUSE_ALTIN = 2,
    COTTAGE_ROOMS_D_SOUTH_HOUSE_ALTIN = 3,
    COTTAGE_ROOMS_D_WEAPON_SHOP_ALTIN = 4,
    COTTAGE_ROOMS_D_ITEM_SHOP_ALTIN   = 5,
    COTTAGE_ROOMS_D_ARMOR_SHOP_ALTIN  = 6,
    COTTAGE_ROOMS_D_INN_ALTIN         = 7,
    COTTAGE_ROOMS_D_INN_INN_UPSTAIRS  = 8,
    COTTAGE_ROOMS_D_INN_UPSTAIRS_INN  = 9,
};

// SceneIdAltinPeakFirstWaterBeast's doors and entrances: a door's one number
// names both ways.
enum
{
    ALTIN_PEAK_FIRST_WATER_BEAST_ALTIN = 1,
};

// SceneIdAltinPeakRailTunnel's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTIN_PEAK_RAIL_TUNNEL_ALTIN_PEAK_SOUTH_ENTRANCE     = 1,
    ALTIN_PEAK_RAIL_TUNNEL_ALTIN_PEAK_SECOND_WATER_BEAST = 2,
};

// SceneIdAltinPeakSecondWaterBeast's doors and entrances: a door's one number
// names both ways.
enum
{
    ALTIN_PEAK_SECOND_WATER_BEAST_ALTIN_PEAK_RAIL_TUNNEL = 1,
    ALTIN_PEAK_SECOND_WATER_BEAST_LAKE_CHEST_ROOM        = 2,
    ALTIN_PEAK_SECOND_WATER_BEAST_CHEST_ROOM_LAKE        = 3,
};

// SceneIdAltinPeakSouthEntrance's doors and entrances: a door's one number
// names both ways.
enum
{
    ALTIN_PEAK_SOUTH_ENTRANCE_ALTIN                  = 1,
    ALTIN_PEAK_SOUTH_ENTRANCE_TUNNEL_FLOODED_CHAMBER = 2,
    ALTIN_PEAK_SOUTH_ENTRANCE_ALTIN_PEAK_RAIL_TUNNEL = 3,
    ALTIN_PEAK_SOUTH_ENTRANCE_FLOODED_CHAMBER_TUNNEL = 4,
    ALTIN_PEAK_SOUTH_ENTRANCE_ALTIN_PEAK_POOL        = 5,
    ALTIN_PEAK_SOUTH_ENTRANCE_ALPINE_CROSSING_WEST   = 6,
    ALTIN_PEAK_SOUTH_ENTRANCE_ALPINE_CROSSING_EAST   = 7,
};

// SceneIdAltinPeakThirdWaterBeast's doors and entrances: a door's one number
// names both ways.
enum
{
    ALTIN_PEAK_THIRD_WATER_BEAST_ALTIN_PEAK_POOL = 1,
};

// SceneIdAltinPeakPool's doors and entrances: a door's one number names both
// ways.
enum
{
    ALTIN_PEAK_POOL_ALTIN_PEAK_SOUTH_ENTRANCE    = 1,
    ALTIN_PEAK_POOL_NORTH_SOUTHWEST              = 2,
    ALTIN_PEAK_POOL_SOUTHWEST_NORTH              = 3,
    ALTIN_PEAK_POOL_SOUTHWEST_SOUTHEAST          = 4,
    ALTIN_PEAK_POOL_SOUTHEAST_SOUTHWEST          = 5,
    ALTIN_PEAK_POOL_ALTIN_PEAK_THIRD_WATER_BEAST = 6,
};

// SceneIdAltinPeakSpritz's doors and entrances: a door's one number names both
// ways.
enum
{
    ALTIN_PEAK_SPRITZ_ALTIN_PEAK_JUNCTION      = 1,
    ALTIN_PEAK_SPRITZ_ALTIN_PEAK_FALLING_ROCKS = 2,
    ALTIN_PEAK_SPRITZ_ALTIN                    = 3,
};

// SceneIdAltinPeakJunction's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTIN_PEAK_JUNCTION_ALTIN_PEAK_SPRITZ              = 1,
    ALTIN_PEAK_JUNCTION_ALTIN_PEAK_FALLING_ROCKS_NORTH = 2,
    ALTIN_PEAK_JUNCTION_ALTIN_PEAK_WEST_EXIT           = 3,
    ALTIN_PEAK_JUNCTION_ALTIN                          = 4,
    ALTIN_PEAK_JUNCTION_ALTIN_PEAK_FALLING_ROCKS_SOUTH = 5,
};

// SceneIdAltinPeakFallingRocks's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTIN_PEAK_FALLING_ROCKS_ALTIN_PEAK_SPRITZ         = 1,
    ALTIN_PEAK_FALLING_ROCKS_WEST_EAST                 = 2,
    ALTIN_PEAK_FALLING_ROCKS_ALTIN_PEAK_JUNCTION_SOUTH = 3,
    ALTIN_PEAK_FALLING_ROCKS_EAST_WEST                 = 4,
    ALTIN_PEAK_FALLING_ROCKS_ALTIN_PEAK_JUNCTION_NORTH = 5,
    ALTIN_PEAK_FALLING_ROCKS_ALTIN_PEAK_HYDROS_STATUE  = 6,
};

// SceneIdAltinPeakHydrosStatue's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTIN_PEAK_HYDROS_STATUE_ALTIN_PEAK_FALLING_ROCKS = 1,
};

// SceneIdAltinPeakWestExit's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTIN_PEAK_WEST_EXIT_ALTIN_PEAK_JUNCTION = 1,
    ALTIN_PEAK_WEST_EXIT_TUNNEL_CHEST_ROOM   = 2,
    ALTIN_PEAK_WEST_EXIT_CHEST_ROOM_TUNNEL   = 3,
    ALTIN_PEAK_WEST_EXIT_WORLD_MAP           = 4,
};

#endif
