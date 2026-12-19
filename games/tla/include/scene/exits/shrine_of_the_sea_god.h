#ifndef ALCHEMY_SCENE_EXITS_SHRINE_OF_THE_SEA_GOD_H
#define ALCHEMY_SCENE_EXITS_SHRINE_OF_THE_SEA_GOD_H

// SceneIdShrineOfTheSeaGodEntrance's doors and entrances: a door's one number
// names both ways.
enum
{
    SHRINE_OF_THE_SEA_GOD_ENTRANCE_SHRINE_OF_THE_SEA_GOD_CROSSROADS = 1,
    SHRINE_OF_THE_SEA_GOD_ENTRANCE_SHRINE_OF_THE_SEA_GOD_SIDE_ROOM  = 2,
    SHRINE_OF_THE_SEA_GOD_ENTRANCE_WORLD_MAP                        = 3,
};

// SceneIdShrineOfTheSeaGodSideRoom's doors and entrances: a door's one number
// names both ways.
enum
{
    SHRINE_OF_THE_SEA_GOD_SIDE_ROOM_SHRINE_OF_THE_SEA_GOD_ENTRANCE = 1,
};

// SceneIdShrineOfTheSeaGodCrossroads's doors and entrances: a door's one number
// names both ways.
enum
{
    SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES = 1,
    SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_ISLAND_WEST    = 2,
    SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_ISLAND_EAST    = 3,
    SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS     = 4,
    SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_ENTRANCE       = 5,
};

// SceneIdShrineOfTheSeaGodFootprints's doors and entrances: a door's one number
// names both ways.
enum
{
    SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_CROSSROADS       = 1,
    SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_BREATH_NORTHEAST = 2,
    SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_BREATH_SOUTHEAST = 3,
    SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_BREATH_WEST      = 4,
};

// SceneIdShrineOfTheSeaGodBreath's doors and entrances: a door's one number
// names both ways.
enum
{
    SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_EXTERIOR             = 1,
    SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_NORTHEAST = 2,
    SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_WEST      = 3,
    SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SOUTHEAST = 4,
};

// SceneIdShrineOfTheSeaGodExterior's doors and entrances: a door's one number
// names both ways.
enum
{
    SHRINE_OF_THE_SEA_GOD_EXTERIOR_SHRINE_OF_THE_SEA_GOD_BREATH         = 1,
    SHRINE_OF_THE_SEA_GOD_EXTERIOR_SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES = 2,
};

// SceneIdShrineOfTheSeaGodBrokenBridges's doors and entrances: a door's one
// number names both ways.
enum
{
    SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES_SHRINE_OF_THE_SEA_GOD_EXTERIOR   = 1,
    SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES_SHRINE_OF_THE_SEA_GOD_CROSSROADS = 2,
};

// SceneIdShrineOfTheSeaGodIsland's doors and entrances: a door's one number
// names both ways.
enum
{
    SHRINE_OF_THE_SEA_GOD_ISLAND_SHRINE_OF_THE_SEA_GOD_CROSSROADS_WEST = 1,
    SHRINE_OF_THE_SEA_GOD_ISLAND_SHRINE_OF_THE_SEA_GOD_CROSSROADS_EAST = 2,
    SHRINE_OF_THE_SEA_GOD_ISLAND_SHRINE_OF_THE_SEA_GOD_STATUE          = 3,
};

// SceneIdShrineOfTheSeaGodStatue's doors and entrances: a door's one number
// names both ways.
enum
{
    SHRINE_OF_THE_SEA_GOD_STATUE_SHRINE_OF_THE_SEA_GOD_ISLAND        = 1,
    SHRINE_OF_THE_SEA_GOD_STATUE_SHRINE_OF_THE_SEA_GOD_LADDERS_SOUTH = 2,
};

// SceneIdShrineOfTheSeaGodLadders's doors and entrances: a door's one number
// names both ways.
enum
{
    SHRINE_OF_THE_SEA_GOD_LADDERS_FROM_SHRINE_OF_THE_SEA_GOD_STATUE_NORTH = 40,
    SHRINE_OF_THE_SEA_GOD_LADDERS_FROM_SHRINE_OF_THE_SEA_GOD_RIGHT_PRONG_EAST =
        41,
};

// SceneIdShrineOfTheSeaGodLadders's exits that no entrance shares a number
// with.
enum
{
    SHRINE_OF_THE_SEA_GOD_LADDERS_TO_SHRINE_OF_THE_SEA_GOD_STATUE_SOUTH     = 1,
    SHRINE_OF_THE_SEA_GOD_LADDERS_TO_SHRINE_OF_THE_SEA_GOD_RIGHT_PRONG_WEST = 2,
};

// SceneIdShrineOfTheSeaGodRightProng's doors and entrances: a door's one number
// names both ways.
enum
{
    SHRINE_OF_THE_SEA_GOD_RIGHT_PRONG_FROM_SHRINE_OF_THE_SEA_GOD_LADDERS_WEST =
        40,
};

// SceneIdShrineOfTheSeaGodRightProng's exits that no entrance shares a number
// with.
enum
{
    SHRINE_OF_THE_SEA_GOD_RIGHT_PRONG_TO_SHRINE_OF_THE_SEA_GOD_LADDERS_EAST = 1,
};

#endif
