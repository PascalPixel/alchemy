#ifndef ALCHEMY_SCENE_EXITS_GOMA_CAVE_H
#define ALCHEMY_SCENE_EXITS_GOMA_CAVE_H

// SceneIdGomaCaveEntrance's doors and entrances: a door's one number names both
// ways.
enum
{
    GOMA_CAVE_ENTRANCE_FROM_WORLD_MAP        = 1,
    GOMA_CAVE_ENTRANCE_FROM_GOMA_CAVE_STREAM = 2,
};

// SceneIdGomaCaveEntrance's exits that no entrance shares a number with.
enum
{
    GOMA_CAVE_ENTRANCE_TO_GOMA_CAVE_STREAM = 1,
    GOMA_CAVE_ENTRANCE_TO_WORLD_MAP        = 2,
};

// SceneIdGomaCavePond's doors and entrances: a door's one number names both
// ways.
enum
{
    GOMA_CAVE_POND_GOMA_CAVE_PILLAR_WEST  = 1,
    GOMA_CAVE_POND_GOMA_CAVE_PILLAR_SOUTH = 2,
    GOMA_CAVE_POND_GOMA_CAVE_PILLAR_EAST  = 3,
};

// SceneIdGomaCavePillar's doors and entrances: a door's one number names both
// ways.
enum
{
    GOMA_CAVE_PILLAR_GOMA_CAVE_STREAM_WEST      = 1,
    GOMA_CAVE_PILLAR_FROM_GOMA_CAVE_STREAM_EAST = 2,
    GOMA_CAVE_PILLAR_FROM_GOMA_CAVE_POND_EAST   = 3,
    GOMA_CAVE_PILLAR_FROM_GOMA_CAVE_POND_WEST   = 4,
    GOMA_CAVE_PILLAR_FROM_GOMA_CAVE_POND_SOUTH  = 5,
};

// SceneIdGomaCavePillar's exits that no entrance shares a number with.
enum
{
    GOMA_CAVE_PILLAR_TO_GOMA_CAVE_POND_WEST   = 2,
    GOMA_CAVE_PILLAR_TO_GOMA_CAVE_POND_SOUTH  = 3,
    GOMA_CAVE_PILLAR_TO_GOMA_CAVE_POND_EAST   = 4,
    GOMA_CAVE_PILLAR_TO_GOMA_CAVE_STREAM_EAST = 5,
};

// SceneIdGomaCaveStream's doors and entrances: a door's one number names both
// ways.
enum
{
    GOMA_CAVE_STREAM_GOMA_CAVE_ENTRANCE    = 1,
    GOMA_CAVE_STREAM_GOMA_CAVE_PILLAR_WEST = 2,
    GOMA_CAVE_STREAM_GOMA_CAVE_PILLAR_EAST = 3,
    GOMA_CAVE_STREAM_GOMA_CAVE_BRIDGE      = 4,
    GOMA_CAVE_STREAM_CHEST_CAVE_VALE_PLAZA = 5,
};

// SceneIdGomaCaveBridge's doors and entrances: a door's one number names both
// ways.
enum
{
    GOMA_CAVE_BRIDGE_GOMA_CAVE_STREAM = 1,
    GOMA_CAVE_BRIDGE_WORLD_MAP        = 2,
};

#endif
