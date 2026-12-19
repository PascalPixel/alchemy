#ifndef ALCHEMY_SCENE_EXITS_LALIVERO_H
#define ALCHEMY_SCENE_EXITS_LALIVERO_H

// SceneIdLalivero's doors and entrances: a door's one number names both ways.
enum
{
    LALIVERO_TIMBER_ROOMS_C_NORTHWEST      = 1,
    LALIVERO_TIMBER_ROOMS_B_WEST           = 2,
    LALIVERO_TIMBER_ROOMS_C_NORTHEAST      = 3,
    LALIVERO_TIMBER_ROOMS_B_NORTHWEST      = 4,
    LALIVERO_TIMBER_ROOMS_B_NORTH          = 5,
    LALIVERO_TIMBER_ROOMS_B_NORTHEAST      = 6,
    LALIVERO_TIMBER_ROOMS_C_SOUTHWEST      = 7,
    LALIVERO_TIMBER_ROOMS_C_SOUTH          = 8,
    LALIVERO_TIMBER_ROOMS_B_SOUTH          = 9,
    LALIVERO_TIMBER_ROOMS_B_SOUTHEAST      = 10,
    LALIVERO_TIMBER_ROOMS_B_EAST_SOUTHEAST = 11,
    LALIVERO_WORLD_MAP_EAST                = 20,
    LALIVERO_WORLD_MAP_WEST                = 21,
};

// SceneIdTimberRoomsB's doors and entrances: a door's one number names both
// ways.
enum
{
    TIMBER_ROOMS_B_LALIVERO_WEST                            = 1,
    TIMBER_ROOMS_B_LALIVERO_SOUTHEAST                       = 2,
    TIMBER_ROOMS_B_ITEM_SHOP_UPSTAIRS_ITEM_SHOP             = 3,
    TIMBER_ROOMS_B_LALIVERO_NORTH                           = 4,
    TIMBER_ROOMS_B_ITEM_SHOP_ITEM_SHOP_UPSTAIRS             = 5,
    TIMBER_ROOMS_B_LALIVERO_NORTHWEST                       = 6,
    TIMBER_ROOMS_B_NORTHWEST_HOUSE_NORTHWEST_HOUSE_UPSTAIRS = 7,
    TIMBER_ROOMS_B_NORTHWEST_HOUSE_UPSTAIRS_NORTHWEST_HOUSE = 8,
    TIMBER_ROOMS_B_LALIVERO_SOUTH                           = 9,
    TIMBER_ROOMS_B_LALIVERO_EAST_SOUTHEAST                  = 10,
    TIMBER_ROOMS_B_LALIVERO_NORTHEAST                       = 11,
    TIMBER_ROOMS_B_SANCTUM =
        12, // stepping in makes the sanctum where a defeated party wakes
};

// SceneIdTimberRoomsC's doors and entrances: a door's one number names both
// ways.
enum
{
    TIMBER_ROOMS_C_LALIVERO_SOUTHWEST           = 21,
    TIMBER_ROOMS_C_LALIVERO_SOUTH               = 22,
    TIMBER_ROOMS_C_LALIVERO_NORTHEAST           = 23,
    TIMBER_ROOMS_C_INN_INN_UPSTAIRS             = 24,
    TIMBER_ROOMS_C_INN_UPSTAIRS_INN             = 25,
    TIMBER_ROOMS_C_INN_UPSTAIRS_GUEST_ROOM_WEST = 26,
    TIMBER_ROOMS_C_INN_UPSTAIRS_GUEST_ROOM_EAST = 27,
    TIMBER_ROOMS_C_GUEST_ROOM_WEST_INN_UPSTAIRS = 28,
    TIMBER_ROOMS_C_GUEST_ROOM_EAST_INN_UPSTAIRS = 29,
    TIMBER_ROOMS_C_LALIVERO_NORTHWEST           = 30,
    TIMBER_ROOMS_C_LEMURIAN_SHIP                = 31,
    TIMBER_ROOMS_C_FROM_VENUS_LIGHTHOUSE_AERIE =
        99, // back from Venus Lighthouse, the party is led straight to Faran
};

// SceneIdLemurianShip's doors and entrances: a door's one number names both
// ways.
enum
{
    LEMURIAN_SHIP_TIMBER_ROOMS_C = 1,
    LEMURIAN_SHIP_WITH_BLACK_ORB =
        99, // In no table row and led to by no exit: only the debug scene
            // selector, which exits to any entrance from 0 to 99, reaches it.
            // Arriving by it hands the leader the Black Orb.
};

#endif
