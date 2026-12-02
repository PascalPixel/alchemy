#ifndef ALCHEMY_SCENE_EXITS_H
#define ALCHEMY_SCENE_EXITS_H

// The ways between scenes. A door has one number in its scene, which is both
// its row in the exit table for leaving through it (SCENE_EXIT) and the
// entrance the party arrives at when it comes back through it, so it has one
// name: the scene's, then where the door leads (MADRA_WORLD_MAP). Where Camelot
// gave a door's two sides different numbers, or a way goes only one way, the
// entrance is named by where the party arrives from (_FROM_) and the exit by
// where it leads (_TO_).

//
// Where two scenes share several doors, each is named by the compass point it
// lies at on the map of the place the other opens off; doors that no compass
// point tells apart yet take letters (GONDOWAN_CLIFFS_WORLD_MAP_A and _B). An
// entrance that another scene's script sends the party to is named for that
// scene or for the moment it is reached (CLEAR_FROM_EPILOGUE,
// YAMPI_DESERT_SCORPION_PIT_AFTER_KING_SCORPION_BATTLE).

// The entrance a scene's table lists first: gmTakeExit sends the party there
// when an exit has no row of its own, and the debug scene selector starts
// there.
typedef enum DEFAULT_ENTRANCE
{
    ENTRANCE_DEFAULT = 0
} DEFAULT_ENTRANCE;

// SceneIdTitle's entrances, named by what each plays.
enum
{
    TITLE_START =
        1, // The publisher's and Camelot's logos and the intro, then the
           // clear-data screen (power-on, and after saving the clear data).
    TITLE_PROLOGUE =
        2, // The intro without its prompt, then the prologue with Jenna.
    TITLE_FROM_IDEJIMA = 3, // At the end of the prologue: the intro once more,
                            // then the game with Felix.
    TITLE_STORY_CRAWL =
        8, // A new game, once the clear-data screen has its difficulty: the
           // story crawl ("Ages ago, or so the stories tell...") over
           // mnCreditsRun's slide show, then TITLE_PROLOGUE.
    TITLE_TO_BE_CONTINUED = 10, // Unused: nothing sends the party here. The
                                // Golden Sun logo with "To Be Continued" under
                                // it, held up to a minute, then TITLE_PROLOGUE.
};

// SceneIdClear's doors and entrances: a door's one number names both ways.
enum
{
    CLEAR_FROM_TITLE    = 1, // From the title's intro, to the file menu; the
                             // Battle Arena's way out comes back here too.
    CLEAR_FROM_EPILOGUE = 2, // From the end of the epilogue, which offers to
                             // save the cleared game.
};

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

// SceneIdStaffCredit's doors and entrances: a door's one number names both
// ways.
enum
{
    STAFF_CREDIT_FROM_PROX_SOUTH_GATE = 0,
    STAFF_CREDIT_FROM_MT_ALEPH_SUMMIT =
        72, // Unused: from Mt. Aleph's summit straight to the credits, which
            // open on the World Map by Jupiter Lighthouse (mt_aleph_summit.c's
            // ENTRANCE_SKIP_TO_CREDITS).
};

// SceneIdVenusLighthouseEntrance's doors and entrances: a door's one number
// names both ways.
enum
{
    VENUS_LIGHTHOUSE_ENTRANCE_FROM_SUHALLA_GATE_ROAD_EAST = 2,
    VENUS_LIGHTHOUSE_ENTRANCE_FROM_VENUS_LIGHTHOUSE       = 9,
    VENUS_LIGHTHOUSE_ENTRANCE_AFTER_DEFEAT =
        98, // Where a battle lost in the prologue sends the party, from Suhalla
            // Gate's three rooms and from the Ruffian's battle here: Jenna
            // wakes by the door.
};

// SceneIdVenusLighthouseEntrance's exits that no entrance shares a number with.
enum
{
    VENUS_LIGHTHOUSE_ENTRANCE_TO_SUHALLA_GATE_ROAD_EAST = 1,
    VENUS_LIGHTHOUSE_ENTRANCE_TO_VENUS_LIGHTHOUSE_A     = 2,
};

// SceneIdVenusLighthouse's doors and entrances: a door's one number names both
// ways.
enum
{
    VENUS_LIGHTHOUSE_VENUS_LIGHTHOUSE_ENTRANCE = 1,
    VENUS_LIGHTHOUSE_FROM_TITLE =
        99, // Where the title's prologue sends Jenna: the game opens here.
};

// SceneIdSuhallaGateRoad's doors and entrances: a door's one number names both
// ways.
enum
{
    SUHALLA_GATE_ROAD_SUHALLA_GATE_CLIFFS_A          = 2,
    SUHALLA_GATE_ROAD_SUHALLA_GATE_CLIFFS_B          = 4,
    SUHALLA_GATE_ROAD_VENUS_LIGHTHOUSE_ENTRANCE_EAST = 5,
};

// SceneIdSuhallaGateCliffs's doors and entrances: a door's one number names
// both ways.
enum
{
    SUHALLA_GATE_CLIFFS_SUHALLA_GATE_ROAD_A = 1,
    SUHALLA_GATE_CLIFFS_SUHALLA_GATE_ROAD_B = 4,
    SUHALLA_GATE_CLIFFS_GATEWAY_CAVE        = 5,
};

// SceneIdGatewayCave's doors and entrances: a door's one number names both
// ways.
enum
{
    GATEWAY_CAVE_SUHALLA_GATE_CLIFFS = 1,
};

// SceneIdGatewayCave's exits that no entrance shares a number with.
enum
{
    GATEWAY_CAVE_TO_IDEJIMA = 4,
};

// SceneIdIdejima's doors and entrances: a door's one number names both ways.
enum
{
    IDEJIMA_FROM_WORLD_MAP_SOUTH =
        2,  // Where Felix wakes on the grass once the tidal wave has run the
            // island aground near Daila; no door of the World Map leads here,
            // only WORLD_MAP_TO_IDEJIMA_NORTHEAST at the wave's end.
    IDEJIMA_WORLD_MAP_SOUTHWEST =
        4,  // Back onto the island from the World Map, at its west edge.
    IDEJIMA_FROM_GATEWAY_CAVE =
        11, // From the Gateway Cave, in the prologue (GATEWAY_CAVE_TO_IDEJIMA).
    IDEJIMA_AFTER_DRIFT = 12, // Where the World Map leaves Idejima after its
                              // drift (scWorldMapShowIdejimaDrifting).
    IDEJIMA_RIDE_THE_TIDAL_WAVE = 13, // Where the title sends Felix after the
                                      // prologue: Idejima rides the tidal wave.
};

// SceneIdIdejima's exits that no entrance shares a number with.
enum
{
    IDEJIMA_TO_WORLD_MAP_VENUS_COLLAPSE =
        11, // Once Jenna, Kraden and Alex wonder why the beacon is not yet lit:
            // to WORLD_MAP_VENUS_COLLAPSE.
    IDEJIMA_TO_TITLE =
        12, // Once Alex has found Felix and Sheba washed up
            // (scIdejimaFindFelixAndSheba): to TITLE_FROM_IDEJIMA.
    IDEJIMA_TO_WORLD_MAP_NORTHEAST =
        13, // Once Kraden sees the land is "a new continent!"
            // (scIdejimaRideTheTidalWave): to WORLD_MAP_DRIFT_NORTH.
};

// SceneIdDailaFlooded's doors and entrances: a door's one number names both
// ways.
enum
{
    DAILA_FLOODED_DAILA_ROOMS_HOUSES_WEST      = 1,
    DAILA_FLOODED_DAILA_ROOMS_HOUSES_NORTHWEST = 2,
    DAILA_FLOODED_DAILA_ROOMS_HOUSES_NORTHEAST = 3,
    DAILA_FLOODED_DAILA_ROOMS_HOUSES_EAST      = 4,
    DAILA_FLOODED_DAILA_ROOMS_HOUSES_SOUTHWEST = 5,
    DAILA_FLOODED_DAILA_ROOMS_HOUSES_SOUTHEAST = 6,
    DAILA_FLOODED_DAILA_ROOMS_SANCTUM          = 7,
    DAILA_FLOODED_WORLD_MAP_SOUTH              = 8,
    DAILA_FLOODED_WORLD_MAP_NORTH              = 9,
};

// SceneIdDailaRoomsHouses's doors and entrances: a door's one number names both
// ways.
enum
{
    DAILA_ROOMS_HOUSES_DAILA_WEST         = 1,
    DAILA_ROOMS_HOUSES_DAILA_NORTHWEST    = 2,
    DAILA_ROOMS_HOUSES_DAILA_NORTHEAST    = 3,
    DAILA_ROOMS_HOUSES_DAILA_EAST         = 4,
    DAILA_ROOMS_HOUSES_DAILA_SOUTHWEST    = 5,
    DAILA_ROOMS_HOUSES_DAILA_SOUTHEAST    = 6,
    DAILA_ROOMS_HOUSES_NORTH_OSENIA_ISLET = 7,
};

// SceneIdDailaRoomsSanctum's doors and entrances: a door's one number names
// both ways.
enum
{
    DAILA_ROOMS_SANCTUM_DAILA = 1,
};

// SceneIdDaila's doors and entrances: a door's one number names both ways.
enum
{
    DAILA_FROM_DAILA_ROOMS_HOUSES_WEST      = 1,
    DAILA_FROM_DAILA_ROOMS_HOUSES_NORTHWEST = 2,
    DAILA_FROM_DAILA_ROOMS_HOUSES_NORTHEAST = 3,
    DAILA_FROM_DAILA_ROOMS_HOUSES_EAST      = 4,
    DAILA_FROM_DAILA_ROOMS_HOUSES_SOUTHWEST = 5,
    DAILA_FROM_DAILA_ROOMS_HOUSES_SOUTHEAST = 6,
    DAILA_FROM_DAILA_ROOMS_SANCTUM          = 7,
    DAILA_FROM_WORLD_MAP_SOUTH              = 8,
    DAILA_FROM_WORLD_MAP_NORTH              = 9,
};

// SceneIdKandoreanTempleLifts's doors and entrances: a door's one number names
// both ways.
enum
{
    KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_FOG_WEST             = 1,
    KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_FOG_EAST             = 2,
    KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_CURRENT              = 3,
    KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_VENTS_NORTH          = 4,
    KANDOREAN_TEMPLE_LIFTS_FROM_KANDOREAN_TEMPLE_VENTS_WEST_LIFT = 5,
    KANDOREAN_TEMPLE_LIFTS_FROM_KANDOREAN_TEMPLE_VENTS_EAST_LIFT = 6,
};

// SceneIdKandoreanTempleLifts's exits that no entrance shares a number with.
enum
{
    KANDOREAN_TEMPLE_LIFTS_TO_KANDOREAN_TEMPLE_VENTS_SHAFT     = 5,
    KANDOREAN_TEMPLE_LIFTS_TO_KANDOREAN_TEMPLE_VENTS_WEST_LIFT = 6,
    KANDOREAN_TEMPLE_LIFTS_TO_KANDOREAN_TEMPLE_VENTS_EAST_LIFT = 7,
};

// SceneIdKandoreanTempleMimic's doors and entrances: a door's one number names
// both ways.
enum
{
    KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_POI          = 1,
    KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_FOG_SOUTH    = 2,
    KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_CHESTBEATERS = 3,
    KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_FOG_NORTH    = 4,
};

// SceneIdKandoreanTempleChestbeaters's doors and entrances: a door's one number
// names both ways.
enum
{
    KANDOREAN_TEMPLE_CHESTBEATERS_KANDOREAN_TEMPLE_MIMIC = 1,
    KANDOREAN_TEMPLE_CHESTBEATERS_KANDOREAN_TEMPLE_POI   = 2,
};

// SceneIdKandoreanTempleVents's doors and entrances: a door's one number names
// both ways.
enum
{
    KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_CURRENT          = 1,
    KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_LIFTS_NORTH      = 2,
    KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_LIFTS_WEST_LIFT  = 3,
    KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_LIFTS_EAST_LIFT  = 4,
    KANDOREAN_TEMPLE_VENTS_FROM_KANDOREAN_TEMPLE_LIFTS_SHAFT = 5,
};

// SceneIdKandoreanTempleStream's doors and entrances: a door's one number names
// both ways.
enum
{
    KANDOREAN_TEMPLE_STREAM_KANDOREAN_TEMPLE_GATE_WEST = 1,
    KANDOREAN_TEMPLE_STREAM_KANDOREAN_TEMPLE_GATE_EAST = 2,
};

// SceneIdKandoreanTempleCurrent's doors and entrances: a door's one number
// names both ways.
enum
{
    KANDOREAN_TEMPLE_CURRENT_KANDOREAN_TEMPLE_LIFTS = 1,
    KANDOREAN_TEMPLE_CURRENT_KANDOREAN_TEMPLE_VENTS = 2,
};

// SceneIdKandoreanTempleFog's doors and entrances: a door's one number names
// both ways.
enum
{
    KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_LIFTS_WEST  = 1,
    KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_MIMIC_NORTH = 2,
    KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_LIFTS_EAST  = 3,
    KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_MIMIC_SOUTH = 4,
};

// SceneIdKandoreanTempleGate's doors and entrances: a door's one number names
// both ways.
enum
{
    KANDOREAN_TEMPLE_GATE_WORLD_MAP                    = 1,
    KANDOREAN_TEMPLE_GATE_KANDOREAN_TEMPLE_POI         = 2,
    KANDOREAN_TEMPLE_GATE_KANDOREAN_TEMPLE_STREAM_WEST = 3,
    KANDOREAN_TEMPLE_GATE_KANDOREAN_TEMPLE_STREAM_EAST = 4,
};

// SceneIdKandoreanTemplePoi's doors and entrances: a door's one number names
// both ways.
enum
{
    KANDOREAN_TEMPLE_POI_KANDOREAN_TEMPLE_GATE         = 1,
    KANDOREAN_TEMPLE_POI_KANDOREAN_TEMPLE_CHESTBEATERS = 8,
    KANDOREAN_TEMPLE_POI_KANDOREAN_TEMPLE_MIMIC        = 9,
};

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

// SceneIdDehkanPlateauEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    DEHKAN_PLATEAU_ENTRANCE_WORLD_MAP                      = 1,
    DEHKAN_PLATEAU_ENTRANCE_DEHKAN_PLATEAU_CAVES_WEST_A    = 2,
    DEHKAN_PLATEAU_ENTRANCE_DEHKAN_PLATEAU_CAVES_WEST_B    = 3,
    DEHKAN_PLATEAU_ENTRANCE_DEHKAN_PLATEAU_CAVES_SOUTHEAST = 4,
    DEHKAN_PLATEAU_ENTRANCE_DEHKAN_PLATEAU_PILLARS         = 5,
};

// SceneIdDehkanPlateauEntrance's exits that no entrance shares a number with.
enum
{
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_WEST_C = 11,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_WEST_D = 12,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_WEST_E = 13,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_WEST_F = 14,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_WEST_G = 15,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_A = 16,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_B = 17,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_C = 18,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_D = 19,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_E = 20,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_F = 21,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_G = 22,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_H = 23,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_I = 24,
};

// SceneIdDehkanPlateauPillars's doors and entrances: a door's one number names
// both ways.
enum
{
    DEHKAN_PLATEAU_PILLARS_DEHKAN_PLATEAU_ENTRANCE          = 1,
    DEHKAN_PLATEAU_PILLARS_DEHKAN_PLATEAU_CAVES_EAST        = 2,
    DEHKAN_PLATEAU_PILLARS_DEHKAN_PLATEAU_CAVES_SOUTHEAST_A = 3,
    DEHKAN_PLATEAU_PILLARS_DEHKAN_PLATEAU_TIGHTROPES        = 4,
};

// SceneIdDehkanPlateauPillars's exits that no entrance shares a number with.
enum
{
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_SOUTHEAST_C = 14,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_NORTHWEST_A = 15,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_WEST_A      = 16,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_NORTHWEST_B = 17,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_WEST_B      = 18,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_WEST_C      = 19,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_NORTHWEST_C = 20,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_SOUTHEAST_B = 21,
};

// SceneIdDehkanPlateauTightropes's doors and entrances: a door's one number
// names both ways.
enum
{
    DEHKAN_PLATEAU_TIGHTROPES_DEHKAN_PLATEAU_PILLARS              = 1,
    DEHKAN_PLATEAU_TIGHTROPES_DEHKAN_PLATEAU_CAVES_NORTH          = 2,
    DEHKAN_PLATEAU_TIGHTROPES_DEHKAN_PLATEAU_POUND_CUBE_NORTHEAST = 3,
    DEHKAN_PLATEAU_TIGHTROPES_DEHKAN_PLATEAU_POUND_CUBE_SOUTHWEST = 4,
    DEHKAN_PLATEAU_TIGHTROPES_DEHKAN_PLATEAU_POUND_CUBE_SOUTH     = 5,
    DEHKAN_PLATEAU_TIGHTROPES_WORLD_MAP                           = 6,
};

// SceneIdDehkanPlateauTightropes's exits that no entrance shares a number with.
enum
{
    DEHKAN_PLATEAU_TIGHTROPES_TO_DEHKAN_PLATEAU_CAVES_SOUTHWEST      = 12,
    DEHKAN_PLATEAU_TIGHTROPES_TO_DEHKAN_PLATEAU_CAVES_SOUTH_A        = 13,
    DEHKAN_PLATEAU_TIGHTROPES_TO_DEHKAN_PLATEAU_CAVES_NORTHEAST      = 14,
    DEHKAN_PLATEAU_TIGHTROPES_TO_DEHKAN_PLATEAU_CAVES_SOUTH_B        = 15,
    DEHKAN_PLATEAU_TIGHTROPES_TO_DEHKAN_PLATEAU_POUND_CUBE_NORTHWEST = 16,
    DEHKAN_PLATEAU_TIGHTROPES_TO_DEHKAN_PLATEAU_POUND_CUBE_NORTH     = 17,
};

// SceneIdDehkanPlateauCaves's doors and entrances: a door's one number names
// both ways.
enum
{
    DEHKAN_PLATEAU_CAVES_DEHKAN_PLATEAU_ENTRANCE_WEST_A           = 1,
    DEHKAN_PLATEAU_CAVES_DEHKAN_PLATEAU_ENTRANCE_WEST_B           = 2,
    DEHKAN_PLATEAU_CAVES_DEHKAN_PLATEAU_TIGHTROPES_NORTH          = 3,
    DEHKAN_PLATEAU_CAVES_DEHKAN_PLATEAU_ENTRANCE_SOUTHEAST        = 4,
    DEHKAN_PLATEAU_CAVES_DEHKAN_PLATEAU_PILLARS_SOUTHEAST_A       = 5,
    DEHKAN_PLATEAU_CAVES_DEHKAN_PLATEAU_PILLARS_EAST              = 6,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_ENTRANCE_WEST_C      = 11,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_ENTRANCE_WEST_D      = 12,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_ENTRANCE_WEST_E      = 13,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_ENTRANCE_WEST_F      = 14,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_ENTRANCE_WEST_G      = 15,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_ENTRANCE_EAST_A      = 16,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_ENTRANCE_EAST_B      = 17,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_ENTRANCE_EAST_C      = 18,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_ENTRANCE_EAST_D      = 19,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_ENTRANCE_EAST_E      = 20,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_ENTRANCE_EAST_F      = 21,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_ENTRANCE_EAST_G      = 22,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_ENTRANCE_EAST_H      = 23,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_ENTRANCE_EAST_I      = 24,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_PILLARS_NORTHWEST_A  = 25,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_PILLARS_WEST_A       = 26,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_PILLARS_NORTHWEST_B  = 27,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_PILLARS_WEST_B       = 28,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_PILLARS_WEST_C       = 29,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_PILLARS_NORTHWEST_C  = 30,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_PILLARS_SOUTHEAST_B  = 31,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_TIGHTROPES_SOUTHWEST = 32,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_TIGHTROPES_SOUTH_A   = 33,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_TIGHTROPES_NORTHEAST = 34,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_TIGHTROPES_SOUTH_B   = 35,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_PILLARS_SOUTHEAST_C  = 60,
};

// SceneIdDehkanPlateauPoundCube's doors and entrances: a door's one number
// names both ways.
enum
{
    DEHKAN_PLATEAU_POUND_CUBE_DEHKAN_PLATEAU_TIGHTROPES_NORTHEAST      = 1,
    DEHKAN_PLATEAU_POUND_CUBE_DEHKAN_PLATEAU_CANNON_WEST_A             = 2,
    DEHKAN_PLATEAU_POUND_CUBE_DEHKAN_PLATEAU_CANNON_NORTHEAST_A        = 3,
    DEHKAN_PLATEAU_POUND_CUBE_DEHKAN_PLATEAU_TIGHTROPES_SOUTHWEST      = 4,
    DEHKAN_PLATEAU_POUND_CUBE_DEHKAN_PLATEAU_TIGHTROPES_SOUTH          = 5,
    DEHKAN_PLATEAU_POUND_CUBE_DEHKAN_PLATEAU_CANNON_SOUTHEAST_A        = 6,
    DEHKAN_PLATEAU_POUND_CUBE_FROM_DEHKAN_PLATEAU_TIGHTROPES_NORTHWEST = 36,
    DEHKAN_PLATEAU_POUND_CUBE_FROM_DEHKAN_PLATEAU_TIGHTROPES_NORTH     = 37,
};

// SceneIdDehkanPlateauPoundCube's exits that no entrance shares a number with.
enum
{
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_NORTHWEST_A = 18,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_WEST_B      = 19,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_SOUTHWEST_A = 20,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_NORTHWEST_B = 21,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_NORTH_A     = 22,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_NORTH_B     = 23,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_SOUTHWEST_B = 24,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_WEST_C      = 25,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_SOUTHWEST_C = 26,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_SOUTH_A     = 27,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_NORTH_C     = 28,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_NORTH_D     = 29,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_NORTHEAST_B = 30,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_SOUTH_B     = 31,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_EAST        = 32,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_SOUTHEAST_B = 33,
};

// SceneIdDehkanPlateauCannon's doors and entrances: a door's one number names
// both ways.
enum
{
    DEHKAN_PLATEAU_CANNON_DEHKAN_PLATEAU_POUND_CUBE_WEST_A           = 1,
    DEHKAN_PLATEAU_CANNON_DEHKAN_PLATEAU_POUND_CUBE_NORTHEAST_A      = 2,
    DEHKAN_PLATEAU_CANNON_DEHKAN_PLATEAU_POUND_CUBE_SOUTHEAST_A      = 3,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_NORTHWEST_A = 8,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_WEST_B      = 9,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_SOUTHWEST_A = 10,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_NORTHWEST_B = 11,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_NORTH_A     = 12,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_NORTH_B     = 13,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_SOUTHWEST_B = 14,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_WEST_C      = 15,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_SOUTHWEST_C = 16,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_SOUTH_A     = 17,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_NORTH_C     = 18,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_NORTH_D     = 19,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_NORTHEAST_B = 20,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_SOUTH_B     = 21,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_EAST        = 22,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_SOUTHEAST_B = 23,
};

// SceneIdLemurianShipCabins's doors and entrances: a door's one number names
// both ways.
enum
{
    LEMURIAN_SHIP_CABINS_LEMURIAN_SHIP_MAIN_DECK              = 1,
    LEMURIAN_SHIP_CABINS_LEMURIAN_SHIP_AQUA_HYDRA_NORTHWEST_A = 8,
    LEMURIAN_SHIP_CABINS_LEMURIAN_SHIP_AQUA_HYDRA_NORTH_A     = 9,
    LEMURIAN_SHIP_CABINS_LEMURIAN_SHIP_AQUA_HYDRA_WEST_A      = 14,
    LEMURIAN_SHIP_CABINS_LEMURIAN_SHIP_AQUA_HYDRA_NORTHEAST_A = 15,
    LEMURIAN_SHIP_CABINS_FROM_STAIR_ROOM                      = 19,
    LEMURIAN_SHIP_CABINS_FROM_LEMURIAN_SHIP_AQUA_HYDRA_EAST_B = 20,
};

// SceneIdLemurianShipCabins's exits that no entrance shares a number with.
enum
{
    LEMURIAN_SHIP_CABINS_TO_LEMURIAN_SHIP_AQUA_HYDRA_EAST_A = 19,
};

// SceneIdLemurianShipAquaHydra's doors and entrances: a door's one number names
// both ways.
enum
{
    LEMURIAN_SHIP_AQUA_HYDRA_LEMURIAN_SHIP_CABINS_NORTHWEST_A      = 1,
    LEMURIAN_SHIP_AQUA_HYDRA_LEMURIAN_SHIP_CABINS_NORTH_A          = 2,
    LEMURIAN_SHIP_AQUA_HYDRA_LEMURIAN_SHIP_CABINS_WEST_A           = 3,
    LEMURIAN_SHIP_AQUA_HYDRA_LEMURIAN_SHIP_CABINS_NORTHEAST_A      = 4,
    LEMURIAN_SHIP_AQUA_HYDRA_LEMURIAN_SHIP_CABINS_EAST             = 10,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_SOUTHWEST   = 11,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_SOUTH_A     = 12,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_SOUTH_B     = 13,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_SOUTH_C     = 14,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_NORTHWEST_B = 16,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_NORTH_B     = 17,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_WEST_B      = 18,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_NORTHEAST_B = 20,
};

// SceneIdLemurianShipAquaHydra's exits that no entrance shares a number with.
enum
{
    LEMURIAN_SHIP_AQUA_HYDRA_TO_WORLD_MAP = 90,
};

// SceneIdLemurianShipTiller's doors and entrances: a door's one number names
// both ways.
enum
{
    LEMURIAN_SHIP_TILLER_TALK =
        10, // Once the ship has sailed to its berth (WORLD_MAP_SAIL_TO_DECK):
            // the party talks over where to sail, until Kraden calls "To the
            // open sea, Felix!" (scLemurianShipDeckTakeTheTiller).
    LEMURIAN_SHIP_TILLER_FROM_SEA_OF_TIME_SWIRLS = 20,
};

// SceneIdLemurianShipTiller's exits that no entrance shares a number with.
enum
{
    LEMURIAN_SHIP_TILLER_TO_WORLD_MAP_A = 1,
    LEMURIAN_SHIP_TILLER_TO_WORLD_MAP_B = 2,
    LEMURIAN_SHIP_TILLER_TO_WORLD_MAP_AFTER_TALK =
        10, // At the end of that talk, with the ship free to sail.
};

// SceneIdLemurianShipMainDeck's doors and entrances: a door's one number names
// both ways.
enum
{
    LEMURIAN_SHIP_MAIN_DECK_LEMURIAN_SHIP_CABINS = 1,
    LEMURIAN_SHIP_MAIN_DECK_WORLD_MAP_NORTH      = 2,
};

// SceneIdMadra's doors and entrances: a door's one number names both ways.
enum
{
    MADRA_MADRA_ROOMS_CAVERN_HOMES_EAST  = 1,
    MADRA_MADRA_ROOMS_HOUSES_SOUTHWEST   = 2,
    MADRA_MADRA_ROOMS_HOUSES_SOUTH_A     = 3,
    MADRA_MADRA_ROOMS_HOUSES_SOUTHEAST   = 4,
    MADRA_MADRA_ROOMS_HOUSES_NORTHEAST_A = 5,
    MADRA_MADRA_ROOMS_HOUSES_NORTHEAST_B = 6,
    MADRA_MADRA_ROOMS_HOUSES_NORTHWEST   = 7,
    MADRA_MADRA_ROOMS_HOUSES_SOUTH_B     = 8,
    MADRA_MADRA_ROOMS_HOUSES_WEST        = 9,
    MADRA_MADRA_ROOMS_CAVERN_HOMES_WEST  = 10,
    MADRA_WORLD_MAP                      = 11,
    MADRA_MADRA_CATACOMBS_LADDERS_WEST   = 15,
    MADRA_MADRA_CATACOMBS_LADDERS_EAST   = 16,
};

// SceneIdMadraRoomsHouses's doors and entrances: a door's one number names both
// ways.
enum
{
    MADRA_ROOMS_HOUSES_MADRA_SOUTHWEST   = 1,
    MADRA_ROOMS_HOUSES_MADRA_SOUTH_A     = 2,
    MADRA_ROOMS_HOUSES_MADRA_NORTHWEST   = 5,
    MADRA_ROOMS_HOUSES_MADRA_SOUTHEAST   = 8,
    MADRA_ROOMS_HOUSES_MADRA_SOUTH_B     = 9,
    MADRA_ROOMS_HOUSES_MADRA_NORTHEAST_A = 10,
    MADRA_ROOMS_HOUSES_MADRA_NORTHEAST_B = 15,
    MADRA_ROOMS_HOUSES_MADRA_WEST        = 20,
};

// SceneIdMadraRoomsCavernHomes's doors and entrances: a door's one number names
// both ways.
enum
{
    MADRA_ROOMS_CAVERN_HOMES_MADRA_EAST = 1,
    MADRA_ROOMS_CAVERN_HOMES_MADRA_WEST = 2,
};

// SceneIdMadraCatacombsVillage's doors and entrances: a door's one number names
// both ways.
enum
{
    MADRA_CATACOMBS_VILLAGE_MADRA_CATACOMBS_BOOKSHELF          = 1,
    MADRA_CATACOMBS_VILLAGE_MADRA_CATACOMBS_MAIN_HALL_NORTH    = 2,
    MADRA_CATACOMBS_VILLAGE_MADRA_CATACOMBS_CHAMPA_TUNNEL_WEST = 3,
    MADRA_CATACOMBS_VILLAGE_MADRA_CATACOMBS_MAIN_HALL_SOUTH    = 4,
    MADRA_CATACOMBS_VILLAGE_MADRA_CATACOMBS_CHAMPA_TUNNEL_EAST = 5,
};

// SceneIdMadraCatacombsLadders's doors and entrances: a door's one number names
// both ways.
enum
{
    MADRA_CATACOMBS_LADDERS_MADRA_WEST                          = 1,
    MADRA_CATACOMBS_LADDERS_MADRA_CATACOMBS_CHAMPA_TUNNEL_NORTH = 2,
    MADRA_CATACOMBS_LADDERS_MADRA_EAST                          = 3,
    MADRA_CATACOMBS_LADDERS_MADRA_CATACOMBS_CHAMPA_TUNNEL_SOUTH = 4,
};

// SceneIdMadraCatacombsChampaTunnel's doors and entrances: a door's one number
// names both ways.
enum
{
    MADRA_CATACOMBS_CHAMPA_TUNNEL_MADRA_CATACOMBS_VILLAGE_WEST  = 1,
    MADRA_CATACOMBS_CHAMPA_TUNNEL_MADRA_CATACOMBS_LADDERS_SOUTH = 4,
    MADRA_CATACOMBS_CHAMPA_TUNNEL_MADRA_CATACOMBS_VILLAGE_EAST  = 6,
    MADRA_CATACOMBS_CHAMPA_TUNNEL_MADRA_CATACOMBS_LADDERS_NORTH = 7,
};

// SceneIdMadraCatacombsMainHall's doors and entrances: a door's one number
// names both ways.
enum
{
    MADRA_CATACOMBS_MAIN_HALL_MADRA_CATACOMBS_BOOKSHELF_NORTHWEST = 1,
    MADRA_CATACOMBS_MAIN_HALL_MADRA_CATACOMBS_BOOKSHELF_EAST      = 4,
    MADRA_CATACOMBS_MAIN_HALL_MADRA_CATACOMBS_TABLET_EAST         = 5,
    MADRA_CATACOMBS_MAIN_HALL_MADRA_CATACOMBS_TABLET_WEST         = 6,
    MADRA_CATACOMBS_MAIN_HALL_MADRA_CATACOMBS_VILLAGE_NORTH       = 7,
    MADRA_CATACOMBS_MAIN_HALL_MADRA_CATACOMBS_BOOKSHELF_SOUTH     = 10,
    MADRA_CATACOMBS_MAIN_HALL_MADRA_CATACOMBS_VILLAGE_SOUTH       = 13,
};

// SceneIdMadraCatacombsBookshelf's doors and entrances: a door's one number
// names both ways.
enum
{
    MADRA_CATACOMBS_BOOKSHELF_MADRA_CATACOMBS_MAIN_HALL_NORTHWEST = 1,
    MADRA_CATACOMBS_BOOKSHELF_MADRA_CATACOMBS_MAIN_HALL_EAST      = 2,
    MADRA_CATACOMBS_BOOKSHELF_MADRA_CATACOMBS_MAIN_HALL_SOUTH     = 7,
    MADRA_CATACOMBS_BOOKSHELF_MADRA_CATACOMBS_VILLAGE             = 8,
};

// SceneIdMadraCatacombsTablet's doors and entrances: a door's one number names
// both ways.
enum
{
    MADRA_CATACOMBS_TABLET_MADRA_CATACOMBS_MAIN_HALL_WEST = 1,
    MADRA_CATACOMBS_TABLET_MADRA_CATACOMBS_MAIN_HALL_EAST = 4,
};

// SceneIdMadraDrawbridge's doors and entrances: a door's one number names both
// ways.
enum
{
    MADRA_DRAWBRIDGE_WORLD_MAP_SOUTH = 1,
    MADRA_DRAWBRIDGE_WORLD_MAP_NORTH = 2,
};

// SceneIdOseniaCliffs's doors and entrances: a door's one number names both
// ways.
enum
{
    OSENIA_CLIFFS_WORLD_MAP_WEST = 1,
    OSENIA_CLIFFS_WORLD_MAP_EAST = 2,
};

// SceneIdMikasalla's doors and entrances: a door's one number names both ways.
enum
{
    MIKASALLA_MIKASALLA_ROOMS_HOUSES_NORTHEAST = 1,
    MIKASALLA_MIKASALLA_ROOMS_HOUSES_NORTHWEST = 2,
    MIKASALLA_MIKASALLA_ROOMS_HOUSES_EAST      = 3,
    MIKASALLA_MIKASALLA_ROOMS_HOUSES_SOUTHWEST = 4,
    MIKASALLA_MIKASALLA_ROOMS_SANCTUM          = 5,
    MIKASALLA_WORLD_MAP                        = 6,
    MIKASALLA_MIKASALLA_NORTH_NORTH            = 11,
    MIKASALLA_MIKASALLA_NORTH_SOUTH            = 12,
};

// SceneIdMikasallaNorth's doors and entrances: a door's one number names both
// ways.
enum
{
    MIKASALLA_NORTH_MIKASALLA_SOUTH = 1,
    MIKASALLA_NORTH_MIKASALLA_NORTH = 4,
};

// SceneIdMikasallaRoomsHouses's doors and entrances: a door's one number names
// both ways.
enum
{
    MIKASALLA_ROOMS_HOUSES_MIKASALLA_NORTHEAST = 1,
    MIKASALLA_ROOMS_HOUSES_MIKASALLA_NORTHWEST = 2,
    MIKASALLA_ROOMS_HOUSES_MIKASALLA_EAST      = 3,
    MIKASALLA_ROOMS_HOUSES_MIKASALLA_SOUTHWEST = 4,
    MIKASALLA_ROOMS_HOUSES_EAST_TUNDARIA_ISLET = 5,
};

// SceneIdMikasallaRoomsSanctum's doors and entrances: a door's one number names
// both ways.
enum
{
    MIKASALLA_ROOMS_SANCTUM_MIKASALLA      = 1,
    MIKASALLA_ROOMS_SANCTUM_YALLAM         = 4,
    MIKASALLA_ROOMS_SANCTUM_APOJII_ISLANDS = 5,
};

// SceneIdGaroh's doors and entrances: a door's one number names both ways.
enum
{
    GAROH_GAROH_ROOMS_HOUSES_SOUTH     = 1,
    GAROH_GAROH_ROOMS_SHOP             = 2,
    GAROH_GAROH_ROOMS_HOUSES_NORTHWEST = 3,
    GAROH_GAROH_ROOMS_HOUSES_SOUTHWEST = 4,
    GAROH_GAROH_ROOMS_HOUSES_SOUTHEAST = 5,
    GAROH_GAROH_ROOMS_SANCTUM          = 6,
    GAROH_GAROH_TUNNELS_NORTHEAST      = 7,
    GAROH_GAROH_TUNNELS_WEST           = 8,
    GAROH_GAROH_TUNNELS_SOUTH          = 9,
    GAROH_GAROH_PATH_EAST              = 10,
    GAROH_GAROH_PATH_WEST              = 11,
    GAROH_GAROH_WEREWOLF_CAVE          = 12,
};

// SceneIdGarohPath's doors and entrances: a door's one number names both ways.
enum
{
    GAROH_PATH_GAROH_ENTRANCE = 1,
    GAROH_PATH_GAROH_EAST     = 2,
    GAROH_PATH_GAROH_WEST     = 3,
};

// SceneIdGarohEntrance's doors and entrances: a door's one number names both
// ways.
enum
{
    GAROH_ENTRANCE_WORLD_MAP  = 1,
    GAROH_ENTRANCE_GAROH_PATH = 2,
};

// SceneIdGarohTunnels's doors and entrances: a door's one number names both
// ways.
enum
{
    GAROH_TUNNELS_GAROH_WEST              = 1,
    GAROH_TUNNELS_GAROH_NORTHEAST         = 4,
    GAROH_TUNNELS_GAROH_ROOMS_SHOP_WEST   = 5,
    GAROH_TUNNELS_GAROH_ROOMS_SHOP_EAST   = 6,
    GAROH_TUNNELS_GAROH_ROOMS_HOUSES_EAST = 7,
    GAROH_TUNNELS_GAROH_ROOMS_HOUSES_WEST = 8,
    GAROH_TUNNELS_GAROH_SOUTH             = 11,
};

// SceneIdGarohWerewolfCave's doors and entrances: a door's one number names
// both ways.
enum
{
    GAROH_WEREWOLF_CAVE_GAROH = 1,
};

// SceneIdGarohWerewolfCave's exits that no entrance shares a number with.
enum
{
    GAROH_WEREWOLF_CAVE_TO_GAROH_ROOMS_HOUSES = 11,
};

// SceneIdGarohRoomsHouses's doors and entrances: a door's one number names both
// ways.
enum
{
    GAROH_ROOMS_HOUSES_GAROH_SOUTH              = 1,
    GAROH_ROOMS_HOUSES_GAROH_NORTHWEST          = 3,
    GAROH_ROOMS_HOUSES_GAROH_SOUTHWEST          = 4,
    GAROH_ROOMS_HOUSES_GAROH_SOUTHEAST          = 5,
    GAROH_ROOMS_HOUSES_GAROH_TUNNELS_EAST       = 6,
    GAROH_ROOMS_HOUSES_GAROH_TUNNELS_WEST       = 7,
    GAROH_ROOMS_HOUSES_FROM_GAROH_WEREWOLF_CAVE = 99,
};

// SceneIdGarohRoomsShop's doors and entrances: a door's one number names both
// ways.
enum
{
    GAROH_ROOMS_SHOP_GAROH_TUNNELS_WEST = 3,
    GAROH_ROOMS_SHOP_GAROH              = 4,
    GAROH_ROOMS_SHOP_GAROH_TUNNELS_EAST = 5,
};

// SceneIdGarohRoomsSanctum's doors and entrances: a door's one number names
// both ways.
enum
{
    GAROH_ROOMS_SANCTUM_GAROH = 2,
};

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

// SceneIdAirsRockEntrance's doors and entrances: a door's one number names both
// ways.
enum
{
    AIRS_ROCK_ENTRANCE_WORLD_MAP              = 1,
    AIRS_ROCK_ENTRANCE_AIRS_ROCK_CLIFF_WEST   = 2,
    AIRS_ROCK_ENTRANCE_AIRS_ROCK_CLIFF_EAST_A = 3,
    AIRS_ROCK_ENTRANCE_AIRS_ROCK_CLIFF_EAST_B = 4,
};

// SceneIdAirsRockCliff's doors and entrances: a door's one number names both
// ways.
enum
{
    AIRS_ROCK_CLIFF_AIRS_ROCK_ENTRANCE_WEST   = 1,
    AIRS_ROCK_CLIFF_AIRS_ROCK_ENTRANCE_EAST_A = 2,
    AIRS_ROCK_CLIFF_AIRS_ROCK_ENTRANCE_EAST_B = 3,
    AIRS_ROCK_CLIFF_AIRS_ROCK_INSIDE_HALL     = 4,
    AIRS_ROCK_CLIFF_FROM_AIRS_ROCK_SUMMIT_B   = 12,
};

// SceneIdAirsRockCliff's exits that no entrance shares a number with.
enum
{
    AIRS_ROCK_CLIFF_TO_AIRS_ROCK_SUMMIT_A = 9,
};

// SceneIdAirsRockSummit's doors and entrances: a door's one number names both
// ways.
enum
{
    AIRS_ROCK_SUMMIT_AIRS_ROCK_CLIFF           = 1,
    AIRS_ROCK_SUMMIT_AIRS_ROCK_INSIDE_ENTRANCE = 14,
};

// SceneIdAirsRockInsideHall's doors and entrances: a door's one number names
// both ways.
enum
{
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_ENTRANCE_NORTH        = 1,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_STATUES               = 2,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_TIGHTROPES            = 3,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_TURNING_BRIDGE        = 4,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_PSYNERGY_STONE_WEST   = 6,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_PSYNERGY_STONE_EAST   = 7,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_PAIRED_STAKES         = 8,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_FACE_VENTS            = 9,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_CLIFF                        = 10,
    AIRS_ROCK_INSIDE_HALL_FROM_AIRS_ROCK_INSIDE_ENTRANCE_SOUTH_A = 11,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_WIND_STONE            = 14,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_REVEAL_TABLET         = 15,
    AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_ENTRANCE_SOUTH_B      = 16,
};

// SceneIdAirsRockInsideEntrance's doors and entrances: a door's one number
// names both ways.
enum
{
    AIRS_ROCK_INSIDE_ENTRANCE_AIRS_ROCK_SUMMIT            = 1,
    AIRS_ROCK_INSIDE_ENTRANCE_AIRS_ROCK_INSIDE_HALL_NORTH = 2,
    AIRS_ROCK_INSIDE_ENTRANCE_AIRS_ROCK_INSIDE_HALL_SOUTH = 3,
};

// SceneIdAirsRockInsideStatues's doors and entrances: a door's one number names
// both ways.
enum
{
    AIRS_ROCK_INSIDE_STATUES_AIRS_ROCK_INSIDE_HALL       = 1,
    AIRS_ROCK_INSIDE_STATUES_AIRS_ROCK_INSIDE_TIGHTROPES = 2,
};

// SceneIdAirsRockInsideTightropes's doors and entrances: a door's one number
// names both ways.
enum
{
    AIRS_ROCK_INSIDE_TIGHTROPES_AIRS_ROCK_INSIDE_STATUES        = 1,
    AIRS_ROCK_INSIDE_TIGHTROPES_AIRS_ROCK_INSIDE_TURNING_BRIDGE = 2,
    AIRS_ROCK_INSIDE_TIGHTROPES_AIRS_ROCK_INSIDE_WIND_STONE     = 3,
    AIRS_ROCK_INSIDE_TIGHTROPES_AIRS_ROCK_INSIDE_HALL           = 4,
};

// SceneIdAirsRockInsideRevealTablet's doors and entrances: a door's one number
// names both ways.
enum
{
    AIRS_ROCK_INSIDE_REVEAL_TABLET_AIRS_ROCK_INSIDE_HALL = 1,
};

// SceneIdAirsRockInsideTurningBridge's doors and entrances: a door's one number
// names both ways.
enum
{
    AIRS_ROCK_INSIDE_TURNING_BRIDGE_AIRS_ROCK_INSIDE_TIGHTROPES = 1,
    AIRS_ROCK_INSIDE_TURNING_BRIDGE_AIRS_ROCK_INSIDE_HALL       = 2,
};

// SceneIdAirsRockInsidePairedStakes's doors and entrances: a door's one number
// names both ways.
enum
{
    AIRS_ROCK_INSIDE_PAIRED_STAKES_AIRS_ROCK_INSIDE_HALL       = 1,
    AIRS_ROCK_INSIDE_PAIRED_STAKES_AIRS_ROCK_INSIDE_FACE_VENTS = 2,
};

// SceneIdAirsRockInsideFaceVents's doors and entrances: a door's one number
// names both ways.
enum
{
    AIRS_ROCK_INSIDE_FACE_VENTS_AIRS_ROCK_INSIDE_HALL          = 1,
    AIRS_ROCK_INSIDE_FACE_VENTS_AIRS_ROCK_INSIDE_PAIRED_STAKES = 2,
};

// SceneIdAirsRockInsideWindStone's doors and entrances: a door's one number
// names both ways.
enum
{
    AIRS_ROCK_INSIDE_WIND_STONE_AIRS_ROCK_INSIDE_TIGHTROPES = 1,
    AIRS_ROCK_INSIDE_WIND_STONE_AIRS_ROCK_INSIDE_HALL       = 2,
};

// SceneIdAirsRockInsidePsynergyStone's doors and entrances: a door's one number
// names both ways.
enum
{
    AIRS_ROCK_INSIDE_PSYNERGY_STONE_AIRS_ROCK_INSIDE_HALL_WEST = 1,
    AIRS_ROCK_INSIDE_PSYNERGY_STONE_AIRS_ROCK_INSIDE_HALL_EAST = 2,
};

// SceneIdAlhafra's doors and entrances: a door's one number names both ways.
enum
{
    ALHAFRA_ALHAFRA_ROOMS_NORTH     = 1,
    ALHAFRA_ALHAFRA_ROOMS_SOUTH     = 2,
    ALHAFRA_ALHAFRA_ROOMS_NORTHWEST = 5,
    ALHAFRA_ALHAFRA_ROOMS_EAST      = 6,
    ALHAFRA_ALHAFRA_ROOMS_WEST      = 7,
    ALHAFRA_ALHAFRA_JAIL            = 8,
    ALHAFRA_WORLD_MAP               = 9,
    ALHAFRA_EASTERN_ALHAFRA         = 11,
    ALHAFRA_ALHAFRAN_CAVE           = 12,
    ALHAFRA_ALHAFRA_MANOR           = 14,
};

// SceneIdAlhafraRooms's doors and entrances: a door's one number names both
// ways.
enum
{
    ALHAFRA_ROOMS_ALHAFRA_NORTH     = 1,
    ALHAFRA_ROOMS_ALHAFRA_SOUTH     = 2,
    ALHAFRA_ROOMS_ALHAFRA_NORTHWEST = 5,
    ALHAFRA_ROOMS_ALHAFRA_EAST      = 6,
    ALHAFRA_ROOMS_ALHAFRA_WEST      = 7,
};

// SceneIdAlhafraManor's doors and entrances: a door's one number names both
// ways.
enum
{
    ALHAFRA_MANOR_ALHAFRA = 1,
    ALHAFRA_MANOR_FROM_WORLD_MAP_VIEW =
        80, // Back from the view of Air's Rock on the World Map, beside the man
            // who showed it (world_map.c's scWorldMapShowAirsRockFromAlhafra).
};

// SceneIdEasternAlhafra's doors and entrances: a door's one number names both
// ways.
enum
{
    EASTERN_ALHAFRA_ALHAFRA              = 1,
    EASTERN_ALHAFRA_EASTERN_ALHAFRA_SHIP = 2,
};

// SceneIdEasternAlhafraShip's doors and entrances: a door's one number names
// both ways.
enum
{
    EASTERN_ALHAFRA_SHIP_EASTERN_ALHAFRA = 1,
};

// SceneIdAlhafranCave's doors and entrances: a door's one number names both
// ways.
enum
{
    ALHAFRAN_CAVE_ALHAFRA           = 1,
    ALHAFRAN_CAVE_ALHAFRA_JAIL_WEST = 4,
    ALHAFRAN_CAVE_ALHAFRA_JAIL_EAST = 5,
};

// SceneIdAlhafraJail's doors and entrances: a door's one number names both
// ways.
enum
{
    ALHAFRA_JAIL_ALHAFRAN_CAVE_WEST = 6,
    ALHAFRA_JAIL_ALHAFRAN_CAVE_EAST = 7,
    ALHAFRA_JAIL_ALHAFRA            = 8,
};

// SceneIdGondowanCliffs's doors and entrances: a door's one number names both
// ways.
enum
{
    GONDOWAN_CLIFFS_WORLD_MAP_A             = 1,
    GONDOWAN_CLIFFS_WORLD_MAP_B             = 2,
    GONDOWAN_CLIFFS_GONDOWAN_CLIFFS_HIDEOUT = 3,
};

// SceneIdGondowanCliffsPass's doors and entrances: a door's one number names
// both ways.
enum
{
    GONDOWAN_CLIFFS_PASS_WORLD_MAP_NORTH = 1,
    GONDOWAN_CLIFFS_PASS_WORLD_MAP_SOUTH = 2,
};

// SceneIdGondowanCliffsHideout's doors and entrances: a door's one number names
// both ways.
enum
{
    GONDOWAN_CLIFFS_HIDEOUT_GONDOWAN_CLIFFS = 1,
};

// SceneIdNaribwe's doors and entrances: a door's one number names both ways.
enum
{
    NARIBWE_NARIBWE_ROOMS_NORTHWEST = 1,
    NARIBWE_NARIBWE_ROOMS_WEST      = 2,
    NARIBWE_NARIBWE_ROOMS_SOUTHWEST = 3,
    NARIBWE_NARIBWE_ROOMS_SOUTHEAST = 4,
    NARIBWE_NARIBWE_ROOMS_NORTHEAST = 5,
    NARIBWE_WORLD_MAP_SOUTH         = 6,
};

// SceneIdNaribwe's exits that no entrance shares a number with.
enum
{
    NARIBWE_TO_WORLD_MAP_NORTH = 7,
};

// SceneIdNaribweRooms's doors and entrances: a door's one number names both
// ways.
enum
{
    NARIBWE_ROOMS_NARIBWE_NORTHWEST = 1,
    NARIBWE_ROOMS_NARIBWE_WEST      = 2,
    NARIBWE_ROOMS_NARIBWE_SOUTHWEST = 3,
    NARIBWE_ROOMS_NARIBWE_SOUTHEAST = 4,
    NARIBWE_ROOMS_NARIBWE_NORTHEAST = 5,
};

// SceneIdKibomboMountainsNorth's doors and entrances: a door's one number names
// both ways.
enum
{
    KIBOMBO_MOUNTAINS_NORTH_WORLD_MAP                        = 1,
    KIBOMBO_MOUNTAINS_NORTH_KIBOMBO_MOUNTAINS_SOUTH_EAST_A   = 2,
    KIBOMBO_MOUNTAINS_NORTH_KIBOMBO_MOUNTAINS_SOUTH_EAST_B   = 3,
    KIBOMBO_MOUNTAINS_NORTH_KIBOMBO_MOUNTAINS_SOUTH_WEST     = 4,
    KIBOMBO_MOUNTAINS_NORTH_KIBOMBO_MOUNTAINS_CAVERN_NORTH   = 5,
    KIBOMBO_MOUNTAINS_NORTH_KIBOMBO_MOUNTAINS_CAVERN_SOUTH_A = 6,
    KIBOMBO_MOUNTAINS_NORTH_KIBOMBO_MOUNTAINS_CAVERN_SOUTH_B = 7,
};

// SceneIdKibomboMountainsSouth's doors and entrances: a door's one number names
// both ways.
enum
{
    KIBOMBO_MOUNTAINS_SOUTH_WORLD_MAP                      = 1,
    KIBOMBO_MOUNTAINS_SOUTH_KIBOMBO_MOUNTAINS_NORTH_EAST_A = 2,
    KIBOMBO_MOUNTAINS_SOUTH_KIBOMBO_MOUNTAINS_NORTH_EAST_B = 3,
    KIBOMBO_MOUNTAINS_SOUTH_KIBOMBO_MOUNTAINS_NORTH_WEST   = 4,
};

// SceneIdKibomboMountainsCavern's doors and entrances: a door's one number
// names both ways.
enum
{
    KIBOMBO_MOUNTAINS_CAVERN_KIBOMBO_MOUNTAINS_NORTH_NORTH   = 1,
    KIBOMBO_MOUNTAINS_CAVERN_KIBOMBO_MOUNTAINS_NORTH_SOUTH_A = 2,
    KIBOMBO_MOUNTAINS_CAVERN_KIBOMBO_MOUNTAINS_NORTH_SOUTH_B = 3,
};

// SceneIdKibombo's doors and entrances: a door's one number names both ways.
enum
{
    KIBOMBO_WORLD_MAP                     = 1,
    KIBOMBO_KIBOMBO_STATUE_GROUNDS_EAST   = 2,
    KIBOMBO_KIBOMBO_HOUSES_NORTHWEST      = 3,
    KIBOMBO_KIBOMBO_HOUSES_NORTHEAST      = 4,
    KIBOMBO_KIBOMBO_HOUSES_EAST           = 5,
    KIBOMBO_KIBOMBO_HOUSES_WEST           = 6,
    KIBOMBO_KIBOMBO_HOUSES_SOUTHWEST      = 7,
    KIBOMBO_KIBOMBO_HOUSES_SOUTHEAST      = 8,
    KIBOMBO_KIBOMBO_STATUE_GROUNDS_WEST_A = 9,
    KIBOMBO_KIBOMBO_STATUE_GROUNDS_WEST_B = 10,
};

// SceneIdKibomboStatueGrounds's doors and entrances: a door's one number names
// both ways.
enum
{
    KIBOMBO_STATUE_GROUNDS_KIBOMBO_EAST                = 1,
    KIBOMBO_STATUE_GROUNDS_KIBOMBO_WEST_A              = 2,
    KIBOMBO_STATUE_GROUNDS_GABOMBA_STATUE_ENTRANCE     = 3,
    KIBOMBO_STATUE_GROUNDS_GABOMBA_STATUE_CHAMBER_IDOL = 4,
    KIBOMBO_STATUE_GROUNDS_KIBOMBO_WEST_B              = 5,
};

// SceneIdKibomboHouses's doors and entrances: a door's one number names both
// ways.
enum
{
    KIBOMBO_HOUSES_KIBOMBO_NORTHWEST                        = 1,
    KIBOMBO_HOUSES_KIBOMBO_WEST                             = 4,
    KIBOMBO_HOUSES_KIBOMBO_EAST                             = 5,
    KIBOMBO_HOUSES_KIBOMBO_NORTHEAST                        = 6,
    KIBOMBO_HOUSES_KIBOMBO_SOUTHWEST                        = 8,
    KIBOMBO_HOUSES_FROM_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR = 9,
    KIBOMBO_HOUSES_KIBOMBO_SOUTHEAST                        = 10,
};

// SceneIdKibomboCeremony's doors and entrances: a door's one number names both
// ways.
enum
{
    KIBOMBO_CEREMONY_WORLD_MAP                              = 1,
    KIBOMBO_CEREMONY_KIBOMBO_STATUE_GROUNDS_CEREMONY_EAST   = 2,
    KIBOMBO_CEREMONY_KIBOMBO_HOUSES_NORTHWEST               = 3,
    KIBOMBO_CEREMONY_KIBOMBO_HOUSES_NORTHEAST               = 4,
    KIBOMBO_CEREMONY_KIBOMBO_HOUSES_EAST                    = 5,
    KIBOMBO_CEREMONY_KIBOMBO_HOUSES_WEST                    = 6,
    KIBOMBO_CEREMONY_KIBOMBO_HOUSES_SOUTHWEST               = 7,
    KIBOMBO_CEREMONY_KIBOMBO_HOUSES_SOUTHEAST               = 8,
    KIBOMBO_CEREMONY_KIBOMBO_STATUE_GROUNDS_CEREMONY_WEST_A = 9,
    KIBOMBO_CEREMONY_KIBOMBO_STATUE_GROUNDS_CEREMONY_WEST_B = 10,
};

// SceneIdKibomboStatueGroundsCeremony's entrances. From 10 on they are the
// steps of the offering to the Great Gabomba, which cuts between the grounds,
// the statue's eyes room and its face: each plays its step on arrival
// (scKibomboInitStatueGroundsCeremony), and none is a door.
enum
{
    KIBOMBO_STATUE_GROUNDS_CEREMONY_KIBOMBO_CEREMONY_EAST             = 1,
    KIBOMBO_STATUE_GROUNDS_CEREMONY_KIBOMBO_CEREMONY_WEST_A           = 2,
    KIBOMBO_STATUE_GROUNDS_CEREMONY_GABOMBA_STATUE_ENTRANCE           = 3,
    KIBOMBO_STATUE_GROUNDS_CEREMONY_GABOMBA_STATUE_CHAMBER_IDOL_SOUTH = 4,
    KIBOMBO_STATUE_GROUNDS_CEREMONY_KIBOMBO_CEREMONY_WEST_B           = 5,
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_GABOMBA_STATUE_EYES_NORTH_A =
        10, // After the first look at the face: Akafubu presents the Black
            // Crystal to the Great Gabomba.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_GABOMBA_STATUE_EYES_NORTH_B =
        11, // After the charges stick in the broken channel: the statue stays
            // silent.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_GABOMBA_STATUE_EYES_SOUTH =
        12, // After Kraden sees how the statue works: Akafubu feels the witch
            // doctor's power.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_GABOMBA_STATUE_CHAMBER_IDOL_NORTH =
        13, // The mended channel's offering when no charge reaches the statue:
            // still nothing.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_GABOMBA_STATUE_EYES_NORTH_D =
        14, // When the blue charge arrives first: the Great Gabomba has seen
            // the jewel.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_GABOMBA_STATUE_EYES_NORTH_E =
        15, // When the red charge arrives first: its eyes flash and embers rise
            // from its fire.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_GABOMBA_STATUE_FACE_EAST_A =
        16, // When both charges arrive together, after the face's eyes open:
            // its tongue takes the gift.
};

// SceneIdKibomboStatueGroundsCeremony's exits that no entrance shares a number
// with.
enum
{
    KIBOMBO_STATUE_GROUNDS_CEREMONY_TO_GABOMBA_STATUE_EYES_NORTH_A =
        10, // The offering's steps back into the statue, none of them a door.
            // Once the Black Crystal is presented: the party watches the
            // charges stick.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_TO_GABOMBA_STATUE_EYES_NORTH_B =
        11, // Once the statue stays silent: Kraden sees how it works.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_TO_GABOMBA_STATUE_EYES_SOUTH =
        12, // Back to the eyes room, by its door from the idol's chamber, after
            // any other step.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_TO_GABOMBA_STATUE_CHAMBER_IDOL_NORTH =
        13, // Once the gift is taken: into the idol's chamber, where Piers asks
            // where the orb went.
};

// SceneIdGabombaStatueCorridors's doors and entrances: a door's one number
// names both ways.
enum
{
    GABOMBA_STATUE_CORRIDORS_GABOMBA_STATUE_ENTRANCE   = 1,
    GABOMBA_STATUE_CORRIDORS_GABOMBA_STATUE_LOWER_COGS = 2,
};

// SceneIdGabombaStatueLowerCogs's doors and entrances: a door's one number
// names both ways.
enum
{
    GABOMBA_STATUE_LOWER_COGS_GABOMBA_STATUE_CORRIDORS       = 1,
    GABOMBA_STATUE_LOWER_COGS_GABOMBA_STATUE_STEEL_NORTHEAST = 2,
    GABOMBA_STATUE_LOWER_COGS_GABOMBA_STATUE_STEEL_WEST      = 3,
    GABOMBA_STATUE_LOWER_COGS_GABOMBA_STATUE_STEEL_EAST      = 4,
};

// SceneIdGabombaStatueSteel's doors and entrances: a door's one number names
// both ways.
enum
{
    GABOMBA_STATUE_STEEL_GABOMBA_STATUE_LOWER_COGS_NORTHEAST   = 1,
    GABOMBA_STATUE_STEEL_GABOMBA_STATUE_LOWER_COGS_WEST        = 2,
    GABOMBA_STATUE_STEEL_GABOMBA_STATUE_LOWER_COGS_EAST        = 3,
    GABOMBA_STATUE_STEEL_GABOMBA_STATUE_MOUSE_NORTHWEST        = 4,
    GABOMBA_STATUE_STEEL_GABOMBA_STATUE_MOUSE_WEST             = 5,
    GABOMBA_STATUE_STEEL_GABOMBA_STATUE_MOUSE_EAST             = 6,
    GABOMBA_STATUE_STEEL_FROM_GABOMBA_STATUE_MOUSE_SOUTHEAST_A = 7,
    GABOMBA_STATUE_STEEL_FROM_GABOMBA_STATUE_MOUSE_SOUTHEAST_B = 8,
};

// SceneIdGabombaStatueMouse's doors and entrances: a door's one number names
// both ways.
enum
{
    GABOMBA_STATUE_MOUSE_GABOMBA_STATUE_STEEL_NORTHWEST = 1,
    GABOMBA_STATUE_MOUSE_GABOMBA_STATUE_STEEL_WEST      = 2,
    GABOMBA_STATUE_MOUSE_GABOMBA_STATUE_STEEL_EAST      = 3,
    GABOMBA_STATUE_MOUSE_GABOMBA_STATUE_UPPER_COGS      = 4,
};

// SceneIdGabombaStatueMouse's exits that no entrance shares a number with.
enum
{
    GABOMBA_STATUE_MOUSE_TO_GABOMBA_STATUE_STEEL_SOUTHEAST_A = 5,
    GABOMBA_STATUE_MOUSE_TO_GABOMBA_STATUE_STEEL_SOUTHEAST_B = 6,
};

// SceneIdGabombaStatueUpperCogs's doors and entrances: a door's one number
// names both ways.
enum
{
    GABOMBA_STATUE_UPPER_COGS_GABOMBA_STATUE_MOUSE        = 1,
    GABOMBA_STATUE_UPPER_COGS_GABOMBA_STATUE_CHAMBER_IDOL = 2,
};

// SceneIdGabombaStatueChamberIdol's doors and entrances: a door's one number
// names both ways.
enum
{
    GABOMBA_STATUE_CHAMBER_IDOL_GABOMBA_STATUE_UPPER_COGS                  = 1,
    GABOMBA_STATUE_CHAMBER_IDOL_GABOMBA_STATUE_EYES_EAST                   = 2,
    GABOMBA_STATUE_CHAMBER_IDOL_KIBOMBO_STATUE_GROUNDS                     = 3,
    GABOMBA_STATUE_CHAMBER_IDOL_GABOMBA_STATUE_CHAMBER_LIFT                = 4,
    GABOMBA_STATUE_CHAMBER_IDOL_FROM_KIBOMBO_STATUE_GROUNDS_CEREMONY_NORTH = 5,
    GABOMBA_STATUE_CHAMBER_IDOL_FROM_GABOMBA_STATUE_EYES_WEST              = 6,
};

// SceneIdGabombaStatueEyes's doors and entrances: a door's one number names
// both ways.
enum
{
    GABOMBA_STATUE_EYES_GABOMBA_STATUE_CHAMBER_IDOL_EAST = 1,
    GABOMBA_STATUE_EYES_FROM_KIBOMBO_STATUE_GROUNDS_CEREMONY_NORTH_A =
        2, // The offering's steps, played on arrival
           // (scGabombaStatueWatchTheChargesStick, then
           // scGabombaStatueSeeHowItWorks); neither is a door.
    GABOMBA_STATUE_EYES_FROM_KIBOMBO_STATUE_GROUNDS_CEREMONY_NORTH_B_A = 3,
};

// SceneIdGabombaStatueEyes's exits that no entrance shares a number with.
enum
{
    GABOMBA_STATUE_EYES_TO_GABOMBA_STATUE_FACE_EAST_A_A =
        10, // From 10 on, the offering's steps out of the eyes room, none of
            // them a door. This one's row leads where 17's does, to the face as
            // it answers; no script here requests it by name.
    GABOMBA_STATUE_EYES_TO_GABOMBA_STATUE_FACE_EAST_B =
        11, // Once Akafubu calls "Focus your energies!": the first look at the
            // Great Gabomba's face.
    GABOMBA_STATUE_EYES_TO_KIBOMBO_STATUE_GROUNDS_CEREMONY_NORTH_B_B =
        12, // Once the charges stick in the broken channel.
    GABOMBA_STATUE_EYES_TO_KIBOMBO_STATUE_GROUNDS_CEREMONY_SOUTH =
        13, // Once the party agrees to mend the channel.
    // The mended channel's offering (scGabombaStatueHearTheOffering), by how
    // the two charges reach the statue: neither, the blue first, the red first,
    // or both together.
    GABOMBA_STATUE_EYES_TO_KIBOMBO_STATUE_GROUNDS_CEREMONY_NORTH_C = 14,
    GABOMBA_STATUE_EYES_TO_KIBOMBO_STATUE_GROUNDS_CEREMONY_NORTH_D = 15,
    GABOMBA_STATUE_EYES_TO_KIBOMBO_STATUE_GROUNDS_CEREMONY_NORTH_E = 16,
    GABOMBA_STATUE_EYES_TO_GABOMBA_STATUE_FACE_EAST_A_B            = 17,
    GABOMBA_STATUE_EYES_TO_GABOMBA_STATUE_CHAMBER_IDOL_WEST =
        18, // Once the party has told Akafubu how it mended the channel.
};

// SceneIdGabombaStatueChamberLift's doors and entrances: a door's one number
// names both ways.
enum
{
    GABOMBA_STATUE_CHAMBER_LIFT_GABOMBA_STATUE_CHAMBER_IDOL         = 1,
    GABOMBA_STATUE_CHAMBER_LIFT_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR = 2,
};

// SceneIdGabombaStatueEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    GABOMBA_STATUE_ENTRANCE_KIBOMBO_STATUE_GROUNDS   = 1,
    GABOMBA_STATUE_ENTRANCE_GABOMBA_STATUE_CORRIDORS = 2,
};

// SceneIdGabombaStatueChamberWitchDoctor's doors and entrances: a door's one
// number names both ways.
enum
{
    GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR_GABOMBA_STATUE_CHAMBER_LIFT   = 1,
    GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR_GABOMBA_CATACOMBS_TELEPORTERS = 2,
};

// SceneIdGabombaStatueChamberWitchDoctor's exits that no entrance shares a
// number with.
enum
{
    GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR_TO_KIBOMBO_HOUSES = 3,
};

// SceneIdGabombaStatueFace's entrances: the close views of the Great Gabomba's
// face during the offering, A as it answers (scKibomboStatueFlashes) and B the
// first look (scKibomboGazeAtStatue). Each leaves by its exit of the same
// letter, back to the grounds' next step.
enum
{
    GABOMBA_STATUE_FACE_FROM_KIBOMBO_STATUE_GROUNDS_CEREMONY_EAST_A = 10,
    GABOMBA_STATUE_FACE_FROM_KIBOMBO_STATUE_GROUNDS_CEREMONY_EAST_B = 11,
};

// SceneIdGabombaStatueFace's exits that no entrance shares a number with.
enum
{
    GABOMBA_STATUE_FACE_TO_KIBOMBO_STATUE_GROUNDS_CEREMONY_EAST_A = 10,
    GABOMBA_STATUE_FACE_TO_KIBOMBO_STATUE_GROUNDS_CEREMONY_EAST_B = 11,
};

// SceneIdGabombaCatacombsTeleporters's doors and entrances: a door's one number
// names both ways.
enum
{
    GABOMBA_CATACOMBS_TELEPORTERS_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR = 1,
    GABOMBA_CATACOMBS_TELEPORTERS_GABOMBA_CATACOMBS_MUD_NORTHEAST     = 2,
};

// SceneIdGabombaCatacombsTeleporters's exits that no entrance shares a number
// with.
enum
{
    GABOMBA_CATACOMBS_TELEPORTERS_TO_GABOMBA_CATACOMBS_MUD_WEST  = 3,
    GABOMBA_CATACOMBS_TELEPORTERS_TO_GABOMBA_CATACOMBS_MUD_EAST  = 4,
    GABOMBA_CATACOMBS_TELEPORTERS_TO_GABOMBA_CATACOMBS_MUD_SOUTH = 5,
};

// SceneIdGabombaCatacombsMud's doors and entrances: a door's one number names
// both ways.
enum
{
    GABOMBA_CATACOMBS_MUD_GABOMBA_CATACOMBS_TELEPORTERS_NORTHEAST  = 1,
    GABOMBA_CATACOMBS_MUD_GABOMBA_CATACOMBS_HIDDEN_WALL            = 2,
    GABOMBA_CATACOMBS_MUD_FROM_GABOMBA_CATACOMBS_TELEPORTERS_WEST  = 3,
    GABOMBA_CATACOMBS_MUD_FROM_GABOMBA_CATACOMBS_TELEPORTERS_EAST  = 4,
    GABOMBA_CATACOMBS_MUD_FROM_GABOMBA_CATACOMBS_TELEPORTERS_SOUTH = 5,
};

// SceneIdGabombaCatacombsHiddenWall's doors and entrances: a door's one number
// names both ways.
enum
{
    GABOMBA_CATACOMBS_HIDDEN_WALL_GABOMBA_CATACOMBS_MUD    = 1,
    GABOMBA_CATACOMBS_HIDDEN_WALL_GABOMBA_CATACOMBS_STREAM = 2,
};

// SceneIdGabombaCatacombsTomegathericon's doors and entrances: a door's one
// number names both ways.
enum
{
    GABOMBA_CATACOMBS_TOMEGATHERICON_GABOMBA_CATACOMBS_STREAM = 1,
};

// SceneIdGabombaCatacombsStream's doors and entrances: a door's one number
// names both ways.
enum
{
    GABOMBA_CATACOMBS_STREAM_GABOMBA_CATACOMBS_HIDDEN_WALL    = 1,
    GABOMBA_CATACOMBS_STREAM_GABOMBA_CATACOMBS_TOMEGATHERICON = 2,
};

// SceneIdWestIndraIslet's doors and entrances: a door's one number names both
// ways.
enum
{
    WEST_INDRA_ISLET_WORLD_MAP    = 1,
    WEST_INDRA_ISLET_CHAMPA_ROOMS = 2,
};

// SceneIdEastTundariaIslet's doors and entrances: a door's one number names
// both ways.
enum
{
    EAST_TUNDARIA_ISLET_WORLD_MAP              = 1,
    EAST_TUNDARIA_ISLET_MIKASALLA_ROOMS_HOUSES = 2,
};

// SceneIdNorthOseniaIslet's doors and entrances: a door's one number names both
// ways.
enum
{
    NORTH_OSENIA_ISLET_WORLD_MAP_A        = 1,
    NORTH_OSENIA_ISLET_DAILA_ROOMS_HOUSES = 3,
};

// SceneIdNorthOseniaIslet's exits that no entrance shares a number with.
enum
{
    NORTH_OSENIA_ISLET_TO_WORLD_MAP_B = 2,
    NORTH_OSENIA_ISLET_TO_WORLD_MAP_C = 4,
};

// SceneIdSoutheastAngaraIslet's doors and entrances: a door's one number names
// both ways.
enum
{
    SOUTHEAST_ANGARA_ISLET_WORLD_MAP    = 10,
    SOUTHEAST_ANGARA_ISLET_CHAMPA_ROOMS = 11,
};

// SceneIdSeaOfTimeIslet's doors and entrances: a door's one number names both
// ways.
enum
{
    SEA_OF_TIME_ISLET_WORLD_MAP            = 1,
    SEA_OF_TIME_ISLET_APOJII_ISLANDS_SHOPS = 2,
    SEA_OF_TIME_ISLET_ISLET_CAVE_HALLS     = 5,
};

// SceneIdIsletCaveHalls's doors and entrances: a door's one number names both
// ways.
enum
{
    ISLET_CAVE_HALLS_SEA_OF_TIME_ISLET    = 1,
    ISLET_CAVE_HALLS_ISLET_CAVE_CORRIDORS = 8,
};

// SceneIdIsletCaveCorridors's doors and entrances: a door's one number names
// both ways.
enum
{
    ISLET_CAVE_CORRIDORS_ISLET_CAVE_HALLS    = 1,
    ISLET_CAVE_CORRIDORS_ISLET_CAVE_SENTINEL = 10,
};

// SceneIdIsletCaveSentinel's doors and entrances: a door's one number names
// both ways.
enum
{
    ISLET_CAVE_SENTINEL_ISLET_CAVE_CORRIDORS = 1,
};

// SceneIdYallam's doors and entrances: a door's one number names both ways.
enum
{
    YALLAM_YALLAM_ROOMS_INN_SOUTHEAST = 1,
    YALLAM_YALLAM_ROOMS_INN_SOUTH     = 2,
    YALLAM_YALLAM_ROOMS_SHOPS_EAST    = 3,
    YALLAM_YALLAM_ROOMS_INN_WEST      = 4,
    YALLAM_YALLAM_ROOMS_SHOPS_NORTH   = 5,
    YALLAM_YALLAM_ROOMS_SHOPS_WEST    = 6,
    YALLAM_YALLAM_ROOMS_INN_NORTHEAST = 7,
    YALLAM_MIKASALLA_ROOMS_SANCTUM    = 8,
    YALLAM_YALLAM_CAVE_EAST           = 9,
    YALLAM_WORLD_MAP_SOUTH            = 10,
    YALLAM_WORLD_MAP_NORTH            = 11,
    YALLAM_YALLAM_CAVE_WEST           = 13,
};

// SceneIdYallamCave's doors and entrances: a door's one number names both ways.
enum
{
    YALLAM_CAVE_YALLAM_EAST = 6,
    YALLAM_CAVE_YALLAM_WEST = 7,
};

// SceneIdYallamRoomsInn's doors and entrances: a door's one number names both
// ways.
enum
{
    YALLAM_ROOMS_INN_YALLAM_SOUTHEAST = 1,
    YALLAM_ROOMS_INN_YALLAM_SOUTH     = 2,
    YALLAM_ROOMS_INN_YALLAM_NORTHEAST = 3,
    YALLAM_ROOMS_INN_YALLAM_WEST      = 4,
};

// SceneIdYallamRoomsShops's doors and entrances: a door's one number names both
// ways.
enum
{
    YALLAM_ROOMS_SHOPS_YALLAM_EAST  = 1,
    YALLAM_ROOMS_SHOPS_YALLAM_WEST  = 2,
    YALLAM_ROOMS_SHOPS_YALLAM_NORTH = 3,
};

// SceneIdTaopoSwampEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    TAOPO_SWAMP_ENTRANCE_WORLD_MAP             = 1,
    TAOPO_SWAMP_ENTRANCE_TAOPO_SWAMP_MUD_NORTH = 2,
    TAOPO_SWAMP_ENTRANCE_TAOPO_SWAMP_MUD_SOUTH = 3,
};

// SceneIdTaopoSwampMud's doors and entrances: a door's one number names both
// ways.
enum
{
    TAOPO_SWAMP_MUD_TAOPO_SWAMP_ENTRANCE_NORTH   = 1,
    TAOPO_SWAMP_MUD_TAOPO_SWAMP_ENTRANCE_SOUTH   = 2,
    TAOPO_SWAMP_MUD_TAOPO_SWAMP_TEAR_STONES_WEST = 3,
    TAOPO_SWAMP_MUD_TAOPO_SWAMP_POOL             = 4,
    TAOPO_SWAMP_MUD_TAOPO_SWAMP_TEAR_STONES_EAST = 5,
};

// SceneIdTaopoSwampTearStones's doors and entrances: a door's one number names
// both ways.
enum
{
    TAOPO_SWAMP_TEAR_STONES_TAOPO_SWAMP_MUD_WEST    = 3,
    TAOPO_SWAMP_TEAR_STONES_TAOPO_SWAMP_MUD_EAST    = 5,
    TAOPO_SWAMP_TEAR_STONES_TAOPO_SWAMP_VENTS_NORTH = 6,
    TAOPO_SWAMP_TEAR_STONES_TAOPO_SWAMP_VENTS_SOUTH = 7,
};

// SceneIdTaopoSwampFlower's doors and entrances: a door's one number names both
// ways.
enum
{
    TAOPO_SWAMP_FLOWER_TAOPO_SWAMP_VENTS_WEST_A         = 1,
    TAOPO_SWAMP_FLOWER_TAOPO_SWAMP_VENTS_EAST_A         = 2,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_WEST_B    = 10,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_WEST_C    = 11,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_SOUTHEAST = 12,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_B    = 13,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_C    = 14,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_D    = 15,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_E    = 16,
};

// SceneIdTaopoSwampVents's doors and entrances: a door's one number names both
// ways.
enum
{
    TAOPO_SWAMP_VENTS_TAOPO_SWAMP_FLOWER_WEST_A     = 1,
    TAOPO_SWAMP_VENTS_TAOPO_SWAMP_TEAR_STONES_NORTH = 2,
    TAOPO_SWAMP_VENTS_TAOPO_SWAMP_TEAR_STONES_SOUTH = 3,
    TAOPO_SWAMP_VENTS_TAOPO_SWAMP_FLOWER_EAST_A     = 4,
};

// SceneIdTaopoSwampVents's exits that no entrance shares a number with.
enum
{
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_WEST_B    = 10,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_WEST_C    = 11,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_SOUTHEAST = 12,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_B    = 13,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_C    = 14,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_D    = 15,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_E    = 16,
};

// SceneIdTaopoSwampPool's doors and entrances: a door's one number names both
// ways.
enum
{
    TAOPO_SWAMP_POOL_TAOPO_SWAMP_ICE_PILLAR = 1,
    TAOPO_SWAMP_POOL_TAOPO_SWAMP_MUD        = 4,
};

// SceneIdTaopoSwampIcePillar's doors and entrances: a door's one number names
// both ways.
enum
{
    TAOPO_SWAMP_ICE_PILLAR_TAOPO_SWAMP_POOL           = 1,
    TAOPO_SWAMP_ICE_PILLAR_TAOPO_SWAMP_ROPE_SOUTH     = 2,
    TAOPO_SWAMP_ICE_PILLAR_TAOPO_SWAMP_ROPE_NORTHWEST = 3,
};

// SceneIdTaopoSwampIcePillar's exits that no entrance shares a number with.
enum
{
    TAOPO_SWAMP_ICE_PILLAR_TO_TAOPO_SWAMP_ROPE_EAST_A = 10,
    TAOPO_SWAMP_ICE_PILLAR_TO_TAOPO_SWAMP_ROPE_EAST_B = 12,
};

// SceneIdTaopoSwampRope's doors and entrances: a door's one number names both
// ways.
enum
{
    TAOPO_SWAMP_ROPE_TAOPO_SWAMP_LAVA_STREAM          = 1,
    TAOPO_SWAMP_ROPE_TAOPO_SWAMP_ICE_PILLAR_SOUTH     = 2,
    TAOPO_SWAMP_ROPE_TAOPO_SWAMP_ICE_PILLAR_NORTHWEST = 3,
    TAOPO_SWAMP_ROPE_FROM_TAOPO_SWAMP_ICE_PILLAR_EAST = 9,
};

// SceneIdTaopoSwampLavaRocks's doors and entrances: a door's one number names
// both ways.
enum
{
    TAOPO_SWAMP_LAVA_ROCKS_TAOPO_SWAMP_LAVA_STREAM_EAST = 3,
    TAOPO_SWAMP_LAVA_ROCKS_TAOPO_SWAMP_LAVA_STREAM_WEST = 4,
};

// SceneIdTaopoSwampLavaStream's doors and entrances: a door's one number names
// both ways.
enum
{
    TAOPO_SWAMP_LAVA_STREAM_TAOPO_SWAMP_ROPE            = 1,
    TAOPO_SWAMP_LAVA_STREAM_TAOPO_SWAMP_STAR_DUST       = 2,
    TAOPO_SWAMP_LAVA_STREAM_TAOPO_SWAMP_LAVA_ROCKS_EAST = 3,
    TAOPO_SWAMP_LAVA_STREAM_TAOPO_SWAMP_LAVA_ROCKS_WEST = 4,
};

// SceneIdTaopoSwampStarDust's doors and entrances: a door's one number names
// both ways.
enum
{
    TAOPO_SWAMP_STAR_DUST_TAOPO_SWAMP_LAVA_STREAM = 2,
};

// SceneIdApojiiIslands's doors and entrances: a door's one number names both
// ways.
enum
{
    APOJII_ISLANDS_WORLD_MAP_A                    = 1,
    APOJII_ISLANDS_APOJII_ISLANDS_HAZE_NORTH      = 2,
    APOJII_ISLANDS_APOJII_ISLANDS_HAZE_SOUTH      = 3,
    APOJII_ISLANDS_APOJII_ISLANDS_SHOPS_SOUTHEAST = 4,
    APOJII_ISLANDS_APOJII_ISLANDS_SHOPS_SOUTHWEST = 5,
    APOJII_ISLANDS_APOJII_ISLANDS_SHOPS_EAST      = 6,
    APOJII_ISLANDS_APOJII_ISLANDS_SHOPS_WEST      = 7,
    APOJII_ISLANDS_APOJII_ISLANDS_SHOPS_NORTHWEST = 8,
    APOJII_ISLANDS_MIKASALLA_ROOMS_SANCTUM        = 9,
};

// SceneIdApojiiIslands's exits that no entrance shares a number with.
enum
{
    APOJII_ISLANDS_TO_WORLD_MAP_AQUA_ROCK = 77,
};

// SceneIdApojiiIslandsHaze's doors and entrances: a door's one number names
// both ways.
enum
{
    APOJII_ISLANDS_HAZE_APOJII_ISLANDS_NORTH          = 1,
    APOJII_ISLANDS_HAZE_APOJII_ISLANDS_SOUTH          = 2,
    APOJII_ISLANDS_HAZE_APOJII_ISLANDS_CAVE_SOUTHWEST = 3,
    APOJII_ISLANDS_HAZE_APOJII_ISLANDS_CAVE_SOUTHEAST = 4,
    APOJII_ISLANDS_HAZE_APOJII_ISLANDS_CAVE_NORTH     = 5,
};

// SceneIdApojiiIslandsShops's doors and entrances: a door's one number names
// both ways.
enum
{
    APOJII_ISLANDS_SHOPS_APOJII_ISLANDS_SOUTHEAST = 1,
    APOJII_ISLANDS_SHOPS_APOJII_ISLANDS_SOUTHWEST = 2,
    APOJII_ISLANDS_SHOPS_APOJII_ISLANDS_EAST      = 3,
    APOJII_ISLANDS_SHOPS_APOJII_ISLANDS_WEST      = 4,
    APOJII_ISLANDS_SHOPS_APOJII_ISLANDS_NORTHWEST = 5,
    APOJII_ISLANDS_SHOPS_SEA_OF_TIME_ISLET        = 6,
};

// SceneIdApojiiIslandsCave's doors and entrances: a door's one number names
// both ways.
enum
{
    APOJII_ISLANDS_CAVE_APOJII_ISLANDS_HAZE_SOUTHWEST = 3,
    APOJII_ISLANDS_CAVE_APOJII_ISLANDS_HAZE_SOUTHEAST = 4,
    APOJII_ISLANDS_CAVE_APOJII_ISLANDS_HAZE_NORTH     = 5,
};

// SceneIdAquaRockEntrance's doors and entrances: a door's one number names both
// ways.
enum
{
    AQUA_ROCK_ENTRANCE_WORLD_MAP_SOUTH             = 1,
    AQUA_ROCK_ENTRANCE_AQUA_ROCK_SUMMIT_A          = 2,
    AQUA_ROCK_ENTRANCE_AQUA_ROCK_SUMMIT_B          = 3,
    AQUA_ROCK_ENTRANCE_AQUA_ROCK_INSIDE_LOWER_EXIT = 4,
    AQUA_ROCK_ENTRANCE_FROM_WORLD_MAP_NORTH        = 5,
    AQUA_ROCK_ENTRANCE_FROM_AQUA_ROCK_SUMMIT_D     = 7,
};

// SceneIdAquaRockEntrance's exits that no entrance shares a number with.
enum
{
    AQUA_ROCK_ENTRANCE_TO_AQUA_ROCK_SUMMIT_C = 6,
    AQUA_ROCK_ENTRANCE_TO_APOJII_ISLANDS     = 77,
};

// SceneIdAquaRockSummit's doors and entrances: a door's one number names both
// ways.
enum
{
    AQUA_ROCK_SUMMIT_AQUA_ROCK_INSIDE_ENTRANCE = 1,
    AQUA_ROCK_SUMMIT_AQUA_ROCK_ENTRANCE_A      = 2,
    AQUA_ROCK_SUMMIT_AQUA_ROCK_ENTRANCE_B      = 3,
    AQUA_ROCK_SUMMIT_FROM_AQUA_ROCK_ENTRANCE_C = 6,
};

// SceneIdAquaRockSummit's exits that no entrance shares a number with.
enum
{
    AQUA_ROCK_SUMMIT_TO_AQUA_ROCK_ENTRANCE_D = 7,
};

// SceneIdAquaRockInsideFloodedHall's doors and entrances: a door's one number
// names both ways.
enum
{
    AQUA_ROCK_INSIDE_FLOODED_HALL_AQUA_ROCK_INSIDE_TIGHTROPE      = 1,
    AQUA_ROCK_INSIDE_FLOODED_HALL_AQUA_ROCK_INSIDE_LOWER_EXIT     = 10,
    AQUA_ROCK_INSIDE_FLOODED_HALL_AQUA_ROCK_INSIDE_AQUARIUS_STONE = 11,
};

// SceneIdAquaRockInsideSteam's doors and entrances: a door's one number names
// both ways.
enum
{
    AQUA_ROCK_INSIDE_STEAM_AQUA_ROCK_INSIDE_PSYNERGY_STONE         = 1,
    AQUA_ROCK_INSIDE_STEAM_AQUA_ROCK_INSIDE_TIGHTROPE              = 4,
    AQUA_ROCK_INSIDE_STEAM_AQUA_ROCK_INSIDE_AQUARIUS_STONE_NORTH_A = 5,
    AQUA_ROCK_INSIDE_STEAM_AQUA_ROCK_INSIDE_AQUARIUS_STONE_NORTH_B = 6,
    AQUA_ROCK_INSIDE_STEAM_AQUA_ROCK_INSIDE_AQUARIUS_STONE_SOUTH   = 9,
};

// SceneIdAquaRockInsideAquariusStone's doors and entrances: a door's one number
// names both ways.
enum
{
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_AQUA_ROCK_INSIDE_FLOODED_HALL    = 1,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_AQUA_ROCK_INSIDE_STEAM_NORTH_A   = 2,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_AQUA_ROCK_INSIDE_PARCH_TABLET    = 3,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_AQUA_ROCK_INSIDE_LOWER_EXIT_WEST = 4,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_AQUA_ROCK_INSIDE_LOWER_EXIT_EAST = 5,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_AQUA_ROCK_INSIDE_STEAM_SOUTH     = 6,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_AQUA_ROCK_INSIDE_PSYNERGY_STONE  = 7,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_AQUA_ROCK_INSIDE_STEAM_NORTH_B   = 8,
};

// SceneIdAquaRockInsideLowerExit's doors and entrances: a door's one number
// names both ways.
enum
{
    AQUA_ROCK_INSIDE_LOWER_EXIT_AQUA_ROCK_ENTRANCE                   = 1,
    AQUA_ROCK_INSIDE_LOWER_EXIT_AQUA_ROCK_INSIDE_FLOODED_HALL        = 2,
    AQUA_ROCK_INSIDE_LOWER_EXIT_AQUA_ROCK_INSIDE_WATERFALL           = 3,
    AQUA_ROCK_INSIDE_LOWER_EXIT_AQUA_ROCK_INSIDE_AQUARIUS_STONE_WEST = 4,
    AQUA_ROCK_INSIDE_LOWER_EXIT_AQUA_ROCK_INSIDE_AQUARIUS_STONE_EAST = 5,
    AQUA_ROCK_INSIDE_LOWER_EXIT_AQUA_ROCK_INSIDE_VENTS               = 6,
    AQUA_ROCK_INSIDE_LOWER_EXIT_AQUA_ROCK_INSIDE_TIGHTROPE           = 9,
};

// SceneIdAquaRockInsideVents's doors and entrances: a door's one number names
// both ways.
enum
{
    AQUA_ROCK_INSIDE_VENTS_AQUA_ROCK_INSIDE_ENTRANCE_NORTHWEST = 1,
    AQUA_ROCK_INSIDE_VENTS_AQUA_ROCK_INSIDE_ENTRANCE_NORTH     = 2,
    AQUA_ROCK_INSIDE_VENTS_AQUA_ROCK_INSIDE_ENTRANCE_EAST      = 3,
    AQUA_ROCK_INSIDE_VENTS_AQUA_ROCK_INSIDE_LOWER_EXIT         = 6,
    AQUA_ROCK_INSIDE_VENTS_AQUA_ROCK_INSIDE_ENTRANCE_SOUTH     = 7,
};

// SceneIdAquaRockInsideEntrance's doors and entrances: a door's one number
// names both ways.
enum
{
    AQUA_ROCK_INSIDE_ENTRANCE_AQUA_ROCK_INSIDE_VENTS_NORTHWEST = 1,
    AQUA_ROCK_INSIDE_ENTRANCE_AQUA_ROCK_INSIDE_VENTS_NORTH     = 2,
    AQUA_ROCK_INSIDE_ENTRANCE_AQUA_ROCK_INSIDE_VENTS_EAST      = 3,
    AQUA_ROCK_INSIDE_ENTRANCE_AQUA_ROCK_INSIDE_VENTS_SOUTH     = 12,
    AQUA_ROCK_INSIDE_ENTRANCE_AQUA_ROCK_SUMMIT                 = 13,
};

// SceneIdAquaRockInsidePsynergyStone's doors and entrances: a door's one number
// names both ways.
enum
{
    AQUA_ROCK_INSIDE_PSYNERGY_STONE_AQUA_ROCK_INSIDE_STEAM          = 1,
    AQUA_ROCK_INSIDE_PSYNERGY_STONE_AQUA_ROCK_INSIDE_TIGHTROPE_EAST = 2,
    AQUA_ROCK_INSIDE_PSYNERGY_STONE_AQUA_ROCK_INSIDE_TIGHTROPE_WEST = 3,
    AQUA_ROCK_INSIDE_PSYNERGY_STONE_AQUA_ROCK_INSIDE_AQUARIUS_STONE = 4,
};

// SceneIdAquaRockInsideTightrope's doors and entrances: a door's one number
// names both ways.
enum
{
    AQUA_ROCK_INSIDE_TIGHTROPE_AQUA_ROCK_INSIDE_FLOODED_HALL        = 1,
    AQUA_ROCK_INSIDE_TIGHTROPE_AQUA_ROCK_INSIDE_PSYNERGY_STONE_WEST = 2,
    AQUA_ROCK_INSIDE_TIGHTROPE_AQUA_ROCK_INSIDE_PSYNERGY_STONE_EAST = 3,
    AQUA_ROCK_INSIDE_TIGHTROPE_AQUA_ROCK_INSIDE_LOWER_EXIT          = 4,
    AQUA_ROCK_INSIDE_TIGHTROPE_AQUA_ROCK_INSIDE_STEAM               = 5,
    AQUA_ROCK_INSIDE_TIGHTROPE_AQUA_ROCK_INSIDE_WATERFALL_EAST      = 6,
    AQUA_ROCK_INSIDE_TIGHTROPE_AQUA_ROCK_INSIDE_WATERFALL_NORTHEAST = 7,
    AQUA_ROCK_INSIDE_TIGHTROPE_AQUA_ROCK_INSIDE_WATERFALL_WEST      = 8,
};

// SceneIdAquaRockInsideWaterfall's doors and entrances: a door's one number
// names both ways.
enum
{
    AQUA_ROCK_INSIDE_WATERFALL_AQUA_ROCK_INSIDE_TIGHTROPE_WEST      = 1,
    AQUA_ROCK_INSIDE_WATERFALL_AQUA_ROCK_INSIDE_LOWER_EXIT          = 2,
    AQUA_ROCK_INSIDE_WATERFALL_AQUA_ROCK_INSIDE_TIGHTROPE_NORTHEAST = 3,
    AQUA_ROCK_INSIDE_WATERFALL_AQUA_ROCK_INSIDE_TIGHTROPE_EAST      = 4,
};

// SceneIdAquaRockInsideParchTablet's doors and entrances: a door's one number
// names both ways.
enum
{
    AQUA_ROCK_INSIDE_PARCH_TABLET_AQUA_ROCK_INSIDE_AQUARIUS_STONE = 1,
};

// SceneIdIzumoRooms's doors and entrances: a door's one number names both ways.
enum
{
    IZUMO_ROOMS_IZUMO_SOUTHEAST_A = 1,
    IZUMO_ROOMS_IZUMO_SOUTHEAST_B = 2,
    IZUMO_ROOMS_IZUMO_SOUTHWEST   = 3,
    IZUMO_ROOMS_IZUMO_SOUTH       = 4,
    IZUMO_ROOMS_IZUMO_NORTHWEST   = 5,
    IZUMO_ROOMS_IZUMO_NORTHEAST   = 6,
    IZUMO_ROOMS_IZUMO_NORTH       = 7,
};

// SceneIdIzumo's doors and entrances: a door's one number names both ways.
enum
{
    IZUMO_WORLD_MAP               = 1,
    IZUMO_IZUMO_ROOMS_SOUTHEAST_A = 2,
    IZUMO_IZUMO_ROOMS_SOUTHEAST_B = 3,
    IZUMO_IZUMO_ROOMS_SOUTHWEST   = 4,
    IZUMO_IZUMO_ROOMS_SOUTH       = 5,
    IZUMO_IZUMO_ROOMS_NORTHWEST   = 6,
    IZUMO_IZUMO_ROOMS_NORTHEAST   = 7,
    IZUMO_IZUMO_ROOMS_NORTH       = 8,
    IZUMO_IZUMO_RUINS_UPPER       = 10,
};

// SceneIdIzumoRuinsUpper's doors and entrances: a door's one number names both
// ways.
enum
{
    IZUMO_RUINS_UPPER_IZUMO             = 1,
    IZUMO_RUINS_UPPER_IZUMO_RUINS_LOWER = 4,
};

// SceneIdIzumoRuinsLower's doors and entrances: a door's one number names both
// ways.
enum
{
    IZUMO_RUINS_LOWER_IZUMO_RUINS_UPPER = 1,
};

// SceneIdGaiaRockEntrance's doors and entrances: a door's one number names both
// ways.
enum
{
    GAIA_ROCK_ENTRANCE_GAIA_ROCK_CLIFFS          = 1,
    GAIA_ROCK_ENTRANCE_GAIA_ROCK_INSIDE_ENTRANCE = 4,
    GAIA_ROCK_ENTRANCE_WORLD_MAP                 = 5,
};

// SceneIdGaiaRockCliffs's doors and entrances: a door's one number names both
// ways.
enum
{
    GAIA_ROCK_CLIFFS_GAIA_ROCK_ENTRANCE     = 1,
    GAIA_ROCK_CLIFFS_GAIA_ROCK_DANCING_IDOL = 4,
};

// SceneIdGaiaRockDancingIdol's doors and entrances: a door's one number names
// both ways.
enum
{
    GAIA_ROCK_DANCING_IDOL_GAIA_ROCK_CLIFFS = 1,
};

// SceneIdGaiaRockInsideMaze's doors and entrances: a door's one number names
// both ways.
enum
{
    GAIA_ROCK_INSIDE_MAZE_FROM_GAIA_ROCK_INSIDE_ENTRANCE_A    = 1,
    GAIA_ROCK_INSIDE_MAZE_GAIA_ROCK_INSIDE_ENTRANCE_B         = 9,
    GAIA_ROCK_INSIDE_MAZE_FROM_GAIA_ROCK_INSIDE_TWIN_ALTARS_A = 20,
};

// SceneIdGaiaRockInsideMaze's exits that no entrance shares a number with.
enum
{
    GAIA_ROCK_INSIDE_MAZE_TO_GAIA_ROCK_INSIDE_COBWEB        = 21,
    GAIA_ROCK_INSIDE_MAZE_TO_GAIA_ROCK_INSIDE_TWIN_ALTARS_B = 22,
    GAIA_ROCK_INSIDE_MAZE_TO_GAIA_ROCK_INSIDE_TWIN_ALTARS_C = 23,
    GAIA_ROCK_INSIDE_MAZE_TO_GAIA_ROCK_INSIDE_TWIN_ALTARS_D = 24,
    GAIA_ROCK_INSIDE_MAZE_TO_GAIA_ROCK_INSIDE_ENTRANCE_C    = 250,
};

// SceneIdGaiaRockInsideEntrance's doors and entrances: a door's one number
// names both ways.
enum
{
    GAIA_ROCK_INSIDE_ENTRANCE_GAIA_ROCK_ENTRANCE              = 1,
    GAIA_ROCK_INSIDE_ENTRANCE_GAIA_ROCK_INSIDE_MAZE           = 4,
    GAIA_ROCK_INSIDE_ENTRANCE_GAIA_ROCK_INSIDE_PLATFORMS_WEST = 7,
    GAIA_ROCK_INSIDE_ENTRANCE_GAIA_ROCK_INSIDE_PLATFORMS_EAST = 10,
};

// SceneIdGaiaRockInsideTwinAltars's doors and entrances: a door's one number
// names both ways.
enum
{
    GAIA_ROCK_INSIDE_TWIN_ALTARS_GAIA_ROCK_INSIDE_PLATFORMS               = 1,
    GAIA_ROCK_INSIDE_TWIN_ALTARS_GAIA_ROCK_INSIDE_COBWEB_NORTHWEST        = 2,
    GAIA_ROCK_INSIDE_TWIN_ALTARS_GAIA_ROCK_INSIDE_COBWEB_SOUTHEAST_A      = 3,
    GAIA_ROCK_INSIDE_TWIN_ALTARS_FROM_GAIA_ROCK_INSIDE_COBWEB_SOUTHEAST_B = 6,
};

// SceneIdGaiaRockInsideTwinAltars's exits that no entrance shares a number
// with.
enum
{
    GAIA_ROCK_INSIDE_TWIN_ALTARS_TO_GAIA_ROCK_INSIDE_MAZE = 20,
};

// SceneIdGaiaRockInsidePlatforms's doors and entrances: a door's one number
// names both ways.
enum
{
    GAIA_ROCK_INSIDE_PLATFORMS_GAIA_ROCK_INSIDE_ENTRANCE_EAST_A = 1,
    GAIA_ROCK_INSIDE_PLATFORMS_GAIA_ROCK_INSIDE_ENTRANCE_EAST_B = 2,
    GAIA_ROCK_INSIDE_PLATFORMS_GAIA_ROCK_INSIDE_TWIN_ALTARS     = 3,
};

// SceneIdGaiaRockInsideCobweb's doors and entrances: a door's one number names
// both ways.
enum
{
    GAIA_ROCK_INSIDE_COBWEB_FROM_GAIA_ROCK_INSIDE_MAZE_A                    = 4,
    GAIA_ROCK_INSIDE_COBWEB_FROM_GAIA_ROCK_INSIDE_TWIN_ALTARS_SOUTHEAST_A_A = 6,
    GAIA_ROCK_INSIDE_COBWEB_GAIA_ROCK_INSIDE_TWIN_ALTARS_NORTHWEST          = 7,
};

// SceneIdGaiaRockInsideCobweb's exits that no entrance shares a number with.
enum
{
    GAIA_ROCK_INSIDE_COBWEB_TO_GAIA_ROCK_INSIDE_TWIN_ALTARS_SOUTHEAST_A_B = 8,
    GAIA_ROCK_INSIDE_COBWEB_TO_GAIA_ROCK_INSIDE_TWIN_ALTARS_SOUTHEAST_B   = 9,
    GAIA_ROCK_INSIDE_COBWEB_TO_GAIA_ROCK_INSIDE_MAZE_B                    = 20,
};

// SceneIdChampa's doors and entrances: a door's one number names both ways.
enum
{
    CHAMPA_CHAMPA_ROOMS_SOUTHWEST_A  = 1,
    CHAMPA_CHAMPA_ROOMS_SOUTHWEST_B  = 2,
    CHAMPA_CHAMPA_ROOMS_NORTH        = 3,
    CHAMPA_CHAMPA_ROOMS_WEST         = 4,
    CHAMPA_CHAMPA_ROOMS_NORTHEAST    = 5,
    CHAMPA_CHAMPA_ROOMS_EAST         = 6,
    CHAMPA_CHAMPA_SANCTUM            = 7,
    CHAMPA_CHAMPA_CLIFF_CAVES_LOWER  = 8,
    CHAMPA_WORLD_MAP                 = 9,
    CHAMPA_CHAMPA_CLIFF_CAVES_MIDDLE = 10,
    CHAMPA_CHAMPA_CLIFF_CAVES_UPPER  = 11,
};

// SceneIdChampaRooms's doors and entrances: a door's one number names both
// ways.
enum
{
    CHAMPA_ROOMS_CHAMPA_SOUTHWEST_A     = 1,
    CHAMPA_ROOMS_CHAMPA_SOUTHWEST_B     = 2,
    CHAMPA_ROOMS_CHAMPA_NORTH           = 3,
    CHAMPA_ROOMS_CHAMPA_WEST            = 4,
    CHAMPA_ROOMS_CHAMPA_NORTHEAST       = 5,
    CHAMPA_ROOMS_CHAMPA_EAST            = 6,
    CHAMPA_ROOMS_SOUTHEAST_ANGARA_ISLET = 8,
    CHAMPA_ROOMS_WEST_INDRA_ISLET       = 9,
};

// SceneIdChampaSanctum's doors and entrances: a door's one number names both
// ways.
enum
{
    CHAMPA_SANCTUM_CHAMPA = 1,
};

// SceneIdChampaCliffCavesLower's doors and entrances: a door's one number names
// both ways.
enum
{
    CHAMPA_CLIFF_CAVES_LOWER_CHAMPA                    = 1,
    CHAMPA_CLIFF_CAVES_LOWER_CHAMPA_CLIFF_CAVES_MIDDLE = 2,
};

// SceneIdChampaCliffCavesMiddle's doors and entrances: a door's one number
// names both ways.
enum
{
    CHAMPA_CLIFF_CAVES_MIDDLE_CHAMPA                   = 7,
    CHAMPA_CLIFF_CAVES_MIDDLE_CHAMPA_CLIFF_CAVES_LOWER = 12,
    CHAMPA_CLIFF_CAVES_MIDDLE_CHAMPA_CLIFF_CAVES_UPPER = 13,
};

// SceneIdChampaCliffCavesUpper's doors and entrances: a door's one number names
// both ways.
enum
{
    CHAMPA_CLIFF_CAVES_UPPER_CHAMPA_CLIFF_CAVES_MIDDLE = 14,
    CHAMPA_CLIFF_CAVES_UPPER_CHAMPA                    = 19,
    CHAMPA_CLIFF_CAVES_UPPER_CHAMPA_CLIFF_CAVES_FORGE  = 20,
};

// SceneIdChampaCliffCavesForge's doors and entrances: a door's one number names
// both ways.
enum
{
    CHAMPA_CLIFF_CAVES_FORGE_CHAMPA_CLIFF_CAVES_UPPER = 21,
};

// SceneIdAnkohlRuinsFirstFloor's doors and entrances: a door's one number names
// both ways.
enum
{
    ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_ENTRANCE               = 1,
    ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_SOUTHWEST = 7,
    ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SAND_ROOMS             = 16,
    ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR            = 19,
    ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_EAST      = 32,
    ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_WEST      = 33,
};

// SceneIdAnkohlRuinsSecondFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FIRST_FLOOR_SOUTHWEST = 1,
    ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FIRST_FLOOR_WEST      = 2,
    ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FIRST_FLOOR_EAST      = 3,
    ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_SAND_ROOMS            = 4,
    ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_EAST      = 6,
    ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_SOUTHWEST = 7,
    ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_WEST      = 10,
    ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_WEST     = 18,
    ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_EAST     = 19,
};

// SceneIdAnkohlRuinsThirdFloor's doors and entrances: a door's one number names
// both ways.
enum
{
    ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_NORTH     = 1,
    ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH     = 2,
    ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_WEST      = 3,
    ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_SOUTHWEST = 4,
    ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SAND_ROOMS             = 7,
    ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_EAST      = 9,
    ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_WEST      = 11,
    ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_EAST      = 12,
};

// SceneIdAnkohlRuinsFourthFloor's doors and entrances: a door's one number
// names both ways.
enum
{
    ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_NORTH          = 1,
    ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_NORTH_A        = 2,
    ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_NORTH_B        = 4,
    ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_WEST           = 5,
    ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_EAST           = 6,
    ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SAND_ROOMS_NORTH           = 7,
    ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_SOUTH          = 9,
    ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_EAST          = 10,
    ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SAND_ROOMS_SOUTH           = 12,
    ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_WEST          = 13,
    ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_A        = 15,
    ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_B        = 16,
    ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_FIFTH_FLOOR_SOUTHWEST = 17,
    ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_C        = 20,
};

// SceneIdAnkohlRuinsFifthFloor's doors and entrances: a door's one number names
// both ways.
enum
{
    ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_B = 3,
    ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_A = 4,
    ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_NORTH_B = 7,
    ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_NORTH_A = 8,
    ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_SAND_ROOMS           = 9,
    ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_LEFT_PRONG           = 12,
    ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FIRST_FLOOR          = 26,
};

// SceneIdAnkohlRuinsFifthFloor's exits that no entrance shares a number with.
enum
{
    ANKOHL_RUINS_FIFTH_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_SOUTHWEST = 13,
    ANKOHL_RUINS_FIFTH_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_C   = 20,
};

// SceneIdAnkohlRuinsSandRooms's doors and entrances: a door's one number names
// both ways.
enum
{
    ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_THIRD_FLOOR        = 1,
    ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FIFTH_FLOOR        = 2,
    ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH = 3,
    ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FOURTH_FLOOR_NORTH = 4,
    ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FIRST_FLOOR        = 23,
    ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_SECOND_FLOOR       = 28,
};

// SceneIdAnkohlRuinsEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    ANKOHL_RUINS_ENTRANCE_WORLD_MAP                = 1,
    ANKOHL_RUINS_ENTRANCE_ANKOHL_RUINS_FIRST_FLOOR = 2,
};

// SceneIdAnkohlRuinsLeftProng's doors and entrances: a door's one number names
// both ways.
enum
{
    ANKOHL_RUINS_LEFT_PRONG_ANKOHL_RUINS_FIFTH_FLOOR = 1,
};

// SceneIdSeaOfTimeSwirls's doors and entrances: a door's one number names both
// ways.
enum
{
    SEA_OF_TIME_SWIRLS_WORLD_MAP            = 1,
    SEA_OF_TIME_SWIRLS_SEA_OF_TIME_POSEIDON = 2,
};

// SceneIdSeaOfTimeSwirls's exits that no entrance shares a number with.
enum
{
    SEA_OF_TIME_SWIRLS_TO_SEA_OF_TIME_SWIRLS =
        3, // Unused: no cue or script of the great sea requests it. Back to the
           // sea's own start, where the ship sails in from the world map.
    SEA_OF_TIME_SWIRLS_TO_LEMURIAN_SHIP_TILLER = 4,
};

// SceneIdSeaOfTimePoseidon's doors and entrances: a door's one number names
// both ways.
enum
{
    SEA_OF_TIME_POSEIDON_SEA_OF_TIME_SWIRLS   = 1,
    SEA_OF_TIME_POSEIDON_WORLD_MAP_NORTH      = 3,
    SEA_OF_TIME_POSEIDON_FROM_WORLD_MAP_SOUTH = 5,
};

// SceneIdSeaOfTimePoseidon's exits that no entrance shares a number with.
enum
{
    SEA_OF_TIME_POSEIDON_TO_WORLD_MAP_NORTHEAST = 4,
};

// SceneIdLemuriaEntrance's doors and entrances: a door's one number names both
// ways.
enum
{
    LEMURIA_ENTRANCE_WORLD_MAP          = 1,
    LEMURIA_ENTRANCE_LEMURIA_DOCK_NORTH = 3,
    LEMURIA_ENTRANCE_LEMURIA_DOCK_SOUTH = 5,
};

// SceneIdLemuriaDock's doors and entrances: a door's one number names both
// ways.
enum
{
    LEMURIA_DOCK_FROM_LEMURIA_ENTRANCE  = 1,
    LEMURIA_DOCK_ANCIENT_LEMURIA_EAST_A = 2,
    LEMURIA_DOCK_LEMURIAN_SHIP_CABINS   = 3,
};

// SceneIdLemuriaDock's exits that no entrance shares a number with.
enum
{
    LEMURIA_DOCK_TO_LEMURIA_ENTRANCE_NORTH = 1,
};

// SceneIdAncientLemuria's doors and entrances: a door's one number names both
// ways.
enum
{
    ANCIENT_LEMURIA_LEMURIA_DOCK_EAST_A      = 2,
    ANCIENT_LEMURIA_LEMURIA                  = 3,
    ANCIENT_LEMURIA_FROM_LEMURIA_DOCK_EAST_B = 5,
};

// SceneIdLemuria's doors and entrances: a door's one number names both ways.
enum
{
    LEMURIA_LEMURIA_ROOMS_WEST_A     = 1,
    LEMURIA_LEMURIA_ROOMS_WEST_B     = 2,
    LEMURIA_LEMURIA_ROOMS_WEST_C     = 3,
    LEMURIA_ANCIENT_LEMURIA          = 4,
    LEMURIA_LEMURIA_SPRING           = 5,
    LEMURIA_LEMURIA_PALACE_NORTHEAST = 10,
    LEMURIA_LEMURIA_PALACE_SOUTH     = 11,
    LEMURIA_LEMURIA_ROOMS_EAST_A     = 12,
    LEMURIA_LEMURIA_ROOMS_EAST_B     = 15,
    LEMURIA_LEMURIA_ROOMS_EAST_C     = 16,
    LEMURIA_LEMURIA_PALACE_NORTH     = 17,
};

// SceneIdLemuriaRooms's doors and entrances: a door's one number names both
// ways.
enum
{
    LEMURIA_ROOMS_LEMURIA_WEST_A = 1,
    LEMURIA_ROOMS_LEMURIA_WEST_B = 2,
    LEMURIA_ROOMS_LEMURIA_WEST_C = 3,
    LEMURIA_ROOMS_LEMURIA_EAST_A = 12,
    LEMURIA_ROOMS_LEMURIA_EAST_B = 15,
    LEMURIA_ROOMS_LEMURIA_EAST_C = 16,
};

// SceneIdLemuriaPalace's doors and entrances: a door's one number names both
// ways.
enum
{
    LEMURIA_PALACE_LEMURIA_SOUTH     = 1,
    LEMURIA_PALACE_LEMURIA_NORTHEAST = 10,
    LEMURIA_PALACE_LEMURIA_NORTH     = 17,
};

// SceneIdLemuriaSpring's doors and entrances: a door's one number names both
// ways.
enum
{
    LEMURIA_SPRING_LEMURIA = 1,
};

// SceneIdTundariaTowerEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    TUNDARIA_TOWER_ENTRANCE_WORLD_MAP                   = 1,
    TUNDARIA_TOWER_ENTRANCE_TUNDARIA_TOWER_CENTER_PRONG = 2,
};

// SceneIdTundariaTowerCenterProng's doors and entrances: a door's one number
// names both ways.
enum
{
    TUNDARIA_TOWER_CENTER_PRONG_TUNDARIA_TOWER_ENTRANCE      = 1,
    TUNDARIA_TOWER_CENTER_PRONG_TUNDARIA_TOWER_PILLARS_SOUTH = 5,
    TUNDARIA_TOWER_CENTER_PRONG_TUNDARIA_TOWER_BLACK_ICE     = 10,
    TUNDARIA_TOWER_CENTER_PRONG_TUNDARIA_TOWER_PILLARS_NORTH = 12,
};

// SceneIdTundariaTowerBlackIce's doors and entrances: a door's one number names
// both ways.
enum
{
    TUNDARIA_TOWER_BLACK_ICE_TUNDARIA_TOWER_REFLUX       = 5,
    TUNDARIA_TOWER_BLACK_ICE_TUNDARIA_TOWER_CENTER_PRONG = 9,
};

// SceneIdTundariaTowerReflux's doors and entrances: a door's one number names
// both ways.
enum
{
    TUNDARIA_TOWER_REFLUX_TUNDARIA_TOWER_ICE_COLUMNS_NORTHWEST  = 1,
    TUNDARIA_TOWER_REFLUX_TUNDARIA_TOWER_BLACK_ICE              = 2,
    TUNDARIA_TOWER_REFLUX_TUNDARIA_TOWER_ICE_COLUMNS_NORTHEAST  = 3,
    TUNDARIA_TOWER_REFLUX_TUNDARIA_TOWER_ICE_COLUMNS_NORTH      = 4,
    TUNDARIA_TOWER_REFLUX_FROM_TUNDARIA_TOWER_ICE_COLUMNS_SOUTH = 7,
};

// SceneIdTundariaTowerIceColumns's doors and entrances: a door's one number
// names both ways.
enum
{
    TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_REFLUX_NORTHWEST  = 2,
    TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_REFLUX_NORTH      = 5,
    TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_REFLUX_NORTHEAST  = 6,
    TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_PILLARS_NORTH     = 7,
    TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_PILLARS_SOUTHWEST = 9,
    TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_PILLARS_SOUTH     = 10,
};

// SceneIdTundariaTowerIceColumns's exits that no entrance shares a number with.
enum
{
    TUNDARIA_TOWER_ICE_COLUMNS_TO_TUNDARIA_TOWER_REFLUX_SOUTH = 11,
};

// SceneIdTundariaTowerPillars's doors and entrances: a door's one number names
// both ways.
enum
{
    TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_ICE_COLUMNS_NORTH     = 1,
    TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_ICE_COLUMNS_SOUTHWEST = 2,
    TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_BURST_BROOCH_SOUTH    = 3,
    TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_CENTER_PRONG_NORTH    = 4,
    TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_CENTER_PRONG_SOUTH    = 5,
    TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_BURST_BROOCH_NORTH    = 6,
    TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_ICE_COLUMNS_SOUTH     = 9,
};

// SceneIdTundariaTowerBurstBrooch's doors and entrances: a door's one number
// names both ways.
enum
{
    TUNDARIA_TOWER_BURST_BROOCH_TUNDARIA_TOWER_PILLARS_NORTH = 1,
    TUNDARIA_TOWER_BURST_BROOCH_TUNDARIA_TOWER_PILLARS_SOUTH = 2,
};

// SceneIdGondowanSettlement's doors and entrances: a door's one number names
// both ways.
enum
{
    GONDOWAN_SETTLEMENT_WORLD_MAP                        = 1,
    GONDOWAN_SETTLEMENT_GONDOWAN_SETTLEMENT_HOUSES_NORTH = 2,
    GONDOWAN_SETTLEMENT_GONDOWAN_SETTLEMENT_CAVE_A       = 3,
};

// SceneIdGondowanSettlement's exits that no entrance shares a number with.
enum
{
    GONDOWAN_SETTLEMENT_TO_GONDOWAN_SETTLEMENT_CAVE_B = 4,
};

// SceneIdGondowanSettlementHouses's doors and entrances: a door's one number
// names both ways.
enum
{
    GONDOWAN_SETTLEMENT_HOUSES_FROM_GONDOWAN_SETTLEMENT_SOUTH = 11,
};

// SceneIdGondowanSettlementHouses's exits that no entrance shares a number
// with.
enum
{
    GONDOWAN_SETTLEMENT_HOUSES_TO_GONDOWAN_SETTLEMENT_NORTH = 1,
};

// SceneIdGondowanSettlementCave's doors and entrances: a door's one number
// names both ways.
enum
{
    GONDOWAN_SETTLEMENT_CAVE_GONDOWAN_SETTLEMENT = 1,
};

// SceneIdGondowanSettlementCave's exits that no entrance shares a number with.
enum
{
    GONDOWAN_SETTLEMENT_CAVE_TO_HESPERIA_SETTLEMENT = 2,
};

// SceneIdHesperiaSettlement's doors and entrances: a door's one number names
// both ways.
enum
{
    HESPERIA_SETTLEMENT_WORLD_MAP                          = 1,
    HESPERIA_SETTLEMENT_HESPERIA_SETTLEMENT_HOUSES_NORTH   = 2,
    HESPERIA_SETTLEMENT_HESPERIA_SETTLEMENT_HOUSES_SOUTH_A = 3,
    HESPERIA_SETTLEMENT_FROM_CAVES                         = 4,
};

// SceneIdHesperiaSettlement's exits that no entrance shares a number with.
enum
{
    HESPERIA_SETTLEMENT_TO_HESPERIA_SETTLEMENT_HOUSES_SOUTH_B = 4,
    HESPERIA_SETTLEMENT_TO_HESPERIA_SETTLEMENT_HOUSES_SOUTH_C = 5,
    HESPERIA_SETTLEMENT_TO_HESPERIA_SETTLEMENT_CAVE           = 6,
};

// SceneIdHesperiaSettlementHouses's doors and entrances: a door's one number
// names both ways.
enum
{
    HESPERIA_SETTLEMENT_HOUSES_HESPERIA_SETTLEMENT_NORTH = 11,
    HESPERIA_SETTLEMENT_HOUSES_HESPERIA_SETTLEMENT_SOUTH = 14,
};

// SceneIdHesperiaSettlementCave's doors and entrances: a door's one number
// names both ways.
enum
{
    HESPERIA_SETTLEMENT_CAVE_HESPERIA_SETTLEMENT = 2,
};

// SceneIdKaltIsland's doors and entrances: a door's one number names both ways.
enum
{
    KALT_ISLAND_WORLD_MAP          = 1,
    KALT_ISLAND_KALT_ISLAND_HOUSES = 2,
};

// SceneIdKaltIslandHouses's doors and entrances: a door's one number names both
// ways.
enum
{
    KALT_ISLAND_HOUSES_KALT_ISLAND = 1,
};

// SceneIdSouthwestAttekaIslet's doors and entrances: a door's one number names
// both ways.
enum
{
    SOUTHWEST_ATTEKA_ISLET_WORLD_MAP                           = 1,
    SOUTHWEST_ATTEKA_ISLET_SOUTHWEST_ATTEKA_ISLET_HOUSES_NORTH = 2,
};

// SceneIdSouthwestAttekaIsletHouses's doors and entrances: a door's one number
// names both ways.
enum
{
    SOUTHWEST_ATTEKA_ISLET_HOUSES_FROM_SOUTHWEST_ATTEKA_ISLET_SOUTH = 11,
};

// SceneIdSouthwestAttekaIsletHouses's exits that no entrance shares a number
// with.
enum
{
    SOUTHWEST_ATTEKA_ISLET_HOUSES_TO_SOUTHWEST_ATTEKA_ISLET_NORTH = 1,
};

// SceneIdMagmaRockEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    MAGMA_ROCK_ENTRANCE_WORLD_MAP                     = 1,
    MAGMA_ROCK_ENTRANCE_MAGMA_ROCK_INSIDE_EMBER_STONE = 2,
    MAGMA_ROCK_ENTRANCE_MAGMA_ROCK_CLIFF_WEST         = 3,
    MAGMA_ROCK_ENTRANCE_MAGMA_ROCK_CLIFF_EAST         = 4,
};

// SceneIdMagmaRockCliff's doors and entrances: a door's one number names both
// ways.
enum
{
    MAGMA_ROCK_CLIFF_MAGMA_ROCK_SUMMIT_WEST   = 5,
    MAGMA_ROCK_CLIFF_MAGMA_ROCK_SUMMIT_EAST_A = 6,
    MAGMA_ROCK_CLIFF_MAGMA_ROCK_SUMMIT_EAST_B = 8,
    MAGMA_ROCK_CLIFF_MAGMA_ROCK_ENTRANCE_WEST = 16,
    MAGMA_ROCK_CLIFF_MAGMA_ROCK_ENTRANCE_EAST = 17,
};

// SceneIdMagmaRockSummit's doors and entrances: a door's one number names both
// ways.
enum
{
    MAGMA_ROCK_SUMMIT_MAGMA_ROCK_CLIFF_WEST      = 1,
    MAGMA_ROCK_SUMMIT_MAGMA_ROCK_CLIFF_EAST_B    = 2,
    MAGMA_ROCK_SUMMIT_MAGMA_ROCK_INSIDE_ENTRANCE = 3,
};

// SceneIdMagmaRockSummit's exits that no entrance shares a number with.
enum
{
    MAGMA_ROCK_SUMMIT_TO_MAGMA_ROCK_CLIFF_EAST_A = 4,
};

// SceneIdMagmaRockInsideUpperPassages's doors and entrances: a door's one
// number names both ways.
enum
{
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_MAGMA_ROCK_INSIDE_ENTRANCE_WEST_A = 2,
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_MAGMA_ROCK_INSIDE_ENTRANCE_WEST_B = 3,
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_MAGMA_ROCK_INSIDE_ENTRANCE_EAST_A = 5,
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_MAGMA_ROCK_INSIDE_ENTRANCE_EAST_B = 6,
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_MAGMA_ROCK_INSIDE_ENTRANCE_EAST_C = 7,
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_MAGMA_ROCK_INSIDE_FURY            = 8,
};

// SceneIdMagmaRockInsideEntrance's doors and entrances: a door's one number
// names both ways.
enum
{
    MAGMA_ROCK_INSIDE_ENTRANCE_MAGMA_ROCK_INSIDE_UPPER_PASSAGES_WEST_A = 1,
    MAGMA_ROCK_INSIDE_ENTRANCE_MAGMA_ROCK_INSIDE_UPPER_PASSAGES_EAST_A = 2,
    MAGMA_ROCK_INSIDE_ENTRANCE_MAGMA_ROCK_INSIDE_UPPER_PASSAGES_EAST_B = 3,
    MAGMA_ROCK_INSIDE_ENTRANCE_MAGMA_ROCK_INSIDE_UPPER_PASSAGES_EAST_C = 4,
    MAGMA_ROCK_INSIDE_ENTRANCE_MAGMA_ROCK_INSIDE_UPPER_PASSAGES_WEST_B = 5,
    MAGMA_ROCK_INSIDE_ENTRANCE_MAGMA_ROCK_SUMMIT                       = 8,
};

// SceneIdMagmaRockInsideFury's doors and entrances: a door's one number names
// both ways.
enum
{
    MAGMA_ROCK_INSIDE_FURY_MAGMA_ROCK_INSIDE_UPPER_PASSAGES              = 1,
    MAGMA_ROCK_INSIDE_FURY_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_NORTHWEST   = 3,
    MAGMA_ROCK_INSIDE_FURY_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_NORTHEAST_A = 4,
    MAGMA_ROCK_INSIDE_FURY_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_NORTHEAST_B = 5,
    MAGMA_ROCK_INSIDE_FURY_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_WEST        = 7,
    MAGMA_ROCK_INSIDE_FURY_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_SOUTHWEST   = 10,
    MAGMA_ROCK_INSIDE_FURY_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_SOUTH       = 11,
};

// SceneIdMagmaRockInsideCrackedPillars's doors and entrances: a door's one
// number names both ways.
enum
{
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_MAGMA_ROCK_INSIDE_FURY_NORTHWEST    = 1,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_MAGMA_ROCK_INSIDE_FURY_NORTHEAST_A  = 2,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_MAGMA_ROCK_INSIDE_FURY_NORTHEAST_B  = 3,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_MAGMA_ROCK_INSIDE_FURY_WEST         = 4,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_MAGMA_ROCK_INSIDE_FURY_SOUTHWEST    = 5,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_MAGMA_ROCK_INSIDE_FURY_SOUTH        = 6,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_MAGMA_ROCK_INSIDE_LOWER_ROOMS_NORTH = 7,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_MAGMA_ROCK_INSIDE_CHAINS_EAST_A     = 8,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_MAGMA_ROCK_INSIDE_CHAINS_EAST_B     = 9,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_MAGMA_ROCK_INSIDE_CHAINS_WEST       = 10,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_MAGMA_ROCK_INSIDE_LOWER_ROOMS_WEST  = 11,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_MAGMA_ROCK_INSIDE_LOWER_ROOMS_SOUTHWEST =
        12,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_MAGMA_ROCK_INSIDE_LOWER_ROOMS_EAST_A = 13,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_MAGMA_ROCK_INSIDE_LOWER_ROOMS_EAST_B = 14,
};

// SceneIdMagmaRockInsideChains's doors and entrances: a door's one number names
// both ways.
enum
{
    MAGMA_ROCK_INSIDE_CHAINS_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_WEST   = 1,
    MAGMA_ROCK_INSIDE_CHAINS_MAGMA_ROCK_INSIDE_LOWER_ROOMS_NORTHWEST  = 2,
    MAGMA_ROCK_INSIDE_CHAINS_MAGMA_ROCK_INSIDE_LOWER_ROOMS_SOUTH      = 5,
    MAGMA_ROCK_INSIDE_CHAINS_MAGMA_ROCK_INSIDE_LOWER_ROOMS_EAST       = 6,
    MAGMA_ROCK_INSIDE_CHAINS_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_EAST_A = 7,
    MAGMA_ROCK_INSIDE_CHAINS_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_EAST_B = 8,
};

// SceneIdMagmaRockInsideLowerRooms's doors and entrances: a door's one number
// names both ways.
enum
{
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_WEST = 1,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_SOUTHWEST =
        2,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_MAGMA_ROCK_INSIDE_CHAINS_NORTHWEST       = 3,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_MAGMA_ROCK_INSIDE_CHAINS_EAST            = 4,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_EAST_A = 5,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_EAST_B = 6,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_NORTH  = 7,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_MAGMA_ROCK_INSIDE_CHAINS_SOUTH           = 11,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_MAGMA_ROCK_INSIDE_EMBER_STONE            = 15,
};

// SceneIdMagmaRockInsideEmberStone's doors and entrances: a door's one number
// names both ways.
enum
{
    MAGMA_ROCK_INSIDE_EMBER_STONE_MAGMA_ROCK_INSIDE_BLAZE_TABLET = 1,
    MAGMA_ROCK_INSIDE_EMBER_STONE_MAGMA_ROCK_INSIDE_LOWER_ROOMS  = 10,
    MAGMA_ROCK_INSIDE_EMBER_STONE_MAGMA_ROCK_ENTRANCE            = 11,
};

// SceneIdMagmaRockInsideBlazeTablet's doors and entrances: a door's one number
// names both ways.
enum
{
    MAGMA_ROCK_INSIDE_BLAZE_TABLET_MAGMA_ROCK_INSIDE_EMBER_STONE = 1,
};

// SceneIdAttekaInlet's doors and entrances: a door's one number names both
// ways.
enum
{
    ATTEKA_INLET_LEMURIAN_SHIP_CABINS     = 1,
    ATTEKA_INLET_ATTEKA_INLET_GEODE_SOUTH = 2,
    ATTEKA_INLET_ATTEKA_INLET_GEODE_NORTH = 3,
    ATTEKA_INLET_WORLD_MAP_WEST           = 4,
};

// SceneIdAttekaInletGeode's doors and entrances: a door's one number names both
// ways.
enum
{
    ATTEKA_INLET_GEODE_ATTEKA_INLET_SOUTH = 1,
    ATTEKA_INLET_GEODE_WORLD_MAP_NORTH    = 2,
    ATTEKA_INLET_GEODE_CONTIGO_SHOPS      = 3,
    ATTEKA_INLET_GEODE_ATTEKA_INLET_NORTH = 5,
};

// SceneIdAttekaInletGeode's exits that no entrance shares a number with.
enum
{
    ATTEKA_INLET_GEODE_TO_WORLD_MAP_SOUTH = 6,
};

// SceneIdContigo's doors and entrances: a door's one number names both ways.
enum
{
    CONTIGO_WORLD_MAP                      = 1,
    CONTIGO_CONTIGO_SHOPS_SOUTH            = 2,
    CONTIGO_CONTIGO_SHOPS_SOUTHWEST        = 3,
    CONTIGO_CONTIGO_LUCKY_DICE_SOUTHWEST   = 4,
    CONTIGO_CONTIGO_SHOPS_WEST             = 5,
    CONTIGO_CONTIGO_LUCKY_DICE_NORTHEAST   = 6,
    CONTIGO_CONTIGO_LUCKY_DICE_EAST        = 7,
    CONTIGO_CONTIGO_SHOPS_EAST             = 8,
    CONTIGO_CONTIGO_SHOPS_NORTHEAST_A      = 9,
    CONTIGO_CONTIGO_SHOPS_NORTHEAST_B      = 10,
    CONTIGO_CONTIGO_SHOPS_NORTH            = 11,
    CONTIGO_CONTIGO_GEOGLYPH               = 12,
    CONTIGO_FROM_ANEMOS_INNER_SANCTUM_GATE = 99,
};

// SceneIdContigoShops's doors and entrances: a door's one number names both
// ways.
enum
{
    CONTIGO_SHOPS_CONTIGO_SOUTH       = 1,
    CONTIGO_SHOPS_CONTIGO_SOUTHWEST   = 2,
    CONTIGO_SHOPS_CONTIGO_NORTHEAST_B = 3,
    CONTIGO_SHOPS_CONTIGO_NORTH       = 4,
    CONTIGO_SHOPS_CONTIGO_EAST        = 5,
    CONTIGO_SHOPS_CONTIGO_NORTHEAST_A = 6,
    CONTIGO_SHOPS_CONTIGO_WEST        = 7,
    CONTIGO_SHOPS_ATTEKA_INLET_GEODE  = 21,
};

// SceneIdContigoLuckyDice's doors and entrances: a door's one number names both
// ways.
enum
{
    CONTIGO_LUCKY_DICE_CONTIGO_NORTHEAST = 8,
    CONTIGO_LUCKY_DICE_CONTIGO_EAST      = 9,
    CONTIGO_LUCKY_DICE_CONTIGO_SOUTHWEST = 10,
};

// SceneIdContigoGeoglyph's doors and entrances: a door's one number names both
// ways.
enum
{
    CONTIGO_GEOGLYPH_CONTIGO                                 = 21,
    CONTIGO_GEOGLYPH_ANEMOS_INNER_SANCTUM_DULLAHAN_NORTH     = 22,
    CONTIGO_GEOGLYPH_ANEMOS_INNER_SANCTUM_DULLAHAN_NORTHEAST = 23,
    CONTIGO_GEOGLYPH_ANEMOS_INNER_SANCTUM_DULLAHAN_SOUTH     = 24,
};

// SceneIdShamanVillageCave's doors and entrances: a door's one number names
// both ways.
enum
{
    SHAMAN_VILLAGE_CAVE_WORLD_MAP_WEST = 1,
    SHAMAN_VILLAGE_CAVE_WORLD_MAP_EAST = 10,
};

// SceneIdShamanVillageTrialGrounds's doors and entrances: a door's one number
// names both ways.
enum
{
    SHAMAN_VILLAGE_TRIAL_GROUNDS_TRIAL_ROAD_STAGES_A      = 1,
    SHAMAN_VILLAGE_TRIAL_GROUNDS_TRIAL_ROAD_STAGES_B      = 2,
    SHAMAN_VILLAGE_TRIAL_GROUNDS_SHAMAN_VILLAGE_NORTH_END = 3,
    SHAMAN_VILLAGE_TRIAL_GROUNDS_FROM_TRIAL_ROAD_STAGES_C = 9,
    SHAMAN_VILLAGE_TRIAL_GROUNDS_TRIAL_ROAD_STAGES_E      = 11,
};

// SceneIdShamanVillageTrialGrounds's exits that no entrance shares a number
// with.
enum
{
    SHAMAN_VILLAGE_TRIAL_GROUNDS_TO_TRIAL_ROAD_STAGES_D = 10,
    SHAMAN_VILLAGE_TRIAL_GROUNDS_TO_TRIAL_ROAD_STAGES_F = 12,
};

// SceneIdShamanVillage's doors and entrances: a door's one number names both
// ways.
enum
{
    SHAMAN_VILLAGE_WORLD_MAP                          = 1,
    SHAMAN_VILLAGE_SHAMAN_VILLAGE_TENTS_EAST          = 2,
    SHAMAN_VILLAGE_SHAMAN_VILLAGE_TENTS_WEST          = 3,
    SHAMAN_VILLAGE_SHAMAN_VILLAGE_HOUSES_SOUTHWEST_A  = 4,
    SHAMAN_VILLAGE_SHAMAN_VILLAGE_HOUSES_SOUTHWEST_B  = 5,
    SHAMAN_VILLAGE_SHAMAN_VILLAGE_HOUSES_EAST_A       = 6,
    SHAMAN_VILLAGE_SHAMAN_VILLAGE_HOUSES_EAST_B       = 7,
    SHAMAN_VILLAGE_SHAMAN_VILLAGE_NORTH_END_SOUTH     = 8,
    SHAMAN_VILLAGE_SHAMAN_VILLAGE_NORTH_END_SOUTHEAST = 9,
    SHAMAN_VILLAGE_SHAMAN_VILLAGE_SANCTUM             = 10,
    SHAMAN_VILLAGE_SHAMAN_VILLAGE_NORTH_END_NORTHWEST = 11,
    SHAMAN_VILLAGE_SHAMAN_VILLAGE_HOUSES_NORTH        = 12,
    SHAMAN_VILLAGE_SHAMAN_VILLAGE_HOUSES_NORTHWEST    = 13,
    SHAMAN_VILLAGE_SHAMAN_VILLAGE_NORTH_END_NORTHEAST = 14,
};

// SceneIdShamanVillageNorthEnd's doors and entrances: a door's one number names
// both ways.
enum
{
    SHAMAN_VILLAGE_NORTH_END_SHAMAN_VILLAGE_TRIAL_GROUNDS = 1,
    SHAMAN_VILLAGE_NORTH_END_SHAMAN_VILLAGE_SOUTH         = 2,
    SHAMAN_VILLAGE_NORTH_END_SHAMAN_VILLAGE_NORTHWEST     = 3,
    SHAMAN_VILLAGE_NORTH_END_SHAMAN_VILLAGE_TENTS         = 4,
    SHAMAN_VILLAGE_NORTH_END_SHAMAN_VILLAGE_NORTHEAST     = 5,
    SHAMAN_VILLAGE_NORTH_END_SHAMAN_VILLAGE_SOUTHEAST     = 6,
};

// SceneIdShamanVillageHouses's doors and entrances: a door's one number names
// both ways.
enum
{
    SHAMAN_VILLAGE_HOUSES_SHAMAN_VILLAGE_NORTHWEST      = 1,
    SHAMAN_VILLAGE_HOUSES_SHAMAN_VILLAGE_NORTH          = 3,
    SHAMAN_VILLAGE_HOUSES_SHAMAN_VILLAGE_SOUTHWEST_A    = 6,
    SHAMAN_VILLAGE_HOUSES_SHAMAN_VILLAGE_SOUTHWEST_B    = 8,
    SHAMAN_VILLAGE_HOUSES_SHAMAN_VILLAGE_EAST_A         = 11,
    SHAMAN_VILLAGE_HOUSES_SHAMAN_VILLAGE_EAST_B         = 13,
    SHAMAN_VILLAGE_HOUSES_FROM_TRIAL_ROAD_SUMMIT_EAST_A = 30,
    SHAMAN_VILLAGE_HOUSES_FROM_TRIAL_ROAD_SUMMIT_EAST_B = 31,
};

// SceneIdShamanVillageTents's doors and entrances: a door's one number names
// both ways.
enum
{
    SHAMAN_VILLAGE_TENTS_SHAMAN_VILLAGE_EAST      = 15,
    SHAMAN_VILLAGE_TENTS_SHAMAN_VILLAGE_WEST      = 16,
    SHAMAN_VILLAGE_TENTS_SHAMAN_VILLAGE_NORTH_END = 17,
};

// SceneIdShamanVillageSanctum's doors and entrances: a door's one number names
// both ways.
enum
{
    SHAMAN_VILLAGE_SANCTUM_SHAMAN_VILLAGE = 6,
};

// SceneIdTrialRoadStages's doors and entrances: a door's one number names both
// ways.
enum
{
    TRIAL_ROAD_STAGES_FROM_SHAMAN_VILLAGE_TRIAL_GROUNDS_WEST = 31,
    TRIAL_ROAD_STAGES_FROM_SHAMAN_VILLAGE_TRIAL_GROUNDS_EAST = 32,
    TRIAL_ROAD_STAGES_FROM_TRIAL_ROAD_SUMMIT_WEST            = 33,
    TRIAL_ROAD_STAGES_FROM_TRIAL_ROAD_SUMMIT_EAST            = 34,
    TRIAL_ROAD_STAGES_FOR_TRIAL_RULES                        = 50,
};

// SceneIdTrialRoadStages's exits that no entrance shares a number with.
enum
{
    TRIAL_ROAD_STAGES_TO_SHAMAN_VILLAGE_TRIAL_GROUNDS_A = 5,
    TRIAL_ROAD_STAGES_TO_SHAMAN_VILLAGE_TRIAL_GROUNDS_B = 6,
    TRIAL_ROAD_STAGES_TO_TRIAL_ROAD_SUMMIT_WEST_A       = 7,
    TRIAL_ROAD_STAGES_TO_TRIAL_ROAD_SUMMIT_EAST_A       = 8,
    TRIAL_ROAD_STAGES_TO_SHAMAN_VILLAGE_TRIAL_GROUNDS_C = 9,
    TRIAL_ROAD_STAGES_TO_SHAMAN_VILLAGE_TRIAL_GROUNDS_D = 10,
};

// SceneIdTrialRoadSummit's doors and entrances: a door's one number names both
// ways.
enum
{
    TRIAL_ROAD_SUMMIT_TRIAL_ROAD_STAGES_WEST = 1,
    TRIAL_ROAD_SUMMIT_TRIAL_ROAD_STAGES_EAST = 2,
    TRIAL_ROAD_SUMMIT_TRIAL_ROAD_CAVE        = 3,
};

// SceneIdTrialRoadSummit's exits that no entrance shares a number with.
enum
{
    TRIAL_ROAD_SUMMIT_TO_SHAMAN_VILLAGE_HOUSES_EAST_A = 4,
    TRIAL_ROAD_SUMMIT_TO_SHAMAN_VILLAGE_HOUSES_EAST_B = 5,
};

// SceneIdTrialRoadCave's doors and entrances: a door's one number names both
// ways.
enum
{
    TRIAL_ROAD_CAVE_TRIAL_ROAD_SUMMIT = 3,
    TRIAL_ROAD_CAVE_TRIAL_ROAD_GASP   = 4,
};

// SceneIdTrialRoadGasp's doors and entrances: a door's one number names both
// ways.
enum
{
    TRIAL_ROAD_GASP_TRIAL_ROAD_CAVE = 1,
};

// SceneIdJupiterLighthouseEntrance's doors and entrances: a door's one number
// names both ways.
enum
{
    JUPITER_LIGHTHOUSE_ENTRANCE_WORLD_MAP                            = 1,
    JUPITER_LIGHTHOUSE_ENTRANCE_JUPITER_LIGHTHOUSE_GROUND_FLOOR_EAST = 2,
    JUPITER_LIGHTHOUSE_ENTRANCE_JUPITER_LIGHTHOUSE_GROUND_FLOOR_WEST = 3,
    JUPITER_LIGHTHOUSE_ENTRANCE_JUPITER_LIGHTHOUSE_BASEMENT          = 4,
    JUPITER_LIGHTHOUSE_ENTRANCE_FROM_JUPITER_LIGHTHOUSE_AERIE_BEACON = 5,
};

// SceneIdJupiterLighthouseBasement's doors and entrances: a door's one number
// names both ways.
enum
{
    JUPITER_LIGHTHOUSE_BASEMENT_JUPITER_LIGHTHOUSE_BASEMENT_PSYNERGY_STONE = 1,
    JUPITER_LIGHTHOUSE_BASEMENT_JUPITER_LIGHTHOUSE_ENTRANCE                = 4,
    JUPITER_LIGHTHOUSE_BASEMENT_JUPITER_LIGHTHOUSE_GROUND_FLOOR            = 6,
};

// SceneIdJupiterLighthouseBasementPsynergyStone's doors and entrances: a door's
// one number names both ways.
enum
{
    JUPITER_LIGHTHOUSE_BASEMENT_PSYNERGY_STONE_JUPITER_LIGHTHOUSE_BASEMENT = 1,
};

// SceneIdJupiterLighthouseGroundFloor's doors and entrances: a door's one
// number names both ways.
enum
{
    JUPITER_LIGHTHOUSE_GROUND_FLOOR_JUPITER_LIGHTHOUSE_CENTRAL_ROOM  = 1,
    JUPITER_LIGHTHOUSE_GROUND_FLOOR_JUPITER_LIGHTHOUSE_ENTRANCE_EAST = 2,
    JUPITER_LIGHTHOUSE_GROUND_FLOOR_JUPITER_LIGHTHOUSE_ENTRANCE_WEST = 3,
    JUPITER_LIGHTHOUSE_GROUND_FLOOR_JUPITER_LIGHTHOUSE_BASEMENT      = 6,
};

// SceneIdJupiterLighthouseCentralRoom's doors and entrances: a door's one
// number names both ways.
enum
{
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_JUPITER_LIGHTHOUSE_GROUND_FLOOR         = 1,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH_A   = 6,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH_B   = 7,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHWEST = 8,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST_A =
        9,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST_B =
        10,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTH = 11,
};

// SceneIdJupiterLighthouseCentralRoom's exits that no entrance shares a number
// with.
enum
{
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_LOCKED_DOORS = 12,
};

// SceneIdJupiterLighthouseSideHalls's doors and entrances: a door's one number
// names both ways.
enum
{
    JUPITER_LIGHTHOUSE_SIDE_HALLS_JUPITER_LIGHTHOUSE_TERRACES_NORTH         = 1,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_JUPITER_LIGHTHOUSE_LOCKED_DOORS_NORTH     = 2,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_JUPITER_LIGHTHOUSE_TERRACES_SOUTHWEST     = 3,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_JUPITER_LIGHTHOUSE_TERRACES_SOUTHEAST     = 4,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_NORTH_A   = 6,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_NORTH_B   = 7,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_SOUTHWEST = 8,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_SOUTHEAST_A =
        9,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_SOUTHEAST_B =
        10,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_SOUTH = 11,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_JUPITER_LIGHTHOUSE_LOCKED_DOORS_SOUTHWEST =
        12,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_LOCKED_DOORS_SOUTHEAST =
        13,
};

// SceneIdJupiterLighthouseLockedDoors's doors and entrances: a door's one
// number names both ways.
enum
{
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_JUPITER_LIGHTHOUSE_UPPER_HALL        = 1,
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH  = 2,
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_JUPITER_LIGHTHOUSE_TERRACES_WEST     = 9,
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_JUPITER_LIGHTHOUSE_TERRACES_EAST     = 10,
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM = 11,
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHWEST =
        12,
};

// SceneIdJupiterLighthouseLockedDoors's exits that no entrance shares a number
// with.
enum
{
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST =
        13,
};

// SceneIdJupiterLighthouseUpperHall's doors and entrances: a door's one number
// names both ways.
enum
{
    JUPITER_LIGHTHOUSE_UPPER_HALL_JUPITER_LIGHTHOUSE_LOCKED_DOORS       = 1,
    JUPITER_LIGHTHOUSE_UPPER_HALL_JUPITER_LIGHTHOUSE_TERRACES_WEST      = 5,
    JUPITER_LIGHTHOUSE_UPPER_HALL_JUPITER_LIGHTHOUSE_TERRACES_EAST      = 6,
    JUPITER_LIGHTHOUSE_UPPER_HALL_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_WEST = 9,
    JUPITER_LIGHTHOUSE_UPPER_HALL_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_EAST = 10,
};

// SceneIdJupiterLighthouseCrackedFloor's doors and entrances: a door's one
// number names both ways.
enum
{
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_AERIE_SOUTHEAST = 1,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_AERIE_EAST      = 2,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_AERIE_WEST      = 3,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_SOUTH =
        8,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_UPPER_HALL_WEST = 9,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_UPPER_HALL_EAST = 10,
};

// SceneIdJupiterLighthouseCrackedFloor's exits that no entrance shares a number
// with.
enum
{
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_NORTH =
        14,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_AERIE_BEACON_A = 21,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_AERIE_BEACON_B = 22,
};

// SceneIdJupiterLighthouseRightTowerLower's doors and entrances: a door's one
// number names both ways.
enum
{
    JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER =
        1,
    JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_JUPITER_LIGHTHOUSE_TERRACES = 8,
};

// SceneIdJupiterLighthouseLeftTowerLower's doors and entrances: a door's one
// number names both ways.
enum
{
    JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_JUPITER_LIGHTHOUSE_TERRACES = 7,
    JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_SOUTH =
        8,
    JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_FROM_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_NORTH =
        14,
};

// SceneIdJupiterLighthouseRightTowerUpper's doors and entrances: a door's one
// number names both ways.
enum
{
    JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER_JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER =
        1,
    JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER_JUPITER_LIGHTHOUSE_AERIE = 4,
};

// SceneIdJupiterLighthouseTerraces's doors and entrances: a door's one number
// names both ways.
enum
{
    JUPITER_LIGHTHOUSE_TERRACES_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH     = 1,
    JUPITER_LIGHTHOUSE_TERRACES_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHWEST = 3,
    JUPITER_LIGHTHOUSE_TERRACES_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST = 4,
    JUPITER_LIGHTHOUSE_TERRACES_JUPITER_LIGHTHOUSE_UPPER_HALL_WEST      = 5,
    JUPITER_LIGHTHOUSE_TERRACES_JUPITER_LIGHTHOUSE_UPPER_HALL_EAST      = 6,
    JUPITER_LIGHTHOUSE_TERRACES_JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER     = 7,
    JUPITER_LIGHTHOUSE_TERRACES_JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER    = 8,
    JUPITER_LIGHTHOUSE_TERRACES_JUPITER_LIGHTHOUSE_LOCKED_DOORS_WEST    = 9,
    JUPITER_LIGHTHOUSE_TERRACES_JUPITER_LIGHTHOUSE_LOCKED_DOORS_EAST    = 10,
};

// SceneIdJupiterLighthouseAerie's doors and entrances: a door's one number
// names both ways.
enum
{
    JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_SOUTHEAST = 1,
    JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_EAST      = 2,
    JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_WEST      = 3,
    JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER       = 4,
};

// SceneIdJupiterLighthouseAerieBeacon's doors and entrances: a door's one
// number names both ways.
enum
{
    JUPITER_LIGHTHOUSE_AERIE_BEACON_FROM_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_A = 1,
    JUPITER_LIGHTHOUSE_AERIE_BEACON_FROM_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_B = 2,
    JUPITER_LIGHTHOUSE_AERIE_BEACON_BEACON_LIT =
        9, // From the World Map's view of the lit beacon: Karst and Agatio turn
           // on Felix and Piers.
};

// SceneIdJupiterLighthouseAerieBeacon's exits that no entrance shares a number
// with.
enum
{
    JUPITER_LIGHTHOUSE_AERIE_BEACON_TO_JUPITER_LIGHTHOUSE_ENTRANCE        = 1,
    JUPITER_LIGHTHOUSE_AERIE_BEACON_TO_WORLD_MAP                          = 2,
    JUPITER_LIGHTHOUSE_AERIE_BEACON_TO_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_A = 11,
    JUPITER_LIGHTHOUSE_AERIE_BEACON_TO_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_B = 12,
    JUPITER_LIGHTHOUSE_AERIE_BEACON_TO_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_C = 13,
    JUPITER_LIGHTHOUSE_AERIE_BEACON_TO_JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER =
        14,
};

// SceneIdLoho's doors and entrances: a door's one number names both ways.
enum
{
    LOHO_LOHO_ROOMS_NORTHEAST = 1,
    LOHO_LOHO_ROOMS_WEST      = 2,
    LOHO_LOHO_ROOMS_NORTHWEST = 3,
    LOHO_LOHO_ROOMS_SOUTHWEST = 4,
    LOHO_LOHO_ROOMS_EAST      = 5,
    LOHO_LOHO_ROOMS_SOUTH_A   = 6,
    LOHO_WORLD_MAP            = 7,
};

// SceneIdLoho's exits that no entrance shares a number with.
enum
{
    LOHO_TO_LOHO_ROOMS_SOUTH_B = 8,
    LOHO_TO_LOHO_ROOMS_SOUTH_C = 9,
};

// SceneIdLohoRooms's doors and entrances: a door's one number names both ways.
enum
{
    LOHO_ROOMS_LOHO_NORTHEAST = 1,
    LOHO_ROOMS_LOHO_WEST      = 2,
    LOHO_ROOMS_LOHO_NORTHWEST = 3,
    LOHO_ROOMS_LOHO_SOUTHWEST = 4,
    LOHO_ROOMS_LOHO_EAST      = 5,
    LOHO_ROOMS_LOHO_SOUTH     = 6,
};

// SceneIdNorthernReaches's doors and entrances: a door's one number names both
// ways.
enum
{
    NORTHERN_REACHES_WORLD_MAP_SOUTH = 1,
    NORTHERN_REACHES_WORLD_MAP_NORTH = 4,
};

// SceneIdProxSouthGate's doors and entrances: a door's one number names both
// ways.
enum
{
    PROX_SOUTH_GATE_WORLD_MAP = 1,
    PROX_SOUTH_GATE_PROX      = 2,
};

// SceneIdProxSouthGate's exits that no entrance shares a number with.
enum
{
    PROX_SOUTH_GATE_TO_STAFF_CREDIT = 3,
};

// SceneIdProx's doors and entrances: a door's one number names both ways.
enum
{
    PROX_PROX_SOUTH_GATE       = 1,
    PROX_PROX_HOUSES_SOUTHWEST = 2,
    PROX_PROX_HOUSES_SOUTH     = 3,
    PROX_PROX_HOUSES_EAST_A    = 4,
    PROX_PROX_HOUSES_WEST      = 5,
    PROX_PROX_HOUSES_NORTHWEST = 6,
    PROX_PROX_HOUSES_EAST_B    = 7,
    PROX_PROX_SANCTUM          = 8,
    PROX_PROX_NORTH_EAST       = 9,
    PROX_PROX_CAVE_HOMES       = 10,
    PROX_PROX_NORTH_WEST       = 11,
};

// SceneIdProxNorth's doors and entrances: a door's one number names both ways.
enum
{
    PROX_NORTH_PROX_WEST   = 1,
    PROX_NORTH_PROX_EAST   = 2,
    PROX_NORTH_WORLD_MAP   = 3,
    PROX_NORTH_PROX_HOUSES = 4,
};

// SceneIdProxHouses's doors and entrances: a door's one number names both ways.
enum
{
    PROX_HOUSES_PROX_SOUTH            = 1,
    PROX_HOUSES_PROX_EAST_B           = 2,
    PROX_HOUSES_PROX_CAVE_HOMES_NORTH = 3,
    PROX_HOUSES_PROX_WEST             = 4,
    PROX_HOUSES_PROX_NORTHWEST        = 5,
    PROX_HOUSES_PROX_CAVE_HOMES_WEST  = 6,
    PROX_HOUSES_PROX_NORTH            = 7,
    PROX_HOUSES_PROX_SOUTHWEST        = 8,
    PROX_HOUSES_PROX_CAVE_HOMES_SOUTH = 9,
    PROX_HOUSES_PROX_EAST_A           = 10,
    PROX_HOUSES_FROM_MARS_LIGHTHOUSE_AERIE =
        20, // Once the Mars beacon is lit: Puelle and the elder thank Felix,
            // Isaac and Kraden for it.
};

// SceneIdProxCaveHomes's doors and entrances: a door's one number names both
// ways.
enum
{
    PROX_CAVE_HOMES_PROX_HOUSES_NORTH = 6,
    PROX_CAVE_HOMES_PROX_HOUSES_WEST  = 7,
    PROX_CAVE_HOMES_PROX_HOUSES_SOUTH = 8,
    PROX_CAVE_HOMES_PROX              = 9,
};

// SceneIdProxSanctum's doors and entrances: a door's one number names both
// ways.
enum
{
    PROX_SANCTUM_PROX = 7,
};

// SceneIdIndraCavern's doors and entrances: a door's one number names both
// ways.
enum
{
    INDRA_CAVERN_WORLD_MAP = 1,
};

// SceneIdOseniaCavern's doors and entrances: a door's one number names both
// ways.
enum
{
    OSENIA_CAVERN_WORLD_MAP = 1,
};

// SceneIdAttekaCavern's doors and entrances: a door's one number names both
// ways.
enum
{
    ATTEKA_CAVERN_WORLD_MAP = 5,
};

// SceneIdAngaraCavern's doors and entrances: a door's one number names both
// ways.
enum
{
    ANGARA_CAVERN_WORLD_MAP = 1,
};

// SceneIdMarsLighthouseOutside's doors and entrances: a door's one number names
// both ways.
enum
{
    MARS_LIGHTHOUSE_OUTSIDE_WORLD_MAP                = 1,
    MARS_LIGHTHOUSE_OUTSIDE_MARS_LIGHTHOUSE_ENTRANCE = 2,
};

// SceneIdMarsLighthouseIceShaft's doors and entrances: a door's one number
// names both ways.
enum
{
    MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_ENTRANCE_WEST        = 1,
    MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_HALL                 = 2,
    MARS_LIGHTHOUSE_ICE_SHAFT_FROM_MARS_LIGHTHOUSE_ENTRANCE_EAST_A = 3,
    MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_BALM_WEST            = 5,
    MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_BALM_EAST            = 6,
};

// SceneIdMarsLighthouseIceShaft's exits that no entrance shares a number with.
enum
{
    MARS_LIGHTHOUSE_ICE_SHAFT_TO_MARS_LIGHTHOUSE_ENTRANCE_EAST_B = 20,
};

// SceneIdMarsLighthouseEntrance's doors and entrances: a door's one number
// names both ways.
enum
{
    MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_ICE_SHAFT_WEST = 1,
    MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_OUTSIDE        = 2,
    MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_BALM_NORTH     = 3,
    MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_BALM_NORTHEAST = 4,
    MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_HIDDEN_CIRCLE  = 5,
    MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_BALM_SOUTH     = 16,
    MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_ICE_SHAFT_EAST = 20,
};

// SceneIdMarsLighthouseBalm's doors and entrances: a door's one number names
// both ways.
enum
{
    MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_SOUTH   = 1,
    MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_NORTH_A = 2,
    MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ENTRANCE_NORTH        = 3,
    MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ENTRANCE_NORTHEAST    = 4,
    MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ICE_SHAFT_WEST        = 5,
    MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ICE_SHAFT_EAST        = 6,
    MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_DRAGON_FACE           = 7,
    MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_NORTH_B = 14,
    MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ENTRANCE_SOUTH        = 16,
};

// SceneIdMarsLighthouseHiddenCircle's doors and entrances: a door's one number
// names both ways.
enum
{
    MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_BALM_SOUTH   = 1,
    MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_BALM_NORTH_A = 2,
    MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_ENTRANCE     = 5,
    MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_BALM_NORTH_B = 14,
};

// SceneIdMarsLighthouseDragonFace's doors and entrances: a door's one number
// names both ways.
enum
{
    MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_CRACKED_ICE         = 1,
    MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_STAR_ROOM_SOUTHEAST = 6,
    MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_BALM                = 7,
    MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST = 8,
};

// SceneIdMarsLighthouseDragonFace's exits that no entrance shares a number
// with.
enum
{
    MARS_LIGHTHOUSE_DRAGON_FACE_TO_MARS_LIGHTHOUSE_STAR_ROOM_EAST = 9,
    MARS_LIGHTHOUSE_DRAGON_FACE_TO_MARS_LIGHTHOUSE_STAR_ROOM_WEST = 16,
};

// SceneIdMarsLighthouseCrackedIce's doors and entrances: a door's one number
// names both ways.
enum
{
    MARS_LIGHTHOUSE_CRACKED_ICE_MARS_LIGHTHOUSE_DRAGON_FACE           = 1,
    MARS_LIGHTHOUSE_CRACKED_ICE_MARS_LIGHTHOUSE_STAR_ROOM_SOUTHEAST   = 5,
    MARS_LIGHTHOUSE_CRACKED_ICE_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST_A = 7,
};

// SceneIdMarsLighthouseCrackedIce's exits that no entrance shares a number
// with.
enum
{
    MARS_LIGHTHOUSE_CRACKED_ICE_TO_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST_B = 11,
};

// SceneIdMarsLighthouseStarRoom's doors and entrances: a door's one number
// names both ways.
enum
{
    MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_CRACKED_ICE_SOUTHEAST        = 5,
    MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_DRAGON_FACE_SOUTHEAST        = 6,
    MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_CRACKED_ICE_NORTHWEST_A      = 7,
    MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_DRAGON_FACE_NORTHWEST        = 8,
    MARS_LIGHTHOUSE_STAR_ROOM_FROM_MARS_LIGHTHOUSE_DRAGON_FACE_EAST        = 9,
    MARS_LIGHTHOUSE_STAR_ROOM_FROM_MARS_LIGHTHOUSE_DRAGON_FACE_WEST        = 10,
    MARS_LIGHTHOUSE_STAR_ROOM_FROM_MARS_LIGHTHOUSE_CRACKED_ICE_NORTHWEST_B = 11,
    MARS_LIGHTHOUSE_STAR_ROOM_AFTER_FLAME_DRAGONS_BATTLE =
        20, // Where the battle with the Flame Dragons returns the party.
};

// SceneIdMarsLighthouseHall's doors and entrances: a door's one number names
// both ways.
enum
{
    MARS_LIGHTHOUSE_HALL_MARS_LIGHTHOUSE_AERIE         = 1,
    MARS_LIGHTHOUSE_HALL_MARS_LIGHTHOUSE_ICE_SHAFT     = 2,
    MARS_LIGHTHOUSE_HALL_MARS_LIGHTHOUSE_VENUS_LEDGE   = 3,
    MARS_LIGHTHOUSE_HALL_MARS_LIGHTHOUSE_MERCURY_LEDGE = 4,
    MARS_LIGHTHOUSE_HALL_MARS_LIGHTHOUSE_MARS_LEDGE    = 5,
    MARS_LIGHTHOUSE_HALL_MARS_LIGHTHOUSE_JUPITER_LEDGE = 6,
};

// SceneIdMarsLighthouseMercuryLedge's doors and entrances: a door's one number
// names both ways.
enum
{
    MARS_LIGHTHOUSE_MERCURY_LEDGE_MARS_LIGHTHOUSE_HALL          = 1,
    MARS_LIGHTHOUSE_MERCURY_LEDGE_MARS_LIGHTHOUSE_MERCURY_TOWER = 2,
};

// SceneIdMarsLighthouseJupiterLedge's doors and entrances: a door's one number
// names both ways.
enum
{
    MARS_LIGHTHOUSE_JUPITER_LEDGE_MARS_LIGHTHOUSE_HALL          = 1,
    MARS_LIGHTHOUSE_JUPITER_LEDGE_MARS_LIGHTHOUSE_JUPITER_TOWER = 2,
};

// SceneIdMarsLighthouseMarsLedge's doors and entrances: a door's one number
// names both ways.
enum
{
    MARS_LIGHTHOUSE_MARS_LEDGE_MARS_LIGHTHOUSE_HALL       = 1,
    MARS_LIGHTHOUSE_MARS_LEDGE_MARS_LIGHTHOUSE_MARS_TOWER = 2,
};

// SceneIdMarsLighthouseVenusLedge's doors and entrances: a door's one number
// names both ways.
enum
{
    MARS_LIGHTHOUSE_VENUS_LEDGE_MARS_LIGHTHOUSE_HALL        = 1,
    MARS_LIGHTHOUSE_VENUS_LEDGE_MARS_LIGHTHOUSE_VENUS_TOWER = 2,
};

// SceneIdMarsLighthouseMarsTower's doors and entrances: a door's one number
// names both ways.
enum
{
    MARS_LIGHTHOUSE_MARS_TOWER_MARS_LIGHTHOUSE_MARS_LEDGE   = 1,
    MARS_LIGHTHOUSE_MARS_TOWER_MARS_LIGHTHOUSE_BEACON_LEDGE = 4,
};

// SceneIdMarsLighthouseMercuryTower's doors and entrances: a door's one number
// names both ways.
enum
{
    MARS_LIGHTHOUSE_MERCURY_TOWER_MARS_LIGHTHOUSE_MERCURY_LEDGE = 1,
    MARS_LIGHTHOUSE_MERCURY_TOWER_MARS_LIGHTHOUSE_BEACON_LEDGE  = 8,
};

// SceneIdMarsLighthouseJupiterTower's doors and entrances: a door's one number
// names both ways.
enum
{
    MARS_LIGHTHOUSE_JUPITER_TOWER_MARS_LIGHTHOUSE_JUPITER_LEDGE = 1,
    MARS_LIGHTHOUSE_JUPITER_TOWER_MARS_LIGHTHOUSE_BEACON_LEDGE  = 15,
};

// SceneIdMarsLighthouseVenusTower's doors and entrances: a door's one number
// names both ways.
enum
{
    MARS_LIGHTHOUSE_VENUS_TOWER_MARS_LIGHTHOUSE_VENUS_LEDGE  = 1,
    MARS_LIGHTHOUSE_VENUS_TOWER_MARS_LIGHTHOUSE_BEACON_LEDGE = 5,
};

// SceneIdMarsLighthouseBeaconLedge's doors and entrances: a door's one number
// names both ways.
enum
{
    MARS_LIGHTHOUSE_BEACON_LEDGE_MARS_LIGHTHOUSE_VENUS_TOWER   = 1,
    MARS_LIGHTHOUSE_BEACON_LEDGE_MARS_LIGHTHOUSE_MERCURY_TOWER = 2,
    MARS_LIGHTHOUSE_BEACON_LEDGE_MARS_LIGHTHOUSE_MARS_TOWER    = 3,
    MARS_LIGHTHOUSE_BEACON_LEDGE_MARS_LIGHTHOUSE_JUPITER_TOWER = 4,
};

// SceneIdMarsLighthouseAerie's doors and entrances: a door's one number names
// both ways.
enum
{
    MARS_LIGHTHOUSE_AERIE_MARS_LIGHTHOUSE_HALL = 1,
    MARS_LIGHTHOUSE_AERIE_FROM_MARS_LIGHTHOUSE_AERIE =
        3, // At the beacon, from the fallen Doom Dragon: Jenna's parents and
           // Kyle lie dying.
    MARS_LIGHTHOUSE_AERIE_FROM_MERCURY_LIGHTHOUSE_EAST_B =
        5, // Back from Imil once the beacon is lit: the Golden Sun begins to
           // rise.
};

// SceneIdMarsLighthouseAerie's exits that no entrance shares a number with.
enum
{
    MARS_LIGHTHOUSE_AERIE_TO_MERCURY_LIGHTHOUSE_EAST_A =
        3, // Once the Mars Star lights the beacon: to Imil, where two children
           // hear the party's voices.
    MARS_LIGHTHOUSE_AERIE_TO_PROX_HOUSES =
        4, // Once the Golden Sun begins to rise: to Prox, where the elder
           // thanks the party.
};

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

// SceneIdAnemosInnerSanctumGate's doors and entrances: a door's one number
// names both ways.
enum
{
    ANEMOS_INNER_SANCTUM_GATE_ANEMOS_INNER_SANCTUM_DULLAHAN     = 1,
    ANEMOS_INNER_SANCTUM_GATE_ANEMOS_INNER_SANCTUM_MIMIC_STONES = 2,
    ANEMOS_INNER_SANCTUM_GATE_CONTIGO =
        99, // Where Teleport from Contigo's circle lands
            // (scContigoTeleportOut).
};

// SceneIdAnemosInnerSanctumElevator's doors and entrances: a door's one number
// names both ways.
enum
{
    ANEMOS_INNER_SANCTUM_ELEVATOR_ANEMOS_INNER_SANCTUM_BOULDER = 4,
    ANEMOS_INNER_SANCTUM_ELEVATOR_ANEMOS_INNER_SANCTUM_MIMIC_STONES_NORTHWEST =
        6,
    ANEMOS_INNER_SANCTUM_ELEVATOR_ANEMOS_INNER_SANCTUM_MIMIC_STONES_WEST = 8,
    ANEMOS_INNER_SANCTUM_ELEVATOR_ANEMOS_INNER_SANCTUM_MIMIC_STONES_EAST = 16,
};

// SceneIdAnemosInnerSanctumBoulder's doors and entrances: a door's one number
// names both ways.
enum
{
    ANEMOS_INNER_SANCTUM_BOULDER_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_SOUTHEAST =
        2,
    ANEMOS_INNER_SANCTUM_BOULDER_ANEMOS_INNER_SANCTUM_MIMIC_STONES_SOUTHWEST =
        6,
    ANEMOS_INNER_SANCTUM_BOULDER_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_NORTH = 7,
    ANEMOS_INNER_SANCTUM_BOULDER_ANEMOS_INNER_SANCTUM_ELEVATOR            = 8,
    ANEMOS_INNER_SANCTUM_BOULDER_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_NORTHWEST =
        9,
    ANEMOS_INNER_SANCTUM_BOULDER_ANEMOS_INNER_SANCTUM_MIMIC_STONES_NORTHEAST =
        12,
    ANEMOS_INNER_SANCTUM_BOULDER_ANEMOS_INNER_SANCTUM_MIMIC_STONES_EAST = 16,
};

// SceneIdAnemosInnerSanctumCrackedFloor's doors and entrances: a door's one
// number names both ways.
enum
{
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_ANEMOS_INNER_SANCTUM_BOULDER_NORTHWEST =
        1,
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_ANEMOS_INNER_SANCTUM_BOULDER_NORTH = 2,
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_ANEMOS_INNER_SANCTUM_DULLAHAN      = 5,
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_ANEMOS_INNER_SANCTUM_MIMIC_STONES_EAST =
        6,
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_ANEMOS_INNER_SANCTUM_BOULDER_SOUTHEAST =
        7,
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_ANEMOS_INNER_SANCTUM_MIMIC_STONES_NORTHEAST =
        10,
};

// SceneIdAnemosInnerSanctumCrackedFloor's exits that no entrance shares a
// number with.
enum
{
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_TO_ANEMOS_INNER_SANCTUM_MIMIC_STONES_SOUTHWEST =
        13,
};

// SceneIdAnemosInnerSanctumMimicStones's doors and entrances: a door's one
// number names both ways.
enum
{
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_ANEMOS_INNER_SANCTUM_ELEVATOR_WEST = 1,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_ANEMOS_INNER_SANCTUM_ELEVATOR_NORTHWEST =
        2,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_ANEMOS_INNER_SANCTUM_BOULDER_EAST = 3,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_ANEMOS_INNER_SANCTUM_BOULDER_NORTHEAST =
        4,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_EAST =
        5,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_NORTHEAST =
        6,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_ANEMOS_INNER_SANCTUM_BOULDER_SOUTHWEST =
        7,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_ANEMOS_INNER_SANCTUM_ELEVATOR_EAST = 9,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_ANEMOS_INNER_SANCTUM_GATE          = 10,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_FROM_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_SOUTHWEST =
        12,
};

// SceneIdAnemosInnerSanctumDullahan's doors and entrances: a door's one number
// names both ways.
enum
{
    ANEMOS_INNER_SANCTUM_DULLAHAN_CONTIGO_GEOGLYPH_NORTHEAST         = 1,
    ANEMOS_INNER_SANCTUM_DULLAHAN_ANEMOS_INNER_SANCTUM_GATE          = 2,
    ANEMOS_INNER_SANCTUM_DULLAHAN_CONTIGO_GEOGLYPH_NORTH             = 3,
    ANEMOS_INNER_SANCTUM_DULLAHAN_CONTIGO_GEOGLYPH_SOUTH             = 4,
    ANEMOS_INNER_SANCTUM_DULLAHAN_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR = 5,
};

// SceneIdMercuryLighthouse's entrances: only the ending's view of Imil as the
// Mars beacon is lit (scMercuryLighthouseHearVoices), whose one exit leads back
// to Mars Lighthouse's aerie.
enum
{
    MERCURY_LIGHTHOUSE_FROM_MARS_LIGHTHOUSE_AERIE_EAST_A = 2,
};

// SceneIdMercuryLighthouse's exits that no entrance shares a number with.
enum
{
    MERCURY_LIGHTHOUSE_TO_MARS_LIGHTHOUSE_AERIE_EAST_B = 3,
};

#endif
