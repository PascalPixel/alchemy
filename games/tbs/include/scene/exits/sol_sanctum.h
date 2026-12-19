#ifndef ALCHEMY_SCENE_EXITS_SOL_SANCTUM_H
#define ALCHEMY_SCENE_EXITS_SOL_SANCTUM_H

// SceneIdValeEruption's doors and entrances: a door's one number names both
// ways.
enum
{
    VALE_ERUPTION_FROM_SOL_ENTRANCE = 15,
};

// SceneIdValeEruption's exits that no entrance shares a number with.
enum
{
    VALE_ERUPTION_TO_SANCTUM = 1,
};

// SceneIdSolSanctumLunaSolRooms's doors and entrances: a door's one number
// names both ways.
enum
{
    SOL_SANCTUM_LUNA_SOL_ROOMS_SOL_SANCTUM_RELIEFS = 1,
    SOL_SANCTUM_LUNA_SOL_ROOMS_SOL_SANCTUM_STATUE  = 2,
    SOL_SANCTUM_LUNA_SOL_ROOMS_UNUSED              = 3, // no exit leads here
    SOL_SANCTUM_LUNA_SOL_ROOMS_FROM_SOL_SANCTUM_STATUE_TRAP_DISARMED  = 4,
    SOL_SANCTUM_LUNA_SOL_ROOMS_FROM_SOL_SANCTUM_STATUE_TRAP_TRIGGERED = 5,
    SOL_SANCTUM_LUNA_SOL_ROOMS_FROM_SOL_SANCTUM_STATUE_LIGHTS_SHOWN   = 6,
    SOL_SANCTUM_LUNA_SOL_ROOMS_FROM_SOL_SANCTUM_STATUE_UNUSED         = 7,
    SOL_SANCTUM_LUNA_SOL_ROOMS_FROM_SOL_SANCTUM_ERUPTION              = 8,
};

// SceneIdSolSanctumLunaSolRooms's exits that no entrance shares a number with.
enum
{
    SOL_SANCTUM_LUNA_SOL_ROOMS_TO_SOL_SANCTUM_STATUE_TRAP_DISARMED  = 3,
    SOL_SANCTUM_LUNA_SOL_ROOMS_TO_SOL_SANCTUM_STATUE_TRAP_TRIGGERED = 4,
    SOL_SANCTUM_LUNA_SOL_ROOMS_TO_SOL_SANCTUM_STATUE_LIGHTS_SHOWN   = 5,
    SOL_SANCTUM_LUNA_SOL_ROOMS_TO_SOL_SANCTUM_STATUE_UNUSED         = 6,
    SOL_SANCTUM_LUNA_SOL_ROOMS_TO_SOL_SANCTUM_ELEMENTAL_STAR_ROOM   = 7,
    SOL_SANCTUM_LUNA_SOL_ROOMS_TO_BATTLE                            = 10,
};

// SceneIdSolSanctumStatue's doors and entrances: a door's one number names both
// ways.
enum
{
    SOL_SANCTUM_STATUE_FROM_VALE_PLAZA                           = 0,
    SOL_SANCTUM_STATUE_SOL_SANCTUM_LUNA_SOL_ROOMS                = 1,
    SOL_SANCTUM_STATUE_SOL_SANCTUM_PSYNERGY_STONE                = 2,
    SOL_SANCTUM_STATUE_SOL_SANCTUM_LUNA_SOL_ROOMS_TRAP_DISARMED  = 3,
    SOL_SANCTUM_STATUE_SOL_SANCTUM_LUNA_SOL_ROOMS_TRAP_TRIGGERED = 4,
    SOL_SANCTUM_STATUE_SOL_SANCTUM_LUNA_SOL_ROOMS_LIGHTS_SHOWN   = 5,
    SOL_SANCTUM_STATUE_SOL_SANCTUM_LUNA_SOL_ROOMS_UNUSED         = 6,
    SOL_SANCTUM_STATUE_DEBUG_FROM_SOL_SANCTUM_LUNA_SOL_ROOMS =
        99, // Where the Luna and Sol rooms' script exits arrive, at (576, 136)
            // facing south, once more. No exit leads to it: only the debug
            // scene selector, which exits to any entrance from 0 to 99, reaches
            // it.
};

// SceneIdSolSanctumStatue's exits that no entrance shares a number with.
enum
{
    SOL_SANCTUM_STATUE_TO_BATTLE = 10,
};

// SceneIdSolSanctumPsynergyStone's doors and entrances: a door's one number
// names both ways.
enum
{
    SOL_SANCTUM_PSYNERGY_STONE_SOL_SANCTUM_STATUE = 1,
};

// SceneIdSolSanctumMaze's doors and entrances: a door's one number names both
// ways.
enum
{
    SOL_SANCTUM_MAZE_SOL_SANCTUM_RELIEFS_SOUTH = 1,
    SOL_SANCTUM_MAZE_SOL_SANCTUM_RELIEFS_NORTH = 2,
};

// SceneIdSolSanctumCorridor's doors and entrances: a door's one number names
// both ways.
enum
{
    SOL_SANCTUM_CORRIDOR_SOL_SANCTUM_RELIEFS_EAST = 1,
    SOL_SANCTUM_CORRIDOR_SOL_SANCTUM_RELIEFS_WEST = 2,
};

// SceneIdSolSanctumReliefs's doors and entrances: a door's one number names
// both ways.
enum
{
    SOL_SANCTUM_RELIEFS_SOL_SANCTUM_CORRIDOR_WEST         = 1,
    SOL_SANCTUM_RELIEFS_CHEST_ROOM_STATUE_HALL            = 2,
    SOL_SANCTUM_RELIEFS_STATUE_NOOK_STATUE_HALL           = 3,
    SOL_SANCTUM_RELIEFS_STEPPING_STONE_ROOM_ENTRANCE_ROOM = 4,
    SOL_SANCTUM_RELIEFS_SOL_SANCTUM_CORRIDOR_EAST         = 5,
    SOL_SANCTUM_RELIEFS_STEPS_ROOM_STATUE_HALL            = 6,
    SOL_SANCTUM_RELIEFS_SOL_SANCTUM_MAZE_WEST             = 7,
    SOL_SANCTUM_RELIEFS_SOL_ENTRANCE                      = 8,
    SOL_SANCTUM_RELIEFS_ENTRANCE_ROOM_STEPPING_STONE_ROOM = 9,
    SOL_SANCTUM_RELIEFS_ROUND_PASSAGE_SECOND_RELIEF_ROOM  = 10,
    SOL_SANCTUM_RELIEFS_STATUE_HALL_CHEST_ROOM            = 11,
    SOL_SANCTUM_RELIEFS_STATUE_HALL_STATUE_NOOK           = 12,
    SOL_SANCTUM_RELIEFS_STATUE_HALL_STEPS_ROOM            = 13,
    SOL_SANCTUM_RELIEFS_SOL_SANCTUM_MAZE_EAST             = 14,
    SOL_SANCTUM_RELIEFS_SECOND_RELIEF_ROOM_ROUND_PASSAGE  = 15,
    SOL_SANCTUM_RELIEFS_SOL_SANCTUM_LUNA_SOL_ROOMS        = 16,
};

// SceneIdSolSanctumElementalStarRoom's doors and entrances: a door's one number
// names both ways.
enum
{
    SOL_SANCTUM_ELEMENTAL_STAR_ROOM_FROM_SOL_SANCTUM_LUNA_SOL_ROOMS = 10,
};

// SceneIdSolSanctumElementalStarRoom's exits that no entrance shares a number
// with.
enum
{
    SOL_SANCTUM_ELEMENTAL_STAR_ROOM_TO_SOL_SANCTUM_ERUPTION = 2,
};

// SceneIdSolSanctumEruption's doors and entrances: a door's one number names
// both ways.
enum
{
    SOL_SANCTUM_ERUPTION_FROM_SOL_SANCTUM_ELEMENTAL_STAR_ROOM = 10,
};

// SceneIdSolSanctumEruption's exits that no entrance shares a number with.
enum
{
    SOL_SANCTUM_ERUPTION_TO_SOL_SANCTUM_LUNA_SOL_ROOMS = 5,
};

// SceneIdSolEntrance's doors and entrances: a door's one number names both
// ways.
enum
{
    SOL_ENTRANCE_VALE                = 1,
    SOL_ENTRANCE_SOL_SANCTUM_RELIEFS = 2,
};

#endif
