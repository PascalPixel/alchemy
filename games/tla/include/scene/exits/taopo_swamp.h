#ifndef ALCHEMY_SCENE_EXITS_TAOPO_SWAMP_H
#define ALCHEMY_SCENE_EXITS_TAOPO_SWAMP_H

// SceneIdTaopoSwampEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    TAOPO_SWAMP_ENTRANCE_WORLD_MAP             = 1,
    TAOPO_SWAMP_ENTRANCE_TAOPO_SWAMP_MUD_NORTH = 2,
    TAOPO_SWAMP_ENTRANCE_TAOPO_SWAMP_MUD_SOUTH = 3,
};

// SceneIdTaopoSwampMud's doors and entrances: a door's one number names both
// ways.
enum
{
    TAOPO_SWAMP_MUD_TAOPO_SWAMP_ENTRANCE_NORTH   = 1,
    TAOPO_SWAMP_MUD_TAOPO_SWAMP_ENTRANCE_SOUTH   = 2,
    TAOPO_SWAMP_MUD_TAOPO_SWAMP_TEAR_STONES_WEST = 3,
    TAOPO_SWAMP_MUD_TAOPO_SWAMP_POOL             = 4,
    TAOPO_SWAMP_MUD_TAOPO_SWAMP_TEAR_STONES_EAST = 5,
};

// SceneIdTaopoSwampTearStones's doors and entrances: a door's one number names
// both ways.
enum
{
    TAOPO_SWAMP_TEAR_STONES_TAOPO_SWAMP_MUD_WEST    = 3,
    TAOPO_SWAMP_TEAR_STONES_TAOPO_SWAMP_MUD_EAST    = 5,
    TAOPO_SWAMP_TEAR_STONES_TAOPO_SWAMP_VENTS_NORTH = 6,
    TAOPO_SWAMP_TEAR_STONES_TAOPO_SWAMP_VENTS_SOUTH = 7,
};

// SceneIdTaopoSwampFlower's doors and entrances: a door's one number names both
// ways.
enum
{
    TAOPO_SWAMP_FLOWER_TAOPO_SWAMP_VENTS_WEST_A         = 1,
    TAOPO_SWAMP_FLOWER_TAOPO_SWAMP_VENTS_EAST_A         = 2,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_WEST_B    = 10,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_WEST_C    = 11,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_SOUTHEAST = 12,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_B    = 13,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_C    = 14,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_D    = 15,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_E    = 16,
};

// SceneIdTaopoSwampVents's doors and entrances: a door's one number names both
// ways.
enum
{
    TAOPO_SWAMP_VENTS_TAOPO_SWAMP_FLOWER_WEST_A     = 1,
    TAOPO_SWAMP_VENTS_TAOPO_SWAMP_TEAR_STONES_NORTH = 2,
    TAOPO_SWAMP_VENTS_TAOPO_SWAMP_TEAR_STONES_SOUTH = 3,
    TAOPO_SWAMP_VENTS_TAOPO_SWAMP_FLOWER_EAST_A     = 4,
};

// SceneIdTaopoSwampVents's exits that no entrance shares a number with.
enum
{
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_WEST_B    = 10,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_WEST_C    = 11,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_SOUTHEAST = 12,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_B    = 13,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_C    = 14,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_D    = 15,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_E    = 16,
};

// SceneIdTaopoSwampPool's doors and entrances: a door's one number names both
// ways.
enum
{
    TAOPO_SWAMP_POOL_TAOPO_SWAMP_ICE_PILLAR = 1,
    TAOPO_SWAMP_POOL_TAOPO_SWAMP_MUD        = 4,
};

// SceneIdTaopoSwampIcePillar's doors and entrances: a door's one number names
// both ways.
enum
{
    TAOPO_SWAMP_ICE_PILLAR_TAOPO_SWAMP_POOL           = 1,
    TAOPO_SWAMP_ICE_PILLAR_TAOPO_SWAMP_ROPE_SOUTH     = 2,
    TAOPO_SWAMP_ICE_PILLAR_TAOPO_SWAMP_ROPE_NORTHWEST = 3,
};

// SceneIdTaopoSwampIcePillar's exits that no entrance shares a number with.
enum
{
    TAOPO_SWAMP_ICE_PILLAR_TO_TAOPO_SWAMP_ROPE_EAST_A = 10,
    TAOPO_SWAMP_ICE_PILLAR_TO_TAOPO_SWAMP_ROPE_EAST_B = 12,
};

// SceneIdTaopoSwampRope's doors and entrances: a door's one number names both
// ways.
enum
{
    TAOPO_SWAMP_ROPE_TAOPO_SWAMP_LAVA_STREAM          = 1,
    TAOPO_SWAMP_ROPE_TAOPO_SWAMP_ICE_PILLAR_SOUTH     = 2,
    TAOPO_SWAMP_ROPE_TAOPO_SWAMP_ICE_PILLAR_NORTHWEST = 3,
    TAOPO_SWAMP_ROPE_FROM_TAOPO_SWAMP_ICE_PILLAR_EAST = 9,
};

// SceneIdTaopoSwampLavaRocks's doors and entrances: a door's one number names
// both ways.
enum
{
    TAOPO_SWAMP_LAVA_ROCKS_TAOPO_SWAMP_LAVA_STREAM_EAST = 3,
    TAOPO_SWAMP_LAVA_ROCKS_TAOPO_SWAMP_LAVA_STREAM_WEST = 4,
};

// SceneIdTaopoSwampLavaStream's doors and entrances: a door's one number names
// both ways.
enum
{
    TAOPO_SWAMP_LAVA_STREAM_TAOPO_SWAMP_ROPE            = 1,
    TAOPO_SWAMP_LAVA_STREAM_TAOPO_SWAMP_STAR_DUST       = 2,
    TAOPO_SWAMP_LAVA_STREAM_TAOPO_SWAMP_LAVA_ROCKS_EAST = 3,
    TAOPO_SWAMP_LAVA_STREAM_TAOPO_SWAMP_LAVA_ROCKS_WEST = 4,
};

// SceneIdTaopoSwampStarDust's doors and entrances: a door's one number names
// both ways.
enum
{
    TAOPO_SWAMP_STAR_DUST_TAOPO_SWAMP_LAVA_STREAM = 2,
};

#endif
