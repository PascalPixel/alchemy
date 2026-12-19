#ifndef ALCHEMY_SCENE_EXITS_KALAY_H
#define ALCHEMY_SCENE_EXITS_KALAY_H

// SceneIdKalay's doors and entrances: a door's one number names both ways.
enum
{
    KALAY_HOUSE_NORTHWEST            = 1,
    KALAY_HOUSE_NORTHEAST_UPPER      = 2,
    KALAY_HOUSE_NORTHEAST_LOWER      = 3,
    KALAY_HOUSE_SOUTHEAST            = 4,
    KALAY_WEAPON_SHOP                = 5,
    KALAY_ARMOR_SHOP                 = 6,
    KALAY_INN                        = 7,
    KALAY_KALAY_SANCTUM              = 8,
    KALAY_WORLD_MAP                  = 9,
    KALAY_FROM_WORLD_MAP_WEST_UNUSED = 10, // no exit leads here
    KALAY_HAMMET_PALACE_GROUNDS      = 11,
    KALAY_WEAPON_SHOP_COUNTER        = 12,
    KALAY_ARMOR_SHOP_COUNTER         = 13,
    KALAY_KALAY_TUNNEL_TREASURE_ROOM = 14,
};

// SceneIdKalay's exits that no entrance shares a number with.
enum
{
    KALAY_TO_WORLD_MAP_WEST = 10,
};

// SceneIdStuccoRoomsA's doors and entrances: a door's one number names both
// ways.
enum
{
    STUCCO_ROOMS_A_HOUSE_NORTHWEST                  = 1,
    STUCCO_ROOMS_A_HOUSE_NORTHEAST_UPPER            = 2,
    STUCCO_ROOMS_A_HOUSE_NORTHEAST_LOWER            = 3,
    STUCCO_ROOMS_A_HOUSE_SOUTHEAST                  = 4,
    STUCCO_ROOMS_A_WEAPON_SHOP_COUNTER              = 5,
    STUCCO_ROOMS_A_WEAPON_SHOP                      = 6,
    STUCCO_ROOMS_A_ARMOR_SHOP                       = 7,
    STUCCO_ROOMS_A_ARMOR_SHOP_COUNTER               = 8,
    STUCCO_ROOMS_A_INN_INN_PASSAGE                  = 9,
    STUCCO_ROOMS_A_INN                              = 10,
    STUCCO_ROOMS_A_INN_PASSAGE_INN                  = 11,
    STUCCO_ROOMS_A_INN_PASSAGE_GUEST_ROOM_NORTHWEST = 12,
    STUCCO_ROOMS_A_INN_PASSAGE_GUEST_ROOM_NORTHEAST = 13,
    STUCCO_ROOMS_A_INN_PASSAGE_GUEST_ROOM_SOUTHWEST = 14,
    STUCCO_ROOMS_A_INN_PASSAGE_GUEST_ROOM_SOUTHEAST = 15,
    STUCCO_ROOMS_A_GUEST_ROOM_SOUTHEAST_INN_PASSAGE = 16,
    STUCCO_ROOMS_A_GUEST_ROOM_NORTHWEST_INN_PASSAGE = 17,
    STUCCO_ROOMS_A_GUEST_ROOM_NORTHEAST_INN_PASSAGE = 18,
    STUCCO_ROOMS_A_GUEST_ROOM_SOUTHWEST_INN_PASSAGE = 19,
};

// SceneIdStuccoRoomsA's exits that no entrance shares a number with.
enum
{
    STUCCO_ROOMS_A_HOUSE_NORTHWEST_TO_KALAY       = 1,
    STUCCO_ROOMS_A_HOUSE_NORTHEAST_UPPER_TO_KALAY = 2,
    STUCCO_ROOMS_A_HOUSE_NORTHEAST_LOWER_TO_KALAY = 3,
    STUCCO_ROOMS_A_HOUSE_SOUTHEAST_TO_KALAY       = 4,
    STUCCO_ROOMS_A_WEAPON_SHOP_COUNTER_TO_KALAY   = 5,
    STUCCO_ROOMS_A_WEAPON_SHOP_TO_KALAY           = 6,
    STUCCO_ROOMS_A_ARMOR_SHOP_TO_KALAY            = 7,
    STUCCO_ROOMS_A_ARMOR_SHOP_COUNTER_TO_KALAY    = 8,
    STUCCO_ROOMS_A_INN_TO_KALAY                   = 10,
};

// SceneIdKalaySanctum's doors and entrances: a door's one number names both
// ways.
enum
{
    KALAY_SANCTUM_KALAY = 1,
    KALAY_SANCTUM_AFTER_DEFEAT =
        2, // Behind the counter, where a party defeated in Kalay wakes (its
           // return point in field/return_rules.s).
};

// SceneIdHammetPalaceGrounds's doors and entrances: a door's one number names
// both ways.
enum
{
    HAMMET_PALACE_GROUNDS_KALAY         = 1,
    HAMMET_PALACE_GROUNDS_HAMMET_PALACE = 2,
};

// SceneIdHammetPalaceGrounds's exits that no entrance shares a number with.
enum
{
    HAMMET_PALACE_GROUNDS_TO_HAMMET_PALACE_LAYANAS_ROOM = 5,
};

// SceneIdHammetPalace's doors and entrances: a door's one number names both
// ways.
enum
{
    HAMMET_PALACE_HAMMET_PALACE_GROUNDS                   = 1,
    HAMMET_PALACE_ENTRANCE_ROOM_WEST_WING                 = 2,
    HAMMET_PALACE_ENTRANCE_ROOM_EAST_WING                 = 3,
    HAMMET_PALACE_ENTRANCE_ROOM_LAYANAS_ROOM              = 4,
    HAMMET_PALACE_ENTRANCE_ROOM_LANDING                   = 5,
    HAMMET_PALACE_WEST_WING_ENTRANCE_ROOM                 = 6,
    HAMMET_PALACE_EAST_WING_ENTRANCE_ROOM                 = 7,
    HAMMET_PALACE_EAST_WING_PASSAGE_DOOR                  = 8,
    HAMMET_PALACE_LAYANAS_ROOM_ENTRANCE_ROOM              = 9,
    HAMMET_PALACE_PASSAGE_DOOR_EAST_WING                  = 10,
    HAMMET_PALACE_KALAY_TUNNEL_TREASURE_ROOM              = 11,
    HAMMET_PALACE_BEDROOM_LANDING                         = 12,
    HAMMET_PALACE_LANDING_ENTRANCE_ROOM                   = 13,
    HAMMET_PALACE_LANDING_BEDROOM                         = 14,
    HAMMET_PALACE_LAYANAS_ROOM_FROM_HAMMET_PALACE_GROUNDS = 20,
};

// SceneIdKalayTunnelEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    KALAY_TUNNEL_ENTRANCE_KALAY_TUNNEL_CAVE = 1,
    KALAY_TUNNEL_ENTRANCE_WORLD_MAP_NORTH   = 2,
    KALAY_TUNNEL_ENTRANCE_WORLD_MAP_SOUTH   = 10,
};

// SceneIdKalayTunnelCave's doors and entrances: a door's one number names both
// ways.
enum
{
    KALAY_TUNNEL_CAVE_KALAY_TUNNEL_PASSAGE  = 1,
    KALAY_TUNNEL_CAVE_KALAY_TUNNEL_ENTRANCE = 2,
};

// SceneIdKalayTunnelPassage's doors and entrances: a door's one number names
// both ways.
enum
{
    KALAY_TUNNEL_PASSAGE_KALAY_TUNNEL_TREASURE_ROOM_WEST = 1,
    KALAY_TUNNEL_PASSAGE_KALAY_TUNNEL_TREASURE_ROOM_EAST = 2,
    KALAY_TUNNEL_PASSAGE_LONG_PATH_NORTHEAST_ROOM        = 3,
    KALAY_TUNNEL_PASSAGE_NORTHEAST_ROOM_LONG_PATH        = 4,
    KALAY_TUNNEL_PASSAGE_KALAY_TUNNEL_CAVE               = 5,
};

// SceneIdKalayTunnelTreasureRoom's doors and entrances: a door's one number
// names both ways.
enum
{
    KALAY_TUNNEL_TREASURE_ROOM_HAMMET_PALACE             = 1,
    KALAY_TUNNEL_TREASURE_ROOM_KALAY_TUNNEL_PASSAGE_WEST = 2,
    KALAY_TUNNEL_TREASURE_ROOM_KALAY_TUNNEL_PASSAGE_EAST = 3,
    KALAY_TUNNEL_TREASURE_ROOM_KALAY                     = 4,
};

#endif
