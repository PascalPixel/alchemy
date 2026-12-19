#ifndef ALCHEMY_SCENE_EXITS_IMIL_H
#define ALCHEMY_SCENE_EXITS_IMIL_H

// SceneIdImil's doors and entrances: a door's one number names both ways.
enum
{
    IMIL_HOUSE_SOUTHWEST          = 1,
    // at the village's east edge, facing west; no exit leads here
    IMIL_EAST_UNUSED              = 2,
    IMIL_HOUSE_WEST               = 3,
    IMIL_HOUSE_NORTHEAST          = 4,
    IMIL_ICE_ROOMS_EAST           = 5,
    IMIL_ICE_ROOMS_NORTHEAST      = 6,
    IMIL_FROM_ICE_ROOMS_WEST      = 7,
    IMIL_FROM_ICE_ROOMS_SOUTHWEST = 8,
    IMIL_FROM_IMIL_FALLS_CAVE     = 9,
};

// SceneIdImil's exits that no entrance shares a number with.
enum
{
    IMIL_TO_INN             = 2,
    IMIL_TO_IMIL_FALLS_CAVE = 8,
    IMIL_TO_WORLD_MAP_SOUTH = 11,
    IMIL_TO_WORLD_MAP_NORTH = 12,
};

// SceneIdIceRooms's doors and entrances: a door's one number names both ways.
enum
{
    ICE_ROOMS_HOUSE_SOUTHWEST     = 1, // the room behind Imil's house southwest
                                       // door; through IMIL_HOUSE_SOUTHWEST
    ICE_ROOMS_IMIL_WEST_SOUTHWEST = 2,
    ICE_ROOMS_HOUSE_WEST =
        3, // the room behind Imil's house west door; through IMIL_HOUSE_WEST
    // the room behind Imil's house northeast door; through IMIL_HOUSE_NORTHEAST
    ICE_ROOMS_HOUSE_NORTHEAST     = 4,
    ICE_ROOMS_INN                 = 5,
    ICE_ROOMS_INN_UPSTAIRS_INN    = 6,
    ICE_ROOMS_IMIL_EAST_NORTHEAST = 7,
    ICE_ROOMS_INN_INN_UPSTAIRS    = 8,
};

// SceneIdIceRooms's exits that no entrance shares a number with.
enum
{
    ICE_ROOMS_HOUSE_WEST_TO_IMIL      = 1,
    ICE_ROOMS_TO_IMIL_EAST            = 3,
    ICE_ROOMS_TO_IMIL                 = 4,
    ICE_ROOMS_TO_IMIL_SOUTH_SOUTHWEST = 5,
};

// SceneIdImilFallsCave's doors and entrances: a door's one number names both
// ways.
enum
{
    IMIL_FALLS_CAVE_IMIL = 1,
};

#endif
