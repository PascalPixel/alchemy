#ifndef ALCHEMY_SCENE_EXITS_AIRS_ROCK_H
#define ALCHEMY_SCENE_EXITS_AIRS_ROCK_H

// SceneIdAirsRockEntrance's doors and entrances: a door's one number names both
// ways.
enum
{
    AIRS_ROCK_ENTRANCE_WORLD_MAP              = 1,
    AIRS_ROCK_ENTRANCE_AIRS_ROCK_CLIFF_WEST   = 2,
    AIRS_ROCK_ENTRANCE_AIRS_ROCK_CLIFF_EAST_A = 3,
    AIRS_ROCK_ENTRANCE_AIRS_ROCK_CLIFF_EAST_B = 4,
};

// SceneIdAirsRockCliff's doors and entrances: a door's one number names both
// ways.
enum
{
    AIRS_ROCK_CLIFF_AIRS_ROCK_ENTRANCE_WEST   = 1,
    AIRS_ROCK_CLIFF_AIRS_ROCK_ENTRANCE_EAST_A = 2,
    AIRS_ROCK_CLIFF_AIRS_ROCK_ENTRANCE_EAST_B = 3,
    AIRS_ROCK_CLIFF_AIRS_ROCK_INSIDE_HALL     = 4,
    AIRS_ROCK_CLIFF_FROM_AIRS_ROCK_SUMMIT_B   = 12,
};

// SceneIdAirsRockCliff's exits that no entrance shares a number with.
enum
{
    AIRS_ROCK_CLIFF_TO_AIRS_ROCK_SUMMIT_A = 9,
};

// SceneIdAirsRockSummit's doors and entrances: a door's one number names both
// ways.
enum
{
    AIRS_ROCK_SUMMIT_AIRS_ROCK_CLIFF           = 1,
    AIRS_ROCK_SUMMIT_AIRS_ROCK_INSIDE_ENTRANCE = 14,
};

// SceneIdAirsRockInsideHall's doors and entrances: a door's one number names
// both ways.
enum
{
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_ENTRANCE_NORTH        = 1,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_STATUES               = 2,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_TIGHTROPES            = 3,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_TURNING_BRIDGE        = 4,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_PSYNERGY_STONE_WEST   = 6,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_PSYNERGY_STONE_EAST   = 7,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_PAIRED_STAKES         = 8,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_FACE_VENTS            = 9,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_CLIFF                        = 10,
    AIRS_ROCK_INSIDE_HALL_FROM_AIRS_ROCK_INSIDE_ENTRANCE_SOUTH_A = 11,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_WIND_STONE            = 14,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_REVEAL_TABLET         = 15,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_ENTRANCE_SOUTH_B      = 16,
};

// SceneIdAirsRockInsideEntrance's doors and entrances: a door's one number
// names both ways.
enum
{
    AIRS_ROCK_INSIDE_ENTRANCE_AIRS_ROCK_SUMMIT            = 1,
    AIRS_ROCK_INSIDE_ENTRANCE_AIRS_ROCK_INSIDE_HALL_NORTH = 2,
    AIRS_ROCK_INSIDE_ENTRANCE_AIRS_ROCK_INSIDE_HALL_SOUTH = 3,
};

// SceneIdAirsRockInsideStatues's doors and entrances: a door's one number names
// both ways.
enum
{
    AIRS_ROCK_INSIDE_STATUES_AIRS_ROCK_INSIDE_HALL       = 1,
    AIRS_ROCK_INSIDE_STATUES_AIRS_ROCK_INSIDE_TIGHTROPES = 2,
};

// SceneIdAirsRockInsideTightropes's doors and entrances: a door's one number
// names both ways.
enum
{
    AIRS_ROCK_INSIDE_TIGHTROPES_AIRS_ROCK_INSIDE_STATUES        = 1,
    AIRS_ROCK_INSIDE_TIGHTROPES_AIRS_ROCK_INSIDE_TURNING_BRIDGE = 2,
    AIRS_ROCK_INSIDE_TIGHTROPES_AIRS_ROCK_INSIDE_WIND_STONE     = 3,
    AIRS_ROCK_INSIDE_TIGHTROPES_AIRS_ROCK_INSIDE_HALL           = 4,
};

// SceneIdAirsRockInsideRevealTablet's doors and entrances: a door's one number
// names both ways.
enum
{
    AIRS_ROCK_INSIDE_REVEAL_TABLET_AIRS_ROCK_INSIDE_HALL = 1,
};

// SceneIdAirsRockInsideTurningBridge's doors and entrances: a door's one number
// names both ways.
enum
{
    AIRS_ROCK_INSIDE_TURNING_BRIDGE_AIRS_ROCK_INSIDE_TIGHTROPES = 1,
    AIRS_ROCK_INSIDE_TURNING_BRIDGE_AIRS_ROCK_INSIDE_HALL       = 2,
};

// SceneIdAirsRockInsidePairedStakes's doors and entrances: a door's one number
// names both ways.
enum
{
    AIRS_ROCK_INSIDE_PAIRED_STAKES_AIRS_ROCK_INSIDE_HALL       = 1,
    AIRS_ROCK_INSIDE_PAIRED_STAKES_AIRS_ROCK_INSIDE_FACE_VENTS = 2,
};

// SceneIdAirsRockInsideFaceVents's doors and entrances: a door's one number
// names both ways.
enum
{
    AIRS_ROCK_INSIDE_FACE_VENTS_AIRS_ROCK_INSIDE_HALL          = 1,
    AIRS_ROCK_INSIDE_FACE_VENTS_AIRS_ROCK_INSIDE_PAIRED_STAKES = 2,
};

// SceneIdAirsRockInsideWindStone's doors and entrances: a door's one number
// names both ways.
enum
{
    AIRS_ROCK_INSIDE_WIND_STONE_AIRS_ROCK_INSIDE_TIGHTROPES = 1,
    AIRS_ROCK_INSIDE_WIND_STONE_AIRS_ROCK_INSIDE_HALL       = 2,
};

// SceneIdAirsRockInsidePsynergyStone's doors and entrances: a door's one number
// names both ways.
enum
{
    AIRS_ROCK_INSIDE_PSYNERGY_STONE_AIRS_ROCK_INSIDE_HALL_WEST = 1,
    AIRS_ROCK_INSIDE_PSYNERGY_STONE_AIRS_ROCK_INSIDE_HALL_EAST = 2,
};

#endif
