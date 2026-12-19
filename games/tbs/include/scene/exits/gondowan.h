#ifndef ALCHEMY_SCENE_EXITS_GONDOWAN_H
#define ALCHEMY_SCENE_EXITS_GONDOWAN_H

// SceneIdGondowanPassage's doors and entrances: a door's one number names both
// ways.
enum
{
    GONDOWAN_PASSAGE_WORLD_MAP_NORTH = 1,
    GONDOWAN_PASSAGE_WORLD_MAP_SOUTH = 2,
};

// SceneIdGondowanCaveRiver's doors and entrances: a door's one number names
// both ways.
enum
{
    GONDOWAN_CAVE_RIVER_GONDOWAN_CAVE_NORTH   = 1,
    GONDOWAN_CAVE_RIVER_BOULDER_PASSAGE       = 2,
    GONDOWAN_CAVE_RIVER_BOULDER_PASSAGE_RIVER = 3,
    GONDOWAN_CAVE_RIVER_GONDOWAN_CAVE_SOUTH   = 4,
};

// SceneIdGondowanCave's doors and entrances: a door's one number names both
// ways.
enum
{
    GONDOWAN_CAVE_WORLD_MAP_EAST            = 1,
    GONDOWAN_CAVE_GONDOWAN_CAVE_RIVER_NORTH = 2,
    GONDOWAN_CAVE_WEST_PASSAGE              = 3,
    GONDOWAN_CAVE_WEST_PASSAGE_EAST_CAVE    = 4,
    GONDOWAN_CAVE_GONDOWAN_CAVE_RIVER_SOUTH = 5,
    GONDOWAN_CAVE_WORLD_MAP_WEST            = 6,
};

#endif
