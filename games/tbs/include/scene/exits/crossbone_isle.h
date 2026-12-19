#ifndef ALCHEMY_SCENE_EXITS_CROSSBONE_ISLE_H
#define ALCHEMY_SCENE_EXITS_CROSSBONE_ISLE_H

// SceneIdCrossboneIsle's doors and entrances: a door's one number names both
// ways.
enum
{
    CROSSBONE_ISLE_WORLD_MAP                    = 1,
    CROSSBONE_ISLE_CROSSBONE_ISLE_CAVE_ENTRANCE = 2,
};

// SceneIdCrossboneIsleCaveEntrance's doors and entrances: a door's one number
// names both ways.
enum
{
    CROSSBONE_ISLE_CAVE_ENTRANCE_CROSSBONE_ISLE             = 1,
    CROSSBONE_ISLE_CAVE_ENTRANCE_CROSSBONE_ISLE_FIRST_FLOOR = 2,
};

// SceneIdCrossboneIsleSteppingStones's doors and entrances: a door's one number
// names both ways.
enum
{
    CROSSBONE_ISLE_STEPPING_STONES_CROSSBONE_ISLE_FIRST_FLOOR_EAST = 1,
    CROSSBONE_ISLE_STEPPING_STONES_CROSSBONE_ISLE_FIRST_FLOOR_WEST = 2,
};

// SceneIdCrossboneIsleIcePillars's doors and entrances: a door's one number
// names both ways.
enum
{
    CROSSBONE_ISLE_ICE_PILLARS_CROSSBONE_ISLE_SECOND_FLOOR_EAST = 1,
    CROSSBONE_ISLE_ICE_PILLARS_CROSSBONE_ISLE_SECOND_FLOOR_WEST = 2,
};

// SceneIdCrossboneIsleKeys's doors and entrances: a door's one number names
// both ways.
enum
{
    CROSSBONE_ISLE_KEYS_CROSSBONE_ISLE_THIRD_FLOOR_EAST = 1,
    CROSSBONE_ISLE_KEYS_CROSSBONE_ISLE_THIRD_FLOOR_WEST = 2,
};

// SceneIdCrossboneIsleStatues's doors and entrances: a door's one number names
// both ways.
enum
{
    CROSSBONE_ISLE_STATUES_CROSSBONE_ISLE_FOURTH_FLOOR_EAST = 1,
    CROSSBONE_ISLE_STATUES_CROSSBONE_ISLE_FOURTH_FLOOR_WEST = 2,
};

// SceneIdCrossboneIsleFloodgate's doors and entrances: a door's one number
// names both ways.
enum
{
    CROSSBONE_ISLE_FLOODGATE_CROSSBONE_ISLE_FIFTH_FLOOR_EAST = 1,
    CROSSBONE_ISLE_FLOODGATE_CROSSBONE_ISLE_FIFTH_FLOOR_WEST = 2,
};

// SceneIdCrossboneIsleBane's doors and entrances: a door's one number names
// both ways.
enum
{
    CROSSBONE_ISLE_BANE_CROSSBONE_ISLE_SIXTH_FLOOR_EAST = 1,
    CROSSBONE_ISLE_BANE_CROSSBONE_ISLE_SIXTH_FLOOR_WEST = 2,
};

// SceneIdCrossboneIsleStackedPillars's doors and entrances: a door's one number
// names both ways.
enum
{
    CROSSBONE_ISLE_STACKED_PILLARS_CROSSBONE_ISLE_SEVENTH_FLOOR_EAST = 1,
    CROSSBONE_ISLE_STACKED_PILLARS_CROSSBONE_ISLE_SEVENTH_FLOOR_WEST = 2,
};

// SceneIdCrossboneIsleDragonStatue's doors and entrances: a door's one number
// names both ways.
enum
{
    CROSSBONE_ISLE_DRAGON_STATUE_CROSSBONE_ISLE_EIGHTH_FLOOR_EAST = 1,
    CROSSBONE_ISLE_DRAGON_STATUE_CROSSBONE_ISLE_EIGHTH_FLOOR_WEST = 2,
};

// SceneIdCrossboneIsleFloatingLogs's doors and entrances: a door's one number
// names both ways.
enum
{
    CROSSBONE_ISLE_FLOATING_LOGS_CROSSBONE_ISLE_NINTH_FLOOR_EAST = 1,
    CROSSBONE_ISLE_FLOATING_LOGS_CROSSBONE_ISLE_NINTH_FLOOR_WEST = 2,
    CROSSBONE_ISLE_FLOATING_LOGS_MIDDLE =
        99, // The middle of the room, facing south. No exit leads to it: only
            // the debug scene selector, which exits to any entrance from 0 to
            // 99, reaches it.
};

// SceneIdCrossboneIslePier's doors and entrances: a door's one number names
// both ways.
enum
{
    CROSSBONE_ISLE_PIER_CROSSBONE_ISLE_NINTH_FLOOR = 1,
    CROSSBONE_ISLE_PIER_PIRATE_SHIP                = 2,
};

// SceneIdPirateShip's doors and entrances: a door's one number names both ways.
enum
{
    PIRATE_SHIP_CROSSBONE_ISLE_PIER = 1,
};

// SceneIdCrossboneIsleFirstFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    CROSSBONE_ISLE_FIRST_FLOOR_CROSSBONE_ISLE_CAVE_ENTRANCE        = 1,
    CROSSBONE_ISLE_FIRST_FLOOR_CROSSBONE_ISLE_SECOND_FLOOR         = 2,
    CROSSBONE_ISLE_FIRST_FLOOR_CROSSBONE_ISLE_STEPPING_STONES_EAST = 3,
    CROSSBONE_ISLE_FIRST_FLOOR_CROSSBONE_ISLE_STEPPING_STONES_WEST = 4,
};

// SceneIdCrossboneIsleSecondFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    CROSSBONE_ISLE_SECOND_FLOOR_CROSSBONE_ISLE_FIRST_FLOOR      = 1,
    CROSSBONE_ISLE_SECOND_FLOOR_CROSSBONE_ISLE_THIRD_FLOOR      = 2,
    CROSSBONE_ISLE_SECOND_FLOOR_CROSSBONE_ISLE_ICE_PILLARS_EAST = 3,
    CROSSBONE_ISLE_SECOND_FLOOR_CROSSBONE_ISLE_ICE_PILLARS_WEST = 4,
};

// SceneIdCrossboneIsleThirdFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    CROSSBONE_ISLE_THIRD_FLOOR_CROSSBONE_ISLE_SECOND_FLOOR = 1,
    CROSSBONE_ISLE_THIRD_FLOOR_CROSSBONE_ISLE_FOURTH_FLOOR = 2,
    CROSSBONE_ISLE_THIRD_FLOOR_CROSSBONE_ISLE_KEYS_EAST    = 3,
    CROSSBONE_ISLE_THIRD_FLOOR_CROSSBONE_ISLE_KEYS_WEST    = 4,
};

// SceneIdCrossboneIsleFourthFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    CROSSBONE_ISLE_FOURTH_FLOOR_CROSSBONE_ISLE_THIRD_FLOOR  = 1,
    CROSSBONE_ISLE_FOURTH_FLOOR_CROSSBONE_ISLE_FIFTH_FLOOR  = 2,
    CROSSBONE_ISLE_FOURTH_FLOOR_CROSSBONE_ISLE_STATUES_EAST = 3,
    CROSSBONE_ISLE_FOURTH_FLOOR_CROSSBONE_ISLE_STATUES_WEST = 4,
};

// SceneIdCrossboneIsleFifthFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    CROSSBONE_ISLE_FIFTH_FLOOR_CROSSBONE_ISLE_FOURTH_FLOOR   = 1,
    CROSSBONE_ISLE_FIFTH_FLOOR_CROSSBONE_ISLE_SIXTH_FLOOR    = 2,
    CROSSBONE_ISLE_FIFTH_FLOOR_CROSSBONE_ISLE_FLOODGATE_EAST = 3,
    CROSSBONE_ISLE_FIFTH_FLOOR_CROSSBONE_ISLE_FLOODGATE_WEST = 4,
};

// SceneIdCrossboneIsleSixthFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    CROSSBONE_ISLE_SIXTH_FLOOR_CROSSBONE_ISLE_FIFTH_FLOOR   = 1,
    CROSSBONE_ISLE_SIXTH_FLOOR_CROSSBONE_ISLE_SEVENTH_FLOOR = 2,
    CROSSBONE_ISLE_SIXTH_FLOOR_CROSSBONE_ISLE_BANE_EAST     = 3,
    CROSSBONE_ISLE_SIXTH_FLOOR_CROSSBONE_ISLE_BANE_WEST     = 4,
};

// SceneIdCrossboneIsleSeventhFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    CROSSBONE_ISLE_SEVENTH_FLOOR_CROSSBONE_ISLE_SIXTH_FLOOR          = 1,
    CROSSBONE_ISLE_SEVENTH_FLOOR_CROSSBONE_ISLE_EIGHTH_FLOOR         = 2,
    CROSSBONE_ISLE_SEVENTH_FLOOR_CROSSBONE_ISLE_STACKED_PILLARS_EAST = 3,
    CROSSBONE_ISLE_SEVENTH_FLOOR_CROSSBONE_ISLE_STACKED_PILLARS_WEST = 4,
};

// SceneIdCrossboneIsleEighthFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    CROSSBONE_ISLE_EIGHTH_FLOOR_CROSSBONE_ISLE_SEVENTH_FLOOR      = 1,
    CROSSBONE_ISLE_EIGHTH_FLOOR_CROSSBONE_ISLE_NINTH_FLOOR        = 2,
    CROSSBONE_ISLE_EIGHTH_FLOOR_CROSSBONE_ISLE_DRAGON_STATUE_EAST = 3,
    CROSSBONE_ISLE_EIGHTH_FLOOR_CROSSBONE_ISLE_DRAGON_STATUE_WEST = 4,
};

// SceneIdCrossboneIsleNinthFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    CROSSBONE_ISLE_NINTH_FLOOR_CROSSBONE_ISLE_EIGHTH_FLOOR       = 1,
    CROSSBONE_ISLE_NINTH_FLOOR_CROSSBONE_ISLE_PIER               = 2,
    CROSSBONE_ISLE_NINTH_FLOOR_CROSSBONE_ISLE_FLOATING_LOGS_EAST = 3,
    CROSSBONE_ISLE_NINTH_FLOOR_CROSSBONE_ISLE_FLOATING_LOGS_WEST = 4,
};

#endif
