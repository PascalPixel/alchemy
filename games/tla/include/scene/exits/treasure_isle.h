#ifndef ALCHEMY_SCENE_EXITS_TREASURE_ISLE_H
#define ALCHEMY_SCENE_EXITS_TREASURE_ISLE_H

// SceneIdTreasureIsleEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    TREASURE_ISLE_ENTRANCE_WORLD_MAP            = 1,
    TREASURE_ISLE_ENTRANCE_TREASURE_ISLE_CHESTS = 8,
};

// SceneIdTreasureIsleChests's doors and entrances: a door's one number names
// both ways.
enum
{
    TREASURE_ISLE_CHESTS_TREASURE_ISLE_ENTRANCE         = 1,
    TREASURE_ISLE_CHESTS_TREASURE_ISLE_SPIKY_ROCKS_EAST = 4,
    TREASURE_ISLE_CHESTS_TREASURE_ISLE_SPIKY_ROCKS_WEST = 5,
};

// SceneIdTreasureIsleSpikyRocks's doors and entrances: a door's one number
// names both ways.
enum
{
    TREASURE_ISLE_SPIKY_ROCKS_TREASURE_ISLE_CHESTS_EAST = 1,
    TREASURE_ISLE_SPIKY_ROCKS_TREASURE_ISLE_CHESTS_WEST = 2,
    TREASURE_ISLE_SPIKY_ROCKS_TREASURE_ISLE_GALE        = 5,
};

// SceneIdTreasureIsleGale's doors and entrances: a door's one number names both
// ways.
enum
{
    TREASURE_ISLE_GALE_TREASURE_ISLE_SPIKY_ROCKS = 1,
    TREASURE_ISLE_GALE_TREASURE_ISLE_GUARDIAN    = 6,
};

// SceneIdTreasureIsleGuardian's doors and entrances: a door's one number names
// both ways.
enum
{
    TREASURE_ISLE_GUARDIAN_TREASURE_ISLE_GALE = 1,
};

#endif
