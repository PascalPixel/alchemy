#ifndef ALCHEMY_SCENE_EXITS_TOLBI_H
#define ALCHEMY_SCENE_EXITS_TOLBI_H

// SceneIdTolbi's doors and entrances: a door's one number names both ways.
enum
{
    TOLBI_FROM_WORLD_MAP             = 1,
    TOLBI_FROM_HOUSE_NORTHWEST       = 2,
    TOLBI_FROM_HOUSE_NORTH           = 3,
    TOLBI_FROM_INN                   = 4,
    TOLBI_FROM_LUCKY_WHEELS          = 5,
    TOLBI_FROM_HOUSE_EAST            = 6,
    TOLBI_FROM_HOUSE_SOUTHEAST       = 7,
    TOLBI_FROM_WEAPON_AND_ARMOR_SHOP = 8,
    TOLBI_FROM_HOUSE_SOUTHWEST       = 9,
    TOLBI_FROM_SANCTUM               = 10,
    TOLBI_FROM_BABI_PALACE_ENTRANCE  = 11,
    TOLBI_FROM_COLOSSEUM_ENTRANCE    = 12,
    TOLBI_LUCKY_DICE                 = 13,
    TOLBI_FROM_TOLBI_SPRING          = 20,
    TOLBI_DEBUG_BY_SPROUT =
        30, // Beside the sprout on the town's east side, facing north. No exit
            // leads to it: only the debug scene selector, which exits to any
            // entrance from 0 to 99, reaches it.
};

// SceneIdTolbi's exits that no entrance shares a number with.
enum
{
    TOLBI_TO_HOUSE_NORTHWEST       = 1,
    TOLBI_TO_HOUSE_NORTH           = 2,
    TOLBI_TO_INN                   = 3,
    TOLBI_TO_LUCKY_WHEELS          = 4,
    TOLBI_TO_HOUSE_EAST            = 5,
    TOLBI_TO_HOUSE_SOUTHEAST       = 6,
    TOLBI_TO_WEAPON_AND_ARMOR_SHOP = 7,
    TOLBI_TO_HOUSE_SOUTHWEST       = 8,
    TOLBI_TO_SANCTUM               = 9,
    TOLBI_TO_BABI_PALACE_ENTRANCE  = 10,
    TOLBI_TO_COLOSSEUM_ENTRANCE    = 11,
    TOLBI_TO_WORLD_MAP             = 12,
    TOLBI_TO_TOLBI_SPRING          = 30,
};

// SceneIdStuccoRoomsB's doors and entrances: a door's one number names both
// ways.
enum
{
    STUCCO_ROOMS_B_HOUSE_EAST  = 1, // The room behind Tolbi's house east door;
                                    // through TOLBI_TO_HOUSE_EAST.
    STUCCO_ROOMS_B_HOUSE_NORTH = 2, // The room behind Tolbi's house north door;
                                    // through TOLBI_TO_HOUSE_NORTH.
    STUCCO_ROOMS_B_HOUSE_SOUTHEAST =
        3, // The room behind Tolbi's house southeast door; through
           // TOLBI_TO_HOUSE_SOUTHEAST.
    STUCCO_ROOMS_B_HOUSE_NORTHWEST =
        4, // The room behind Tolbi's house northwest door; through
           // TOLBI_TO_HOUSE_NORTHWEST.
    STUCCO_ROOMS_B_HOUSE_SOUTHWEST =
        5, // The room behind Tolbi's house southwest door; through
           // TOLBI_TO_HOUSE_SOUTHWEST.
    STUCCO_ROOMS_B_WEAPON_AND_ARMOR_SHOP =
        6, // Through TOLBI_TO_WEAPON_AND_ARMOR_SHOP.
    STUCCO_ROOMS_B_SANCTUM =
        8, // The room behind Tolbi's sanctum door; the room holds the sanctum;
           // through TOLBI_TO_SANCTUM.
    // The room behind Tolbi's inn door; through TOLBI_TO_INN.
    STUCCO_ROOMS_B_INN                              = 9,
    STUCCO_ROOMS_B_INN_INN_PASSAGE                  = 10,
    STUCCO_ROOMS_B_INN_PASSAGE_INN                  = 11,
    STUCCO_ROOMS_B_INN_PASSAGE_GUEST_ROOM_SOUTHWEST = 12,
    STUCCO_ROOMS_B_INN_PASSAGE_GUEST_ROOM_SOUTHEAST = 13,
    STUCCO_ROOMS_B_INN_PASSAGE_GUEST_ROOM_NORTHWEST = 14,
    STUCCO_ROOMS_B_INN_PASSAGE_GUEST_ROOM_NORTHEAST = 15,
    STUCCO_ROOMS_B_GUEST_ROOM_SOUTHEAST_INN_PASSAGE = 16,
    STUCCO_ROOMS_B_GUEST_ROOM_SOUTHWEST_INN_PASSAGE = 17,
    STUCCO_ROOMS_B_GUEST_ROOM_NORTHWEST_INN_PASSAGE = 18,
    STUCCO_ROOMS_B_GUEST_ROOM_NORTHEAST_INN_PASSAGE = 19,
    STUCCO_ROOMS_B_SANCTUM_NORTH = 30, // The room holds the sanctum.
};

// SceneIdStuccoRoomsB's exits that no entrance shares a number with.
enum
{
    STUCCO_ROOMS_B_HOUSE_NORTHWEST_TO_TOLBI       = 1,
    STUCCO_ROOMS_B_HOUSE_NORTH_TO_TOLBI           = 2,
    STUCCO_ROOMS_B_INN_TO_TOLBI                   = 3,
    // No cell leads to it; it puts the party outside the Lucky Wheels door.
    STUCCO_ROOMS_B_UNUSED_TO_TOLBI                = 4,
    STUCCO_ROOMS_B_HOUSE_EAST_TO_TOLBI            = 5,
    STUCCO_ROOMS_B_HOUSE_SOUTHEAST_TO_TOLBI       = 6,
    STUCCO_ROOMS_B_WEAPON_AND_ARMOR_SHOP_TO_TOLBI = 7,
    STUCCO_ROOMS_B_HOUSE_SOUTHWEST_TO_TOLBI       = 8,
    STUCCO_ROOMS_B_SANCTUM_TO_TOLBI               = 9,
};

// SceneIdStuccoRoomsC's doors and entrances: a door's one number names both
// ways.
enum
{
    STUCCO_ROOMS_C_LUCKY_DICE_FROM_TOLBI   = 10,
    STUCCO_ROOMS_C_LUCKY_WHEELS_FROM_TOLBI = 11,
    STUCCO_ROOMS_C_AFTER_OFFER_LUCKY_WHEELS =
        12, // scStuccoRoomsCOfferLuckyWheels
    STUCCO_ROOMS_C_AFTER_OFFER_LUCKY_DICE = 13, // scStuccoRoomsCOfferLuckyDice
};

// SceneIdStuccoRoomsC's exits that no entrance shares a number with.
enum
{
    STUCCO_ROOMS_C_LUCKY_DICE_TO_TOLBI   = 1,
    STUCCO_ROOMS_C_LUCKY_WHEELS_TO_TOLBI = 2,
};

// SceneIdBabiPalace's doors and entrances: a door's one number names both ways.
enum
{
    BABI_PALACE_BABI_PALACE_ENTRANCE          = 1,
    BABI_PALACE_STATUE_ROOM_CARPET_ROOM_WEST  = 2,
    BABI_PALACE_STATUE_ROOM_CARPET_ROOM_EAST  = 3,
    BABI_PALACE_STATUE_ROOM_WEST_STEPS        = 4,
    BABI_PALACE_STATUE_ROOM_EAST_STEPS        = 5,
    BABI_PALACE_STATUE_ROOM_BIG_BEDROOM_WEST  = 6,
    BABI_PALACE_STATUE_ROOM_BIG_BEDROOM_EAST  = 7,
    BABI_PALACE_BIG_BEDROOM_STATUE_ROOM_WEST  = 8,
    BABI_PALACE_BIG_BEDROOM_STATUE_ROOM_EAST  = 9,
    BABI_PALACE_SCHOLARS_LANDING_CARPET_ROOM  = 10,
    BABI_PALACE_COTTAGE_ROOMS_B               = 11,
    BABI_PALACE_TUNNEL_LANDING_CARPET_ROOM    = 12,
    BABI_PALACE_COLOSSEUM_TUNNEL              = 13,
    BABI_PALACE_BEDROOM_LANDING_MEETING_ROOM  = 16,
    BABI_PALACE_BEDROOM_LANDING_BABIS_BEDROOM = 17,
    BABI_PALACE_BABIS_BEDROOM_BEDROOM_LANDING = 18,
    BABI_PALACE_WEST_STEPS_STATUE_ROOM        = 20,
    BABI_PALACE_WEST_STEPS_WEST_ROUND_ROOM    = 21,
    BABI_PALACE_EAST_STEPS_STATUE_ROOM        = 22,
    BABI_PALACE_EAST_STEPS_EAST_ROUND_ROOM    = 23,
    BABI_PALACE_CARPET_ROOM_STATUE_ROOM_WEST  = 24,
    BABI_PALACE_CARPET_ROOM_STATUE_ROOM_EAST  = 25,
    BABI_PALACE_CARPET_ROOM_SCHOLARS_LANDING  = 26,
    BABI_PALACE_CARPET_ROOM_TUNNEL_LANDING    = 27,
    BABI_PALACE_CARPET_ROOM_NORTH_ROUND_ROOM  = 28,
    BABI_PALACE_CARPET_ROOM_SHEBAS_LANDING    = 29,
    BABI_PALACE_CARPET_ROOM_OVEN_ROOM         = 30,
    BABI_PALACE_CARPET_ROOM_SOLDIERS_ROOM     = 31,
    BABI_PALACE_CARPET_ROOM_MEETING_ROOM      = 32,
    BABI_PALACE_MEETING_ROOM_CARPET_ROOM      = 33,
    BABI_PALACE_MEETING_ROOM_BEDROOM_LANDING  = 34,
    BABI_PALACE_OVEN_ROOM_CARPET_ROOM         = 35,
    BABI_PALACE_SOLDIERS_ROOM_CARPET_ROOM     = 36,
    BABI_PALACE_WEST_ROUND_ROOM_WEST_STEPS    = 40,
    BABI_PALACE_EAST_ROUND_ROOM_EAST_STEPS    = 41,
    BABI_PALACE_NORTH_ROUND_ROOM_CARPET_ROOM  = 42,
    BABI_PALACE_SHEBAS_LANDING_CARPET_ROOM    = 43,
    BABI_PALACE_SHEBAS_LANDING_SHEBAS_ROOM    = 44,
    BABI_PALACE_SHEBAS_ROOM_SHEBAS_LANDING    = 45,
    BABI_PALACE_AFTER_BABI_SAVED =
        90, // In no table row and led to by no exit or script: only the debug
            // scene selector, which exits to any entrance by number, reaches
            // it. Arriving by it sets FLAG_BABI_SAVED.
    // As BABI_PALACE_AFTER_BABI_SAVED, and it sets FLAG_COLOSSO_OVER as well.
    BABI_PALACE_AFTER_COLOSSO                = 91,
    BABI_PALACE_FROM_COLOSSEUM_AZART_MATCH   = 98,
    BABI_PALACE_FROM_COLOSSEUM_NAVAMPA_MATCH = 99,
};

// SceneIdBabiPalaceEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    BABI_PALACE_ENTRANCE_TOLBI       = 1,
    BABI_PALACE_ENTRANCE_BABI_PALACE = 2,
};

// SceneIdTolbiSpring's doors and entrances: a door's one number names both
// ways.
enum
{
    TOLBI_SPRING_TOLBI = 1,
};

#endif
