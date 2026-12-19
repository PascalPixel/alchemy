#ifndef ALCHEMY_SCENE_EXITS_YAMPI_DESERT_H
#define ALCHEMY_SCENE_EXITS_YAMPI_DESERT_H

// SceneIdYampiDesertEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    YAMPI_DESERT_ENTRANCE_WORLD_MAP           = 1,
    YAMPI_DESERT_ENTRANCE_YAMPI_DESERT_SPRING = 2,
};

// SceneIdYampiDesertSpring's doors and entrances: a door's one number names
// both ways.
enum
{
    YAMPI_DESERT_SPRING_YAMPI_DESERT_ENTRANCE          = 1,
    YAMPI_DESERT_SPRING_YAMPI_DESERT_PUDDLES           = 2,
    YAMPI_DESERT_SPRING_YAMPI_DESERT_SPRING_CAVE_NORTH = 3,
    YAMPI_DESERT_SPRING_YAMPI_DESERT_BLITZ             = 4,
    YAMPI_DESERT_SPRING_YAMPI_DESERT_SPRING_CAVE_SOUTH = 5,
};

// SceneIdYampiDesertBlitz's doors and entrances: a door's one number names both
// ways.
enum
{
    YAMPI_DESERT_BLITZ_YAMPI_DESERT_SPRING         = 1,
    YAMPI_DESERT_BLITZ_YAMPI_DESERT_PSYNERGY_STONE = 2,
};

// SceneIdYampiDesertPsynergyStone's doors and entrances: a door's one number
// names both ways.
enum
{
    YAMPI_DESERT_PSYNERGY_STONE_YAMPI_DESERT_BLITZ         = 1,
    YAMPI_DESERT_PSYNERGY_STONE_YAMPI_DESERT_KING_SCORPION = 4,
};

// SceneIdYampiDesertKingScorpion's doors and entrances: a door's one number
// names both ways.
enum
{
    YAMPI_DESERT_KING_SCORPION_YAMPI_DESERT_PSYNERGY_STONE = 1,
    YAMPI_DESERT_KING_SCORPION_YAMPI_DESERT_SCORPION_PIT   = 4,
};

// SceneIdYampiDesertPuddles's doors and entrances: a door's one number names
// both ways.
enum
{
    YAMPI_DESERT_PUDDLES_YAMPI_DESERT_SPRING = 1,
    YAMPI_DESERT_PUDDLES_YAMPI_DESERT_CAVERN = 2,
};

// SceneIdYampiDesertSandPass's doors and entrances: a door's one number names
// both ways.
enum
{
    YAMPI_DESERT_SAND_PASS_YAMPI_DESERT_CAVERN      = 1,
    YAMPI_DESERT_SAND_PASS_YAMPI_DESERT_SAND_SLIDES = 2,
};

// SceneIdYampiDesertSandSlides's doors and entrances: a door's one number names
// both ways.
enum
{
    YAMPI_DESERT_SAND_SLIDES_YAMPI_DESERT_SAND_PASS     = 1,
    YAMPI_DESERT_SAND_SLIDES_WORLD_MAP                  = 2,
    YAMPI_DESERT_SAND_SLIDES_YAMPI_DESERT_SOUTH_EXIT    = 3,
    YAMPI_DESERT_SAND_SLIDES_YAMPI_DESERT_CAVE_ENTRANCE = 4,
};

// SceneIdYampiDesertSouthExit's doors and entrances: a door's one number names
// both ways.
enum
{
    YAMPI_DESERT_SOUTH_EXIT_YAMPI_DESERT_SAND_SLIDES = 1,
    YAMPI_DESERT_SOUTH_EXIT_WORLD_MAP                = 2,
};

// SceneIdYampiDesertScorpionPit's doors and entrances: a door's one number
// names both ways.
enum
{
    YAMPI_DESERT_SCORPION_PIT_YAMPI_DESERT_KING_SCORPION = 1,
    YAMPI_DESERT_SCORPION_PIT_AFTER_KING_SCORPION_BATTLE =
        2, // Where the party lands after the King Scorpion's battle.
};

// SceneIdYampiDesertSpringCave's doors and entrances: a door's one number names
// both ways.
enum
{
    YAMPI_DESERT_SPRING_CAVE_YAMPI_DESERT_SPRING_NORTH = 1,
    YAMPI_DESERT_SPRING_CAVE_YAMPI_DESERT_SPRING_SOUTH = 3,
};

// SceneIdYampiDesertCavern's doors and entrances: a door's one number names
// both ways.
enum
{
    YAMPI_DESERT_CAVERN_YAMPI_DESERT_PUDDLES   = 1,
    YAMPI_DESERT_CAVERN_YAMPI_DESERT_SAND_PASS = 2,
};

// SceneIdYampiDesertCaveEntrance's doors and entrances: a door's one number
// names both ways.
enum
{
    YAMPI_DESERT_CAVE_ENTRANCE_YAMPI_DESERT_SAND_SLIDES        = 1,
    YAMPI_DESERT_CAVE_ENTRANCE_YAMPI_DESERT_CAVE_CRYSTAL_SOUTH = 2,
    YAMPI_DESERT_CAVE_ENTRANCE_YAMPI_DESERT_CAVE_CRYSTAL_NORTH = 7,
    YAMPI_DESERT_CAVE_ENTRANCE_YAMPI_DESERT_CAVE_GUARDIAN      = 8,
};

// SceneIdYampiDesertCaveGuardian's doors and entrances: a door's one number
// names both ways.
enum
{
    YAMPI_DESERT_CAVE_GUARDIAN_YAMPI_DESERT_CAVE_ENTRANCE          = 1,
    YAMPI_DESERT_CAVE_GUARDIAN_YAMPI_DESERT_CAVE_CRYSTAL_NORTHWEST = 14,
    YAMPI_DESERT_CAVE_GUARDIAN_YAMPI_DESERT_CAVE_CRYSTAL_SOUTH     = 15,
    YAMPI_DESERT_CAVE_GUARDIAN_YAMPI_DESERT_CAVE_CRYSTAL_SOUTHEAST = 16,
};

// SceneIdYampiDesertCaveCrystal's doors and entrances: a door's one number
// names both ways.
enum
{
    YAMPI_DESERT_CAVE_CRYSTAL_YAMPI_DESERT_CAVE_ENTRANCE_SOUTH     = 1,
    YAMPI_DESERT_CAVE_CRYSTAL_YAMPI_DESERT_CAVE_ENTRANCE_NORTH     = 8,
    YAMPI_DESERT_CAVE_CRYSTAL_YAMPI_DESERT_CAVE_GUARDIAN_SOUTHEAST = 11,
    YAMPI_DESERT_CAVE_CRYSTAL_YAMPI_DESERT_CAVE_GUARDIAN_SOUTH     = 12,
    YAMPI_DESERT_CAVE_CRYSTAL_YAMPI_DESERT_CAVE_GUARDIAN_NORTHWEST = 13,
};

#endif
