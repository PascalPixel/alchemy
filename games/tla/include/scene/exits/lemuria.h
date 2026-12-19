#ifndef ALCHEMY_SCENE_EXITS_LEMURIA_H
#define ALCHEMY_SCENE_EXITS_LEMURIA_H

// SceneIdSeaOfTimeSwirls's doors and entrances: a door's one number names both
// ways.
enum
{
    SEA_OF_TIME_SWIRLS_WORLD_MAP            = 1,
    SEA_OF_TIME_SWIRLS_SEA_OF_TIME_POSEIDON = 2,
};

// SceneIdSeaOfTimeSwirls's exits that no entrance shares a number with.
enum
{
    SEA_OF_TIME_SWIRLS_TO_SEA_OF_TIME_SWIRLS =
        3, // Unused: no cue or script of the great sea requests it. Back to the
           // sea's own start, where the ship sails in from the world map.
    SEA_OF_TIME_SWIRLS_TO_LEMURIAN_SHIP_TILLER = 4,
};

// SceneIdSeaOfTimePoseidon's doors and entrances: a door's one number names
// both ways.
enum
{
    SEA_OF_TIME_POSEIDON_SEA_OF_TIME_SWIRLS   = 1,
    SEA_OF_TIME_POSEIDON_WORLD_MAP_NORTH      = 3,
    SEA_OF_TIME_POSEIDON_FROM_WORLD_MAP_SOUTH = 5,
};

// SceneIdSeaOfTimePoseidon's exits that no entrance shares a number with.
enum
{
    SEA_OF_TIME_POSEIDON_TO_WORLD_MAP_NORTHEAST = 4,
};

// SceneIdLemuriaEntrance's doors and entrances: a door's one number names both
// ways.
enum
{
    LEMURIA_ENTRANCE_WORLD_MAP          = 1,
    LEMURIA_ENTRANCE_LEMURIA_DOCK_NORTH = 3,
    LEMURIA_ENTRANCE_LEMURIA_DOCK_SOUTH = 5,
};

// SceneIdLemuriaDock's doors and entrances: a door's one number names both
// ways.
enum
{
    LEMURIA_DOCK_FROM_LEMURIA_ENTRANCE  = 1,
    LEMURIA_DOCK_ANCIENT_LEMURIA_EAST_A = 2,
    LEMURIA_DOCK_LEMURIAN_SHIP_CABINS   = 3,
};

// SceneIdLemuriaDock's exits that no entrance shares a number with.
enum
{
    LEMURIA_DOCK_TO_LEMURIA_ENTRANCE_NORTH = 1,
};

// SceneIdAncientLemuria's doors and entrances: a door's one number names both
// ways.
enum
{
    ANCIENT_LEMURIA_LEMURIA_DOCK_EAST_A      = 2,
    ANCIENT_LEMURIA_LEMURIA                  = 3,
    ANCIENT_LEMURIA_FROM_LEMURIA_DOCK_EAST_B = 5,
};

// SceneIdLemuria's doors and entrances: a door's one number names both ways.
enum
{
    LEMURIA_LEMURIA_ROOMS_WEST_A     = 1,
    LEMURIA_LEMURIA_ROOMS_WEST_B     = 2,
    LEMURIA_LEMURIA_ROOMS_WEST_C     = 3,
    LEMURIA_ANCIENT_LEMURIA          = 4,
    LEMURIA_LEMURIA_SPRING           = 5,
    LEMURIA_LEMURIA_PALACE_NORTHEAST = 10,
    LEMURIA_LEMURIA_PALACE_SOUTH     = 11,
    LEMURIA_LEMURIA_ROOMS_EAST_A     = 12,
    LEMURIA_LEMURIA_ROOMS_EAST_B     = 15,
    LEMURIA_LEMURIA_ROOMS_EAST_C     = 16,
    LEMURIA_LEMURIA_PALACE_NORTH     = 17,
};

// SceneIdLemuriaRooms's doors and entrances: a door's one number names both
// ways.
enum
{
    LEMURIA_ROOMS_LEMURIA_WEST_A = 1,
    LEMURIA_ROOMS_LEMURIA_WEST_B = 2,
    LEMURIA_ROOMS_LEMURIA_WEST_C = 3,
    LEMURIA_ROOMS_LEMURIA_EAST_A = 12,
    LEMURIA_ROOMS_LEMURIA_EAST_B = 15,
    LEMURIA_ROOMS_LEMURIA_EAST_C = 16,
};

// SceneIdLemuriaPalace's doors and entrances: a door's one number names both
// ways.
enum
{
    LEMURIA_PALACE_LEMURIA_SOUTH     = 1,
    LEMURIA_PALACE_LEMURIA_NORTHEAST = 10,
    LEMURIA_PALACE_LEMURIA_NORTH     = 17,
};

// SceneIdLemuriaSpring's doors and entrances: a door's one number names both
// ways.
enum
{
    LEMURIA_SPRING_LEMURIA = 1,
};

#endif
