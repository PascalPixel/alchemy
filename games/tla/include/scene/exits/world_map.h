#ifndef ALCHEMY_SCENE_EXITS_WORLD_MAP_H
#define ALCHEMY_SCENE_EXITS_WORLD_MAP_H

// SceneIdWorldMap's doors and entrances: a door's one number names both ways.
enum
{
    WORLD_MAP_IDEJIMA_SOUTHWEST              = 1,
    WORLD_MAP_DAILA_SOUTH                    = 2,
    WORLD_MAP_DAILA_NORTH                    = 3,
    WORLD_MAP_KANDOREAN_TEMPLE_GATE          = 4,
    WORLD_MAP_SHRINE_OF_THE_SEA_GOD_ENTRANCE = 5,
    WORLD_MAP_DEHKAN_PLATEAU_ENTRANCE        = 6,
    WORLD_MAP_DEHKAN_PLATEAU_TIGHTROPES      = 7,
    WORLD_MAP_LEMURIAN_SHIP_MAIN_DECK_NORTH  = 8,
    WORLD_MAP_MADRA                          = 9,
    WORLD_MAP_MADRA_DRAWBRIDGE_SOUTH         = 10,
    WORLD_MAP_MADRA_DRAWBRIDGE_NORTH         = 11,
    WORLD_MAP_OSENIA_CLIFFS_WEST             = 12,
    WORLD_MAP_OSENIA_CLIFFS_EAST             = 13,
    WORLD_MAP_MIKASALLA                      = 14,
    WORLD_MAP_GAROH_ENTRANCE                 = 15,
    WORLD_MAP_AIRS_ROCK_ENTRANCE             = 16,
    WORLD_MAP_YAMPI_DESERT_ENTRANCE          = 17,
    WORLD_MAP_YAMPI_DESERT_SAND_SLIDES       = 18,
    WORLD_MAP_YAMPI_DESERT_SOUTH_EXIT        = 19,
    WORLD_MAP_ALHAFRA                        = 20,
    WORLD_MAP_GONDOWAN_CLIFFS_A              = 21,
    WORLD_MAP_GONDOWAN_CLIFFS_B              = 22,
    WORLD_MAP_NARIBWE_SOUTH                  = 23,
    WORLD_MAP_FROM_NARIBWE_NORTH             = 24,
    WORLD_MAP_KIBOMBO_MOUNTAINS_SOUTH        = 25,
    WORLD_MAP_KIBOMBO_MOUNTAINS_NORTH        = 26,
    WORLD_MAP_KIBOMBO                        = 27,
    WORLD_MAP_WEST_INDRA_ISLET               = 28,
    WORLD_MAP_EAST_TUNDARIA_ISLET            = 29,
    WORLD_MAP_NORTH_OSENIA_ISLET_A           = 30,
    WORLD_MAP_SOUTHEAST_ANGARA_ISLET         = 31,
    WORLD_MAP_SEA_OF_TIME_ISLET              = 32,
    WORLD_MAP_FROM_YALLAM_NORTH              = 33,
    WORLD_MAP_FROM_YALLAM_SOUTH              = 34,
    WORLD_MAP_TAOPO_SWAMP_ENTRANCE           = 35,
    WORLD_MAP_APOJII_ISLANDS                 = 36,
    WORLD_MAP_AQUA_ROCK_ENTRANCE_SOUTH       = 37,
    WORLD_MAP_IZUMO                          = 38,
    WORLD_MAP_GAIA_ROCK_ENTRANCE             = 39,
    WORLD_MAP_CHAMPA                         = 40,
    WORLD_MAP_ANKOHL_RUINS_ENTRANCE          = 41,
    WORLD_MAP_SEA_OF_TIME_SWIRLS             = 42,
    WORLD_MAP_SEA_OF_TIME_POSEIDON_NORTHEAST = 43,
    WORLD_MAP_SEA_OF_TIME_POSEIDON_NORTH     = 44,
    WORLD_MAP_LEMURIA_ENTRANCE               = 45,
    WORLD_MAP_TUNDARIA_TOWER_ENTRANCE        = 46,
    WORLD_MAP_SOUTHWEST_ATTEKA_ISLET         = 47,
    WORLD_MAP_GONDOWAN_SETTLEMENT            = 48,
    WORLD_MAP_HESPERIA_SETTLEMENT            = 49,
    WORLD_MAP_KALT_ISLAND                    = 50,
    WORLD_MAP_MAGMA_ROCK_ENTRANCE            = 51,
    WORLD_MAP_ATTEKA_INLET_EAST              = 52,
    WORLD_MAP_ATTEKA_INLET_GEODE_NORTH       = 53,
    WORLD_MAP_CONTIGO                        = 54,
    WORLD_MAP_JUPITER_LIGHTHOUSE_ENTRANCE    = 55,
    WORLD_MAP_SHAMAN_VILLAGE_CAVE_WEST       = 56,
    WORLD_MAP_SHAMAN_VILLAGE_CAVE_EAST       = 57,
    WORLD_MAP_SHAMAN_VILLAGE                 = 58,
    WORLD_MAP_LOHO                           = 59,
    WORLD_MAP_NORTHERN_REACHES_SOUTH         = 60,
    WORLD_MAP_NORTHERN_REACHES_NORTH         = 61,
    WORLD_MAP_PROX_SOUTH_GATE                = 62,
    WORLD_MAP_PROX_NORTH                     = 63,
    WORLD_MAP_VENUS_COLLAPSE =
        64, // From Idejima at the prologue's end: Venus Lighthouse is lit and
            // falls, and the earthquake breaks Idejima away with Jenna, Kraden
            // and Alex on it.
    WORLD_MAP_DRIFT_NORTH =
        65, // Once land comes in sight from Idejima
            // (IDEJIMA_TO_WORLD_MAP_NORTHEAST): Idejima drifts north of the
            // continent, and a tidal wave rises behind it and carries it away.
    WORLD_MAP_ALHAFRA_MANOR_VIEW =
        67, // The view of Air's Rock from Alhafra's manor, where the man gazing
            // at it sends the party.
    WORLD_MAP_FIRST_VOYAGE = 68, // From the Lemurian Ship's main deck: the
                                 // party takes the tiller and learns to sail.
    WORLD_MAP_SAIL_TO_DECK =
        69, // Once the Black Crystal is set in the Lemurian Ship's engine
            // (scLemurianShipSetBlackCrystal): the ship sails to its berth and
            // the party goes down to the deck.
    WORLD_MAP_AFTER_TILLER_TALK =
        71, // After the talk at the tiller
            // (LEMURIAN_SHIP_TILLER_TO_WORLD_MAP_AFTER_TALK),
            // where the ship lies at its berth.
    WORLD_MAP_JUPITER_BEACON =
        72, // From Jupiter Lighthouse's beacon once it is lit: the World Map
            // shows the lighthouse shining, Piers marvels at it, and the party
            // goes back up to the beacon.
    WORLD_MAP_IDEJIMA_DRIFTING =
        77, // After the collapse (WORLD_MAP_VENUS_COLLAPSE): the camera follows
            // Idejima as it drifts away north.
    // From the Apojii Islands: the party, hidden in a trail of sparkles, is
    // carried across the sea to Aqua Rock.
    WORLD_MAP_CARRIED_TO_AQUA_ROCK       = 78,
    WORLD_MAP_FROM_NORTH_OSENIA_ISLET_B  = 80,
    WORLD_MAP_FROM_NORTH_OSENIA_ISLET_C  = 81,
    WORLD_MAP_OSENIA_CAVERN              = 82,
    WORLD_MAP_INDRA_CAVERN               = 83,
    WORLD_MAP_MARS_LIGHTHOUSE_OUTSIDE    = 84,
    WORLD_MAP_GONDOWAN_CLIFFS_PASS_NORTH = 85,
    WORLD_MAP_GONDOWAN_CLIFFS_PASS_SOUTH = 86,
    WORLD_MAP_TREASURE_ISLE_ENTRANCE     = 87,
    WORLD_MAP_ATTEKA_CAVERN              = 88,
    WORLD_MAP_ANGARA_CAVERN              = 89,
};

// SceneIdWorldMap's exits that no entrance shares a number with.
enum
{
    WORLD_MAP_TO_YALLAM_SOUTH = 33,
    WORLD_MAP_TO_YALLAM_NORTH = 34,
    WORLD_MAP_TO_IDEJIMA_NORTHEAST =
        65, // As the tidal wave carries Idejima away
            // (scWorldMapDriftNorthOfContinent): to
            // IDEJIMA_FROM_WORLD_MAP_SOUTH, where Felix wakes on the island run
            // aground.
    WORLD_MAP_TO_LEMURIAN_SHIP_TILLER_TALK =
        66, // Once the ship reaches its berth (scWorldMapSailToShipDeck): to
            // LEMURIAN_SHIP_TILLER_TALK.
    // At the end of Idejima's drift (scWorldMapShowIdejimaDrifting): to
    // IDEJIMA_AFTER_DRIFT.
    WORLD_MAP_TO_IDEJIMA_AFTER_DRIFT      = 77,
    WORLD_MAP_TO_AQUA_ROCK_ENTRANCE_NORTH = 78,
};

#endif
