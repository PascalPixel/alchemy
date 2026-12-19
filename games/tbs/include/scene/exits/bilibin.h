#ifndef ALCHEMY_SCENE_EXITS_BILIBIN_H
#define ALCHEMY_SCENE_EXITS_BILIBIN_H

// SceneIdBilibin's doors and entrances: a door's one number names both ways.
enum
{
    BILIBIN_WORLD_MAP             = 1,
    BILIBIN_MCCOY_PALACE_GROUNDS  = 2,
    BILIBIN_INN                   = 3,
    BILIBIN_HOUSE_EAST            = 4,
    BILIBIN_HOUSE_WEST            = 5,
    BILIBIN_HOUSE_NORTH           = 6,
    BILIBIN_ITEM_SHOP             = 7,
    BILIBIN_WEAPON_AND_ARMOR_SHOP = 8,
    BILIBIN_SANCTUM               = 9,
    BILIBIN_BILIBIN_TREASURY_WEST = 10,
    BILIBIN_BILIBIN_TREASURY_EAST = 11,
};

// SceneIdCottageRoomsC's doors and entrances: a door's one number names both
// ways.
enum
{
    // The rooms behind Bilibin's doors, each reached through the exit of its
    // name (COTTAGE_ROOMS_C_HOUSE_EAST through BILIBIN_HOUSE_EAST).
    COTTAGE_ROOMS_C_HOUSE_EAST            = 1,
    COTTAGE_ROOMS_C_HOUSE_WEST            = 2,
    COTTAGE_ROOMS_C_HOUSE_NORTH           = 3,
    COTTAGE_ROOMS_C_WEAPON_AND_ARMOR_SHOP = 4,
    COTTAGE_ROOMS_C_ITEM_SHOP             = 5,
    COTTAGE_ROOMS_C_INN                   = 6,
    COTTAGE_ROOMS_C_INN_UPSTAIRS_INN      = 7,
    COTTAGE_ROOMS_C_INN_INN_UPSTAIRS      = 8,
};

// SceneIdCottageRoomsC's exits that no entrance shares a number with.
enum
{
    COTTAGE_ROOMS_C_HOUSE_EAST_TO_BILIBIN            = 1,
    COTTAGE_ROOMS_C_HOUSE_WEST_TO_BILIBIN            = 2,
    COTTAGE_ROOMS_C_HOUSE_NORTH_TO_BILIBIN           = 3,
    COTTAGE_ROOMS_C_WEAPON_AND_ARMOR_SHOP_TO_BILIBIN = 4,
    COTTAGE_ROOMS_C_ITEM_SHOP_TO_BILIBIN             = 5,
    COTTAGE_ROOMS_C_INN_TO_BILIBIN                   = 6,
};

// SceneIdBilibinTreasury's doors and entrances: a door's one number names both
// ways.
enum
{
    BILIBIN_TREASURY_BILIBIN_SOUTH = 1,
    BILIBIN_TREASURY_LOWER_UPPER   = 2,
    BILIBIN_TREASURY_UPPER_LOWER   = 3,
    BILIBIN_TREASURY_BILIBIN_NORTH = 4,
};

// SceneIdMcCoyPalace's doors and entrances: a door's one number names both
// ways.
enum
{
    MCCOY_PALACE_MCCOY_PALACE_GROUNDS_WEST           = 1,
    MCCOY_PALACE_ENTRANCE_ROOM_SOUTHWEST_LANDING     = 2,
    MCCOY_PALACE_ENTRANCE_ROOM_SOUTHEAST_LANDING     = 3,
    MCCOY_PALACE_ENTRANCE_ROOM_LADY_MCCOYS_ROOM_WEST = 4,
    MCCOY_PALACE_ENTRANCE_ROOM_LADY_MCCOYS_ROOM_EAST = 5,
    MCCOY_PALACE_ENTRANCE_ROOM_TREASURE_ROOM         = 6,
    MCCOY_PALACE_ENTRANCE_ROOM_NORTHWEST_LANDING     = 7,
    MCCOY_PALACE_ENTRANCE_ROOM_NORTHEAST_LANDING     = 8,
    MCCOY_PALACE_ENTRANCE_ROOM_MCCOYS_ROOM           = 9,
    MCCOY_PALACE_LADY_MCCOYS_ROOM_ENTRANCE_ROOM_WEST = 10,
    MCCOY_PALACE_LADY_MCCOYS_ROOM_ENTRANCE_ROOM_EAST = 11,
    MCCOY_PALACE_LADY_MCCOYS_ROOM_WEST_BEDROOM       = 12,
    MCCOY_PALACE_LADY_MCCOYS_ROOM_EAST_BEDROOM       = 13,
    MCCOY_PALACE_SOUTHWEST_LANDING_ENTRANCE_ROOM     = 14,
    MCCOY_PALACE_SOUTHWEST_LANDING_SOUTHWEST_TOWER   = 15,
    MCCOY_PALACE_SOUTHEAST_LANDING_SOUTHEAST_TOWER   = 16,
    MCCOY_PALACE_SOUTHEAST_LANDING_ENTRANCE_ROOM     = 17,
    MCCOY_PALACE_WEST_BEDROOM_LADY_MCCOYS_ROOM       = 18,
    MCCOY_PALACE_EAST_BEDROOM_LADY_MCCOYS_ROOM       = 19,
    MCCOY_PALACE_NORTHEAST_LANDING_ENTRANCE_ROOM     = 20,
    MCCOY_PALACE_NORTHEAST_LANDING_NORTHEAST_TOWER   = 21,
    MCCOY_PALACE_NORTHWEST_LANDING_ENTRANCE_ROOM     = 22,
    MCCOY_PALACE_NORTHWEST_LANDING_NORTHWEST_TOWER   = 23,
    MCCOY_PALACE_NORTHWEST_TOWER_NORTHWEST_LANDING   = 24,
    MCCOY_PALACE_NORTHEAST_TOWER_NORTHEAST_LANDING   = 25,
    MCCOY_PALACE_SOUTHWEST_TOWER_SOUTHWEST_LANDING   = 26,
    MCCOY_PALACE_SOUTHEAST_TOWER_SOUTHEAST_LANDING   = 27,
    MCCOY_PALACE_TREASURE_ROOM_ENTRANCE_ROOM         = 28,
    MCCOY_PALACE_FROM_MCCOY_PALACE_GROUNDS_EAST      = 29,
};

// SceneIdMcCoyPalace's exits that no entrance shares a number with.
enum
{
    MCCOY_PALACE_MCCOYS_ROOM_TO_ENTRANCE_ROOM = 29,
};

// SceneIdMcCoyPalaceGrounds's doors and entrances: a door's one number names
// both ways.
enum
{
    MCCOY_PALACE_GROUNDS_BILIBIN      = 1,
    MCCOY_PALACE_GROUNDS_MCCOY_PALACE = 2,
};

// SceneIdMcCoyPalaceGrounds's exits that no entrance shares a number with.
enum
{
    MCCOY_PALACE_GROUNDS_TO_MCCOY_PALACE_EAST = 10,
};

// SceneIdBilibinBarricade's doors and entrances: a door's one number names both
// ways.
enum
{
    BILIBIN_BARRICADE_FROM_WORLD_MAP_WEST = 1,
    BILIBIN_BARRICADE_FROM_WORLD_MAP_EAST = 2,
};

// SceneIdBilibinBarricade's exits that no entrance shares a number with.
enum
{
    BILIBIN_BARRICADE_TO_WORLD_MAP_EAST = 1,
    BILIBIN_BARRICADE_TO_WORLD_MAP_WEST = 2,
};

// SceneIdBilibinCaveIce's doors and entrances: a door's one number names both
// ways.
enum
{
    BILIBIN_CAVE_ICE_BILIBIN_CAVE_RAPIER_WEST = 1,
    BILIBIN_CAVE_ICE_BILIBIN_CAVE_RAPIER_EAST = 2,
    BILIBIN_CAVE_ICE_WORLD_MAP                = 3,
    BILIBIN_CAVE_ICE_CHESTS                   = 4,
    BILIBIN_CAVE_ICE_CHESTS_BILIBIN_CAVE_ICE  = 5,
};

// SceneIdBilibinCaveRapier's doors and entrances: a door's one number names
// both ways.
enum
{
    BILIBIN_CAVE_RAPIER_BILIBIN_CAVE_ENTRANCE_WEST  = 1,
    BILIBIN_CAVE_RAPIER_BILIBIN_CAVE_ENTRANCE_EAST  = 2,
    BILIBIN_CAVE_RAPIER_BILIBIN_CAVE_ICE_WEST       = 3,
    BILIBIN_CAVE_RAPIER_TORCHES                     = 4,
    BILIBIN_CAVE_RAPIER_BILIBIN_CAVE_ICE_EAST       = 5,
    BILIBIN_CAVE_RAPIER_TORCHES_BILIBIN_CAVE_RAPIER = 6,
};

// SceneIdBilibinCaveEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    BILIBIN_CAVE_ENTRANCE_WORLD_MAP                 = 1,
    BILIBIN_CAVE_ENTRANCE_BILIBIN_CAVE_RAPIER_SOUTH = 2,
    BILIBIN_CAVE_ENTRANCE_BILIBIN_CAVE_RAPIER_NORTH = 3,
};

#endif
