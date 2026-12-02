#ifndef ALCHEMY_SCENE_EXITS_H
#define ALCHEMY_SCENE_EXITS_H

// The ways between scenes. A door has one number in its scene, which is both
// its row in the exit table for leaving through it (SCENE_EXIT) and the
// entrance the party arrives at when it comes back through it, so it has one
// name: the scene's, then where the door leads (BILIBIN_INN). Where Camelot
// gave a door's two sides different numbers, or a way goes only one way, the
// entrance is named by where the party arrives from (_FROM_) and the exit by
// where it leads (_TO_). Doors between rooms of one map are named by their
// rooms.

// The entrance a scene's table lists first: gmTakeExit sends the party there
// when an exit has no row of its own, and the debug scene selector starts
// there. A scene that gives it a place of its own names it below.
typedef enum DEFAULT_ENTRANCE
{
    ENTRANCE_DEFAULT = 0
} DEFAULT_ENTRANCE;

// SceneIdTitle's entrances and exits.
enum
{
    TITLE_FROM_VALE_PLAZA    = 1,
    TITLE_AFTER_RUN          = 2,
    TITLE_FROM_LEMURIAN_SHIP = 9,
    TITLE_FROM_WORLD_MAP     = 10,
};

// SceneIdFileScreen's entrances and exits.
enum
{
    FILE_SCREEN_FROM_SANCTUM = 1,
    FILE_SCREEN_FROM_TITLE   = 2,
};

// SceneIdWorldMap's doors and entrances: a door's one number names both ways.
enum
{
    WORLD_MAP_VALE_PLAZA                            = 1,
    WORLD_MAP_FROM_TITLE                            = 2,
    WORLD_MAP_VAULT_SOUTH                           = 3,
    WORLD_MAP_GOMA_CAVE_ENTRANCE                    = 4,
    WORLD_MAP_BILIBIN                               = 5,
    WORLD_MAP_FROM_BILIBIN_BARRICADE_EAST           = 6,
    WORLD_MAP_KOLIMA_WEST                           = 7,
    WORLD_MAP_KOLIMA_FOREST_ENTRANCE                = 8,
    WORLD_MAP_IMIL_SOUTH                            = 9,
    WORLD_MAP_MERCURY_LIGHTHOUSE_EXTERIOR_EAST      = 10,
    WORLD_MAP_KOLIMA_BRIDGE_SOUTH                   = 11,
    WORLD_MAP_FUCHIN_TEMPLE_GROUNDS                 = 12,
    WORLD_MAP_MOGALL_FOREST_SIGN                    = 13,
    WORLD_MAP_XIAN                                  = 14,
    WORLD_MAP_ALPINE_CROSSING_EAST                  = 15,
    WORLD_MAP_ALTIN                                 = 16,
    WORLD_MAP_LAMA_TEMPLE                           = 17,
    WORLD_MAP_LAMAKAN_DESERT_EAST                   = 18,
    WORLD_MAP_FROM_KALAY_WEST                       = 19,
    WORLD_MAP_KALAY_EAST                            = 20,
    WORLD_MAP_KALAY_DOCKS_SOUTH                     = 21,
    WORLD_MAP_TOLBI_DOCKS                           = 22,
    WORLD_MAP_TOLBI                                 = 23,
    WORLD_MAP_ALTMILLER_CAVE_ENTRANCE               = 24,
    WORLD_MAP_GONDOWAN_PASSAGE_NORTH                = 25,
    WORLD_MAP_GONDOWAN_CAVE_NORTH                   = 26,
    WORLD_MAP_SUHALLA                               = 27,
    WORLD_MAP_SUHALLA_DESERT_NORTH                  = 28,
    WORLD_MAP_SUHALLA_GATE_CHECKPOINT_SOUTH         = 29,
    WORLD_MAP_LALIVERO_EAST                         = 30,
    WORLD_MAP_ROAD_TO_BABI_LIGHTHOUSE               = 31,
    WORLD_MAP_FROM_VENUS_LIGHTHOUSE_ENTRY_EAST      = 32,
    WORLD_MAP_GATEWAY_CAVE                          = 33,
    WORLD_MAP_LUNPA                                 = 34,
    WORLD_MAP_BILIBIN_CAVE_ENTRANCE                 = 35,
    WORLD_MAP_FROM_KOLIMA_EAST                      = 38,
    WORLD_MAP_FROM_IMIL_NORTH                       = 39,
    WORLD_MAP_GOMA_CAVE_BRIDGE                      = 40,
    WORLD_MAP_GONDOWAN_CAVE_SOUTH                   = 41,
    WORLD_MAP_SUHALLA_GATE_CHECKPOINT_EAST          = 42,
    WORLD_MAP_MOGALL_FOREST_KILLER_APE              = 43,
    WORLD_MAP_VAULT_NORTH                           = 44,
    WORLD_MAP_KOLIMA_BRIDGE_NORTH                   = 46,
    WORLD_MAP_FROM_BILIBIN_BARRICADE_WEST           = 47,
    WORLD_MAP_BILIBIN_CAVE_ICE                      = 48,
    WORLD_MAP_WEST_LUNPA_CAVE                       = 49,
    WORLD_MAP_ALPINE_CROSSING_NORTH                 = 50,
    WORLD_MAP_ALPINE_CROSSING_WEST                  = 51,
    WORLD_MAP_ALTIN_PEAK_WEST_EXIT                  = 52,
    WORLD_MAP_LAMAKAN_DESERT_CAVE                   = 53,
    WORLD_MAP_GONDOWAN_PASSAGE_SOUTH                = 54,
    WORLD_MAP_SUHALLA_DESERT_SOUTH                  = 55,
    WORLD_MAP_FROM_SUHALLA_NORTH                    = 56,
    WORLD_MAP_FROM_SUHALLA_EAST                     = 57,
    WORLD_MAP_FROM_KALAY_DOCKS_NORTH                = 58,
    WORLD_MAP_LALIVERO_WEST                         = 59,
    WORLD_MAP_FROM_KALAY_TUNNEL_ENTRANCE_NORTH      = 60,
    WORLD_MAP_FROM_VENUS_LIGHTHOUSE_ENTRY_WEST      = 61,
    WORLD_MAP_HAMMETS_CARAVAN_LEAVES                = 64,
    WORLD_MAP_FROM_SHIP_ROOMS_SAIL_TO_FIRST_ATTACK  = 65,
    WORLD_MAP_FROM_SHIP_ROOMS_SAIL_TO_SECOND_ATTACK = 66,
    WORLD_MAP_FROM_SHIP_ROOMS_SAIL_TO_THIRD_ATTACK  = 67,
    WORLD_MAP_FROM_SHIP_ROOMS_SAIL_TO_KRAKEN        = 68,
    WORLD_MAP_FROM_SHIP_ROOMS_SAIL_TO_LAND          = 69,
    WORLD_MAP_FROM_TOLBI_SHIP_DECK_REACH_TOLBI      = 70,
    WORLD_MAP_FROM_KALAY_TUNNEL_ENTRANCE_SOUTH      = 71,
    WORLD_MAP_FROM_FILE_SCREEN                      = 72,
    // After the look back at Venus Lighthouse, the lighthouse shakes in clouds
    // of dust and WORLD_MAP_TO_VENUS_LIGHTHOUSE_AERIE sends the party on to
    // Sheba's fall (scWorldMapShakeVenusLighthouse).
    WORLD_MAP_BEFORE_SHEBAS_FALL                    = 73,
    WORLD_MAP_TOLBI_SHIP_DECK_CROSSBONE_ISLE        = 74,
    WORLD_MAP_FROM_SHIP_ROOMS                       = 75,
    WORLD_MAP_FROM_CROSSBONE_ISLE                   = 76,
    WORLD_MAP_FROM_SUHALLA_DESERT_SANDSTORM =
        77, // Where one of the Suhalla Desert's storms sets the party down,
            // still in the air, beside the world map's own storm.
    WORLD_MAP_AFTER_BLACK_ORB_DEFEAT =
        78, // Where a defeat returns after Iodem hands over the Black Orb: the
            // orb is discarded and WORLD_MAP_TO_ROCK_ROOMS leads on.
    WORLD_MAP_JENNA_AND_KRADEN_ADRIFT = 80,
    WORLD_MAP_AFTER_MERCURY_LIGHTHOUSE_LIT =
        90, // The ball of light that swells over Mercury Lighthouse once its
            // beacon is lit
    // (scWorldMapPlayLighthouseTransition); then on to the aerie.
    WORLD_MAP_AFTER_VENUS_LIGHTHOUSE_LIT =
        91, // As WORLD_MAP_AFTER_MERCURY_LIGHTHOUSE_LIT, over Venus Lighthouse;
            // then back to the aerie.
    WORLD_MAP_FROM_DEBUG =
        99, // The world map's debug entrance, which sets FLAG_NO_ENCOUNTERS,
            // FLAG_NO_ENCOUNTERS_IN_AREA and FLAG_DEBUG_STEPS_OFF.
};

// SceneIdWorldMap's exits that no entrance shares a number with.
enum
{
    WORLD_MAP_TO_WORLD_MAP_FROM_TITLE            = 2,
    WORLD_MAP_TO_BILIBIN_BARRICADE_WEST          = 6,
    WORLD_MAP_TO_WORLD_MAP_FROM_KALAY_WEST       = 19,
    WORLD_MAP_TO_VENUS_LIGHTHOUSE_ENTRY_WEST     = 32,
    WORLD_MAP_TO_BILIBIN_CAVE_ENTRANCE_NORTHEAST = 45,
    WORLD_MAP_TO_BILIBIN_BARRICADE_EAST          = 47,
    WORLD_MAP_TO_KALAY_DOCKS_NORTH               = 56,
    WORLD_MAP_TO_KALAY_TUNNEL_ENTRANCE           = 60,
    WORLD_MAP_TO_VENUS_LIGHTHOUSE_ENTRY_EAST     = 61,
    WORLD_MAP_TO_CROSSBONE_ISLE                  = 75,
    WORLD_MAP_TO_WORLD_MAP_FROM_VALE_PLAZA       = 100,
    WORLD_MAP_TO_HAMMETS_CARAVAN_LEAVES          = 101,
    WORLD_MAP_TO_TOLBI_SHIP_MAST_FIRST_ATTACK    = 102,
    WORLD_MAP_TO_TOLBI_SHIP_MAST_SECOND_ATTACK   = 103,
    WORLD_MAP_TO_TOLBI_SHIP_MAST_THIRD_ATTACK    = 104,
    WORLD_MAP_TO_SHIP_ROOMS                      = 105,
    WORLD_MAP_TO_TOLBI_SHIP_MAST_LAND_HO         = 106,
    WORLD_MAP_TO_TOLBI_SHIP_DECK                 = 107,
    WORLD_MAP_TO_KALAY_TUNNEL_ENTRANCE_SOUTH     = 108,
    WORLD_MAP_TO_VENUS_LIGHTHOUSE_AERIE          = 109,
    WORLD_MAP_TO_SHIP_ROOMS_ROWING_DECK_ISLAND   = 110,
    WORLD_MAP_TO_JENNA_AND_KRADEN_ADRIFT         = 111,
    WORLD_MAP_TO_ROCK_ROOMS                      = 112,
};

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

// SceneIdSanctum's doors and entrances: a door's one number names both ways.
enum
{
    SANCTUM_UNUSED = 0, // no exit leads here and it places nobody; the area
                        // names call it Sanctum
    SANCTUM_VALE   = 1,
    // Vale Sanctum, inside by the healers and facing south, where a party
    // defeated in Vale wakes (its return point in field/return_rules.s); no
    // exit leads here.
    SANCTUM_VALE_AFTER_DEFEAT  = 2,
    SANCTUM_VAULT              = 10,
    SANCTUM_VAULT_REVISIT      = 11,
    SANCTUM_FROM_LOG_ROOMS_A   = 12,
    SANCTUM_FROM_VALE_ERUPTION = 20,
    SANCTUM_FROM_QUEST_RESTART = 21,
    SANCTUM_FROM_ALTIN         = 29,
    SANCTUM_FROM_XIAN          = 32,
    SANCTUM_FROM_BILIBIN       = 35,
    SANCTUM_QUEST_UNUSED =
        50, // Plays the quest's gathering like SANCTUM_FROM_VALE_ERUPTION; no
            // exit leads here and the entrance table has no row for it.
};

// SceneIdSanctum's exits that no entrance shares a number with.
enum
{
    SANCTUM_TO_QUEST_RESTART = 20,
    SANCTUM_TO_VALE_PLAZA    = 30,
    SANCTUM_TO_ALTIN         = 40,
    SANCTUM_TO_BILIBIN       = 41,
    SANCTUM_TO_XIAN          = 42,
    SANCTUM_TO_FILE_SCREEN   = 50,
};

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

// SceneIdVault's doors and entrances: a door's one number names both ways.
enum
{
    VAULT_WORLD_MAP_SOUTH      = 1,
    VAULT_NORTH_UNUSED         = 2, // inside the north gate; no exit leads here
    VAULT_FROM_WORLD_MAP_NORTH = 3,
    VAULT_LOG_ROOMS_A_EAST_SOUTHEAST  = 5,
    VAULT_LOG_ROOMS_A_SOUTHEAST       = 6,
    VAULT_LOG_ROOMS_A_SOUTHWEST       = 7,
    VAULT_LOG_ROOMS_A_EAST            = 8,
    VAULT_LOG_ROOMS_A_NORTH_NORTHEAST = 9,
    VAULT_LOG_ROOMS_A_NORTHWEST       = 10,
    VAULT_SANCTUM                     = 11,
    VAULT_STONE_ROOMS                 = 12,
    VAULT_LOG_ROOMS_A_WEST            = 13,
};

// SceneIdVault's exits that no entrance shares a number with.
enum
{
    VAULT_TO_WORLD_MAP_NORTH = 2,
    VAULT_TO_VAULT_REVISIT   = 14,
};

// SceneIdLogRoomsA's doors and entrances: a door's one number names both ways.
enum
{
    LOG_ROOMS_A_VAULT_EAST_SOUTHEAST  = 5,
    LOG_ROOMS_A_VAULT_SOUTHEAST       = 6,
    LOG_ROOMS_A_VAULT_SOUTHWEST       = 7,
    LOG_ROOMS_A_VAULT_EAST            = 8,
    LOG_ROOMS_A_VAULT_NORTH_NORTHEAST = 9,
    LOG_ROOMS_A_VAULT_NORTHWEST       = 10,
    LOG_ROOMS_A_INN_FROM_INN_UPSTAIRS = 11,
    LOG_ROOMS_A_INN_UPSTAIRS_FROM_INN = 12,
    LOG_ROOMS_A_VAULT_WEST            = 13,
    LOG_ROOMS_A_CRATE_ROOM_FROM_LOFT  = 14,
    LOG_ROOMS_A_LOFT_FROM_CRATE_ROOM  = 15,
    LOG_ROOMS_A_LOFT_AFTER_LOSING_TO_THIEVES =
        16, // The inn's loft after the party loses the battle with the three
            // thieves (scLogRoomsALoseToThieves).
    LOG_ROOMS_A_LOFT_AFTER_THIEVES_DEFEATED =
        17, // The inn's loft after the party beats the three thieves
            // (scLogRoomsADefeatThieves).
};

// SceneIdLogRoomsA's exits that no entrance shares a number with.
enum
{
    LOG_ROOMS_A_INN_UPSTAIRS_TO_INN = 11,
    LOG_ROOMS_A_INN_TO_INN_UPSTAIRS = 12,
    LOG_ROOMS_A_LOFT_TO_CRATE_ROOM  = 14,
    LOG_ROOMS_A_CRATE_ROOM_TO_LOFT  = 15,
    LOG_ROOMS_A_TO_SANCTUM          = 16,
};

// SceneIdStoneRooms's doors and entrances: a door's one number names both ways.
enum
{
    STONE_ROOMS_VAULT              = 1,
    STONE_ROOMS_FROM_LUNPA         = 2,
    STONE_ROOMS_FROM_VAULT_REVISIT = 10,
};

// SceneIdStoneRooms's exits that no entrance shares a number with.
enum
{
    STONE_ROOMS_TO_VAULT_REVISIT = 2,
    STONE_ROOMS_TO_LUNPA         = 3,
};

// SceneIdVaultRevisit's doors and entrances: a door's one number names both
// ways.
enum
{
    VAULT_REVISIT_FROM_VAULT            = 1,
    // inside the north gate; no exit leads here
    VAULT_REVISIT_NORTH_UNUSED          = 2,
    VAULT_REVISIT_LOG_ROOMS_B_SOUTHEAST = 5,
    VAULT_REVISIT_LOG_ROOMS_B_SOUTH     = 6,
    VAULT_REVISIT_LOG_ROOMS_B_SOUTHWEST = 7,
    VAULT_REVISIT_LOG_ROOMS_B_EAST      = 8,
    VAULT_REVISIT_LOG_ROOMS_B_NORTH     = 9,
    VAULT_REVISIT_LOG_ROOMS_B_NORTHWEST = 10,
    VAULT_REVISIT_SANCTUM               = 11,
    VAULT_REVISIT_STONE_ROOMS           = 12,
    VAULT_REVISIT_VAULT_CAVE_PASSAGE    = 13,
    VAULT_REVISIT_VAULT_CAVE_MOUTH      = 14,
};

// SceneIdVaultRevisit's exits that no entrance shares a number with.
enum
{
    VAULT_REVISIT_TO_WORLD_MAP_SOUTH = 1,
    VAULT_REVISIT_TO_WORLD_MAP_NORTH = 2,
};

// SceneIdLogRoomsB's doors and entrances: a door's one number names both ways.
enum
{
    LOG_ROOMS_B_VAULT_REVISIT_SOUTHEAST = 5,
    LOG_ROOMS_B_VAULT_REVISIT_SOUTH     = 6,
    LOG_ROOMS_B_VAULT_REVISIT_SOUTHWEST = 7,
    LOG_ROOMS_B_VAULT_REVISIT_EAST      = 8,
    LOG_ROOMS_B_VAULT_REVISIT_NORTH     = 9,
    LOG_ROOMS_B_VAULT_REVISIT_NORTHWEST = 10,
    LOG_ROOMS_B_INN_FROM_INN_UPSTAIRS   = 11,
    LOG_ROOMS_B_INN_UPSTAIRS_FROM_INN   = 12,
};

// SceneIdLogRoomsB's exits that no entrance shares a number with.
enum
{
    LOG_ROOMS_B_INN_UPSTAIRS_TO_INN = 11,
    LOG_ROOMS_B_INN_TO_INN_UPSTAIRS = 12,
};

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

// SceneIdBilibin's doors and entrances: a door's one number names both ways.
enum
{
    BILIBIN_WORLD_MAP             = 1,
    BILIBIN_MCCOY_PALACE_GROUNDS  = 2,
    BILIBIN_INN                   = 3,
    BILIBIN_HOUSE_EAST            = 4,
    BILIBIN_HOUSE_WEST            = 5,
    BILIBIN_HOUSE_NORTH           = 6,
    BILIBIN_ITEM_SHOP             = 7,
    BILIBIN_WEAPON_AND_ARMOR_SHOP = 8,
    BILIBIN_SANCTUM               = 9,
    BILIBIN_BILIBIN_TREASURY_WEST = 10,
    BILIBIN_BILIBIN_TREASURY_EAST = 11,
};

// SceneIdCottageRoomsC's doors and entrances: a door's one number names both
// ways.
enum
{
    // The rooms behind Bilibin's doors, each reached through the exit of its
    // name (COTTAGE_ROOMS_C_HOUSE_EAST through BILIBIN_HOUSE_EAST).
    COTTAGE_ROOMS_C_HOUSE_EAST            = 1,
    COTTAGE_ROOMS_C_HOUSE_WEST            = 2,
    COTTAGE_ROOMS_C_HOUSE_NORTH           = 3,
    COTTAGE_ROOMS_C_WEAPON_AND_ARMOR_SHOP = 4,
    COTTAGE_ROOMS_C_ITEM_SHOP             = 5,
    COTTAGE_ROOMS_C_INN                   = 6,
    COTTAGE_ROOMS_C_INN_UPSTAIRS_INN      = 7,
    COTTAGE_ROOMS_C_INN_INN_UPSTAIRS      = 8,
};

// SceneIdCottageRoomsC's exits that no entrance shares a number with.
enum
{
    COTTAGE_ROOMS_C_HOUSE_EAST_TO_BILIBIN            = 1,
    COTTAGE_ROOMS_C_HOUSE_WEST_TO_BILIBIN            = 2,
    COTTAGE_ROOMS_C_HOUSE_NORTH_TO_BILIBIN           = 3,
    COTTAGE_ROOMS_C_WEAPON_AND_ARMOR_SHOP_TO_BILIBIN = 4,
    COTTAGE_ROOMS_C_ITEM_SHOP_TO_BILIBIN             = 5,
    COTTAGE_ROOMS_C_INN_TO_BILIBIN                   = 6,
};

// SceneIdBilibinTreasury's doors and entrances: a door's one number names both
// ways.
enum
{
    BILIBIN_TREASURY_BILIBIN_SOUTH = 1,
    BILIBIN_TREASURY_LOWER_UPPER   = 2,
    BILIBIN_TREASURY_UPPER_LOWER   = 3,
    BILIBIN_TREASURY_BILIBIN_NORTH = 4,
};

// SceneIdMcCoyPalace's doors and entrances: a door's one number names both
// ways.
enum
{
    MCCOY_PALACE_MCCOY_PALACE_GROUNDS_WEST           = 1,
    MCCOY_PALACE_ENTRANCE_ROOM_SOUTHWEST_LANDING     = 2,
    MCCOY_PALACE_ENTRANCE_ROOM_SOUTHEAST_LANDING     = 3,
    MCCOY_PALACE_ENTRANCE_ROOM_LADY_MCCOYS_ROOM_WEST = 4,
    MCCOY_PALACE_ENTRANCE_ROOM_LADY_MCCOYS_ROOM_EAST = 5,
    MCCOY_PALACE_ENTRANCE_ROOM_TREASURE_ROOM         = 6,
    MCCOY_PALACE_ENTRANCE_ROOM_NORTHWEST_LANDING     = 7,
    MCCOY_PALACE_ENTRANCE_ROOM_NORTHEAST_LANDING     = 8,
    MCCOY_PALACE_ENTRANCE_ROOM_MCCOYS_ROOM           = 9,
    MCCOY_PALACE_LADY_MCCOYS_ROOM_ENTRANCE_ROOM_WEST = 10,
    MCCOY_PALACE_LADY_MCCOYS_ROOM_ENTRANCE_ROOM_EAST = 11,
    MCCOY_PALACE_LADY_MCCOYS_ROOM_WEST_BEDROOM       = 12,
    MCCOY_PALACE_LADY_MCCOYS_ROOM_EAST_BEDROOM       = 13,
    MCCOY_PALACE_SOUTHWEST_LANDING_ENTRANCE_ROOM     = 14,
    MCCOY_PALACE_SOUTHWEST_LANDING_SOUTHWEST_TOWER   = 15,
    MCCOY_PALACE_SOUTHEAST_LANDING_SOUTHEAST_TOWER   = 16,
    MCCOY_PALACE_SOUTHEAST_LANDING_ENTRANCE_ROOM     = 17,
    MCCOY_PALACE_WEST_BEDROOM_LADY_MCCOYS_ROOM       = 18,
    MCCOY_PALACE_EAST_BEDROOM_LADY_MCCOYS_ROOM       = 19,
    MCCOY_PALACE_NORTHEAST_LANDING_ENTRANCE_ROOM     = 20,
    MCCOY_PALACE_NORTHEAST_LANDING_NORTHEAST_TOWER   = 21,
    MCCOY_PALACE_NORTHWEST_LANDING_ENTRANCE_ROOM     = 22,
    MCCOY_PALACE_NORTHWEST_LANDING_NORTHWEST_TOWER   = 23,
    MCCOY_PALACE_NORTHWEST_TOWER_NORTHWEST_LANDING   = 24,
    MCCOY_PALACE_NORTHEAST_TOWER_NORTHEAST_LANDING   = 25,
    MCCOY_PALACE_SOUTHWEST_TOWER_SOUTHWEST_LANDING   = 26,
    MCCOY_PALACE_SOUTHEAST_TOWER_SOUTHEAST_LANDING   = 27,
    MCCOY_PALACE_TREASURE_ROOM_ENTRANCE_ROOM         = 28,
    MCCOY_PALACE_FROM_MCCOY_PALACE_GROUNDS_EAST      = 29,
};

// SceneIdMcCoyPalace's exits that no entrance shares a number with.
enum
{
    MCCOY_PALACE_MCCOYS_ROOM_TO_ENTRANCE_ROOM = 29,
};

// SceneIdMcCoyPalaceGrounds's doors and entrances: a door's one number names
// both ways.
enum
{
    MCCOY_PALACE_GROUNDS_BILIBIN      = 1,
    MCCOY_PALACE_GROUNDS_MCCOY_PALACE = 2,
};

// SceneIdMcCoyPalaceGrounds's exits that no entrance shares a number with.
enum
{
    MCCOY_PALACE_GROUNDS_TO_MCCOY_PALACE_EAST = 10,
};

// SceneIdBilibinBarricade's doors and entrances: a door's one number names both
// ways.
enum
{
    BILIBIN_BARRICADE_FROM_WORLD_MAP_WEST = 1,
    BILIBIN_BARRICADE_FROM_WORLD_MAP_EAST = 2,
};

// SceneIdBilibinBarricade's exits that no entrance shares a number with.
enum
{
    BILIBIN_BARRICADE_TO_WORLD_MAP_EAST = 1,
    BILIBIN_BARRICADE_TO_WORLD_MAP_WEST = 2,
};

// SceneIdKolima's doors and entrances: a door's one number names both ways.
enum
{
    KOLIMA_WORLD_MAP                  = 1,
    KOLIMA_FROM_INN                   = 3,
    KOLIMA_FROM_ITEM_SHOP             = 4,
    KOLIMA_FROM_HOUSE_SOUTH           = 5,
    KOLIMA_FROM_WEAPON_AND_ARMOR_SHOP = 6,
    KOLIMA_FROM_HOUSE_NORTH           = 7,
    KOLIMA_FROM_KOLIMA_TUNNEL         = 8,
};

// SceneIdKolima's exits that no entrance shares a number with.
enum
{
    KOLIMA_TO_WORLD_MAP_EAST        = 2,
    KOLIMA_TO_INN                   = 5,
    KOLIMA_TO_ITEM_SHOP             = 6,
    KOLIMA_TO_HOUSE_SOUTH           = 7,
    KOLIMA_TO_WEAPON_AND_ARMOR_SHOP = 8,
    KOLIMA_TO_HOUSE_NORTH           = 9,
    KOLIMA_TO_KOLIMA_TUNNEL         = 10,
};

// SceneIdLogRoomsC's doors and entrances: a door's one number names both ways.
enum
{
    LOG_ROOMS_C_WEAPON_AND_ARMOR_SHOP_SECOND_FLOOR_WEAPON_AND_ARMOR_SHOP = 1,
    LOG_ROOMS_C_WEAPON_AND_ARMOR_SHOP_SECOND_FLOOR_WEAPON_AND_ARMOR_SHOP_THIRD_FLOOR =
        2,
    LOG_ROOMS_C_ITEM_SHOP_KOLIMA                  = 3,
    LOG_ROOMS_C_INN_KOLIMA                        = 4,
    LOG_ROOMS_C_INN_INN_SECOND_FLOOR              = 5,
    LOG_ROOMS_C_INN_THIRD_FLOOR_INN_SECOND_FLOOR  = 6,
    LOG_ROOMS_C_HOUSE_KOLIMA_SOUTH                = 7,
    LOG_ROOMS_C_HOUSE_KOLIMA_NORTH                = 8,
    LOG_ROOMS_C_FROM_KOLIMA_TUNNEL                = 9,
    LOG_ROOMS_C_WEAPON_AND_ARMOR_SHOP_FROM_KOLIMA = 10,
    LOG_ROOMS_C_WEAPON_AND_ARMOR_SHOP_FROM_WEAPON_AND_ARMOR_SHOP_SECOND_FLOOR =
        11,
    LOG_ROOMS_C_INN_SECOND_FLOOR_FROM_INN             = 12,
    LOG_ROOMS_C_INN_SECOND_FLOOR_FROM_INN_THIRD_FLOOR = 13,
    LOG_ROOMS_C_WEAPON_AND_ARMOR_SHOP_THIRD_FLOOR_FROM_WEAPON_AND_ARMOR_SHOP_SECOND_FLOOR =
        14,
};

// SceneIdLogRoomsC's exits that no entrance shares a number with.
enum
{
    LOG_ROOMS_C_WEAPON_AND_ARMOR_SHOP_TO_KOLIMA = 9,
    LOG_ROOMS_C_WEAPON_AND_ARMOR_SHOP_TO_WEAPON_AND_ARMOR_SHOP_SECOND_FLOOR =
        10,
    LOG_ROOMS_C_INN_SECOND_FLOOR_TO_INN             = 11,
    LOG_ROOMS_C_INN_SECOND_FLOOR_TO_INN_THIRD_FLOOR = 12,
    LOG_ROOMS_C_WEAPON_AND_ARMOR_SHOP_THIRD_FLOOR_TO_WEAPON_AND_ARMOR_SHOP_SECOND_FLOOR =
        13,
    LOG_ROOMS_C_TO_KOLIMA_TUNNEL = 14,
};

// SceneIdKolimaTunnel's doors and entrances: a door's one number names both
// ways.
enum
{
    KOLIMA_TUNNEL_LOG_ROOMS_C = 1,
    KOLIMA_TUNNEL_KOLIMA      = 2,
};

// SceneIdKolimaBridge's doors and entrances: a door's one number names both
// ways.
enum
{
    KOLIMA_BRIDGE_WORLD_MAP_SOUTH = 1,
    KOLIMA_BRIDGE_WORLD_MAP_NORTH = 2,
};

// SceneIdKolimaForestEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    // Only the two unused exits lead here, and the entrance table has no row
    // for it.
    KOLIMA_FOREST_ENTRANCE_UNUSED                   = 1,
    KOLIMA_FOREST_ENTRANCE_FROM_KOLIMA_FOREST_GLADE = 2,
    KOLIMA_FOREST_ENTRANCE_WORLD_MAP                = 4,
};

// SceneIdKolimaForestEntrance's exits that no entrance shares a number with.
enum
{
    KOLIMA_FOREST_ENTRANCE_TO_KOLIMA_FOREST_GLADE = 1,
    // Two exits no script takes, back into this scene
    // (KOLIMA_FOREST_ENTRANCE_UNUSED).
    KOLIMA_FOREST_ENTRANCE_UNUSED_EXIT_A          = 2,
    KOLIMA_FOREST_ENTRANCE_UNUSED_EXIT_B          = 3,
};

// SceneIdKolimaForestGlade's doors and entrances: a door's one number names
// both ways.
enum
{
    KOLIMA_FOREST_GLADE_FROM_KOLIMA_FOREST_ENTRANCE = 1,
    KOLIMA_FOREST_GLADE_FROM_KOLIMA_FOREST_CLIFF    = 2,
};

// SceneIdKolimaForestGlade's exits that no entrance shares a number with.
enum
{
    KOLIMA_FOREST_GLADE_TO_KOLIMA_FOREST_CLIFF    = 1,
    KOLIMA_FOREST_GLADE_TO_KOLIMA_FOREST_ENTRANCE = 2,
};

// SceneIdKolimaForestCliff's doors and entrances: a door's one number names
// both ways.
enum
{
    KOLIMA_FOREST_CLIFF_FROM_KOLIMA_FOREST_GLADE     = 1,
    KOLIMA_FOREST_CLIFF_FROM_KOLIMA_FOREST_FLOODGATE = 2,
};

// SceneIdKolimaForestCliff's exits that no entrance shares a number with.
enum
{
    KOLIMA_FOREST_CLIFF_TO_KOLIMA_FOREST_FLOODGATE = 1,
    KOLIMA_FOREST_CLIFF_TO_KOLIMA_FOREST_GLADE     = 2,
};

// SceneIdKolimaForestFloodgate's doors and entrances: a door's one number names
// both ways.
enum
{
    KOLIMA_FOREST_FLOODGATE_KOLIMA_FOREST_CLIFF = 1,
    KOLIMA_FOREST_FLOODGATE_KOLIMA_FOREST_TREE  = 2,
};

// SceneIdKolimaForestTree's doors and entrances: a door's one number names both
// ways.
enum
{
    KOLIMA_FOREST_TREE_KOLIMA_FOREST_FLOODGATE = 1,
    KOLIMA_FOREST_TREE_TREE_ROOMS              = 2,
};

// SceneIdTreeRooms's doors and entrances: a door's one number names both ways.
enum
{
    TREE_ROOMS_KOLIMA_FOREST_TREE               = 1,
    TREE_ROOMS_TRET_TREE_BRANCH_SOUTH_SOUTHWEST = 2,
    TREE_ROOMS_TRET_TREE_BRANCH_SOUTH_SOUTHEAST = 3,
    TREE_ROOMS_TRET_TREE_BRANCH_SOUTH           = 4,
    TREE_ROOMS_TRET_TREE_BRANCH_SOUTHEAST       = 5,
    TREE_ROOMS_TRET_TREE_BRANCH_NORTHWEST       = 6,
    TREE_ROOMS_TRET_TREE_BRANCH_NORTH           = 7,
    TREE_ROOMS_TRET_TREE_BRANCH_NORTH_NORTHWEST = 8,
    TREE_ROOMS_TRET_TREE_BRANCH_NORTH_NORTHEAST = 9,
    TREE_ROOMS_ENTRANCE_FROM_SECOND_FLOOR       = 11,
    TREE_ROOMS_SECOND_FLOOR_FROM_ENTRANCE       = 12,
    TREE_ROOMS_THIRD_FLOOR_FROM_FOURTH_FLOOR    = 13,
    TREE_ROOMS_FOURTH_FLOOR_FROM_THIRD_FLOOR    = 14,
    TREE_ROOMS_TRET_FROM_ENTRANCE               = 15,
    TREE_ROOMS_ENTRANCE_FROM_TRET               = 16,
    // The fall from the fifth floor's centre leaf to Tret: from
    // TREE_ROOMS_FROM_FIFTH_FLOOR_CENTER_LEAF on the fourth floor the leader
    // falls on through the third floor, the second floor and the entrance room,
    // each entrance ten lower than the last, and lands in Tret's room at
    // TREE_ROOMS_FALL_LANDING.
    TREE_ROOMS_FALL_LANDING                     = 10,
    TREE_ROOMS_FALL_THROUGH_C                   = 20,
    TREE_ROOMS_FALL_THROUGH_B                   = 30,
    TREE_ROOMS_FALL_THROUGH_A                   = 40,
    TREE_ROOMS_AFTER_FIGHT_TRET                 = 19,
    // The landings below the leaves, each numbered as its leaf's cell behavior
    // (scTreeRoomsStepOnLeaf) and lying straight below it, one room down. The
    // second floor's nine leaves drop into the entrance room. They are lettered
    // A to I row by row from the north, west to east within a row.
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_A         = 21,
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_B         = 22,
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_C         = 23,
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_D         = 24,
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_E         = 25,
    // Lands one cell east of its leaf.
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_F         = 26,
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_G         = 27,
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_H         = 28,
    TREE_ROOMS_FROM_SECOND_FLOOR_LEAF_I         = 29,
    TREE_ROOMS_FROM_THIRD_FLOOR_WEST_LEAF =
        31, // The third floor's two leaves drop onto the second floor. The leaf
            // drawn on the southwest web has no step cue.
    TREE_ROOMS_FROM_THIRD_FLOOR_EAST_LEAF = 32,
    TREE_ROOMS_FROM_FIFTH_FLOOR_CENTER_LEAF =
        50, // The way down to Tret: the leader
    // falls on from here. The fifth floor's other leaves drop onto the fourth
    // floor.
    TREE_ROOMS_FROM_FIFTH_FLOOR_NORTHWEST_LEAF     = 51,
    TREE_ROOMS_FROM_FIFTH_FLOOR_NORTH_LEAF         = 52,
    TREE_ROOMS_FROM_FIFTH_FLOOR_NORTHEAST_LEAF     = 53,
    TREE_ROOMS_FROM_FIFTH_FLOOR_WEST_LEAF          = 54,
    TREE_ROOMS_FROM_FIFTH_FLOOR_EAST_LEAF          = 55,
    // Lands where TREE_ROOMS_FROM_FIFTH_FLOOR_WEST_LEAF does, two cells north
    // of its leaf, though the cell below it is open ground.
    TREE_ROOMS_FROM_FIFTH_FLOOR_SOUTHWEST_LEAF     = 56,
    TREE_ROOMS_FROM_FIFTH_FLOOR_SOUTH_LEAF         = 57,
    TREE_ROOMS_FROM_FIFTH_FLOOR_SOUTHEAST_LEAF     = 58,
    TREE_ROOMS_FROM_FIFTH_FLOOR_FAR_SOUTHEAST_LEAF = 59,
};

// SceneIdTreeRooms's exits that no entrance shares a number with.
enum
{
    TREE_ROOMS_ENTRANCE_TO_SECOND_FLOOR    = 10,
    TREE_ROOMS_SECOND_FLOOR_TO_ENTRANCE    = 11,
    TREE_ROOMS_THIRD_FLOOR_TO_FOURTH_FLOOR = 12,
    TREE_ROOMS_FOURTH_FLOOR_TO_THIRD_FLOOR = 13,
    TREE_ROOMS_TRET_TO_ENTRANCE            = 14,
    TREE_ROOMS_ENTRANCE_TO_TRET            = 15,
};

// SceneIdTretTreeBranch's doors and entrances: a door's one number names both
// ways.
enum
{
    TRET_TREE_BRANCH_TREE_ROOMS_SOUTH_SOUTHWEST = 1,
    TRET_TREE_BRANCH_TREE_ROOMS_SOUTH_SOUTHEAST = 2,
    TRET_TREE_BRANCH_TREE_ROOMS_SOUTH           = 3,
    TRET_TREE_BRANCH_TREE_ROOMS_SOUTHEAST       = 4,
    TRET_TREE_BRANCH_TREE_ROOMS_NORTH           = 5,
    TRET_TREE_BRANCH_TREE_ROOMS_NORTHWEST       = 6,
    TRET_TREE_BRANCH_TREE_ROOMS_NORTH_NORTHWEST = 7,
    TRET_TREE_BRANCH_TREE_ROOMS_NORTH_NORTHEAST = 8,
};

// SceneIdBilibinCaveIce's doors and entrances: a door's one number names both
// ways.
enum
{
    BILIBIN_CAVE_ICE_BILIBIN_CAVE_RAPIER_WEST = 1,
    BILIBIN_CAVE_ICE_BILIBIN_CAVE_RAPIER_EAST = 2,
    BILIBIN_CAVE_ICE_WORLD_MAP                = 3,
    BILIBIN_CAVE_ICE_CHESTS                   = 4,
    BILIBIN_CAVE_ICE_CHESTS_BILIBIN_CAVE_ICE  = 5,
};

// SceneIdBilibinCaveRapier's doors and entrances: a door's one number names
// both ways.
enum
{
    BILIBIN_CAVE_RAPIER_BILIBIN_CAVE_ENTRANCE_WEST  = 1,
    BILIBIN_CAVE_RAPIER_BILIBIN_CAVE_ENTRANCE_EAST  = 2,
    BILIBIN_CAVE_RAPIER_BILIBIN_CAVE_ICE_WEST       = 3,
    BILIBIN_CAVE_RAPIER_TORCHES                     = 4,
    BILIBIN_CAVE_RAPIER_BILIBIN_CAVE_ICE_EAST       = 5,
    BILIBIN_CAVE_RAPIER_TORCHES_BILIBIN_CAVE_RAPIER = 6,
};

// SceneIdBilibinCaveEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    BILIBIN_CAVE_ENTRANCE_WORLD_MAP                 = 1,
    BILIBIN_CAVE_ENTRANCE_BILIBIN_CAVE_RAPIER_SOUTH = 2,
    BILIBIN_CAVE_ENTRANCE_BILIBIN_CAVE_RAPIER_NORTH = 3,
};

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

// SceneIdMercuryLighthouseEntrance's doors and entrances: a door's one number
// names both ways.
enum
{
    MERCURY_LIGHTHOUSE_ENTRANCE_MERCURY_LIGHTHOUSE_EXTERIOR         = 1,
    MERCURY_LIGHTHOUSE_ENTRANCE_SIX_STATUES_GODDESS                 = 2,
    MERCURY_LIGHTHOUSE_ENTRANCE_GODDESS_SIX_STATUES                 = 3,
    MERCURY_LIGHTHOUSE_ENTRANCE_GODDESS_TWIN_FOUNTAINS_WEST         = 4,
    MERCURY_LIGHTHOUSE_ENTRANCE_GODDESS_TWIN_FOUNTAINS_EAST         = 5,
    MERCURY_LIGHTHOUSE_ENTRANCE_FROM_MERCURY_LIGHTHOUSE_LOWER_HOLE  = 6,
    MERCURY_LIGHTHOUSE_ENTRANCE_TWIN_FOUNTAINS_FROM_WEST_WATERFALLS = 7,
    MERCURY_LIGHTHOUSE_ENTRANCE_TWIN_FOUNTAINS_GODDESS_EAST         = 8,
    MERCURY_LIGHTHOUSE_ENTRANCE_TWIN_FOUNTAINS_FROM_GODDESS_WEST    = 9,
    MERCURY_LIGHTHOUSE_ENTRANCE_TWIN_FOUNTAINS_FROM_EAST_WATERFALLS = 10,
    MERCURY_LIGHTHOUSE_ENTRANCE_FROM_MERCURY_LIGHTHOUSE_LOWER_WEST  = 11,
    MERCURY_LIGHTHOUSE_ENTRANCE_FROM_MERCURY_LIGHTHOUSE_LOWER_WEST_NORTHWEST =
        12,
    MERCURY_LIGHTHOUSE_ENTRANCE_DRY_FOUNTAIN_FROM_WEST_WATERFALLS       = 13,
    MERCURY_LIGHTHOUSE_ENTRANCE_FROM_MERCURY_LIGHTHOUSE_LOWER_NORTHEAST = 14,
    MERCURY_LIGHTHOUSE_ENTRANCE_FROM_MERCURY_LIGHTHOUSE_LOWER_EAST_NORTHEAST =
        15,
    MERCURY_LIGHTHOUSE_ENTRANCE_CHEST_FOUNTAIN_FROM_EAST_WATERFALLS  = 16,
    MERCURY_LIGHTHOUSE_ENTRANCE_WEST_WATERFALLS_FROM_TWIN_FOUNTAINS  = 17,
    MERCURY_LIGHTHOUSE_ENTRANCE_WEST_WATERFALLS_FROM_EAST_WATERFALLS = 18,
    MERCURY_LIGHTHOUSE_ENTRANCE_EAST_WATERFALLS_FROM_TWIN_FOUNTAINS  = 19,
    MERCURY_LIGHTHOUSE_ENTRANCE_EAST_WATERFALLS_FROM_WEST_WATERFALLS = 20,
    MERCURY_LIGHTHOUSE_ENTRANCE_FROM_MERCURY_LIGHTHOUSE_LOWER_PIPE   = 25,
    MERCURY_LIGHTHOUSE_ENTRANCE_SIX_STATUES_BEFORE_LIZARD_MAN =
        30, // Where Mia tries the doorway again and again while the Lizard Man
            // blocks it.
    MERCURY_LIGHTHOUSE_ENTRANCE_SIX_STATUES_AFTER_LIZARD_MAN =
        31, // Where the party
    // comes back from the battle with the Lizard Man.
    MERCURY_LIGHTHOUSE_ENTRANCE_SIX_STATUES_UNUSED_NORTH =
        60, // no exit leads here
    MERCURY_LIGHTHOUSE_ENTRANCE_SIX_STATUES_UNUSED_MIDDLE =
        99, // No exit leads here.
};

// SceneIdMercuryLighthouseEntrance's exits that no entrance shares a number
// with.
enum
{
    MERCURY_LIGHTHOUSE_ENTRANCE_TWIN_FOUNTAINS_TO_WEST_WATERFALLS          = 6,
    MERCURY_LIGHTHOUSE_ENTRANCE_TWIN_FOUNTAINS_TO_GODDESS_WEST             = 7,
    MERCURY_LIGHTHOUSE_ENTRANCE_TWIN_FOUNTAINS_TO_EAST_WATERFALLS          = 9,
    MERCURY_LIGHTHOUSE_ENTRANCE_TO_MERCURY_LIGHTHOUSE_LOWER_WEST           = 10,
    MERCURY_LIGHTHOUSE_ENTRANCE_TO_MERCURY_LIGHTHOUSE_LOWER_WEST_NORTHWEST = 11,
    MERCURY_LIGHTHOUSE_ENTRANCE_TO_MERCURY_LIGHTHOUSE_LOWER_SOUTHWEST      = 12,
    MERCURY_LIGHTHOUSE_ENTRANCE_TO_MERCURY_LIGHTHOUSE_LOWER_EAST_NORTHEAST = 13,
    MERCURY_LIGHTHOUSE_ENTRANCE_EAST_WATERFALLS_TO_WEST_WATERFALLS         = 14,
    MERCURY_LIGHTHOUSE_ENTRANCE_WEST_WATERFALLS_TO_EAST_WATERFALLS         = 15,
    MERCURY_LIGHTHOUSE_ENTRANCE_WEST_WATERFALLS_TO_TWIN_FOUNTAINS          = 16,
    MERCURY_LIGHTHOUSE_ENTRANCE_WEST_WATERFALLS_TO_DRY_FOUNTAIN            = 17,
    MERCURY_LIGHTHOUSE_ENTRANCE_EAST_WATERFALLS_TO_TWIN_FOUNTAINS          = 18,
    MERCURY_LIGHTHOUSE_ENTRANCE_EAST_WATERFALLS_TO_CHEST_FOUNTAIN          = 19,
    MERCURY_LIGHTHOUSE_ENTRANCE_TO_SIX_STATUES_BEFORE_LIZARD_MAN           = 20,
    MERCURY_LIGHTHOUSE_ENTRANCE_TO_MERCURY_LIGHTHOUSE_LOWER_PIPE           = 50,
    MERCURY_LIGHTHOUSE_ENTRANCE_TO_SIX_STATUES_AFTER_LIZARD_MAN            = 63,
};

// SceneIdMercuryLighthouseLower's doors and entrances: a door's one number
// names both ways.
enum
{
    MERCURY_LIGHTHOUSE_LOWER_MERCURY_LIGHTHOUSE_ENTRANCE_WEST           = 1,
    MERCURY_LIGHTHOUSE_LOWER_MERCURY_LIGHTHOUSE_ENTRANCE_WEST_NORTHWEST = 2,
    MERCURY_LIGHTHOUSE_LOWER_POOL_STATUE                                = 3,
    MERCURY_LIGHTHOUSE_LOWER_MERCURY_LIGHTHOUSE_ENTRANCE_EAST_NORTHEAST = 4,
    MERCURY_LIGHTHOUSE_LOWER_WATERFALLS_FROM_STATUE                     = 5,
    MERCURY_LIGHTHOUSE_LOWER_FROM_MERCURY_LIGHTHOUSE_MIDDLE_SOUTH       = 6,
    MERCURY_LIGHTHOUSE_LOWER_FROM_MERCURY_LIGHTHOUSE_ENTRANCE_SOUTHWEST = 7,
    MERCURY_LIGHTHOUSE_LOWER_FROM_MERCURY_LIGHTHOUSE_UPPER              = 8,
    MERCURY_LIGHTHOUSE_LOWER_STATUE_POOL                                = 9,
    MERCURY_LIGHTHOUSE_LOWER_STATUE_WATERFALLS                          = 10,
    MERCURY_LIGHTHOUSE_LOWER_FROM_MERCURY_LIGHTHOUSE_MIDDLE_NORTH       = 11,
    MERCURY_LIGHTHOUSE_LOWER_FROM_MERCURY_LIGHTHOUSE_ENTRANCE_PIPE      = 15,
};

// SceneIdMercuryLighthouseLower's exits that no entrance shares a number with.
enum
{
    MERCURY_LIGHTHOUSE_LOWER_TO_MERCURY_LIGHTHOUSE_ENTRANCE_NORTHEAST = 5,
    MERCURY_LIGHTHOUSE_LOWER_TO_MERCURY_LIGHTHOUSE_UPPER              = 6,
    MERCURY_LIGHTHOUSE_LOWER_TO_MERCURY_LIGHTHOUSE_MIDDLE_NORTH       = 7,
    MERCURY_LIGHTHOUSE_LOWER_TO_MERCURY_LIGHTHOUSE_ENTRANCE_HOLE      = 8,
    MERCURY_LIGHTHOUSE_LOWER_WATERFALLS_TO_STATUE                     = 11,
    MERCURY_LIGHTHOUSE_LOWER_TO_MERCURY_LIGHTHOUSE_MIDDLE_SOUTH       = 12,
    MERCURY_LIGHTHOUSE_LOWER_TO_MERCURY_LIGHTHOUSE_ENTRANCE_PIPE      = 13,
};

// SceneIdMercuryLighthouseMiddle's doors and entrances: a door's one number
// names both ways.
enum
{
    MERCURY_LIGHTHOUSE_MIDDLE_FROM_MERCURY_LIGHTHOUSE_LOWER_SOUTH           = 1,
    MERCURY_LIGHTHOUSE_MIDDLE_PIPES_FROM_GATE                               = 2,
    MERCURY_LIGHTHOUSE_MIDDLE_FROM_MERCURY_LIGHTHOUSE_LOWER_NORTH           = 3,
    MERCURY_LIGHTHOUSE_MIDDLE_GATE_FROM_PIPES                               = 4,
    MERCURY_LIGHTHOUSE_MIDDLE_FROM_MERCURY_LIGHTHOUSE_UPPER_WEST_NORTHWEST  = 5,
    MERCURY_LIGHTHOUSE_MIDDLE_FROM_MERCURY_LIGHTHOUSE_EXTERIOR              = 6,
    MERCURY_LIGHTHOUSE_MIDDLE_FROM_MERCURY_LIGHTHOUSE_UPPER_NORTHEAST       = 7,
    MERCURY_LIGHTHOUSE_MIDDLE_FROM_MERCURY_LIGHTHOUSE_UPPER_EAST_NORTHEAST  = 8,
    MERCURY_LIGHTHOUSE_MIDDLE_FROM_MERCURY_LIGHTHOUSE_UPPER_NORTH_NORTHEAST = 9,
    MERCURY_LIGHTHOUSE_MIDDLE_FROM_MERCURY_LIGHTHOUSE_UPPER_NORTHWEST = 10,
};

// SceneIdMercuryLighthouseMiddle's exits that no entrance shares a number with.
enum
{
    MERCURY_LIGHTHOUSE_MIDDLE_TO_MERCURY_LIGHTHOUSE_LOWER_NORTH           = 1,
    MERCURY_LIGHTHOUSE_MIDDLE_GATE_TO_PIPES                               = 2,
    MERCURY_LIGHTHOUSE_MIDDLE_TO_MERCURY_LIGHTHOUSE_UPPER_WEST_NORTHWEST  = 3,
    MERCURY_LIGHTHOUSE_MIDDLE_TO_MERCURY_LIGHTHOUSE_EXTERIOR              = 4,
    MERCURY_LIGHTHOUSE_MIDDLE_TO_MERCURY_LIGHTHOUSE_UPPER_NORTHWEST       = 5,
    MERCURY_LIGHTHOUSE_MIDDLE_TO_MERCURY_LIGHTHOUSE_LOWER_SOUTH           = 6,
    MERCURY_LIGHTHOUSE_MIDDLE_PIPES_TO_GATE                               = 7,
    MERCURY_LIGHTHOUSE_MIDDLE_TO_MERCURY_LIGHTHOUSE_UPPER_NORTHEAST       = 8,
    MERCURY_LIGHTHOUSE_MIDDLE_TO_MERCURY_LIGHTHOUSE_UPPER_EAST_NORTHEAST  = 9,
    MERCURY_LIGHTHOUSE_MIDDLE_TO_MERCURY_LIGHTHOUSE_UPPER_NORTH_NORTHEAST = 10,
};

// SceneIdMercuryLighthouseUpper's doors and entrances: a door's one number
// names both ways.
enum
{
    MERCURY_LIGHTHOUSE_UPPER_MERCURY_LIGHTHOUSE_MIDDLE_WEST_NORTHWEST  = 1,
    MERCURY_LIGHTHOUSE_UPPER_MERCURY_LIGHTHOUSE_MIDDLE_NORTH_NORTHEAST = 2,
    MERCURY_LIGHTHOUSE_UPPER_MERCURY_LIGHTHOUSE_MIDDLE_NORTHWEST       = 3,
    MERCURY_LIGHTHOUSE_UPPER_ROW_STATUES_GATE                          = 4,
    MERCURY_LIGHTHOUSE_UPPER_MERCURY_LIGHTHOUSE_MIDDLE_NORTHEAST       = 5,
    MERCURY_LIGHTHOUSE_UPPER_MERCURY_LIGHTHOUSE_MIDDLE_EAST_NORTHEAST  = 6,
    MERCURY_LIGHTHOUSE_UPPER_MERCURY_LIGHTHOUSE_LOWER                  = 7,
    MERCURY_LIGHTHOUSE_UPPER_GATE_FROM_ROW_STATUES                     = 8,
    MERCURY_LIGHTHOUSE_UPPER_GATE_FROM_JETS                            = 9,
    MERCURY_LIGHTHOUSE_UPPER_MERCURY_LIGHTHOUSE_EXTERIOR_EAST          = 10,
    MERCURY_LIGHTHOUSE_UPPER_GAP_WATERFALLS                            = 11,
    MERCURY_LIGHTHOUSE_UPPER_MERCURY_LIGHTHOUSE_EXTERIOR_WEST          = 12,
    MERCURY_LIGHTHOUSE_UPPER_WATERFALLS_GAP                            = 13,
    MERCURY_LIGHTHOUSE_UPPER_JETS_GATE                                 = 14,
    MERCURY_LIGHTHOUSE_UPPER_GATE_FROM_JETS_STATUE_FALLS               = 15,
    MERCURY_LIGHTHOUSE_UPPER_JETS_FROM_GATE_STATUE_FALLS               = 16,
};

// SceneIdMercuryLighthouseUpper's exits that no entrance shares a number with.
enum
{
    MERCURY_LIGHTHOUSE_UPPER_GATE_TO_JETS              = 8,
    MERCURY_LIGHTHOUSE_UPPER_GATE_TO_ROW_STATUES       = 9,
    MERCURY_LIGHTHOUSE_UPPER_JETS_TO_GATE_STATUE_FALLS = 15,
    MERCURY_LIGHTHOUSE_UPPER_GATE_TO_JETS_STATUE_FALLS = 16,
};

// SceneIdMercuryLighthouseExterior's doors and entrances: a door's one number
// names both ways.
enum
{
    MERCURY_LIGHTHOUSE_EXTERIOR_MERCURY_LIGHTHOUSE_MIDDLE        = 1,
    MERCURY_LIGHTHOUSE_EXTERIOR_MERCURY_LIGHTHOUSE_UPPER_WEST    = 2,
    MERCURY_LIGHTHOUSE_EXTERIOR_MERCURY_LIGHTHOUSE_UPPER_EAST    = 3,
    MERCURY_LIGHTHOUSE_EXTERIOR_UPPER_PATH_WATERFALL             = 4,
    MERCURY_LIGHTHOUSE_EXTERIOR_WATERFALL_FROM_UPPER_PATH        = 10,
    MERCURY_LIGHTHOUSE_EXTERIOR_FROM_WORLD_MAP                   = 11,
    MERCURY_LIGHTHOUSE_EXTERIOR_FROM_MERCURY_LIGHTHOUSE_ENTRANCE = 12,
    MERCURY_LIGHTHOUSE_EXTERIOR_UNUSED = 13, // no exit leads here
    MERCURY_LIGHTHOUSE_EXTERIOR_FROM_MERCURY_LIGHTHOUSE_AERIE = 15,
};

// SceneIdMercuryLighthouseExterior's exits that no entrance shares a number
// with.
enum
{
    MERCURY_LIGHTHOUSE_EXTERIOR_WATERFALL_TO_UPPER_PATH        = 5,
    MERCURY_LIGHTHOUSE_EXTERIOR_TO_WORLD_MAP_EAST              = 6,
    MERCURY_LIGHTHOUSE_EXTERIOR_TO_MERCURY_LIGHTHOUSE_ENTRANCE = 7,
    MERCURY_LIGHTHOUSE_EXTERIOR_TO_WORLD_MAP_LIGHTHOUSE_LIT    = 8,
    MERCURY_LIGHTHOUSE_EXTERIOR_TO_MERCURY_LIGHTHOUSE_AERIE    = 9,
};

// SceneIdMercuryLighthouseAerie's doors and entrances: a door's one number
// names both ways.
enum
{
    MERCURY_LIGHTHOUSE_AERIE_AFTER_BEACON_LIT =
        1, // the world map sends the party here after its lighthouse cut
    MERCURY_LIGHTHOUSE_AERIE_AFTER_SATUROS_BATTLE =
        2, // scMercuryLighthouseAerieConfrontSaturos
    MERCURY_LIGHTHOUSE_AERIE_FROM_MERCURY_LIGHTHOUSE_EXTERIOR = 5,
};

// SceneIdMercuryLighthouseAerie's exits that no entrance shares a number with.
enum
{
    MERCURY_LIGHTHOUSE_AERIE_TO_MERCURY_LIGHTHOUSE_EXTERIOR = 1,
};

// SceneIdFuchinTempleGrounds's doors and entrances: a door's one number names
// both ways.
enum
{
    FUCHIN_TEMPLE_GROUNDS_WORLD_MAP                  = 1,
    FUCHIN_TEMPLE_GROUNDS_LACQUER_ROOMS_A            = 2,
    FUCHIN_TEMPLE_GROUNDS_FUCHIN_FALLS_CAVE_ENTRANCE = 3,
    FUCHIN_TEMPLE_GROUNDS_AFTER_DEFEAT =
        5, // In front of the traveling healer, where a party defeated anywhere
           // at Fuchin Temple wakes (its return point in field/return_rules.s).
};

// SceneIdLacquerRoomsA's doors and entrances: a door's one number names both
// ways.
enum
{
    LACQUER_ROOMS_A_FUCHIN_TEMPLE_GROUNDS  = 1,
    LACQUER_ROOMS_A_FEHS_SCHOOL_XIAN       = 2,
    LACQUER_ROOMS_A_HAMAS_ROOM_LAMA_TEMPLE = 3,
    LACQUER_ROOMS_A_FEHS_SCHOOL_HOUSE      = 4,
};

// SceneIdFuchinFallsCaveEntrance's doors and entrances: a door's one number
// names both ways.
enum
{
    FUCHIN_FALLS_CAVE_ENTRANCE_FUCHIN_TEMPLE_GROUNDS                = 1,
    FUCHIN_FALLS_CAVE_ENTRANCE_FUCHIN_FALLS_CAVE_ZEPHYR             = 2,
    FUCHIN_FALLS_CAVE_ENTRANCE_FUCHIN_FALLS_CAVE_ARCTIC_BLADE       = 3,
    FUCHIN_FALLS_CAVE_ENTRANCE_SOUTH_HALF_NORTH_HALF                = 4,
    FUCHIN_FALLS_CAVE_ENTRANCE_NORTH_HALF_SOUTH_HALF                = 5,
    FUCHIN_FALLS_CAVE_ENTRANCE_FUCHIN_FALLS_CAVE_DRAGONS_EYE        = 6,
    FUCHIN_FALLS_CAVE_ENTRANCE_FUCHIN_FALLS_CAVE_DRAGON_STATUE_WEST = 7,
    FUCHIN_FALLS_CAVE_ENTRANCE_FUCHIN_FALLS_CAVE_DRAGON_STATUE_EAST = 8,
};

// SceneIdFuchinFallsCaveZephyr's doors and entrances: a door's one number names
// both ways.
enum
{
    FUCHIN_FALLS_CAVE_ZEPHYR_FUCHIN_FALLS_CAVE_DRAGONS_EYE = 1,
    FUCHIN_FALLS_CAVE_ZEPHYR_FUCHIN_FALLS_CAVE_ENTRANCE    = 2,
};

// SceneIdFuchinFallsCaveDragonsEye's doors and entrances: a door's one number
// names both ways.
enum
{
    FUCHIN_FALLS_CAVE_DRAGONS_EYE_CHAMBER_LOGS                    = 1,
    FUCHIN_FALLS_CAVE_DRAGONS_EYE_FUCHIN_FALLS_CAVE_DRAGON_STATUE = 2,
    FUCHIN_FALLS_CAVE_DRAGONS_EYE_LOGS_CHAMBER                    = 3,
    FUCHIN_FALLS_CAVE_DRAGONS_EYE_FUCHIN_FALLS_CAVE_ENTRANCE      = 4,
    FUCHIN_FALLS_CAVE_DRAGONS_EYE_FUCHIN_FALLS_CAVE_ZEPHYR        = 5,
};

// SceneIdFuchinFallsCaveArcticBlade's doors and entrances: a door's one number
// names both ways.
enum
{
    FUCHIN_FALLS_CAVE_ARCTIC_BLADE_FUCHIN_FALLS_CAVE_DRAGON_STATUE = 1,
    FUCHIN_FALLS_CAVE_ARCTIC_BLADE_NORTH_HALF_SOUTH_HALF           = 2,
    FUCHIN_FALLS_CAVE_ARCTIC_BLADE_SOUTH_HALF_NORTH_HALF           = 3,
    FUCHIN_FALLS_CAVE_ARCTIC_BLADE_FUCHIN_FALLS_CAVE_ENTRANCE      = 4,
};

// SceneIdFuchinFallsCaveOrbOfForce's doors and entrances: a door's one number
// names both ways.
enum
{
    FUCHIN_FALLS_CAVE_ORB_OF_FORCE_NORTH_HALF_SOUTH_HALF                = 1,
    FUCHIN_FALLS_CAVE_ORB_OF_FORCE_SOUTH_HALF_NORTH_HALF                = 2,
    FUCHIN_FALLS_CAVE_ORB_OF_FORCE_FUCHIN_FALLS_CAVE_DRAGON_STATUE_WEST = 3,
    FUCHIN_FALLS_CAVE_ORB_OF_FORCE_FUCHIN_FALLS_CAVE_DRAGON_STATUE_EAST = 4,
};

// SceneIdFuchinFallsCaveDragonStatue's doors and entrances: a door's one number
// names both ways.
enum
{
    FUCHIN_FALLS_CAVE_DRAGON_STATUE_FROM_FUCHIN_FALLS_CAVE_ORB_OF_FORCE_EAST =
        1,
    FUCHIN_FALLS_CAVE_DRAGON_STATUE_FROM_FUCHIN_FALLS_CAVE_ORB_OF_FORCE_WEST =
        2,
    FUCHIN_FALLS_CAVE_DRAGON_STATUE_FUCHIN_FALLS_CAVE_ARCTIC_BLADE  = 3,
    FUCHIN_FALLS_CAVE_DRAGON_STATUE_NORTH_HALF_SOUTH_HALF_WEST      = 4,
    FUCHIN_FALLS_CAVE_DRAGON_STATUE_NORTH_HALF_SOUTH_HALF_MIDDLE    = 5,
    FUCHIN_FALLS_CAVE_DRAGON_STATUE_NORTH_HALF_SOUTH_HALF_EAST      = 6,
    FUCHIN_FALLS_CAVE_DRAGON_STATUE_SOUTH_HALF_NORTH_HALF_WEST      = 7,
    FUCHIN_FALLS_CAVE_DRAGON_STATUE_SOUTH_HALF_NORTH_HALF_MIDDLE    = 8,
    FUCHIN_FALLS_CAVE_DRAGON_STATUE_SOUTH_HALF_NORTH_HALF_EAST      = 9,
    FUCHIN_FALLS_CAVE_DRAGON_STATUE_FUCHIN_FALLS_CAVE_DRAGONS_EYE   = 10,
    FUCHIN_FALLS_CAVE_DRAGON_STATUE_FUCHIN_FALLS_CAVE_ENTRANCE_EAST = 11,
    FUCHIN_FALLS_CAVE_DRAGON_STATUE_FUCHIN_FALLS_CAVE_ENTRANCE_WEST = 12,
};

// SceneIdFuchinFallsCaveDragonStatue's exits that no entrance shares a number
// with.
enum
{
    FUCHIN_FALLS_CAVE_DRAGON_STATUE_TO_FUCHIN_FALLS_CAVE_ORB_OF_FORCE_WEST = 1,
    FUCHIN_FALLS_CAVE_DRAGON_STATUE_TO_FUCHIN_FALLS_CAVE_ORB_OF_FORCE_EAST = 2,
};

// SceneIdMogallForestSign's doors and entrances: a door's one number names both
// ways.
enum
{
    MOGALL_FOREST_SIGN_WORLD_MAP                      = 1,
    MOGALL_FOREST_SIGN_MOGALL_FOREST_SIDE_PATHS_WEST  = 2,
    MOGALL_FOREST_SIGN_MOGALL_FOREST_SIDE_PATHS_NORTH = 3,
    MOGALL_FOREST_SIGN_ENTRANCE_SOUTHWEST_CLEARING    = 4,
    MOGALL_FOREST_SIGN_SOUTHWEST_CLEARING_ENTRANCE    = 5,
    MOGALL_FOREST_SIGN_SOUTHWEST_CLEARING_RIVER       = 6,
    MOGALL_FOREST_SIGN_RIVER_SOUTHWEST_CLEARING       = 7,
    MOGALL_FOREST_SIGN_MOGALL_FOREST_SIDE_PATHS_EAST  = 8,
    MOGALL_FOREST_SIGN_MOGALL_FOREST_QUARTZ           = 9,
};

// SceneIdMogallForestQuartz's doors and entrances: a door's one number names
// both ways.
enum
{
    MOGALL_FOREST_QUARTZ_MOGALL_FOREST_SIGN             = 1,
    MOGALL_FOREST_QUARTZ_NORTHWEST_CLEARING_STUMPS      = 2,
    MOGALL_FOREST_QUARTZ_MOGALL_FOREST_SIDE_PATHS_NORTH = 3,
    MOGALL_FOREST_QUARTZ_STUMPS_NORTHWEST_CLEARING      = 4,
    MOGALL_FOREST_QUARTZ_STUMPS_POND                    = 5,
    MOGALL_FOREST_QUARTZ_STUMPS_NORTHEAST_CLEARING      = 6,
    MOGALL_FOREST_QUARTZ_NORTHEAST_CLEARING_STUMPS      = 7,
    MOGALL_FOREST_QUARTZ_NORTHEAST_CLEARING_RIVER       = 8,
    MOGALL_FOREST_QUARTZ_POND_STUMPS                    = 9,
    MOGALL_FOREST_QUARTZ_RIVER_NORTHEAST_CLEARING       = 10,
    MOGALL_FOREST_QUARTZ_MOGALL_FOREST_KILLER_APE       = 11,
    MOGALL_FOREST_QUARTZ_MOGALL_FOREST_SIDE_PATHS_SOUTH = 12,
};

// SceneIdMogallForestKillerApe's doors and entrances: a door's one number names
// both ways.
enum
{
    MOGALL_FOREST_KILLER_APE_NORTHWEST_CLEARING_STUMPS      = 1,
    MOGALL_FOREST_KILLER_APE_MOGALL_FOREST_QUARTZ           = 2,
    MOGALL_FOREST_KILLER_APE_MOGALL_FOREST_SIDE_PATHS_WEST  = 3,
    MOGALL_FOREST_KILLER_APE_STUMPS_CHEST                   = 4,
    MOGALL_FOREST_KILLER_APE_STUMPS_NORTHWEST_CLEARING      = 5,
    MOGALL_FOREST_KILLER_APE_STUMPS_RIVER                   = 6,
    MOGALL_FOREST_KILLER_APE_CHEST_STUMPS                   = 7,
    MOGALL_FOREST_KILLER_APE_RIVER_STUMPS                   = 8,
    MOGALL_FOREST_KILLER_APE_MOGALL_FOREST_SIDE_PATHS_EAST  = 9,
    MOGALL_FOREST_KILLER_APE_MOGALL_FOREST_SIDE_PATHS_SOUTH = 10,
    MOGALL_FOREST_KILLER_APE_RIVER_BRIDGES                  = 11,
    MOGALL_FOREST_KILLER_APE_BRIDGES_RIVER                  = 12,
    MOGALL_FOREST_KILLER_APE_WORLD_MAP                      = 13,
    MOGALL_FOREST_KILLER_APE_AFTER_KILLER_APE_ATTACKS =
        15, // scMogallForestKillerApeAttacks
};

// SceneIdMogallForestSidePaths's doors and entrances: a door's one number names
// both ways.
enum
{
    MOGALL_FOREST_SIDE_PATHS_MOGALL_FOREST_SIGN_NORTH       = 1,
    MOGALL_FOREST_SIDE_PATHS_MOGALL_FOREST_SIGN_WEST        = 2,
    MOGALL_FOREST_SIDE_PATHS_MOGALL_FOREST_QUARTZ_NORTH     = 3,
    MOGALL_FOREST_SIDE_PATHS_MOGALL_FOREST_QUARTZ_SOUTH     = 4,
    MOGALL_FOREST_SIDE_PATHS_MOGALL_FOREST_KILLER_APE_WEST  = 5,
    MOGALL_FOREST_SIDE_PATHS_MOGALL_FOREST_KILLER_APE_EAST  = 6,
    MOGALL_FOREST_SIDE_PATHS_MOGALL_FOREST_KILLER_APE_SOUTH = 7,
    MOGALL_FOREST_SIDE_PATHS_MOGALL_FOREST_SIGN_EAST        = 8,
    MOGALL_FOREST_SIDE_PATHS_NORTH_CLEARING_EAST            = 9,
    MOGALL_FOREST_SIDE_PATHS_WEST_CLEARING_WEST             = 10,
};

// SceneIdMogallForestSidePaths's exits that no entrance shares a number with.
enum
{
    MOGALL_FOREST_SIDE_PATHS_TO_NORTH_CLEARING_WEST      = 11,
    MOGALL_FOREST_SIDE_PATHS_TO_WEST_CLEARING_EAST       = 12,
    MOGALL_FOREST_SIDE_PATHS_TO_CENTER_CLEARING          = 13,
    MOGALL_FOREST_SIDE_PATHS_TO_EAST_CLEARING            = 14,
    MOGALL_FOREST_SIDE_PATHS_TO_SOUTHWEST_CLEARING       = 15,
    MOGALL_FOREST_SIDE_PATHS_TO_SOUTH_CLEARING_NORTHWEST = 16,
    MOGALL_FOREST_SIDE_PATHS_TO_SOUTH_CLEARING_SOUTHWEST = 17,
    MOGALL_FOREST_SIDE_PATHS_TO_SOUTHEAST_CLEARING       = 18,
    MOGALL_FOREST_SIDE_PATHS_TO_NORTH_CLEARING_EAST      = 19,
    MOGALL_FOREST_SIDE_PATHS_TO_WEST_CLEARING_WEST       = 20,
};

// SceneIdXian's doors and entrances: a door's one number names both ways.
enum
{
    XIAN_HOUSE                            = 1,
    XIAN_WEAPON_AND_ARMOR_SHOP            = 5,
    XIAN_FROM_HOUSE_NORTH                 = 6,
    XIAN_FROM_LACQUER_ROOMS_B_EAST        = 7,
    XIAN_FROM_LACQUER_ROOMS_B_SOUTH       = 8,
    XIAN_FROM_LACQUER_ROOMS_B_WEST        = 9,
    XIAN_FROM_LACQUER_ROOMS_A_FEHS_SCHOOL = 10,
    XIAN_FROM_SANCTUM_WEST                = 11,
};

// SceneIdXian's exits that no entrance shares a number with.
enum
{
    XIAN_TO_HOUSE_NORTH                 = 2,
    XIAN_TO_LACQUER_ROOMS_B_EAST        = 3,
    XIAN_TO_INN                         = 4,
    XIAN_TO_SANCTUM                     = 6,
    XIAN_TO_LACQUER_ROOMS_A_FEHS_SCHOOL = 7,
    XIAN_TO_WORLD_MAP                   = 8,
};

// SceneIdLacquerRoomsB's doors and entrances: a door's one number names both
// ways.
enum
{
    LACQUER_ROOMS_B_HOUSE =
        1, // The room behind Xian's house door; through XIAN_HOUSE.
    LACQUER_ROOMS_B_HOUSE_NORTH =
        2, // The room holds the hsus house; through XIAN_TO_HOUSE_NORTH.
    LACQUER_ROOMS_B_XIAN_EAST = 3,
    LACQUER_ROOMS_B_INN_SOUTH =
        4, // The room holds the inn; through XIAN_TO_INN.
    LACQUER_ROOMS_B_INN_GUEST_ROOMS_INN = 5,
    LACQUER_ROOMS_B_WEAPON_AND_ARMOR_SHOP =
        6, // Through XIAN_WEAPON_AND_ARMOR_SHOP.
    LACQUER_ROOMS_B_INN_INN_GUEST_ROOMS = 7, // The room holds the inn.
    LACQUER_ROOMS_B_LACQUER_ROOMS_A_FEHS_SCHOOL =
        8, // The room behind LacquerRoomsA's house door; through
    // LACQUER_ROOMS_A_FEHS_SCHOOL_HOUSE.
};

// SceneIdLacquerRoomsB's exits that no entrance shares a number with.
enum
{
    LACQUER_ROOMS_B_WEAPON_AND_ARMOR_SHOP_TO_XIAN = 1,
    LACQUER_ROOMS_B_HOUSE_NORTH_TO_XIAN           = 2,
    LACQUER_ROOMS_B_TO_XIAN_SOUTH                 = 4,
    LACQUER_ROOMS_B_TO_XIAN_WEST                  = 6,
};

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

// SceneIdAltin's doors and entrances: a door's one number names both ways.
enum
{
    ALTIN_WORLD_MAP                    = 1,
    ALTIN_COTTAGE_ROOMS_D_INN          = 2,
    ALTIN_SANCTUM                      = 3,
    ALTIN_COTTAGE_ROOMS_D_EAST_HOUSE   = 4,
    ALTIN_COTTAGE_ROOMS_D_CLIFF_HOUSE  = 5,
    ALTIN_COTTAGE_ROOMS_D_SOUTH_HOUSE  = 6,
    ALTIN_COTTAGE_ROOMS_D_ITEM_SHOP    = 7,
    ALTIN_COTTAGE_ROOMS_D_ARMOR_SHOP   = 8,
    ALTIN_COTTAGE_ROOMS_D_WEAPON_SHOP  = 9,
    ALTIN_ALTIN_PEAK_FIRST_WATER_BEAST = 10,
    ALTIN_ALTIN_PEAK_SOUTH_ENTRANCE    = 11,
    ALTIN_ALTIN_PEAK_JUNCTION          = 12,
    ALTIN_ALTIN_PEAK_SPRITZ            = 13,
};

// SceneIdCottageRoomsD's doors and entrances: a door's one number names both
// ways.
enum
{
    COTTAGE_ROOMS_D_EAST_HOUSE_ALTIN  = 1,
    COTTAGE_ROOMS_D_CLIFF_HOUSE_ALTIN = 2,
    COTTAGE_ROOMS_D_SOUTH_HOUSE_ALTIN = 3,
    COTTAGE_ROOMS_D_WEAPON_SHOP_ALTIN = 4,
    COTTAGE_ROOMS_D_ITEM_SHOP_ALTIN   = 5,
    COTTAGE_ROOMS_D_ARMOR_SHOP_ALTIN  = 6,
    COTTAGE_ROOMS_D_INN_ALTIN         = 7,
    COTTAGE_ROOMS_D_INN_INN_UPSTAIRS  = 8,
    COTTAGE_ROOMS_D_INN_UPSTAIRS_INN  = 9,
};

// SceneIdAltinPeakFirstWaterBeast's doors and entrances: a door's one number
// names both ways.
enum
{
    ALTIN_PEAK_FIRST_WATER_BEAST_ALTIN = 1,
};

// SceneIdAltinPeakRailTunnel's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTIN_PEAK_RAIL_TUNNEL_ALTIN_PEAK_SOUTH_ENTRANCE     = 1,
    ALTIN_PEAK_RAIL_TUNNEL_ALTIN_PEAK_SECOND_WATER_BEAST = 2,
};

// SceneIdAltinPeakSecondWaterBeast's doors and entrances: a door's one number
// names both ways.
enum
{
    ALTIN_PEAK_SECOND_WATER_BEAST_ALTIN_PEAK_RAIL_TUNNEL = 1,
    ALTIN_PEAK_SECOND_WATER_BEAST_LAKE_CHEST_ROOM        = 2,
    ALTIN_PEAK_SECOND_WATER_BEAST_CHEST_ROOM_LAKE        = 3,
};

// SceneIdAltinPeakSouthEntrance's doors and entrances: a door's one number
// names both ways.
enum
{
    ALTIN_PEAK_SOUTH_ENTRANCE_ALTIN                  = 1,
    ALTIN_PEAK_SOUTH_ENTRANCE_TUNNEL_FLOODED_CHAMBER = 2,
    ALTIN_PEAK_SOUTH_ENTRANCE_ALTIN_PEAK_RAIL_TUNNEL = 3,
    ALTIN_PEAK_SOUTH_ENTRANCE_FLOODED_CHAMBER_TUNNEL = 4,
    ALTIN_PEAK_SOUTH_ENTRANCE_ALTIN_PEAK_POOL        = 5,
    ALTIN_PEAK_SOUTH_ENTRANCE_ALPINE_CROSSING_WEST   = 6,
    ALTIN_PEAK_SOUTH_ENTRANCE_ALPINE_CROSSING_EAST   = 7,
};

// SceneIdAltinPeakThirdWaterBeast's doors and entrances: a door's one number
// names both ways.
enum
{
    ALTIN_PEAK_THIRD_WATER_BEAST_ALTIN_PEAK_POOL = 1,
};

// SceneIdAltinPeakPool's doors and entrances: a door's one number names both
// ways.
enum
{
    ALTIN_PEAK_POOL_ALTIN_PEAK_SOUTH_ENTRANCE    = 1,
    ALTIN_PEAK_POOL_NORTH_SOUTHWEST              = 2,
    ALTIN_PEAK_POOL_SOUTHWEST_NORTH              = 3,
    ALTIN_PEAK_POOL_SOUTHWEST_SOUTHEAST          = 4,
    ALTIN_PEAK_POOL_SOUTHEAST_SOUTHWEST          = 5,
    ALTIN_PEAK_POOL_ALTIN_PEAK_THIRD_WATER_BEAST = 6,
};

// SceneIdAltinPeakSpritz's doors and entrances: a door's one number names both
// ways.
enum
{
    ALTIN_PEAK_SPRITZ_ALTIN_PEAK_JUNCTION      = 1,
    ALTIN_PEAK_SPRITZ_ALTIN_PEAK_FALLING_ROCKS = 2,
    ALTIN_PEAK_SPRITZ_ALTIN                    = 3,
};

// SceneIdAltinPeakJunction's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTIN_PEAK_JUNCTION_ALTIN_PEAK_SPRITZ              = 1,
    ALTIN_PEAK_JUNCTION_ALTIN_PEAK_FALLING_ROCKS_NORTH = 2,
    ALTIN_PEAK_JUNCTION_ALTIN_PEAK_WEST_EXIT           = 3,
    ALTIN_PEAK_JUNCTION_ALTIN                          = 4,
    ALTIN_PEAK_JUNCTION_ALTIN_PEAK_FALLING_ROCKS_SOUTH = 5,
};

// SceneIdAltinPeakFallingRocks's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTIN_PEAK_FALLING_ROCKS_ALTIN_PEAK_SPRITZ         = 1,
    ALTIN_PEAK_FALLING_ROCKS_WEST_EAST                 = 2,
    ALTIN_PEAK_FALLING_ROCKS_ALTIN_PEAK_JUNCTION_SOUTH = 3,
    ALTIN_PEAK_FALLING_ROCKS_EAST_WEST                 = 4,
    ALTIN_PEAK_FALLING_ROCKS_ALTIN_PEAK_JUNCTION_NORTH = 5,
    ALTIN_PEAK_FALLING_ROCKS_ALTIN_PEAK_HYDROS_STATUE  = 6,
};

// SceneIdAltinPeakHydrosStatue's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTIN_PEAK_HYDROS_STATUE_ALTIN_PEAK_FALLING_ROCKS = 1,
};

// SceneIdAltinPeakWestExit's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTIN_PEAK_WEST_EXIT_ALTIN_PEAK_JUNCTION = 1,
    ALTIN_PEAK_WEST_EXIT_TUNNEL_CHEST_ROOM   = 2,
    ALTIN_PEAK_WEST_EXIT_CHEST_ROOM_TUNNEL   = 3,
    ALTIN_PEAK_WEST_EXIT_WORLD_MAP           = 4,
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

// SceneIdVaultCavePassage's doors and entrances: a door's one number names both
// ways.
enum
{
    VAULT_CAVE_PASSAGE_VAULT_CAVE_MOUTH              = 1,
    VAULT_CAVE_PASSAGE_VAULT_CAVE_VAMBRACE_NORTHWEST = 2,
    VAULT_CAVE_PASSAGE_NORTH_WATER_ROOM_WEST         = 3,
    VAULT_CAVE_PASSAGE_NORTH_WATER_ROOM_EAST         = 4,
    VAULT_CAVE_PASSAGE_WATER_ROOM_NORTH_WEST         = 5,
    VAULT_CAVE_PASSAGE_VAULT_CAVE_VAMBRACE_EAST      = 6,
    VAULT_CAVE_PASSAGE_VAULT_CAVE_VAMBRACE_SOUTHEAST = 7,
    VAULT_CAVE_PASSAGE_WATER_ROOM_CHEST              = 8,
    VAULT_CAVE_PASSAGE_CHEST_WATER_ROOM              = 9,
    VAULT_CAVE_PASSAGE_VAULT_REVISIT                 = 10,
    VAULT_CAVE_PASSAGE_LADDER_CHEST                  = 11,
    VAULT_CAVE_PASSAGE_CHEST_LADDER                  = 12,
    VAULT_CAVE_PASSAGE_WATER_ROOM_NORTH_EAST         = 13,
};

// SceneIdVaultCaveVambrace's doors and entrances: a door's one number names
// both ways.
enum
{
    VAULT_CAVE_VAMBRACE_VAULT_CAVE_PASSAGE_NORTH     = 1,
    VAULT_CAVE_VAMBRACE_VAULT_CAVE_MOUTH_NORTH       = 2,
    VAULT_CAVE_VAMBRACE_NORTH_FROST_ROOM             = 3,
    VAULT_CAVE_VAMBRACE_NORTH_WEST                   = 4,
    VAULT_CAVE_VAMBRACE_WEST_NORTH                   = 5,
    VAULT_CAVE_VAMBRACE_VAULT_CAVE_PASSAGE_SOUTHWEST = 6,
    VAULT_CAVE_VAMBRACE_VAULT_CAVE_MOUTH_SOUTH       = 7,
    VAULT_CAVE_VAMBRACE_FROST_ROOM_NORTH             = 8,
    VAULT_CAVE_VAMBRACE_FROST_ROOM_SOUTH             = 9,
    VAULT_CAVE_VAMBRACE_VAULT_CAVE_PASSAGE_SOUTH     = 10,
    VAULT_CAVE_VAMBRACE_SOUTH_FROST_ROOM             = 11,
    VAULT_CAVE_VAMBRACE_CHEST_FROM_FROST_ROOM        = 13,
    VAULT_CAVE_VAMBRACE_FROST_ROOM_FROM_CHEST        = 14,
};

// SceneIdVaultCaveVambrace's exits that no entrance shares a number with.
enum
{
    VAULT_CAVE_VAMBRACE_FROST_ROOM_TO_CHEST = 13,
    VAULT_CAVE_VAMBRACE_CHEST_TO_FROST_ROOM = 14,
};

// SceneIdVaultCaveMouth's doors and entrances: a door's one number names both
// ways.
enum
{
    VAULT_CAVE_MOUTH_VAULT_REVISIT             = 1,
    VAULT_CAVE_MOUTH_VAULT_CAVE_PASSAGE        = 2,
    VAULT_CAVE_MOUTH_VAULT_CAVE_VAMBRACE_SOUTH = 3,
    VAULT_CAVE_MOUTH_SOUTH_NORTH               = 4,
    VAULT_CAVE_MOUTH_NORTH_SOUTH               = 5,
    VAULT_CAVE_MOUTH_VAULT_CAVE_VAMBRACE_NORTH = 6,
};

// SceneIdKalay's doors and entrances: a door's one number names both ways.
enum
{
    KALAY_HOUSE_NORTHWEST            = 1,
    KALAY_HOUSE_NORTHEAST_UPPER      = 2,
    KALAY_HOUSE_NORTHEAST_LOWER      = 3,
    KALAY_HOUSE_SOUTHEAST            = 4,
    KALAY_WEAPON_SHOP                = 5,
    KALAY_ARMOR_SHOP                 = 6,
    KALAY_INN                        = 7,
    KALAY_KALAY_SANCTUM              = 8,
    KALAY_WORLD_MAP                  = 9,
    KALAY_FROM_WORLD_MAP_WEST_UNUSED = 10, // no exit leads here
    KALAY_HAMMET_PALACE_GROUNDS      = 11,
    KALAY_WEAPON_SHOP_COUNTER        = 12,
    KALAY_ARMOR_SHOP_COUNTER         = 13,
    KALAY_KALAY_TUNNEL_TREASURE_ROOM = 14,
};

// SceneIdKalay's exits that no entrance shares a number with.
enum
{
    KALAY_TO_WORLD_MAP_WEST = 10,
};

// SceneIdStuccoRoomsA's doors and entrances: a door's one number names both
// ways.
enum
{
    STUCCO_ROOMS_A_HOUSE_NORTHWEST                  = 1,
    STUCCO_ROOMS_A_HOUSE_NORTHEAST_UPPER            = 2,
    STUCCO_ROOMS_A_HOUSE_NORTHEAST_LOWER            = 3,
    STUCCO_ROOMS_A_HOUSE_SOUTHEAST                  = 4,
    STUCCO_ROOMS_A_WEAPON_SHOP_COUNTER              = 5,
    STUCCO_ROOMS_A_WEAPON_SHOP                      = 6,
    STUCCO_ROOMS_A_ARMOR_SHOP                       = 7,
    STUCCO_ROOMS_A_ARMOR_SHOP_COUNTER               = 8,
    STUCCO_ROOMS_A_INN_INN_PASSAGE                  = 9,
    STUCCO_ROOMS_A_INN                              = 10,
    STUCCO_ROOMS_A_INN_PASSAGE_INN                  = 11,
    STUCCO_ROOMS_A_INN_PASSAGE_GUEST_ROOM_NORTHWEST = 12,
    STUCCO_ROOMS_A_INN_PASSAGE_GUEST_ROOM_NORTHEAST = 13,
    STUCCO_ROOMS_A_INN_PASSAGE_GUEST_ROOM_SOUTHWEST = 14,
    STUCCO_ROOMS_A_INN_PASSAGE_GUEST_ROOM_SOUTHEAST = 15,
    STUCCO_ROOMS_A_GUEST_ROOM_SOUTHEAST_INN_PASSAGE = 16,
    STUCCO_ROOMS_A_GUEST_ROOM_NORTHWEST_INN_PASSAGE = 17,
    STUCCO_ROOMS_A_GUEST_ROOM_NORTHEAST_INN_PASSAGE = 18,
    STUCCO_ROOMS_A_GUEST_ROOM_SOUTHWEST_INN_PASSAGE = 19,
};

// SceneIdStuccoRoomsA's exits that no entrance shares a number with.
enum
{
    STUCCO_ROOMS_A_HOUSE_NORTHWEST_TO_KALAY       = 1,
    STUCCO_ROOMS_A_HOUSE_NORTHEAST_UPPER_TO_KALAY = 2,
    STUCCO_ROOMS_A_HOUSE_NORTHEAST_LOWER_TO_KALAY = 3,
    STUCCO_ROOMS_A_HOUSE_SOUTHEAST_TO_KALAY       = 4,
    STUCCO_ROOMS_A_WEAPON_SHOP_COUNTER_TO_KALAY   = 5,
    STUCCO_ROOMS_A_WEAPON_SHOP_TO_KALAY           = 6,
    STUCCO_ROOMS_A_ARMOR_SHOP_TO_KALAY            = 7,
    STUCCO_ROOMS_A_ARMOR_SHOP_COUNTER_TO_KALAY    = 8,
    STUCCO_ROOMS_A_INN_TO_KALAY                   = 10,
};

// SceneIdKalaySanctum's doors and entrances: a door's one number names both
// ways.
enum
{
    KALAY_SANCTUM_KALAY = 1,
    KALAY_SANCTUM_AFTER_DEFEAT =
        2, // Behind the counter, where a party defeated in Kalay wakes (its
           // return point in field/return_rules.s).
};

// SceneIdHammetPalaceGrounds's doors and entrances: a door's one number names
// both ways.
enum
{
    HAMMET_PALACE_GROUNDS_KALAY         = 1,
    HAMMET_PALACE_GROUNDS_HAMMET_PALACE = 2,
};

// SceneIdHammetPalaceGrounds's exits that no entrance shares a number with.
enum
{
    HAMMET_PALACE_GROUNDS_TO_HAMMET_PALACE_LAYANAS_ROOM = 5,
};

// SceneIdHammetPalace's doors and entrances: a door's one number names both
// ways.
enum
{
    HAMMET_PALACE_HAMMET_PALACE_GROUNDS                   = 1,
    HAMMET_PALACE_ENTRANCE_ROOM_WEST_WING                 = 2,
    HAMMET_PALACE_ENTRANCE_ROOM_EAST_WING                 = 3,
    HAMMET_PALACE_ENTRANCE_ROOM_LAYANAS_ROOM              = 4,
    HAMMET_PALACE_ENTRANCE_ROOM_LANDING                   = 5,
    HAMMET_PALACE_WEST_WING_ENTRANCE_ROOM                 = 6,
    HAMMET_PALACE_EAST_WING_ENTRANCE_ROOM                 = 7,
    HAMMET_PALACE_EAST_WING_PASSAGE_DOOR                  = 8,
    HAMMET_PALACE_LAYANAS_ROOM_ENTRANCE_ROOM              = 9,
    HAMMET_PALACE_PASSAGE_DOOR_EAST_WING                  = 10,
    HAMMET_PALACE_KALAY_TUNNEL_TREASURE_ROOM              = 11,
    HAMMET_PALACE_BEDROOM_LANDING                         = 12,
    HAMMET_PALACE_LANDING_ENTRANCE_ROOM                   = 13,
    HAMMET_PALACE_LANDING_BEDROOM                         = 14,
    HAMMET_PALACE_LAYANAS_ROOM_FROM_HAMMET_PALACE_GROUNDS = 20,
};

// SceneIdLunpa's doors and entrances: a door's one number names both ways.
enum
{
    LUNPA_WORLD_MAP             = 1,
    LUNPA_LUNPA_FORTRESS_GATES  = 2,
    LUNPA_WEST_LUNPA_CAVE       = 3,
    LUNPA_FIRST_HOME            = 4,
    LUNPA_SECOND_HOME           = 5,
    LUNPA_THIRD_HOME            = 6,
    LUNPA_WEAPON_AND_ARMOR_SHOP = 7,
    LUNPA_ITEM_SHOP             = 8,
    LUNPA_INN                   = 9,
    LUNPA_TEMPLE                = 10,
    LUNPA_CRATE_ROOM            = 11,
    LUNPA_STONE_ROOMS           = 12,
};

// SceneIdRockRooms's entrances and exits.
enum
{
    ROCK_ROOMS_FROM_SUHALLA_GATE_CHECKPOINT =
        10, // The house at the gate to Suhalla, the one room of the rooms map
            // that is not Lunpa's.
};

// SceneIdWestLunpaCave's doors and entrances: a door's one number names both
// ways.
enum
{
    WEST_LUNPA_CAVE_WORLD_MAP = 1,
    WEST_LUNPA_CAVE_LUNPA     = 2,
    WEST_LUNPA_CAVE_FROM_LUNPA_UNUSED =
        3, // WEST_LUNPA_CAVE_LUNPA again with a shorter camera; no exit leads
           // here.
};

// SceneIdWestLunpaCave's exits that no entrance shares a number with.
enum
{
    WEST_LUNPA_CAVE_BY_WAGON = 3,
};

// SceneIdKalayDocks's doors and entrances: a door's one number names both ways.
enum
{
    KALAY_DOCKS_WORLD_MAP_SOUTH = 1,
    KALAY_DOCKS_TOLBI_SHIP_DECK = 2,
    KALAY_DOCKS_COTTAGE_ROOMS_E = 3,
    KALAY_DOCKS_WORLD_MAP_NORTH = 4,
};

// SceneIdCottageRoomsE's doors and entrances: a door's one number names both
// ways.
enum
{
    COTTAGE_ROOMS_E_KALAY_DOCKS = 1,
    COTTAGE_ROOMS_E_TOLBI_DOCKS = 2,
};

// SceneIdTolbiShipDeck's doors and entrances: a door's one number names both
// ways.
enum
{
    TOLBI_SHIP_DECK_SHIP_ROOMS_PASSENGER_HOLD          = 1,
    TOLBI_SHIP_DECK_SHIP_ROOMS_CRATE_HOLD              = 2,
    TOLBI_SHIP_DECK_SHIP_ROOMS_CAPTAINS_ROOM           = 3,
    TOLBI_SHIP_DECK_FROM_TOLBI_SHIP_MAST               = 4,
    TOLBI_SHIP_DECK_FROM_KALAY_DOCKS                   = 5,
    TOLBI_SHIP_DECK_TOLBI_DOCKS                        = 6,
    TOLBI_SHIP_DECK_FROM_SHIP_ROOMS_READY              = 10,
    TOLBI_SHIP_DECK_FROM_SHIP_ROOMS_SEA_MONSTERS       = 11,
    TOLBI_SHIP_DECK_FROM_SHIP_ROOMS_MONSTERS_BOARD     = 12,
    TOLBI_SHIP_DECK_FROM_TOLBI_SHIP_MAST_SECOND_ATTACK = 13,
    TOLBI_SHIP_DECK_FROM_TOLBI_SHIP_MAST_THIRD_ATTACK  = 14,
    TOLBI_SHIP_DECK_FROM_SHIP_ROOMS_KRAKEN             = 15,
    // scTolbiShipDeckJumpIntoKrakenBattle
    TOLBI_SHIP_DECK_AFTER_JUMP_INTO_KRAKEN_BATTLE      = 16,
    TOLBI_SHIP_DECK_FROM_TOLBI_SHIP_MAST_LAND_SIGHTED  = 17,
    TOLBI_SHIP_DECK_FROM_WORLD_MAP                     = 18,
    TOLBI_SHIP_DECK_FROM_TOLBI_SHIP_MAST_OFF_COURSE    = 19,
};

// SceneIdTolbiShipDeck's exits that no entrance shares a number with.
enum
{
    TOLBI_SHIP_DECK_TO_KALAY_DOCKS                  = 4,
    TOLBI_SHIP_DECK_TO_TOLBI_SHIP_MAST              = 5,
    TOLBI_SHIP_DECK_TO_WORLD_MAP_CROSSBONE_ISLE     = 7,
    TOLBI_SHIP_DECK_TO_TOLBI_SHIP_MAST_COURSE_CLEAR = 10,
    TOLBI_SHIP_DECK_TO_SHIP_ROOMS_TURN              = 11,
    TOLBI_SHIP_DECK_TO_SHIP_ROOMS_FIRST_ATTACK      = 12,
    TOLBI_SHIP_DECK_TO_SHIP_ROOMS_SECOND_ATTACK     = 13,
    TOLBI_SHIP_DECK_TO_SHIP_ROOMS_THIRD_ATTACK      = 14,
    TOLBI_SHIP_DECK_TO_WORLD_MAP_REACH_TOLBI        = 15,
    TOLBI_SHIP_DECK_TO_SHIP_ROOMS_ISLAND            = 16,
    TOLBI_SHIP_DECK_TO_SHIP_ROOMS_SWITCH_TEAMS      = 17,
};

// SceneIdTolbiShipMast's doors and entrances: a door's one number names both
// ways.
enum
{
    TOLBI_SHIP_MAST_TOLBI_SHIP_DECK                   = 1,
    TOLBI_SHIP_MAST_FROM_TOLBI_SHIP_DECK_COURSE_CLEAR = 10,
    TOLBI_SHIP_MAST_FROM_WORLD_MAP_FIRST_ATTACK       = 11,
    TOLBI_SHIP_MAST_FROM_WORLD_MAP_SECOND_ATTACK      = 12,
    TOLBI_SHIP_MAST_FROM_WORLD_MAP_THIRD_ATTACK       = 13,
    TOLBI_SHIP_MAST_FROM_WORLD_MAP_LAND_HO            = 14,
};

// SceneIdTolbiShipMast's exits that no entrance shares a number with.
enum
{
    TOLBI_SHIP_MAST_TO_SHIP_ROOMS_CAST_OFF           = 10,
    TOLBI_SHIP_MAST_TO_SHIP_ROOMS_MONSTERS           = 11,
    TOLBI_SHIP_MAST_TO_TOLBI_SHIP_DECK_SECOND_ATTACK = 12,
    TOLBI_SHIP_MAST_TO_TOLBI_SHIP_DECK_THIRD_ATTACK  = 13,
    TOLBI_SHIP_MAST_TO_TOLBI_SHIP_DECK_LAND_SIGHTED  = 14,
    TOLBI_SHIP_MAST_TO_TOLBI_SHIP_DECK_OFF_COURSE    = 15,
};

// SceneIdShipRooms's doors and entrances: a door's one number names both ways.
enum
{
    SHIP_ROOMS_PASSENGER_HOLD_TOLBI_SHIP_DECK                 = 1,
    SHIP_ROOMS_PASSENGER_HOLD_ROWING_DECK                     = 2,
    SHIP_ROOMS_CRATE_HOLD_TOLBI_SHIP_DECK                     = 3,
    SHIP_ROOMS_ROWING_DECK_PASSENGER_HOLD                     = 4,
    SHIP_ROOMS_CAPTAINS_ROOM_TOLBI_SHIP_DECK                  = 5,
    SHIP_ROOMS_CAPTAINS_ROOM_FROM_TOLBI_SHIP_MAST_CAST_OFF    = 10,
    SHIP_ROOMS_PASSENGER_HOLD_FROM_CAPTAINS_ROOM_CALL_TO_OARS = 11,
    SHIP_ROOMS_ROWING_DECK_FROM_PASSENGER_HOLD_ROWING         = 12,
    SHIP_ROOMS_CAPTAINS_ROOM_FROM_TOLBI_SHIP_MAST_MONSTERS    = 13,
    SHIP_ROOMS_CAPTAINS_ROOM_FROM_TOLBI_SHIP_DECK_TURN        = 14,
    SHIP_ROOMS_ROWING_DECK_FROM_TOLBI_SHIP_DECK_FIRST_ATTACK  = 15,
    SHIP_ROOMS_ROWING_DECK_AFTER_FIRST_ATTACK_BATTLE =
        16, // scShipRoomsFightRowingDeckMonsters
    SHIP_ROOMS_ROWING_DECK_FROM_TOLBI_SHIP_DECK_SECOND_ATTACK = 17,
    SHIP_ROOMS_ROWING_DECK_AFTER_SECOND_ATTACK_BATTLE =
        18, // scShipRoomsFightRowingDeckMonsters
    SHIP_ROOMS_ROWING_DECK_FROM_TOLBI_SHIP_DECK_THIRD_ATTACK = 19,
    // scShipRoomsFightRowingDeckMonsters
    SHIP_ROOMS_ROWING_DECK_AFTER_THIRD_ATTACK_BATTLE         = 20,
    SHIP_ROOMS_WORLD_MAP                                     = 21,
    SHIP_ROOMS_CAPTAINS_ROOM_FROM_TOLBI_SHIP_DECK_ISLAND     = 22,
    SHIP_ROOMS_ROWING_DECK_FROM_WORLD_MAP_ISLAND             = 23,
    SHIP_ROOMS_ROWING_DECK_FROM_TOLBI_SHIP_DECK_SWITCH_TEAMS = 24,
    SHIP_ROOMS_PASSENGER_HOLD_AFTER_DEFEAT =
        30, // Where a defeat in the monster attacks or the Kraken battle
            // returns the party (MainRoutineStateWork.restartEntrance): the
            // voyage's flags are cleared and the party goes up on deck.
};

// SceneIdShipRooms's exits that no entrance shares a number with.
enum
{
    SHIP_ROOMS_ROWING_DECK_TO_TOLBI_SHIP_DECK_READY            = 10,
    SHIP_ROOMS_CAPTAINS_ROOM_TO_PASSENGER_HOLD_CALL_TO_OARS    = 11,
    SHIP_ROOMS_PASSENGER_HOLD_TO_ROWING_DECK_ROWING            = 12,
    SHIP_ROOMS_ROWING_DECK_TO_WORLD_MAP_SAIL_TO_FIRST_ATTACK   = 13,
    SHIP_ROOMS_CAPTAINS_ROOM_TO_TOLBI_SHIP_DECK_SEA_MONSTERS   = 14,
    SHIP_ROOMS_CAPTAINS_ROOM_TO_TOLBI_SHIP_DECK_MONSTERS_BOARD = 15,
    SHIP_ROOMS_ROWING_DECK_TO_WORLD_MAP_SAIL_TO_SECOND_ATTACK  = 16,
    SHIP_ROOMS_ROWING_DECK_TO_WORLD_MAP_SAIL_TO_THIRD_ATTACK   = 17,
    SHIP_ROOMS_ROWING_DECK_TO_WORLD_MAP_SAIL_TO_KRAKEN         = 18,
    SHIP_ROOMS_ROWING_DECK_TO_TOLBI_SHIP_DECK_KRAKEN           = 19,
    SHIP_ROOMS_ROWING_DECK_TO_WORLD_MAP_SAIL_TO_LAND           = 20,
};

// SceneIdTolbiDocks's doors and entrances: a door's one number names both ways.
enum
{
    TOLBI_DOCKS_FROM_TOLBI_SHIP_DECK = 1,
    TOLBI_DOCKS_FROM_WORLD_MAP       = 2,
    TOLBI_DOCKS_COTTAGE_ROOMS_E      = 3,
};

// SceneIdTolbiDocks's exits that no entrance shares a number with.
enum
{
    TOLBI_DOCKS_TO_WORLD_MAP       = 1,
    TOLBI_DOCKS_TO_TOLBI_SHIP_DECK = 2,
};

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

// SceneIdTolbi's doors and entrances: a door's one number names both ways.
enum
{
    TOLBI_FROM_WORLD_MAP             = 1,
    TOLBI_FROM_HOUSE_NORTHWEST       = 2,
    TOLBI_FROM_HOUSE_NORTH           = 3,
    TOLBI_FROM_INN                   = 4,
    TOLBI_FROM_LUCKY_WHEELS          = 5,
    TOLBI_FROM_HOUSE_EAST            = 6,
    TOLBI_FROM_HOUSE_SOUTHEAST       = 7,
    TOLBI_FROM_WEAPON_AND_ARMOR_SHOP = 8,
    TOLBI_FROM_HOUSE_SOUTHWEST       = 9,
    TOLBI_FROM_SANCTUM               = 10,
    TOLBI_FROM_BABI_PALACE_ENTRANCE  = 11,
    TOLBI_FROM_COLOSSEUM_ENTRANCE    = 12,
    TOLBI_LUCKY_DICE                 = 13,
    TOLBI_FROM_TOLBI_SPRING          = 20,
    TOLBI_DEBUG_BY_SPROUT =
        30, // Beside the sprout on the town's east side, facing north. No exit
            // leads to it: only the debug scene selector, which exits to any
            // entrance from 0 to 99, reaches it.
};

// SceneIdTolbi's exits that no entrance shares a number with.
enum
{
    TOLBI_TO_HOUSE_NORTHWEST       = 1,
    TOLBI_TO_HOUSE_NORTH           = 2,
    TOLBI_TO_INN                   = 3,
    TOLBI_TO_LUCKY_WHEELS          = 4,
    TOLBI_TO_HOUSE_EAST            = 5,
    TOLBI_TO_HOUSE_SOUTHEAST       = 6,
    TOLBI_TO_WEAPON_AND_ARMOR_SHOP = 7,
    TOLBI_TO_HOUSE_SOUTHWEST       = 8,
    TOLBI_TO_SANCTUM               = 9,
    TOLBI_TO_BABI_PALACE_ENTRANCE  = 10,
    TOLBI_TO_COLOSSEUM_ENTRANCE    = 11,
    TOLBI_TO_WORLD_MAP             = 12,
    TOLBI_TO_TOLBI_SPRING          = 30,
};

// SceneIdStuccoRoomsB's doors and entrances: a door's one number names both
// ways.
enum
{
    STUCCO_ROOMS_B_HOUSE_EAST  = 1, // The room behind Tolbi's house east door;
                                    // through TOLBI_TO_HOUSE_EAST.
    STUCCO_ROOMS_B_HOUSE_NORTH = 2, // The room behind Tolbi's house north door;
                                    // through TOLBI_TO_HOUSE_NORTH.
    STUCCO_ROOMS_B_HOUSE_SOUTHEAST =
        3, // The room behind Tolbi's house southeast door; through
           // TOLBI_TO_HOUSE_SOUTHEAST.
    STUCCO_ROOMS_B_HOUSE_NORTHWEST =
        4, // The room behind Tolbi's house northwest door; through
           // TOLBI_TO_HOUSE_NORTHWEST.
    STUCCO_ROOMS_B_HOUSE_SOUTHWEST =
        5, // The room behind Tolbi's house southwest door; through
           // TOLBI_TO_HOUSE_SOUTHWEST.
    STUCCO_ROOMS_B_WEAPON_AND_ARMOR_SHOP =
        6, // Through TOLBI_TO_WEAPON_AND_ARMOR_SHOP.
    STUCCO_ROOMS_B_SANCTUM =
        8, // The room behind Tolbi's sanctum door; the room holds the sanctum;
           // through TOLBI_TO_SANCTUM.
    // The room behind Tolbi's inn door; through TOLBI_TO_INN.
    STUCCO_ROOMS_B_INN                              = 9,
    STUCCO_ROOMS_B_INN_INN_PASSAGE                  = 10,
    STUCCO_ROOMS_B_INN_PASSAGE_INN                  = 11,
    STUCCO_ROOMS_B_INN_PASSAGE_GUEST_ROOM_SOUTHWEST = 12,
    STUCCO_ROOMS_B_INN_PASSAGE_GUEST_ROOM_SOUTHEAST = 13,
    STUCCO_ROOMS_B_INN_PASSAGE_GUEST_ROOM_NORTHWEST = 14,
    STUCCO_ROOMS_B_INN_PASSAGE_GUEST_ROOM_NORTHEAST = 15,
    STUCCO_ROOMS_B_GUEST_ROOM_SOUTHEAST_INN_PASSAGE = 16,
    STUCCO_ROOMS_B_GUEST_ROOM_SOUTHWEST_INN_PASSAGE = 17,
    STUCCO_ROOMS_B_GUEST_ROOM_NORTHWEST_INN_PASSAGE = 18,
    STUCCO_ROOMS_B_GUEST_ROOM_NORTHEAST_INN_PASSAGE = 19,
    STUCCO_ROOMS_B_SANCTUM_NORTH = 30, // The room holds the sanctum.
};

// SceneIdStuccoRoomsB's exits that no entrance shares a number with.
enum
{
    STUCCO_ROOMS_B_HOUSE_NORTHWEST_TO_TOLBI       = 1,
    STUCCO_ROOMS_B_HOUSE_NORTH_TO_TOLBI           = 2,
    STUCCO_ROOMS_B_INN_TO_TOLBI                   = 3,
    // No cell leads to it; it puts the party outside the Lucky Wheels door.
    STUCCO_ROOMS_B_UNUSED_TO_TOLBI                = 4,
    STUCCO_ROOMS_B_HOUSE_EAST_TO_TOLBI            = 5,
    STUCCO_ROOMS_B_HOUSE_SOUTHEAST_TO_TOLBI       = 6,
    STUCCO_ROOMS_B_WEAPON_AND_ARMOR_SHOP_TO_TOLBI = 7,
    STUCCO_ROOMS_B_HOUSE_SOUTHWEST_TO_TOLBI       = 8,
    STUCCO_ROOMS_B_SANCTUM_TO_TOLBI               = 9,
};

// SceneIdStuccoRoomsC's doors and entrances: a door's one number names both
// ways.
enum
{
    STUCCO_ROOMS_C_LUCKY_DICE_FROM_TOLBI   = 10,
    STUCCO_ROOMS_C_LUCKY_WHEELS_FROM_TOLBI = 11,
    STUCCO_ROOMS_C_AFTER_OFFER_LUCKY_WHEELS =
        12, // scStuccoRoomsCOfferLuckyWheels
    STUCCO_ROOMS_C_AFTER_OFFER_LUCKY_DICE = 13, // scStuccoRoomsCOfferLuckyDice
};

// SceneIdStuccoRoomsC's exits that no entrance shares a number with.
enum
{
    STUCCO_ROOMS_C_LUCKY_DICE_TO_TOLBI   = 1,
    STUCCO_ROOMS_C_LUCKY_WHEELS_TO_TOLBI = 2,
};

// SceneIdBabiPalace's doors and entrances: a door's one number names both ways.
enum
{
    BABI_PALACE_BABI_PALACE_ENTRANCE          = 1,
    BABI_PALACE_STATUE_ROOM_CARPET_ROOM_WEST  = 2,
    BABI_PALACE_STATUE_ROOM_CARPET_ROOM_EAST  = 3,
    BABI_PALACE_STATUE_ROOM_WEST_STEPS        = 4,
    BABI_PALACE_STATUE_ROOM_EAST_STEPS        = 5,
    BABI_PALACE_STATUE_ROOM_BIG_BEDROOM_WEST  = 6,
    BABI_PALACE_STATUE_ROOM_BIG_BEDROOM_EAST  = 7,
    BABI_PALACE_BIG_BEDROOM_STATUE_ROOM_WEST  = 8,
    BABI_PALACE_BIG_BEDROOM_STATUE_ROOM_EAST  = 9,
    BABI_PALACE_SCHOLARS_LANDING_CARPET_ROOM  = 10,
    BABI_PALACE_COTTAGE_ROOMS_B               = 11,
    BABI_PALACE_TUNNEL_LANDING_CARPET_ROOM    = 12,
    BABI_PALACE_COLOSSEUM_TUNNEL              = 13,
    BABI_PALACE_BEDROOM_LANDING_MEETING_ROOM  = 16,
    BABI_PALACE_BEDROOM_LANDING_BABIS_BEDROOM = 17,
    BABI_PALACE_BABIS_BEDROOM_BEDROOM_LANDING = 18,
    BABI_PALACE_WEST_STEPS_STATUE_ROOM        = 20,
    BABI_PALACE_WEST_STEPS_WEST_ROUND_ROOM    = 21,
    BABI_PALACE_EAST_STEPS_STATUE_ROOM        = 22,
    BABI_PALACE_EAST_STEPS_EAST_ROUND_ROOM    = 23,
    BABI_PALACE_CARPET_ROOM_STATUE_ROOM_WEST  = 24,
    BABI_PALACE_CARPET_ROOM_STATUE_ROOM_EAST  = 25,
    BABI_PALACE_CARPET_ROOM_SCHOLARS_LANDING  = 26,
    BABI_PALACE_CARPET_ROOM_TUNNEL_LANDING    = 27,
    BABI_PALACE_CARPET_ROOM_NORTH_ROUND_ROOM  = 28,
    BABI_PALACE_CARPET_ROOM_SHEBAS_LANDING    = 29,
    BABI_PALACE_CARPET_ROOM_OVEN_ROOM         = 30,
    BABI_PALACE_CARPET_ROOM_SOLDIERS_ROOM     = 31,
    BABI_PALACE_CARPET_ROOM_MEETING_ROOM      = 32,
    BABI_PALACE_MEETING_ROOM_CARPET_ROOM      = 33,
    BABI_PALACE_MEETING_ROOM_BEDROOM_LANDING  = 34,
    BABI_PALACE_OVEN_ROOM_CARPET_ROOM         = 35,
    BABI_PALACE_SOLDIERS_ROOM_CARPET_ROOM     = 36,
    BABI_PALACE_WEST_ROUND_ROOM_WEST_STEPS    = 40,
    BABI_PALACE_EAST_ROUND_ROOM_EAST_STEPS    = 41,
    BABI_PALACE_NORTH_ROUND_ROOM_CARPET_ROOM  = 42,
    BABI_PALACE_SHEBAS_LANDING_CARPET_ROOM    = 43,
    BABI_PALACE_SHEBAS_LANDING_SHEBAS_ROOM    = 44,
    BABI_PALACE_SHEBAS_ROOM_SHEBAS_LANDING    = 45,
    BABI_PALACE_AFTER_BABI_SAVED =
        90, // In no table row and led to by no exit or script: only the debug
            // scene selector, which exits to any entrance by number, reaches
            // it. Arriving by it sets FLAG_BABI_SAVED.
    // As BABI_PALACE_AFTER_BABI_SAVED, and it sets FLAG_COLOSSO_OVER as well.
    BABI_PALACE_AFTER_COLOSSO                = 91,
    BABI_PALACE_FROM_COLOSSEUM_AZART_MATCH   = 98,
    BABI_PALACE_FROM_COLOSSEUM_NAVAMPA_MATCH = 99,
};

// SceneIdBabiPalaceEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    BABI_PALACE_ENTRANCE_TOLBI       = 1,
    BABI_PALACE_ENTRANCE_BABI_PALACE = 2,
};

// SceneIdColosseum's doors and entrances: a door's one number names both ways.
enum
{
    COLOSSEUM_STONE_PASSAGE_STANDS_NORTH          = 1,
    COLOSSEUM_STONE_PASSAGE_STANDS_WEST           = 2,
    COLOSSEUM_COLOSSEUM_TUNNEL                    = 4,
    COLOSSEUM_STANDS_STONE_PASSAGE_WEST           = 5,
    COLOSSEUM_STANDS_STONE_PASSAGE_NORTH          = 6,
    COLOSSEUM_FAILED_TRIAL_FROM_STANDS            = 7,
    COLOSSEUM_COLOSSEUM_AZART_MATCH_WEST          = 12,
    COLOSSEUM_FROM_COLOSSEUM_AZART_MATCH_EAST     = 21,
    COLOSSEUM_FROM_COLOSSEUM_SATRAGE_MATCH_NORTH  = 31,
    COLOSSEUM_FROM_COLOSSEUM_ENTRANCE             = 64,
    COLOSSEUM_LONG_PASSAGE_FROM_WAITING_ROOM_EAST = 65,
    COLOSSEUM_FROM_COLOSSEUM_NAVAMPA_MATCH        = 66,
    COLOSSEUM_LONG_PASSAGE_FROM_WAITING_ROOM_WEST = 67,
    COLOSSEUM_FROM_COLOSSEUM_SATRAGE_MATCH_SOUTH  = 68,
    COLOSSEUM_STANDS_FROM_TRIAL_GROUNDS           = 69,
    COLOSSEUM_CLEARED_TRIAL_FROM_STANDS           = 70,
};

// SceneIdColosseum's exits that no entrance shares a number with.
enum
{
    COLOSSEUM_STONE_PASSAGE_LOCKED_DOOR_TO_STONE_PASSAGE = 3,
    COLOSSEUM_STANDS_TO_FAILED_TRIAL                     = 7,
    COLOSSEUM_TO_COLOSSEUM_SATRAGE_MATCH_WEST            = 21,
    COLOSSEUM_TO_COLOSSEUM_SATRAGE_MATCH_EAST            = 22,
    COLOSSEUM_TO_COLOSSEUM_NAVAMPA_MATCH_NORTH           = 31,
    COLOSSEUM_TO_COLOSSEUM_NAVAMPA_MATCH_SOUTH           = 32,
    COLOSSEUM_WAITING_ROOM_TO_LONG_PASSAGE_EAST          = 64,
    COLOSSEUM_TO_COLOSSEUM_AZART_MATCH                   = 65,
    COLOSSEUM_WAITING_ROOM_TO_PILLARED_PASSAGE_EAST      = 66,
    COLOSSEUM_WAITING_ROOM_TO_LONG_PASSAGE_WEST          = 67,
    COLOSSEUM_TRIAL_GROUNDS_TO_STANDS                    = 69,
    COLOSSEUM_STANDS_TO_CLEARED_TRIAL                    = 70,
};

// SceneIdColosseumTunnel's doors and entrances: a door's one number names both
// ways.
enum
{
    COLOSSEUM_TUNNEL_BABI_PALACE = 1,
    COLOSSEUM_TUNNEL_COLOSSEUM   = 2,
};

// SceneIdColosseumEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    COLOSSEUM_ENTRANCE_TOLBI = 1,
};

// SceneIdColosseumEntrance's exits that no entrance shares a number with.
enum
{
    COLOSSEUM_ENTRANCE_TO_COLOSSEUM = 2,
};

// SceneIdColosseumAzartMatch's doors and entrances: a door's one number names
// both ways.
enum
{
    COLOSSEUM_AZART_MATCH_RACE_FROM_LEND_A_HAND = 1,
    COLOSSEUM_AZART_MATCH_FROM_COLOSSEUM_WEST   = 2,
    COLOSSEUM_AZART_MATCH_FROM_COLOSSEUM        = 3,
    COLOSSEUM_AZART_MATCH_AFTER_MATCH_WON =
        4, // The return from the battle with Azart when Isaac wins.
    COLOSSEUM_AZART_MATCH_AFTER_MATCH_LOST =
        5, // The return from the battle with Azart when Isaac loses.
};

// SceneIdColosseumAzartMatch's exits that no entrance shares a number with.
enum
{
    COLOSSEUM_AZART_MATCH_TO_COLOSSEUM_EAST   = 4,
    COLOSSEUM_AZART_MATCH_TO_BABI_PALACE      = 5,
    COLOSSEUM_AZART_MATCH_LEND_A_HAND_TO_RACE = 10,
    COLOSSEUM_AZART_MATCH_TO_COLOSSEUM_WEST   = 11,
};

// SceneIdColosseumSatrageMatch's doors and entrances: a door's one number names
// both ways.
enum
{
    COLOSSEUM_SATRAGE_MATCH_RACE_FROM_LEND_A_HAND = 1,
    COLOSSEUM_SATRAGE_MATCH_FROM_COLOSSEUM_EAST   = 2,
    COLOSSEUM_SATRAGE_MATCH_FROM_COLOSSEUM_WEST   = 3,
    COLOSSEUM_SATRAGE_MATCH_AFTER_MATCH_WON =
        4, // The return from the battle with Satrage when Isaac wins.
    COLOSSEUM_SATRAGE_MATCH_AFTER_MATCH_LOST =
        5, // The return from the battle with Satrage when Isaac loses.
};

// SceneIdColosseumSatrageMatch's exits that no entrance shares a number with.
enum
{
    COLOSSEUM_SATRAGE_MATCH_TO_COLOSSEUM_NORTH  = 4,
    COLOSSEUM_SATRAGE_MATCH_TO_BABI_PALACE      = 5,
    COLOSSEUM_SATRAGE_MATCH_LEND_A_HAND_TO_RACE = 10,
    COLOSSEUM_SATRAGE_MATCH_TO_COLOSSEUM_SOUTH  = 11,
};

// SceneIdColosseumNavampaMatch's doors and entrances: a door's one number names
// both ways.
enum
{
    COLOSSEUM_NAVAMPA_MATCH_RACE_FROM_LEND_A_HAND = 1,
    COLOSSEUM_NAVAMPA_MATCH_FROM_COLOSSEUM_SOUTH  = 2,
    COLOSSEUM_NAVAMPA_MATCH_FROM_COLOSSEUM_NORTH  = 3,
    COLOSSEUM_NAVAMPA_MATCH_AFTER_MATCH_WON =
        4, // The return from the battle with Navampa when Isaac wins.
    COLOSSEUM_NAVAMPA_MATCH_AFTER_MATCH_LOST =
        5, // The return from the battle with Navampa when Isaac loses.
};

// SceneIdColosseumNavampaMatch's exits that no entrance shares a number with.
enum
{
    COLOSSEUM_NAVAMPA_MATCH_TO_BABI_PALACE      = 4,
    COLOSSEUM_NAVAMPA_MATCH_TO_BABI_PALACE_LOST = 5,
    COLOSSEUM_NAVAMPA_MATCH_LEND_A_HAND_TO_RACE = 10,
    COLOSSEUM_NAVAMPA_MATCH_TO_COLOSSEUM        = 11,
};

// SceneIdAltmillerCaveEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTMILLER_CAVE_ENTRANCE_WORLD_MAP             = 1,
    ALTMILLER_CAVE_ENTRANCE_TORCH_CHAMBER         = 2,
    ALTMILLER_CAVE_ENTRANCE_TORCH_CHAMBER_PASSAGE = 3,
    ALTMILLER_CAVE_ENTRANCE_ALTMILLER_CAVE_BABI   = 4,
};

// SceneIdAltmillerCaveBabi's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTMILLER_CAVE_BABI_ALTMILLER_CAVE_ENTRANCE   = 10,
    ALTMILLER_CAVE_BABI_ALTMILLER_CAVE_VIAL_CHEST = 11,
};

// SceneIdAltmillerCaveVialChest's doors and entrances: a door's one number
// names both ways.
enum
{
    ALTMILLER_CAVE_VIAL_CHEST_ALTMILLER_CAVE_BABI   = 20,
    ALTMILLER_CAVE_VIAL_CHEST_ALTMILLER_CAVE_SQUALL = 21,
};

// SceneIdAltmillerCaveSquall's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTMILLER_CAVE_SQUALL_ALTMILLER_CAVE_VIAL_CHEST   = 30,
    ALTMILLER_CAVE_SQUALL_ALTMILLER_CAVE_COOKIE_CHEST = 31,
};

// SceneIdAltmillerCaveCookieChest's doors and entrances: a door's one number
// names both ways.
enum
{
    ALTMILLER_CAVE_COOKIE_CHEST_ALTMILLER_CAVE_SQUALL  = 40,
    ALTMILLER_CAVE_COOKIE_CHEST_ALTMILLER_CAVE_DRAUGHT = 41,
};

// SceneIdAltmillerCaveDraught's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTMILLER_CAVE_DRAUGHT_ALTMILLER_CAVE_COOKIE_CHEST = 50,
    ALTMILLER_CAVE_DRAUGHT_ROCKS                       = 51,
    ALTMILLER_CAVE_DRAUGHT_ROCKS_PILLAR_CAVE           = 52,
    ALTMILLER_CAVE_DRAUGHT_ROCKS_CHEST                 = 53,
    ALTMILLER_CAVE_DRAUGHT_CHEST_ROCKS                 = 54,
};

// SceneIdGondowanPassage's doors and entrances: a door's one number names both
// ways.
enum
{
    GONDOWAN_PASSAGE_WORLD_MAP_NORTH = 1,
    GONDOWAN_PASSAGE_WORLD_MAP_SOUTH = 2,
};

// SceneIdKalayTunnelEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    KALAY_TUNNEL_ENTRANCE_KALAY_TUNNEL_CAVE = 1,
    KALAY_TUNNEL_ENTRANCE_WORLD_MAP_NORTH   = 2,
    KALAY_TUNNEL_ENTRANCE_WORLD_MAP_SOUTH   = 10,
};

// SceneIdKalayTunnelCave's doors and entrances: a door's one number names both
// ways.
enum
{
    KALAY_TUNNEL_CAVE_KALAY_TUNNEL_PASSAGE  = 1,
    KALAY_TUNNEL_CAVE_KALAY_TUNNEL_ENTRANCE = 2,
};

// SceneIdKalayTunnelPassage's doors and entrances: a door's one number names
// both ways.
enum
{
    KALAY_TUNNEL_PASSAGE_KALAY_TUNNEL_TREASURE_ROOM_WEST = 1,
    KALAY_TUNNEL_PASSAGE_KALAY_TUNNEL_TREASURE_ROOM_EAST = 2,
    KALAY_TUNNEL_PASSAGE_LONG_PATH_NORTHEAST_ROOM        = 3,
    KALAY_TUNNEL_PASSAGE_NORTHEAST_ROOM_LONG_PATH        = 4,
    KALAY_TUNNEL_PASSAGE_KALAY_TUNNEL_CAVE               = 5,
};

// SceneIdKalayTunnelTreasureRoom's doors and entrances: a door's one number
// names both ways.
enum
{
    KALAY_TUNNEL_TREASURE_ROOM_HAMMET_PALACE             = 1,
    KALAY_TUNNEL_TREASURE_ROOM_KALAY_TUNNEL_PASSAGE_WEST = 2,
    KALAY_TUNNEL_TREASURE_ROOM_KALAY_TUNNEL_PASSAGE_EAST = 3,
    KALAY_TUNNEL_TREASURE_ROOM_KALAY                     = 4,
};

// SceneIdGondowanCaveRiver's doors and entrances: a door's one number names
// both ways.
enum
{
    GONDOWAN_CAVE_RIVER_GONDOWAN_CAVE_NORTH   = 1,
    GONDOWAN_CAVE_RIVER_BOULDER_PASSAGE       = 2,
    GONDOWAN_CAVE_RIVER_BOULDER_PASSAGE_RIVER = 3,
    GONDOWAN_CAVE_RIVER_GONDOWAN_CAVE_SOUTH   = 4,
};

// SceneIdGondowanCave's doors and entrances: a door's one number names both
// ways.
enum
{
    GONDOWAN_CAVE_WORLD_MAP_EAST            = 1,
    GONDOWAN_CAVE_GONDOWAN_CAVE_RIVER_NORTH = 2,
    GONDOWAN_CAVE_WEST_PASSAGE              = 3,
    GONDOWAN_CAVE_WEST_PASSAGE_EAST_CAVE    = 4,
    GONDOWAN_CAVE_GONDOWAN_CAVE_RIVER_SOUTH = 5,
    GONDOWAN_CAVE_WORLD_MAP_WEST            = 6,
};

// SceneIdLunpaFortressGates's doors and entrances: a door's one number names
// both ways.
enum
{
    LUNPA_FORTRESS_GATES_LUNPA_FORTRESS_GROUND_FLOOR  = 1,
    LUNPA_FORTRESS_GATES_LUNPA                        = 2,
    LUNPA_FORTRESS_GATES_FROM_LUNPA_FORTRESS_TOADONPA = 3,
    LUNPA_FORTRESS_GATES_AFTER_CAUGHT =
        4, // where a guard who catches the party in the fortress sends it:
    // "You're on your way out now!" (scLunpaFortressGuardThrowsPartyOut)
};

// SceneIdLunpaFortressGroundFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    LUNPA_FORTRESS_GROUND_FLOOR_LUNPA_FORTRESS_GATES             = 1,
    LUNPA_FORTRESS_GROUND_FLOOR_ENTRANCE_MAIN_PASSAGE            = 2,
    LUNPA_FORTRESS_GROUND_FLOOR_MAIN_PASSAGE_ENTRANCE            = 3,
    LUNPA_FORTRESS_GROUND_FLOOR_MAIN_PASSAGE_NORTH_PASSAGE       = 4,
    LUNPA_FORTRESS_GROUND_FLOOR_MAIN_PASSAGE_FEAST_ROOM          = 5,
    LUNPA_FORTRESS_GROUND_FLOOR_MAIN_PASSAGE_NORTHEAST_PASSAGE   = 6,
    LUNPA_FORTRESS_GROUND_FLOOR_MAIN_PASSAGE_EAST_PASSAGE        = 7,
    LUNPA_FORTRESS_GROUND_FLOOR_LUNPA_FORTRESS_UPPER_FLOOR_SOUTH = 8,
    LUNPA_FORTRESS_GROUND_FLOOR_NORTH_PASSAGE_MAIN_PASSAGE       = 9,
    LUNPA_FORTRESS_GROUND_FLOOR_LUNPA_FORTRESS_UPPER_FLOOR_NORTH = 10,
    LUNPA_FORTRESS_GROUND_FLOOR_LUNPA_FORTRESS_CAVE              = 11,
    LUNPA_FORTRESS_GROUND_FLOOR_FEAST_ROOM_MAIN_PASSAGE          = 12,
    LUNPA_FORTRESS_GROUND_FLOOR_NORTHEAST_PASSAGE_MAIN_PASSAGE   = 13,
    LUNPA_FORTRESS_GROUND_FLOOR_NORTHEAST_PASSAGE_EAST_PASSAGE   = 14,
    LUNPA_FORTRESS_GROUND_FLOOR_NORTHEAST_PASSAGE_BARREL_ROOM    = 15,
    LUNPA_FORTRESS_GROUND_FLOOR_EAST_PASSAGE_MAIN_PASSAGE        = 16,
    LUNPA_FORTRESS_GROUND_FLOOR_EAST_PASSAGE_NORTHEAST_PASSAGE   = 17,
    LUNPA_FORTRESS_GROUND_FLOOR_EAST_PASSAGE_TREASURE_ROOM       = 18,
    LUNPA_FORTRESS_GROUND_FLOOR_BARREL_ROOM_NORTHEAST_PASSAGE    = 19,
    LUNPA_FORTRESS_GROUND_FLOOR_TREASURE_ROOM_EAST_PASSAGE       = 20,
};

// SceneIdLunpaFortressUpperFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    LUNPA_FORTRESS_UPPER_FLOOR_LUNPA_FORTRESS_GROUND_FLOOR_SOUTH = 1,
    LUNPA_FORTRESS_UPPER_FLOOR_WEST_PASSAGE_NORTH_PASSAGE        = 2,
    LUNPA_FORTRESS_UPPER_FLOOR_WEST_PASSAGE_MIDDLE_PASSAGE       = 3,
    LUNPA_FORTRESS_UPPER_FLOOR_NORTH_PASSAGE_WEST_PASSAGE        = 4,
    LUNPA_FORTRESS_UPPER_FLOOR_NORTH_PASSAGE_GUARD_ROOM          = 5,
    LUNPA_FORTRESS_UPPER_FLOOR_NORTH_PASSAGE_WOMENS_ROOM         = 6,
    LUNPA_FORTRESS_UPPER_FLOOR_MIDDLE_PASSAGE_WEST_PASSAGE       = 7,
    LUNPA_FORTRESS_UPPER_FLOOR_MIDDLE_PASSAGE_FAMILY_ROOM        = 8,
    LUNPA_FORTRESS_UPPER_FLOOR_MIDDLE_PASSAGE_CELL_KEY_ROOM      = 9,
    LUNPA_FORTRESS_UPPER_FLOOR_FAMILY_ROOM_MIDDLE_PASSAGE        = 10,
    LUNPA_FORTRESS_UPPER_FLOOR_GUARD_ROOM_NORTH_PASSAGE          = 11,
    LUNPA_FORTRESS_UPPER_FLOOR_GUARD_ROOM_SOUTH_PASSAGE          = 12,
    LUNPA_FORTRESS_UPPER_FLOOR_WOMENS_ROOM_NORTH_PASSAGE         = 13,
    LUNPA_FORTRESS_UPPER_FLOOR_CELL_KEY_ROOM_MIDDLE_PASSAGE      = 14,
    LUNPA_FORTRESS_UPPER_FLOOR_CELL_KEY_ROOM_EAST_PASSAGE        = 15,
    LUNPA_FORTRESS_UPPER_FLOOR_LUNPA_FORTRESS_GROUND_FLOOR_NORTH = 16,
    LUNPA_FORTRESS_UPPER_FLOOR_SOUTH_PASSAGE_GUARD_ROOM          = 17,
    LUNPA_FORTRESS_UPPER_FLOOR_SOUTH_PASSAGE_DONPAS_ROOM         = 18,
    LUNPA_FORTRESS_UPPER_FLOOR_SOUTH_PASSAGE_EAST_PASSAGE        = 19,
    LUNPA_FORTRESS_UPPER_FLOOR_DONPAS_ROOM_SOUTH_PASSAGE         = 20,
    LUNPA_FORTRESS_UPPER_FLOOR_EAST_PASSAGE_CELL_KEY_ROOM        = 21,
    LUNPA_FORTRESS_UPPER_FLOOR_EAST_PASSAGE_SOUTH_PASSAGE        = 22,
    LUNPA_FORTRESS_UPPER_FLOOR_TONIC_ROOM_DONPAS_ROOM            = 23,
    LUNPA_FORTRESS_UPPER_FLOOR_DONPAS_ROOM_TONIC_ROOM            = 24,
    LUNPA_FORTRESS_UPPER_FLOOR_MIDDLE_PASSAGE_UNUSED =
        30, // no exit or script leads here
    LUNPA_FORTRESS_UPPER_FLOOR_GUARD_ROOM_AFTER_BATTLE =
        31, // Where the party comes back after the battle with the three guards
            // in the guard room.
};

// SceneIdLunpaFortressCave's doors and entrances: a door's one number names
// both ways.
enum
{
    LUNPA_FORTRESS_CAVE_LUNPA_FORTRESS_GROUND_FLOOR       = 1,
    LUNPA_FORTRESS_CAVE_ENTRANCE_LAKE                     = 2,
    LUNPA_FORTRESS_CAVE_LAKE_ENTRANCE                     = 3,
    LUNPA_FORTRESS_CAVE_LUNPA_FORTRESS_TOADONPA_NORTHEAST = 4,
    LUNPA_FORTRESS_CAVE_LUNPA_FORTRESS_TOADONPA_NORTH     = 5,
    LUNPA_FORTRESS_CAVE_LUNPA_FORTRESS_TOADONPA_NORTHWEST = 6,
};

// SceneIdLunpaFortressToadonpa's doors and entrances: a door's one number names
// both ways.
enum
{
    LUNPA_FORTRESS_TOADONPA_LUNPA_FORTRESS_CAVE_NORTH          = 1,
    LUNPA_FORTRESS_TOADONPA_LUNPA_FORTRESS_CAVE_NORTHEAST      = 2,
    LUNPA_FORTRESS_TOADONPA_FROM_LUNPA_FORTRESS_CAVE_NORTHWEST = 3,
    LUNPA_FORTRESS_TOADONPA_AFTER_BATTLE =
        4, // Where the party comes back after the battle with Toadonpa.
};

// SceneIdLunpaFortressToadonpa's exits that no entrance shares a number with.
enum
{
    LUNPA_FORTRESS_TOADONPA_TO_LUNPA_FORTRESS_GATES          = 4,
    LUNPA_FORTRESS_TOADONPA_TO_LUNPA_FORTRESS_CAVE_NORTHWEST = 5,
};

// SceneIdSuhallaDesertNorth's doors and entrances: a door's one number names
// both ways.
enum
{
    SUHALLA_DESERT_NORTH_WORLD_MAP            = 1,
    SUHALLA_DESERT_NORTH_SUHALLA_DESERT_SOUTH = 2,
};

// SceneIdSuhallaDesertSouth's doors and entrances: a door's one number names
// both ways.
enum
{
    SUHALLA_DESERT_SOUTH_SUHALLA_DESERT_NORTH      = 1,
    SUHALLA_DESERT_SOUTH_WORLD_MAP                 = 2,
    SUHALLA_DESERT_SOUTH_SUHALLA_DESERT_CAVES_EAST = 3,
    SUHALLA_DESERT_SOUTH_SUHALLA_DESERT_CAVES_WEST = 4,
};

// SceneIdSuhallaDesertCaves's doors and entrances: a door's one number names
// both ways.
enum
{
    SUHALLA_DESERT_CAVES_SUHALLA_DESERT_SOUTH_WEST = 1,
    SUHALLA_DESERT_CAVES_WEST_EAST                 = 2,
    SUHALLA_DESERT_CAVES_EAST_WEST                 = 3,
    SUHALLA_DESERT_CAVES_SUHALLA_DESERT_SOUTH_EAST = 4,
};

// SceneIdSuhalla's doors and entrances: a door's one number names both ways.
enum
{
    SUHALLA_INN         = 1,
    SUHALLA_SANCTUM     = 2,
    SUHALLA_SHOP        = 3,
    SUHALLA_HOUSE_SOUTH = 4,
    SUHALLA_HOUSE_EAST  = 5,
    SUHALLA_SIXTH_UNUSED =
        6,  // In the table at (120, 272), facing east, but led to by no exit.
    SUHALLA_WORLD_MAP = 10,
    SUHALLA_AFTER_BABI_SPOKE =
        90, // In no table row and led to by no exit or script: only the debug
            // scene selector reaches it. Arriving by it sets
            // FLAG_BABI_SPOKE_AFTER_COLOSSO, marking Babi's audience as held,
            // as Babi's Palace's BABI_PALACE_AFTER_COLOSSO sets the story's
            // flags up to Colosso.
};

// SceneIdSuhalla's exits that no entrance shares a number with.
enum
{
    SUHALLA_TO_WORLD_MAP_NORTH = 11,
    SUHALLA_TO_WORLD_MAP_EAST  = 12,
};

// SceneIdTimberRoomsA's doors and entrances: a door's one number names both
// ways.
enum
{
    TIMBER_ROOMS_A_INN = 1,
    TIMBER_ROOMS_A_SANCTUM =
        2, // The room behind Suhalla's sanctum door; the room holds the
           // sanctum; through SUHALLA_SANCTUM.
    TIMBER_ROOMS_A_SHOP =
        3, // The shop behind Suhalla's south-west door; through SUHALLA_SHOP.
    TIMBER_ROOMS_A_HOUSE_SOUTH = 4, // The room behind Suhalla's house south
                                    // door; through SUHALLA_HOUSE_SOUTH.
    TIMBER_ROOMS_A_HOUSE_EAST = 5, // The room behind Suhalla's house east door;
                                   // through SUHALLA_HOUSE_EAST.
    TIMBER_ROOMS_A_SANCTUM_NORTH =
        6, // Before the priest in Suhalla Sanctum, where a party defeated in
           // Suhalla wakes.
    // No exit leads here.
    TIMBER_ROOMS_A_SHOP_UNUSED         = 7,
    TIMBER_ROOMS_A_INN_GUEST_ROOM_WEST = 10,
    TIMBER_ROOMS_A_INN_GUEST_ROOM_EAST = 11,
    TIMBER_ROOMS_A_GUEST_ROOM_WEST_INN = 12,
    TIMBER_ROOMS_A_GUEST_ROOM_EAST_INN = 13,
    TIMBER_ROOMS_A_INN_LOFT            = 14,
    TIMBER_ROOMS_A_LOFT_INN            = 15,
    TIMBER_ROOMS_A_AFTER_BABI_SPOKE =
        90, // In no table row and led to by no exit or script: only the debug
            // scene selector reaches it. Arriving by it marks Babi's audience
            // as held, as SUHALLA_AFTER_BABI_SPOKE does.
};

// SceneIdTimberRoomsA's exits that no entrance shares a number with.
enum
{
    TIMBER_ROOMS_A_INN_TO_SUHALLA         = 1,
    TIMBER_ROOMS_A_SANCTUM_TO_SUHALLA     = 2,
    TIMBER_ROOMS_A_SHOP_TO_SUHALLA        = 3,
    TIMBER_ROOMS_A_HOUSE_SOUTH_TO_SUHALLA = 4,
    TIMBER_ROOMS_A_HOUSE_EAST_TO_SUHALLA  = 5,
};

// SceneIdSuhallaGateCheckpoint's doors and entrances: a door's one number names
// both ways.
enum
{
    SUHALLA_GATE_CHECKPOINT_WORLD_MAP_SOUTH       = 1,
    SUHALLA_GATE_CHECKPOINT_SUHALLA_GATE_DEW_WEST = 2,
    SUHALLA_GATE_CHECKPOINT_ROCK_ROOMS            = 3,
    SUHALLA_GATE_CHECKPOINT_SUHALLA_GATE_DEW_EAST = 4,
    SUHALLA_GATE_CHECKPOINT_WORLD_MAP_EAST        = 5,
};

// SceneIdSuhallaGateDew's doors and entrances: a door's one number names both
// ways.
enum
{
    SUHALLA_GATE_DEW_SUHALLA_GATE_CHECKPOINT_WEST = 1,
    SUHALLA_GATE_DEW_WEST_EAST                    = 2,
    SUHALLA_GATE_DEW_EAST_WEST                    = 3,
    SUHALLA_GATE_DEW_SUHALLA_GATE_CHECKPOINT_EAST = 4,
    SUHALLA_GATE_DEW_GATEWAY_CAVE                 = 5,
};

// SceneIdGatewayCave's doors and entrances: a door's one number names both
// ways.
enum
{
    GATEWAY_CAVE_SUHALLA_GATE_DEW = 1,
    GATEWAY_CAVE_NORTH_SOUTH      = 2,
    GATEWAY_CAVE_SOUTH_NORTH      = 3,
    GATEWAY_CAVE_WORLD_MAP        = 4,
};

// SceneIdTunnelRuinsGreatStatue's doors and entrances: a door's one number
// names both ways.
enum
{
    TUNNEL_RUINS_GREAT_STATUE_BABI_LIGHTHOUSE_STONE_DOOR          = 1,
    TUNNEL_RUINS_GREAT_STATUE_STATUE_FIRST_PILLARS                = 2,
    TUNNEL_RUINS_GREAT_STATUE_FIRST_PILLARS_STATUE                = 3,
    TUNNEL_RUINS_GREAT_STATUE_FIRST_PILLARS_COLUMNS_NORTH         = 4,
    TUNNEL_RUINS_GREAT_STATUE_COLUMNS_NORTH_FIRST_PILLARS         = 5,
    TUNNEL_RUINS_GREAT_STATUE_COLUMNS_NORTH_SECOND_PILLARS        = 6,
    TUNNEL_RUINS_GREAT_STATUE_COLUMNS_NORTH_SINKING_PILLARS       = 7,
    TUNNEL_RUINS_GREAT_STATUE_SECOND_PILLARS_COLUMNS_NORTH        = 8,
    TUNNEL_RUINS_GREAT_STATUE_SECOND_PILLARS_WHIRLWIND_ROOM       = 9,
    TUNNEL_RUINS_GREAT_STATUE_SINKING_PILLARS_COLUMNS_NORTH       = 10,
    TUNNEL_RUINS_GREAT_STATUE_SINKING_PILLARS_COLUMNS_SOUTH       = 11,
    TUNNEL_RUINS_GREAT_STATUE_WHIRLWIND_ROOM_SECOND_PILLARS       = 12,
    TUNNEL_RUINS_GREAT_STATUE_WHIRLWIND_ROOM_LONG_PASSAGE         = 13,
    TUNNEL_RUINS_GREAT_STATUE_LONG_PASSAGE_WHIRLWIND_ROOM         = 14,
    TUNNEL_RUINS_GREAT_STATUE_TUNNEL_RUINS_LADY_STATUES_NORTH     = 15,
    TUNNEL_RUINS_GREAT_STATUE_COLUMNS_SOUTH_SINKING_PILLARS       = 16,
    TUNNEL_RUINS_GREAT_STATUE_TUNNEL_RUINS_LADY_STATUES_SOUTHWEST = 17,
    TUNNEL_RUINS_GREAT_STATUE_TUNNEL_RUINS_LADY_STATUES_SOUTHEAST = 18,
};

// SceneIdTunnelRuinsLadyStatues's doors and entrances: a door's one number
// names both ways.
enum
{
    TUNNEL_RUINS_LADY_STATUES_FROM_BABI_LIGHTHOUSE_ENTRY_WEST          = 1,
    TUNNEL_RUINS_LADY_STATUES_FROM_BABI_LIGHTHOUSE_ENTRY_NORTH         = 2,
    TUNNEL_RUINS_LADY_STATUES_FROM_BABI_LIGHTHOUSE_ENTRY_SOUTH         = 3,
    TUNNEL_RUINS_LADY_STATUES_FROM_TUNNEL_RUINS_GREAT_STATUE_NORTH     = 4,
    TUNNEL_RUINS_LADY_STATUES_BALANCE_SOUTH                            = 5,
    TUNNEL_RUINS_LADY_STATUES_FROM_TUNNEL_RUINS_GREAT_STATUE_SOUTHWEST = 6,
    TUNNEL_RUINS_LADY_STATUES_DOUSE_PILLAR_SOUTH                       = 7,
    TUNNEL_RUINS_LADY_STATUES_PATHS_SOUTHWEST                          = 8,
    TUNNEL_RUINS_LADY_STATUES_PATHS_NORTHWEST                          = 9,
    TUNNEL_RUINS_LADY_STATUES_PATHS_SOUTHEAST                          = 10,
    TUNNEL_RUINS_LADY_STATUES_PATHS_NORTHEAST                          = 11,
    TUNNEL_RUINS_LADY_STATUES_REVEAL_STATUE_WEST                       = 12,
    TUNNEL_RUINS_LADY_STATUES_FIVE_STATUES_NORTH                       = 13,
    TUNNEL_RUINS_LADY_STATUES_FIVE_STATUES_EAST                        = 14,
    TUNNEL_RUINS_LADY_STATUES_TREE_DOOR_SOUTH                          = 15,
    TUNNEL_RUINS_LADY_STATUES_FROM_VENUS_LIGHTHOUSE_FIRST_FLOOR        = 16,
    TUNNEL_RUINS_LADY_STATUES_FROM_TUNNEL_RUINS_GREAT_STATUE_SOUTHEAST = 17,
};

// SceneIdTunnelRuinsLadyStatues's exits that no entrance shares a number with.
enum
{
    TUNNEL_RUINS_LADY_STATUES_TO_TUNNEL_RUINS_GREAT_STATUE_NORTH     = 1,
    TUNNEL_RUINS_LADY_STATUES_TO_PATHS_NORTHWEST                     = 2,
    TUNNEL_RUINS_LADY_STATUES_TO_TUNNEL_RUINS_GREAT_STATUE_SOUTHWEST = 3,
    TUNNEL_RUINS_LADY_STATUES_TO_PATHS_NORTHEAST                     = 4,
    TUNNEL_RUINS_LADY_STATUES_TO_BALANCE_SOUTH                       = 5,
    TUNNEL_RUINS_LADY_STATUES_TO_DOUSE_PILLAR_SOUTH                  = 6,
    TUNNEL_RUINS_LADY_STATUES_TO_REVEAL_STATUE_WEST                  = 7,
    TUNNEL_RUINS_LADY_STATUES_TO_FIVE_STATUES_NORTH                  = 8,
    TUNNEL_RUINS_LADY_STATUES_TO_PATHS_SOUTHWEST                     = 9,
    TUNNEL_RUINS_LADY_STATUES_TO_PATHS_SOUTHEAST                     = 10,
    TUNNEL_RUINS_LADY_STATUES_TO_TREE_DOOR_SOUTH                     = 11,
    TUNNEL_RUINS_LADY_STATUES_TO_TUNNEL_RUINS_GREAT_STATUE_SOUTHEAST = 12,
    TUNNEL_RUINS_LADY_STATUES_TO_FIVE_STATUES_EAST                   = 13,
    TUNNEL_RUINS_LADY_STATUES_TO_VENUS_LIGHTHOUSE_FIRST_FLOOR        = 14,
    TUNNEL_RUINS_LADY_STATUES_TO_BABI_LIGHTHOUSE_ENTRY_WEST          = 15,
    TUNNEL_RUINS_LADY_STATUES_TO_BABI_LIGHTHOUSE_ENTRY_SOUTH         = 16,
    TUNNEL_RUINS_LADY_STATUES_TO_BABI_LIGHTHOUSE_ENTRY_NORTH         = 17,
};

// SceneIdBabiLighthouseStoneDoor's doors and entrances: a door's one number
// names both ways.
enum
{
    BABI_LIGHTHOUSE_STONE_DOOR_TUNNEL_RUINS_GREAT_STATUE      = 1,
    BABI_LIGHTHOUSE_STONE_DOOR_BABI_LIGHTHOUSE_LUFF_WEST      = 2,
    BABI_LIGHTHOUSE_STONE_DOOR_FROM_BABI_LIGHTHOUSE_LUFF_EAST = 3,
};

// SceneIdBabiLighthouseLuff's doors and entrances: a door's one number names
// both ways.
enum
{
    BABI_LIGHTHOUSE_LUFF_SOUTH_ROOM_FROM_EAST_ROOM_WEST_STEPS   = 1,
    BABI_LIGHTHOUSE_LUFF_SOUTH_ROOM_FROM_EAST_ROOM_EAST_STEPS   = 2,
    BABI_LIGHTHOUSE_LUFF_SOUTH_ROOM_FROM_LOCKED_DOOR_ROOM       = 3,
    BABI_LIGHTHOUSE_LUFF_EAST_ROOM_FROM_WEST_ROOM_STEPS         = 4,
    BABI_LIGHTHOUSE_LUFF_EAST_ROOM_FROM_SOUTH_ROOM_WEST_STEPS   = 5,
    BABI_LIGHTHOUSE_LUFF_EAST_ROOM_FROM_SOUTH_ROOM_EAST_STEPS   = 6,
    BABI_LIGHTHOUSE_LUFF_FROM_BABI_LIGHTHOUSE_ENTRY_EAST        = 7,
    BABI_LIGHTHOUSE_LUFF_WEST_ROOM_FROM_EAST_ROOM_STEPS         = 8,
    BABI_LIGHTHOUSE_LUFF_FROM_BABI_LIGHTHOUSE_ENTRY_WEST        = 9,
    BABI_LIGHTHOUSE_LUFF_FROM_BABI_LIGHTHOUSE_STONE_DOOR_WEST   = 10,
    BABI_LIGHTHOUSE_LUFF_LOCKED_DOOR_ROOM_FROM_SOUTH_ROOM       = 11,
    BABI_LIGHTHOUSE_LUFF_EAST_ROOM_FROM_WEST_ROOM_PIT_EAST      = 12,
    BABI_LIGHTHOUSE_LUFF_SOUTH_ROOM_FROM_EAST_ROOM_PIT          = 13,
    BABI_LIGHTHOUSE_LUFF_EAST_ROOM_FROM_WEST_ROOM_PIT_SOUTHWEST = 14,
    BABI_LIGHTHOUSE_LUFF_SOUTH_ROOM_FROM_EAST_ROOM_FALL_SOUTH   = 15,
    BABI_LIGHTHOUSE_LUFF_EAST_ROOM_FROM_WEST_ROOM_PIT_NORTHWEST = 16,
    BABI_LIGHTHOUSE_LUFF_SOUTH_ROOM_FROM_EAST_ROOM_FALL_NORTH   = 17,
};

// SceneIdBabiLighthouseLuff's exits that no entrance shares a number with.
enum
{
    BABI_LIGHTHOUSE_LUFF_WEST_ROOM_TO_EAST_ROOM_STEPS         = 1,
    BABI_LIGHTHOUSE_LUFF_TO_BABI_LIGHTHOUSE_ENTRY_EAST        = 2,
    BABI_LIGHTHOUSE_LUFF_EAST_ROOM_TO_WEST_ROOM_STEPS         = 3,
    BABI_LIGHTHOUSE_LUFF_EAST_ROOM_TO_SOUTH_ROOM_WEST_STEPS   = 4,
    BABI_LIGHTHOUSE_LUFF_EAST_ROOM_TO_SOUTH_ROOM_EAST_STEPS   = 5,
    BABI_LIGHTHOUSE_LUFF_TO_BABI_LIGHTHOUSE_ENTRY_WEST        = 6,
    BABI_LIGHTHOUSE_LUFF_SOUTH_ROOM_TO_EAST_ROOM_WEST_STEPS   = 7,
    BABI_LIGHTHOUSE_LUFF_SOUTH_ROOM_TO_EAST_ROOM_EAST_STEPS   = 8,
    BABI_LIGHTHOUSE_LUFF_SOUTH_ROOM_TO_LOCKED_DOOR_ROOM       = 9,
    BABI_LIGHTHOUSE_LUFF_LOCKED_DOOR_ROOM_TO_SOUTH_ROOM       = 10,
    BABI_LIGHTHOUSE_LUFF_WEST_ROOM_TO_EAST_ROOM_PIT_EAST      = 11,
    BABI_LIGHTHOUSE_LUFF_EAST_ROOM_TO_SOUTH_ROOM_PIT          = 12,
    BABI_LIGHTHOUSE_LUFF_WEST_ROOM_TO_EAST_ROOM_PIT_SOUTHWEST = 13,
    BABI_LIGHTHOUSE_LUFF_EAST_ROOM_TO_SOUTH_ROOM_FALL_SOUTH   = 14,
    BABI_LIGHTHOUSE_LUFF_WEST_ROOM_TO_EAST_ROOM_PIT_NORTHWEST = 15,
    BABI_LIGHTHOUSE_LUFF_EAST_ROOM_TO_SOUTH_ROOM_FALL_NORTH   = 16,
    BABI_LIGHTHOUSE_LUFF_TO_BABI_LIGHTHOUSE_STONE_DOOR_EAST   = 17,
    BABI_LIGHTHOUSE_LUFF_TO_BABI_LIGHTHOUSE_STONE_DOOR_WEST   = 18,
};

// SceneIdBabiLighthouseEntry's doors and entrances: a door's one number names
// both ways.
enum
{
    BABI_LIGHTHOUSE_ENTRY_ROAD_TO_BABI_LIGHTHOUSE         = 1,
    BABI_LIGHTHOUSE_ENTRY_FROM_BABI_LIGHTHOUSE_LUFF_WEST  = 2,
    BABI_LIGHTHOUSE_ENTRY_FROM_BABI_LIGHTHOUSE_LUFF_EAST  = 3,
    BABI_LIGHTHOUSE_ENTRY_TUNNEL_RUINS_LADY_STATUES_WEST  = 4,
    BABI_LIGHTHOUSE_ENTRY_TUNNEL_RUINS_LADY_STATUES_SOUTH = 5,
    BABI_LIGHTHOUSE_ENTRY_TUNNEL_RUINS_LADY_STATUES_NORTH = 6,
};

// SceneIdBabiLighthouseEntry's exits that no entrance shares a number with.
enum
{
    BABI_LIGHTHOUSE_ENTRY_TO_BABI_LIGHTHOUSE_LUFF_EAST = 2,
    BABI_LIGHTHOUSE_ENTRY_TO_BABI_LIGHTHOUSE_LUFF_WEST = 3,
};

// SceneIdRoadToBabiLighthouse's doors and entrances: a door's one number names
// both ways.
enum
{
    ROAD_TO_BABI_LIGHTHOUSE_WORLD_MAP             = 1,
    ROAD_TO_BABI_LIGHTHOUSE_BABI_LIGHTHOUSE_ENTRY = 2,
};

// SceneIdLalivero's doors and entrances: a door's one number names both ways.
enum
{
    LALIVERO_TIMBER_ROOMS_C_NORTHWEST      = 1,
    LALIVERO_TIMBER_ROOMS_B_WEST           = 2,
    LALIVERO_TIMBER_ROOMS_C_NORTHEAST      = 3,
    LALIVERO_TIMBER_ROOMS_B_NORTHWEST      = 4,
    LALIVERO_TIMBER_ROOMS_B_NORTH          = 5,
    LALIVERO_TIMBER_ROOMS_B_NORTHEAST      = 6,
    LALIVERO_TIMBER_ROOMS_C_SOUTHWEST      = 7,
    LALIVERO_TIMBER_ROOMS_C_SOUTH          = 8,
    LALIVERO_TIMBER_ROOMS_B_SOUTH          = 9,
    LALIVERO_TIMBER_ROOMS_B_SOUTHEAST      = 10,
    LALIVERO_TIMBER_ROOMS_B_EAST_SOUTHEAST = 11,
    LALIVERO_WORLD_MAP_EAST                = 20,
    LALIVERO_WORLD_MAP_WEST                = 21,
};

// SceneIdTimberRoomsB's doors and entrances: a door's one number names both
// ways.
enum
{
    TIMBER_ROOMS_B_LALIVERO_WEST                            = 1,
    TIMBER_ROOMS_B_LALIVERO_SOUTHEAST                       = 2,
    TIMBER_ROOMS_B_ITEM_SHOP_UPSTAIRS_ITEM_SHOP             = 3,
    TIMBER_ROOMS_B_LALIVERO_NORTH                           = 4,
    TIMBER_ROOMS_B_ITEM_SHOP_ITEM_SHOP_UPSTAIRS             = 5,
    TIMBER_ROOMS_B_LALIVERO_NORTHWEST                       = 6,
    TIMBER_ROOMS_B_NORTHWEST_HOUSE_NORTHWEST_HOUSE_UPSTAIRS = 7,
    TIMBER_ROOMS_B_NORTHWEST_HOUSE_UPSTAIRS_NORTHWEST_HOUSE = 8,
    TIMBER_ROOMS_B_LALIVERO_SOUTH                           = 9,
    TIMBER_ROOMS_B_LALIVERO_EAST_SOUTHEAST                  = 10,
    TIMBER_ROOMS_B_LALIVERO_NORTHEAST                       = 11,
    TIMBER_ROOMS_B_SANCTUM =
        12, // stepping in makes the sanctum where a defeated party wakes
};

// SceneIdTimberRoomsC's doors and entrances: a door's one number names both
// ways.
enum
{
    TIMBER_ROOMS_C_LALIVERO_SOUTHWEST           = 21,
    TIMBER_ROOMS_C_LALIVERO_SOUTH               = 22,
    TIMBER_ROOMS_C_LALIVERO_NORTHEAST           = 23,
    TIMBER_ROOMS_C_INN_INN_UPSTAIRS             = 24,
    TIMBER_ROOMS_C_INN_UPSTAIRS_INN             = 25,
    TIMBER_ROOMS_C_INN_UPSTAIRS_GUEST_ROOM_WEST = 26,
    TIMBER_ROOMS_C_INN_UPSTAIRS_GUEST_ROOM_EAST = 27,
    TIMBER_ROOMS_C_GUEST_ROOM_WEST_INN_UPSTAIRS = 28,
    TIMBER_ROOMS_C_GUEST_ROOM_EAST_INN_UPSTAIRS = 29,
    TIMBER_ROOMS_C_LALIVERO_NORTHWEST           = 30,
    TIMBER_ROOMS_C_LEMURIAN_SHIP                = 31,
    TIMBER_ROOMS_C_FROM_VENUS_LIGHTHOUSE_AERIE =
        99, // back from Venus Lighthouse, the party is led straight to Faran
};

// SceneIdVenusLighthouseEntry's doors and entrances: a door's one number names
// both ways.
enum
{
    VENUS_LIGHTHOUSE_ENTRY_FROM_WORLD_MAP_WEST           = 1,
    VENUS_LIGHTHOUSE_ENTRY_VENUS_LIGHTHOUSE_GROUND_FLOOR = 2,
    VENUS_LIGHTHOUSE_ENTRY_FROM_WORLD_MAP_EAST           = 3,
};

// SceneIdVenusLighthouseEntry's exits that no entrance shares a number with.
enum
{
    VENUS_LIGHTHOUSE_ENTRY_TO_WORLD_MAP_EAST = 1,
    VENUS_LIGHTHOUSE_ENTRY_TO_WORLD_MAP_WEST = 3,
};

// SceneIdVenusLighthouseGroundFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    VENUS_LIGHTHOUSE_GROUND_FLOOR_VENUS_LIGHTHOUSE_ENTRY       = 1,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_FRONT_ROOM_RELIEFS           = 2,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_RELIEFS_FRONT_ROOM           = 3,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_RELIEFS_CARRY_STONE_EAST     = 4,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_RELIEFS_CARRY_STONE_WEST     = 5,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_RELIEFS_PILLARS              = 6,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_PILLARS_RELIEFS              = 7,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_PILLARS_CARRY_STONE          = 8,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_PILLARS_FLOOR_SWITCH         = 9,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_PILLARS_STATUE_ROW_NORTH     = 10,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_PILLARS_STATUE_ROW_WEST      = 11,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_STATUE_ROW_PILLARS_NORTH     = 12,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_STATUE_ROW_PILLARS_WEST      = 13,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_STATUE_ROW_SMALL_ROOM        = 14,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_GREAT_STATUE_FLOOR_SWITCH    = 20,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_GREAT_STATUE_SMALL_ROOM      = 21,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_FLOOR_SWITCH_PILLARS         = 22,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_VENUS_LIGHTHOUSE_FIRST_FLOOR = 23,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_SMALL_ROOM_STATUE_ROW        = 24,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_SMALL_ROOM_GREAT_STATUE      = 25,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_FLOOR_SWITCH_GREAT_STATUE    = 26,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_CARRY_STONE_RELIEFS_WEST     = 30,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_CARRY_STONE_RELIEFS_EAST     = 31,
    VENUS_LIGHTHOUSE_GROUND_FLOOR_CARRY_STONE_PILLARS          = 32,
};

// SceneIdVenusLighthouseFirstFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    VENUS_LIGHTHOUSE_FIRST_FLOOR_DRIFTING_FLOOR_LOWER_ROOM                = 1,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_DRIFTING_FLOOR_GAP                       = 2,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_FROM_VENUS_LIGHTHOUSE_SECOND_FLOOR_SOUTH = 3,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_DRIFTING_FLOOR_THUNDER_CROWN             = 4,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_THUNDER_CROWN_DRIFTING_FLOOR             = 5,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_THUNDER_CROWN_LADDERS                    = 6,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_PILLARS_LADDERS                          = 7,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_FROM_VENUS_LIGHTHOUSE_SECOND_FLOOR_WEST  = 8,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_GAP_DRIFTING_FLOOR                       = 9,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_GAP_LADDERS                              = 10,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_LADDERS_GAP                              = 11,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_FROM_VENUS_LIGHTHOUSE_SECOND_FLOOR_NORTH = 12,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_LADDERS_THUNDER_CROWN                    = 13,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_LADDERS_PILLARS                          = 14,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_LADDERS_PSYNERGY_STONE                   = 15,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_VENUS_LIGHTHOUSE_GROUND_FLOOR            = 16,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_PSYNERGY_STONE_LADDERS                   = 17,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_TUNNEL_RUINS_LADY_STATUES                = 18,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_LOWER_ROOM_DRIFTING_FLOOR                = 19,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_LOWER_ROOM_FROM_DRIFTING_FLOOR_HOLE      = 20,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_FROM_VENUS_LIGHTHOUSE_SECOND_FLOOR_EAST  = 21,
};

// SceneIdVenusLighthouseFirstFloor's exits that no entrance shares a number
// with.
enum
{
    VENUS_LIGHTHOUSE_FIRST_FLOOR_TO_VENUS_LIGHTHOUSE_SECOND_FLOOR_NORTH = 3,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_TO_VENUS_LIGHTHOUSE_SECOND_FLOOR_EAST  = 8,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_TO_VENUS_LIGHTHOUSE_SECOND_FLOOR_WEST  = 12,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_DRIFTING_FLOOR_TO_LOWER_ROOM_HOLE      = 20,
    VENUS_LIGHTHOUSE_FIRST_FLOOR_TO_VENUS_LIGHTHOUSE_SECOND_FLOOR_SOUTH = 21,
};

// SceneIdVenusLighthouseSecondFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    VENUS_LIGHTHOUSE_SECOND_FLOOR_FROM_VENUS_LIGHTHOUSE_FIRST_FLOOR_NORTH = 1,
    VENUS_LIGHTHOUSE_SECOND_FLOOR_SPARKLING_PASSAGE_PILLAR_PIT            = 2,
    VENUS_LIGHTHOUSE_SECOND_FLOOR_PILLAR_PIT_SPARKLING_PASSAGE            = 3,
    VENUS_LIGHTHOUSE_SECOND_FLOOR_FROM_VENUS_LIGHTHOUSE_FIRST_FLOOR_EAST  = 4,
    VENUS_LIGHTHOUSE_SECOND_FLOOR_PILLAR_PIT_GATE                         = 5,
    VENUS_LIGHTHOUSE_SECOND_FLOOR_VENUS_LIGHTHOUSE_THIRD_FLOOR            = 6,
    VENUS_LIGHTHOUSE_SECOND_FLOOR_FROM_VENUS_LIGHTHOUSE_FIRST_FLOOR_WEST  = 7,
    VENUS_LIGHTHOUSE_SECOND_FLOOR_WALL_SWITCH_GATE                        = 8,
    VENUS_LIGHTHOUSE_SECOND_FLOOR_GATE_WALL_SWITCH                        = 9,
    VENUS_LIGHTHOUSE_SECOND_FLOOR_GATE_PILLAR_PIT                         = 10,
    VENUS_LIGHTHOUSE_SECOND_FLOOR_FROM_VENUS_LIGHTHOUSE_FIRST_FLOOR_SOUTH = 11,
};

// SceneIdVenusLighthouseSecondFloor's exits that no entrance shares a number
// with.
enum
{
    VENUS_LIGHTHOUSE_SECOND_FLOOR_TO_VENUS_LIGHTHOUSE_FIRST_FLOOR_SOUTH = 1,
    VENUS_LIGHTHOUSE_SECOND_FLOOR_TO_VENUS_LIGHTHOUSE_FIRST_FLOOR_WEST  = 4,
    VENUS_LIGHTHOUSE_SECOND_FLOOR_TO_VENUS_LIGHTHOUSE_FIRST_FLOOR_NORTH = 7,
    VENUS_LIGHTHOUSE_SECOND_FLOOR_TO_VENUS_LIGHTHOUSE_FIRST_FLOOR_EAST  = 11,
};

// SceneIdVenusLighthouseThirdFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    VENUS_LIGHTHOUSE_THIRD_FLOOR_VENUS_LIGHTHOUSE_FOURTH_FLOOR_WEST_NORTHWEST =
        1,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_NORTHWEST_ROOM_SPARKLING_PASSAGES = 2,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_DRAGON_SCALES_SPARKLING_PASSAGES  = 3,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_SPARKLING_PASSAGES_NORTHWEST_ROOM = 4,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_SPARKLING_PASSAGES_DRAGON_SCALES  = 5,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_SPARKLING_PASSAGES_DRIFTING_FLOOR = 6,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_VENUS_LIGHTHOUSE_FOURTH_FLOOR_NORTH_NORTHEAST =
        7,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_SOUTHWEST_ROOM_DRIFTING_FLOOR     = 8,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_DRIFTING_FLOOR_SPARKLING_PASSAGES = 9,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_VENUS_LIGHTHOUSE_FOURTH_FLOOR_NORTH_NORTHWEST =
        10,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_DRIFTING_FLOOR_SOUTHWEST_ROOM           = 11,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_VENUS_LIGHTHOUSE_FOURTH_FLOOR_NORTHEAST = 12,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_VENUS_LIGHTHOUSE_FOURTH_FLOOR_SOUTHWEST = 13,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_DRIFTING_FLOOR_PILLAR_SOCKETS           = 14,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_PILLAR_SOCKETS_DRIFTING_FLOOR           = 15,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_PILLAR_SOCKETS_WEST_ROOM                = 16,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_VENUS_LIGHTHOUSE_SECOND_FLOOR           = 17,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_WEST_ROOM_PILLAR_SOCKETS                = 18,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_VENUS_LIGHTHOUSE_FOURTH_FLOOR_NORTHWEST = 19,
    VENUS_LIGHTHOUSE_THIRD_FLOOR_VENUS_LIGHTHOUSE_FOURTH_FLOOR_EAST_NORTHEAST =
        20,
};

// SceneIdVenusLighthouseFourthFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_VENUS_LIGHTHOUSE_THIRD_FLOOR_WEST_NORTHWEST =
        1,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_PILLARS_WALL_SWITCHES = 2,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_WALL_SWITCHES_PILLARS = 3,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_VENUS_LIGHTHOUSE_THIRD_FLOOR_NORTH_NORTHWEST =
        4,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_VENUS_LIGHTHOUSE_THIRD_FLOOR_NORTH_NORTHEAST =
        5,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_WALL_SWITCHES_PSYNERGY_STONE           = 6,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_VENUS_LIGHTHOUSE_THIRD_FLOOR_NORTHEAST = 7,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_WALL_SWITCHES_PILLAR_SOCKETS_EAST      = 8,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_VENUS_LIGHTHOUSE_THIRD_FLOOR_SOUTHWEST = 9,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_WALL_SWITCHES_GAIA_BLADE_WEST          = 10,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_WALL_SWITCHES_GAIA_BLADE_EAST          = 11,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_WALL_SWITCHES_PILLAR_SOCKETS_SOUTH     = 12,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_GAIA_BLADE_WALL_SWITCHES_WEST          = 13,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_GAIA_BLADE_WALL_SWITCHES_EAST          = 14,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_PILLAR_SOCKETS_WALL_SWITCHES_SOUTH     = 15,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_PILLAR_SOCKETS_WALL_SWITCHES_EAST      = 16,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_PSYNERGY_STONE_WALL_SWITCHES           = 17,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_VENUS_LIGHTHOUSE_THIRD_FLOOR_NORTHWEST = 18,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_VENUS_LIGHTHOUSE_THIRD_FLOOR_EAST_NORTHEAST =
        19,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_WALL_SWITCHES_FROM_PSYNERGY_STONE_RISING = 20,
};

// SceneIdVenusLighthouseFourthFloor's exits that no entrance shares a number
// with.
enum
{
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_PSYNERGY_STONE_TO_WALL_SWITCHES_RISING = 20,
    VENUS_LIGHTHOUSE_FOURTH_FLOOR_TO_VENUS_LIGHTHOUSE_AERIE              = 21,
};

// SceneIdVenusLighthouseAerie's entrances and exits.
enum
{
    VENUS_LIGHTHOUSE_AERIE_FROM_VENUS_LIGHTHOUSE_FOURTH_FLOOR = 1,
    VENUS_LIGHTHOUSE_AERIE_AFTER_FIRST_BATTLE = 2, // After Saturos and Menardi.
    VENUS_LIGHTHOUSE_AERIE_AFTER_SECOND_BATTLE = 3, // After their fused form.
    VENUS_LIGHTHOUSE_AERIE_FROM_WORLD_MAP      = 4,
    VENUS_LIGHTHOUSE_AERIE_AFTER_DEFEAT     = 9, // After either battle is lost.
    // The world map sends the party back here after its lighthouse cut.
    VENUS_LIGHTHOUSE_AERIE_AFTER_BEACON_LIT = 93,
    VENUS_LIGHTHOUSE_AERIE_TO_WORLD_MAP     = 1,
    VENUS_LIGHTHOUSE_AERIE_TO_TIMBER_ROOMS_C = 2,
    VENUS_LIGHTHOUSE_AERIE_TO_TIMBER_ROOMS_B = 9,
};

// SceneIdLemurianShip's doors and entrances: a door's one number names both
// ways.
enum
{
    LEMURIAN_SHIP_TIMBER_ROOMS_C = 1,
    LEMURIAN_SHIP_WITH_BLACK_ORB =
        99, // In no table row and led to by no exit: only the debug scene
            // selector, which exits to any entrance from 0 to 99, reaches it.
            // Arriving by it hands the leader the Black Orb.
};

// SceneIdTolbiSpring's doors and entrances: a door's one number names both
// ways.
enum
{
    TOLBI_SPRING_TOLBI = 1,
};

// SceneIdBattleArena's entrances and exits.
enum
{
    BATTLE_ARENA_FROM_FILE_SCREEN   = 1,
    BATTLE_ARENA_AFTER_MONSTER_WIN  = 8,
    BATTLE_ARENA_AFTER_MONSTER_LOSS = 9,
    BATTLE_ARENA_AFTER_LINK_WIN     = 10, // or after a linked battle broken off
    BATTLE_ARENA_AFTER_LINK_LOSS    = 11,
};

#endif
