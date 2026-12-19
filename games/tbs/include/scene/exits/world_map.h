#ifndef ALCHEMY_SCENE_EXITS_WORLD_MAP_H
#define ALCHEMY_SCENE_EXITS_WORLD_MAP_H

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

#endif
