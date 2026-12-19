#ifndef ALCHEMY_SCENE_EXITS_LEMURIAN_SHIP_H
#define ALCHEMY_SCENE_EXITS_LEMURIAN_SHIP_H

// SceneIdLemurianShipCabins's doors and entrances: a door's one number names
// both ways.
enum
{
    LEMURIAN_SHIP_CABINS_LEMURIAN_SHIP_MAIN_DECK              = 1,
    LEMURIAN_SHIP_CABINS_LEMURIAN_SHIP_AQUA_HYDRA_NORTHWEST_A = 8,
    LEMURIAN_SHIP_CABINS_LEMURIAN_SHIP_AQUA_HYDRA_NORTH_A     = 9,
    LEMURIAN_SHIP_CABINS_LEMURIAN_SHIP_AQUA_HYDRA_WEST_A      = 14,
    LEMURIAN_SHIP_CABINS_LEMURIAN_SHIP_AQUA_HYDRA_NORTHEAST_A = 15,
    LEMURIAN_SHIP_CABINS_FROM_STAIR_ROOM                      = 19,
    LEMURIAN_SHIP_CABINS_FROM_LEMURIAN_SHIP_AQUA_HYDRA_EAST_B = 20,
};

// SceneIdLemurianShipCabins's exits that no entrance shares a number with.
enum
{
    LEMURIAN_SHIP_CABINS_TO_LEMURIAN_SHIP_AQUA_HYDRA_EAST_A = 19,
};

// SceneIdLemurianShipAquaHydra's doors and entrances: a door's one number names
// both ways.
enum
{
    LEMURIAN_SHIP_AQUA_HYDRA_LEMURIAN_SHIP_CABINS_NORTHWEST_A      = 1,
    LEMURIAN_SHIP_AQUA_HYDRA_LEMURIAN_SHIP_CABINS_NORTH_A          = 2,
    LEMURIAN_SHIP_AQUA_HYDRA_LEMURIAN_SHIP_CABINS_WEST_A           = 3,
    LEMURIAN_SHIP_AQUA_HYDRA_LEMURIAN_SHIP_CABINS_NORTHEAST_A      = 4,
    LEMURIAN_SHIP_AQUA_HYDRA_LEMURIAN_SHIP_CABINS_EAST             = 10,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_SOUTHWEST   = 11,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_SOUTH_A     = 12,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_SOUTH_B     = 13,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_SOUTH_C     = 14,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_NORTHWEST_B = 16,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_NORTH_B     = 17,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_WEST_B      = 18,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_NORTHEAST_B = 20,
};

// SceneIdLemurianShipAquaHydra's exits that no entrance shares a number with.
enum
{
    LEMURIAN_SHIP_AQUA_HYDRA_TO_WORLD_MAP = 90,
};

// SceneIdLemurianShipTiller's doors and entrances: a door's one number names
// both ways.
enum
{
    LEMURIAN_SHIP_TILLER_TALK =
        10, // Once the ship has sailed to its berth (WORLD_MAP_SAIL_TO_DECK):
            // the party talks over where to sail, until Kraden calls "To the
            // open sea, Felix!" (scLemurianShipDeckTakeTheTiller).
    LEMURIAN_SHIP_TILLER_FROM_SEA_OF_TIME_SWIRLS = 20,
};

// SceneIdLemurianShipTiller's exits that no entrance shares a number with.
enum
{
    LEMURIAN_SHIP_TILLER_TO_WORLD_MAP_A = 1,
    LEMURIAN_SHIP_TILLER_TO_WORLD_MAP_B = 2,
    LEMURIAN_SHIP_TILLER_TO_WORLD_MAP_AFTER_TALK =
        10, // At the end of that talk, with the ship free to sail.
};

// SceneIdLemurianShipMainDeck's doors and entrances: a door's one number names
// both ways.
enum
{
    LEMURIAN_SHIP_MAIN_DECK_LEMURIAN_SHIP_CABINS = 1,
    LEMURIAN_SHIP_MAIN_DECK_WORLD_MAP_NORTH      = 2,
};

#endif
