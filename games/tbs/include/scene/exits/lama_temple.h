#ifndef ALCHEMY_SCENE_EXITS_LAMA_TEMPLE_H
#define ALCHEMY_SCENE_EXITS_LAMA_TEMPLE_H

// SceneIdAlpineCrossing's doors and entrances: a door's one number names both
// ways.
enum
{
    ALPINE_CROSSING_WORLD_MAP_EAST                 = 1,
    ALPINE_CROSSING_WORLD_MAP_NORTH                = 2,
    ALPINE_CROSSING_WORLD_MAP_WEST                 = 3,
    ALPINE_CROSSING_ALTIN_PEAK_SOUTH_ENTRANCE_WEST = 4,
    ALPINE_CROSSING_ALTIN_PEAK_SOUTH_ENTRANCE_EAST = 5,
};

// SceneIdAlpineCrossing's exits that no entrance shares a number with.
enum
{
    ALPINE_CROSSING_TO_LAMA_TEMPLE = 6,
};

// SceneIdLamaTemple's doors and entrances: a door's one number names both ways.
enum
{
    LAMA_TEMPLE_WORLD_MAP                  = 1,
    LAMA_TEMPLE_LACQUER_ROOMS_A_HAMAS_ROOM = 2,
    LAMA_TEMPLE_FROM_ALPINE_CROSSING       = 3,
    LAMA_TEMPLE_AFTER_DEFEAT =
        5, // In front of the traveling healer, where a party defeated anywhere
           // in Lama Temple wakes (its return point in field/return_rules.s).
};

// SceneIdLamakanDesertEast's doors and entrances: a door's one number names
// both ways.
enum
{
    LAMAKAN_DESERT_EAST_WORLD_MAP           = 1,
    LAMAKAN_DESERT_EAST_LAMAKAN_DESERT_SMOG = 2,
};

// SceneIdLamakanDesertSmog's doors and entrances: a door's one number names
// both ways.
enum
{
    LAMAKAN_DESERT_SMOG_LAMAKAN_DESERT_EAST      = 1,
    LAMAKAN_DESERT_SMOG_LAMAKAN_DESERT_MANTICORE = 2,
};

// SceneIdLamakanDesertManticore's doors and entrances: a door's one number
// names both ways.
enum
{
    LAMAKAN_DESERT_MANTICORE_LAMAKAN_DESERT_SMOG       = 1,
    LAMAKAN_DESERT_MANTICORE_LAMAKAN_DESERT_CAVE_EAST  = 2,
    LAMAKAN_DESERT_MANTICORE_LAMAKAN_DESERT_CAVE_SOUTH = 3,
    LAMAKAN_DESERT_MANTICORE_LAMAKAN_DESERT_CAVE_WEST  = 4,
    LAMAKAN_DESERT_MANTICORE_AFTER_FIGHT_MANTICORE     = 5,
};

// SceneIdLamakanDesertCave's doors and entrances: a door's one number names
// both ways.
enum
{
    LAMAKAN_DESERT_CAVE_FROM_LAMAKAN_DESERT_MANTICORE_SOUTH = 1,
    LAMAKAN_DESERT_CAVE_FROM_LAMAKAN_DESERT_MANTICORE_EAST  = 2,
    LAMAKAN_DESERT_CAVE_FROM_LAMAKAN_DESERT_MANTICORE_WEST  = 3,
    LAMAKAN_DESERT_CAVE_FROM_WORLD_MAP                      = 4,
};

// SceneIdLamakanDesertCave's exits that no entrance shares a number with.
enum
{
    LAMAKAN_DESERT_CAVE_TO_LAMAKAN_DESERT_MANTICORE_EAST  = 1,
    LAMAKAN_DESERT_CAVE_TO_LAMAKAN_DESERT_MANTICORE_SOUTH = 2,
    LAMAKAN_DESERT_CAVE_TO_WORLD_MAP                      = 3,
    LAMAKAN_DESERT_CAVE_TO_LAMAKAN_DESERT_MANTICORE_WEST  = 4,
};

#endif
