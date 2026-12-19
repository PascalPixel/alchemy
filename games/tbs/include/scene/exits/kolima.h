#ifndef ALCHEMY_SCENE_EXITS_KOLIMA_H
#define ALCHEMY_SCENE_EXITS_KOLIMA_H

// SceneIdKolima's doors and entrances: a door's one number names both ways.
enum
{
    KOLIMA_WORLD_MAP                  = 1,
    KOLIMA_FROM_INN                   = 3,
    KOLIMA_FROM_ITEM_SHOP             = 4,
    KOLIMA_FROM_HOUSE_SOUTH           = 5,
    KOLIMA_FROM_WEAPON_AND_ARMOR_SHOP = 6,
    KOLIMA_FROM_HOUSE_NORTH           = 7,
    KOLIMA_FROM_KOLIMA_TUNNEL         = 8,
};

// SceneIdKolima's exits that no entrance shares a number with.
enum
{
    KOLIMA_TO_WORLD_MAP_EAST        = 2,
    KOLIMA_TO_INN                   = 5,
    KOLIMA_TO_ITEM_SHOP             = 6,
    KOLIMA_TO_HOUSE_SOUTH           = 7,
    KOLIMA_TO_WEAPON_AND_ARMOR_SHOP = 8,
    KOLIMA_TO_HOUSE_NORTH           = 9,
    KOLIMA_TO_KOLIMA_TUNNEL         = 10,
};

// SceneIdLogRoomsC's doors and entrances: a door's one number names both ways.
enum
{
    LOG_ROOMS_C_WEAPON_AND_ARMOR_SHOP_SECOND_FLOOR_WEAPON_AND_ARMOR_SHOP = 1,
    LOG_ROOMS_C_WEAPON_AND_ARMOR_SHOP_SECOND_FLOOR_WEAPON_AND_ARMOR_SHOP_THIRD_FLOOR =
        2,
    LOG_ROOMS_C_ITEM_SHOP_KOLIMA                  = 3,
    LOG_ROOMS_C_INN_KOLIMA                        = 4,
    LOG_ROOMS_C_INN_INN_SECOND_FLOOR              = 5,
    LOG_ROOMS_C_INN_THIRD_FLOOR_INN_SECOND_FLOOR  = 6,
    LOG_ROOMS_C_HOUSE_KOLIMA_SOUTH                = 7,
    LOG_ROOMS_C_HOUSE_KOLIMA_NORTH                = 8,
    LOG_ROOMS_C_FROM_KOLIMA_TUNNEL                = 9,
    LOG_ROOMS_C_WEAPON_AND_ARMOR_SHOP_FROM_KOLIMA = 10,
    LOG_ROOMS_C_WEAPON_AND_ARMOR_SHOP_FROM_WEAPON_AND_ARMOR_SHOP_SECOND_FLOOR =
        11,
    LOG_ROOMS_C_INN_SECOND_FLOOR_FROM_INN             = 12,
    LOG_ROOMS_C_INN_SECOND_FLOOR_FROM_INN_THIRD_FLOOR = 13,
    LOG_ROOMS_C_WEAPON_AND_ARMOR_SHOP_THIRD_FLOOR_FROM_WEAPON_AND_ARMOR_SHOP_SECOND_FLOOR =
        14,
};

// SceneIdLogRoomsC's exits that no entrance shares a number with.
enum
{
    LOG_ROOMS_C_WEAPON_AND_ARMOR_SHOP_TO_KOLIMA = 9,
    LOG_ROOMS_C_WEAPON_AND_ARMOR_SHOP_TO_WEAPON_AND_ARMOR_SHOP_SECOND_FLOOR =
        10,
    LOG_ROOMS_C_INN_SECOND_FLOOR_TO_INN             = 11,
    LOG_ROOMS_C_INN_SECOND_FLOOR_TO_INN_THIRD_FLOOR = 12,
    LOG_ROOMS_C_WEAPON_AND_ARMOR_SHOP_THIRD_FLOOR_TO_WEAPON_AND_ARMOR_SHOP_SECOND_FLOOR =
        13,
    LOG_ROOMS_C_TO_KOLIMA_TUNNEL = 14,
};

// SceneIdKolimaTunnel's doors and entrances: a door's one number names both
// ways.
enum
{
    KOLIMA_TUNNEL_LOG_ROOMS_C = 1,
    KOLIMA_TUNNEL_KOLIMA      = 2,
};

// SceneIdKolimaBridge's doors and entrances: a door's one number names both
// ways.
enum
{
    KOLIMA_BRIDGE_WORLD_MAP_SOUTH = 1,
    KOLIMA_BRIDGE_WORLD_MAP_NORTH = 2,
};

// SceneIdKolimaForestEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    // Only the two unused exits lead here, and the entrance table has no row
    // for it.
    KOLIMA_FOREST_ENTRANCE_UNUSED                   = 1,
    KOLIMA_FOREST_ENTRANCE_FROM_KOLIMA_FOREST_GLADE = 2,
    KOLIMA_FOREST_ENTRANCE_WORLD_MAP                = 4,
};

// SceneIdKolimaForestEntrance's exits that no entrance shares a number with.
enum
{
    KOLIMA_FOREST_ENTRANCE_TO_KOLIMA_FOREST_GLADE = 1,
    // Two exits no script takes, back into this scene
    // (KOLIMA_FOREST_ENTRANCE_UNUSED).
    KOLIMA_FOREST_ENTRANCE_UNUSED_EXIT_A          = 2,
    KOLIMA_FOREST_ENTRANCE_UNUSED_EXIT_B          = 3,
};

// SceneIdKolimaForestGlade's doors and entrances: a door's one number names
// both ways.
enum
{
    KOLIMA_FOREST_GLADE_FROM_KOLIMA_FOREST_ENTRANCE = 1,
    KOLIMA_FOREST_GLADE_FROM_KOLIMA_FOREST_CLIFF    = 2,
};

// SceneIdKolimaForestGlade's exits that no entrance shares a number with.
enum
{
    KOLIMA_FOREST_GLADE_TO_KOLIMA_FOREST_CLIFF    = 1,
    KOLIMA_FOREST_GLADE_TO_KOLIMA_FOREST_ENTRANCE = 2,
};

// SceneIdKolimaForestCliff's doors and entrances: a door's one number names
// both ways.
enum
{
    KOLIMA_FOREST_CLIFF_FROM_KOLIMA_FOREST_GLADE     = 1,
    KOLIMA_FOREST_CLIFF_FROM_KOLIMA_FOREST_FLOODGATE = 2,
};

// SceneIdKolimaForestCliff's exits that no entrance shares a number with.
enum
{
    KOLIMA_FOREST_CLIFF_TO_KOLIMA_FOREST_FLOODGATE = 1,
    KOLIMA_FOREST_CLIFF_TO_KOLIMA_FOREST_GLADE     = 2,
};

// SceneIdKolimaForestFloodgate's doors and entrances: a door's one number names
// both ways.
enum
{
    KOLIMA_FOREST_FLOODGATE_KOLIMA_FOREST_CLIFF = 1,
    KOLIMA_FOREST_FLOODGATE_KOLIMA_FOREST_TREE  = 2,
};

// SceneIdKolimaForestTree's doors and entrances: a door's one number names both
// ways.
enum
{
    KOLIMA_FOREST_TREE_KOLIMA_FOREST_FLOODGATE = 1,
    KOLIMA_FOREST_TREE_TREE_ROOMS              = 2,
};

// SceneIdTreeRooms's doors and entrances: a door's one number names both ways.
enum
{
    TREE_ROOMS_KOLIMA_FOREST_TREE               = 1,
    TREE_ROOMS_TRET_TREE_BRANCH_SOUTH_SOUTHWEST = 2,
    TREE_ROOMS_TRET_TREE_BRANCH_SOUTH_SOUTHEAST = 3,
    TREE_ROOMS_TRET_TREE_BRANCH_SOUTH           = 4,
    TREE_ROOMS_TRET_TREE_BRANCH_SOUTHEAST       = 5,
    TREE_ROOMS_TRET_TREE_BRANCH_NORTHWEST       = 6,
    TREE_ROOMS_TRET_TREE_BRANCH_NORTH           = 7,
    TREE_ROOMS_TRET_TREE_BRANCH_NORTH_NORTHWEST = 8,
    TREE_ROOMS_TRET_TREE_BRANCH_NORTH_NORTHEAST = 9,
    TREE_ROOMS_ENTRANCE_FROM_SECOND_FLOOR       = 11,
    TREE_ROOMS_SECOND_FLOOR_FROM_ENTRANCE       = 12,
    TREE_ROOMS_THIRD_FLOOR_FROM_FOURTH_FLOOR    = 13,
    TREE_ROOMS_FOURTH_FLOOR_FROM_THIRD_FLOOR    = 14,
    TREE_ROOMS_TRET_FROM_ENTRANCE               = 15,
    TREE_ROOMS_ENTRANCE_FROM_TRET               = 16,
    // The fall from the fifth floor's centre leaf to Tret: from
    // TREE_ROOMS_FROM_FIFTH_FLOOR_CENTER_LEAF on the fourth floor the leader
    // falls on through the third floor, the second floor and the entrance room,
    // each entrance ten lower than the last, and lands in Tret's room at
    // TREE_ROOMS_FALL_LANDING.
    TREE_ROOMS_FALL_LANDING                     = 10,
    TREE_ROOMS_FALL_THROUGH_C                   = 20,
    TREE_ROOMS_FALL_THROUGH_B                   = 30,
    TREE_ROOMS_FALL_THROUGH_A                   = 40,
    TREE_ROOMS_AFTER_FIGHT_TRET                 = 19,
    // The landings below the leaves, each numbered as its leaf's cell behavior
    // (scTreeRoomsStepOnLeaf) and lying straight below it, one room down. The
    // second floor's nine leaves drop into the entrance room. They are lettered
    // A to I row by row from the north, west to east within a row.
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_A         = 21,
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_B         = 22,
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_C         = 23,
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_D         = 24,
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_E         = 25,
    // Lands one cell east of its leaf.
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_F         = 26,
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_G         = 27,
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_H         = 28,
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_I         = 29,
    TREE_ROOMS_FROM_THIRD_FLOOR_WEST_LEAF =
        31, // The third floor's two leaves drop onto the second floor. The leaf
            // drawn on the southwest web has no step cue.
    TREE_ROOMS_FROM_THIRD_FLOOR_EAST_LEAF = 32,
    TREE_ROOMS_FROM_FIFTH_FLOOR_CENTER_LEAF =
        50, // The way down to Tret: the leader
    // falls on from here. The fifth floor's other leaves drop onto the fourth
    // floor.
    TREE_ROOMS_FROM_FIFTH_FLOOR_NORTHWEST_LEAF     = 51,
    TREE_ROOMS_FROM_FIFTH_FLOOR_NORTH_LEAF         = 52,
    TREE_ROOMS_FROM_FIFTH_FLOOR_NORTHEAST_LEAF     = 53,
    TREE_ROOMS_FROM_FIFTH_FLOOR_WEST_LEAF          = 54,
    TREE_ROOMS_FROM_FIFTH_FLOOR_EAST_LEAF          = 55,
    // Lands where TREE_ROOMS_FROM_FIFTH_FLOOR_WEST_LEAF does, two cells north
    // of its leaf, though the cell below it is open ground.
    TREE_ROOMS_FROM_FIFTH_FLOOR_SOUTHWEST_LEAF     = 56,
    TREE_ROOMS_FROM_FIFTH_FLOOR_SOUTH_LEAF         = 57,
    TREE_ROOMS_FROM_FIFTH_FLOOR_SOUTHEAST_LEAF     = 58,
    TREE_ROOMS_FROM_FIFTH_FLOOR_FAR_SOUTHEAST_LEAF = 59,
};

// SceneIdTreeRooms's exits that no entrance shares a number with.
enum
{
    TREE_ROOMS_ENTRANCE_TO_SECOND_FLOOR    = 10,
    TREE_ROOMS_SECOND_FLOOR_TO_ENTRANCE    = 11,
    TREE_ROOMS_THIRD_FLOOR_TO_FOURTH_FLOOR = 12,
    TREE_ROOMS_FOURTH_FLOOR_TO_THIRD_FLOOR = 13,
    TREE_ROOMS_TRET_TO_ENTRANCE            = 14,
    TREE_ROOMS_ENTRANCE_TO_TRET            = 15,
};

// SceneIdTretTreeBranch's doors and entrances: a door's one number names both
// ways.
enum
{
    TRET_TREE_BRANCH_TREE_ROOMS_SOUTH_SOUTHWEST = 1,
    TRET_TREE_BRANCH_TREE_ROOMS_SOUTH_SOUTHEAST = 2,
    TRET_TREE_BRANCH_TREE_ROOMS_SOUTH           = 3,
    TRET_TREE_BRANCH_TREE_ROOMS_SOUTHEAST       = 4,
    TRET_TREE_BRANCH_TREE_ROOMS_NORTH           = 5,
    TRET_TREE_BRANCH_TREE_ROOMS_NORTHWEST       = 6,
    TRET_TREE_BRANCH_TREE_ROOMS_NORTH_NORTHWEST = 7,
    TRET_TREE_BRANCH_TREE_ROOMS_NORTH_NORTHEAST = 8,
};

#endif
