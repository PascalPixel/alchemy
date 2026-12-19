#ifndef ALCHEMY_SCENE_EXITS_GAIA_ROCK_H
#define ALCHEMY_SCENE_EXITS_GAIA_ROCK_H

// SceneIdGaiaRockEntrance's doors and entrances: a door's one number names both
// ways.
enum
{
    GAIA_ROCK_ENTRANCE_GAIA_ROCK_CLIFFS          = 1,
    GAIA_ROCK_ENTRANCE_GAIA_ROCK_INSIDE_ENTRANCE = 4,
    GAIA_ROCK_ENTRANCE_WORLD_MAP                 = 5,
};

// SceneIdGaiaRockCliffs's doors and entrances: a door's one number names both
// ways.
enum
{
    GAIA_ROCK_CLIFFS_GAIA_ROCK_ENTRANCE     = 1,
    GAIA_ROCK_CLIFFS_GAIA_ROCK_DANCING_IDOL = 4,
};

// SceneIdGaiaRockDancingIdol's doors and entrances: a door's one number names
// both ways.
enum
{
    GAIA_ROCK_DANCING_IDOL_GAIA_ROCK_CLIFFS = 1,
};

// SceneIdGaiaRockInsideMaze's doors and entrances: a door's one number names
// both ways.
enum
{
    GAIA_ROCK_INSIDE_MAZE_FROM_GAIA_ROCK_INSIDE_ENTRANCE_A    = 1,
    GAIA_ROCK_INSIDE_MAZE_GAIA_ROCK_INSIDE_ENTRANCE_B         = 9,
    GAIA_ROCK_INSIDE_MAZE_FROM_GAIA_ROCK_INSIDE_TWIN_ALTARS_A = 20,
};

// SceneIdGaiaRockInsideMaze's exits that no entrance shares a number with.
enum
{
    GAIA_ROCK_INSIDE_MAZE_TO_GAIA_ROCK_INSIDE_COBWEB        = 21,
    GAIA_ROCK_INSIDE_MAZE_TO_GAIA_ROCK_INSIDE_TWIN_ALTARS_B = 22,
    GAIA_ROCK_INSIDE_MAZE_TO_GAIA_ROCK_INSIDE_TWIN_ALTARS_C = 23,
    GAIA_ROCK_INSIDE_MAZE_TO_GAIA_ROCK_INSIDE_TWIN_ALTARS_D = 24,
    GAIA_ROCK_INSIDE_MAZE_TO_GAIA_ROCK_INSIDE_ENTRANCE_C    = 250,
};

// SceneIdGaiaRockInsideEntrance's doors and entrances: a door's one number
// names both ways.
enum
{
    GAIA_ROCK_INSIDE_ENTRANCE_GAIA_ROCK_ENTRANCE              = 1,
    GAIA_ROCK_INSIDE_ENTRANCE_GAIA_ROCK_INSIDE_MAZE           = 4,
    GAIA_ROCK_INSIDE_ENTRANCE_GAIA_ROCK_INSIDE_PLATFORMS_WEST = 7,
    GAIA_ROCK_INSIDE_ENTRANCE_GAIA_ROCK_INSIDE_PLATFORMS_EAST = 10,
};

// SceneIdGaiaRockInsideTwinAltars's doors and entrances: a door's one number
// names both ways.
enum
{
    GAIA_ROCK_INSIDE_TWIN_ALTARS_GAIA_ROCK_INSIDE_PLATFORMS               = 1,
    GAIA_ROCK_INSIDE_TWIN_ALTARS_GAIA_ROCK_INSIDE_COBWEB_NORTHWEST        = 2,
    GAIA_ROCK_INSIDE_TWIN_ALTARS_GAIA_ROCK_INSIDE_COBWEB_SOUTHEAST_A      = 3,
    GAIA_ROCK_INSIDE_TWIN_ALTARS_FROM_GAIA_ROCK_INSIDE_COBWEB_SOUTHEAST_B = 6,
};

// SceneIdGaiaRockInsideTwinAltars's exits that no entrance shares a number
// with.
enum
{
    GAIA_ROCK_INSIDE_TWIN_ALTARS_TO_GAIA_ROCK_INSIDE_MAZE = 20,
};

// SceneIdGaiaRockInsidePlatforms's doors and entrances: a door's one number
// names both ways.
enum
{
    GAIA_ROCK_INSIDE_PLATFORMS_GAIA_ROCK_INSIDE_ENTRANCE_EAST_A = 1,
    GAIA_ROCK_INSIDE_PLATFORMS_GAIA_ROCK_INSIDE_ENTRANCE_EAST_B = 2,
    GAIA_ROCK_INSIDE_PLATFORMS_GAIA_ROCK_INSIDE_TWIN_ALTARS     = 3,
};

// SceneIdGaiaRockInsideCobweb's doors and entrances: a door's one number names
// both ways.
enum
{
    GAIA_ROCK_INSIDE_COBWEB_FROM_GAIA_ROCK_INSIDE_MAZE_A                    = 4,
    GAIA_ROCK_INSIDE_COBWEB_FROM_GAIA_ROCK_INSIDE_TWIN_ALTARS_SOUTHEAST_A_A = 6,
    GAIA_ROCK_INSIDE_COBWEB_GAIA_ROCK_INSIDE_TWIN_ALTARS_NORTHWEST          = 7,
};

// SceneIdGaiaRockInsideCobweb's exits that no entrance shares a number with.
enum
{
    GAIA_ROCK_INSIDE_COBWEB_TO_GAIA_ROCK_INSIDE_TWIN_ALTARS_SOUTHEAST_A_B = 8,
    GAIA_ROCK_INSIDE_COBWEB_TO_GAIA_ROCK_INSIDE_TWIN_ALTARS_SOUTHEAST_B   = 9,
    GAIA_ROCK_INSIDE_COBWEB_TO_GAIA_ROCK_INSIDE_MAZE_B                    = 20,
};

#endif
