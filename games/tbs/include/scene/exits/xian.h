#ifndef ALCHEMY_SCENE_EXITS_XIAN_H
#define ALCHEMY_SCENE_EXITS_XIAN_H

// SceneIdXian's doors and entrances: a door's one number names both ways.
enum
{
    XIAN_HOUSE                            = 1,
    XIAN_WEAPON_AND_ARMOR_SHOP            = 5,
    XIAN_FROM_HOUSE_NORTH                 = 6,
    XIAN_FROM_LACQUER_ROOMS_B_EAST        = 7,
    XIAN_FROM_LACQUER_ROOMS_B_SOUTH       = 8,
    XIAN_FROM_LACQUER_ROOMS_B_WEST        = 9,
    XIAN_FROM_LACQUER_ROOMS_A_FEHS_SCHOOL = 10,
    XIAN_FROM_SANCTUM_WEST                = 11,
};

// SceneIdXian's exits that no entrance shares a number with.
enum
{
    XIAN_TO_HOUSE_NORTH                 = 2,
    XIAN_TO_LACQUER_ROOMS_B_EAST        = 3,
    XIAN_TO_INN                         = 4,
    XIAN_TO_SANCTUM                     = 6,
    XIAN_TO_LACQUER_ROOMS_A_FEHS_SCHOOL = 7,
    XIAN_TO_WORLD_MAP                   = 8,
};

// SceneIdLacquerRoomsB's doors and entrances: a door's one number names both
// ways.
enum
{
    LACQUER_ROOMS_B_HOUSE =
        1, // The room behind Xian's house door; through XIAN_HOUSE.
    LACQUER_ROOMS_B_HOUSE_NORTH =
        2, // The room holds the hsus house; through XIAN_TO_HOUSE_NORTH.
    LACQUER_ROOMS_B_XIAN_EAST = 3,
    LACQUER_ROOMS_B_INN_SOUTH =
        4, // The room holds the inn; through XIAN_TO_INN.
    LACQUER_ROOMS_B_INN_GUEST_ROOMS_INN = 5,
    LACQUER_ROOMS_B_WEAPON_AND_ARMOR_SHOP =
        6, // Through XIAN_WEAPON_AND_ARMOR_SHOP.
    LACQUER_ROOMS_B_INN_INN_GUEST_ROOMS = 7, // The room holds the inn.
    LACQUER_ROOMS_B_LACQUER_ROOMS_A_FEHS_SCHOOL =
        8, // The room behind LacquerRoomsA's house door; through
    // LACQUER_ROOMS_A_FEHS_SCHOOL_HOUSE.
};

// SceneIdLacquerRoomsB's exits that no entrance shares a number with.
enum
{
    LACQUER_ROOMS_B_WEAPON_AND_ARMOR_SHOP_TO_XIAN = 1,
    LACQUER_ROOMS_B_HOUSE_NORTH_TO_XIAN           = 2,
    LACQUER_ROOMS_B_TO_XIAN_SOUTH                 = 4,
    LACQUER_ROOMS_B_TO_XIAN_WEST                  = 6,
};

#endif
