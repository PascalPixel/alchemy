#ifndef ALCHEMY_SCENE_EXITS_GONDOWAN_H
#define ALCHEMY_SCENE_EXITS_GONDOWAN_H

// SceneIdGondowanCliffs's doors and entrances: a door's one number names both
// ways.
enum
{
    GONDOWAN_CLIFFS_WORLD_MAP_A             = 1,
    GONDOWAN_CLIFFS_WORLD_MAP_B             = 2,
    GONDOWAN_CLIFFS_GONDOWAN_CLIFFS_HIDEOUT = 3,
};

// SceneIdGondowanCliffsPass's doors and entrances: a door's one number names
// both ways.
enum
{
    GONDOWAN_CLIFFS_PASS_WORLD_MAP_NORTH = 1,
    GONDOWAN_CLIFFS_PASS_WORLD_MAP_SOUTH = 2,
};

// SceneIdGondowanCliffsHideout's doors and entrances: a door's one number names
// both ways.
enum
{
    GONDOWAN_CLIFFS_HIDEOUT_GONDOWAN_CLIFFS = 1,
};

// SceneIdNaribwe's doors and entrances: a door's one number names both ways.
enum
{
    NARIBWE_NARIBWE_ROOMS_NORTHWEST = 1,
    NARIBWE_NARIBWE_ROOMS_WEST      = 2,
    NARIBWE_NARIBWE_ROOMS_SOUTHWEST = 3,
    NARIBWE_NARIBWE_ROOMS_SOUTHEAST = 4,
    NARIBWE_NARIBWE_ROOMS_NORTHEAST = 5,
    NARIBWE_WORLD_MAP_SOUTH         = 6,
};

// SceneIdNaribwe's exits that no entrance shares a number with.
enum
{
    NARIBWE_TO_WORLD_MAP_NORTH = 7,
};

// SceneIdNaribweRooms's doors and entrances: a door's one number names both
// ways.
enum
{
    NARIBWE_ROOMS_NARIBWE_NORTHWEST = 1,
    NARIBWE_ROOMS_NARIBWE_WEST      = 2,
    NARIBWE_ROOMS_NARIBWE_SOUTHWEST = 3,
    NARIBWE_ROOMS_NARIBWE_SOUTHEAST = 4,
    NARIBWE_ROOMS_NARIBWE_NORTHEAST = 5,
};

#endif
