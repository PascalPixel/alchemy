#ifndef ALCHEMY_SCENE_EXITS_VALE_H
#define ALCHEMY_SCENE_EXITS_VALE_H

// SceneIdValePrologue's entrances. VALE_PROLOGUE_DEBUG_BY_STONE_BUILDING,
// VALE_PROLOGUE_DEBUG_BY_HILLSIDE_STEPS and VALE_PROLOGUE_DEBUG_BY_WEST_COTTAGE
// are arrivals no exit leads to, which only the debug scene selector reaches
// (it exits to any entrance from 0 to 99).
enum
{
    VALE_PROLOGUE_DEBUG_BY_STONE_BUILDING =
        1, // Before the stone building on the village's north side.
    // At the foot of the stone steps up the hillside to the north-west.
    VALE_PROLOGUE_DEBUG_BY_HILLSIDE_STEPS           = 2,
    VALE_PROLOGUE_VALE_KRADENS_COTTAGE_NORTH        = 3,
    VALE_PROLOGUE_VALE_KRADENS_COTTAGE_SOUTH        = 4,
    VALE_PROLOGUE_FROM_VALE_PLAZA                   = 5,
    VALE_PROLOGUE_FROM_COTTAGE_ROOMS_A_EAST         = 6,
    VALE_PROLOGUE_FROM_COTTAGE_ROOMS_A_SOUTH        = 7,
    VALE_PROLOGUE_FROM_COTTAGE_ROOMS_B_ISAACS_HOUSE = 8,
    VALE_PROLOGUE_FROM_COTTAGE_ROOMS_A_NORTH        = 9,
    VALE_PROLOGUE_FROM_COTTAGE_ROOMS_A_WEST         = 10,
    // By the door of the thatched cottage on the west side, where
    // VALE_PROLOGUE_COTTAGE_ROOMS_B_WEST also arrives.
    VALE_PROLOGUE_DEBUG_BY_WEST_COTTAGE             = 11,
    VALE_PROLOGUE_COTTAGE_ROOMS_B_WEST              = 12,
    VALE_PROLOGUE_COTTAGE_ROOMS_B_EAST              = 13,
    VALE_PROLOGUE_FROM_COTTAGE_ROOMS_B_WITH_DORA    = 15,
    VALE_PROLOGUE_FROM_BOULDER_PASSED               = 16,
};

// SceneIdValePrologue's exits that no entrance shares a number with.
enum
{
    VALE_PROLOGUE_TO_VALE_PLAZA                             = 2,
    VALE_PROLOGUE_TO_COTTAGE_ROOMS_A_EAST                   = 5,
    VALE_PROLOGUE_TO_COTTAGE_ROOMS_A_SOUTH                  = 6,
    VALE_PROLOGUE_TO_COTTAGE_ROOMS_B_ISAACS_HOUSE           = 7,
    VALE_PROLOGUE_TO_COTTAGE_ROOMS_A_NORTH                  = 8,
    VALE_PROLOGUE_TO_COTTAGE_ROOMS_A_WEST                   = 9,
    VALE_PROLOGUE_TO_COTTAGE_ROOMS_A_WEST_BY_WEST_BANK_DOOR = 10,
    VALE_PROLOGUE_TO_COTTAGE_ROOMS_A_WEST_SANCTUM_DOOR      = 11,
    VALE_PROLOGUE_TO_BOULDER_PASSED                         = 20,
};

// SceneIdVale's doors and entrances: a door's one number names both ways.
enum
{
    VALE_FROM_SANCTUM                              = 1,
    VALE_FROM_SOL_ENTRANCE                         = 2,
    VALE_VALE_KRADENS_COTTAGE_NORTH                = 3,
    VALE_VALE_KRADENS_COTTAGE_SOUTH                = 4,
    VALE_FROM_VALE_PLAZA                           = 5,
    VALE_FROM_COTTAGE_ROOMS_A_EAST                 = 6,
    VALE_FROM_COTTAGE_ROOMS_A_SOUTH                = 7,
    VALE_FROM_COTTAGE_ROOMS_B                      = 8,
    VALE_FROM_COTTAGE_ROOMS_A_NORTH                = 9,
    VALE_FROM_COTTAGE_ROOMS_A_WEST                 = 10,
    // Beside the door of the house west of the river, which
    // VALE_TO_COTTAGE_ROOMS_A_NORTH_WEST_BANK_DOOR leaves by; no exit leads
    // here.
    VALE_FROM_COTTAGE_ROOMS_A_NORTH_WEST_BANK_DOOR = 11,
    VALE_FROM_TITLE                                = 16,
    VALE_FROM_ROOF_MENDED                          = 17,
};

// SceneIdVale's exits that no entrance shares a number with.
enum
{
    VALE_TO_SOL_ENTRANCE                         = 1,
    VALE_TO_VALE_PLAZA                           = 2,
    VALE_TO_COTTAGE_ROOMS_A_EAST                 = 5,
    VALE_TO_COTTAGE_ROOMS_A_SOUTH                = 6,
    VALE_TO_COTTAGE_ROOMS_B                      = 7,
    VALE_TO_COTTAGE_ROOMS_A_NORTH                = 8,
    VALE_TO_COTTAGE_ROOMS_A_WEST                 = 9,
    VALE_TO_COTTAGE_ROOMS_A_NORTH_WEST_BANK_DOOR = 10,
    VALE_TO_SANCTUM                              = 11,
    VALE_TO_ROOF_MENDED                          = 12,
};

// SceneIdValePlaza's doors and entrances: a door's one number names both ways.
enum
{
    VALE_PLAZA_COTTAGE_ROOMS_A_NORTH     = 1,
    VALE_PLAZA_COTTAGE_ROOMS_B_NORTH     = 2,
    VALE_PLAZA_COTTAGE_ROOMS_A_WEST      = 3,
    VALE_PLAZA_COTTAGE_ROOMS_A_EAST      = 4,
    VALE_PLAZA_COTTAGE_ROOMS_A_SOUTH     = 5,
    VALE_PLAZA_FROM_COTTAGE_ROOMS_B_WEST = 6,
    VALE_PLAZA_COTTAGE_ROOMS_B_SOUTH     = 7,
    VALE_PLAZA_VALE                      = 8,
    VALE_PLAZA_WORLD_MAP                 = 10,
    VALE_PLAZA_CHEST_CAVE                = 11,
    VALE_PLAZA_FROM_SANCTUM              = 12,
    VALE_PLAZA_CHEST_CAVE_UNUSED =
        15, // Beside VALE_PLAZA_CHEST_CAVE, facing north; no exit leads here.
    VALE_PLAZA_AFTER_TRAVELERS_BATTLE =
        19, // Where the battle with the travelers on the stormy night returns,
            // won or lost (scValePlazaFightTravelers).
    // Entrances only the debug scene selector reaches: no table places them and
    // no exit leads to them. The first replays the travelers leaving, the
    // second sets FLAG_CHILDHOOD, the third a preset of story flags
    // (scValePlazaSetProgressFlagsAndExit).
    VALE_PLAZA_DEBUG_BEFORE_TRAVELERS_LEAVE = 97,
    VALE_PLAZA_DEBUG_CHILDHOOD              = 98,
    VALE_PLAZA_DEBUG_STORY_FLAGS            = 99,
};

// SceneIdValePlaza's exits that no entrance shares a number with.
enum
{
    VALE_PLAZA_TO_COTTAGE_ROOMS_B_NORTHWEST = 6,
    VALE_PLAZA_TO_TITLE                     = 9,
    VALE_PLAZA_TO_BILIBIN                   = 40,
    VALE_PLAZA_TO_COTTAGE_ROOMS_B_SOUTHEAST = 50,
};

// SceneIdValeKradensCottage's doors and entrances: a door's one number names
// both ways.
enum
{
    VALE_KRADENS_COTTAGE_VALE_NORTH                  = 1,
    VALE_KRADENS_COTTAGE_VALE_SOUTH                  = 2,
    VALE_KRADENS_COTTAGE_COTTAGE_ROOMS_B_NORTH       = 3,
    VALE_KRADENS_COTTAGE_VALE_CAVE_MOUTH_WEST        = 4,
    // Cleared of the area name with VALE_KRADENS_COTTAGE_VALE_CAVE_MOUTH_EAST,
    // but no exit leads here and the entrance table has no row for it.
    VALE_KRADENS_COTTAGE_FROM_VALE_CAVE_MOUTH_UNUSED = 5,
    VALE_KRADENS_COTTAGE_VALE_CAVE_MOUTH_EAST        = 6,
    VALE_KRADENS_COTTAGE_FROM_COTTAGE_ROOMS_B_SOUTH  = 10,
};

// SceneIdValeKradensCottage's exits that no entrance shares a number with.
enum
{
    VALE_KRADENS_COTTAGE_TO_VALE_PROLOGUE_NORTH         = 11,
    VALE_KRADENS_COTTAGE_TO_VALE_PROLOGUE_SOUTH         = 12,
    VALE_KRADENS_COTTAGE_TO_COTTAGE_ROOMS_B_MYTHRIL_BAG = 13,
};

// SceneIdCottageRoomsA's doors and entrances: a door's one number names both
// ways.
enum
{
    COTTAGE_ROOMS_A_VALE_WEST        = 1,
    COTTAGE_ROOMS_A_VALE_NORTH       = 2,
    COTTAGE_ROOMS_A_VALE_PLAZA_WEST  = 3,
    COTTAGE_ROOMS_A_VALE_PLAZA_SOUTH = 4,
    COTTAGE_ROOMS_A_VALE_SOUTH       = 5,
    COTTAGE_ROOMS_A_VALE_EAST        = 6,
    COTTAGE_ROOMS_A_VALE_PLAZA_EAST  = 7,
    COTTAGE_ROOMS_A_VALE_PLAZA_NORTH = 8,
};

// SceneIdCottageRoomsB's doors and entrances: a door's one number names both
// ways.
enum
{
    COTTAGE_ROOMS_B_VALE_PLAZA_NORTHWEST                  = 1,
    COTTAGE_ROOMS_B_VALE_KRADENS_COTTAGE_NORTH            = 2,
    COTTAGE_ROOMS_B_VALE_PLAZA_NORTHEAST                  = 3,
    COTTAGE_ROOMS_B_VALE_PLAZA_WEST                       = 4,
    COTTAGE_ROOMS_B_VALE_INN_UPSTAIRS                     = 5,
    COTTAGE_ROOMS_B_VALE                                  = 6,
    COTTAGE_ROOMS_B_ISAACS_HOUSE_UPSTAIRS                 = 7,
    COTTAGE_ROOMS_B_VALE_INN_GROUND_FLOOR                 = 8,
    COTTAGE_ROOMS_B_ISAACS_HOUSE_GROUND_FLOOR             = 9,
    COTTAGE_ROOMS_B_FROM_VALE_PROLOGUE_WEST               = 11,
    COTTAGE_ROOMS_B_FROM_VALE_PROLOGUE_EAST               = 12,
    COTTAGE_ROOMS_B_BABI_PALACE                           = 19,
    COTTAGE_ROOMS_B_FROM_VALE_PLAZA_SOUTHEAST             = 20,
    COTTAGE_ROOMS_B_ISAACS_HOUSE_FROM_UPSTAIRS_WITH_DORA  = 21,
    COTTAGE_ROOMS_B_FROM_VALE_KRADENS_COTTAGE_MYTHRIL_BAG = 22,
};

// SceneIdCottageRoomsB's exits that no entrance shares a number with.
enum
{
    COTTAGE_ROOMS_B_TO_VALE_PROLOGUE_WEST                  = 10,
    COTTAGE_ROOMS_B_TO_VALE_PROLOGUE_EAST                  = 11,
    COTTAGE_ROOMS_B_ISAACS_HOUSE_TO_GROUND_FLOOR_WITH_DORA = 20,
    COTTAGE_ROOMS_B_TO_VALE_PROLOGUE_WITH_DORA             = 21,
    COTTAGE_ROOMS_B_TO_VALE_KRADENS_COTTAGE_SOUTH          = 22,
};

// SceneIdValeCaveMouth's doors and entrances: a door's one number names both
// ways.
enum
{
    VALE_CAVE_MOUTH_VALE_KRADENS_COTTAGE_WEST = 1,
    VALE_CAVE_MOUTH_VALE_CAVE_KITE            = 2,
    VALE_CAVE_MOUTH_VALE_KRADENS_COTTAGE_EAST = 3,
};

// SceneIdValeCaveKite's doors and entrances: a door's one number names both
// ways.
enum
{
    VALE_CAVE_KITE_VALE_CAVE_MOUTH      = 1,
    VALE_CAVE_KITE_WEST_EAST            = 2,
    VALE_CAVE_KITE_WEST_SOUTH           = 3,
    VALE_CAVE_KITE_VALE_CAVE_LOGS_WEST  = 4,
    VALE_CAVE_KITE_EAST_WEST            = 5,
    VALE_CAVE_KITE_EAST_SOUTH           = 6,
    VALE_CAVE_KITE_VALE_CAVE_LOGS_EAST  = 7,
    VALE_CAVE_KITE_SOUTH_WEST           = 8,
    VALE_CAVE_KITE_SOUTH_EAST           = 9,
    VALE_CAVE_KITE_VALE_CAVE_LOGS_SOUTH = 10,
};

// SceneIdValeCaveLogs's doors and entrances: a door's one number names both
// ways.
enum
{
    VALE_CAVE_LOGS_VALE_CAVE_KITE_WEST  = 1,
    VALE_CAVE_LOGS_NORTH_SOUTH          = 2,
    VALE_CAVE_LOGS_VALE_CAVE_KITE_EAST  = 3,
    VALE_CAVE_LOGS_VALE_CAVE_KITE_SOUTH = 4,
    VALE_CAVE_LOGS_SOUTH_NORTH          = 5,
};

#endif
