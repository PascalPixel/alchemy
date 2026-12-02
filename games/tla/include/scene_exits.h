#ifndef ALCHEMY_SCENE_EXITS_H
#define ALCHEMY_SCENE_EXITS_H

// The ways between scenes: each scene's entrances, named by where the party
// arrives from, and its exits, named by where they lead, in the exit tables'
// numbers (SCENE_EXIT). A door is named the same from both sides: an exit and
// the entrance it leads to face each other, and a door's two sides usually
// share its number in each scene. Where two scenes share several doors, each is
// named by the compass point it lies at on the map of the place the other opens
// off; doors that no compass point tells apart yet take letters
// (GONDOWAN_CLIFFS_TO_WORLD_MAP_A and _B). An entrance that another scene's
// script sends the party to is named for that scene or for the moment it is
// reached (CLEAR_FROM_EPILOGUE,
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
    TITLE_START           = 1,  // The publisher's and Camelot's logos and the
                                // intro, then the clear-data screen (power-on,
                                // and after saving the clear data).
    TITLE_PROLOGUE        = 2,  // The intro without its prompt, then the
                                // prologue with Jenna.
    TITLE_FROM_IDEJIMA    = 3,  // At the end of the prologue: the intro once
                                // more, then the game with Felix.
    TITLE_STORY_CRAWL     = 8,  // A new game, once the clear-data screen has
                                // its difficulty: the story crawl ("Ages ago,
                                // or so the stories tell...") over
                                // mnCreditsRun's slide show, then
                                // TITLE_PROLOGUE.
    TITLE_TO_BE_CONTINUED = 10, // Unused: nothing sends the party here. The
                                // Golden Sun logo with "To Be Continued" under
                                // it, held up to a minute, then TITLE_PROLOGUE.
};

// SceneIdClear's entrances.
enum
{
    CLEAR_FROM_TITLE    = 1, // From the title's intro, to the file menu; the
                             // Battle Arena's way out comes back here too.
    CLEAR_FROM_EPILOGUE = 2, // From the end of the epilogue, which offers to
                             // save the cleared game.
};

// SceneIdWorldMap's entrances.
enum
{
    WORLD_MAP_FROM_IDEJIMA_SOUTHWEST              = 1,
    WORLD_MAP_FROM_DAILA_SOUTH                    = 2,
    WORLD_MAP_FROM_DAILA_NORTH                    = 3,
    WORLD_MAP_FROM_KANDOREAN_TEMPLE_GATE          = 4,
    WORLD_MAP_FROM_SHRINE_OF_THE_SEA_GOD_ENTRANCE = 5,
    WORLD_MAP_FROM_DEHKAN_PLATEAU_ENTRANCE        = 6,
    WORLD_MAP_FROM_DEHKAN_PLATEAU_TIGHTROPES      = 7,
    WORLD_MAP_FROM_LEMURIAN_SHIP_MAIN_DECK_NORTH  = 8,
    WORLD_MAP_FROM_MADRA                          = 9,
    WORLD_MAP_FROM_MADRA_DRAWBRIDGE_SOUTH         = 10,
    WORLD_MAP_FROM_MADRA_DRAWBRIDGE_NORTH         = 11,
    WORLD_MAP_FROM_OSENIA_CLIFFS_WEST             = 12,
    WORLD_MAP_FROM_OSENIA_CLIFFS_EAST             = 13,
    WORLD_MAP_FROM_MIKASALLA                      = 14,
    WORLD_MAP_FROM_GAROH_ENTRANCE                 = 15,
    WORLD_MAP_FROM_AIRS_ROCK_ENTRANCE             = 16,
    WORLD_MAP_FROM_YAMPI_DESERT_ENTRANCE          = 17,
    WORLD_MAP_FROM_YAMPI_DESERT_SAND_SLIDES       = 18,
    WORLD_MAP_FROM_YAMPI_DESERT_SOUTH_EXIT        = 19,
    WORLD_MAP_FROM_ALHAFRA                        = 20,
    WORLD_MAP_FROM_GONDOWAN_CLIFFS_A              = 21,
    WORLD_MAP_FROM_GONDOWAN_CLIFFS_B              = 22,
    WORLD_MAP_FROM_NARIBWE_SOUTH                  = 23,
    WORLD_MAP_FROM_NARIBWE_NORTH                  = 24,
    WORLD_MAP_FROM_KIBOMBO_MOUNTAINS_SOUTH        = 25,
    WORLD_MAP_FROM_KIBOMBO_MOUNTAINS_NORTH        = 26,
    WORLD_MAP_FROM_KIBOMBO                        = 27,
    WORLD_MAP_FROM_WEST_INDRA_ISLET               = 28,
    WORLD_MAP_FROM_EAST_TUNDARIA_ISLET            = 29,
    WORLD_MAP_FROM_NORTH_OSENIA_ISLET_A           = 30,
    WORLD_MAP_FROM_SOUTHEAST_ANGARA_ISLET         = 31,
    WORLD_MAP_FROM_SEA_OF_TIME_ISLET              = 32,
    WORLD_MAP_FROM_YALLAM_NORTH                   = 33,
    WORLD_MAP_FROM_YALLAM_SOUTH                   = 34,
    WORLD_MAP_FROM_TAOPO_SWAMP_ENTRANCE           = 35,
    WORLD_MAP_FROM_APOJII_ISLANDS                 = 36,
    WORLD_MAP_FROM_AQUA_ROCK_ENTRANCE_SOUTH       = 37,
    WORLD_MAP_FROM_IZUMO                          = 38,
    WORLD_MAP_FROM_GAIA_ROCK_ENTRANCE             = 39,
    WORLD_MAP_FROM_CHAMPA                         = 40,
    WORLD_MAP_FROM_ANKOHL_RUINS_ENTRANCE          = 41,
    WORLD_MAP_FROM_SEA_OF_TIME_SWIRLS             = 42,
    WORLD_MAP_FROM_SEA_OF_TIME_POSEIDON_NORTHEAST = 43,
    WORLD_MAP_FROM_SEA_OF_TIME_POSEIDON_NORTH     = 44,
    WORLD_MAP_FROM_LEMURIA_ENTRANCE               = 45,
    WORLD_MAP_FROM_TUNDARIA_TOWER_ENTRANCE        = 46,
    WORLD_MAP_FROM_SOUTHWEST_ATTEKA_ISLET         = 47,
    WORLD_MAP_FROM_GONDOWAN_SETTLEMENT            = 48,
    WORLD_MAP_FROM_HESPERIA_SETTLEMENT            = 49,
    WORLD_MAP_FROM_KALT_ISLAND                    = 50,
    WORLD_MAP_FROM_MAGMA_ROCK_ENTRANCE            = 51,
    WORLD_MAP_FROM_ATTEKA_INLET_EAST              = 52,
    WORLD_MAP_FROM_ATTEKA_INLET_GEODE_NORTH       = 53,
    WORLD_MAP_FROM_CONTIGO                        = 54,
    WORLD_MAP_FROM_JUPITER_LIGHTHOUSE_ENTRANCE    = 55,
    WORLD_MAP_FROM_SHAMAN_VILLAGE_CAVE_WEST       = 56,
    WORLD_MAP_FROM_SHAMAN_VILLAGE_CAVE_EAST       = 57,
    WORLD_MAP_FROM_SHAMAN_VILLAGE                 = 58,
    WORLD_MAP_FROM_LOHO                           = 59,
    WORLD_MAP_FROM_NORTHERN_REACHES_SOUTH         = 60,
    WORLD_MAP_FROM_NORTHERN_REACHES_NORTH         = 61,
    WORLD_MAP_FROM_PROX_SOUTH_GATE                = 62,
    WORLD_MAP_FROM_PROX_NORTH                     = 63,
    WORLD_MAP_VENUS_COLLAPSE                      = 64, // From Idejima at the
                                                        // prologue's end: Venus
                                                        // Lighthouse is lit and
                                                        // falls, and the
                                                        // earthquake breaks
                                                        // Idejima away with
                                                        // Jenna, Kraden and
                                                        // Alex on it.
    WORLD_MAP_DRIFT_NORTH        = 65, // Once land comes in sight from Idejima
                                       // (IDEJIMA_TO_WORLD_MAP_NORTHEAST):
                                       // Idejima drifts north of the continent,
                                       // and a tidal wave rises behind it and
                                       // carries it away.
    WORLD_MAP_ALHAFRA_MANOR_VIEW = 67, // The view of Air's Rock from Alhafra's
                                       // manor, where the man gazing at it
                                       // sends the party.
    WORLD_MAP_FIRST_VOYAGE       = 68, // From the Lemurian Ship's main deck:
                                       // the party takes the tiller and learns
                                       // to sail.
    WORLD_MAP_SAIL_TO_DECK       = 69, // Once the Black Crystal is set in the
                                       // Lemurian Ship's engine
                                       // (scLemurianShipSetBlackCrystal): the
                                       // ship sails to its berth and the party
                                       // goes down to the deck.
    WORLD_MAP_AFTER_TILLER_TALK =
        71,                            // After the talk at the tiller
            // (LEMURIAN_SHIP_TILLER_TO_WORLD_MAP_AFTER_TALK),
            // where the ship lies at its berth.
    WORLD_MAP_JUPITER_BEACON               = 72, // From Jupiter Lighthouse's
                                                 // beacon once it is lit: the
                                                 // World Map shows the
                                                 // lighthouse shining, Piers
                                                 // marvels at it, and the party
                                                 // goes back up to the beacon.
    WORLD_MAP_IDEJIMA_DRIFTING             = 77, // After the collapse
                                                 // (WORLD_MAP_VENUS_COLLAPSE):
                                                 // the camera follows Idejima
                                                 // as it drifts away north.
    // From the Apojii Islands: the party, hidden in a trail of sparkles, is
    // carried across the sea to Aqua Rock.
    WORLD_MAP_CARRIED_TO_AQUA_ROCK         = 78,
    WORLD_MAP_FROM_NORTH_OSENIA_ISLET_B    = 80,
    WORLD_MAP_FROM_NORTH_OSENIA_ISLET_C    = 81,
    WORLD_MAP_FROM_OSENIA_CAVERN           = 82,
    WORLD_MAP_FROM_INDRA_CAVERN            = 83,
    WORLD_MAP_FROM_MARS_LIGHTHOUSE_OUTSIDE = 84,
    WORLD_MAP_FROM_GONDOWAN_CLIFFS_PASS_NORTH = 85,
    WORLD_MAP_FROM_GONDOWAN_CLIFFS_PASS_SOUTH = 86,
    WORLD_MAP_FROM_TREASURE_ISLE_ENTRANCE     = 87,
    WORLD_MAP_FROM_ATTEKA_CAVERN              = 88,
    WORLD_MAP_FROM_ANGARA_CAVERN              = 89,
};

// SceneIdWorldMap's exits.
enum
{
    WORLD_MAP_TO_IDEJIMA_SOUTHWEST              = 1,
    WORLD_MAP_TO_DAILA_SOUTH                    = 2,
    WORLD_MAP_TO_DAILA_NORTH                    = 3,
    WORLD_MAP_TO_KANDOREAN_TEMPLE_GATE          = 4,
    WORLD_MAP_TO_SHRINE_OF_THE_SEA_GOD_ENTRANCE = 5,
    WORLD_MAP_TO_DEHKAN_PLATEAU_ENTRANCE        = 6,
    WORLD_MAP_TO_DEHKAN_PLATEAU_TIGHTROPES      = 7,
    WORLD_MAP_TO_LEMURIAN_SHIP_MAIN_DECK_NORTH  = 8,
    WORLD_MAP_TO_MADRA                          = 9,
    WORLD_MAP_TO_MADRA_DRAWBRIDGE_SOUTH         = 10,
    WORLD_MAP_TO_MADRA_DRAWBRIDGE_NORTH         = 11,
    WORLD_MAP_TO_OSENIA_CLIFFS_WEST             = 12,
    WORLD_MAP_TO_OSENIA_CLIFFS_EAST             = 13,
    WORLD_MAP_TO_MIKASALLA                      = 14,
    WORLD_MAP_TO_GAROH_ENTRANCE                 = 15,
    WORLD_MAP_TO_AIRS_ROCK_ENTRANCE             = 16,
    WORLD_MAP_TO_YAMPI_DESERT_ENTRANCE          = 17,
    WORLD_MAP_TO_YAMPI_DESERT_SAND_SLIDES       = 18,
    WORLD_MAP_TO_YAMPI_DESERT_SOUTH_EXIT        = 19,
    WORLD_MAP_TO_ALHAFRA                        = 20,
    WORLD_MAP_TO_GONDOWAN_CLIFFS_A              = 21,
    WORLD_MAP_TO_GONDOWAN_CLIFFS_B              = 22,
    WORLD_MAP_TO_NARIBWE_SOUTH                  = 23,
    WORLD_MAP_TO_KIBOMBO_MOUNTAINS_SOUTH        = 25,
    WORLD_MAP_TO_KIBOMBO_MOUNTAINS_NORTH        = 26,
    WORLD_MAP_TO_KIBOMBO                        = 27,
    WORLD_MAP_TO_WEST_INDRA_ISLET               = 28,
    WORLD_MAP_TO_EAST_TUNDARIA_ISLET            = 29,
    WORLD_MAP_TO_NORTH_OSENIA_ISLET_A           = 30,
    WORLD_MAP_TO_SOUTHEAST_ANGARA_ISLET         = 31,
    WORLD_MAP_TO_SEA_OF_TIME_ISLET              = 32,
    WORLD_MAP_TO_YALLAM_SOUTH                   = 33,
    WORLD_MAP_TO_YALLAM_NORTH                   = 34,
    WORLD_MAP_TO_TAOPO_SWAMP_ENTRANCE           = 35,
    WORLD_MAP_TO_APOJII_ISLANDS                 = 36,
    WORLD_MAP_TO_AQUA_ROCK_ENTRANCE_SOUTH       = 37,
    WORLD_MAP_TO_IZUMO                          = 38,
    WORLD_MAP_TO_GAIA_ROCK_ENTRANCE             = 39,
    WORLD_MAP_TO_CHAMPA                         = 40,
    WORLD_MAP_TO_ANKOHL_RUINS_ENTRANCE          = 41,
    WORLD_MAP_TO_SEA_OF_TIME_SWIRLS             = 42,
    WORLD_MAP_TO_SEA_OF_TIME_POSEIDON_NORTHEAST = 43,
    WORLD_MAP_TO_SEA_OF_TIME_POSEIDON_NORTH     = 44,
    WORLD_MAP_TO_LEMURIA_ENTRANCE               = 45,
    WORLD_MAP_TO_TUNDARIA_TOWER_ENTRANCE        = 46,
    WORLD_MAP_TO_SOUTHWEST_ATTEKA_ISLET         = 47,
    WORLD_MAP_TO_GONDOWAN_SETTLEMENT            = 48,
    WORLD_MAP_TO_HESPERIA_SETTLEMENT            = 49,
    WORLD_MAP_TO_KALT_ISLAND                    = 50,
    WORLD_MAP_TO_MAGMA_ROCK_ENTRANCE            = 51,
    WORLD_MAP_TO_ATTEKA_INLET_EAST              = 52,
    WORLD_MAP_TO_ATTEKA_INLET_GEODE_NORTH       = 53,
    WORLD_MAP_TO_CONTIGO                        = 54,
    WORLD_MAP_TO_JUPITER_LIGHTHOUSE_ENTRANCE    = 55,
    WORLD_MAP_TO_SHAMAN_VILLAGE_CAVE_WEST       = 56,
    WORLD_MAP_TO_SHAMAN_VILLAGE_CAVE_EAST       = 57,
    WORLD_MAP_TO_SHAMAN_VILLAGE                 = 58,
    WORLD_MAP_TO_LOHO                           = 59,
    WORLD_MAP_TO_NORTHERN_REACHES_SOUTH         = 60,
    WORLD_MAP_TO_NORTHERN_REACHES_NORTH         = 61,
    WORLD_MAP_TO_PROX_SOUTH_GATE                = 62,
    WORLD_MAP_TO_PROX_NORTH                     = 63,
    WORLD_MAP_TO_IDEJIMA_NORTHEAST = 65, // As the tidal wave carries Idejima
                                         // away
                                         // (scWorldMapDriftNorthOfContinent):
                                         // to IDEJIMA_FROM_WORLD_MAP_SOUTH,
                                         // where Felix wakes on the island run
                                         // aground.
    WORLD_MAP_TO_LEMURIAN_SHIP_TILLER_TALK  = 66, // Once the ship reaches its
                                                  // berth
                                                  // (scWorldMapSailToShipDeck):
                                                  // to
                                                  // LEMURIAN_SHIP_TILLER_TALK.
    // At the end of Idejima's drift (scWorldMapShowIdejimaDrifting): to
    // IDEJIMA_AFTER_DRIFT.
    WORLD_MAP_TO_IDEJIMA_AFTER_DRIFT        = 77,
    WORLD_MAP_TO_AQUA_ROCK_ENTRANCE_NORTH   = 78,
    WORLD_MAP_TO_OSENIA_CAVERN              = 82,
    WORLD_MAP_TO_INDRA_CAVERN               = 83,
    WORLD_MAP_TO_MARS_LIGHTHOUSE_OUTSIDE    = 84,
    WORLD_MAP_TO_GONDOWAN_CLIFFS_PASS_NORTH = 85,
    WORLD_MAP_TO_GONDOWAN_CLIFFS_PASS_SOUTH = 86,
    WORLD_MAP_TO_TREASURE_ISLE_ENTRANCE     = 87,
    WORLD_MAP_TO_ATTEKA_CAVERN              = 88,
    WORLD_MAP_TO_ANGARA_CAVERN              = 89,
};

// SceneIdStaffCredit's entrances.
enum
{
    STAFF_CREDIT_FROM_PROX_SOUTH_GATE = 0,
    STAFF_CREDIT_FROM_MT_ALEPH_SUMMIT = 72, // Unused: from Mt. Aleph's summit
                                            // straight to the credits, which
                                            // open on the World Map by Jupiter
                                            // Lighthouse (mt_aleph_summit.c's
                                            // ENTRANCE_SKIP_TO_CREDITS).
};

// SceneIdVenusLighthouseEntrance's entrances.
enum
{
    VENUS_LIGHTHOUSE_ENTRANCE_FROM_SUHALLA_GATE_ROAD_EAST = 2,
    VENUS_LIGHTHOUSE_ENTRANCE_FROM_VENUS_LIGHTHOUSE       = 9,
    VENUS_LIGHTHOUSE_ENTRANCE_AFTER_DEFEAT = 98, // Where a battle lost in the
                                                 // prologue sends the party,
                                                 // from Suhalla Gate's three
                                                 // rooms and from the Ruffian's
                                                 // battle here: Jenna wakes by
                                                 // the door.
};

// SceneIdVenusLighthouseEntrance's exits.
enum
{
    VENUS_LIGHTHOUSE_ENTRANCE_TO_SUHALLA_GATE_ROAD_EAST = 1,
    VENUS_LIGHTHOUSE_ENTRANCE_TO_VENUS_LIGHTHOUSE_A     = 2,
};

// SceneIdVenusLighthouse's entrances.
enum
{
    VENUS_LIGHTHOUSE_FROM_VENUS_LIGHTHOUSE_ENTRANCE = 1,
    VENUS_LIGHTHOUSE_FROM_TITLE = 99, // Where the title's prologue sends Jenna:
                                      // the game opens here.
};

// SceneIdVenusLighthouse's exits.
enum
{
    VENUS_LIGHTHOUSE_TO_VENUS_LIGHTHOUSE_ENTRANCE = 1,
};

// SceneIdSuhallaGateRoad's entrances.
enum
{
    SUHALLA_GATE_ROAD_FROM_SUHALLA_GATE_CLIFFS_A          = 2,
    SUHALLA_GATE_ROAD_FROM_SUHALLA_GATE_CLIFFS_B          = 4,
    SUHALLA_GATE_ROAD_FROM_VENUS_LIGHTHOUSE_ENTRANCE_EAST = 5,
};

// SceneIdSuhallaGateRoad's exits.
enum
{
    SUHALLA_GATE_ROAD_TO_SUHALLA_GATE_CLIFFS_A          = 2,
    SUHALLA_GATE_ROAD_TO_SUHALLA_GATE_CLIFFS_B          = 4,
    SUHALLA_GATE_ROAD_TO_VENUS_LIGHTHOUSE_ENTRANCE_EAST = 5,
};

// SceneIdSuhallaGateCliffs's entrances.
enum
{
    SUHALLA_GATE_CLIFFS_FROM_SUHALLA_GATE_ROAD_A = 1,
    SUHALLA_GATE_CLIFFS_FROM_SUHALLA_GATE_ROAD_B = 4,
    SUHALLA_GATE_CLIFFS_FROM_GATEWAY_CAVE        = 5,
};

// SceneIdSuhallaGateCliffs's exits.
enum
{
    SUHALLA_GATE_CLIFFS_TO_SUHALLA_GATE_ROAD_A = 1,
    SUHALLA_GATE_CLIFFS_TO_SUHALLA_GATE_ROAD_B = 4,
    SUHALLA_GATE_CLIFFS_TO_GATEWAY_CAVE        = 5,
};

// SceneIdGatewayCave's entrances.
enum
{
    GATEWAY_CAVE_FROM_SUHALLA_GATE_CLIFFS = 1,
};

// SceneIdGatewayCave's exits.
enum
{
    GATEWAY_CAVE_TO_SUHALLA_GATE_CLIFFS = 1,
    GATEWAY_CAVE_TO_IDEJIMA             = 4,
};

// SceneIdIdejima's entrances.
enum
{
    IDEJIMA_FROM_WORLD_MAP_SOUTH     = 2,  // Where Felix wakes on the grass
                                           // once the tidal wave has run the
                                           // island aground near Daila; no door
                                           // of the World Map leads here, only
                                           // WORLD_MAP_TO_IDEJIMA_NORTHEAST at
                                           // the wave's end.
    IDEJIMA_FROM_WORLD_MAP_SOUTHWEST = 4,  // Back onto the island from the
                                           // World Map, at its west edge.
    IDEJIMA_FROM_GATEWAY_CAVE        = 11, // From the Gateway Cave, in the
                                           // prologue
                                           // (GATEWAY_CAVE_TO_IDEJIMA).
    IDEJIMA_AFTER_DRIFT              = 12, // Where the World Map leaves Idejima
                                           // after its drift
                                           // (scWorldMapShowIdejimaDrifting).
    IDEJIMA_RIDE_THE_TIDAL_WAVE      = 13, // Where the title sends Felix after
                                           // the prologue: Idejima rides the
                                           // tidal wave.
};

// SceneIdIdejima's exits.
enum
{
    IDEJIMA_TO_WORLD_MAP_SOUTHWEST      = 4,
    IDEJIMA_TO_WORLD_MAP_VENUS_COLLAPSE = 11, // Once Jenna, Kraden and Alex
                                              // wonder why the beacon is not
                                              // yet lit: to
                                              // WORLD_MAP_VENUS_COLLAPSE.
    IDEJIMA_TO_TITLE                    = 12, // Once Alex has found Felix and
                                              // Sheba washed up
                                              // (scIdejimaFindFelixAndSheba):
                                              // to TITLE_FROM_IDEJIMA.
    IDEJIMA_TO_WORLD_MAP_NORTHEAST      = 13, // Once Kraden sees the land is "a
                                              // new continent!"
                                              // (scIdejimaRideTheTidalWave): to
                                              // WORLD_MAP_DRIFT_NORTH.
};

// SceneIdDailaFlooded's entrances.
enum
{
    DAILA_FLOODED_FROM_DAILA_ROOMS_HOUSES_WEST      = 1,
    DAILA_FLOODED_FROM_DAILA_ROOMS_HOUSES_NORTHWEST = 2,
    DAILA_FLOODED_FROM_DAILA_ROOMS_HOUSES_NORTHEAST = 3,
    DAILA_FLOODED_FROM_DAILA_ROOMS_HOUSES_EAST      = 4,
    DAILA_FLOODED_FROM_DAILA_ROOMS_HOUSES_SOUTHWEST = 5,
    DAILA_FLOODED_FROM_DAILA_ROOMS_HOUSES_SOUTHEAST = 6,
    DAILA_FLOODED_FROM_DAILA_ROOMS_SANCTUM          = 7,
    DAILA_FLOODED_FROM_WORLD_MAP_SOUTH              = 8,
    DAILA_FLOODED_FROM_WORLD_MAP_NORTH              = 9,
};

// SceneIdDailaFlooded's exits.
enum
{
    DAILA_FLOODED_TO_DAILA_ROOMS_HOUSES_WEST      = 1,
    DAILA_FLOODED_TO_DAILA_ROOMS_HOUSES_NORTHWEST = 2,
    DAILA_FLOODED_TO_DAILA_ROOMS_HOUSES_NORTHEAST = 3,
    DAILA_FLOODED_TO_DAILA_ROOMS_HOUSES_EAST      = 4,
    DAILA_FLOODED_TO_DAILA_ROOMS_HOUSES_SOUTHWEST = 5,
    DAILA_FLOODED_TO_DAILA_ROOMS_HOUSES_SOUTHEAST = 6,
    DAILA_FLOODED_TO_DAILA_ROOMS_SANCTUM          = 7,
    DAILA_FLOODED_TO_WORLD_MAP_SOUTH              = 8,
    DAILA_FLOODED_TO_WORLD_MAP_NORTH              = 9,
};

// SceneIdDailaRoomsHouses's entrances.
enum
{
    DAILA_ROOMS_HOUSES_FROM_DAILA_WEST         = 1,
    DAILA_ROOMS_HOUSES_FROM_DAILA_NORTHWEST    = 2,
    DAILA_ROOMS_HOUSES_FROM_DAILA_NORTHEAST    = 3,
    DAILA_ROOMS_HOUSES_FROM_DAILA_EAST         = 4,
    DAILA_ROOMS_HOUSES_FROM_DAILA_SOUTHWEST    = 5,
    DAILA_ROOMS_HOUSES_FROM_DAILA_SOUTHEAST    = 6,
    DAILA_ROOMS_HOUSES_FROM_NORTH_OSENIA_ISLET = 7,
};

// SceneIdDailaRoomsHouses's exits.
enum
{
    DAILA_ROOMS_HOUSES_TO_DAILA_WEST         = 1,
    DAILA_ROOMS_HOUSES_TO_DAILA_NORTHWEST    = 2,
    DAILA_ROOMS_HOUSES_TO_DAILA_NORTHEAST    = 3,
    DAILA_ROOMS_HOUSES_TO_DAILA_EAST         = 4,
    DAILA_ROOMS_HOUSES_TO_DAILA_SOUTHWEST    = 5,
    DAILA_ROOMS_HOUSES_TO_DAILA_SOUTHEAST    = 6,
    DAILA_ROOMS_HOUSES_TO_NORTH_OSENIA_ISLET = 7,
};

// SceneIdDailaRoomsSanctum's entrances.
enum
{
    DAILA_ROOMS_SANCTUM_FROM_DAILA = 1,
};

// SceneIdDailaRoomsSanctum's exits.
enum
{
    DAILA_ROOMS_SANCTUM_TO_DAILA = 1,
};

// SceneIdDaila's entrances.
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

// SceneIdKandoreanTempleLifts's entrances.
enum
{
    KANDOREAN_TEMPLE_LIFTS_FROM_KANDOREAN_TEMPLE_FOG_WEST        = 1,
    KANDOREAN_TEMPLE_LIFTS_FROM_KANDOREAN_TEMPLE_FOG_EAST        = 2,
    KANDOREAN_TEMPLE_LIFTS_FROM_KANDOREAN_TEMPLE_CURRENT         = 3,
    KANDOREAN_TEMPLE_LIFTS_FROM_KANDOREAN_TEMPLE_VENTS_NORTH     = 4,
    KANDOREAN_TEMPLE_LIFTS_FROM_KANDOREAN_TEMPLE_VENTS_WEST_LIFT = 5,
    KANDOREAN_TEMPLE_LIFTS_FROM_KANDOREAN_TEMPLE_VENTS_EAST_LIFT = 6,
};

// SceneIdKandoreanTempleLifts's exits.
enum
{
    KANDOREAN_TEMPLE_LIFTS_TO_KANDOREAN_TEMPLE_FOG_WEST        = 1,
    KANDOREAN_TEMPLE_LIFTS_TO_KANDOREAN_TEMPLE_FOG_EAST        = 2,
    KANDOREAN_TEMPLE_LIFTS_TO_KANDOREAN_TEMPLE_CURRENT         = 3,
    KANDOREAN_TEMPLE_LIFTS_TO_KANDOREAN_TEMPLE_VENTS_NORTH     = 4,
    KANDOREAN_TEMPLE_LIFTS_TO_KANDOREAN_TEMPLE_VENTS_SHAFT     = 5,
    KANDOREAN_TEMPLE_LIFTS_TO_KANDOREAN_TEMPLE_VENTS_WEST_LIFT = 6,
    KANDOREAN_TEMPLE_LIFTS_TO_KANDOREAN_TEMPLE_VENTS_EAST_LIFT = 7,
};

// SceneIdKandoreanTempleMimic's entrances.
enum
{
    KANDOREAN_TEMPLE_MIMIC_FROM_KANDOREAN_TEMPLE_POI          = 1,
    KANDOREAN_TEMPLE_MIMIC_FROM_KANDOREAN_TEMPLE_FOG_SOUTH    = 2,
    KANDOREAN_TEMPLE_MIMIC_FROM_KANDOREAN_TEMPLE_CHESTBEATERS = 3,
    KANDOREAN_TEMPLE_MIMIC_FROM_KANDOREAN_TEMPLE_FOG_NORTH    = 4,
};

// SceneIdKandoreanTempleMimic's exits.
enum
{
    KANDOREAN_TEMPLE_MIMIC_TO_KANDOREAN_TEMPLE_POI          = 1,
    KANDOREAN_TEMPLE_MIMIC_TO_KANDOREAN_TEMPLE_FOG_SOUTH    = 2,
    KANDOREAN_TEMPLE_MIMIC_TO_KANDOREAN_TEMPLE_CHESTBEATERS = 3,
    KANDOREAN_TEMPLE_MIMIC_TO_KANDOREAN_TEMPLE_FOG_NORTH    = 4,
};

// SceneIdKandoreanTempleChestbeaters's entrances.
enum
{
    KANDOREAN_TEMPLE_CHESTBEATERS_FROM_KANDOREAN_TEMPLE_MIMIC = 1,
    KANDOREAN_TEMPLE_CHESTBEATERS_FROM_KANDOREAN_TEMPLE_POI   = 2,
};

// SceneIdKandoreanTempleChestbeaters's exits.
enum
{
    KANDOREAN_TEMPLE_CHESTBEATERS_TO_KANDOREAN_TEMPLE_MIMIC = 1,
    KANDOREAN_TEMPLE_CHESTBEATERS_TO_KANDOREAN_TEMPLE_POI   = 2,
};

// SceneIdKandoreanTempleVents's entrances.
enum
{
    KANDOREAN_TEMPLE_VENTS_FROM_KANDOREAN_TEMPLE_CURRENT         = 1,
    KANDOREAN_TEMPLE_VENTS_FROM_KANDOREAN_TEMPLE_LIFTS_NORTH     = 2,
    KANDOREAN_TEMPLE_VENTS_FROM_KANDOREAN_TEMPLE_LIFTS_WEST_LIFT = 3,
    KANDOREAN_TEMPLE_VENTS_FROM_KANDOREAN_TEMPLE_LIFTS_EAST_LIFT = 4,
    KANDOREAN_TEMPLE_VENTS_FROM_KANDOREAN_TEMPLE_LIFTS_SHAFT     = 5,
};

// SceneIdKandoreanTempleVents's exits.
enum
{
    KANDOREAN_TEMPLE_VENTS_TO_KANDOREAN_TEMPLE_CURRENT         = 1,
    KANDOREAN_TEMPLE_VENTS_TO_KANDOREAN_TEMPLE_LIFTS_NORTH     = 2,
    KANDOREAN_TEMPLE_VENTS_TO_KANDOREAN_TEMPLE_LIFTS_WEST_LIFT = 3,
    KANDOREAN_TEMPLE_VENTS_TO_KANDOREAN_TEMPLE_LIFTS_EAST_LIFT = 4,
};

// SceneIdKandoreanTempleStream's entrances.
enum
{
    KANDOREAN_TEMPLE_STREAM_FROM_KANDOREAN_TEMPLE_GATE_WEST = 1,
    KANDOREAN_TEMPLE_STREAM_FROM_KANDOREAN_TEMPLE_GATE_EAST = 2,
};

// SceneIdKandoreanTempleStream's exits.
enum
{
    KANDOREAN_TEMPLE_STREAM_TO_KANDOREAN_TEMPLE_GATE_WEST = 1,
    KANDOREAN_TEMPLE_STREAM_TO_KANDOREAN_TEMPLE_GATE_EAST = 2,
};

// SceneIdKandoreanTempleCurrent's entrances.
enum
{
    KANDOREAN_TEMPLE_CURRENT_FROM_KANDOREAN_TEMPLE_LIFTS = 1,
    KANDOREAN_TEMPLE_CURRENT_FROM_KANDOREAN_TEMPLE_VENTS = 2,
};

// SceneIdKandoreanTempleCurrent's exits.
enum
{
    KANDOREAN_TEMPLE_CURRENT_TO_KANDOREAN_TEMPLE_LIFTS = 1,
    KANDOREAN_TEMPLE_CURRENT_TO_KANDOREAN_TEMPLE_VENTS = 2,
};

// SceneIdKandoreanTempleFog's entrances.
enum
{
    KANDOREAN_TEMPLE_FOG_FROM_KANDOREAN_TEMPLE_LIFTS_WEST  = 1,
    KANDOREAN_TEMPLE_FOG_FROM_KANDOREAN_TEMPLE_MIMIC_NORTH = 2,
    KANDOREAN_TEMPLE_FOG_FROM_KANDOREAN_TEMPLE_LIFTS_EAST  = 3,
    KANDOREAN_TEMPLE_FOG_FROM_KANDOREAN_TEMPLE_MIMIC_SOUTH = 4,
};

// SceneIdKandoreanTempleFog's exits.
enum
{
    KANDOREAN_TEMPLE_FOG_TO_KANDOREAN_TEMPLE_LIFTS_WEST  = 1,
    KANDOREAN_TEMPLE_FOG_TO_KANDOREAN_TEMPLE_MIMIC_NORTH = 2,
    KANDOREAN_TEMPLE_FOG_TO_KANDOREAN_TEMPLE_LIFTS_EAST  = 3,
    KANDOREAN_TEMPLE_FOG_TO_KANDOREAN_TEMPLE_MIMIC_SOUTH = 4,
};

// SceneIdKandoreanTempleGate's entrances.
enum
{
    KANDOREAN_TEMPLE_GATE_FROM_WORLD_MAP                    = 1,
    KANDOREAN_TEMPLE_GATE_FROM_KANDOREAN_TEMPLE_POI         = 2,
    KANDOREAN_TEMPLE_GATE_FROM_KANDOREAN_TEMPLE_STREAM_WEST = 3,
    KANDOREAN_TEMPLE_GATE_FROM_KANDOREAN_TEMPLE_STREAM_EAST = 4,
};

// SceneIdKandoreanTempleGate's exits.
enum
{
    KANDOREAN_TEMPLE_GATE_TO_WORLD_MAP                    = 1,
    KANDOREAN_TEMPLE_GATE_TO_KANDOREAN_TEMPLE_POI         = 2,
    KANDOREAN_TEMPLE_GATE_TO_KANDOREAN_TEMPLE_STREAM_WEST = 3,
    KANDOREAN_TEMPLE_GATE_TO_KANDOREAN_TEMPLE_STREAM_EAST = 4,
};

// SceneIdKandoreanTemplePoi's entrances.
enum
{
    KANDOREAN_TEMPLE_POI_FROM_KANDOREAN_TEMPLE_GATE         = 1,
    KANDOREAN_TEMPLE_POI_FROM_KANDOREAN_TEMPLE_CHESTBEATERS = 8,
    KANDOREAN_TEMPLE_POI_FROM_KANDOREAN_TEMPLE_MIMIC        = 9,
};

// SceneIdKandoreanTemplePoi's exits.
enum
{
    KANDOREAN_TEMPLE_POI_TO_KANDOREAN_TEMPLE_GATE         = 1,
    KANDOREAN_TEMPLE_POI_TO_KANDOREAN_TEMPLE_CHESTBEATERS = 8,
    KANDOREAN_TEMPLE_POI_TO_KANDOREAN_TEMPLE_MIMIC        = 9,
};

// SceneIdShrineOfTheSeaGodEntrance's entrances.
enum
{
    SHRINE_OF_THE_SEA_GOD_ENTRANCE_FROM_SHRINE_OF_THE_SEA_GOD_CROSSROADS = 1,
    SHRINE_OF_THE_SEA_GOD_ENTRANCE_FROM_SHRINE_OF_THE_SEA_GOD_SIDE_ROOM  = 2,
    SHRINE_OF_THE_SEA_GOD_ENTRANCE_FROM_WORLD_MAP                        = 3,
};

// SceneIdShrineOfTheSeaGodEntrance's exits.
enum
{
    SHRINE_OF_THE_SEA_GOD_ENTRANCE_TO_SHRINE_OF_THE_SEA_GOD_CROSSROADS = 1,
    SHRINE_OF_THE_SEA_GOD_ENTRANCE_TO_SHRINE_OF_THE_SEA_GOD_SIDE_ROOM  = 2,
    SHRINE_OF_THE_SEA_GOD_ENTRANCE_TO_WORLD_MAP                        = 3,
};

// SceneIdShrineOfTheSeaGodSideRoom's entrances.
enum
{
    SHRINE_OF_THE_SEA_GOD_SIDE_ROOM_FROM_SHRINE_OF_THE_SEA_GOD_ENTRANCE = 1,
};

// SceneIdShrineOfTheSeaGodSideRoom's exits.
enum
{
    SHRINE_OF_THE_SEA_GOD_SIDE_ROOM_TO_SHRINE_OF_THE_SEA_GOD_ENTRANCE = 1,
};

// SceneIdShrineOfTheSeaGodCrossroads's entrances.
enum
{
    SHRINE_OF_THE_SEA_GOD_CROSSROADS_FROM_SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES =
        1,
    SHRINE_OF_THE_SEA_GOD_CROSSROADS_FROM_SHRINE_OF_THE_SEA_GOD_ISLAND_WEST = 2,
    SHRINE_OF_THE_SEA_GOD_CROSSROADS_FROM_SHRINE_OF_THE_SEA_GOD_ISLAND_EAST = 3,
    SHRINE_OF_THE_SEA_GOD_CROSSROADS_FROM_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS  = 4,
    SHRINE_OF_THE_SEA_GOD_CROSSROADS_FROM_SHRINE_OF_THE_SEA_GOD_ENTRANCE    = 5,
};

// SceneIdShrineOfTheSeaGodCrossroads's exits.
enum
{
    SHRINE_OF_THE_SEA_GOD_CROSSROADS_TO_SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES =
        1,
    SHRINE_OF_THE_SEA_GOD_CROSSROADS_TO_SHRINE_OF_THE_SEA_GOD_ISLAND_WEST = 2,
    SHRINE_OF_THE_SEA_GOD_CROSSROADS_TO_SHRINE_OF_THE_SEA_GOD_ISLAND_EAST = 3,
    SHRINE_OF_THE_SEA_GOD_CROSSROADS_TO_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS  = 4,
    SHRINE_OF_THE_SEA_GOD_CROSSROADS_TO_SHRINE_OF_THE_SEA_GOD_ENTRANCE    = 5,
};

// SceneIdShrineOfTheSeaGodFootprints's entrances.
enum
{
    SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_FROM_SHRINE_OF_THE_SEA_GOD_CROSSROADS = 1,
    SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_FROM_SHRINE_OF_THE_SEA_GOD_BREATH_NORTHEAST =
        2,
    SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_FROM_SHRINE_OF_THE_SEA_GOD_BREATH_SOUTHEAST =
        3,
    SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_FROM_SHRINE_OF_THE_SEA_GOD_BREATH_WEST = 4,
};

// SceneIdShrineOfTheSeaGodFootprints's exits.
enum
{
    SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_TO_SHRINE_OF_THE_SEA_GOD_CROSSROADS = 1,
    SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_TO_SHRINE_OF_THE_SEA_GOD_BREATH_NORTHEAST =
        2,
    SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_TO_SHRINE_OF_THE_SEA_GOD_BREATH_SOUTHEAST =
        3,
    SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_TO_SHRINE_OF_THE_SEA_GOD_BREATH_WEST = 4,
};

// SceneIdShrineOfTheSeaGodBreath's entrances.
enum
{
    SHRINE_OF_THE_SEA_GOD_BREATH_FROM_SHRINE_OF_THE_SEA_GOD_EXTERIOR = 1,
    SHRINE_OF_THE_SEA_GOD_BREATH_FROM_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_NORTHEAST =
        2,
    SHRINE_OF_THE_SEA_GOD_BREATH_FROM_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_WEST = 3,
    SHRINE_OF_THE_SEA_GOD_BREATH_FROM_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SOUTHEAST =
        4,
};

// SceneIdShrineOfTheSeaGodBreath's exits.
enum
{
    SHRINE_OF_THE_SEA_GOD_BREATH_TO_SHRINE_OF_THE_SEA_GOD_EXTERIOR = 1,
    SHRINE_OF_THE_SEA_GOD_BREATH_TO_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_NORTHEAST =
        2,
    SHRINE_OF_THE_SEA_GOD_BREATH_TO_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_WEST = 3,
    SHRINE_OF_THE_SEA_GOD_BREATH_TO_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SOUTHEAST =
        4,
};

// SceneIdShrineOfTheSeaGodExterior's entrances.
enum
{
    SHRINE_OF_THE_SEA_GOD_EXTERIOR_FROM_SHRINE_OF_THE_SEA_GOD_BREATH = 1,
    SHRINE_OF_THE_SEA_GOD_EXTERIOR_FROM_SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES =
        2,
};

// SceneIdShrineOfTheSeaGodExterior's exits.
enum
{
    SHRINE_OF_THE_SEA_GOD_EXTERIOR_TO_SHRINE_OF_THE_SEA_GOD_BREATH         = 1,
    SHRINE_OF_THE_SEA_GOD_EXTERIOR_TO_SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES = 2,
};

// SceneIdShrineOfTheSeaGodBrokenBridges's entrances.
enum
{
    SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES_FROM_SHRINE_OF_THE_SEA_GOD_EXTERIOR =
        1,
    SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES_FROM_SHRINE_OF_THE_SEA_GOD_CROSSROADS =
        2,
};

// SceneIdShrineOfTheSeaGodBrokenBridges's exits.
enum
{
    SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES_TO_SHRINE_OF_THE_SEA_GOD_EXTERIOR = 1,
    SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES_TO_SHRINE_OF_THE_SEA_GOD_CROSSROADS =
        2,
};

// SceneIdShrineOfTheSeaGodIsland's entrances.
enum
{
    SHRINE_OF_THE_SEA_GOD_ISLAND_FROM_SHRINE_OF_THE_SEA_GOD_CROSSROADS_WEST = 1,
    SHRINE_OF_THE_SEA_GOD_ISLAND_FROM_SHRINE_OF_THE_SEA_GOD_CROSSROADS_EAST = 2,
    SHRINE_OF_THE_SEA_GOD_ISLAND_FROM_SHRINE_OF_THE_SEA_GOD_STATUE          = 3,
};

// SceneIdShrineOfTheSeaGodIsland's exits.
enum
{
    SHRINE_OF_THE_SEA_GOD_ISLAND_TO_SHRINE_OF_THE_SEA_GOD_CROSSROADS_WEST = 1,
    SHRINE_OF_THE_SEA_GOD_ISLAND_TO_SHRINE_OF_THE_SEA_GOD_CROSSROADS_EAST = 2,
    SHRINE_OF_THE_SEA_GOD_ISLAND_TO_SHRINE_OF_THE_SEA_GOD_STATUE          = 3,
};

// SceneIdShrineOfTheSeaGodStatue's entrances.
enum
{
    SHRINE_OF_THE_SEA_GOD_STATUE_FROM_SHRINE_OF_THE_SEA_GOD_ISLAND        = 1,
    SHRINE_OF_THE_SEA_GOD_STATUE_FROM_SHRINE_OF_THE_SEA_GOD_LADDERS_SOUTH = 2,
};

// SceneIdShrineOfTheSeaGodStatue's exits.
enum
{
    SHRINE_OF_THE_SEA_GOD_STATUE_TO_SHRINE_OF_THE_SEA_GOD_ISLAND        = 1,
    SHRINE_OF_THE_SEA_GOD_STATUE_TO_SHRINE_OF_THE_SEA_GOD_LADDERS_SOUTH = 2,
};

// SceneIdShrineOfTheSeaGodLadders's entrances.
enum
{
    SHRINE_OF_THE_SEA_GOD_LADDERS_FROM_SHRINE_OF_THE_SEA_GOD_STATUE_NORTH = 40,
    SHRINE_OF_THE_SEA_GOD_LADDERS_FROM_SHRINE_OF_THE_SEA_GOD_RIGHT_PRONG_EAST =
        41,
};

// SceneIdShrineOfTheSeaGodLadders's exits.
enum
{
    SHRINE_OF_THE_SEA_GOD_LADDERS_TO_SHRINE_OF_THE_SEA_GOD_STATUE_SOUTH     = 1,
    SHRINE_OF_THE_SEA_GOD_LADDERS_TO_SHRINE_OF_THE_SEA_GOD_RIGHT_PRONG_WEST = 2,
};

// SceneIdShrineOfTheSeaGodRightProng's entrances.
enum
{
    SHRINE_OF_THE_SEA_GOD_RIGHT_PRONG_FROM_SHRINE_OF_THE_SEA_GOD_LADDERS_WEST =
        40,
};

// SceneIdShrineOfTheSeaGodRightProng's exits.
enum
{
    SHRINE_OF_THE_SEA_GOD_RIGHT_PRONG_TO_SHRINE_OF_THE_SEA_GOD_LADDERS_EAST = 1,
};

// SceneIdDehkanPlateauEntrance's entrances.
enum
{
    DEHKAN_PLATEAU_ENTRANCE_FROM_WORLD_MAP                      = 1,
    DEHKAN_PLATEAU_ENTRANCE_FROM_DEHKAN_PLATEAU_CAVES_WEST_A    = 2,
    DEHKAN_PLATEAU_ENTRANCE_FROM_DEHKAN_PLATEAU_CAVES_WEST_B    = 3,
    DEHKAN_PLATEAU_ENTRANCE_FROM_DEHKAN_PLATEAU_CAVES_SOUTHEAST = 4,
    DEHKAN_PLATEAU_ENTRANCE_FROM_DEHKAN_PLATEAU_PILLARS         = 5,
};

// SceneIdDehkanPlateauEntrance's exits.
enum
{
    DEHKAN_PLATEAU_ENTRANCE_TO_WORLD_MAP                      = 1,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_WEST_A    = 2,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_WEST_B    = 3,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_SOUTHEAST = 4,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_PILLARS         = 5,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_WEST_C    = 11,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_WEST_D    = 12,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_WEST_E    = 13,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_WEST_F    = 14,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_WEST_G    = 15,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_A    = 16,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_B    = 17,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_C    = 18,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_D    = 19,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_E    = 20,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_F    = 21,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_G    = 22,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_H    = 23,
    DEHKAN_PLATEAU_ENTRANCE_TO_DEHKAN_PLATEAU_CAVES_EAST_I    = 24,
};

// SceneIdDehkanPlateauPillars's entrances.
enum
{
    DEHKAN_PLATEAU_PILLARS_FROM_DEHKAN_PLATEAU_ENTRANCE          = 1,
    DEHKAN_PLATEAU_PILLARS_FROM_DEHKAN_PLATEAU_CAVES_EAST        = 2,
    DEHKAN_PLATEAU_PILLARS_FROM_DEHKAN_PLATEAU_CAVES_SOUTHEAST_A = 3,
    DEHKAN_PLATEAU_PILLARS_FROM_DEHKAN_PLATEAU_TIGHTROPES        = 4,
};

// SceneIdDehkanPlateauPillars's exits.
enum
{
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_ENTRANCE          = 1,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_EAST        = 2,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_SOUTHEAST_A = 3,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_TIGHTROPES        = 4,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_SOUTHEAST_C = 14,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_NORTHWEST_A = 15,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_WEST_A      = 16,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_NORTHWEST_B = 17,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_WEST_B      = 18,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_WEST_C      = 19,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_NORTHWEST_C = 20,
    DEHKAN_PLATEAU_PILLARS_TO_DEHKAN_PLATEAU_CAVES_SOUTHEAST_B = 21,
};

// SceneIdDehkanPlateauTightropes's entrances.
enum
{
    DEHKAN_PLATEAU_TIGHTROPES_FROM_DEHKAN_PLATEAU_PILLARS              = 1,
    DEHKAN_PLATEAU_TIGHTROPES_FROM_DEHKAN_PLATEAU_CAVES_NORTH          = 2,
    DEHKAN_PLATEAU_TIGHTROPES_FROM_DEHKAN_PLATEAU_POUND_CUBE_NORTHEAST = 3,
    DEHKAN_PLATEAU_TIGHTROPES_FROM_DEHKAN_PLATEAU_POUND_CUBE_SOUTHWEST = 4,
    DEHKAN_PLATEAU_TIGHTROPES_FROM_DEHKAN_PLATEAU_POUND_CUBE_SOUTH     = 5,
    DEHKAN_PLATEAU_TIGHTROPES_FROM_WORLD_MAP                           = 6,
};

// SceneIdDehkanPlateauTightropes's exits.
enum
{
    DEHKAN_PLATEAU_TIGHTROPES_TO_DEHKAN_PLATEAU_PILLARS              = 1,
    DEHKAN_PLATEAU_TIGHTROPES_TO_DEHKAN_PLATEAU_CAVES_NORTH          = 2,
    DEHKAN_PLATEAU_TIGHTROPES_TO_DEHKAN_PLATEAU_POUND_CUBE_NORTHEAST = 3,
    DEHKAN_PLATEAU_TIGHTROPES_TO_DEHKAN_PLATEAU_POUND_CUBE_SOUTHWEST = 4,
    DEHKAN_PLATEAU_TIGHTROPES_TO_DEHKAN_PLATEAU_POUND_CUBE_SOUTH     = 5,
    DEHKAN_PLATEAU_TIGHTROPES_TO_WORLD_MAP                           = 6,
    DEHKAN_PLATEAU_TIGHTROPES_TO_DEHKAN_PLATEAU_CAVES_SOUTHWEST      = 12,
    DEHKAN_PLATEAU_TIGHTROPES_TO_DEHKAN_PLATEAU_CAVES_SOUTH_A        = 13,
    DEHKAN_PLATEAU_TIGHTROPES_TO_DEHKAN_PLATEAU_CAVES_NORTHEAST      = 14,
    DEHKAN_PLATEAU_TIGHTROPES_TO_DEHKAN_PLATEAU_CAVES_SOUTH_B        = 15,
    DEHKAN_PLATEAU_TIGHTROPES_TO_DEHKAN_PLATEAU_POUND_CUBE_NORTHWEST = 16,
    DEHKAN_PLATEAU_TIGHTROPES_TO_DEHKAN_PLATEAU_POUND_CUBE_NORTH     = 17,
};

// SceneIdDehkanPlateauCaves's entrances.
enum
{
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_ENTRANCE_WEST_A      = 1,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_ENTRANCE_WEST_B      = 2,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_TIGHTROPES_NORTH     = 3,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_ENTRANCE_SOUTHEAST   = 4,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_PILLARS_SOUTHEAST_A  = 5,
    DEHKAN_PLATEAU_CAVES_FROM_DEHKAN_PLATEAU_PILLARS_EAST         = 6,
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

// SceneIdDehkanPlateauCaves's exits.
enum
{
    DEHKAN_PLATEAU_CAVES_TO_DEHKAN_PLATEAU_ENTRANCE_WEST_A     = 1,
    DEHKAN_PLATEAU_CAVES_TO_DEHKAN_PLATEAU_ENTRANCE_WEST_B     = 2,
    DEHKAN_PLATEAU_CAVES_TO_DEHKAN_PLATEAU_TIGHTROPES_NORTH    = 3,
    DEHKAN_PLATEAU_CAVES_TO_DEHKAN_PLATEAU_ENTRANCE_SOUTHEAST  = 4,
    DEHKAN_PLATEAU_CAVES_TO_DEHKAN_PLATEAU_PILLARS_SOUTHEAST_A = 5,
    DEHKAN_PLATEAU_CAVES_TO_DEHKAN_PLATEAU_PILLARS_EAST        = 6,
};

// SceneIdDehkanPlateauPoundCube's entrances.
enum
{
    DEHKAN_PLATEAU_POUND_CUBE_FROM_DEHKAN_PLATEAU_TIGHTROPES_NORTHEAST = 1,
    DEHKAN_PLATEAU_POUND_CUBE_FROM_DEHKAN_PLATEAU_CANNON_WEST_A        = 2,
    DEHKAN_PLATEAU_POUND_CUBE_FROM_DEHKAN_PLATEAU_CANNON_NORTHEAST_A   = 3,
    DEHKAN_PLATEAU_POUND_CUBE_FROM_DEHKAN_PLATEAU_TIGHTROPES_SOUTHWEST = 4,
    DEHKAN_PLATEAU_POUND_CUBE_FROM_DEHKAN_PLATEAU_TIGHTROPES_SOUTH     = 5,
    DEHKAN_PLATEAU_POUND_CUBE_FROM_DEHKAN_PLATEAU_CANNON_SOUTHEAST_A   = 6,
    DEHKAN_PLATEAU_POUND_CUBE_FROM_DEHKAN_PLATEAU_TIGHTROPES_NORTHWEST = 36,
    DEHKAN_PLATEAU_POUND_CUBE_FROM_DEHKAN_PLATEAU_TIGHTROPES_NORTH     = 37,
};

// SceneIdDehkanPlateauPoundCube's exits.
enum
{
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_TIGHTROPES_NORTHEAST = 1,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_WEST_A        = 2,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_NORTHEAST_A   = 3,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_TIGHTROPES_SOUTHWEST = 4,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_TIGHTROPES_SOUTH     = 5,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_SOUTHEAST_A   = 6,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_NORTHWEST_A   = 18,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_WEST_B        = 19,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_SOUTHWEST_A   = 20,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_NORTHWEST_B   = 21,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_NORTH_A       = 22,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_NORTH_B       = 23,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_SOUTHWEST_B   = 24,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_WEST_C        = 25,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_SOUTHWEST_C   = 26,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_SOUTH_A       = 27,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_NORTH_C       = 28,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_NORTH_D       = 29,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_NORTHEAST_B   = 30,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_SOUTH_B       = 31,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_EAST          = 32,
    DEHKAN_PLATEAU_POUND_CUBE_TO_DEHKAN_PLATEAU_CANNON_SOUTHEAST_B   = 33,
};

// SceneIdDehkanPlateauCannon's entrances.
enum
{
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_WEST_A      = 1,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_NORTHEAST_A = 2,
    DEHKAN_PLATEAU_CANNON_FROM_DEHKAN_PLATEAU_POUND_CUBE_SOUTHEAST_A = 3,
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

// SceneIdDehkanPlateauCannon's exits.
enum
{
    DEHKAN_PLATEAU_CANNON_TO_DEHKAN_PLATEAU_POUND_CUBE_WEST_A      = 1,
    DEHKAN_PLATEAU_CANNON_TO_DEHKAN_PLATEAU_POUND_CUBE_NORTHEAST_A = 2,
    DEHKAN_PLATEAU_CANNON_TO_DEHKAN_PLATEAU_POUND_CUBE_SOUTHEAST_A = 3,
};

// SceneIdLemurianShipCabins's entrances.
enum
{
    LEMURIAN_SHIP_CABINS_FROM_LEMURIAN_SHIP_MAIN_DECK              = 1,
    LEMURIAN_SHIP_CABINS_FROM_LEMURIAN_SHIP_AQUA_HYDRA_NORTHWEST_A = 8,
    LEMURIAN_SHIP_CABINS_FROM_LEMURIAN_SHIP_AQUA_HYDRA_NORTH_A     = 9,
    LEMURIAN_SHIP_CABINS_FROM_LEMURIAN_SHIP_AQUA_HYDRA_WEST_A      = 14,
    LEMURIAN_SHIP_CABINS_FROM_LEMURIAN_SHIP_AQUA_HYDRA_NORTHEAST_A = 15,
    LEMURIAN_SHIP_CABINS_FROM_STAIR_ROOM                           = 19,
    LEMURIAN_SHIP_CABINS_FROM_LEMURIAN_SHIP_AQUA_HYDRA_EAST_B      = 20,
};

// SceneIdLemurianShipCabins's exits.
enum
{
    LEMURIAN_SHIP_CABINS_TO_LEMURIAN_SHIP_MAIN_DECK              = 1,
    LEMURIAN_SHIP_CABINS_TO_LEMURIAN_SHIP_AQUA_HYDRA_NORTHWEST_A = 8,
    LEMURIAN_SHIP_CABINS_TO_LEMURIAN_SHIP_AQUA_HYDRA_NORTH_A     = 9,
    LEMURIAN_SHIP_CABINS_TO_LEMURIAN_SHIP_AQUA_HYDRA_WEST_A      = 14,
    LEMURIAN_SHIP_CABINS_TO_LEMURIAN_SHIP_AQUA_HYDRA_NORTHEAST_A = 15,
    LEMURIAN_SHIP_CABINS_TO_LEMURIAN_SHIP_AQUA_HYDRA_EAST_A      = 19,
};

// SceneIdLemurianShipAquaHydra's entrances.
enum
{
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_NORTHWEST_A = 1,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_NORTH_A     = 2,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_WEST_A      = 3,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_NORTHEAST_A = 4,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_EAST        = 10,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_SOUTHWEST   = 11,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_SOUTH_A     = 12,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_SOUTH_B     = 13,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_SOUTH_C     = 14,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_NORTHWEST_B = 16,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_NORTH_B     = 17,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_WEST_B      = 18,
    LEMURIAN_SHIP_AQUA_HYDRA_FROM_LEMURIAN_SHIP_CABINS_NORTHEAST_B = 20,
};

// SceneIdLemurianShipAquaHydra's exits.
enum
{
    LEMURIAN_SHIP_AQUA_HYDRA_TO_LEMURIAN_SHIP_CABINS_NORTHWEST_A = 1,
    LEMURIAN_SHIP_AQUA_HYDRA_TO_LEMURIAN_SHIP_CABINS_NORTH_A     = 2,
    LEMURIAN_SHIP_AQUA_HYDRA_TO_LEMURIAN_SHIP_CABINS_WEST_A      = 3,
    LEMURIAN_SHIP_AQUA_HYDRA_TO_LEMURIAN_SHIP_CABINS_NORTHEAST_A = 4,
    LEMURIAN_SHIP_AQUA_HYDRA_TO_LEMURIAN_SHIP_CABINS_EAST        = 10,
    LEMURIAN_SHIP_AQUA_HYDRA_TO_WORLD_MAP                        = 90,
};

// SceneIdLemurianShipTiller's entrances.
enum
{
    LEMURIAN_SHIP_TILLER_TALK = 10, // Once the ship has sailed to its berth
                                    // (WORLD_MAP_SAIL_TO_DECK): the party talks
                                    // over where to sail, until Kraden calls
                                    // "To the open sea, Felix!"
                                    // (scLemurianShipDeckTakeTheTiller).
    LEMURIAN_SHIP_TILLER_FROM_SEA_OF_TIME_SWIRLS = 20,
};

// SceneIdLemurianShipTiller's exits.
enum
{
    LEMURIAN_SHIP_TILLER_TO_WORLD_MAP_A          = 1,
    LEMURIAN_SHIP_TILLER_TO_WORLD_MAP_B          = 2,
    LEMURIAN_SHIP_TILLER_TO_WORLD_MAP_AFTER_TALK = 10, // At the end of that
                                                       // talk, with the ship
                                                       // free to sail.
};

// SceneIdLemurianShipMainDeck's entrances.
enum
{
    LEMURIAN_SHIP_MAIN_DECK_FROM_LEMURIAN_SHIP_CABINS = 1,
    LEMURIAN_SHIP_MAIN_DECK_FROM_WORLD_MAP_NORTH      = 2,
};

// SceneIdLemurianShipMainDeck's exits.
enum
{
    LEMURIAN_SHIP_MAIN_DECK_TO_LEMURIAN_SHIP_CABINS = 1,
    LEMURIAN_SHIP_MAIN_DECK_TO_WORLD_MAP_NORTH      = 2,
};

// SceneIdMadra's entrances.
enum
{
    MADRA_FROM_MADRA_ROOMS_CAVERN_HOMES_EAST  = 1,
    MADRA_FROM_MADRA_ROOMS_HOUSES_SOUTHWEST   = 2,
    MADRA_FROM_MADRA_ROOMS_HOUSES_SOUTH_A     = 3,
    MADRA_FROM_MADRA_ROOMS_HOUSES_SOUTHEAST   = 4,
    MADRA_FROM_MADRA_ROOMS_HOUSES_NORTHEAST_A = 5,
    MADRA_FROM_MADRA_ROOMS_HOUSES_NORTHEAST_B = 6,
    MADRA_FROM_MADRA_ROOMS_HOUSES_NORTHWEST   = 7,
    MADRA_FROM_MADRA_ROOMS_HOUSES_SOUTH_B     = 8,
    MADRA_FROM_MADRA_ROOMS_HOUSES_WEST        = 9,
    MADRA_FROM_MADRA_ROOMS_CAVERN_HOMES_WEST  = 10,
    MADRA_FROM_WORLD_MAP                      = 11,
    MADRA_FROM_MADRA_CATACOMBS_LADDERS_WEST   = 15,
    MADRA_FROM_MADRA_CATACOMBS_LADDERS_EAST   = 16,
};

// SceneIdMadra's exits.
enum
{
    MADRA_TO_MADRA_ROOMS_CAVERN_HOMES_EAST  = 1,
    MADRA_TO_MADRA_ROOMS_HOUSES_SOUTHWEST   = 2,
    MADRA_TO_MADRA_ROOMS_HOUSES_SOUTH_A     = 3,
    MADRA_TO_MADRA_ROOMS_HOUSES_SOUTHEAST   = 4,
    MADRA_TO_MADRA_ROOMS_HOUSES_NORTHEAST_A = 5,
    MADRA_TO_MADRA_ROOMS_HOUSES_NORTHEAST_B = 6,
    MADRA_TO_MADRA_ROOMS_HOUSES_NORTHWEST   = 7,
    MADRA_TO_MADRA_ROOMS_HOUSES_SOUTH_B     = 8,
    MADRA_TO_MADRA_ROOMS_HOUSES_WEST        = 9,
    MADRA_TO_MADRA_ROOMS_CAVERN_HOMES_WEST  = 10,
    MADRA_TO_WORLD_MAP                      = 11,
    MADRA_TO_MADRA_CATACOMBS_LADDERS_WEST   = 15,
    MADRA_TO_MADRA_CATACOMBS_LADDERS_EAST   = 16,
};

// SceneIdMadraRoomsHouses's entrances.
enum
{
    MADRA_ROOMS_HOUSES_FROM_MADRA_SOUTHWEST   = 1,
    MADRA_ROOMS_HOUSES_FROM_MADRA_SOUTH_A     = 2,
    MADRA_ROOMS_HOUSES_FROM_MADRA_NORTHWEST   = 5,
    MADRA_ROOMS_HOUSES_FROM_MADRA_SOUTHEAST   = 8,
    MADRA_ROOMS_HOUSES_FROM_MADRA_SOUTH_B     = 9,
    MADRA_ROOMS_HOUSES_FROM_MADRA_NORTHEAST_A = 10,
    MADRA_ROOMS_HOUSES_FROM_MADRA_NORTHEAST_B = 15,
    MADRA_ROOMS_HOUSES_FROM_MADRA_WEST        = 20,
};

// SceneIdMadraRoomsHouses's exits.
enum
{
    MADRA_ROOMS_HOUSES_TO_MADRA_SOUTHWEST   = 1,
    MADRA_ROOMS_HOUSES_TO_MADRA_SOUTH_A     = 2,
    MADRA_ROOMS_HOUSES_TO_MADRA_NORTHWEST   = 5,
    MADRA_ROOMS_HOUSES_TO_MADRA_SOUTHEAST   = 8,
    MADRA_ROOMS_HOUSES_TO_MADRA_SOUTH_B     = 9,
    MADRA_ROOMS_HOUSES_TO_MADRA_NORTHEAST_A = 10,
    MADRA_ROOMS_HOUSES_TO_MADRA_NORTHEAST_B = 15,
    MADRA_ROOMS_HOUSES_TO_MADRA_WEST        = 20,
};

// SceneIdMadraRoomsCavernHomes's entrances.
enum
{
    MADRA_ROOMS_CAVERN_HOMES_FROM_MADRA_EAST = 1,
    MADRA_ROOMS_CAVERN_HOMES_FROM_MADRA_WEST = 2,
};

// SceneIdMadraRoomsCavernHomes's exits.
enum
{
    MADRA_ROOMS_CAVERN_HOMES_TO_MADRA_EAST = 1,
    MADRA_ROOMS_CAVERN_HOMES_TO_MADRA_WEST = 2,
};

// SceneIdMadraCatacombsVillage's entrances.
enum
{
    MADRA_CATACOMBS_VILLAGE_FROM_MADRA_CATACOMBS_BOOKSHELF          = 1,
    MADRA_CATACOMBS_VILLAGE_FROM_MADRA_CATACOMBS_MAIN_HALL_NORTH    = 2,
    MADRA_CATACOMBS_VILLAGE_FROM_MADRA_CATACOMBS_CHAMPA_TUNNEL_WEST = 3,
    MADRA_CATACOMBS_VILLAGE_FROM_MADRA_CATACOMBS_MAIN_HALL_SOUTH    = 4,
    MADRA_CATACOMBS_VILLAGE_FROM_MADRA_CATACOMBS_CHAMPA_TUNNEL_EAST = 5,
};

// SceneIdMadraCatacombsVillage's exits.
enum
{
    MADRA_CATACOMBS_VILLAGE_TO_MADRA_CATACOMBS_BOOKSHELF          = 1,
    MADRA_CATACOMBS_VILLAGE_TO_MADRA_CATACOMBS_MAIN_HALL_NORTH    = 2,
    MADRA_CATACOMBS_VILLAGE_TO_MADRA_CATACOMBS_CHAMPA_TUNNEL_WEST = 3,
    MADRA_CATACOMBS_VILLAGE_TO_MADRA_CATACOMBS_MAIN_HALL_SOUTH    = 4,
    MADRA_CATACOMBS_VILLAGE_TO_MADRA_CATACOMBS_CHAMPA_TUNNEL_EAST = 5,
};

// SceneIdMadraCatacombsLadders's entrances.
enum
{
    MADRA_CATACOMBS_LADDERS_FROM_MADRA_WEST                          = 1,
    MADRA_CATACOMBS_LADDERS_FROM_MADRA_CATACOMBS_CHAMPA_TUNNEL_NORTH = 2,
    MADRA_CATACOMBS_LADDERS_FROM_MADRA_EAST                          = 3,
    MADRA_CATACOMBS_LADDERS_FROM_MADRA_CATACOMBS_CHAMPA_TUNNEL_SOUTH = 4,
};

// SceneIdMadraCatacombsLadders's exits.
enum
{
    MADRA_CATACOMBS_LADDERS_TO_MADRA_WEST                          = 1,
    MADRA_CATACOMBS_LADDERS_TO_MADRA_CATACOMBS_CHAMPA_TUNNEL_NORTH = 2,
    MADRA_CATACOMBS_LADDERS_TO_MADRA_EAST                          = 3,
    MADRA_CATACOMBS_LADDERS_TO_MADRA_CATACOMBS_CHAMPA_TUNNEL_SOUTH = 4,
};

// SceneIdMadraCatacombsChampaTunnel's entrances.
enum
{
    MADRA_CATACOMBS_CHAMPA_TUNNEL_FROM_MADRA_CATACOMBS_VILLAGE_WEST  = 1,
    MADRA_CATACOMBS_CHAMPA_TUNNEL_FROM_MADRA_CATACOMBS_LADDERS_SOUTH = 4,
    MADRA_CATACOMBS_CHAMPA_TUNNEL_FROM_MADRA_CATACOMBS_VILLAGE_EAST  = 6,
    MADRA_CATACOMBS_CHAMPA_TUNNEL_FROM_MADRA_CATACOMBS_LADDERS_NORTH = 7,
};

// SceneIdMadraCatacombsChampaTunnel's exits.
enum
{
    MADRA_CATACOMBS_CHAMPA_TUNNEL_TO_MADRA_CATACOMBS_VILLAGE_WEST  = 1,
    MADRA_CATACOMBS_CHAMPA_TUNNEL_TO_MADRA_CATACOMBS_LADDERS_SOUTH = 4,
    MADRA_CATACOMBS_CHAMPA_TUNNEL_TO_MADRA_CATACOMBS_VILLAGE_EAST  = 6,
    MADRA_CATACOMBS_CHAMPA_TUNNEL_TO_MADRA_CATACOMBS_LADDERS_NORTH = 7,
};

// SceneIdMadraCatacombsMainHall's entrances.
enum
{
    MADRA_CATACOMBS_MAIN_HALL_FROM_MADRA_CATACOMBS_BOOKSHELF_NORTHWEST = 1,
    MADRA_CATACOMBS_MAIN_HALL_FROM_MADRA_CATACOMBS_BOOKSHELF_EAST      = 4,
    MADRA_CATACOMBS_MAIN_HALL_FROM_MADRA_CATACOMBS_TABLET_EAST         = 5,
    MADRA_CATACOMBS_MAIN_HALL_FROM_MADRA_CATACOMBS_TABLET_WEST         = 6,
    MADRA_CATACOMBS_MAIN_HALL_FROM_MADRA_CATACOMBS_VILLAGE_NORTH       = 7,
    MADRA_CATACOMBS_MAIN_HALL_FROM_MADRA_CATACOMBS_BOOKSHELF_SOUTH     = 10,
    MADRA_CATACOMBS_MAIN_HALL_FROM_MADRA_CATACOMBS_VILLAGE_SOUTH       = 13,
};

// SceneIdMadraCatacombsMainHall's exits.
enum
{
    MADRA_CATACOMBS_MAIN_HALL_TO_MADRA_CATACOMBS_BOOKSHELF_NORTHWEST = 1,
    MADRA_CATACOMBS_MAIN_HALL_TO_MADRA_CATACOMBS_BOOKSHELF_EAST      = 4,
    MADRA_CATACOMBS_MAIN_HALL_TO_MADRA_CATACOMBS_TABLET_EAST         = 5,
    MADRA_CATACOMBS_MAIN_HALL_TO_MADRA_CATACOMBS_TABLET_WEST         = 6,
    MADRA_CATACOMBS_MAIN_HALL_TO_MADRA_CATACOMBS_VILLAGE_NORTH       = 7,
    MADRA_CATACOMBS_MAIN_HALL_TO_MADRA_CATACOMBS_BOOKSHELF_SOUTH     = 10,
    MADRA_CATACOMBS_MAIN_HALL_TO_MADRA_CATACOMBS_VILLAGE_SOUTH       = 13,
};

// SceneIdMadraCatacombsBookshelf's entrances.
enum
{
    MADRA_CATACOMBS_BOOKSHELF_FROM_MADRA_CATACOMBS_MAIN_HALL_NORTHWEST = 1,
    MADRA_CATACOMBS_BOOKSHELF_FROM_MADRA_CATACOMBS_MAIN_HALL_EAST      = 2,
    MADRA_CATACOMBS_BOOKSHELF_FROM_MADRA_CATACOMBS_MAIN_HALL_SOUTH     = 7,
    MADRA_CATACOMBS_BOOKSHELF_FROM_MADRA_CATACOMBS_VILLAGE             = 8,
};

// SceneIdMadraCatacombsBookshelf's exits.
enum
{
    MADRA_CATACOMBS_BOOKSHELF_TO_MADRA_CATACOMBS_MAIN_HALL_NORTHWEST = 1,
    MADRA_CATACOMBS_BOOKSHELF_TO_MADRA_CATACOMBS_MAIN_HALL_EAST      = 2,
    MADRA_CATACOMBS_BOOKSHELF_TO_MADRA_CATACOMBS_MAIN_HALL_SOUTH     = 7,
    MADRA_CATACOMBS_BOOKSHELF_TO_MADRA_CATACOMBS_VILLAGE             = 8,
};

// SceneIdMadraCatacombsTablet's entrances.
enum
{
    MADRA_CATACOMBS_TABLET_FROM_MADRA_CATACOMBS_MAIN_HALL_WEST = 1,
    MADRA_CATACOMBS_TABLET_FROM_MADRA_CATACOMBS_MAIN_HALL_EAST = 4,
};

// SceneIdMadraCatacombsTablet's exits.
enum
{
    MADRA_CATACOMBS_TABLET_TO_MADRA_CATACOMBS_MAIN_HALL_WEST = 1,
    MADRA_CATACOMBS_TABLET_TO_MADRA_CATACOMBS_MAIN_HALL_EAST = 4,
};

// SceneIdMadraDrawbridge's entrances.
enum
{
    MADRA_DRAWBRIDGE_FROM_WORLD_MAP_SOUTH = 1,
    MADRA_DRAWBRIDGE_FROM_WORLD_MAP_NORTH = 2,
};

// SceneIdMadraDrawbridge's exits.
enum
{
    MADRA_DRAWBRIDGE_TO_WORLD_MAP_SOUTH = 1,
    MADRA_DRAWBRIDGE_TO_WORLD_MAP_NORTH = 2,
};

// SceneIdOseniaCliffs's entrances.
enum
{
    OSENIA_CLIFFS_FROM_WORLD_MAP_WEST = 1,
    OSENIA_CLIFFS_FROM_WORLD_MAP_EAST = 2,
};

// SceneIdOseniaCliffs's exits.
enum
{
    OSENIA_CLIFFS_TO_WORLD_MAP_WEST = 1,
    OSENIA_CLIFFS_TO_WORLD_MAP_EAST = 2,
};

// SceneIdMikasalla's entrances.
enum
{
    MIKASALLA_FROM_MIKASALLA_ROOMS_HOUSES_NORTHEAST = 1,
    MIKASALLA_FROM_MIKASALLA_ROOMS_HOUSES_NORTHWEST = 2,
    MIKASALLA_FROM_MIKASALLA_ROOMS_HOUSES_EAST      = 3,
    MIKASALLA_FROM_MIKASALLA_ROOMS_HOUSES_SOUTHWEST = 4,
    MIKASALLA_FROM_MIKASALLA_ROOMS_SANCTUM          = 5,
    MIKASALLA_FROM_WORLD_MAP                        = 6,
    MIKASALLA_FROM_MIKASALLA_NORTH_NORTH            = 11,
    MIKASALLA_FROM_MIKASALLA_NORTH_SOUTH            = 12,
};

// SceneIdMikasalla's exits.
enum
{
    MIKASALLA_TO_MIKASALLA_ROOMS_HOUSES_NORTHEAST = 1,
    MIKASALLA_TO_MIKASALLA_ROOMS_HOUSES_NORTHWEST = 2,
    MIKASALLA_TO_MIKASALLA_ROOMS_HOUSES_EAST      = 3,
    MIKASALLA_TO_MIKASALLA_ROOMS_HOUSES_SOUTHWEST = 4,
    MIKASALLA_TO_MIKASALLA_ROOMS_SANCTUM          = 5,
    MIKASALLA_TO_WORLD_MAP                        = 6,
    MIKASALLA_TO_MIKASALLA_NORTH_NORTH            = 11,
    MIKASALLA_TO_MIKASALLA_NORTH_SOUTH            = 12,
};

// SceneIdMikasallaNorth's entrances.
enum
{
    MIKASALLA_NORTH_FROM_MIKASALLA_SOUTH = 1,
    MIKASALLA_NORTH_FROM_MIKASALLA_NORTH = 4,
};

// SceneIdMikasallaNorth's exits.
enum
{
    MIKASALLA_NORTH_TO_MIKASALLA_SOUTH = 1,
    MIKASALLA_NORTH_TO_MIKASALLA_NORTH = 4,
};

// SceneIdMikasallaRoomsHouses's entrances.
enum
{
    MIKASALLA_ROOMS_HOUSES_FROM_MIKASALLA_NORTHEAST = 1,
    MIKASALLA_ROOMS_HOUSES_FROM_MIKASALLA_NORTHWEST = 2,
    MIKASALLA_ROOMS_HOUSES_FROM_MIKASALLA_EAST      = 3,
    MIKASALLA_ROOMS_HOUSES_FROM_MIKASALLA_SOUTHWEST = 4,
    MIKASALLA_ROOMS_HOUSES_FROM_EAST_TUNDARIA_ISLET = 5,
};

// SceneIdMikasallaRoomsHouses's exits.
enum
{
    MIKASALLA_ROOMS_HOUSES_TO_MIKASALLA_NORTHEAST = 1,
    MIKASALLA_ROOMS_HOUSES_TO_MIKASALLA_NORTHWEST = 2,
    MIKASALLA_ROOMS_HOUSES_TO_MIKASALLA_EAST      = 3,
    MIKASALLA_ROOMS_HOUSES_TO_MIKASALLA_SOUTHWEST = 4,
    MIKASALLA_ROOMS_HOUSES_TO_EAST_TUNDARIA_ISLET = 5,
};

// SceneIdMikasallaRoomsSanctum's entrances.
enum
{
    MIKASALLA_ROOMS_SANCTUM_FROM_MIKASALLA      = 1,
    MIKASALLA_ROOMS_SANCTUM_FROM_YALLAM         = 4,
    MIKASALLA_ROOMS_SANCTUM_FROM_APOJII_ISLANDS = 5,
};

// SceneIdMikasallaRoomsSanctum's exits.
enum
{
    MIKASALLA_ROOMS_SANCTUM_TO_MIKASALLA      = 1,
    MIKASALLA_ROOMS_SANCTUM_TO_YALLAM         = 4,
    MIKASALLA_ROOMS_SANCTUM_TO_APOJII_ISLANDS = 5,
};

// SceneIdGaroh's entrances.
enum
{
    GAROH_FROM_GAROH_ROOMS_HOUSES_SOUTH     = 1,
    GAROH_FROM_GAROH_ROOMS_SHOP             = 2,
    GAROH_FROM_GAROH_ROOMS_HOUSES_NORTHWEST = 3,
    GAROH_FROM_GAROH_ROOMS_HOUSES_SOUTHWEST = 4,
    GAROH_FROM_GAROH_ROOMS_HOUSES_SOUTHEAST = 5,
    GAROH_FROM_GAROH_ROOMS_SANCTUM          = 6,
    GAROH_FROM_GAROH_TUNNELS_NORTHEAST      = 7,
    GAROH_FROM_GAROH_TUNNELS_WEST           = 8,
    GAROH_FROM_GAROH_TUNNELS_SOUTH          = 9,
    GAROH_FROM_GAROH_PATH_EAST              = 10,
    GAROH_FROM_GAROH_PATH_WEST              = 11,
    GAROH_FROM_GAROH_WEREWOLF_CAVE          = 12,
};

// SceneIdGaroh's exits.
enum
{
    GAROH_TO_GAROH_ROOMS_HOUSES_SOUTH     = 1,
    GAROH_TO_GAROH_ROOMS_SHOP             = 2,
    GAROH_TO_GAROH_ROOMS_HOUSES_NORTHWEST = 3,
    GAROH_TO_GAROH_ROOMS_HOUSES_SOUTHWEST = 4,
    GAROH_TO_GAROH_ROOMS_HOUSES_SOUTHEAST = 5,
    GAROH_TO_GAROH_ROOMS_SANCTUM          = 6,
    GAROH_TO_GAROH_TUNNELS_NORTHEAST      = 7,
    GAROH_TO_GAROH_TUNNELS_WEST           = 8,
    GAROH_TO_GAROH_TUNNELS_SOUTH          = 9,
    GAROH_TO_GAROH_PATH_EAST              = 10,
    GAROH_TO_GAROH_PATH_WEST              = 11,
    GAROH_TO_GAROH_WEREWOLF_CAVE          = 12,
};

// SceneIdGarohPath's entrances.
enum
{
    GAROH_PATH_FROM_GAROH_ENTRANCE = 1,
    GAROH_PATH_FROM_GAROH_EAST     = 2,
    GAROH_PATH_FROM_GAROH_WEST     = 3,
};

// SceneIdGarohPath's exits.
enum
{
    GAROH_PATH_TO_GAROH_ENTRANCE = 1,
    GAROH_PATH_TO_GAROH_EAST     = 2,
    GAROH_PATH_TO_GAROH_WEST     = 3,
};

// SceneIdGarohEntrance's entrances.
enum
{
    GAROH_ENTRANCE_FROM_WORLD_MAP  = 1,
    GAROH_ENTRANCE_FROM_GAROH_PATH = 2,
};

// SceneIdGarohEntrance's exits.
enum
{
    GAROH_ENTRANCE_TO_WORLD_MAP  = 1,
    GAROH_ENTRANCE_TO_GAROH_PATH = 2,
};

// SceneIdGarohTunnels's entrances.
enum
{
    GAROH_TUNNELS_FROM_GAROH_WEST              = 1,
    GAROH_TUNNELS_FROM_GAROH_NORTHEAST         = 4,
    GAROH_TUNNELS_FROM_GAROH_ROOMS_SHOP_WEST   = 5,
    GAROH_TUNNELS_FROM_GAROH_ROOMS_SHOP_EAST   = 6,
    GAROH_TUNNELS_FROM_GAROH_ROOMS_HOUSES_EAST = 7,
    GAROH_TUNNELS_FROM_GAROH_ROOMS_HOUSES_WEST = 8,
    GAROH_TUNNELS_FROM_GAROH_SOUTH             = 11,
};

// SceneIdGarohTunnels's exits.
enum
{
    GAROH_TUNNELS_TO_GAROH_WEST              = 1,
    GAROH_TUNNELS_TO_GAROH_NORTHEAST         = 4,
    GAROH_TUNNELS_TO_GAROH_ROOMS_SHOP_WEST   = 5,
    GAROH_TUNNELS_TO_GAROH_ROOMS_SHOP_EAST   = 6,
    GAROH_TUNNELS_TO_GAROH_ROOMS_HOUSES_EAST = 7,
    GAROH_TUNNELS_TO_GAROH_ROOMS_HOUSES_WEST = 8,
    GAROH_TUNNELS_TO_GAROH_SOUTH             = 11,
};

// SceneIdGarohWerewolfCave's entrances.
enum
{
    GAROH_WEREWOLF_CAVE_FROM_GAROH = 1,
};

// SceneIdGarohWerewolfCave's exits.
enum
{
    GAROH_WEREWOLF_CAVE_TO_GAROH              = 1,
    GAROH_WEREWOLF_CAVE_TO_GAROH_ROOMS_HOUSES = 11,
};

// SceneIdGarohRoomsHouses's entrances.
enum
{
    GAROH_ROOMS_HOUSES_FROM_GAROH_SOUTH         = 1,
    GAROH_ROOMS_HOUSES_FROM_GAROH_NORTHWEST     = 3,
    GAROH_ROOMS_HOUSES_FROM_GAROH_SOUTHWEST     = 4,
    GAROH_ROOMS_HOUSES_FROM_GAROH_SOUTHEAST     = 5,
    GAROH_ROOMS_HOUSES_FROM_GAROH_TUNNELS_EAST  = 6,
    GAROH_ROOMS_HOUSES_FROM_GAROH_TUNNELS_WEST  = 7,
    GAROH_ROOMS_HOUSES_FROM_GAROH_WEREWOLF_CAVE = 99,
};

// SceneIdGarohRoomsHouses's exits.
enum
{
    GAROH_ROOMS_HOUSES_TO_GAROH_SOUTH        = 1,
    GAROH_ROOMS_HOUSES_TO_GAROH_NORTHWEST    = 3,
    GAROH_ROOMS_HOUSES_TO_GAROH_SOUTHWEST    = 4,
    GAROH_ROOMS_HOUSES_TO_GAROH_SOUTHEAST    = 5,
    GAROH_ROOMS_HOUSES_TO_GAROH_TUNNELS_EAST = 6,
    GAROH_ROOMS_HOUSES_TO_GAROH_TUNNELS_WEST = 7,
};

// SceneIdGarohRoomsShop's entrances.
enum
{
    GAROH_ROOMS_SHOP_FROM_GAROH_TUNNELS_WEST = 3,
    GAROH_ROOMS_SHOP_FROM_GAROH              = 4,
    GAROH_ROOMS_SHOP_FROM_GAROH_TUNNELS_EAST = 5,
};

// SceneIdGarohRoomsShop's exits.
enum
{
    GAROH_ROOMS_SHOP_TO_GAROH_TUNNELS_WEST = 3,
    GAROH_ROOMS_SHOP_TO_GAROH              = 4,
    GAROH_ROOMS_SHOP_TO_GAROH_TUNNELS_EAST = 5,
};

// SceneIdGarohRoomsSanctum's entrances.
enum
{
    GAROH_ROOMS_SANCTUM_FROM_GAROH = 2,
};

// SceneIdGarohRoomsSanctum's exits.
enum
{
    GAROH_ROOMS_SANCTUM_TO_GAROH = 2,
};

// SceneIdYampiDesertEntrance's entrances.
enum
{
    YAMPI_DESERT_ENTRANCE_FROM_WORLD_MAP           = 1,
    YAMPI_DESERT_ENTRANCE_FROM_YAMPI_DESERT_SPRING = 2,
};

// SceneIdYampiDesertEntrance's exits.
enum
{
    YAMPI_DESERT_ENTRANCE_TO_WORLD_MAP           = 1,
    YAMPI_DESERT_ENTRANCE_TO_YAMPI_DESERT_SPRING = 2,
};

// SceneIdYampiDesertSpring's entrances.
enum
{
    YAMPI_DESERT_SPRING_FROM_YAMPI_DESERT_ENTRANCE          = 1,
    YAMPI_DESERT_SPRING_FROM_YAMPI_DESERT_PUDDLES           = 2,
    YAMPI_DESERT_SPRING_FROM_YAMPI_DESERT_SPRING_CAVE_NORTH = 3,
    YAMPI_DESERT_SPRING_FROM_YAMPI_DESERT_BLITZ             = 4,
    YAMPI_DESERT_SPRING_FROM_YAMPI_DESERT_SPRING_CAVE_SOUTH = 5,
};

// SceneIdYampiDesertSpring's exits.
enum
{
    YAMPI_DESERT_SPRING_TO_YAMPI_DESERT_ENTRANCE          = 1,
    YAMPI_DESERT_SPRING_TO_YAMPI_DESERT_PUDDLES           = 2,
    YAMPI_DESERT_SPRING_TO_YAMPI_DESERT_SPRING_CAVE_NORTH = 3,
    YAMPI_DESERT_SPRING_TO_YAMPI_DESERT_BLITZ             = 4,
    YAMPI_DESERT_SPRING_TO_YAMPI_DESERT_SPRING_CAVE_SOUTH = 5,
};

// SceneIdYampiDesertBlitz's entrances.
enum
{
    YAMPI_DESERT_BLITZ_FROM_YAMPI_DESERT_SPRING         = 1,
    YAMPI_DESERT_BLITZ_FROM_YAMPI_DESERT_PSYNERGY_STONE = 2,
};

// SceneIdYampiDesertBlitz's exits.
enum
{
    YAMPI_DESERT_BLITZ_TO_YAMPI_DESERT_SPRING         = 1,
    YAMPI_DESERT_BLITZ_TO_YAMPI_DESERT_PSYNERGY_STONE = 2,
};

// SceneIdYampiDesertPsynergyStone's entrances.
enum
{
    YAMPI_DESERT_PSYNERGY_STONE_FROM_YAMPI_DESERT_BLITZ         = 1,
    YAMPI_DESERT_PSYNERGY_STONE_FROM_YAMPI_DESERT_KING_SCORPION = 4,
};

// SceneIdYampiDesertPsynergyStone's exits.
enum
{
    YAMPI_DESERT_PSYNERGY_STONE_TO_YAMPI_DESERT_BLITZ         = 1,
    YAMPI_DESERT_PSYNERGY_STONE_TO_YAMPI_DESERT_KING_SCORPION = 4,
};

// SceneIdYampiDesertKingScorpion's entrances.
enum
{
    YAMPI_DESERT_KING_SCORPION_FROM_YAMPI_DESERT_PSYNERGY_STONE = 1,
    YAMPI_DESERT_KING_SCORPION_FROM_YAMPI_DESERT_SCORPION_PIT   = 4,
};

// SceneIdYampiDesertKingScorpion's exits.
enum
{
    YAMPI_DESERT_KING_SCORPION_TO_YAMPI_DESERT_PSYNERGY_STONE = 1,
    YAMPI_DESERT_KING_SCORPION_TO_YAMPI_DESERT_SCORPION_PIT   = 4,
};

// SceneIdYampiDesertPuddles's entrances.
enum
{
    YAMPI_DESERT_PUDDLES_FROM_YAMPI_DESERT_SPRING = 1,
    YAMPI_DESERT_PUDDLES_FROM_YAMPI_DESERT_CAVERN = 2,
};

// SceneIdYampiDesertPuddles's exits.
enum
{
    YAMPI_DESERT_PUDDLES_TO_YAMPI_DESERT_SPRING = 1,
    YAMPI_DESERT_PUDDLES_TO_YAMPI_DESERT_CAVERN = 2,
};

// SceneIdYampiDesertSandPass's entrances.
enum
{
    YAMPI_DESERT_SAND_PASS_FROM_YAMPI_DESERT_CAVERN      = 1,
    YAMPI_DESERT_SAND_PASS_FROM_YAMPI_DESERT_SAND_SLIDES = 2,
};

// SceneIdYampiDesertSandPass's exits.
enum
{
    YAMPI_DESERT_SAND_PASS_TO_YAMPI_DESERT_CAVERN      = 1,
    YAMPI_DESERT_SAND_PASS_TO_YAMPI_DESERT_SAND_SLIDES = 2,
};

// SceneIdYampiDesertSandSlides's entrances.
enum
{
    YAMPI_DESERT_SAND_SLIDES_FROM_YAMPI_DESERT_SAND_PASS     = 1,
    YAMPI_DESERT_SAND_SLIDES_FROM_WORLD_MAP                  = 2,
    YAMPI_DESERT_SAND_SLIDES_FROM_YAMPI_DESERT_SOUTH_EXIT    = 3,
    YAMPI_DESERT_SAND_SLIDES_FROM_YAMPI_DESERT_CAVE_ENTRANCE = 4,
};

// SceneIdYampiDesertSandSlides's exits.
enum
{
    YAMPI_DESERT_SAND_SLIDES_TO_YAMPI_DESERT_SAND_PASS     = 1,
    YAMPI_DESERT_SAND_SLIDES_TO_WORLD_MAP                  = 2,
    YAMPI_DESERT_SAND_SLIDES_TO_YAMPI_DESERT_SOUTH_EXIT    = 3,
    YAMPI_DESERT_SAND_SLIDES_TO_YAMPI_DESERT_CAVE_ENTRANCE = 4,
};

// SceneIdYampiDesertSouthExit's entrances.
enum
{
    YAMPI_DESERT_SOUTH_EXIT_FROM_YAMPI_DESERT_SAND_SLIDES = 1,
    YAMPI_DESERT_SOUTH_EXIT_FROM_WORLD_MAP                = 2,
};

// SceneIdYampiDesertSouthExit's exits.
enum
{
    YAMPI_DESERT_SOUTH_EXIT_TO_YAMPI_DESERT_SAND_SLIDES = 1,
    YAMPI_DESERT_SOUTH_EXIT_TO_WORLD_MAP                = 2,
};

// SceneIdYampiDesertScorpionPit's entrances.
enum
{
    YAMPI_DESERT_SCORPION_PIT_FROM_YAMPI_DESERT_KING_SCORPION = 1,
    YAMPI_DESERT_SCORPION_PIT_AFTER_KING_SCORPION_BATTLE =
        2, // Where the party
           // lands after the King
           // Scorpion's battle.
};

// SceneIdYampiDesertScorpionPit's exits.
enum
{
    YAMPI_DESERT_SCORPION_PIT_TO_YAMPI_DESERT_KING_SCORPION = 1,
};

// SceneIdYampiDesertSpringCave's entrances.
enum
{
    YAMPI_DESERT_SPRING_CAVE_FROM_YAMPI_DESERT_SPRING_NORTH = 1,
    YAMPI_DESERT_SPRING_CAVE_FROM_YAMPI_DESERT_SPRING_SOUTH = 3,
};

// SceneIdYampiDesertSpringCave's exits.
enum
{
    YAMPI_DESERT_SPRING_CAVE_TO_YAMPI_DESERT_SPRING_NORTH = 1,
    YAMPI_DESERT_SPRING_CAVE_TO_YAMPI_DESERT_SPRING_SOUTH = 3,
};

// SceneIdYampiDesertCavern's entrances.
enum
{
    YAMPI_DESERT_CAVERN_FROM_YAMPI_DESERT_PUDDLES   = 1,
    YAMPI_DESERT_CAVERN_FROM_YAMPI_DESERT_SAND_PASS = 2,
};

// SceneIdYampiDesertCavern's exits.
enum
{
    YAMPI_DESERT_CAVERN_TO_YAMPI_DESERT_PUDDLES   = 1,
    YAMPI_DESERT_CAVERN_TO_YAMPI_DESERT_SAND_PASS = 2,
};

// SceneIdYampiDesertCaveEntrance's entrances.
enum
{
    YAMPI_DESERT_CAVE_ENTRANCE_FROM_YAMPI_DESERT_SAND_SLIDES        = 1,
    YAMPI_DESERT_CAVE_ENTRANCE_FROM_YAMPI_DESERT_CAVE_CRYSTAL_SOUTH = 2,
    YAMPI_DESERT_CAVE_ENTRANCE_FROM_YAMPI_DESERT_CAVE_CRYSTAL_NORTH = 7,
    YAMPI_DESERT_CAVE_ENTRANCE_FROM_YAMPI_DESERT_CAVE_GUARDIAN      = 8,
};

// SceneIdYampiDesertCaveEntrance's exits.
enum
{
    YAMPI_DESERT_CAVE_ENTRANCE_TO_YAMPI_DESERT_SAND_SLIDES        = 1,
    YAMPI_DESERT_CAVE_ENTRANCE_TO_YAMPI_DESERT_CAVE_CRYSTAL_SOUTH = 2,
    YAMPI_DESERT_CAVE_ENTRANCE_TO_YAMPI_DESERT_CAVE_CRYSTAL_NORTH = 7,
    YAMPI_DESERT_CAVE_ENTRANCE_TO_YAMPI_DESERT_CAVE_GUARDIAN      = 8,
};

// SceneIdYampiDesertCaveGuardian's entrances.
enum
{
    YAMPI_DESERT_CAVE_GUARDIAN_FROM_YAMPI_DESERT_CAVE_ENTRANCE          = 1,
    YAMPI_DESERT_CAVE_GUARDIAN_FROM_YAMPI_DESERT_CAVE_CRYSTAL_NORTHWEST = 14,
    YAMPI_DESERT_CAVE_GUARDIAN_FROM_YAMPI_DESERT_CAVE_CRYSTAL_SOUTH     = 15,
    YAMPI_DESERT_CAVE_GUARDIAN_FROM_YAMPI_DESERT_CAVE_CRYSTAL_SOUTHEAST = 16,
};

// SceneIdYampiDesertCaveGuardian's exits.
enum
{
    YAMPI_DESERT_CAVE_GUARDIAN_TO_YAMPI_DESERT_CAVE_ENTRANCE          = 1,
    YAMPI_DESERT_CAVE_GUARDIAN_TO_YAMPI_DESERT_CAVE_CRYSTAL_NORTHWEST = 14,
    YAMPI_DESERT_CAVE_GUARDIAN_TO_YAMPI_DESERT_CAVE_CRYSTAL_SOUTH     = 15,
    YAMPI_DESERT_CAVE_GUARDIAN_TO_YAMPI_DESERT_CAVE_CRYSTAL_SOUTHEAST = 16,
};

// SceneIdYampiDesertCaveCrystal's entrances.
enum
{
    YAMPI_DESERT_CAVE_CRYSTAL_FROM_YAMPI_DESERT_CAVE_ENTRANCE_SOUTH     = 1,
    YAMPI_DESERT_CAVE_CRYSTAL_FROM_YAMPI_DESERT_CAVE_ENTRANCE_NORTH     = 8,
    YAMPI_DESERT_CAVE_CRYSTAL_FROM_YAMPI_DESERT_CAVE_GUARDIAN_SOUTHEAST = 11,
    YAMPI_DESERT_CAVE_CRYSTAL_FROM_YAMPI_DESERT_CAVE_GUARDIAN_SOUTH     = 12,
    YAMPI_DESERT_CAVE_CRYSTAL_FROM_YAMPI_DESERT_CAVE_GUARDIAN_NORTHWEST = 13,
};

// SceneIdYampiDesertCaveCrystal's exits.
enum
{
    YAMPI_DESERT_CAVE_CRYSTAL_TO_YAMPI_DESERT_CAVE_ENTRANCE_SOUTH     = 1,
    YAMPI_DESERT_CAVE_CRYSTAL_TO_YAMPI_DESERT_CAVE_ENTRANCE_NORTH     = 8,
    YAMPI_DESERT_CAVE_CRYSTAL_TO_YAMPI_DESERT_CAVE_GUARDIAN_SOUTHEAST = 11,
    YAMPI_DESERT_CAVE_CRYSTAL_TO_YAMPI_DESERT_CAVE_GUARDIAN_SOUTH     = 12,
    YAMPI_DESERT_CAVE_CRYSTAL_TO_YAMPI_DESERT_CAVE_GUARDIAN_NORTHWEST = 13,
};

// SceneIdAirsRockEntrance's entrances.
enum
{
    AIRS_ROCK_ENTRANCE_FROM_WORLD_MAP              = 1,
    AIRS_ROCK_ENTRANCE_FROM_AIRS_ROCK_CLIFF_WEST   = 2,
    AIRS_ROCK_ENTRANCE_FROM_AIRS_ROCK_CLIFF_EAST_A = 3,
    AIRS_ROCK_ENTRANCE_FROM_AIRS_ROCK_CLIFF_EAST_B = 4,
};

// SceneIdAirsRockEntrance's exits.
enum
{
    AIRS_ROCK_ENTRANCE_TO_WORLD_MAP              = 1,
    AIRS_ROCK_ENTRANCE_TO_AIRS_ROCK_CLIFF_WEST   = 2,
    AIRS_ROCK_ENTRANCE_TO_AIRS_ROCK_CLIFF_EAST_A = 3,
    AIRS_ROCK_ENTRANCE_TO_AIRS_ROCK_CLIFF_EAST_B = 4,
};

// SceneIdAirsRockCliff's entrances.
enum
{
    AIRS_ROCK_CLIFF_FROM_AIRS_ROCK_ENTRANCE_WEST   = 1,
    AIRS_ROCK_CLIFF_FROM_AIRS_ROCK_ENTRANCE_EAST_A = 2,
    AIRS_ROCK_CLIFF_FROM_AIRS_ROCK_ENTRANCE_EAST_B = 3,
    AIRS_ROCK_CLIFF_FROM_AIRS_ROCK_INSIDE_HALL     = 4,
    AIRS_ROCK_CLIFF_FROM_AIRS_ROCK_SUMMIT_B        = 12,
};

// SceneIdAirsRockCliff's exits.
enum
{
    AIRS_ROCK_CLIFF_TO_AIRS_ROCK_ENTRANCE_WEST   = 1,
    AIRS_ROCK_CLIFF_TO_AIRS_ROCK_ENTRANCE_EAST_A = 2,
    AIRS_ROCK_CLIFF_TO_AIRS_ROCK_ENTRANCE_EAST_B = 3,
    AIRS_ROCK_CLIFF_TO_AIRS_ROCK_INSIDE_HALL     = 4,
    AIRS_ROCK_CLIFF_TO_AIRS_ROCK_SUMMIT_A        = 9,
};

// SceneIdAirsRockSummit's entrances.
enum
{
    AIRS_ROCK_SUMMIT_FROM_AIRS_ROCK_CLIFF           = 1,
    AIRS_ROCK_SUMMIT_FROM_AIRS_ROCK_INSIDE_ENTRANCE = 14,
};

// SceneIdAirsRockSummit's exits.
enum
{
    AIRS_ROCK_SUMMIT_TO_AIRS_ROCK_CLIFF           = 1,
    AIRS_ROCK_SUMMIT_TO_AIRS_ROCK_INSIDE_ENTRANCE = 14,
};

// SceneIdAirsRockInsideHall's entrances.
enum
{
    AIRS_ROCK_INSIDE_HALL_FROM_AIRS_ROCK_INSIDE_ENTRANCE_NORTH      = 1,
    AIRS_ROCK_INSIDE_HALL_FROM_AIRS_ROCK_INSIDE_STATUES             = 2,
    AIRS_ROCK_INSIDE_HALL_FROM_AIRS_ROCK_INSIDE_TIGHTROPES          = 3,
    AIRS_ROCK_INSIDE_HALL_FROM_AIRS_ROCK_INSIDE_TURNING_BRIDGE      = 4,
    AIRS_ROCK_INSIDE_HALL_FROM_AIRS_ROCK_INSIDE_PSYNERGY_STONE_WEST = 6,
    AIRS_ROCK_INSIDE_HALL_FROM_AIRS_ROCK_INSIDE_PSYNERGY_STONE_EAST = 7,
    AIRS_ROCK_INSIDE_HALL_FROM_AIRS_ROCK_INSIDE_PAIRED_STAKES       = 8,
    AIRS_ROCK_INSIDE_HALL_FROM_AIRS_ROCK_INSIDE_FACE_VENTS          = 9,
    AIRS_ROCK_INSIDE_HALL_FROM_AIRS_ROCK_CLIFF                      = 10,
    AIRS_ROCK_INSIDE_HALL_FROM_AIRS_ROCK_INSIDE_ENTRANCE_SOUTH_A    = 11,
    AIRS_ROCK_INSIDE_HALL_FROM_AIRS_ROCK_INSIDE_WIND_STONE          = 14,
    AIRS_ROCK_INSIDE_HALL_FROM_AIRS_ROCK_INSIDE_REVEAL_TABLET       = 15,
    AIRS_ROCK_INSIDE_HALL_FROM_AIRS_ROCK_INSIDE_ENTRANCE_SOUTH_B    = 16,
};

// SceneIdAirsRockInsideHall's exits.
enum
{
    AIRS_ROCK_INSIDE_HALL_TO_AIRS_ROCK_INSIDE_ENTRANCE_NORTH      = 1,
    AIRS_ROCK_INSIDE_HALL_TO_AIRS_ROCK_INSIDE_STATUES             = 2,
    AIRS_ROCK_INSIDE_HALL_TO_AIRS_ROCK_INSIDE_TIGHTROPES          = 3,
    AIRS_ROCK_INSIDE_HALL_TO_AIRS_ROCK_INSIDE_TURNING_BRIDGE      = 4,
    AIRS_ROCK_INSIDE_HALL_TO_AIRS_ROCK_INSIDE_PSYNERGY_STONE_WEST = 6,
    AIRS_ROCK_INSIDE_HALL_TO_AIRS_ROCK_INSIDE_PSYNERGY_STONE_EAST = 7,
    AIRS_ROCK_INSIDE_HALL_TO_AIRS_ROCK_INSIDE_PAIRED_STAKES       = 8,
    AIRS_ROCK_INSIDE_HALL_TO_AIRS_ROCK_INSIDE_FACE_VENTS          = 9,
    AIRS_ROCK_INSIDE_HALL_TO_AIRS_ROCK_CLIFF                      = 10,
    AIRS_ROCK_INSIDE_HALL_TO_AIRS_ROCK_INSIDE_WIND_STONE          = 14,
    AIRS_ROCK_INSIDE_HALL_TO_AIRS_ROCK_INSIDE_REVEAL_TABLET       = 15,
    AIRS_ROCK_INSIDE_HALL_TO_AIRS_ROCK_INSIDE_ENTRANCE_SOUTH_B    = 16,
};

// SceneIdAirsRockInsideEntrance's entrances.
enum
{
    AIRS_ROCK_INSIDE_ENTRANCE_FROM_AIRS_ROCK_SUMMIT            = 1,
    AIRS_ROCK_INSIDE_ENTRANCE_FROM_AIRS_ROCK_INSIDE_HALL_NORTH = 2,
    AIRS_ROCK_INSIDE_ENTRANCE_FROM_AIRS_ROCK_INSIDE_HALL_SOUTH = 3,
};

// SceneIdAirsRockInsideEntrance's exits.
enum
{
    AIRS_ROCK_INSIDE_ENTRANCE_TO_AIRS_ROCK_SUMMIT            = 1,
    AIRS_ROCK_INSIDE_ENTRANCE_TO_AIRS_ROCK_INSIDE_HALL_NORTH = 2,
    AIRS_ROCK_INSIDE_ENTRANCE_TO_AIRS_ROCK_INSIDE_HALL_SOUTH = 3,
};

// SceneIdAirsRockInsideStatues's entrances.
enum
{
    AIRS_ROCK_INSIDE_STATUES_FROM_AIRS_ROCK_INSIDE_HALL       = 1,
    AIRS_ROCK_INSIDE_STATUES_FROM_AIRS_ROCK_INSIDE_TIGHTROPES = 2,
};

// SceneIdAirsRockInsideStatues's exits.
enum
{
    AIRS_ROCK_INSIDE_STATUES_TO_AIRS_ROCK_INSIDE_HALL       = 1,
    AIRS_ROCK_INSIDE_STATUES_TO_AIRS_ROCK_INSIDE_TIGHTROPES = 2,
};

// SceneIdAirsRockInsideTightropes's entrances.
enum
{
    AIRS_ROCK_INSIDE_TIGHTROPES_FROM_AIRS_ROCK_INSIDE_STATUES        = 1,
    AIRS_ROCK_INSIDE_TIGHTROPES_FROM_AIRS_ROCK_INSIDE_TURNING_BRIDGE = 2,
    AIRS_ROCK_INSIDE_TIGHTROPES_FROM_AIRS_ROCK_INSIDE_WIND_STONE     = 3,
    AIRS_ROCK_INSIDE_TIGHTROPES_FROM_AIRS_ROCK_INSIDE_HALL           = 4,
};

// SceneIdAirsRockInsideTightropes's exits.
enum
{
    AIRS_ROCK_INSIDE_TIGHTROPES_TO_AIRS_ROCK_INSIDE_STATUES        = 1,
    AIRS_ROCK_INSIDE_TIGHTROPES_TO_AIRS_ROCK_INSIDE_TURNING_BRIDGE = 2,
    AIRS_ROCK_INSIDE_TIGHTROPES_TO_AIRS_ROCK_INSIDE_WIND_STONE     = 3,
    AIRS_ROCK_INSIDE_TIGHTROPES_TO_AIRS_ROCK_INSIDE_HALL           = 4,
};

// SceneIdAirsRockInsideRevealTablet's entrances.
enum
{
    AIRS_ROCK_INSIDE_REVEAL_TABLET_FROM_AIRS_ROCK_INSIDE_HALL = 1,
};

// SceneIdAirsRockInsideRevealTablet's exits.
enum
{
    AIRS_ROCK_INSIDE_REVEAL_TABLET_TO_AIRS_ROCK_INSIDE_HALL = 1,
};

// SceneIdAirsRockInsideTurningBridge's entrances.
enum
{
    AIRS_ROCK_INSIDE_TURNING_BRIDGE_FROM_AIRS_ROCK_INSIDE_TIGHTROPES = 1,
    AIRS_ROCK_INSIDE_TURNING_BRIDGE_FROM_AIRS_ROCK_INSIDE_HALL       = 2,
};

// SceneIdAirsRockInsideTurningBridge's exits.
enum
{
    AIRS_ROCK_INSIDE_TURNING_BRIDGE_TO_AIRS_ROCK_INSIDE_TIGHTROPES = 1,
    AIRS_ROCK_INSIDE_TURNING_BRIDGE_TO_AIRS_ROCK_INSIDE_HALL       = 2,
};

// SceneIdAirsRockInsidePairedStakes's entrances.
enum
{
    AIRS_ROCK_INSIDE_PAIRED_STAKES_FROM_AIRS_ROCK_INSIDE_HALL       = 1,
    AIRS_ROCK_INSIDE_PAIRED_STAKES_FROM_AIRS_ROCK_INSIDE_FACE_VENTS = 2,
};

// SceneIdAirsRockInsidePairedStakes's exits.
enum
{
    AIRS_ROCK_INSIDE_PAIRED_STAKES_TO_AIRS_ROCK_INSIDE_HALL       = 1,
    AIRS_ROCK_INSIDE_PAIRED_STAKES_TO_AIRS_ROCK_INSIDE_FACE_VENTS = 2,
};

// SceneIdAirsRockInsideFaceVents's entrances.
enum
{
    AIRS_ROCK_INSIDE_FACE_VENTS_FROM_AIRS_ROCK_INSIDE_HALL          = 1,
    AIRS_ROCK_INSIDE_FACE_VENTS_FROM_AIRS_ROCK_INSIDE_PAIRED_STAKES = 2,
};

// SceneIdAirsRockInsideFaceVents's exits.
enum
{
    AIRS_ROCK_INSIDE_FACE_VENTS_TO_AIRS_ROCK_INSIDE_HALL          = 1,
    AIRS_ROCK_INSIDE_FACE_VENTS_TO_AIRS_ROCK_INSIDE_PAIRED_STAKES = 2,
};

// SceneIdAirsRockInsideWindStone's entrances.
enum
{
    AIRS_ROCK_INSIDE_WIND_STONE_FROM_AIRS_ROCK_INSIDE_TIGHTROPES = 1,
    AIRS_ROCK_INSIDE_WIND_STONE_FROM_AIRS_ROCK_INSIDE_HALL       = 2,
};

// SceneIdAirsRockInsideWindStone's exits.
enum
{
    AIRS_ROCK_INSIDE_WIND_STONE_TO_AIRS_ROCK_INSIDE_TIGHTROPES = 1,
    AIRS_ROCK_INSIDE_WIND_STONE_TO_AIRS_ROCK_INSIDE_HALL       = 2,
};

// SceneIdAirsRockInsidePsynergyStone's entrances.
enum
{
    AIRS_ROCK_INSIDE_PSYNERGY_STONE_FROM_AIRS_ROCK_INSIDE_HALL_WEST = 1,
    AIRS_ROCK_INSIDE_PSYNERGY_STONE_FROM_AIRS_ROCK_INSIDE_HALL_EAST = 2,
};

// SceneIdAirsRockInsidePsynergyStone's exits.
enum
{
    AIRS_ROCK_INSIDE_PSYNERGY_STONE_TO_AIRS_ROCK_INSIDE_HALL_WEST = 1,
    AIRS_ROCK_INSIDE_PSYNERGY_STONE_TO_AIRS_ROCK_INSIDE_HALL_EAST = 2,
};

// SceneIdAlhafra's entrances.
enum
{
    ALHAFRA_FROM_ALHAFRA_ROOMS_NORTH     = 1,
    ALHAFRA_FROM_ALHAFRA_ROOMS_SOUTH     = 2,
    ALHAFRA_FROM_ALHAFRA_ROOMS_NORTHWEST = 5,
    ALHAFRA_FROM_ALHAFRA_ROOMS_EAST      = 6,
    ALHAFRA_FROM_ALHAFRA_ROOMS_WEST      = 7,
    ALHAFRA_FROM_ALHAFRA_JAIL            = 8,
    ALHAFRA_FROM_WORLD_MAP               = 9,
    ALHAFRA_FROM_EASTERN_ALHAFRA         = 11,
    ALHAFRA_FROM_ALHAFRAN_CAVE           = 12,
    ALHAFRA_FROM_ALHAFRA_MANOR           = 14,
};

// SceneIdAlhafra's exits.
enum
{
    ALHAFRA_TO_ALHAFRA_ROOMS_NORTH     = 1,
    ALHAFRA_TO_ALHAFRA_ROOMS_SOUTH     = 2,
    ALHAFRA_TO_ALHAFRA_ROOMS_NORTHWEST = 5,
    ALHAFRA_TO_ALHAFRA_ROOMS_EAST      = 6,
    ALHAFRA_TO_ALHAFRA_ROOMS_WEST      = 7,
    ALHAFRA_TO_ALHAFRA_JAIL            = 8,
    ALHAFRA_TO_WORLD_MAP               = 9,
    ALHAFRA_TO_EASTERN_ALHAFRA         = 11,
    ALHAFRA_TO_ALHAFRAN_CAVE           = 12,
    ALHAFRA_TO_ALHAFRA_MANOR           = 14,
};

// SceneIdAlhafraRooms's entrances.
enum
{
    ALHAFRA_ROOMS_FROM_ALHAFRA_NORTH     = 1,
    ALHAFRA_ROOMS_FROM_ALHAFRA_SOUTH     = 2,
    ALHAFRA_ROOMS_FROM_ALHAFRA_NORTHWEST = 5,
    ALHAFRA_ROOMS_FROM_ALHAFRA_EAST      = 6,
    ALHAFRA_ROOMS_FROM_ALHAFRA_WEST      = 7,
};

// SceneIdAlhafraRooms's exits.
enum
{
    ALHAFRA_ROOMS_TO_ALHAFRA_NORTH     = 1,
    ALHAFRA_ROOMS_TO_ALHAFRA_SOUTH     = 2,
    ALHAFRA_ROOMS_TO_ALHAFRA_NORTHWEST = 5,
    ALHAFRA_ROOMS_TO_ALHAFRA_EAST      = 6,
    ALHAFRA_ROOMS_TO_ALHAFRA_WEST      = 7,
};

// SceneIdAlhafraManor's entrances.
enum
{
    ALHAFRA_MANOR_FROM_ALHAFRA = 1,
    ALHAFRA_MANOR_FROM_WORLD_MAP_VIEW =
        80, // Back from the view of Air's Rock on the World Map, beside the man
            // who showed it (world_map.c's scWorldMapShowAirsRockFromAlhafra).
};

// SceneIdAlhafraManor's exits.
enum
{
    ALHAFRA_MANOR_TO_ALHAFRA = 1,
};

// SceneIdEasternAlhafra's entrances.
enum
{
    EASTERN_ALHAFRA_FROM_ALHAFRA              = 1,
    EASTERN_ALHAFRA_FROM_EASTERN_ALHAFRA_SHIP = 2,
};

// SceneIdEasternAlhafra's exits.
enum
{
    EASTERN_ALHAFRA_TO_ALHAFRA              = 1,
    EASTERN_ALHAFRA_TO_EASTERN_ALHAFRA_SHIP = 2,
};

// SceneIdEasternAlhafraShip's entrances.
enum
{
    EASTERN_ALHAFRA_SHIP_FROM_EASTERN_ALHAFRA = 1,
};

// SceneIdEasternAlhafraShip's exits.
enum
{
    EASTERN_ALHAFRA_SHIP_TO_EASTERN_ALHAFRA = 1,
};

// SceneIdAlhafranCave's entrances.
enum
{
    ALHAFRAN_CAVE_FROM_ALHAFRA           = 1,
    ALHAFRAN_CAVE_FROM_ALHAFRA_JAIL_WEST = 4,
    ALHAFRAN_CAVE_FROM_ALHAFRA_JAIL_EAST = 5,
};

// SceneIdAlhafranCave's exits.
enum
{
    ALHAFRAN_CAVE_TO_ALHAFRA           = 1,
    ALHAFRAN_CAVE_TO_ALHAFRA_JAIL_WEST = 4,
    ALHAFRAN_CAVE_TO_ALHAFRA_JAIL_EAST = 5,
};

// SceneIdAlhafraJail's entrances.
enum
{
    ALHAFRA_JAIL_FROM_ALHAFRAN_CAVE_WEST = 6,
    ALHAFRA_JAIL_FROM_ALHAFRAN_CAVE_EAST = 7,
    ALHAFRA_JAIL_FROM_ALHAFRA            = 8,
};

// SceneIdAlhafraJail's exits.
enum
{
    ALHAFRA_JAIL_TO_ALHAFRAN_CAVE_WEST = 6,
    ALHAFRA_JAIL_TO_ALHAFRAN_CAVE_EAST = 7,
    ALHAFRA_JAIL_TO_ALHAFRA            = 8,
};

// SceneIdGondowanCliffs's entrances.
enum
{
    GONDOWAN_CLIFFS_FROM_WORLD_MAP_A             = 1,
    GONDOWAN_CLIFFS_FROM_WORLD_MAP_B             = 2,
    GONDOWAN_CLIFFS_FROM_GONDOWAN_CLIFFS_HIDEOUT = 3,
};

// SceneIdGondowanCliffs's exits.
enum
{
    GONDOWAN_CLIFFS_TO_WORLD_MAP_A             = 1,
    GONDOWAN_CLIFFS_TO_WORLD_MAP_B             = 2,
    GONDOWAN_CLIFFS_TO_GONDOWAN_CLIFFS_HIDEOUT = 3,
};

// SceneIdGondowanCliffsPass's entrances.
enum
{
    GONDOWAN_CLIFFS_PASS_FROM_WORLD_MAP_NORTH = 1,
    GONDOWAN_CLIFFS_PASS_FROM_WORLD_MAP_SOUTH = 2,
};

// SceneIdGondowanCliffsPass's exits.
enum
{
    GONDOWAN_CLIFFS_PASS_TO_WORLD_MAP_NORTH = 1,
    GONDOWAN_CLIFFS_PASS_TO_WORLD_MAP_SOUTH = 2,
};

// SceneIdGondowanCliffsHideout's entrances.
enum
{
    GONDOWAN_CLIFFS_HIDEOUT_FROM_GONDOWAN_CLIFFS = 1,
};

// SceneIdGondowanCliffsHideout's exits.
enum
{
    GONDOWAN_CLIFFS_HIDEOUT_TO_GONDOWAN_CLIFFS = 1,
};

// SceneIdNaribwe's entrances.
enum
{
    NARIBWE_FROM_NARIBWE_ROOMS_NORTHWEST = 1,
    NARIBWE_FROM_NARIBWE_ROOMS_WEST      = 2,
    NARIBWE_FROM_NARIBWE_ROOMS_SOUTHWEST = 3,
    NARIBWE_FROM_NARIBWE_ROOMS_SOUTHEAST = 4,
    NARIBWE_FROM_NARIBWE_ROOMS_NORTHEAST = 5,
    NARIBWE_FROM_WORLD_MAP_SOUTH         = 6,
};

// SceneIdNaribwe's exits.
enum
{
    NARIBWE_TO_NARIBWE_ROOMS_NORTHWEST = 1,
    NARIBWE_TO_NARIBWE_ROOMS_WEST      = 2,
    NARIBWE_TO_NARIBWE_ROOMS_SOUTHWEST = 3,
    NARIBWE_TO_NARIBWE_ROOMS_SOUTHEAST = 4,
    NARIBWE_TO_NARIBWE_ROOMS_NORTHEAST = 5,
    NARIBWE_TO_WORLD_MAP_SOUTH         = 6,
    NARIBWE_TO_WORLD_MAP_NORTH         = 7,
};

// SceneIdNaribweRooms's entrances.
enum
{
    NARIBWE_ROOMS_FROM_NARIBWE_NORTHWEST = 1,
    NARIBWE_ROOMS_FROM_NARIBWE_WEST      = 2,
    NARIBWE_ROOMS_FROM_NARIBWE_SOUTHWEST = 3,
    NARIBWE_ROOMS_FROM_NARIBWE_SOUTHEAST = 4,
    NARIBWE_ROOMS_FROM_NARIBWE_NORTHEAST = 5,
};

// SceneIdNaribweRooms's exits.
enum
{
    NARIBWE_ROOMS_TO_NARIBWE_NORTHWEST = 1,
    NARIBWE_ROOMS_TO_NARIBWE_WEST      = 2,
    NARIBWE_ROOMS_TO_NARIBWE_SOUTHWEST = 3,
    NARIBWE_ROOMS_TO_NARIBWE_SOUTHEAST = 4,
    NARIBWE_ROOMS_TO_NARIBWE_NORTHEAST = 5,
};

// SceneIdKibomboMountainsNorth's entrances.
enum
{
    KIBOMBO_MOUNTAINS_NORTH_FROM_WORLD_MAP                        = 1,
    KIBOMBO_MOUNTAINS_NORTH_FROM_KIBOMBO_MOUNTAINS_SOUTH_EAST_A   = 2,
    KIBOMBO_MOUNTAINS_NORTH_FROM_KIBOMBO_MOUNTAINS_SOUTH_EAST_B   = 3,
    KIBOMBO_MOUNTAINS_NORTH_FROM_KIBOMBO_MOUNTAINS_SOUTH_WEST     = 4,
    KIBOMBO_MOUNTAINS_NORTH_FROM_KIBOMBO_MOUNTAINS_CAVERN_NORTH   = 5,
    KIBOMBO_MOUNTAINS_NORTH_FROM_KIBOMBO_MOUNTAINS_CAVERN_SOUTH_A = 6,
    KIBOMBO_MOUNTAINS_NORTH_FROM_KIBOMBO_MOUNTAINS_CAVERN_SOUTH_B = 7,
};

// SceneIdKibomboMountainsNorth's exits.
enum
{
    KIBOMBO_MOUNTAINS_NORTH_TO_WORLD_MAP                        = 1,
    KIBOMBO_MOUNTAINS_NORTH_TO_KIBOMBO_MOUNTAINS_SOUTH_EAST_A   = 2,
    KIBOMBO_MOUNTAINS_NORTH_TO_KIBOMBO_MOUNTAINS_SOUTH_EAST_B   = 3,
    KIBOMBO_MOUNTAINS_NORTH_TO_KIBOMBO_MOUNTAINS_SOUTH_WEST     = 4,
    KIBOMBO_MOUNTAINS_NORTH_TO_KIBOMBO_MOUNTAINS_CAVERN_NORTH   = 5,
    KIBOMBO_MOUNTAINS_NORTH_TO_KIBOMBO_MOUNTAINS_CAVERN_SOUTH_A = 6,
    KIBOMBO_MOUNTAINS_NORTH_TO_KIBOMBO_MOUNTAINS_CAVERN_SOUTH_B = 7,
};

// SceneIdKibomboMountainsSouth's entrances.
enum
{
    KIBOMBO_MOUNTAINS_SOUTH_FROM_WORLD_MAP                      = 1,
    KIBOMBO_MOUNTAINS_SOUTH_FROM_KIBOMBO_MOUNTAINS_NORTH_EAST_A = 2,
    KIBOMBO_MOUNTAINS_SOUTH_FROM_KIBOMBO_MOUNTAINS_NORTH_EAST_B = 3,
    KIBOMBO_MOUNTAINS_SOUTH_FROM_KIBOMBO_MOUNTAINS_NORTH_WEST   = 4,
};

// SceneIdKibomboMountainsSouth's exits.
enum
{
    KIBOMBO_MOUNTAINS_SOUTH_TO_WORLD_MAP                      = 1,
    KIBOMBO_MOUNTAINS_SOUTH_TO_KIBOMBO_MOUNTAINS_NORTH_EAST_A = 2,
    KIBOMBO_MOUNTAINS_SOUTH_TO_KIBOMBO_MOUNTAINS_NORTH_EAST_B = 3,
    KIBOMBO_MOUNTAINS_SOUTH_TO_KIBOMBO_MOUNTAINS_NORTH_WEST   = 4,
};

// SceneIdKibomboMountainsCavern's entrances.
enum
{
    KIBOMBO_MOUNTAINS_CAVERN_FROM_KIBOMBO_MOUNTAINS_NORTH_NORTH   = 1,
    KIBOMBO_MOUNTAINS_CAVERN_FROM_KIBOMBO_MOUNTAINS_NORTH_SOUTH_A = 2,
    KIBOMBO_MOUNTAINS_CAVERN_FROM_KIBOMBO_MOUNTAINS_NORTH_SOUTH_B = 3,
};

// SceneIdKibomboMountainsCavern's exits.
enum
{
    KIBOMBO_MOUNTAINS_CAVERN_TO_KIBOMBO_MOUNTAINS_NORTH_NORTH   = 1,
    KIBOMBO_MOUNTAINS_CAVERN_TO_KIBOMBO_MOUNTAINS_NORTH_SOUTH_A = 2,
    KIBOMBO_MOUNTAINS_CAVERN_TO_KIBOMBO_MOUNTAINS_NORTH_SOUTH_B = 3,
};

// SceneIdKibombo's entrances.
enum
{
    KIBOMBO_FROM_WORLD_MAP                     = 1,
    KIBOMBO_FROM_KIBOMBO_STATUE_GROUNDS_EAST   = 2,
    KIBOMBO_FROM_KIBOMBO_HOUSES_NORTHWEST      = 3,
    KIBOMBO_FROM_KIBOMBO_HOUSES_NORTHEAST      = 4,
    KIBOMBO_FROM_KIBOMBO_HOUSES_EAST           = 5,
    KIBOMBO_FROM_KIBOMBO_HOUSES_WEST           = 6,
    KIBOMBO_FROM_KIBOMBO_HOUSES_SOUTHWEST      = 7,
    KIBOMBO_FROM_KIBOMBO_HOUSES_SOUTHEAST      = 8,
    KIBOMBO_FROM_KIBOMBO_STATUE_GROUNDS_WEST_A = 9,
    KIBOMBO_FROM_KIBOMBO_STATUE_GROUNDS_WEST_B = 10,
};

// SceneIdKibombo's exits.
enum
{
    KIBOMBO_TO_WORLD_MAP                     = 1,
    KIBOMBO_TO_KIBOMBO_STATUE_GROUNDS_EAST   = 2,
    KIBOMBO_TO_KIBOMBO_HOUSES_NORTHWEST      = 3,
    KIBOMBO_TO_KIBOMBO_HOUSES_NORTHEAST      = 4,
    KIBOMBO_TO_KIBOMBO_HOUSES_EAST           = 5,
    KIBOMBO_TO_KIBOMBO_HOUSES_WEST           = 6,
    KIBOMBO_TO_KIBOMBO_HOUSES_SOUTHWEST      = 7,
    KIBOMBO_TO_KIBOMBO_HOUSES_SOUTHEAST      = 8,
    KIBOMBO_TO_KIBOMBO_STATUE_GROUNDS_WEST_A = 9,
    KIBOMBO_TO_KIBOMBO_STATUE_GROUNDS_WEST_B = 10,
};

// SceneIdKibomboStatueGrounds's entrances.
enum
{
    KIBOMBO_STATUE_GROUNDS_FROM_KIBOMBO_EAST                = 1,
    KIBOMBO_STATUE_GROUNDS_FROM_KIBOMBO_WEST_A              = 2,
    KIBOMBO_STATUE_GROUNDS_FROM_GABOMBA_STATUE_ENTRANCE     = 3,
    KIBOMBO_STATUE_GROUNDS_FROM_GABOMBA_STATUE_CHAMBER_IDOL = 4,
    KIBOMBO_STATUE_GROUNDS_FROM_KIBOMBO_WEST_B              = 5,
};

// SceneIdKibomboStatueGrounds's exits.
enum
{
    KIBOMBO_STATUE_GROUNDS_TO_KIBOMBO_EAST                = 1,
    KIBOMBO_STATUE_GROUNDS_TO_KIBOMBO_WEST_A              = 2,
    KIBOMBO_STATUE_GROUNDS_TO_GABOMBA_STATUE_ENTRANCE     = 3,
    KIBOMBO_STATUE_GROUNDS_TO_GABOMBA_STATUE_CHAMBER_IDOL = 4,
    KIBOMBO_STATUE_GROUNDS_TO_KIBOMBO_WEST_B              = 5,
};

// SceneIdKibomboHouses's entrances.
enum
{
    KIBOMBO_HOUSES_FROM_KIBOMBO_NORTHWEST                   = 1,
    KIBOMBO_HOUSES_FROM_KIBOMBO_WEST                        = 4,
    KIBOMBO_HOUSES_FROM_KIBOMBO_EAST                        = 5,
    KIBOMBO_HOUSES_FROM_KIBOMBO_NORTHEAST                   = 6,
    KIBOMBO_HOUSES_FROM_KIBOMBO_SOUTHWEST                   = 8,
    KIBOMBO_HOUSES_FROM_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR = 9,
    KIBOMBO_HOUSES_FROM_KIBOMBO_SOUTHEAST                   = 10,
};

// SceneIdKibomboHouses's exits.
enum
{
    KIBOMBO_HOUSES_TO_KIBOMBO_NORTHWEST = 1,
    KIBOMBO_HOUSES_TO_KIBOMBO_WEST      = 4,
    KIBOMBO_HOUSES_TO_KIBOMBO_EAST      = 5,
    KIBOMBO_HOUSES_TO_KIBOMBO_NORTHEAST = 6,
    KIBOMBO_HOUSES_TO_KIBOMBO_SOUTHWEST = 8,
    KIBOMBO_HOUSES_TO_KIBOMBO_SOUTHEAST = 10,
};

// SceneIdKibomboCeremony's entrances.
enum
{
    KIBOMBO_CEREMONY_FROM_WORLD_MAP                              = 1,
    KIBOMBO_CEREMONY_FROM_KIBOMBO_STATUE_GROUNDS_CEREMONY_EAST   = 2,
    KIBOMBO_CEREMONY_FROM_KIBOMBO_HOUSES_NORTHWEST               = 3,
    KIBOMBO_CEREMONY_FROM_KIBOMBO_HOUSES_NORTHEAST               = 4,
    KIBOMBO_CEREMONY_FROM_KIBOMBO_HOUSES_EAST                    = 5,
    KIBOMBO_CEREMONY_FROM_KIBOMBO_HOUSES_WEST                    = 6,
    KIBOMBO_CEREMONY_FROM_KIBOMBO_HOUSES_SOUTHWEST               = 7,
    KIBOMBO_CEREMONY_FROM_KIBOMBO_HOUSES_SOUTHEAST               = 8,
    KIBOMBO_CEREMONY_FROM_KIBOMBO_STATUE_GROUNDS_CEREMONY_WEST_A = 9,
    KIBOMBO_CEREMONY_FROM_KIBOMBO_STATUE_GROUNDS_CEREMONY_WEST_B = 10,
};

// SceneIdKibomboCeremony's exits.
enum
{
    KIBOMBO_CEREMONY_TO_WORLD_MAP                              = 1,
    KIBOMBO_CEREMONY_TO_KIBOMBO_STATUE_GROUNDS_CEREMONY_EAST   = 2,
    KIBOMBO_CEREMONY_TO_KIBOMBO_HOUSES_NORTHWEST               = 3,
    KIBOMBO_CEREMONY_TO_KIBOMBO_HOUSES_NORTHEAST               = 4,
    KIBOMBO_CEREMONY_TO_KIBOMBO_HOUSES_EAST                    = 5,
    KIBOMBO_CEREMONY_TO_KIBOMBO_HOUSES_WEST                    = 6,
    KIBOMBO_CEREMONY_TO_KIBOMBO_HOUSES_SOUTHWEST               = 7,
    KIBOMBO_CEREMONY_TO_KIBOMBO_HOUSES_SOUTHEAST               = 8,
    KIBOMBO_CEREMONY_TO_KIBOMBO_STATUE_GROUNDS_CEREMONY_WEST_A = 9,
    KIBOMBO_CEREMONY_TO_KIBOMBO_STATUE_GROUNDS_CEREMONY_WEST_B = 10,
};

// SceneIdKibomboStatueGroundsCeremony's entrances. From 10 on they are the
// steps of the offering to the Great Gabomba, which cuts between the grounds,
// the statue's eyes room and its face: each plays its step on arrival
// (scKibomboInitStatueGroundsCeremony), and none is a door.
enum
{
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_KIBOMBO_CEREMONY_EAST             = 1,
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_KIBOMBO_CEREMONY_WEST_A           = 2,
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_GABOMBA_STATUE_ENTRANCE           = 3,
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_GABOMBA_STATUE_CHAMBER_IDOL_SOUTH = 4,
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_KIBOMBO_CEREMONY_WEST_B           = 5,
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_GABOMBA_STATUE_EYES_NORTH_A =
        10, // After
            // the
            // first
            // look
            // at
            // the
            // face:
            // Akafubu
            // presents
            // the
            // Black
            // Crystal
            // to
            // the
            // Great
            // Gabomba.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_GABOMBA_STATUE_EYES_NORTH_B =
        11, // After
            // the
            // charges
            // stick
            // in
            // the
            // broken
            // channel:
            // the
            // statue
            // stays
            // silent.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_GABOMBA_STATUE_EYES_SOUTH =
        12, // After
            // Kraden
            // sees
            // how
            // the
            // statue
            // works:
            // Akafubu
            // feels
            // the
            // witch
            // doctor's
            // power.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_GABOMBA_STATUE_CHAMBER_IDOL_NORTH =
        13, // The
            // mended
            // channel's
            // offering
            // when
            // no
            // charge
            // reaches
            // the
            // statue:
            // still
            // nothing.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_GABOMBA_STATUE_EYES_NORTH_D =
        14, // When
            // the
            // blue
            // charge
            // arrives
            // first:
            // the
            // Great
            // Gabomba
            // has
            // seen
            // the
            // jewel.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_GABOMBA_STATUE_EYES_NORTH_E =
        15, // When
            // the
            // red
            // charge
            // arrives
            // first:
            // its
            // eyes
            // flash
            // and
            // embers
            // rise
            // from
            // its
            // fire.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_FROM_GABOMBA_STATUE_FACE_EAST_A =
        16, // When both charges arrive together, after the face's eyes open:
            // its tongue takes the gift.
};

// SceneIdKibomboStatueGroundsCeremony's exits.
enum
{
    KIBOMBO_STATUE_GROUNDS_CEREMONY_TO_KIBOMBO_CEREMONY_EAST             = 1,
    KIBOMBO_STATUE_GROUNDS_CEREMONY_TO_KIBOMBO_CEREMONY_WEST_A           = 2,
    KIBOMBO_STATUE_GROUNDS_CEREMONY_TO_GABOMBA_STATUE_ENTRANCE           = 3,
    KIBOMBO_STATUE_GROUNDS_CEREMONY_TO_GABOMBA_STATUE_CHAMBER_IDOL_SOUTH = 4,
    KIBOMBO_STATUE_GROUNDS_CEREMONY_TO_KIBOMBO_CEREMONY_WEST_B           = 5,
    KIBOMBO_STATUE_GROUNDS_CEREMONY_TO_GABOMBA_STATUE_EYES_NORTH_A =
        10, // The
            // offering's
            // steps
            // back
            // into
            // the
            // statue,
            // none
            // of
            // them
            // a
            // door.
            // Once
            // the
            // Black
            // Crystal
            // is
            // presented:
            // the
            // party
            // watches
            // the
            // charges
            // stick.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_TO_GABOMBA_STATUE_EYES_NORTH_B =
        11, // Once
            // the
            // statue
            // stays
            // silent:
            // Kraden
            // sees
            // how
            // it
            // works.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_TO_GABOMBA_STATUE_EYES_SOUTH =
        12, // Back
            // to the
            // eyes
            // room,
            // by its
            // door
            // from
            // the
            // idol's
            // chamber,
            // after
            // any
            // other
            // step.
    KIBOMBO_STATUE_GROUNDS_CEREMONY_TO_GABOMBA_STATUE_CHAMBER_IDOL_NORTH =
        13, // Once the gift is taken: into the idol's chamber, where Piers asks
            // where the orb went.
};

// SceneIdGabombaStatueCorridors's entrances.
enum
{
    GABOMBA_STATUE_CORRIDORS_FROM_GABOMBA_STATUE_ENTRANCE   = 1,
    GABOMBA_STATUE_CORRIDORS_FROM_GABOMBA_STATUE_LOWER_COGS = 2,
};

// SceneIdGabombaStatueCorridors's exits.
enum
{
    GABOMBA_STATUE_CORRIDORS_TO_GABOMBA_STATUE_ENTRANCE   = 1,
    GABOMBA_STATUE_CORRIDORS_TO_GABOMBA_STATUE_LOWER_COGS = 2,
};

// SceneIdGabombaStatueLowerCogs's entrances.
enum
{
    GABOMBA_STATUE_LOWER_COGS_FROM_GABOMBA_STATUE_CORRIDORS       = 1,
    GABOMBA_STATUE_LOWER_COGS_FROM_GABOMBA_STATUE_STEEL_NORTHEAST = 2,
    GABOMBA_STATUE_LOWER_COGS_FROM_GABOMBA_STATUE_STEEL_WEST      = 3,
    GABOMBA_STATUE_LOWER_COGS_FROM_GABOMBA_STATUE_STEEL_EAST      = 4,
};

// SceneIdGabombaStatueLowerCogs's exits.
enum
{
    GABOMBA_STATUE_LOWER_COGS_TO_GABOMBA_STATUE_CORRIDORS       = 1,
    GABOMBA_STATUE_LOWER_COGS_TO_GABOMBA_STATUE_STEEL_NORTHEAST = 2,
    GABOMBA_STATUE_LOWER_COGS_TO_GABOMBA_STATUE_STEEL_WEST      = 3,
    GABOMBA_STATUE_LOWER_COGS_TO_GABOMBA_STATUE_STEEL_EAST      = 4,
};

// SceneIdGabombaStatueSteel's entrances.
enum
{
    GABOMBA_STATUE_STEEL_FROM_GABOMBA_STATUE_LOWER_COGS_NORTHEAST = 1,
    GABOMBA_STATUE_STEEL_FROM_GABOMBA_STATUE_LOWER_COGS_WEST      = 2,
    GABOMBA_STATUE_STEEL_FROM_GABOMBA_STATUE_LOWER_COGS_EAST      = 3,
    GABOMBA_STATUE_STEEL_FROM_GABOMBA_STATUE_MOUSE_NORTHWEST      = 4,
    GABOMBA_STATUE_STEEL_FROM_GABOMBA_STATUE_MOUSE_WEST           = 5,
    GABOMBA_STATUE_STEEL_FROM_GABOMBA_STATUE_MOUSE_EAST           = 6,
    GABOMBA_STATUE_STEEL_FROM_GABOMBA_STATUE_MOUSE_SOUTHEAST_A    = 7,
    GABOMBA_STATUE_STEEL_FROM_GABOMBA_STATUE_MOUSE_SOUTHEAST_B    = 8,
};

// SceneIdGabombaStatueSteel's exits.
enum
{
    GABOMBA_STATUE_STEEL_TO_GABOMBA_STATUE_LOWER_COGS_NORTHEAST = 1,
    GABOMBA_STATUE_STEEL_TO_GABOMBA_STATUE_LOWER_COGS_WEST      = 2,
    GABOMBA_STATUE_STEEL_TO_GABOMBA_STATUE_LOWER_COGS_EAST      = 3,
    GABOMBA_STATUE_STEEL_TO_GABOMBA_STATUE_MOUSE_NORTHWEST      = 4,
    GABOMBA_STATUE_STEEL_TO_GABOMBA_STATUE_MOUSE_WEST           = 5,
    GABOMBA_STATUE_STEEL_TO_GABOMBA_STATUE_MOUSE_EAST           = 6,
};

// SceneIdGabombaStatueMouse's entrances.
enum
{
    GABOMBA_STATUE_MOUSE_FROM_GABOMBA_STATUE_STEEL_NORTHWEST = 1,
    GABOMBA_STATUE_MOUSE_FROM_GABOMBA_STATUE_STEEL_WEST      = 2,
    GABOMBA_STATUE_MOUSE_FROM_GABOMBA_STATUE_STEEL_EAST      = 3,
    GABOMBA_STATUE_MOUSE_FROM_GABOMBA_STATUE_UPPER_COGS      = 4,
};

// SceneIdGabombaStatueMouse's exits.
enum
{
    GABOMBA_STATUE_MOUSE_TO_GABOMBA_STATUE_STEEL_NORTHWEST   = 1,
    GABOMBA_STATUE_MOUSE_TO_GABOMBA_STATUE_STEEL_WEST        = 2,
    GABOMBA_STATUE_MOUSE_TO_GABOMBA_STATUE_STEEL_EAST        = 3,
    GABOMBA_STATUE_MOUSE_TO_GABOMBA_STATUE_UPPER_COGS        = 4,
    GABOMBA_STATUE_MOUSE_TO_GABOMBA_STATUE_STEEL_SOUTHEAST_A = 5,
    GABOMBA_STATUE_MOUSE_TO_GABOMBA_STATUE_STEEL_SOUTHEAST_B = 6,
};

// SceneIdGabombaStatueUpperCogs's entrances.
enum
{
    GABOMBA_STATUE_UPPER_COGS_FROM_GABOMBA_STATUE_MOUSE        = 1,
    GABOMBA_STATUE_UPPER_COGS_FROM_GABOMBA_STATUE_CHAMBER_IDOL = 2,
};

// SceneIdGabombaStatueUpperCogs's exits.
enum
{
    GABOMBA_STATUE_UPPER_COGS_TO_GABOMBA_STATUE_MOUSE        = 1,
    GABOMBA_STATUE_UPPER_COGS_TO_GABOMBA_STATUE_CHAMBER_IDOL = 2,
};

// SceneIdGabombaStatueChamberIdol's entrances.
enum
{
    GABOMBA_STATUE_CHAMBER_IDOL_FROM_GABOMBA_STATUE_UPPER_COGS             = 1,
    GABOMBA_STATUE_CHAMBER_IDOL_FROM_GABOMBA_STATUE_EYES_EAST              = 2,
    GABOMBA_STATUE_CHAMBER_IDOL_FROM_KIBOMBO_STATUE_GROUNDS                = 3,
    GABOMBA_STATUE_CHAMBER_IDOL_FROM_GABOMBA_STATUE_CHAMBER_LIFT           = 4,
    GABOMBA_STATUE_CHAMBER_IDOL_FROM_KIBOMBO_STATUE_GROUNDS_CEREMONY_NORTH = 5,
    GABOMBA_STATUE_CHAMBER_IDOL_FROM_GABOMBA_STATUE_EYES_WEST              = 6,
};

// SceneIdGabombaStatueChamberIdol's exits.
enum
{
    GABOMBA_STATUE_CHAMBER_IDOL_TO_GABOMBA_STATUE_UPPER_COGS   = 1,
    GABOMBA_STATUE_CHAMBER_IDOL_TO_GABOMBA_STATUE_EYES_EAST    = 2,
    GABOMBA_STATUE_CHAMBER_IDOL_TO_KIBOMBO_STATUE_GROUNDS      = 3,
    GABOMBA_STATUE_CHAMBER_IDOL_TO_GABOMBA_STATUE_CHAMBER_LIFT = 4,
};

// SceneIdGabombaStatueEyes's entrances.
enum
{
    GABOMBA_STATUE_EYES_FROM_GABOMBA_STATUE_CHAMBER_IDOL_EAST = 1,
    GABOMBA_STATUE_EYES_FROM_KIBOMBO_STATUE_GROUNDS_CEREMONY_NORTH_A =
        2, // The
           // offering's
           // steps,
           // played
           // on
           // arrival
           // (scGabombaStatueWatchTheChargesStick,
           // then
           // scGabombaStatueSeeHowItWorks);
           // neither
           // is
           // a
           // door.
    GABOMBA_STATUE_EYES_FROM_KIBOMBO_STATUE_GROUNDS_CEREMONY_NORTH_B_A = 3,
};

// SceneIdGabombaStatueEyes's exits.
enum
{
    GABOMBA_STATUE_EYES_TO_GABOMBA_STATUE_CHAMBER_IDOL_EAST = 1,
    GABOMBA_STATUE_EYES_TO_GABOMBA_STATUE_FACE_EAST_A_A =
        10, // From 10 on, the
            // offering's steps out
            // of the eyes room,
            // none of them a door.
            // This one's row leads
            // where 17's does, to
            // the face as it
            // answers; no script
            // here requests it by
            // name.
    GABOMBA_STATUE_EYES_TO_GABOMBA_STATUE_FACE_EAST_B = 11, // Once Akafubu
                                                            // calls "Focus your
                                                            // energies!": the
                                                            // first look at the
                                                            // Great Gabomba's
                                                            // face.
    GABOMBA_STATUE_EYES_TO_KIBOMBO_STATUE_GROUNDS_CEREMONY_NORTH_B_B =
        12,                                                 // Once
                                                            // the
                                                            // charges
                                                            // stick
                                                            // in
                                                            // the
                                                            // broken
                                                            // channel.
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
        18, // Once the party has
            // told Akafubu how it
            // mended the channel.
};

// SceneIdGabombaStatueChamberLift's entrances.
enum
{
    GABOMBA_STATUE_CHAMBER_LIFT_FROM_GABOMBA_STATUE_CHAMBER_IDOL         = 1,
    GABOMBA_STATUE_CHAMBER_LIFT_FROM_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR = 2,
};

// SceneIdGabombaStatueChamberLift's exits.
enum
{
    GABOMBA_STATUE_CHAMBER_LIFT_TO_GABOMBA_STATUE_CHAMBER_IDOL         = 1,
    GABOMBA_STATUE_CHAMBER_LIFT_TO_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR = 2,
};

// SceneIdGabombaStatueEntrance's entrances.
enum
{
    GABOMBA_STATUE_ENTRANCE_FROM_KIBOMBO_STATUE_GROUNDS   = 1,
    GABOMBA_STATUE_ENTRANCE_FROM_GABOMBA_STATUE_CORRIDORS = 2,
};

// SceneIdGabombaStatueEntrance's exits.
enum
{
    GABOMBA_STATUE_ENTRANCE_TO_KIBOMBO_STATUE_GROUNDS   = 1,
    GABOMBA_STATUE_ENTRANCE_TO_GABOMBA_STATUE_CORRIDORS = 2,
};

// SceneIdGabombaStatueChamberWitchDoctor's entrances.
enum
{
    GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR_FROM_GABOMBA_STATUE_CHAMBER_LIFT   = 1,
    GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR_FROM_GABOMBA_CATACOMBS_TELEPORTERS = 2,
};

// SceneIdGabombaStatueChamberWitchDoctor's exits.
enum
{
    GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR_TO_GABOMBA_STATUE_CHAMBER_LIFT   = 1,
    GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR_TO_GABOMBA_CATACOMBS_TELEPORTERS = 2,
    GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR_TO_KIBOMBO_HOUSES                = 3,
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

// SceneIdGabombaStatueFace's exits.
enum
{
    GABOMBA_STATUE_FACE_TO_KIBOMBO_STATUE_GROUNDS_CEREMONY_EAST_A = 10,
    GABOMBA_STATUE_FACE_TO_KIBOMBO_STATUE_GROUNDS_CEREMONY_EAST_B = 11,
};

// SceneIdGabombaCatacombsTeleporters's entrances.
enum
{
    GABOMBA_CATACOMBS_TELEPORTERS_FROM_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR = 1,
    GABOMBA_CATACOMBS_TELEPORTERS_FROM_GABOMBA_CATACOMBS_MUD_NORTHEAST     = 2,
};

// SceneIdGabombaCatacombsTeleporters's exits.
enum
{
    GABOMBA_CATACOMBS_TELEPORTERS_TO_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR = 1,
    GABOMBA_CATACOMBS_TELEPORTERS_TO_GABOMBA_CATACOMBS_MUD_NORTHEAST     = 2,
    GABOMBA_CATACOMBS_TELEPORTERS_TO_GABOMBA_CATACOMBS_MUD_WEST          = 3,
    GABOMBA_CATACOMBS_TELEPORTERS_TO_GABOMBA_CATACOMBS_MUD_EAST          = 4,
    GABOMBA_CATACOMBS_TELEPORTERS_TO_GABOMBA_CATACOMBS_MUD_SOUTH         = 5,
};

// SceneIdGabombaCatacombsMud's entrances.
enum
{
    GABOMBA_CATACOMBS_MUD_FROM_GABOMBA_CATACOMBS_TELEPORTERS_NORTHEAST = 1,
    GABOMBA_CATACOMBS_MUD_FROM_GABOMBA_CATACOMBS_HIDDEN_WALL           = 2,
    GABOMBA_CATACOMBS_MUD_FROM_GABOMBA_CATACOMBS_TELEPORTERS_WEST      = 3,
    GABOMBA_CATACOMBS_MUD_FROM_GABOMBA_CATACOMBS_TELEPORTERS_EAST      = 4,
    GABOMBA_CATACOMBS_MUD_FROM_GABOMBA_CATACOMBS_TELEPORTERS_SOUTH     = 5,
};

// SceneIdGabombaCatacombsMud's exits.
enum
{
    GABOMBA_CATACOMBS_MUD_TO_GABOMBA_CATACOMBS_TELEPORTERS_NORTHEAST = 1,
    GABOMBA_CATACOMBS_MUD_TO_GABOMBA_CATACOMBS_HIDDEN_WALL           = 2,
};

// SceneIdGabombaCatacombsHiddenWall's entrances.
enum
{
    GABOMBA_CATACOMBS_HIDDEN_WALL_FROM_GABOMBA_CATACOMBS_MUD    = 1,
    GABOMBA_CATACOMBS_HIDDEN_WALL_FROM_GABOMBA_CATACOMBS_STREAM = 2,
};

// SceneIdGabombaCatacombsHiddenWall's exits.
enum
{
    GABOMBA_CATACOMBS_HIDDEN_WALL_TO_GABOMBA_CATACOMBS_MUD    = 1,
    GABOMBA_CATACOMBS_HIDDEN_WALL_TO_GABOMBA_CATACOMBS_STREAM = 2,
};

// SceneIdGabombaCatacombsTomegathericon's entrances.
enum
{
    GABOMBA_CATACOMBS_TOMEGATHERICON_FROM_GABOMBA_CATACOMBS_STREAM = 1,
};

// SceneIdGabombaCatacombsTomegathericon's exits.
enum
{
    GABOMBA_CATACOMBS_TOMEGATHERICON_TO_GABOMBA_CATACOMBS_STREAM = 1,
};

// SceneIdGabombaCatacombsStream's entrances.
enum
{
    GABOMBA_CATACOMBS_STREAM_FROM_GABOMBA_CATACOMBS_HIDDEN_WALL    = 1,
    GABOMBA_CATACOMBS_STREAM_FROM_GABOMBA_CATACOMBS_TOMEGATHERICON = 2,
};

// SceneIdGabombaCatacombsStream's exits.
enum
{
    GABOMBA_CATACOMBS_STREAM_TO_GABOMBA_CATACOMBS_HIDDEN_WALL    = 1,
    GABOMBA_CATACOMBS_STREAM_TO_GABOMBA_CATACOMBS_TOMEGATHERICON = 2,
};

// SceneIdWestIndraIslet's entrances.
enum
{
    WEST_INDRA_ISLET_FROM_WORLD_MAP    = 1,
    WEST_INDRA_ISLET_FROM_CHAMPA_ROOMS = 2,
};

// SceneIdWestIndraIslet's exits.
enum
{
    WEST_INDRA_ISLET_TO_WORLD_MAP    = 1,
    WEST_INDRA_ISLET_TO_CHAMPA_ROOMS = 2,
};

// SceneIdEastTundariaIslet's entrances.
enum
{
    EAST_TUNDARIA_ISLET_FROM_WORLD_MAP              = 1,
    EAST_TUNDARIA_ISLET_FROM_MIKASALLA_ROOMS_HOUSES = 2,
};

// SceneIdEastTundariaIslet's exits.
enum
{
    EAST_TUNDARIA_ISLET_TO_WORLD_MAP              = 1,
    EAST_TUNDARIA_ISLET_TO_MIKASALLA_ROOMS_HOUSES = 2,
};

// SceneIdNorthOseniaIslet's entrances.
enum
{
    NORTH_OSENIA_ISLET_FROM_WORLD_MAP_A        = 1,
    NORTH_OSENIA_ISLET_FROM_DAILA_ROOMS_HOUSES = 3,
};

// SceneIdNorthOseniaIslet's exits.
enum
{
    NORTH_OSENIA_ISLET_TO_WORLD_MAP_A        = 1,
    NORTH_OSENIA_ISLET_TO_WORLD_MAP_B        = 2,
    NORTH_OSENIA_ISLET_TO_DAILA_ROOMS_HOUSES = 3,
    NORTH_OSENIA_ISLET_TO_WORLD_MAP_C        = 4,
};

// SceneIdSoutheastAngaraIslet's entrances.
enum
{
    SOUTHEAST_ANGARA_ISLET_FROM_WORLD_MAP    = 10,
    SOUTHEAST_ANGARA_ISLET_FROM_CHAMPA_ROOMS = 11,
};

// SceneIdSoutheastAngaraIslet's exits.
enum
{
    SOUTHEAST_ANGARA_ISLET_TO_WORLD_MAP    = 10,
    SOUTHEAST_ANGARA_ISLET_TO_CHAMPA_ROOMS = 11,
};

// SceneIdSeaOfTimeIslet's entrances.
enum
{
    SEA_OF_TIME_ISLET_FROM_WORLD_MAP            = 1,
    SEA_OF_TIME_ISLET_FROM_APOJII_ISLANDS_SHOPS = 2,
    SEA_OF_TIME_ISLET_FROM_ISLET_CAVE_HALLS     = 5,
};

// SceneIdSeaOfTimeIslet's exits.
enum
{
    SEA_OF_TIME_ISLET_TO_WORLD_MAP            = 1,
    SEA_OF_TIME_ISLET_TO_APOJII_ISLANDS_SHOPS = 2,
    SEA_OF_TIME_ISLET_TO_ISLET_CAVE_HALLS     = 5,
};

// SceneIdIsletCaveHalls's entrances.
enum
{
    ISLET_CAVE_HALLS_FROM_SEA_OF_TIME_ISLET    = 1,
    ISLET_CAVE_HALLS_FROM_ISLET_CAVE_CORRIDORS = 8,
};

// SceneIdIsletCaveHalls's exits.
enum
{
    ISLET_CAVE_HALLS_TO_SEA_OF_TIME_ISLET    = 1,
    ISLET_CAVE_HALLS_TO_ISLET_CAVE_CORRIDORS = 8,
};

// SceneIdIsletCaveCorridors's entrances.
enum
{
    ISLET_CAVE_CORRIDORS_FROM_ISLET_CAVE_HALLS    = 1,
    ISLET_CAVE_CORRIDORS_FROM_ISLET_CAVE_SENTINEL = 10,
};

// SceneIdIsletCaveCorridors's exits.
enum
{
    ISLET_CAVE_CORRIDORS_TO_ISLET_CAVE_HALLS    = 1,
    ISLET_CAVE_CORRIDORS_TO_ISLET_CAVE_SENTINEL = 10,
};

// SceneIdIsletCaveSentinel's entrances.
enum
{
    ISLET_CAVE_SENTINEL_FROM_ISLET_CAVE_CORRIDORS = 1,
};

// SceneIdIsletCaveSentinel's exits.
enum
{
    ISLET_CAVE_SENTINEL_TO_ISLET_CAVE_CORRIDORS = 1,
};

// SceneIdYallam's entrances.
enum
{
    YALLAM_FROM_YALLAM_ROOMS_INN_SOUTHEAST = 1,
    YALLAM_FROM_YALLAM_ROOMS_INN_SOUTH     = 2,
    YALLAM_FROM_YALLAM_ROOMS_SHOPS_EAST    = 3,
    YALLAM_FROM_YALLAM_ROOMS_INN_WEST      = 4,
    YALLAM_FROM_YALLAM_ROOMS_SHOPS_NORTH   = 5,
    YALLAM_FROM_YALLAM_ROOMS_SHOPS_WEST    = 6,
    YALLAM_FROM_YALLAM_ROOMS_INN_NORTHEAST = 7,
    YALLAM_FROM_MIKASALLA_ROOMS_SANCTUM    = 8,
    YALLAM_FROM_YALLAM_CAVE_EAST           = 9,
    YALLAM_FROM_WORLD_MAP_SOUTH            = 10,
    YALLAM_FROM_WORLD_MAP_NORTH            = 11,
    YALLAM_FROM_YALLAM_CAVE_WEST           = 13,
};

// SceneIdYallam's exits.
enum
{
    YALLAM_TO_YALLAM_ROOMS_INN_SOUTHEAST = 1,
    YALLAM_TO_YALLAM_ROOMS_INN_SOUTH     = 2,
    YALLAM_TO_YALLAM_ROOMS_SHOPS_EAST    = 3,
    YALLAM_TO_YALLAM_ROOMS_INN_WEST      = 4,
    YALLAM_TO_YALLAM_ROOMS_SHOPS_NORTH   = 5,
    YALLAM_TO_YALLAM_ROOMS_SHOPS_WEST    = 6,
    YALLAM_TO_YALLAM_ROOMS_INN_NORTHEAST = 7,
    YALLAM_TO_MIKASALLA_ROOMS_SANCTUM    = 8,
    YALLAM_TO_YALLAM_CAVE_EAST           = 9,
    YALLAM_TO_WORLD_MAP_SOUTH            = 10,
    YALLAM_TO_WORLD_MAP_NORTH            = 11,
    YALLAM_TO_YALLAM_CAVE_WEST           = 13,
};

// SceneIdYallamCave's entrances.
enum
{
    YALLAM_CAVE_FROM_YALLAM_EAST = 6,
    YALLAM_CAVE_FROM_YALLAM_WEST = 7,
};

// SceneIdYallamCave's exits.
enum
{
    YALLAM_CAVE_TO_YALLAM_EAST = 6,
    YALLAM_CAVE_TO_YALLAM_WEST = 7,
};

// SceneIdYallamRoomsInn's entrances.
enum
{
    YALLAM_ROOMS_INN_FROM_YALLAM_SOUTHEAST = 1,
    YALLAM_ROOMS_INN_FROM_YALLAM_SOUTH     = 2,
    YALLAM_ROOMS_INN_FROM_YALLAM_NORTHEAST = 3,
    YALLAM_ROOMS_INN_FROM_YALLAM_WEST      = 4,
};

// SceneIdYallamRoomsInn's exits.
enum
{
    YALLAM_ROOMS_INN_TO_YALLAM_SOUTHEAST = 1,
    YALLAM_ROOMS_INN_TO_YALLAM_SOUTH     = 2,
    YALLAM_ROOMS_INN_TO_YALLAM_NORTHEAST = 3,
    YALLAM_ROOMS_INN_TO_YALLAM_WEST      = 4,
};

// SceneIdYallamRoomsShops's entrances.
enum
{
    YALLAM_ROOMS_SHOPS_FROM_YALLAM_EAST  = 1,
    YALLAM_ROOMS_SHOPS_FROM_YALLAM_WEST  = 2,
    YALLAM_ROOMS_SHOPS_FROM_YALLAM_NORTH = 3,
};

// SceneIdYallamRoomsShops's exits.
enum
{
    YALLAM_ROOMS_SHOPS_TO_YALLAM_EAST  = 1,
    YALLAM_ROOMS_SHOPS_TO_YALLAM_WEST  = 2,
    YALLAM_ROOMS_SHOPS_TO_YALLAM_NORTH = 3,
};

// SceneIdTaopoSwampEntrance's entrances.
enum
{
    TAOPO_SWAMP_ENTRANCE_FROM_WORLD_MAP             = 1,
    TAOPO_SWAMP_ENTRANCE_FROM_TAOPO_SWAMP_MUD_NORTH = 2,
    TAOPO_SWAMP_ENTRANCE_FROM_TAOPO_SWAMP_MUD_SOUTH = 3,
};

// SceneIdTaopoSwampEntrance's exits.
enum
{
    TAOPO_SWAMP_ENTRANCE_TO_WORLD_MAP             = 1,
    TAOPO_SWAMP_ENTRANCE_TO_TAOPO_SWAMP_MUD_NORTH = 2,
    TAOPO_SWAMP_ENTRANCE_TO_TAOPO_SWAMP_MUD_SOUTH = 3,
};

// SceneIdTaopoSwampMud's entrances.
enum
{
    TAOPO_SWAMP_MUD_FROM_TAOPO_SWAMP_ENTRANCE_NORTH   = 1,
    TAOPO_SWAMP_MUD_FROM_TAOPO_SWAMP_ENTRANCE_SOUTH   = 2,
    TAOPO_SWAMP_MUD_FROM_TAOPO_SWAMP_TEAR_STONES_WEST = 3,
    TAOPO_SWAMP_MUD_FROM_TAOPO_SWAMP_POOL             = 4,
    TAOPO_SWAMP_MUD_FROM_TAOPO_SWAMP_TEAR_STONES_EAST = 5,
};

// SceneIdTaopoSwampMud's exits.
enum
{
    TAOPO_SWAMP_MUD_TO_TAOPO_SWAMP_ENTRANCE_NORTH   = 1,
    TAOPO_SWAMP_MUD_TO_TAOPO_SWAMP_ENTRANCE_SOUTH   = 2,
    TAOPO_SWAMP_MUD_TO_TAOPO_SWAMP_TEAR_STONES_WEST = 3,
    TAOPO_SWAMP_MUD_TO_TAOPO_SWAMP_POOL             = 4,
    TAOPO_SWAMP_MUD_TO_TAOPO_SWAMP_TEAR_STONES_EAST = 5,
};

// SceneIdTaopoSwampTearStones's entrances.
enum
{
    TAOPO_SWAMP_TEAR_STONES_FROM_TAOPO_SWAMP_MUD_WEST    = 3,
    TAOPO_SWAMP_TEAR_STONES_FROM_TAOPO_SWAMP_MUD_EAST    = 5,
    TAOPO_SWAMP_TEAR_STONES_FROM_TAOPO_SWAMP_VENTS_NORTH = 6,
    TAOPO_SWAMP_TEAR_STONES_FROM_TAOPO_SWAMP_VENTS_SOUTH = 7,
};

// SceneIdTaopoSwampTearStones's exits.
enum
{
    TAOPO_SWAMP_TEAR_STONES_TO_TAOPO_SWAMP_MUD_WEST    = 3,
    TAOPO_SWAMP_TEAR_STONES_TO_TAOPO_SWAMP_MUD_EAST    = 5,
    TAOPO_SWAMP_TEAR_STONES_TO_TAOPO_SWAMP_VENTS_NORTH = 6,
    TAOPO_SWAMP_TEAR_STONES_TO_TAOPO_SWAMP_VENTS_SOUTH = 7,
};

// SceneIdTaopoSwampFlower's entrances.
enum
{
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_WEST_A    = 1,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_A    = 2,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_WEST_B    = 10,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_WEST_C    = 11,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_SOUTHEAST = 12,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_B    = 13,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_C    = 14,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_D    = 15,
    TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_E    = 16,
};

// SceneIdTaopoSwampFlower's exits.
enum
{
    TAOPO_SWAMP_FLOWER_TO_TAOPO_SWAMP_VENTS_WEST_A = 1,
    TAOPO_SWAMP_FLOWER_TO_TAOPO_SWAMP_VENTS_EAST_A = 2,
};

// SceneIdTaopoSwampVents's entrances.
enum
{
    TAOPO_SWAMP_VENTS_FROM_TAOPO_SWAMP_FLOWER_WEST_A     = 1,
    TAOPO_SWAMP_VENTS_FROM_TAOPO_SWAMP_TEAR_STONES_NORTH = 2,
    TAOPO_SWAMP_VENTS_FROM_TAOPO_SWAMP_TEAR_STONES_SOUTH = 3,
    TAOPO_SWAMP_VENTS_FROM_TAOPO_SWAMP_FLOWER_EAST_A     = 4,
};

// SceneIdTaopoSwampVents's exits.
enum
{
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_WEST_A     = 1,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_TEAR_STONES_NORTH = 2,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_TEAR_STONES_SOUTH = 3,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_A     = 4,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_WEST_B     = 10,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_WEST_C     = 11,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_SOUTHEAST  = 12,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_B     = 13,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_C     = 14,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_D     = 15,
    TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_E     = 16,
};

// SceneIdTaopoSwampPool's entrances.
enum
{
    TAOPO_SWAMP_POOL_FROM_TAOPO_SWAMP_ICE_PILLAR = 1,
    TAOPO_SWAMP_POOL_FROM_TAOPO_SWAMP_MUD        = 4,
};

// SceneIdTaopoSwampPool's exits.
enum
{
    TAOPO_SWAMP_POOL_TO_TAOPO_SWAMP_ICE_PILLAR = 1,
    TAOPO_SWAMP_POOL_TO_TAOPO_SWAMP_MUD        = 4,
};

// SceneIdTaopoSwampIcePillar's entrances.
enum
{
    TAOPO_SWAMP_ICE_PILLAR_FROM_TAOPO_SWAMP_POOL           = 1,
    TAOPO_SWAMP_ICE_PILLAR_FROM_TAOPO_SWAMP_ROPE_SOUTH     = 2,
    TAOPO_SWAMP_ICE_PILLAR_FROM_TAOPO_SWAMP_ROPE_NORTHWEST = 3,
};

// SceneIdTaopoSwampIcePillar's exits.
enum
{
    TAOPO_SWAMP_ICE_PILLAR_TO_TAOPO_SWAMP_POOL           = 1,
    TAOPO_SWAMP_ICE_PILLAR_TO_TAOPO_SWAMP_ROPE_SOUTH     = 2,
    TAOPO_SWAMP_ICE_PILLAR_TO_TAOPO_SWAMP_ROPE_NORTHWEST = 3,
    TAOPO_SWAMP_ICE_PILLAR_TO_TAOPO_SWAMP_ROPE_EAST_A    = 10,
    TAOPO_SWAMP_ICE_PILLAR_TO_TAOPO_SWAMP_ROPE_EAST_B    = 12,
};

// SceneIdTaopoSwampRope's entrances.
enum
{
    TAOPO_SWAMP_ROPE_FROM_TAOPO_SWAMP_LAVA_STREAM          = 1,
    TAOPO_SWAMP_ROPE_FROM_TAOPO_SWAMP_ICE_PILLAR_SOUTH     = 2,
    TAOPO_SWAMP_ROPE_FROM_TAOPO_SWAMP_ICE_PILLAR_NORTHWEST = 3,
    TAOPO_SWAMP_ROPE_FROM_TAOPO_SWAMP_ICE_PILLAR_EAST      = 9,
};

// SceneIdTaopoSwampRope's exits.
enum
{
    TAOPO_SWAMP_ROPE_TO_TAOPO_SWAMP_LAVA_STREAM          = 1,
    TAOPO_SWAMP_ROPE_TO_TAOPO_SWAMP_ICE_PILLAR_SOUTH     = 2,
    TAOPO_SWAMP_ROPE_TO_TAOPO_SWAMP_ICE_PILLAR_NORTHWEST = 3,
};

// SceneIdTaopoSwampLavaRocks's entrances.
enum
{
    TAOPO_SWAMP_LAVA_ROCKS_FROM_TAOPO_SWAMP_LAVA_STREAM_EAST = 3,
    TAOPO_SWAMP_LAVA_ROCKS_FROM_TAOPO_SWAMP_LAVA_STREAM_WEST = 4,
};

// SceneIdTaopoSwampLavaRocks's exits.
enum
{
    TAOPO_SWAMP_LAVA_ROCKS_TO_TAOPO_SWAMP_LAVA_STREAM_EAST = 3,
    TAOPO_SWAMP_LAVA_ROCKS_TO_TAOPO_SWAMP_LAVA_STREAM_WEST = 4,
};

// SceneIdTaopoSwampLavaStream's entrances.
enum
{
    TAOPO_SWAMP_LAVA_STREAM_FROM_TAOPO_SWAMP_ROPE            = 1,
    TAOPO_SWAMP_LAVA_STREAM_FROM_TAOPO_SWAMP_STAR_DUST       = 2,
    TAOPO_SWAMP_LAVA_STREAM_FROM_TAOPO_SWAMP_LAVA_ROCKS_EAST = 3,
    TAOPO_SWAMP_LAVA_STREAM_FROM_TAOPO_SWAMP_LAVA_ROCKS_WEST = 4,
};

// SceneIdTaopoSwampLavaStream's exits.
enum
{
    TAOPO_SWAMP_LAVA_STREAM_TO_TAOPO_SWAMP_ROPE            = 1,
    TAOPO_SWAMP_LAVA_STREAM_TO_TAOPO_SWAMP_STAR_DUST       = 2,
    TAOPO_SWAMP_LAVA_STREAM_TO_TAOPO_SWAMP_LAVA_ROCKS_EAST = 3,
    TAOPO_SWAMP_LAVA_STREAM_TO_TAOPO_SWAMP_LAVA_ROCKS_WEST = 4,
};

// SceneIdTaopoSwampStarDust's entrances.
enum
{
    TAOPO_SWAMP_STAR_DUST_FROM_TAOPO_SWAMP_LAVA_STREAM = 2,
};

// SceneIdTaopoSwampStarDust's exits.
enum
{
    TAOPO_SWAMP_STAR_DUST_TO_TAOPO_SWAMP_LAVA_STREAM = 2,
};

// SceneIdApojiiIslands's entrances.
enum
{
    APOJII_ISLANDS_FROM_WORLD_MAP_A                    = 1,
    APOJII_ISLANDS_FROM_APOJII_ISLANDS_HAZE_NORTH      = 2,
    APOJII_ISLANDS_FROM_APOJII_ISLANDS_HAZE_SOUTH      = 3,
    APOJII_ISLANDS_FROM_APOJII_ISLANDS_SHOPS_SOUTHEAST = 4,
    APOJII_ISLANDS_FROM_APOJII_ISLANDS_SHOPS_SOUTHWEST = 5,
    APOJII_ISLANDS_FROM_APOJII_ISLANDS_SHOPS_EAST      = 6,
    APOJII_ISLANDS_FROM_APOJII_ISLANDS_SHOPS_WEST      = 7,
    APOJII_ISLANDS_FROM_APOJII_ISLANDS_SHOPS_NORTHWEST = 8,
    APOJII_ISLANDS_FROM_MIKASALLA_ROOMS_SANCTUM        = 9,
};

// SceneIdApojiiIslands's exits.
enum
{
    APOJII_ISLANDS_TO_WORLD_MAP_A                    = 1,
    APOJII_ISLANDS_TO_APOJII_ISLANDS_HAZE_NORTH      = 2,
    APOJII_ISLANDS_TO_APOJII_ISLANDS_HAZE_SOUTH      = 3,
    APOJII_ISLANDS_TO_APOJII_ISLANDS_SHOPS_SOUTHEAST = 4,
    APOJII_ISLANDS_TO_APOJII_ISLANDS_SHOPS_SOUTHWEST = 5,
    APOJII_ISLANDS_TO_APOJII_ISLANDS_SHOPS_EAST      = 6,
    APOJII_ISLANDS_TO_APOJII_ISLANDS_SHOPS_WEST      = 7,
    APOJII_ISLANDS_TO_APOJII_ISLANDS_SHOPS_NORTHWEST = 8,
    APOJII_ISLANDS_TO_MIKASALLA_ROOMS_SANCTUM        = 9,
    APOJII_ISLANDS_TO_WORLD_MAP_AQUA_ROCK            = 77,
};

// SceneIdApojiiIslandsHaze's entrances.
enum
{
    APOJII_ISLANDS_HAZE_FROM_APOJII_ISLANDS_NORTH          = 1,
    APOJII_ISLANDS_HAZE_FROM_APOJII_ISLANDS_SOUTH          = 2,
    APOJII_ISLANDS_HAZE_FROM_APOJII_ISLANDS_CAVE_SOUTHWEST = 3,
    APOJII_ISLANDS_HAZE_FROM_APOJII_ISLANDS_CAVE_SOUTHEAST = 4,
    APOJII_ISLANDS_HAZE_FROM_APOJII_ISLANDS_CAVE_NORTH     = 5,
};

// SceneIdApojiiIslandsHaze's exits.
enum
{
    APOJII_ISLANDS_HAZE_TO_APOJII_ISLANDS_NORTH          = 1,
    APOJII_ISLANDS_HAZE_TO_APOJII_ISLANDS_SOUTH          = 2,
    APOJII_ISLANDS_HAZE_TO_APOJII_ISLANDS_CAVE_SOUTHWEST = 3,
    APOJII_ISLANDS_HAZE_TO_APOJII_ISLANDS_CAVE_SOUTHEAST = 4,
    APOJII_ISLANDS_HAZE_TO_APOJII_ISLANDS_CAVE_NORTH     = 5,
};

// SceneIdApojiiIslandsShops's entrances.
enum
{
    APOJII_ISLANDS_SHOPS_FROM_APOJII_ISLANDS_SOUTHEAST = 1,
    APOJII_ISLANDS_SHOPS_FROM_APOJII_ISLANDS_SOUTHWEST = 2,
    APOJII_ISLANDS_SHOPS_FROM_APOJII_ISLANDS_EAST      = 3,
    APOJII_ISLANDS_SHOPS_FROM_APOJII_ISLANDS_WEST      = 4,
    APOJII_ISLANDS_SHOPS_FROM_APOJII_ISLANDS_NORTHWEST = 5,
    APOJII_ISLANDS_SHOPS_FROM_SEA_OF_TIME_ISLET        = 6,
};

// SceneIdApojiiIslandsShops's exits.
enum
{
    APOJII_ISLANDS_SHOPS_TO_APOJII_ISLANDS_SOUTHEAST = 1,
    APOJII_ISLANDS_SHOPS_TO_APOJII_ISLANDS_SOUTHWEST = 2,
    APOJII_ISLANDS_SHOPS_TO_APOJII_ISLANDS_EAST      = 3,
    APOJII_ISLANDS_SHOPS_TO_APOJII_ISLANDS_WEST      = 4,
    APOJII_ISLANDS_SHOPS_TO_APOJII_ISLANDS_NORTHWEST = 5,
    APOJII_ISLANDS_SHOPS_TO_SEA_OF_TIME_ISLET        = 6,
};

// SceneIdApojiiIslandsCave's entrances.
enum
{
    APOJII_ISLANDS_CAVE_FROM_APOJII_ISLANDS_HAZE_SOUTHWEST = 3,
    APOJII_ISLANDS_CAVE_FROM_APOJII_ISLANDS_HAZE_SOUTHEAST = 4,
    APOJII_ISLANDS_CAVE_FROM_APOJII_ISLANDS_HAZE_NORTH     = 5,
};

// SceneIdApojiiIslandsCave's exits.
enum
{
    APOJII_ISLANDS_CAVE_TO_APOJII_ISLANDS_HAZE_SOUTHWEST = 3,
    APOJII_ISLANDS_CAVE_TO_APOJII_ISLANDS_HAZE_SOUTHEAST = 4,
    APOJII_ISLANDS_CAVE_TO_APOJII_ISLANDS_HAZE_NORTH     = 5,
};

// SceneIdAquaRockEntrance's entrances.
enum
{
    AQUA_ROCK_ENTRANCE_FROM_WORLD_MAP_SOUTH             = 1,
    AQUA_ROCK_ENTRANCE_FROM_AQUA_ROCK_SUMMIT_A          = 2,
    AQUA_ROCK_ENTRANCE_FROM_AQUA_ROCK_SUMMIT_B          = 3,
    AQUA_ROCK_ENTRANCE_FROM_AQUA_ROCK_INSIDE_LOWER_EXIT = 4,
    AQUA_ROCK_ENTRANCE_FROM_WORLD_MAP_NORTH             = 5,
    AQUA_ROCK_ENTRANCE_FROM_AQUA_ROCK_SUMMIT_D          = 7,
};

// SceneIdAquaRockEntrance's exits.
enum
{
    AQUA_ROCK_ENTRANCE_TO_WORLD_MAP_SOUTH             = 1,
    AQUA_ROCK_ENTRANCE_TO_AQUA_ROCK_SUMMIT_A          = 2,
    AQUA_ROCK_ENTRANCE_TO_AQUA_ROCK_SUMMIT_B          = 3,
    AQUA_ROCK_ENTRANCE_TO_AQUA_ROCK_INSIDE_LOWER_EXIT = 4,
    AQUA_ROCK_ENTRANCE_TO_AQUA_ROCK_SUMMIT_C          = 6,
    AQUA_ROCK_ENTRANCE_TO_APOJII_ISLANDS              = 77,
};

// SceneIdAquaRockSummit's entrances.
enum
{
    AQUA_ROCK_SUMMIT_FROM_AQUA_ROCK_INSIDE_ENTRANCE = 1,
    AQUA_ROCK_SUMMIT_FROM_AQUA_ROCK_ENTRANCE_A      = 2,
    AQUA_ROCK_SUMMIT_FROM_AQUA_ROCK_ENTRANCE_B      = 3,
    AQUA_ROCK_SUMMIT_FROM_AQUA_ROCK_ENTRANCE_C      = 6,
};

// SceneIdAquaRockSummit's exits.
enum
{
    AQUA_ROCK_SUMMIT_TO_AQUA_ROCK_INSIDE_ENTRANCE = 1,
    AQUA_ROCK_SUMMIT_TO_AQUA_ROCK_ENTRANCE_A      = 2,
    AQUA_ROCK_SUMMIT_TO_AQUA_ROCK_ENTRANCE_B      = 3,
    AQUA_ROCK_SUMMIT_TO_AQUA_ROCK_ENTRANCE_D      = 7,
};

// SceneIdAquaRockInsideFloodedHall's entrances.
enum
{
    AQUA_ROCK_INSIDE_FLOODED_HALL_FROM_AQUA_ROCK_INSIDE_TIGHTROPE      = 1,
    AQUA_ROCK_INSIDE_FLOODED_HALL_FROM_AQUA_ROCK_INSIDE_LOWER_EXIT     = 10,
    AQUA_ROCK_INSIDE_FLOODED_HALL_FROM_AQUA_ROCK_INSIDE_AQUARIUS_STONE = 11,
};

// SceneIdAquaRockInsideFloodedHall's exits.
enum
{
    AQUA_ROCK_INSIDE_FLOODED_HALL_TO_AQUA_ROCK_INSIDE_TIGHTROPE      = 1,
    AQUA_ROCK_INSIDE_FLOODED_HALL_TO_AQUA_ROCK_INSIDE_LOWER_EXIT     = 10,
    AQUA_ROCK_INSIDE_FLOODED_HALL_TO_AQUA_ROCK_INSIDE_AQUARIUS_STONE = 11,
};

// SceneIdAquaRockInsideSteam's entrances.
enum
{
    AQUA_ROCK_INSIDE_STEAM_FROM_AQUA_ROCK_INSIDE_PSYNERGY_STONE         = 1,
    AQUA_ROCK_INSIDE_STEAM_FROM_AQUA_ROCK_INSIDE_TIGHTROPE              = 4,
    AQUA_ROCK_INSIDE_STEAM_FROM_AQUA_ROCK_INSIDE_AQUARIUS_STONE_NORTH_A = 5,
    AQUA_ROCK_INSIDE_STEAM_FROM_AQUA_ROCK_INSIDE_AQUARIUS_STONE_NORTH_B = 6,
    AQUA_ROCK_INSIDE_STEAM_FROM_AQUA_ROCK_INSIDE_AQUARIUS_STONE_SOUTH   = 9,
};

// SceneIdAquaRockInsideSteam's exits.
enum
{
    AQUA_ROCK_INSIDE_STEAM_TO_AQUA_ROCK_INSIDE_PSYNERGY_STONE         = 1,
    AQUA_ROCK_INSIDE_STEAM_TO_AQUA_ROCK_INSIDE_TIGHTROPE              = 4,
    AQUA_ROCK_INSIDE_STEAM_TO_AQUA_ROCK_INSIDE_AQUARIUS_STONE_NORTH_A = 5,
    AQUA_ROCK_INSIDE_STEAM_TO_AQUA_ROCK_INSIDE_AQUARIUS_STONE_NORTH_B = 6,
    AQUA_ROCK_INSIDE_STEAM_TO_AQUA_ROCK_INSIDE_AQUARIUS_STONE_SOUTH   = 9,
};

// SceneIdAquaRockInsideAquariusStone's entrances.
enum
{
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_FROM_AQUA_ROCK_INSIDE_FLOODED_HALL    = 1,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_FROM_AQUA_ROCK_INSIDE_STEAM_NORTH_A   = 2,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_FROM_AQUA_ROCK_INSIDE_PARCH_TABLET    = 3,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_FROM_AQUA_ROCK_INSIDE_LOWER_EXIT_WEST = 4,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_FROM_AQUA_ROCK_INSIDE_LOWER_EXIT_EAST = 5,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_FROM_AQUA_ROCK_INSIDE_STEAM_SOUTH     = 6,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_FROM_AQUA_ROCK_INSIDE_PSYNERGY_STONE  = 7,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_FROM_AQUA_ROCK_INSIDE_STEAM_NORTH_B   = 8,
};

// SceneIdAquaRockInsideAquariusStone's exits.
enum
{
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_TO_AQUA_ROCK_INSIDE_FLOODED_HALL    = 1,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_TO_AQUA_ROCK_INSIDE_STEAM_NORTH_A   = 2,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_TO_AQUA_ROCK_INSIDE_PARCH_TABLET    = 3,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_TO_AQUA_ROCK_INSIDE_LOWER_EXIT_WEST = 4,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_TO_AQUA_ROCK_INSIDE_LOWER_EXIT_EAST = 5,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_TO_AQUA_ROCK_INSIDE_STEAM_SOUTH     = 6,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_TO_AQUA_ROCK_INSIDE_PSYNERGY_STONE  = 7,
    AQUA_ROCK_INSIDE_AQUARIUS_STONE_TO_AQUA_ROCK_INSIDE_STEAM_NORTH_B   = 8,
};

// SceneIdAquaRockInsideLowerExit's entrances.
enum
{
    AQUA_ROCK_INSIDE_LOWER_EXIT_FROM_AQUA_ROCK_ENTRANCE                   = 1,
    AQUA_ROCK_INSIDE_LOWER_EXIT_FROM_AQUA_ROCK_INSIDE_FLOODED_HALL        = 2,
    AQUA_ROCK_INSIDE_LOWER_EXIT_FROM_AQUA_ROCK_INSIDE_WATERFALL           = 3,
    AQUA_ROCK_INSIDE_LOWER_EXIT_FROM_AQUA_ROCK_INSIDE_AQUARIUS_STONE_WEST = 4,
    AQUA_ROCK_INSIDE_LOWER_EXIT_FROM_AQUA_ROCK_INSIDE_AQUARIUS_STONE_EAST = 5,
    AQUA_ROCK_INSIDE_LOWER_EXIT_FROM_AQUA_ROCK_INSIDE_VENTS               = 6,
    AQUA_ROCK_INSIDE_LOWER_EXIT_FROM_AQUA_ROCK_INSIDE_TIGHTROPE           = 9,
};

// SceneIdAquaRockInsideLowerExit's exits.
enum
{
    AQUA_ROCK_INSIDE_LOWER_EXIT_TO_AQUA_ROCK_ENTRANCE                   = 1,
    AQUA_ROCK_INSIDE_LOWER_EXIT_TO_AQUA_ROCK_INSIDE_FLOODED_HALL        = 2,
    AQUA_ROCK_INSIDE_LOWER_EXIT_TO_AQUA_ROCK_INSIDE_WATERFALL           = 3,
    AQUA_ROCK_INSIDE_LOWER_EXIT_TO_AQUA_ROCK_INSIDE_AQUARIUS_STONE_WEST = 4,
    AQUA_ROCK_INSIDE_LOWER_EXIT_TO_AQUA_ROCK_INSIDE_AQUARIUS_STONE_EAST = 5,
    AQUA_ROCK_INSIDE_LOWER_EXIT_TO_AQUA_ROCK_INSIDE_VENTS               = 6,
    AQUA_ROCK_INSIDE_LOWER_EXIT_TO_AQUA_ROCK_INSIDE_TIGHTROPE           = 9,
};

// SceneIdAquaRockInsideVents's entrances.
enum
{
    AQUA_ROCK_INSIDE_VENTS_FROM_AQUA_ROCK_INSIDE_ENTRANCE_NORTHWEST = 1,
    AQUA_ROCK_INSIDE_VENTS_FROM_AQUA_ROCK_INSIDE_ENTRANCE_NORTH     = 2,
    AQUA_ROCK_INSIDE_VENTS_FROM_AQUA_ROCK_INSIDE_ENTRANCE_EAST      = 3,
    AQUA_ROCK_INSIDE_VENTS_FROM_AQUA_ROCK_INSIDE_LOWER_EXIT         = 6,
    AQUA_ROCK_INSIDE_VENTS_FROM_AQUA_ROCK_INSIDE_ENTRANCE_SOUTH     = 7,
};

// SceneIdAquaRockInsideVents's exits.
enum
{
    AQUA_ROCK_INSIDE_VENTS_TO_AQUA_ROCK_INSIDE_ENTRANCE_NORTHWEST = 1,
    AQUA_ROCK_INSIDE_VENTS_TO_AQUA_ROCK_INSIDE_ENTRANCE_NORTH     = 2,
    AQUA_ROCK_INSIDE_VENTS_TO_AQUA_ROCK_INSIDE_ENTRANCE_EAST      = 3,
    AQUA_ROCK_INSIDE_VENTS_TO_AQUA_ROCK_INSIDE_LOWER_EXIT         = 6,
    AQUA_ROCK_INSIDE_VENTS_TO_AQUA_ROCK_INSIDE_ENTRANCE_SOUTH     = 7,
};

// SceneIdAquaRockInsideEntrance's entrances.
enum
{
    AQUA_ROCK_INSIDE_ENTRANCE_FROM_AQUA_ROCK_INSIDE_VENTS_NORTHWEST = 1,
    AQUA_ROCK_INSIDE_ENTRANCE_FROM_AQUA_ROCK_INSIDE_VENTS_NORTH     = 2,
    AQUA_ROCK_INSIDE_ENTRANCE_FROM_AQUA_ROCK_INSIDE_VENTS_EAST      = 3,
    AQUA_ROCK_INSIDE_ENTRANCE_FROM_AQUA_ROCK_INSIDE_VENTS_SOUTH     = 12,
    AQUA_ROCK_INSIDE_ENTRANCE_FROM_AQUA_ROCK_SUMMIT                 = 13,
};

// SceneIdAquaRockInsideEntrance's exits.
enum
{
    AQUA_ROCK_INSIDE_ENTRANCE_TO_AQUA_ROCK_INSIDE_VENTS_NORTHWEST = 1,
    AQUA_ROCK_INSIDE_ENTRANCE_TO_AQUA_ROCK_INSIDE_VENTS_NORTH     = 2,
    AQUA_ROCK_INSIDE_ENTRANCE_TO_AQUA_ROCK_INSIDE_VENTS_EAST      = 3,
    AQUA_ROCK_INSIDE_ENTRANCE_TO_AQUA_ROCK_INSIDE_VENTS_SOUTH     = 12,
    AQUA_ROCK_INSIDE_ENTRANCE_TO_AQUA_ROCK_SUMMIT                 = 13,
};

// SceneIdAquaRockInsidePsynergyStone's entrances.
enum
{
    AQUA_ROCK_INSIDE_PSYNERGY_STONE_FROM_AQUA_ROCK_INSIDE_STEAM          = 1,
    AQUA_ROCK_INSIDE_PSYNERGY_STONE_FROM_AQUA_ROCK_INSIDE_TIGHTROPE_EAST = 2,
    AQUA_ROCK_INSIDE_PSYNERGY_STONE_FROM_AQUA_ROCK_INSIDE_TIGHTROPE_WEST = 3,
    AQUA_ROCK_INSIDE_PSYNERGY_STONE_FROM_AQUA_ROCK_INSIDE_AQUARIUS_STONE = 4,
};

// SceneIdAquaRockInsidePsynergyStone's exits.
enum
{
    AQUA_ROCK_INSIDE_PSYNERGY_STONE_TO_AQUA_ROCK_INSIDE_STEAM          = 1,
    AQUA_ROCK_INSIDE_PSYNERGY_STONE_TO_AQUA_ROCK_INSIDE_TIGHTROPE_EAST = 2,
    AQUA_ROCK_INSIDE_PSYNERGY_STONE_TO_AQUA_ROCK_INSIDE_TIGHTROPE_WEST = 3,
    AQUA_ROCK_INSIDE_PSYNERGY_STONE_TO_AQUA_ROCK_INSIDE_AQUARIUS_STONE = 4,
};

// SceneIdAquaRockInsideTightrope's entrances.
enum
{
    AQUA_ROCK_INSIDE_TIGHTROPE_FROM_AQUA_ROCK_INSIDE_FLOODED_HALL        = 1,
    AQUA_ROCK_INSIDE_TIGHTROPE_FROM_AQUA_ROCK_INSIDE_PSYNERGY_STONE_WEST = 2,
    AQUA_ROCK_INSIDE_TIGHTROPE_FROM_AQUA_ROCK_INSIDE_PSYNERGY_STONE_EAST = 3,
    AQUA_ROCK_INSIDE_TIGHTROPE_FROM_AQUA_ROCK_INSIDE_LOWER_EXIT          = 4,
    AQUA_ROCK_INSIDE_TIGHTROPE_FROM_AQUA_ROCK_INSIDE_STEAM               = 5,
    AQUA_ROCK_INSIDE_TIGHTROPE_FROM_AQUA_ROCK_INSIDE_WATERFALL_EAST      = 6,
    AQUA_ROCK_INSIDE_TIGHTROPE_FROM_AQUA_ROCK_INSIDE_WATERFALL_NORTHEAST = 7,
    AQUA_ROCK_INSIDE_TIGHTROPE_FROM_AQUA_ROCK_INSIDE_WATERFALL_WEST      = 8,
};

// SceneIdAquaRockInsideTightrope's exits.
enum
{
    AQUA_ROCK_INSIDE_TIGHTROPE_TO_AQUA_ROCK_INSIDE_FLOODED_HALL        = 1,
    AQUA_ROCK_INSIDE_TIGHTROPE_TO_AQUA_ROCK_INSIDE_PSYNERGY_STONE_WEST = 2,
    AQUA_ROCK_INSIDE_TIGHTROPE_TO_AQUA_ROCK_INSIDE_PSYNERGY_STONE_EAST = 3,
    AQUA_ROCK_INSIDE_TIGHTROPE_TO_AQUA_ROCK_INSIDE_LOWER_EXIT          = 4,
    AQUA_ROCK_INSIDE_TIGHTROPE_TO_AQUA_ROCK_INSIDE_STEAM               = 5,
    AQUA_ROCK_INSIDE_TIGHTROPE_TO_AQUA_ROCK_INSIDE_WATERFALL_EAST      = 6,
    AQUA_ROCK_INSIDE_TIGHTROPE_TO_AQUA_ROCK_INSIDE_WATERFALL_NORTHEAST = 7,
    AQUA_ROCK_INSIDE_TIGHTROPE_TO_AQUA_ROCK_INSIDE_WATERFALL_WEST      = 8,
};

// SceneIdAquaRockInsideWaterfall's entrances.
enum
{
    AQUA_ROCK_INSIDE_WATERFALL_FROM_AQUA_ROCK_INSIDE_TIGHTROPE_WEST      = 1,
    AQUA_ROCK_INSIDE_WATERFALL_FROM_AQUA_ROCK_INSIDE_LOWER_EXIT          = 2,
    AQUA_ROCK_INSIDE_WATERFALL_FROM_AQUA_ROCK_INSIDE_TIGHTROPE_NORTHEAST = 3,
    AQUA_ROCK_INSIDE_WATERFALL_FROM_AQUA_ROCK_INSIDE_TIGHTROPE_EAST      = 4,
};

// SceneIdAquaRockInsideWaterfall's exits.
enum
{
    AQUA_ROCK_INSIDE_WATERFALL_TO_AQUA_ROCK_INSIDE_TIGHTROPE_WEST      = 1,
    AQUA_ROCK_INSIDE_WATERFALL_TO_AQUA_ROCK_INSIDE_LOWER_EXIT          = 2,
    AQUA_ROCK_INSIDE_WATERFALL_TO_AQUA_ROCK_INSIDE_TIGHTROPE_NORTHEAST = 3,
    AQUA_ROCK_INSIDE_WATERFALL_TO_AQUA_ROCK_INSIDE_TIGHTROPE_EAST      = 4,
};

// SceneIdAquaRockInsideParchTablet's entrances.
enum
{
    AQUA_ROCK_INSIDE_PARCH_TABLET_FROM_AQUA_ROCK_INSIDE_AQUARIUS_STONE = 1,
};

// SceneIdAquaRockInsideParchTablet's exits.
enum
{
    AQUA_ROCK_INSIDE_PARCH_TABLET_TO_AQUA_ROCK_INSIDE_AQUARIUS_STONE = 1,
};

// SceneIdIzumoRooms's entrances.
enum
{
    IZUMO_ROOMS_FROM_IZUMO_SOUTHEAST_A = 1,
    IZUMO_ROOMS_FROM_IZUMO_SOUTHEAST_B = 2,
    IZUMO_ROOMS_FROM_IZUMO_SOUTHWEST   = 3,
    IZUMO_ROOMS_FROM_IZUMO_SOUTH       = 4,
    IZUMO_ROOMS_FROM_IZUMO_NORTHWEST   = 5,
    IZUMO_ROOMS_FROM_IZUMO_NORTHEAST   = 6,
    IZUMO_ROOMS_FROM_IZUMO_NORTH       = 7,
};

// SceneIdIzumoRooms's exits.
enum
{
    IZUMO_ROOMS_TO_IZUMO_SOUTHEAST_A = 1,
    IZUMO_ROOMS_TO_IZUMO_SOUTHEAST_B = 2,
    IZUMO_ROOMS_TO_IZUMO_SOUTHWEST   = 3,
    IZUMO_ROOMS_TO_IZUMO_SOUTH       = 4,
    IZUMO_ROOMS_TO_IZUMO_NORTHWEST   = 5,
    IZUMO_ROOMS_TO_IZUMO_NORTHEAST   = 6,
    IZUMO_ROOMS_TO_IZUMO_NORTH       = 7,
};

// SceneIdIzumo's entrances.
enum
{
    IZUMO_FROM_WORLD_MAP               = 1,
    IZUMO_FROM_IZUMO_ROOMS_SOUTHEAST_A = 2,
    IZUMO_FROM_IZUMO_ROOMS_SOUTHEAST_B = 3,
    IZUMO_FROM_IZUMO_ROOMS_SOUTHWEST   = 4,
    IZUMO_FROM_IZUMO_ROOMS_SOUTH       = 5,
    IZUMO_FROM_IZUMO_ROOMS_NORTHWEST   = 6,
    IZUMO_FROM_IZUMO_ROOMS_NORTHEAST   = 7,
    IZUMO_FROM_IZUMO_ROOMS_NORTH       = 8,
    IZUMO_FROM_IZUMO_RUINS_UPPER       = 10,
};

// SceneIdIzumo's exits.
enum
{
    IZUMO_TO_WORLD_MAP               = 1,
    IZUMO_TO_IZUMO_ROOMS_SOUTHEAST_A = 2,
    IZUMO_TO_IZUMO_ROOMS_SOUTHEAST_B = 3,
    IZUMO_TO_IZUMO_ROOMS_SOUTHWEST   = 4,
    IZUMO_TO_IZUMO_ROOMS_SOUTH       = 5,
    IZUMO_TO_IZUMO_ROOMS_NORTHWEST   = 6,
    IZUMO_TO_IZUMO_ROOMS_NORTHEAST   = 7,
    IZUMO_TO_IZUMO_ROOMS_NORTH       = 8,
    IZUMO_TO_IZUMO_RUINS_UPPER       = 10,
};

// SceneIdIzumoRuinsUpper's entrances.
enum
{
    IZUMO_RUINS_UPPER_FROM_IZUMO             = 1,
    IZUMO_RUINS_UPPER_FROM_IZUMO_RUINS_LOWER = 4,
};

// SceneIdIzumoRuinsUpper's exits.
enum
{
    IZUMO_RUINS_UPPER_TO_IZUMO             = 1,
    IZUMO_RUINS_UPPER_TO_IZUMO_RUINS_LOWER = 4,
};

// SceneIdIzumoRuinsLower's entrances.
enum
{
    IZUMO_RUINS_LOWER_FROM_IZUMO_RUINS_UPPER = 1,
};

// SceneIdIzumoRuinsLower's exits.
enum
{
    IZUMO_RUINS_LOWER_TO_IZUMO_RUINS_UPPER = 1,
};

// SceneIdGaiaRockEntrance's entrances.
enum
{
    GAIA_ROCK_ENTRANCE_FROM_GAIA_ROCK_CLIFFS          = 1,
    GAIA_ROCK_ENTRANCE_FROM_GAIA_ROCK_INSIDE_ENTRANCE = 4,
    GAIA_ROCK_ENTRANCE_FROM_WORLD_MAP                 = 5,
};

// SceneIdGaiaRockEntrance's exits.
enum
{
    GAIA_ROCK_ENTRANCE_TO_GAIA_ROCK_CLIFFS          = 1,
    GAIA_ROCK_ENTRANCE_TO_GAIA_ROCK_INSIDE_ENTRANCE = 4,
    GAIA_ROCK_ENTRANCE_TO_WORLD_MAP                 = 5,
};

// SceneIdGaiaRockCliffs's entrances.
enum
{
    GAIA_ROCK_CLIFFS_FROM_GAIA_ROCK_ENTRANCE     = 1,
    GAIA_ROCK_CLIFFS_FROM_GAIA_ROCK_DANCING_IDOL = 4,
};

// SceneIdGaiaRockCliffs's exits.
enum
{
    GAIA_ROCK_CLIFFS_TO_GAIA_ROCK_ENTRANCE     = 1,
    GAIA_ROCK_CLIFFS_TO_GAIA_ROCK_DANCING_IDOL = 4,
};

// SceneIdGaiaRockDancingIdol's entrances.
enum
{
    GAIA_ROCK_DANCING_IDOL_FROM_GAIA_ROCK_CLIFFS = 1,
};

// SceneIdGaiaRockDancingIdol's exits.
enum
{
    GAIA_ROCK_DANCING_IDOL_TO_GAIA_ROCK_CLIFFS = 1,
};

// SceneIdGaiaRockInsideMaze's entrances.
enum
{
    GAIA_ROCK_INSIDE_MAZE_FROM_GAIA_ROCK_INSIDE_ENTRANCE_A    = 1,
    GAIA_ROCK_INSIDE_MAZE_FROM_GAIA_ROCK_INSIDE_ENTRANCE_B    = 9,
    GAIA_ROCK_INSIDE_MAZE_FROM_GAIA_ROCK_INSIDE_TWIN_ALTARS_A = 20,
};

// SceneIdGaiaRockInsideMaze's exits.
enum
{
    GAIA_ROCK_INSIDE_MAZE_TO_GAIA_ROCK_INSIDE_ENTRANCE_B    = 9,
    GAIA_ROCK_INSIDE_MAZE_TO_GAIA_ROCK_INSIDE_COBWEB        = 21,
    GAIA_ROCK_INSIDE_MAZE_TO_GAIA_ROCK_INSIDE_TWIN_ALTARS_B = 22,
    GAIA_ROCK_INSIDE_MAZE_TO_GAIA_ROCK_INSIDE_TWIN_ALTARS_C = 23,
    GAIA_ROCK_INSIDE_MAZE_TO_GAIA_ROCK_INSIDE_TWIN_ALTARS_D = 24,
    GAIA_ROCK_INSIDE_MAZE_TO_GAIA_ROCK_INSIDE_ENTRANCE_C    = 250,
};

// SceneIdGaiaRockInsideEntrance's entrances.
enum
{
    GAIA_ROCK_INSIDE_ENTRANCE_FROM_GAIA_ROCK_ENTRANCE              = 1,
    GAIA_ROCK_INSIDE_ENTRANCE_FROM_GAIA_ROCK_INSIDE_MAZE           = 4,
    GAIA_ROCK_INSIDE_ENTRANCE_FROM_GAIA_ROCK_INSIDE_PLATFORMS_WEST = 7,
    GAIA_ROCK_INSIDE_ENTRANCE_FROM_GAIA_ROCK_INSIDE_PLATFORMS_EAST = 10,
};

// SceneIdGaiaRockInsideEntrance's exits.
enum
{
    GAIA_ROCK_INSIDE_ENTRANCE_TO_GAIA_ROCK_ENTRANCE              = 1,
    GAIA_ROCK_INSIDE_ENTRANCE_TO_GAIA_ROCK_INSIDE_MAZE           = 4,
    GAIA_ROCK_INSIDE_ENTRANCE_TO_GAIA_ROCK_INSIDE_PLATFORMS_WEST = 7,
    GAIA_ROCK_INSIDE_ENTRANCE_TO_GAIA_ROCK_INSIDE_PLATFORMS_EAST = 10,
};

// SceneIdGaiaRockInsideTwinAltars's entrances.
enum
{
    GAIA_ROCK_INSIDE_TWIN_ALTARS_FROM_GAIA_ROCK_INSIDE_PLATFORMS          = 1,
    GAIA_ROCK_INSIDE_TWIN_ALTARS_FROM_GAIA_ROCK_INSIDE_COBWEB_NORTHWEST   = 2,
    GAIA_ROCK_INSIDE_TWIN_ALTARS_FROM_GAIA_ROCK_INSIDE_COBWEB_SOUTHEAST_A = 3,
    GAIA_ROCK_INSIDE_TWIN_ALTARS_FROM_GAIA_ROCK_INSIDE_COBWEB_SOUTHEAST_B = 6,
};

// SceneIdGaiaRockInsideTwinAltars's exits.
enum
{
    GAIA_ROCK_INSIDE_TWIN_ALTARS_TO_GAIA_ROCK_INSIDE_PLATFORMS          = 1,
    GAIA_ROCK_INSIDE_TWIN_ALTARS_TO_GAIA_ROCK_INSIDE_COBWEB_NORTHWEST   = 2,
    GAIA_ROCK_INSIDE_TWIN_ALTARS_TO_GAIA_ROCK_INSIDE_COBWEB_SOUTHEAST_A = 3,
    GAIA_ROCK_INSIDE_TWIN_ALTARS_TO_GAIA_ROCK_INSIDE_MAZE               = 20,
};

// SceneIdGaiaRockInsidePlatforms's entrances.
enum
{
    GAIA_ROCK_INSIDE_PLATFORMS_FROM_GAIA_ROCK_INSIDE_ENTRANCE_EAST_A = 1,
    GAIA_ROCK_INSIDE_PLATFORMS_FROM_GAIA_ROCK_INSIDE_ENTRANCE_EAST_B = 2,
    GAIA_ROCK_INSIDE_PLATFORMS_FROM_GAIA_ROCK_INSIDE_TWIN_ALTARS     = 3,
};

// SceneIdGaiaRockInsidePlatforms's exits.
enum
{
    GAIA_ROCK_INSIDE_PLATFORMS_TO_GAIA_ROCK_INSIDE_ENTRANCE_EAST_A = 1,
    GAIA_ROCK_INSIDE_PLATFORMS_TO_GAIA_ROCK_INSIDE_ENTRANCE_EAST_B = 2,
    GAIA_ROCK_INSIDE_PLATFORMS_TO_GAIA_ROCK_INSIDE_TWIN_ALTARS     = 3,
};

// SceneIdGaiaRockInsideCobweb's entrances.
enum
{
    GAIA_ROCK_INSIDE_COBWEB_FROM_GAIA_ROCK_INSIDE_MAZE_A                    = 4,
    GAIA_ROCK_INSIDE_COBWEB_FROM_GAIA_ROCK_INSIDE_TWIN_ALTARS_SOUTHEAST_A_A = 6,
    GAIA_ROCK_INSIDE_COBWEB_FROM_GAIA_ROCK_INSIDE_TWIN_ALTARS_NORTHWEST     = 7,
};

// SceneIdGaiaRockInsideCobweb's exits.
enum
{
    GAIA_ROCK_INSIDE_COBWEB_TO_GAIA_ROCK_INSIDE_TWIN_ALTARS_NORTHWEST     = 7,
    GAIA_ROCK_INSIDE_COBWEB_TO_GAIA_ROCK_INSIDE_TWIN_ALTARS_SOUTHEAST_A_B = 8,
    GAIA_ROCK_INSIDE_COBWEB_TO_GAIA_ROCK_INSIDE_TWIN_ALTARS_SOUTHEAST_B   = 9,
    GAIA_ROCK_INSIDE_COBWEB_TO_GAIA_ROCK_INSIDE_MAZE_B                    = 20,
};

// SceneIdChampa's entrances.
enum
{
    CHAMPA_FROM_CHAMPA_ROOMS_SOUTHWEST_A  = 1,
    CHAMPA_FROM_CHAMPA_ROOMS_SOUTHWEST_B  = 2,
    CHAMPA_FROM_CHAMPA_ROOMS_NORTH        = 3,
    CHAMPA_FROM_CHAMPA_ROOMS_WEST         = 4,
    CHAMPA_FROM_CHAMPA_ROOMS_NORTHEAST    = 5,
    CHAMPA_FROM_CHAMPA_ROOMS_EAST         = 6,
    CHAMPA_FROM_CHAMPA_SANCTUM            = 7,
    CHAMPA_FROM_CHAMPA_CLIFF_CAVES_LOWER  = 8,
    CHAMPA_FROM_WORLD_MAP                 = 9,
    CHAMPA_FROM_CHAMPA_CLIFF_CAVES_MIDDLE = 10,
    CHAMPA_FROM_CHAMPA_CLIFF_CAVES_UPPER  = 11,
};

// SceneIdChampa's exits.
enum
{
    CHAMPA_TO_CHAMPA_ROOMS_SOUTHWEST_A  = 1,
    CHAMPA_TO_CHAMPA_ROOMS_SOUTHWEST_B  = 2,
    CHAMPA_TO_CHAMPA_ROOMS_NORTH        = 3,
    CHAMPA_TO_CHAMPA_ROOMS_WEST         = 4,
    CHAMPA_TO_CHAMPA_ROOMS_NORTHEAST    = 5,
    CHAMPA_TO_CHAMPA_ROOMS_EAST         = 6,
    CHAMPA_TO_CHAMPA_SANCTUM            = 7,
    CHAMPA_TO_CHAMPA_CLIFF_CAVES_LOWER  = 8,
    CHAMPA_TO_WORLD_MAP                 = 9,
    CHAMPA_TO_CHAMPA_CLIFF_CAVES_MIDDLE = 10,
    CHAMPA_TO_CHAMPA_CLIFF_CAVES_UPPER  = 11,
};

// SceneIdChampaRooms's entrances.
enum
{
    CHAMPA_ROOMS_FROM_CHAMPA_SOUTHWEST_A     = 1,
    CHAMPA_ROOMS_FROM_CHAMPA_SOUTHWEST_B     = 2,
    CHAMPA_ROOMS_FROM_CHAMPA_NORTH           = 3,
    CHAMPA_ROOMS_FROM_CHAMPA_WEST            = 4,
    CHAMPA_ROOMS_FROM_CHAMPA_NORTHEAST       = 5,
    CHAMPA_ROOMS_FROM_CHAMPA_EAST            = 6,
    CHAMPA_ROOMS_FROM_SOUTHEAST_ANGARA_ISLET = 8,
    CHAMPA_ROOMS_FROM_WEST_INDRA_ISLET       = 9,
};

// SceneIdChampaRooms's exits.
enum
{
    CHAMPA_ROOMS_TO_CHAMPA_SOUTHWEST_A     = 1,
    CHAMPA_ROOMS_TO_CHAMPA_SOUTHWEST_B     = 2,
    CHAMPA_ROOMS_TO_CHAMPA_NORTH           = 3,
    CHAMPA_ROOMS_TO_CHAMPA_WEST            = 4,
    CHAMPA_ROOMS_TO_CHAMPA_NORTHEAST       = 5,
    CHAMPA_ROOMS_TO_CHAMPA_EAST            = 6,
    CHAMPA_ROOMS_TO_SOUTHEAST_ANGARA_ISLET = 8,
    CHAMPA_ROOMS_TO_WEST_INDRA_ISLET       = 9,
};

// SceneIdChampaSanctum's entrances.
enum
{
    CHAMPA_SANCTUM_FROM_CHAMPA = 1,
};

// SceneIdChampaSanctum's exits.
enum
{
    CHAMPA_SANCTUM_TO_CHAMPA = 1,
};

// SceneIdChampaCliffCavesLower's entrances.
enum
{
    CHAMPA_CLIFF_CAVES_LOWER_FROM_CHAMPA                    = 1,
    CHAMPA_CLIFF_CAVES_LOWER_FROM_CHAMPA_CLIFF_CAVES_MIDDLE = 2,
};

// SceneIdChampaCliffCavesLower's exits.
enum
{
    CHAMPA_CLIFF_CAVES_LOWER_TO_CHAMPA                    = 1,
    CHAMPA_CLIFF_CAVES_LOWER_TO_CHAMPA_CLIFF_CAVES_MIDDLE = 2,
};

// SceneIdChampaCliffCavesMiddle's entrances.
enum
{
    CHAMPA_CLIFF_CAVES_MIDDLE_FROM_CHAMPA                   = 7,
    CHAMPA_CLIFF_CAVES_MIDDLE_FROM_CHAMPA_CLIFF_CAVES_LOWER = 12,
    CHAMPA_CLIFF_CAVES_MIDDLE_FROM_CHAMPA_CLIFF_CAVES_UPPER = 13,
};

// SceneIdChampaCliffCavesMiddle's exits.
enum
{
    CHAMPA_CLIFF_CAVES_MIDDLE_TO_CHAMPA                   = 7,
    CHAMPA_CLIFF_CAVES_MIDDLE_TO_CHAMPA_CLIFF_CAVES_LOWER = 12,
    CHAMPA_CLIFF_CAVES_MIDDLE_TO_CHAMPA_CLIFF_CAVES_UPPER = 13,
};

// SceneIdChampaCliffCavesUpper's entrances.
enum
{
    CHAMPA_CLIFF_CAVES_UPPER_FROM_CHAMPA_CLIFF_CAVES_MIDDLE = 14,
    CHAMPA_CLIFF_CAVES_UPPER_FROM_CHAMPA                    = 19,
    CHAMPA_CLIFF_CAVES_UPPER_FROM_CHAMPA_CLIFF_CAVES_FORGE  = 20,
};

// SceneIdChampaCliffCavesUpper's exits.
enum
{
    CHAMPA_CLIFF_CAVES_UPPER_TO_CHAMPA_CLIFF_CAVES_MIDDLE = 14,
    CHAMPA_CLIFF_CAVES_UPPER_TO_CHAMPA                    = 19,
    CHAMPA_CLIFF_CAVES_UPPER_TO_CHAMPA_CLIFF_CAVES_FORGE  = 20,
};

// SceneIdChampaCliffCavesForge's entrances.
enum
{
    CHAMPA_CLIFF_CAVES_FORGE_FROM_CHAMPA_CLIFF_CAVES_UPPER = 21,
};

// SceneIdChampaCliffCavesForge's exits.
enum
{
    CHAMPA_CLIFF_CAVES_FORGE_TO_CHAMPA_CLIFF_CAVES_UPPER = 21,
};

// SceneIdAnkohlRuinsFirstFloor's entrances.
enum
{
    ANKOHL_RUINS_FIRST_FLOOR_FROM_ANKOHL_RUINS_ENTRANCE               = 1,
    ANKOHL_RUINS_FIRST_FLOOR_FROM_ANKOHL_RUINS_SECOND_FLOOR_SOUTHWEST = 7,
    ANKOHL_RUINS_FIRST_FLOOR_FROM_ANKOHL_RUINS_SAND_ROOMS             = 16,
    ANKOHL_RUINS_FIRST_FLOOR_FROM_ANKOHL_RUINS_FIFTH_FLOOR            = 19,
    ANKOHL_RUINS_FIRST_FLOOR_FROM_ANKOHL_RUINS_SECOND_FLOOR_EAST      = 32,
    ANKOHL_RUINS_FIRST_FLOOR_FROM_ANKOHL_RUINS_SECOND_FLOOR_WEST      = 33,
};

// SceneIdAnkohlRuinsFirstFloor's exits.
enum
{
    ANKOHL_RUINS_FIRST_FLOOR_TO_ANKOHL_RUINS_ENTRANCE               = 1,
    ANKOHL_RUINS_FIRST_FLOOR_TO_ANKOHL_RUINS_SECOND_FLOOR_SOUTHWEST = 7,
    ANKOHL_RUINS_FIRST_FLOOR_TO_ANKOHL_RUINS_SAND_ROOMS             = 16,
    ANKOHL_RUINS_FIRST_FLOOR_TO_ANKOHL_RUINS_FIFTH_FLOOR            = 19,
    ANKOHL_RUINS_FIRST_FLOOR_TO_ANKOHL_RUINS_SECOND_FLOOR_EAST      = 32,
    ANKOHL_RUINS_FIRST_FLOOR_TO_ANKOHL_RUINS_SECOND_FLOOR_WEST      = 33,
};

// SceneIdAnkohlRuinsSecondFloor's entrances.
enum
{
    ANKOHL_RUINS_SECOND_FLOOR_FROM_ANKOHL_RUINS_FIRST_FLOOR_SOUTHWEST = 1,
    ANKOHL_RUINS_SECOND_FLOOR_FROM_ANKOHL_RUINS_FIRST_FLOOR_WEST      = 2,
    ANKOHL_RUINS_SECOND_FLOOR_FROM_ANKOHL_RUINS_FIRST_FLOOR_EAST      = 3,
    ANKOHL_RUINS_SECOND_FLOOR_FROM_ANKOHL_RUINS_SAND_ROOMS            = 4,
    ANKOHL_RUINS_SECOND_FLOOR_FROM_ANKOHL_RUINS_THIRD_FLOOR_EAST      = 6,
    ANKOHL_RUINS_SECOND_FLOOR_FROM_ANKOHL_RUINS_THIRD_FLOOR_SOUTHWEST = 7,
    ANKOHL_RUINS_SECOND_FLOOR_FROM_ANKOHL_RUINS_THIRD_FLOOR_WEST      = 10,
    ANKOHL_RUINS_SECOND_FLOOR_FROM_ANKOHL_RUINS_FOURTH_FLOOR_WEST     = 18,
    ANKOHL_RUINS_SECOND_FLOOR_FROM_ANKOHL_RUINS_FOURTH_FLOOR_EAST     = 19,
};

// SceneIdAnkohlRuinsSecondFloor's exits.
enum
{
    ANKOHL_RUINS_SECOND_FLOOR_TO_ANKOHL_RUINS_FIRST_FLOOR_SOUTHWEST = 1,
    ANKOHL_RUINS_SECOND_FLOOR_TO_ANKOHL_RUINS_FIRST_FLOOR_WEST      = 2,
    ANKOHL_RUINS_SECOND_FLOOR_TO_ANKOHL_RUINS_FIRST_FLOOR_EAST      = 3,
    ANKOHL_RUINS_SECOND_FLOOR_TO_ANKOHL_RUINS_SAND_ROOMS            = 4,
    ANKOHL_RUINS_SECOND_FLOOR_TO_ANKOHL_RUINS_THIRD_FLOOR_EAST      = 6,
    ANKOHL_RUINS_SECOND_FLOOR_TO_ANKOHL_RUINS_THIRD_FLOOR_SOUTHWEST = 7,
    ANKOHL_RUINS_SECOND_FLOOR_TO_ANKOHL_RUINS_THIRD_FLOOR_WEST      = 10,
    ANKOHL_RUINS_SECOND_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_WEST     = 18,
    ANKOHL_RUINS_SECOND_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_EAST     = 19,
};

// SceneIdAnkohlRuinsThirdFloor's entrances.
enum
{
    ANKOHL_RUINS_THIRD_FLOOR_FROM_ANKOHL_RUINS_FOURTH_FLOOR_NORTH     = 1,
    ANKOHL_RUINS_THIRD_FLOOR_FROM_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH     = 2,
    ANKOHL_RUINS_THIRD_FLOOR_FROM_ANKOHL_RUINS_SECOND_FLOOR_WEST      = 3,
    ANKOHL_RUINS_THIRD_FLOOR_FROM_ANKOHL_RUINS_SECOND_FLOOR_SOUTHWEST = 4,
    ANKOHL_RUINS_THIRD_FLOOR_FROM_ANKOHL_RUINS_SAND_ROOMS             = 7,
    ANKOHL_RUINS_THIRD_FLOOR_FROM_ANKOHL_RUINS_SECOND_FLOOR_EAST      = 9,
    ANKOHL_RUINS_THIRD_FLOOR_FROM_ANKOHL_RUINS_FOURTH_FLOOR_WEST      = 11,
    ANKOHL_RUINS_THIRD_FLOOR_FROM_ANKOHL_RUINS_FOURTH_FLOOR_EAST      = 12,
};

// SceneIdAnkohlRuinsThirdFloor's exits.
enum
{
    ANKOHL_RUINS_THIRD_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_NORTH     = 1,
    ANKOHL_RUINS_THIRD_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH     = 2,
    ANKOHL_RUINS_THIRD_FLOOR_TO_ANKOHL_RUINS_SECOND_FLOOR_WEST      = 3,
    ANKOHL_RUINS_THIRD_FLOOR_TO_ANKOHL_RUINS_SECOND_FLOOR_SOUTHWEST = 4,
    ANKOHL_RUINS_THIRD_FLOOR_TO_ANKOHL_RUINS_SAND_ROOMS             = 7,
    ANKOHL_RUINS_THIRD_FLOOR_TO_ANKOHL_RUINS_SECOND_FLOOR_EAST      = 9,
    ANKOHL_RUINS_THIRD_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_WEST      = 11,
    ANKOHL_RUINS_THIRD_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_EAST      = 12,
};

// SceneIdAnkohlRuinsFourthFloor's entrances.
enum
{
    ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_THIRD_FLOOR_NORTH     = 1,
    ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_FIFTH_FLOOR_NORTH_A   = 2,
    ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_FIFTH_FLOOR_NORTH_B   = 4,
    ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_THIRD_FLOOR_WEST      = 5,
    ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_THIRD_FLOOR_EAST      = 6,
    ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_SAND_ROOMS_NORTH      = 7,
    ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_THIRD_FLOOR_SOUTH     = 9,
    ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_SECOND_FLOOR_EAST     = 10,
    ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_SAND_ROOMS_SOUTH      = 12,
    ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_SECOND_FLOOR_WEST     = 13,
    ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_A   = 15,
    ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_B   = 16,
    ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_FIFTH_FLOOR_SOUTHWEST = 17,
    ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_C   = 20,
};

// SceneIdAnkohlRuinsFourthFloor's exits.
enum
{
    ANKOHL_RUINS_FOURTH_FLOOR_TO_ANKOHL_RUINS_THIRD_FLOOR_NORTH   = 1,
    ANKOHL_RUINS_FOURTH_FLOOR_TO_ANKOHL_RUINS_FIFTH_FLOOR_NORTH_A = 2,
    ANKOHL_RUINS_FOURTH_FLOOR_TO_ANKOHL_RUINS_FIFTH_FLOOR_NORTH_B = 4,
    ANKOHL_RUINS_FOURTH_FLOOR_TO_ANKOHL_RUINS_THIRD_FLOOR_WEST    = 5,
    ANKOHL_RUINS_FOURTH_FLOOR_TO_ANKOHL_RUINS_THIRD_FLOOR_EAST    = 6,
    ANKOHL_RUINS_FOURTH_FLOOR_TO_ANKOHL_RUINS_SAND_ROOMS_NORTH    = 7,
    ANKOHL_RUINS_FOURTH_FLOOR_TO_ANKOHL_RUINS_THIRD_FLOOR_SOUTH   = 9,
    ANKOHL_RUINS_FOURTH_FLOOR_TO_ANKOHL_RUINS_SECOND_FLOOR_EAST   = 10,
    ANKOHL_RUINS_FOURTH_FLOOR_TO_ANKOHL_RUINS_SAND_ROOMS_SOUTH    = 12,
    ANKOHL_RUINS_FOURTH_FLOOR_TO_ANKOHL_RUINS_SECOND_FLOOR_WEST   = 13,
    ANKOHL_RUINS_FOURTH_FLOOR_TO_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_A = 15,
    ANKOHL_RUINS_FOURTH_FLOOR_TO_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_B = 16,
    ANKOHL_RUINS_FOURTH_FLOOR_TO_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_C = 20,
};

// SceneIdAnkohlRuinsFifthFloor's entrances.
enum
{
    ANKOHL_RUINS_FIFTH_FLOOR_FROM_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_B = 3,
    ANKOHL_RUINS_FIFTH_FLOOR_FROM_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_A = 4,
    ANKOHL_RUINS_FIFTH_FLOOR_FROM_ANKOHL_RUINS_FOURTH_FLOOR_NORTH_B = 7,
    ANKOHL_RUINS_FIFTH_FLOOR_FROM_ANKOHL_RUINS_FOURTH_FLOOR_NORTH_A = 8,
    ANKOHL_RUINS_FIFTH_FLOOR_FROM_ANKOHL_RUINS_SAND_ROOMS           = 9,
    ANKOHL_RUINS_FIFTH_FLOOR_FROM_ANKOHL_RUINS_LEFT_PRONG           = 12,
    ANKOHL_RUINS_FIFTH_FLOOR_FROM_ANKOHL_RUINS_FIRST_FLOOR          = 26,
};

// SceneIdAnkohlRuinsFifthFloor's exits.
enum
{
    ANKOHL_RUINS_FIFTH_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_B   = 3,
    ANKOHL_RUINS_FIFTH_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_A   = 4,
    ANKOHL_RUINS_FIFTH_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_NORTH_B   = 7,
    ANKOHL_RUINS_FIFTH_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_NORTH_A   = 8,
    ANKOHL_RUINS_FIFTH_FLOOR_TO_ANKOHL_RUINS_SAND_ROOMS             = 9,
    ANKOHL_RUINS_FIFTH_FLOOR_TO_ANKOHL_RUINS_LEFT_PRONG             = 12,
    ANKOHL_RUINS_FIFTH_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_SOUTHWEST = 13,
    ANKOHL_RUINS_FIFTH_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_C   = 20,
    ANKOHL_RUINS_FIFTH_FLOOR_TO_ANKOHL_RUINS_FIRST_FLOOR            = 26,
};

// SceneIdAnkohlRuinsSandRooms's entrances.
enum
{
    ANKOHL_RUINS_SAND_ROOMS_FROM_ANKOHL_RUINS_THIRD_FLOOR        = 1,
    ANKOHL_RUINS_SAND_ROOMS_FROM_ANKOHL_RUINS_FIFTH_FLOOR        = 2,
    ANKOHL_RUINS_SAND_ROOMS_FROM_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH = 3,
    ANKOHL_RUINS_SAND_ROOMS_FROM_ANKOHL_RUINS_FOURTH_FLOOR_NORTH = 4,
    ANKOHL_RUINS_SAND_ROOMS_FROM_ANKOHL_RUINS_FIRST_FLOOR        = 23,
    ANKOHL_RUINS_SAND_ROOMS_FROM_ANKOHL_RUINS_SECOND_FLOOR       = 28,
};

// SceneIdAnkohlRuinsSandRooms's exits.
enum
{
    ANKOHL_RUINS_SAND_ROOMS_TO_ANKOHL_RUINS_THIRD_FLOOR        = 1,
    ANKOHL_RUINS_SAND_ROOMS_TO_ANKOHL_RUINS_FIFTH_FLOOR        = 2,
    ANKOHL_RUINS_SAND_ROOMS_TO_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH = 3,
    ANKOHL_RUINS_SAND_ROOMS_TO_ANKOHL_RUINS_FOURTH_FLOOR_NORTH = 4,
    ANKOHL_RUINS_SAND_ROOMS_TO_ANKOHL_RUINS_FIRST_FLOOR        = 23,
    ANKOHL_RUINS_SAND_ROOMS_TO_ANKOHL_RUINS_SECOND_FLOOR       = 28,
};

// SceneIdAnkohlRuinsEntrance's entrances.
enum
{
    ANKOHL_RUINS_ENTRANCE_FROM_WORLD_MAP                = 1,
    ANKOHL_RUINS_ENTRANCE_FROM_ANKOHL_RUINS_FIRST_FLOOR = 2,
};

// SceneIdAnkohlRuinsEntrance's exits.
enum
{
    ANKOHL_RUINS_ENTRANCE_TO_WORLD_MAP                = 1,
    ANKOHL_RUINS_ENTRANCE_TO_ANKOHL_RUINS_FIRST_FLOOR = 2,
};

// SceneIdAnkohlRuinsLeftProng's entrances.
enum
{
    ANKOHL_RUINS_LEFT_PRONG_FROM_ANKOHL_RUINS_FIFTH_FLOOR = 1,
};

// SceneIdAnkohlRuinsLeftProng's exits.
enum
{
    ANKOHL_RUINS_LEFT_PRONG_TO_ANKOHL_RUINS_FIFTH_FLOOR = 1,
};

// SceneIdSeaOfTimeSwirls's entrances.
enum
{
    SEA_OF_TIME_SWIRLS_FROM_WORLD_MAP            = 1,
    SEA_OF_TIME_SWIRLS_FROM_SEA_OF_TIME_POSEIDON = 2,
};

// SceneIdSeaOfTimeSwirls's exits.
enum
{
    SEA_OF_TIME_SWIRLS_TO_WORLD_MAP            = 1,
    SEA_OF_TIME_SWIRLS_TO_SEA_OF_TIME_POSEIDON = 2,
    SEA_OF_TIME_SWIRLS_TO_SEA_OF_TIME_SWIRLS   = 3, // Unused: no cue or script
                                                    // of the great sea requests
                                                    // it. Back to the sea's own
                                                    // start, where the ship
                                                    // sails in from the world
                                                    // map.
    SEA_OF_TIME_SWIRLS_TO_LEMURIAN_SHIP_TILLER = 4,
};

// SceneIdSeaOfTimePoseidon's entrances.
enum
{
    SEA_OF_TIME_POSEIDON_FROM_SEA_OF_TIME_SWIRLS = 1,
    SEA_OF_TIME_POSEIDON_FROM_WORLD_MAP_NORTH    = 3,
    SEA_OF_TIME_POSEIDON_FROM_WORLD_MAP_SOUTH    = 5,
};

// SceneIdSeaOfTimePoseidon's exits.
enum
{
    SEA_OF_TIME_POSEIDON_TO_SEA_OF_TIME_SWIRLS  = 1,
    SEA_OF_TIME_POSEIDON_TO_WORLD_MAP_NORTH     = 3,
    SEA_OF_TIME_POSEIDON_TO_WORLD_MAP_NORTHEAST = 4,
};

// SceneIdLemuriaEntrance's entrances.
enum
{
    LEMURIA_ENTRANCE_FROM_WORLD_MAP          = 1,
    LEMURIA_ENTRANCE_FROM_LEMURIA_DOCK_NORTH = 3,
    LEMURIA_ENTRANCE_FROM_LEMURIA_DOCK_SOUTH = 5,
};

// SceneIdLemuriaEntrance's exits.
enum
{
    LEMURIA_ENTRANCE_TO_WORLD_MAP          = 1,
    LEMURIA_ENTRANCE_TO_LEMURIA_DOCK_NORTH = 3,
    LEMURIA_ENTRANCE_TO_LEMURIA_DOCK_SOUTH = 5,
};

// SceneIdLemuriaDock's entrances.
enum
{
    LEMURIA_DOCK_FROM_LEMURIA_ENTRANCE       = 1,
    LEMURIA_DOCK_FROM_ANCIENT_LEMURIA_EAST_A = 2,
    LEMURIA_DOCK_FROM_LEMURIAN_SHIP_CABINS   = 3,
};

// SceneIdLemuriaDock's exits.
enum
{
    LEMURIA_DOCK_TO_LEMURIA_ENTRANCE_NORTH = 1,
    LEMURIA_DOCK_TO_ANCIENT_LEMURIA_EAST_A = 2,
    LEMURIA_DOCK_TO_LEMURIAN_SHIP_CABINS   = 3,
};

// SceneIdAncientLemuria's entrances.
enum
{
    ANCIENT_LEMURIA_FROM_LEMURIA_DOCK_EAST_A = 2,
    ANCIENT_LEMURIA_FROM_LEMURIA             = 3,
    ANCIENT_LEMURIA_FROM_LEMURIA_DOCK_EAST_B = 5,
};

// SceneIdAncientLemuria's exits.
enum
{
    ANCIENT_LEMURIA_TO_LEMURIA_DOCK_EAST_A = 2,
    ANCIENT_LEMURIA_TO_LEMURIA             = 3,
};

// SceneIdLemuria's entrances.
enum
{
    LEMURIA_FROM_LEMURIA_ROOMS_WEST_A     = 1,
    LEMURIA_FROM_LEMURIA_ROOMS_WEST_B     = 2,
    LEMURIA_FROM_LEMURIA_ROOMS_WEST_C     = 3,
    LEMURIA_FROM_ANCIENT_LEMURIA          = 4,
    LEMURIA_FROM_LEMURIA_SPRING           = 5,
    LEMURIA_FROM_LEMURIA_PALACE_NORTHEAST = 10,
    LEMURIA_FROM_LEMURIA_PALACE_SOUTH     = 11,
    LEMURIA_FROM_LEMURIA_ROOMS_EAST_A     = 12,
    LEMURIA_FROM_LEMURIA_ROOMS_EAST_B     = 15,
    LEMURIA_FROM_LEMURIA_ROOMS_EAST_C     = 16,
    LEMURIA_FROM_LEMURIA_PALACE_NORTH     = 17,
};

// SceneIdLemuria's exits.
enum
{
    LEMURIA_TO_LEMURIA_ROOMS_WEST_A     = 1,
    LEMURIA_TO_LEMURIA_ROOMS_WEST_B     = 2,
    LEMURIA_TO_LEMURIA_ROOMS_WEST_C     = 3,
    LEMURIA_TO_ANCIENT_LEMURIA          = 4,
    LEMURIA_TO_LEMURIA_SPRING           = 5,
    LEMURIA_TO_LEMURIA_PALACE_NORTHEAST = 10,
    LEMURIA_TO_LEMURIA_PALACE_SOUTH     = 11,
    LEMURIA_TO_LEMURIA_ROOMS_EAST_A     = 12,
    LEMURIA_TO_LEMURIA_ROOMS_EAST_B     = 15,
    LEMURIA_TO_LEMURIA_ROOMS_EAST_C     = 16,
    LEMURIA_TO_LEMURIA_PALACE_NORTH     = 17,
};

// SceneIdLemuriaRooms's entrances.
enum
{
    LEMURIA_ROOMS_FROM_LEMURIA_WEST_A = 1,
    LEMURIA_ROOMS_FROM_LEMURIA_WEST_B = 2,
    LEMURIA_ROOMS_FROM_LEMURIA_WEST_C = 3,
    LEMURIA_ROOMS_FROM_LEMURIA_EAST_A = 12,
    LEMURIA_ROOMS_FROM_LEMURIA_EAST_B = 15,
    LEMURIA_ROOMS_FROM_LEMURIA_EAST_C = 16,
};

// SceneIdLemuriaRooms's exits.
enum
{
    LEMURIA_ROOMS_TO_LEMURIA_WEST_A = 1,
    LEMURIA_ROOMS_TO_LEMURIA_WEST_B = 2,
    LEMURIA_ROOMS_TO_LEMURIA_WEST_C = 3,
    LEMURIA_ROOMS_TO_LEMURIA_EAST_A = 12,
    LEMURIA_ROOMS_TO_LEMURIA_EAST_B = 15,
    LEMURIA_ROOMS_TO_LEMURIA_EAST_C = 16,
};

// SceneIdLemuriaPalace's entrances.
enum
{
    LEMURIA_PALACE_FROM_LEMURIA_SOUTH     = 1,
    LEMURIA_PALACE_FROM_LEMURIA_NORTHEAST = 10,
    LEMURIA_PALACE_FROM_LEMURIA_NORTH     = 17,
};

// SceneIdLemuriaPalace's exits.
enum
{
    LEMURIA_PALACE_TO_LEMURIA_SOUTH     = 1,
    LEMURIA_PALACE_TO_LEMURIA_NORTHEAST = 10,
    LEMURIA_PALACE_TO_LEMURIA_NORTH     = 17,
};

// SceneIdLemuriaSpring's entrances.
enum
{
    LEMURIA_SPRING_FROM_LEMURIA = 1,
};

// SceneIdLemuriaSpring's exits.
enum
{
    LEMURIA_SPRING_TO_LEMURIA = 1,
};

// SceneIdTundariaTowerEntrance's entrances.
enum
{
    TUNDARIA_TOWER_ENTRANCE_FROM_WORLD_MAP                   = 1,
    TUNDARIA_TOWER_ENTRANCE_FROM_TUNDARIA_TOWER_CENTER_PRONG = 2,
};

// SceneIdTundariaTowerEntrance's exits.
enum
{
    TUNDARIA_TOWER_ENTRANCE_TO_WORLD_MAP                   = 1,
    TUNDARIA_TOWER_ENTRANCE_TO_TUNDARIA_TOWER_CENTER_PRONG = 2,
};

// SceneIdTundariaTowerCenterProng's entrances.
enum
{
    TUNDARIA_TOWER_CENTER_PRONG_FROM_TUNDARIA_TOWER_ENTRANCE      = 1,
    TUNDARIA_TOWER_CENTER_PRONG_FROM_TUNDARIA_TOWER_PILLARS_SOUTH = 5,
    TUNDARIA_TOWER_CENTER_PRONG_FROM_TUNDARIA_TOWER_BLACK_ICE     = 10,
    TUNDARIA_TOWER_CENTER_PRONG_FROM_TUNDARIA_TOWER_PILLARS_NORTH = 12,
};

// SceneIdTundariaTowerCenterProng's exits.
enum
{
    TUNDARIA_TOWER_CENTER_PRONG_TO_TUNDARIA_TOWER_ENTRANCE      = 1,
    TUNDARIA_TOWER_CENTER_PRONG_TO_TUNDARIA_TOWER_PILLARS_SOUTH = 5,
    TUNDARIA_TOWER_CENTER_PRONG_TO_TUNDARIA_TOWER_BLACK_ICE     = 10,
    TUNDARIA_TOWER_CENTER_PRONG_TO_TUNDARIA_TOWER_PILLARS_NORTH = 12,
};

// SceneIdTundariaTowerBlackIce's entrances.
enum
{
    TUNDARIA_TOWER_BLACK_ICE_FROM_TUNDARIA_TOWER_REFLUX       = 5,
    TUNDARIA_TOWER_BLACK_ICE_FROM_TUNDARIA_TOWER_CENTER_PRONG = 9,
};

// SceneIdTundariaTowerBlackIce's exits.
enum
{
    TUNDARIA_TOWER_BLACK_ICE_TO_TUNDARIA_TOWER_REFLUX       = 5,
    TUNDARIA_TOWER_BLACK_ICE_TO_TUNDARIA_TOWER_CENTER_PRONG = 9,
};

// SceneIdTundariaTowerReflux's entrances.
enum
{
    TUNDARIA_TOWER_REFLUX_FROM_TUNDARIA_TOWER_ICE_COLUMNS_NORTHWEST = 1,
    TUNDARIA_TOWER_REFLUX_FROM_TUNDARIA_TOWER_BLACK_ICE             = 2,
    TUNDARIA_TOWER_REFLUX_FROM_TUNDARIA_TOWER_ICE_COLUMNS_NORTHEAST = 3,
    TUNDARIA_TOWER_REFLUX_FROM_TUNDARIA_TOWER_ICE_COLUMNS_NORTH     = 4,
    TUNDARIA_TOWER_REFLUX_FROM_TUNDARIA_TOWER_ICE_COLUMNS_SOUTH     = 7,
};

// SceneIdTundariaTowerReflux's exits.
enum
{
    TUNDARIA_TOWER_REFLUX_TO_TUNDARIA_TOWER_ICE_COLUMNS_NORTHWEST = 1,
    TUNDARIA_TOWER_REFLUX_TO_TUNDARIA_TOWER_BLACK_ICE             = 2,
    TUNDARIA_TOWER_REFLUX_TO_TUNDARIA_TOWER_ICE_COLUMNS_NORTHEAST = 3,
    TUNDARIA_TOWER_REFLUX_TO_TUNDARIA_TOWER_ICE_COLUMNS_NORTH     = 4,
};

// SceneIdTundariaTowerIceColumns's entrances.
enum
{
    TUNDARIA_TOWER_ICE_COLUMNS_FROM_TUNDARIA_TOWER_REFLUX_NORTHWEST  = 2,
    TUNDARIA_TOWER_ICE_COLUMNS_FROM_TUNDARIA_TOWER_REFLUX_NORTH      = 5,
    TUNDARIA_TOWER_ICE_COLUMNS_FROM_TUNDARIA_TOWER_REFLUX_NORTHEAST  = 6,
    TUNDARIA_TOWER_ICE_COLUMNS_FROM_TUNDARIA_TOWER_PILLARS_NORTH     = 7,
    TUNDARIA_TOWER_ICE_COLUMNS_FROM_TUNDARIA_TOWER_PILLARS_SOUTHWEST = 9,
    TUNDARIA_TOWER_ICE_COLUMNS_FROM_TUNDARIA_TOWER_PILLARS_SOUTH     = 10,
};

// SceneIdTundariaTowerIceColumns's exits.
enum
{
    TUNDARIA_TOWER_ICE_COLUMNS_TO_TUNDARIA_TOWER_REFLUX_NORTHWEST  = 2,
    TUNDARIA_TOWER_ICE_COLUMNS_TO_TUNDARIA_TOWER_REFLUX_NORTH      = 5,
    TUNDARIA_TOWER_ICE_COLUMNS_TO_TUNDARIA_TOWER_REFLUX_NORTHEAST  = 6,
    TUNDARIA_TOWER_ICE_COLUMNS_TO_TUNDARIA_TOWER_PILLARS_NORTH     = 7,
    TUNDARIA_TOWER_ICE_COLUMNS_TO_TUNDARIA_TOWER_PILLARS_SOUTHWEST = 9,
    TUNDARIA_TOWER_ICE_COLUMNS_TO_TUNDARIA_TOWER_PILLARS_SOUTH     = 10,
    TUNDARIA_TOWER_ICE_COLUMNS_TO_TUNDARIA_TOWER_REFLUX_SOUTH      = 11,
};

// SceneIdTundariaTowerPillars's entrances.
enum
{
    TUNDARIA_TOWER_PILLARS_FROM_TUNDARIA_TOWER_ICE_COLUMNS_NORTH     = 1,
    TUNDARIA_TOWER_PILLARS_FROM_TUNDARIA_TOWER_ICE_COLUMNS_SOUTHWEST = 2,
    TUNDARIA_TOWER_PILLARS_FROM_TUNDARIA_TOWER_BURST_BROOCH_SOUTH    = 3,
    TUNDARIA_TOWER_PILLARS_FROM_TUNDARIA_TOWER_CENTER_PRONG_NORTH    = 4,
    TUNDARIA_TOWER_PILLARS_FROM_TUNDARIA_TOWER_CENTER_PRONG_SOUTH    = 5,
    TUNDARIA_TOWER_PILLARS_FROM_TUNDARIA_TOWER_BURST_BROOCH_NORTH    = 6,
    TUNDARIA_TOWER_PILLARS_FROM_TUNDARIA_TOWER_ICE_COLUMNS_SOUTH     = 9,
};

// SceneIdTundariaTowerPillars's exits.
enum
{
    TUNDARIA_TOWER_PILLARS_TO_TUNDARIA_TOWER_ICE_COLUMNS_NORTH     = 1,
    TUNDARIA_TOWER_PILLARS_TO_TUNDARIA_TOWER_ICE_COLUMNS_SOUTHWEST = 2,
    TUNDARIA_TOWER_PILLARS_TO_TUNDARIA_TOWER_BURST_BROOCH_SOUTH    = 3,
    TUNDARIA_TOWER_PILLARS_TO_TUNDARIA_TOWER_CENTER_PRONG_NORTH    = 4,
    TUNDARIA_TOWER_PILLARS_TO_TUNDARIA_TOWER_CENTER_PRONG_SOUTH    = 5,
    TUNDARIA_TOWER_PILLARS_TO_TUNDARIA_TOWER_BURST_BROOCH_NORTH    = 6,
    TUNDARIA_TOWER_PILLARS_TO_TUNDARIA_TOWER_ICE_COLUMNS_SOUTH     = 9,
};

// SceneIdTundariaTowerBurstBrooch's entrances.
enum
{
    TUNDARIA_TOWER_BURST_BROOCH_FROM_TUNDARIA_TOWER_PILLARS_NORTH = 1,
    TUNDARIA_TOWER_BURST_BROOCH_FROM_TUNDARIA_TOWER_PILLARS_SOUTH = 2,
};

// SceneIdTundariaTowerBurstBrooch's exits.
enum
{
    TUNDARIA_TOWER_BURST_BROOCH_TO_TUNDARIA_TOWER_PILLARS_NORTH = 1,
    TUNDARIA_TOWER_BURST_BROOCH_TO_TUNDARIA_TOWER_PILLARS_SOUTH = 2,
};

// SceneIdGondowanSettlement's entrances.
enum
{
    GONDOWAN_SETTLEMENT_FROM_WORLD_MAP                        = 1,
    GONDOWAN_SETTLEMENT_FROM_GONDOWAN_SETTLEMENT_HOUSES_NORTH = 2,
    GONDOWAN_SETTLEMENT_FROM_GONDOWAN_SETTLEMENT_CAVE_A       = 3,
};

// SceneIdGondowanSettlement's exits.
enum
{
    GONDOWAN_SETTLEMENT_TO_WORLD_MAP                        = 1,
    GONDOWAN_SETTLEMENT_TO_GONDOWAN_SETTLEMENT_HOUSES_NORTH = 2,
    GONDOWAN_SETTLEMENT_TO_GONDOWAN_SETTLEMENT_CAVE_A       = 3,
    GONDOWAN_SETTLEMENT_TO_GONDOWAN_SETTLEMENT_CAVE_B       = 4,
};

// SceneIdGondowanSettlementHouses's entrances.
enum
{
    GONDOWAN_SETTLEMENT_HOUSES_FROM_GONDOWAN_SETTLEMENT_SOUTH = 11,
};

// SceneIdGondowanSettlementHouses's exits.
enum
{
    GONDOWAN_SETTLEMENT_HOUSES_TO_GONDOWAN_SETTLEMENT_NORTH = 1,
};

// SceneIdGondowanSettlementCave's entrances.
enum
{
    GONDOWAN_SETTLEMENT_CAVE_FROM_GONDOWAN_SETTLEMENT = 1,
};

// SceneIdGondowanSettlementCave's exits.
enum
{
    GONDOWAN_SETTLEMENT_CAVE_TO_GONDOWAN_SETTLEMENT = 1,
    GONDOWAN_SETTLEMENT_CAVE_TO_HESPERIA_SETTLEMENT = 2,
};

// SceneIdHesperiaSettlement's entrances.
enum
{
    HESPERIA_SETTLEMENT_FROM_WORLD_MAP                          = 1,
    HESPERIA_SETTLEMENT_FROM_HESPERIA_SETTLEMENT_HOUSES_NORTH   = 2,
    HESPERIA_SETTLEMENT_FROM_HESPERIA_SETTLEMENT_HOUSES_SOUTH_A = 3,
    HESPERIA_SETTLEMENT_FROM_CAVES                              = 4,
};

// SceneIdHesperiaSettlement's exits.
enum
{
    HESPERIA_SETTLEMENT_TO_WORLD_MAP                          = 1,
    HESPERIA_SETTLEMENT_TO_HESPERIA_SETTLEMENT_HOUSES_NORTH   = 2,
    HESPERIA_SETTLEMENT_TO_HESPERIA_SETTLEMENT_HOUSES_SOUTH_A = 3,
    HESPERIA_SETTLEMENT_TO_HESPERIA_SETTLEMENT_HOUSES_SOUTH_B = 4,
    HESPERIA_SETTLEMENT_TO_HESPERIA_SETTLEMENT_HOUSES_SOUTH_C = 5,
    HESPERIA_SETTLEMENT_TO_HESPERIA_SETTLEMENT_CAVE           = 6,
};

// SceneIdHesperiaSettlementHouses's entrances.
enum
{
    HESPERIA_SETTLEMENT_HOUSES_FROM_HESPERIA_SETTLEMENT_NORTH = 11,
    HESPERIA_SETTLEMENT_HOUSES_FROM_HESPERIA_SETTLEMENT_SOUTH = 14,
};

// SceneIdHesperiaSettlementHouses's exits.
enum
{
    HESPERIA_SETTLEMENT_HOUSES_TO_HESPERIA_SETTLEMENT_NORTH = 11,
    HESPERIA_SETTLEMENT_HOUSES_TO_HESPERIA_SETTLEMENT_SOUTH = 14,
};

// SceneIdHesperiaSettlementCave's entrances.
enum
{
    HESPERIA_SETTLEMENT_CAVE_FROM_HESPERIA_SETTLEMENT = 2,
};

// SceneIdHesperiaSettlementCave's exits.
enum
{
    HESPERIA_SETTLEMENT_CAVE_TO_HESPERIA_SETTLEMENT = 2,
};

// SceneIdKaltIsland's entrances.
enum
{
    KALT_ISLAND_FROM_WORLD_MAP          = 1,
    KALT_ISLAND_FROM_KALT_ISLAND_HOUSES = 2,
};

// SceneIdKaltIsland's exits.
enum
{
    KALT_ISLAND_TO_WORLD_MAP          = 1,
    KALT_ISLAND_TO_KALT_ISLAND_HOUSES = 2,
};

// SceneIdKaltIslandHouses's entrances.
enum
{
    KALT_ISLAND_HOUSES_FROM_KALT_ISLAND = 1,
};

// SceneIdKaltIslandHouses's exits.
enum
{
    KALT_ISLAND_HOUSES_TO_KALT_ISLAND = 1,
};

// SceneIdSouthwestAttekaIslet's entrances.
enum
{
    SOUTHWEST_ATTEKA_ISLET_FROM_WORLD_MAP                           = 1,
    SOUTHWEST_ATTEKA_ISLET_FROM_SOUTHWEST_ATTEKA_ISLET_HOUSES_NORTH = 2,
};

// SceneIdSouthwestAttekaIslet's exits.
enum
{
    SOUTHWEST_ATTEKA_ISLET_TO_WORLD_MAP                           = 1,
    SOUTHWEST_ATTEKA_ISLET_TO_SOUTHWEST_ATTEKA_ISLET_HOUSES_NORTH = 2,
};

// SceneIdSouthwestAttekaIsletHouses's entrances.
enum
{
    SOUTHWEST_ATTEKA_ISLET_HOUSES_FROM_SOUTHWEST_ATTEKA_ISLET_SOUTH = 11,
};

// SceneIdSouthwestAttekaIsletHouses's exits.
enum
{
    SOUTHWEST_ATTEKA_ISLET_HOUSES_TO_SOUTHWEST_ATTEKA_ISLET_NORTH = 1,
};

// SceneIdMagmaRockEntrance's entrances.
enum
{
    MAGMA_ROCK_ENTRANCE_FROM_WORLD_MAP                     = 1,
    MAGMA_ROCK_ENTRANCE_FROM_MAGMA_ROCK_INSIDE_EMBER_STONE = 2,
    MAGMA_ROCK_ENTRANCE_FROM_MAGMA_ROCK_CLIFF_WEST         = 3,
    MAGMA_ROCK_ENTRANCE_FROM_MAGMA_ROCK_CLIFF_EAST         = 4,
};

// SceneIdMagmaRockEntrance's exits.
enum
{
    MAGMA_ROCK_ENTRANCE_TO_WORLD_MAP                     = 1,
    MAGMA_ROCK_ENTRANCE_TO_MAGMA_ROCK_INSIDE_EMBER_STONE = 2,
    MAGMA_ROCK_ENTRANCE_TO_MAGMA_ROCK_CLIFF_WEST         = 3,
    MAGMA_ROCK_ENTRANCE_TO_MAGMA_ROCK_CLIFF_EAST         = 4,
};

// SceneIdMagmaRockCliff's entrances.
enum
{
    MAGMA_ROCK_CLIFF_FROM_MAGMA_ROCK_SUMMIT_WEST   = 5,
    MAGMA_ROCK_CLIFF_FROM_MAGMA_ROCK_SUMMIT_EAST_A = 6,
    MAGMA_ROCK_CLIFF_FROM_MAGMA_ROCK_SUMMIT_EAST_B = 8,
    MAGMA_ROCK_CLIFF_FROM_MAGMA_ROCK_ENTRANCE_WEST = 16,
    MAGMA_ROCK_CLIFF_FROM_MAGMA_ROCK_ENTRANCE_EAST = 17,
};

// SceneIdMagmaRockCliff's exits.
enum
{
    MAGMA_ROCK_CLIFF_TO_MAGMA_ROCK_SUMMIT_WEST   = 5,
    MAGMA_ROCK_CLIFF_TO_MAGMA_ROCK_SUMMIT_EAST_A = 6,
    MAGMA_ROCK_CLIFF_TO_MAGMA_ROCK_SUMMIT_EAST_B = 8,
    MAGMA_ROCK_CLIFF_TO_MAGMA_ROCK_ENTRANCE_WEST = 16,
    MAGMA_ROCK_CLIFF_TO_MAGMA_ROCK_ENTRANCE_EAST = 17,
};

// SceneIdMagmaRockSummit's entrances.
enum
{
    MAGMA_ROCK_SUMMIT_FROM_MAGMA_ROCK_CLIFF_WEST      = 1,
    MAGMA_ROCK_SUMMIT_FROM_MAGMA_ROCK_CLIFF_EAST_B    = 2,
    MAGMA_ROCK_SUMMIT_FROM_MAGMA_ROCK_INSIDE_ENTRANCE = 3,
};

// SceneIdMagmaRockSummit's exits.
enum
{
    MAGMA_ROCK_SUMMIT_TO_MAGMA_ROCK_CLIFF_WEST      = 1,
    MAGMA_ROCK_SUMMIT_TO_MAGMA_ROCK_CLIFF_EAST_B    = 2,
    MAGMA_ROCK_SUMMIT_TO_MAGMA_ROCK_INSIDE_ENTRANCE = 3,
    MAGMA_ROCK_SUMMIT_TO_MAGMA_ROCK_CLIFF_EAST_A    = 4,
};

// SceneIdMagmaRockInsideUpperPassages's entrances.
enum
{
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_FROM_MAGMA_ROCK_INSIDE_ENTRANCE_WEST_A = 2,
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_FROM_MAGMA_ROCK_INSIDE_ENTRANCE_WEST_B = 3,
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_FROM_MAGMA_ROCK_INSIDE_ENTRANCE_EAST_A = 5,
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_FROM_MAGMA_ROCK_INSIDE_ENTRANCE_EAST_B = 6,
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_FROM_MAGMA_ROCK_INSIDE_ENTRANCE_EAST_C = 7,
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_FROM_MAGMA_ROCK_INSIDE_FURY            = 8,
};

// SceneIdMagmaRockInsideUpperPassages's exits.
enum
{
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_TO_MAGMA_ROCK_INSIDE_ENTRANCE_WEST_A = 2,
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_TO_MAGMA_ROCK_INSIDE_ENTRANCE_WEST_B = 3,
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_TO_MAGMA_ROCK_INSIDE_ENTRANCE_EAST_A = 5,
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_TO_MAGMA_ROCK_INSIDE_ENTRANCE_EAST_B = 6,
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_TO_MAGMA_ROCK_INSIDE_ENTRANCE_EAST_C = 7,
    MAGMA_ROCK_INSIDE_UPPER_PASSAGES_TO_MAGMA_ROCK_INSIDE_FURY            = 8,
};

// SceneIdMagmaRockInsideEntrance's entrances.
enum
{
    MAGMA_ROCK_INSIDE_ENTRANCE_FROM_MAGMA_ROCK_INSIDE_UPPER_PASSAGES_WEST_A = 1,
    MAGMA_ROCK_INSIDE_ENTRANCE_FROM_MAGMA_ROCK_INSIDE_UPPER_PASSAGES_EAST_A = 2,
    MAGMA_ROCK_INSIDE_ENTRANCE_FROM_MAGMA_ROCK_INSIDE_UPPER_PASSAGES_EAST_B = 3,
    MAGMA_ROCK_INSIDE_ENTRANCE_FROM_MAGMA_ROCK_INSIDE_UPPER_PASSAGES_EAST_C = 4,
    MAGMA_ROCK_INSIDE_ENTRANCE_FROM_MAGMA_ROCK_INSIDE_UPPER_PASSAGES_WEST_B = 5,
    MAGMA_ROCK_INSIDE_ENTRANCE_FROM_MAGMA_ROCK_SUMMIT                       = 8,
};

// SceneIdMagmaRockInsideEntrance's exits.
enum
{
    MAGMA_ROCK_INSIDE_ENTRANCE_TO_MAGMA_ROCK_INSIDE_UPPER_PASSAGES_WEST_A = 1,
    MAGMA_ROCK_INSIDE_ENTRANCE_TO_MAGMA_ROCK_INSIDE_UPPER_PASSAGES_EAST_A = 2,
    MAGMA_ROCK_INSIDE_ENTRANCE_TO_MAGMA_ROCK_INSIDE_UPPER_PASSAGES_EAST_B = 3,
    MAGMA_ROCK_INSIDE_ENTRANCE_TO_MAGMA_ROCK_INSIDE_UPPER_PASSAGES_EAST_C = 4,
    MAGMA_ROCK_INSIDE_ENTRANCE_TO_MAGMA_ROCK_INSIDE_UPPER_PASSAGES_WEST_B = 5,
    MAGMA_ROCK_INSIDE_ENTRANCE_TO_MAGMA_ROCK_SUMMIT                       = 8,
};

// SceneIdMagmaRockInsideFury's entrances.
enum
{
    MAGMA_ROCK_INSIDE_FURY_FROM_MAGMA_ROCK_INSIDE_UPPER_PASSAGES            = 1,
    MAGMA_ROCK_INSIDE_FURY_FROM_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_NORTHWEST = 3,
    MAGMA_ROCK_INSIDE_FURY_FROM_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_NORTHEAST_A =
        4,
    MAGMA_ROCK_INSIDE_FURY_FROM_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_NORTHEAST_B =
        5,
    MAGMA_ROCK_INSIDE_FURY_FROM_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_WEST = 7,
    MAGMA_ROCK_INSIDE_FURY_FROM_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_SOUTHWEST =
        10,
    MAGMA_ROCK_INSIDE_FURY_FROM_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_SOUTH = 11,
};

// SceneIdMagmaRockInsideFury's exits.
enum
{
    MAGMA_ROCK_INSIDE_FURY_TO_MAGMA_ROCK_INSIDE_UPPER_PASSAGES              = 1,
    MAGMA_ROCK_INSIDE_FURY_TO_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_NORTHWEST   = 3,
    MAGMA_ROCK_INSIDE_FURY_TO_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_NORTHEAST_A = 4,
    MAGMA_ROCK_INSIDE_FURY_TO_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_NORTHEAST_B = 5,
    MAGMA_ROCK_INSIDE_FURY_TO_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_WEST        = 7,
    MAGMA_ROCK_INSIDE_FURY_TO_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_SOUTHWEST = 10,
    MAGMA_ROCK_INSIDE_FURY_TO_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_SOUTH     = 11,
};

// SceneIdMagmaRockInsideCrackedPillars's entrances.
enum
{
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_FROM_MAGMA_ROCK_INSIDE_FURY_NORTHWEST = 1,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_FROM_MAGMA_ROCK_INSIDE_FURY_NORTHEAST_A =
        2,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_FROM_MAGMA_ROCK_INSIDE_FURY_NORTHEAST_B =
        3,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_FROM_MAGMA_ROCK_INSIDE_FURY_WEST      = 4,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_FROM_MAGMA_ROCK_INSIDE_FURY_SOUTHWEST = 5,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_FROM_MAGMA_ROCK_INSIDE_FURY_SOUTH     = 6,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_FROM_MAGMA_ROCK_INSIDE_LOWER_ROOMS_NORTH =
        7,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_FROM_MAGMA_ROCK_INSIDE_CHAINS_EAST_A = 8,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_FROM_MAGMA_ROCK_INSIDE_CHAINS_EAST_B = 9,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_FROM_MAGMA_ROCK_INSIDE_CHAINS_WEST   = 10,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_FROM_MAGMA_ROCK_INSIDE_LOWER_ROOMS_WEST =
        11,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_FROM_MAGMA_ROCK_INSIDE_LOWER_ROOMS_SOUTHWEST =
        12,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_FROM_MAGMA_ROCK_INSIDE_LOWER_ROOMS_EAST_A =
        13,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_FROM_MAGMA_ROCK_INSIDE_LOWER_ROOMS_EAST_B =
        14,
};

// SceneIdMagmaRockInsideCrackedPillars's exits.
enum
{
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_TO_MAGMA_ROCK_INSIDE_FURY_NORTHWEST   = 1,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_TO_MAGMA_ROCK_INSIDE_FURY_NORTHEAST_A = 2,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_TO_MAGMA_ROCK_INSIDE_FURY_NORTHEAST_B = 3,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_TO_MAGMA_ROCK_INSIDE_FURY_WEST        = 4,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_TO_MAGMA_ROCK_INSIDE_FURY_SOUTHWEST   = 5,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_TO_MAGMA_ROCK_INSIDE_FURY_SOUTH       = 6,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_TO_MAGMA_ROCK_INSIDE_LOWER_ROOMS_NORTH =
        7,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_TO_MAGMA_ROCK_INSIDE_CHAINS_EAST_A = 8,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_TO_MAGMA_ROCK_INSIDE_CHAINS_EAST_B = 9,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_TO_MAGMA_ROCK_INSIDE_CHAINS_WEST   = 10,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_TO_MAGMA_ROCK_INSIDE_LOWER_ROOMS_WEST =
        11,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_TO_MAGMA_ROCK_INSIDE_LOWER_ROOMS_SOUTHWEST =
        12,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_TO_MAGMA_ROCK_INSIDE_LOWER_ROOMS_EAST_A =
        13,
    MAGMA_ROCK_INSIDE_CRACKED_PILLARS_TO_MAGMA_ROCK_INSIDE_LOWER_ROOMS_EAST_B =
        14,
};

// SceneIdMagmaRockInsideChains's entrances.
enum
{
    MAGMA_ROCK_INSIDE_CHAINS_FROM_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_WEST   = 1,
    MAGMA_ROCK_INSIDE_CHAINS_FROM_MAGMA_ROCK_INSIDE_LOWER_ROOMS_NORTHWEST  = 2,
    MAGMA_ROCK_INSIDE_CHAINS_FROM_MAGMA_ROCK_INSIDE_LOWER_ROOMS_SOUTH      = 5,
    MAGMA_ROCK_INSIDE_CHAINS_FROM_MAGMA_ROCK_INSIDE_LOWER_ROOMS_EAST       = 6,
    MAGMA_ROCK_INSIDE_CHAINS_FROM_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_EAST_A = 7,
    MAGMA_ROCK_INSIDE_CHAINS_FROM_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_EAST_B = 8,
};

// SceneIdMagmaRockInsideChains's exits.
enum
{
    MAGMA_ROCK_INSIDE_CHAINS_TO_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_WEST   = 1,
    MAGMA_ROCK_INSIDE_CHAINS_TO_MAGMA_ROCK_INSIDE_LOWER_ROOMS_NORTHWEST  = 2,
    MAGMA_ROCK_INSIDE_CHAINS_TO_MAGMA_ROCK_INSIDE_LOWER_ROOMS_SOUTH      = 5,
    MAGMA_ROCK_INSIDE_CHAINS_TO_MAGMA_ROCK_INSIDE_LOWER_ROOMS_EAST       = 6,
    MAGMA_ROCK_INSIDE_CHAINS_TO_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_EAST_A = 7,
    MAGMA_ROCK_INSIDE_CHAINS_TO_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_EAST_B = 8,
};

// SceneIdMagmaRockInsideLowerRooms's entrances.
enum
{
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_FROM_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_WEST =
        1,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_FROM_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_SOUTHWEST =
        2,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_FROM_MAGMA_ROCK_INSIDE_CHAINS_NORTHWEST = 3,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_FROM_MAGMA_ROCK_INSIDE_CHAINS_EAST      = 4,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_FROM_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_EAST_A =
        5,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_FROM_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_EAST_B =
        6,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_FROM_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_NORTH =
        7,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_FROM_MAGMA_ROCK_INSIDE_CHAINS_SOUTH = 11,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_FROM_MAGMA_ROCK_INSIDE_EMBER_STONE  = 15,
};

// SceneIdMagmaRockInsideLowerRooms's exits.
enum
{
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_TO_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_WEST = 1,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_TO_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_SOUTHWEST =
        2,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_TO_MAGMA_ROCK_INSIDE_CHAINS_NORTHWEST = 3,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_TO_MAGMA_ROCK_INSIDE_CHAINS_EAST      = 4,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_TO_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_EAST_A =
        5,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_TO_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_EAST_B =
        6,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_TO_MAGMA_ROCK_INSIDE_CRACKED_PILLARS_NORTH =
        7,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_TO_MAGMA_ROCK_INSIDE_CHAINS_SOUTH = 11,
    MAGMA_ROCK_INSIDE_LOWER_ROOMS_TO_MAGMA_ROCK_INSIDE_EMBER_STONE  = 15,
};

// SceneIdMagmaRockInsideEmberStone's entrances.
enum
{
    MAGMA_ROCK_INSIDE_EMBER_STONE_FROM_MAGMA_ROCK_INSIDE_BLAZE_TABLET = 1,
    MAGMA_ROCK_INSIDE_EMBER_STONE_FROM_MAGMA_ROCK_INSIDE_LOWER_ROOMS  = 10,
    MAGMA_ROCK_INSIDE_EMBER_STONE_FROM_MAGMA_ROCK_ENTRANCE            = 11,
};

// SceneIdMagmaRockInsideEmberStone's exits.
enum
{
    MAGMA_ROCK_INSIDE_EMBER_STONE_TO_MAGMA_ROCK_INSIDE_BLAZE_TABLET = 1,
    MAGMA_ROCK_INSIDE_EMBER_STONE_TO_MAGMA_ROCK_INSIDE_LOWER_ROOMS  = 10,
    MAGMA_ROCK_INSIDE_EMBER_STONE_TO_MAGMA_ROCK_ENTRANCE            = 11,
};

// SceneIdMagmaRockInsideBlazeTablet's entrances.
enum
{
    MAGMA_ROCK_INSIDE_BLAZE_TABLET_FROM_MAGMA_ROCK_INSIDE_EMBER_STONE = 1,
};

// SceneIdMagmaRockInsideBlazeTablet's exits.
enum
{
    MAGMA_ROCK_INSIDE_BLAZE_TABLET_TO_MAGMA_ROCK_INSIDE_EMBER_STONE = 1,
};

// SceneIdAttekaInlet's entrances.
enum
{
    ATTEKA_INLET_FROM_LEMURIAN_SHIP_CABINS     = 1,
    ATTEKA_INLET_FROM_ATTEKA_INLET_GEODE_SOUTH = 2,
    ATTEKA_INLET_FROM_ATTEKA_INLET_GEODE_NORTH = 3,
    ATTEKA_INLET_FROM_WORLD_MAP_WEST           = 4,
};

// SceneIdAttekaInlet's exits.
enum
{
    ATTEKA_INLET_TO_LEMURIAN_SHIP_CABINS     = 1,
    ATTEKA_INLET_TO_ATTEKA_INLET_GEODE_SOUTH = 2,
    ATTEKA_INLET_TO_ATTEKA_INLET_GEODE_NORTH = 3,
    ATTEKA_INLET_TO_WORLD_MAP_WEST           = 4,
};

// SceneIdAttekaInletGeode's entrances.
enum
{
    ATTEKA_INLET_GEODE_FROM_ATTEKA_INLET_SOUTH = 1,
    ATTEKA_INLET_GEODE_FROM_WORLD_MAP_NORTH    = 2,
    ATTEKA_INLET_GEODE_FROM_CONTIGO_SHOPS      = 3,
    ATTEKA_INLET_GEODE_FROM_ATTEKA_INLET_NORTH = 5,
};

// SceneIdAttekaInletGeode's exits.
enum
{
    ATTEKA_INLET_GEODE_TO_ATTEKA_INLET_SOUTH = 1,
    ATTEKA_INLET_GEODE_TO_WORLD_MAP_NORTH    = 2,
    ATTEKA_INLET_GEODE_TO_CONTIGO_SHOPS      = 3,
    ATTEKA_INLET_GEODE_TO_ATTEKA_INLET_NORTH = 5,
    ATTEKA_INLET_GEODE_TO_WORLD_MAP_SOUTH    = 6,
};

// SceneIdContigo's entrances.
enum
{
    CONTIGO_FROM_WORLD_MAP                    = 1,
    CONTIGO_FROM_CONTIGO_SHOPS_SOUTH          = 2,
    CONTIGO_FROM_CONTIGO_SHOPS_SOUTHWEST      = 3,
    CONTIGO_FROM_CONTIGO_LUCKY_DICE_SOUTHWEST = 4,
    CONTIGO_FROM_CONTIGO_SHOPS_WEST           = 5,
    CONTIGO_FROM_CONTIGO_LUCKY_DICE_NORTHEAST = 6,
    CONTIGO_FROM_CONTIGO_LUCKY_DICE_EAST      = 7,
    CONTIGO_FROM_CONTIGO_SHOPS_EAST           = 8,
    CONTIGO_FROM_CONTIGO_SHOPS_NORTHEAST_A    = 9,
    CONTIGO_FROM_CONTIGO_SHOPS_NORTHEAST_B    = 10,
    CONTIGO_FROM_CONTIGO_SHOPS_NORTH          = 11,
    CONTIGO_FROM_CONTIGO_GEOGLYPH             = 12,
    CONTIGO_FROM_ANEMOS_INNER_SANCTUM_GATE    = 99,
};

// SceneIdContigo's exits.
enum
{
    CONTIGO_TO_WORLD_MAP                    = 1,
    CONTIGO_TO_CONTIGO_SHOPS_SOUTH          = 2,
    CONTIGO_TO_CONTIGO_SHOPS_SOUTHWEST      = 3,
    CONTIGO_TO_CONTIGO_LUCKY_DICE_SOUTHWEST = 4,
    CONTIGO_TO_CONTIGO_SHOPS_WEST           = 5,
    CONTIGO_TO_CONTIGO_LUCKY_DICE_NORTHEAST = 6,
    CONTIGO_TO_CONTIGO_LUCKY_DICE_EAST      = 7,
    CONTIGO_TO_CONTIGO_SHOPS_EAST           = 8,
    CONTIGO_TO_CONTIGO_SHOPS_NORTHEAST_A    = 9,
    CONTIGO_TO_CONTIGO_SHOPS_NORTHEAST_B    = 10,
    CONTIGO_TO_CONTIGO_SHOPS_NORTH          = 11,
    CONTIGO_TO_CONTIGO_GEOGLYPH             = 12,
};

// SceneIdContigoShops's entrances.
enum
{
    CONTIGO_SHOPS_FROM_CONTIGO_SOUTH       = 1,
    CONTIGO_SHOPS_FROM_CONTIGO_SOUTHWEST   = 2,
    CONTIGO_SHOPS_FROM_CONTIGO_NORTHEAST_B = 3,
    CONTIGO_SHOPS_FROM_CONTIGO_NORTH       = 4,
    CONTIGO_SHOPS_FROM_CONTIGO_EAST        = 5,
    CONTIGO_SHOPS_FROM_CONTIGO_NORTHEAST_A = 6,
    CONTIGO_SHOPS_FROM_CONTIGO_WEST        = 7,
    CONTIGO_SHOPS_FROM_ATTEKA_INLET_GEODE  = 21,
};

// SceneIdContigoShops's exits.
enum
{
    CONTIGO_SHOPS_TO_CONTIGO_SOUTH       = 1,
    CONTIGO_SHOPS_TO_CONTIGO_SOUTHWEST   = 2,
    CONTIGO_SHOPS_TO_CONTIGO_NORTHEAST_B = 3,
    CONTIGO_SHOPS_TO_CONTIGO_NORTH       = 4,
    CONTIGO_SHOPS_TO_CONTIGO_EAST        = 5,
    CONTIGO_SHOPS_TO_CONTIGO_NORTHEAST_A = 6,
    CONTIGO_SHOPS_TO_CONTIGO_WEST        = 7,
    CONTIGO_SHOPS_TO_ATTEKA_INLET_GEODE  = 21,
};

// SceneIdContigoLuckyDice's entrances.
enum
{
    CONTIGO_LUCKY_DICE_FROM_CONTIGO_NORTHEAST = 8,
    CONTIGO_LUCKY_DICE_FROM_CONTIGO_EAST      = 9,
    CONTIGO_LUCKY_DICE_FROM_CONTIGO_SOUTHWEST = 10,
};

// SceneIdContigoLuckyDice's exits.
enum
{
    CONTIGO_LUCKY_DICE_TO_CONTIGO_NORTHEAST = 8,
    CONTIGO_LUCKY_DICE_TO_CONTIGO_EAST      = 9,
    CONTIGO_LUCKY_DICE_TO_CONTIGO_SOUTHWEST = 10,
};

// SceneIdContigoGeoglyph's entrances.
enum
{
    CONTIGO_GEOGLYPH_FROM_CONTIGO                                 = 21,
    CONTIGO_GEOGLYPH_FROM_ANEMOS_INNER_SANCTUM_DULLAHAN_NORTH     = 22,
    CONTIGO_GEOGLYPH_FROM_ANEMOS_INNER_SANCTUM_DULLAHAN_NORTHEAST = 23,
    CONTIGO_GEOGLYPH_FROM_ANEMOS_INNER_SANCTUM_DULLAHAN_SOUTH     = 24,
};

// SceneIdContigoGeoglyph's exits.
enum
{
    CONTIGO_GEOGLYPH_TO_CONTIGO                                 = 21,
    CONTIGO_GEOGLYPH_TO_ANEMOS_INNER_SANCTUM_DULLAHAN_NORTH     = 22,
    CONTIGO_GEOGLYPH_TO_ANEMOS_INNER_SANCTUM_DULLAHAN_NORTHEAST = 23,
    CONTIGO_GEOGLYPH_TO_ANEMOS_INNER_SANCTUM_DULLAHAN_SOUTH     = 24,
};

// SceneIdShamanVillageCave's entrances.
enum
{
    SHAMAN_VILLAGE_CAVE_FROM_WORLD_MAP_WEST = 1,
    SHAMAN_VILLAGE_CAVE_FROM_WORLD_MAP_EAST = 10,
};

// SceneIdShamanVillageCave's exits.
enum
{
    SHAMAN_VILLAGE_CAVE_TO_WORLD_MAP_WEST = 1,
    SHAMAN_VILLAGE_CAVE_TO_WORLD_MAP_EAST = 10,
};

// SceneIdShamanVillageTrialGrounds's entrances.
enum
{
    SHAMAN_VILLAGE_TRIAL_GROUNDS_FROM_TRIAL_ROAD_STAGES_A      = 1,
    SHAMAN_VILLAGE_TRIAL_GROUNDS_FROM_TRIAL_ROAD_STAGES_B      = 2,
    SHAMAN_VILLAGE_TRIAL_GROUNDS_FROM_SHAMAN_VILLAGE_NORTH_END = 3,
    SHAMAN_VILLAGE_TRIAL_GROUNDS_FROM_TRIAL_ROAD_STAGES_C      = 9,
    SHAMAN_VILLAGE_TRIAL_GROUNDS_FROM_TRIAL_ROAD_STAGES_E      = 11,
};

// SceneIdShamanVillageTrialGrounds's exits.
enum
{
    SHAMAN_VILLAGE_TRIAL_GROUNDS_TO_TRIAL_ROAD_STAGES_A      = 1,
    SHAMAN_VILLAGE_TRIAL_GROUNDS_TO_TRIAL_ROAD_STAGES_B      = 2,
    SHAMAN_VILLAGE_TRIAL_GROUNDS_TO_SHAMAN_VILLAGE_NORTH_END = 3,
    SHAMAN_VILLAGE_TRIAL_GROUNDS_TO_TRIAL_ROAD_STAGES_D      = 10,
    SHAMAN_VILLAGE_TRIAL_GROUNDS_TO_TRIAL_ROAD_STAGES_E      = 11,
    SHAMAN_VILLAGE_TRIAL_GROUNDS_TO_TRIAL_ROAD_STAGES_F      = 12,
};

// SceneIdShamanVillage's entrances.
enum
{
    SHAMAN_VILLAGE_FROM_WORLD_MAP                          = 1,
    SHAMAN_VILLAGE_FROM_SHAMAN_VILLAGE_TENTS_EAST          = 2,
    SHAMAN_VILLAGE_FROM_SHAMAN_VILLAGE_TENTS_WEST          = 3,
    SHAMAN_VILLAGE_FROM_SHAMAN_VILLAGE_HOUSES_SOUTHWEST_A  = 4,
    SHAMAN_VILLAGE_FROM_SHAMAN_VILLAGE_HOUSES_SOUTHWEST_B  = 5,
    SHAMAN_VILLAGE_FROM_SHAMAN_VILLAGE_HOUSES_EAST_A       = 6,
    SHAMAN_VILLAGE_FROM_SHAMAN_VILLAGE_HOUSES_EAST_B       = 7,
    SHAMAN_VILLAGE_FROM_SHAMAN_VILLAGE_NORTH_END_SOUTH     = 8,
    SHAMAN_VILLAGE_FROM_SHAMAN_VILLAGE_NORTH_END_SOUTHEAST = 9,
    SHAMAN_VILLAGE_FROM_SHAMAN_VILLAGE_SANCTUM             = 10,
    SHAMAN_VILLAGE_FROM_SHAMAN_VILLAGE_NORTH_END_NORTHWEST = 11,
    SHAMAN_VILLAGE_FROM_SHAMAN_VILLAGE_HOUSES_NORTH        = 12,
    SHAMAN_VILLAGE_FROM_SHAMAN_VILLAGE_HOUSES_NORTHWEST    = 13,
    SHAMAN_VILLAGE_FROM_SHAMAN_VILLAGE_NORTH_END_NORTHEAST = 14,
};

// SceneIdShamanVillage's exits.
enum
{
    SHAMAN_VILLAGE_TO_WORLD_MAP                          = 1,
    SHAMAN_VILLAGE_TO_SHAMAN_VILLAGE_TENTS_EAST          = 2,
    SHAMAN_VILLAGE_TO_SHAMAN_VILLAGE_TENTS_WEST          = 3,
    SHAMAN_VILLAGE_TO_SHAMAN_VILLAGE_HOUSES_SOUTHWEST_A  = 4,
    SHAMAN_VILLAGE_TO_SHAMAN_VILLAGE_HOUSES_SOUTHWEST_B  = 5,
    SHAMAN_VILLAGE_TO_SHAMAN_VILLAGE_HOUSES_EAST_A       = 6,
    SHAMAN_VILLAGE_TO_SHAMAN_VILLAGE_HOUSES_EAST_B       = 7,
    SHAMAN_VILLAGE_TO_SHAMAN_VILLAGE_NORTH_END_SOUTH     = 8,
    SHAMAN_VILLAGE_TO_SHAMAN_VILLAGE_NORTH_END_SOUTHEAST = 9,
    SHAMAN_VILLAGE_TO_SHAMAN_VILLAGE_SANCTUM             = 10,
    SHAMAN_VILLAGE_TO_SHAMAN_VILLAGE_NORTH_END_NORTHWEST = 11,
    SHAMAN_VILLAGE_TO_SHAMAN_VILLAGE_HOUSES_NORTH        = 12,
    SHAMAN_VILLAGE_TO_SHAMAN_VILLAGE_HOUSES_NORTHWEST    = 13,
    SHAMAN_VILLAGE_TO_SHAMAN_VILLAGE_NORTH_END_NORTHEAST = 14,
};

// SceneIdShamanVillageNorthEnd's entrances.
enum
{
    SHAMAN_VILLAGE_NORTH_END_FROM_SHAMAN_VILLAGE_TRIAL_GROUNDS = 1,
    SHAMAN_VILLAGE_NORTH_END_FROM_SHAMAN_VILLAGE_SOUTH         = 2,
    SHAMAN_VILLAGE_NORTH_END_FROM_SHAMAN_VILLAGE_NORTHWEST     = 3,
    SHAMAN_VILLAGE_NORTH_END_FROM_SHAMAN_VILLAGE_TENTS         = 4,
    SHAMAN_VILLAGE_NORTH_END_FROM_SHAMAN_VILLAGE_NORTHEAST     = 5,
    SHAMAN_VILLAGE_NORTH_END_FROM_SHAMAN_VILLAGE_SOUTHEAST     = 6,
};

// SceneIdShamanVillageNorthEnd's exits.
enum
{
    SHAMAN_VILLAGE_NORTH_END_TO_SHAMAN_VILLAGE_TRIAL_GROUNDS = 1,
    SHAMAN_VILLAGE_NORTH_END_TO_SHAMAN_VILLAGE_SOUTH         = 2,
    SHAMAN_VILLAGE_NORTH_END_TO_SHAMAN_VILLAGE_NORTHWEST     = 3,
    SHAMAN_VILLAGE_NORTH_END_TO_SHAMAN_VILLAGE_TENTS         = 4,
    SHAMAN_VILLAGE_NORTH_END_TO_SHAMAN_VILLAGE_NORTHEAST     = 5,
    SHAMAN_VILLAGE_NORTH_END_TO_SHAMAN_VILLAGE_SOUTHEAST     = 6,
};

// SceneIdShamanVillageHouses's entrances.
enum
{
    SHAMAN_VILLAGE_HOUSES_FROM_SHAMAN_VILLAGE_NORTHWEST   = 1,
    SHAMAN_VILLAGE_HOUSES_FROM_SHAMAN_VILLAGE_NORTH       = 3,
    SHAMAN_VILLAGE_HOUSES_FROM_SHAMAN_VILLAGE_SOUTHWEST_A = 6,
    SHAMAN_VILLAGE_HOUSES_FROM_SHAMAN_VILLAGE_SOUTHWEST_B = 8,
    SHAMAN_VILLAGE_HOUSES_FROM_SHAMAN_VILLAGE_EAST_A      = 11,
    SHAMAN_VILLAGE_HOUSES_FROM_SHAMAN_VILLAGE_EAST_B      = 13,
    SHAMAN_VILLAGE_HOUSES_FROM_TRIAL_ROAD_SUMMIT_EAST_A   = 30,
    SHAMAN_VILLAGE_HOUSES_FROM_TRIAL_ROAD_SUMMIT_EAST_B   = 31,
};

// SceneIdShamanVillageHouses's exits.
enum
{
    SHAMAN_VILLAGE_HOUSES_TO_SHAMAN_VILLAGE_NORTHWEST   = 1,
    SHAMAN_VILLAGE_HOUSES_TO_SHAMAN_VILLAGE_NORTH       = 3,
    SHAMAN_VILLAGE_HOUSES_TO_SHAMAN_VILLAGE_SOUTHWEST_A = 6,
    SHAMAN_VILLAGE_HOUSES_TO_SHAMAN_VILLAGE_SOUTHWEST_B = 8,
    SHAMAN_VILLAGE_HOUSES_TO_SHAMAN_VILLAGE_EAST_A      = 11,
    SHAMAN_VILLAGE_HOUSES_TO_SHAMAN_VILLAGE_EAST_B      = 13,
};

// SceneIdShamanVillageTents's entrances.
enum
{
    SHAMAN_VILLAGE_TENTS_FROM_SHAMAN_VILLAGE_EAST      = 15,
    SHAMAN_VILLAGE_TENTS_FROM_SHAMAN_VILLAGE_WEST      = 16,
    SHAMAN_VILLAGE_TENTS_FROM_SHAMAN_VILLAGE_NORTH_END = 17,
};

// SceneIdShamanVillageTents's exits.
enum
{
    SHAMAN_VILLAGE_TENTS_TO_SHAMAN_VILLAGE_EAST      = 15,
    SHAMAN_VILLAGE_TENTS_TO_SHAMAN_VILLAGE_WEST      = 16,
    SHAMAN_VILLAGE_TENTS_TO_SHAMAN_VILLAGE_NORTH_END = 17,
};

// SceneIdShamanVillageSanctum's entrances.
enum
{
    SHAMAN_VILLAGE_SANCTUM_FROM_SHAMAN_VILLAGE = 6,
};

// SceneIdShamanVillageSanctum's exits.
enum
{
    SHAMAN_VILLAGE_SANCTUM_TO_SHAMAN_VILLAGE = 6,
};

// SceneIdTrialRoadStages's entrances.
enum
{
    TRIAL_ROAD_STAGES_FROM_SHAMAN_VILLAGE_TRIAL_GROUNDS_WEST = 31,
    TRIAL_ROAD_STAGES_FROM_SHAMAN_VILLAGE_TRIAL_GROUNDS_EAST = 32,
    TRIAL_ROAD_STAGES_FROM_TRIAL_ROAD_SUMMIT_WEST            = 33,
    TRIAL_ROAD_STAGES_FROM_TRIAL_ROAD_SUMMIT_EAST            = 34,
    TRIAL_ROAD_STAGES_FOR_TRIAL_RULES                        = 50,
};

// SceneIdTrialRoadStages's exits.
enum
{
    TRIAL_ROAD_STAGES_TO_SHAMAN_VILLAGE_TRIAL_GROUNDS_A = 5,
    TRIAL_ROAD_STAGES_TO_SHAMAN_VILLAGE_TRIAL_GROUNDS_B = 6,
    TRIAL_ROAD_STAGES_TO_TRIAL_ROAD_SUMMIT_WEST_A       = 7,
    TRIAL_ROAD_STAGES_TO_TRIAL_ROAD_SUMMIT_EAST_A       = 8,
    TRIAL_ROAD_STAGES_TO_SHAMAN_VILLAGE_TRIAL_GROUNDS_C = 9,
    TRIAL_ROAD_STAGES_TO_SHAMAN_VILLAGE_TRIAL_GROUNDS_D = 10,
};

// SceneIdTrialRoadSummit's entrances.
enum
{
    TRIAL_ROAD_SUMMIT_FROM_TRIAL_ROAD_STAGES_WEST = 1,
    TRIAL_ROAD_SUMMIT_FROM_TRIAL_ROAD_STAGES_EAST = 2,
    TRIAL_ROAD_SUMMIT_FROM_TRIAL_ROAD_CAVE        = 3,
};

// SceneIdTrialRoadSummit's exits.
enum
{
    TRIAL_ROAD_SUMMIT_TO_TRIAL_ROAD_STAGES_WEST       = 1,
    TRIAL_ROAD_SUMMIT_TO_TRIAL_ROAD_STAGES_EAST       = 2,
    TRIAL_ROAD_SUMMIT_TO_TRIAL_ROAD_CAVE              = 3,
    TRIAL_ROAD_SUMMIT_TO_SHAMAN_VILLAGE_HOUSES_EAST_A = 4,
    TRIAL_ROAD_SUMMIT_TO_SHAMAN_VILLAGE_HOUSES_EAST_B = 5,
};

// SceneIdTrialRoadCave's entrances.
enum
{
    TRIAL_ROAD_CAVE_FROM_TRIAL_ROAD_SUMMIT = 3,
    TRIAL_ROAD_CAVE_FROM_TRIAL_ROAD_GASP   = 4,
};

// SceneIdTrialRoadCave's exits.
enum
{
    TRIAL_ROAD_CAVE_TO_TRIAL_ROAD_SUMMIT = 3,
    TRIAL_ROAD_CAVE_TO_TRIAL_ROAD_GASP   = 4,
};

// SceneIdTrialRoadGasp's entrances.
enum
{
    TRIAL_ROAD_GASP_FROM_TRIAL_ROAD_CAVE = 1,
};

// SceneIdTrialRoadGasp's exits.
enum
{
    TRIAL_ROAD_GASP_TO_TRIAL_ROAD_CAVE = 1,
};

// SceneIdJupiterLighthouseEntrance's entrances.
enum
{
    JUPITER_LIGHTHOUSE_ENTRANCE_FROM_WORLD_MAP                            = 1,
    JUPITER_LIGHTHOUSE_ENTRANCE_FROM_JUPITER_LIGHTHOUSE_GROUND_FLOOR_EAST = 2,
    JUPITER_LIGHTHOUSE_ENTRANCE_FROM_JUPITER_LIGHTHOUSE_GROUND_FLOOR_WEST = 3,
    JUPITER_LIGHTHOUSE_ENTRANCE_FROM_JUPITER_LIGHTHOUSE_BASEMENT          = 4,
    JUPITER_LIGHTHOUSE_ENTRANCE_FROM_JUPITER_LIGHTHOUSE_AERIE_BEACON      = 5,
};

// SceneIdJupiterLighthouseEntrance's exits.
enum
{
    JUPITER_LIGHTHOUSE_ENTRANCE_TO_WORLD_MAP                            = 1,
    JUPITER_LIGHTHOUSE_ENTRANCE_TO_JUPITER_LIGHTHOUSE_GROUND_FLOOR_EAST = 2,
    JUPITER_LIGHTHOUSE_ENTRANCE_TO_JUPITER_LIGHTHOUSE_GROUND_FLOOR_WEST = 3,
    JUPITER_LIGHTHOUSE_ENTRANCE_TO_JUPITER_LIGHTHOUSE_BASEMENT          = 4,
};

// SceneIdJupiterLighthouseBasement's entrances.
enum
{
    JUPITER_LIGHTHOUSE_BASEMENT_FROM_JUPITER_LIGHTHOUSE_BASEMENT_PSYNERGY_STONE =
        1,
    JUPITER_LIGHTHOUSE_BASEMENT_FROM_JUPITER_LIGHTHOUSE_ENTRANCE     = 4,
    JUPITER_LIGHTHOUSE_BASEMENT_FROM_JUPITER_LIGHTHOUSE_GROUND_FLOOR = 6,
};

// SceneIdJupiterLighthouseBasement's exits.
enum
{
    JUPITER_LIGHTHOUSE_BASEMENT_TO_JUPITER_LIGHTHOUSE_BASEMENT_PSYNERGY_STONE =
        1,
    JUPITER_LIGHTHOUSE_BASEMENT_TO_JUPITER_LIGHTHOUSE_ENTRANCE     = 4,
    JUPITER_LIGHTHOUSE_BASEMENT_TO_JUPITER_LIGHTHOUSE_GROUND_FLOOR = 6,
};

// SceneIdJupiterLighthouseBasementPsynergyStone's entrances.
enum
{
    JUPITER_LIGHTHOUSE_BASEMENT_PSYNERGY_STONE_FROM_JUPITER_LIGHTHOUSE_BASEMENT =
        1,
};

// SceneIdJupiterLighthouseBasementPsynergyStone's exits.
enum
{
    JUPITER_LIGHTHOUSE_BASEMENT_PSYNERGY_STONE_TO_JUPITER_LIGHTHOUSE_BASEMENT =
        1,
};

// SceneIdJupiterLighthouseGroundFloor's entrances.
enum
{
    JUPITER_LIGHTHOUSE_GROUND_FLOOR_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM  = 1,
    JUPITER_LIGHTHOUSE_GROUND_FLOOR_FROM_JUPITER_LIGHTHOUSE_ENTRANCE_EAST = 2,
    JUPITER_LIGHTHOUSE_GROUND_FLOOR_FROM_JUPITER_LIGHTHOUSE_ENTRANCE_WEST = 3,
    JUPITER_LIGHTHOUSE_GROUND_FLOOR_FROM_JUPITER_LIGHTHOUSE_BASEMENT      = 6,
};

// SceneIdJupiterLighthouseGroundFloor's exits.
enum
{
    JUPITER_LIGHTHOUSE_GROUND_FLOOR_TO_JUPITER_LIGHTHOUSE_CENTRAL_ROOM  = 1,
    JUPITER_LIGHTHOUSE_GROUND_FLOOR_TO_JUPITER_LIGHTHOUSE_ENTRANCE_EAST = 2,
    JUPITER_LIGHTHOUSE_GROUND_FLOOR_TO_JUPITER_LIGHTHOUSE_ENTRANCE_WEST = 3,
    JUPITER_LIGHTHOUSE_GROUND_FLOOR_TO_JUPITER_LIGHTHOUSE_BASEMENT      = 6,
};

// SceneIdJupiterLighthouseCentralRoom's entrances.
enum
{
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_FROM_JUPITER_LIGHTHOUSE_GROUND_FLOOR = 1,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_FROM_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH_A =
        6,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_FROM_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH_B =
        7,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_FROM_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHWEST =
        8,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_FROM_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST_A =
        9,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_FROM_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST_B =
        10,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_FROM_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTH =
        11,
};

// SceneIdJupiterLighthouseCentralRoom's exits.
enum
{
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_GROUND_FLOOR = 1,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH_A =
        6,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH_B =
        7,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHWEST =
        8,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST_A =
        9,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST_B =
        10,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTH = 11,
    JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_LOCKED_DOORS     = 12,
};

// SceneIdJupiterLighthouseSideHalls's entrances.
enum
{
    JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_TERRACES_NORTH = 1,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_LOCKED_DOORS_NORTH =
        2,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_TERRACES_SOUTHWEST =
        3,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_TERRACES_SOUTHEAST =
        4,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_NORTH_A =
        6,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_NORTH_B =
        7,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_SOUTHWEST =
        8,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_SOUTHEAST_A =
        9,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_SOUTHEAST_B =
        10,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_SOUTH =
        11,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_LOCKED_DOORS_SOUTHWEST =
        12,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_LOCKED_DOORS_SOUTHEAST =
        13,
};

// SceneIdJupiterLighthouseSideHalls's exits.
enum
{
    JUPITER_LIGHTHOUSE_SIDE_HALLS_TO_JUPITER_LIGHTHOUSE_TERRACES_NORTH     = 1,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_TO_JUPITER_LIGHTHOUSE_LOCKED_DOORS_NORTH = 2,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_TO_JUPITER_LIGHTHOUSE_TERRACES_SOUTHWEST = 3,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_TO_JUPITER_LIGHTHOUSE_TERRACES_SOUTHEAST = 4,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_TO_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_NORTH_A =
        6,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_TO_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_NORTH_B =
        7,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_TO_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_SOUTHWEST =
        8,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_TO_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_SOUTHEAST_A =
        9,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_TO_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_SOUTHEAST_B =
        10,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_TO_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_SOUTH = 11,
    JUPITER_LIGHTHOUSE_SIDE_HALLS_TO_JUPITER_LIGHTHOUSE_LOCKED_DOORS_SOUTHWEST =
        12,
};

// SceneIdJupiterLighthouseLockedDoors's entrances.
enum
{
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_FROM_JUPITER_LIGHTHOUSE_UPPER_HALL = 1,
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_FROM_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH =
        2,
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_FROM_JUPITER_LIGHTHOUSE_TERRACES_WEST = 9,
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_FROM_JUPITER_LIGHTHOUSE_TERRACES_EAST = 10,
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM  = 11,
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_FROM_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHWEST =
        12,
};

// SceneIdJupiterLighthouseLockedDoors's exits.
enum
{
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_UPPER_HALL       = 1,
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH = 2,
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_TERRACES_WEST    = 9,
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_TERRACES_EAST    = 10,
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHWEST =
        12,
    JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST =
        13,
};

// SceneIdJupiterLighthouseUpperHall's entrances.
enum
{
    JUPITER_LIGHTHOUSE_UPPER_HALL_FROM_JUPITER_LIGHTHOUSE_LOCKED_DOORS  = 1,
    JUPITER_LIGHTHOUSE_UPPER_HALL_FROM_JUPITER_LIGHTHOUSE_TERRACES_WEST = 5,
    JUPITER_LIGHTHOUSE_UPPER_HALL_FROM_JUPITER_LIGHTHOUSE_TERRACES_EAST = 6,
    JUPITER_LIGHTHOUSE_UPPER_HALL_FROM_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_WEST =
        9,
    JUPITER_LIGHTHOUSE_UPPER_HALL_FROM_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_EAST =
        10,
};

// SceneIdJupiterLighthouseUpperHall's exits.
enum
{
    JUPITER_LIGHTHOUSE_UPPER_HALL_TO_JUPITER_LIGHTHOUSE_LOCKED_DOORS       = 1,
    JUPITER_LIGHTHOUSE_UPPER_HALL_TO_JUPITER_LIGHTHOUSE_TERRACES_WEST      = 5,
    JUPITER_LIGHTHOUSE_UPPER_HALL_TO_JUPITER_LIGHTHOUSE_TERRACES_EAST      = 6,
    JUPITER_LIGHTHOUSE_UPPER_HALL_TO_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_WEST = 9,
    JUPITER_LIGHTHOUSE_UPPER_HALL_TO_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_EAST = 10,
};

// SceneIdJupiterLighthouseCrackedFloor's entrances.
enum
{
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_FROM_JUPITER_LIGHTHOUSE_AERIE_SOUTHEAST =
        1,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_FROM_JUPITER_LIGHTHOUSE_AERIE_EAST = 2,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_FROM_JUPITER_LIGHTHOUSE_AERIE_WEST = 3,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_FROM_JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_SOUTH =
        8,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_FROM_JUPITER_LIGHTHOUSE_UPPER_HALL_WEST =
        9,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_FROM_JUPITER_LIGHTHOUSE_UPPER_HALL_EAST =
        10,
};

// SceneIdJupiterLighthouseCrackedFloor's exits.
enum
{
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_AERIE_SOUTHEAST = 1,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_AERIE_EAST      = 2,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_AERIE_WEST      = 3,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_SOUTH =
        8,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_UPPER_HALL_WEST = 9,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_UPPER_HALL_EAST = 10,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_NORTH =
        14,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_AERIE_BEACON_A = 21,
    JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_AERIE_BEACON_B = 22,
};

// SceneIdJupiterLighthouseRightTowerLower's entrances.
enum
{
    JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_FROM_JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER =
        1,
    JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_FROM_JUPITER_LIGHTHOUSE_TERRACES = 8,
};

// SceneIdJupiterLighthouseRightTowerLower's exits.
enum
{
    JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_TO_JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER =
        1,
    JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_TO_JUPITER_LIGHTHOUSE_TERRACES = 8,
};

// SceneIdJupiterLighthouseLeftTowerLower's entrances.
enum
{
    JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_FROM_JUPITER_LIGHTHOUSE_TERRACES = 7,
    JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_FROM_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_SOUTH =
        8,
    JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_FROM_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_NORTH =
        14,
};

// SceneIdJupiterLighthouseLeftTowerLower's exits.
enum
{
    JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_TO_JUPITER_LIGHTHOUSE_TERRACES = 7,
    JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_TO_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_SOUTH =
        8,
};

// SceneIdJupiterLighthouseRightTowerUpper's entrances.
enum
{
    JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER_FROM_JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER =
        1,
    JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER_FROM_JUPITER_LIGHTHOUSE_AERIE = 4,
};

// SceneIdJupiterLighthouseRightTowerUpper's exits.
enum
{
    JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER_TO_JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER =
        1,
    JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER_TO_JUPITER_LIGHTHOUSE_AERIE = 4,
};

// SceneIdJupiterLighthouseTerraces's entrances.
enum
{
    JUPITER_LIGHTHOUSE_TERRACES_FROM_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH = 1,
    JUPITER_LIGHTHOUSE_TERRACES_FROM_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHWEST =
        3,
    JUPITER_LIGHTHOUSE_TERRACES_FROM_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST =
        4,
    JUPITER_LIGHTHOUSE_TERRACES_FROM_JUPITER_LIGHTHOUSE_UPPER_HALL_WEST   = 5,
    JUPITER_LIGHTHOUSE_TERRACES_FROM_JUPITER_LIGHTHOUSE_UPPER_HALL_EAST   = 6,
    JUPITER_LIGHTHOUSE_TERRACES_FROM_JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER  = 7,
    JUPITER_LIGHTHOUSE_TERRACES_FROM_JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER = 8,
    JUPITER_LIGHTHOUSE_TERRACES_FROM_JUPITER_LIGHTHOUSE_LOCKED_DOORS_WEST = 9,
    JUPITER_LIGHTHOUSE_TERRACES_FROM_JUPITER_LIGHTHOUSE_LOCKED_DOORS_EAST = 10,
};

// SceneIdJupiterLighthouseTerraces's exits.
enum
{
    JUPITER_LIGHTHOUSE_TERRACES_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH     = 1,
    JUPITER_LIGHTHOUSE_TERRACES_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHWEST = 3,
    JUPITER_LIGHTHOUSE_TERRACES_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST = 4,
    JUPITER_LIGHTHOUSE_TERRACES_TO_JUPITER_LIGHTHOUSE_UPPER_HALL_WEST      = 5,
    JUPITER_LIGHTHOUSE_TERRACES_TO_JUPITER_LIGHTHOUSE_UPPER_HALL_EAST      = 6,
    JUPITER_LIGHTHOUSE_TERRACES_TO_JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER     = 7,
    JUPITER_LIGHTHOUSE_TERRACES_TO_JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER    = 8,
    JUPITER_LIGHTHOUSE_TERRACES_TO_JUPITER_LIGHTHOUSE_LOCKED_DOORS_WEST    = 9,
    JUPITER_LIGHTHOUSE_TERRACES_TO_JUPITER_LIGHTHOUSE_LOCKED_DOORS_EAST    = 10,
};

// SceneIdJupiterLighthouseAerie's entrances.
enum
{
    JUPITER_LIGHTHOUSE_AERIE_FROM_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_SOUTHEAST =
        1,
    JUPITER_LIGHTHOUSE_AERIE_FROM_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_EAST = 2,
    JUPITER_LIGHTHOUSE_AERIE_FROM_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_WEST = 3,
    JUPITER_LIGHTHOUSE_AERIE_FROM_JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER  = 4,
};

// SceneIdJupiterLighthouseAerie's exits.
enum
{
    JUPITER_LIGHTHOUSE_AERIE_TO_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_SOUTHEAST = 1,
    JUPITER_LIGHTHOUSE_AERIE_TO_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_EAST      = 2,
    JUPITER_LIGHTHOUSE_AERIE_TO_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_WEST      = 3,
    JUPITER_LIGHTHOUSE_AERIE_TO_JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER       = 4,
};

// SceneIdJupiterLighthouseAerieBeacon's entrances.
enum
{
    JUPITER_LIGHTHOUSE_AERIE_BEACON_FROM_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_A = 1,
    JUPITER_LIGHTHOUSE_AERIE_BEACON_FROM_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_B = 2,
    JUPITER_LIGHTHOUSE_AERIE_BEACON_BEACON_LIT = 9, // From the World Map's view
                                                    // of the lit beacon: Karst
                                                    // and Agatio turn on Felix
                                                    // and Piers.
};

// SceneIdJupiterLighthouseAerieBeacon's exits.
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

// SceneIdLoho's entrances.
enum
{
    LOHO_FROM_LOHO_ROOMS_NORTHEAST = 1,
    LOHO_FROM_LOHO_ROOMS_WEST      = 2,
    LOHO_FROM_LOHO_ROOMS_NORTHWEST = 3,
    LOHO_FROM_LOHO_ROOMS_SOUTHWEST = 4,
    LOHO_FROM_LOHO_ROOMS_EAST      = 5,
    LOHO_FROM_LOHO_ROOMS_SOUTH_A   = 6,
    LOHO_FROM_WORLD_MAP            = 7,
};

// SceneIdLoho's exits.
enum
{
    LOHO_TO_LOHO_ROOMS_NORTHEAST = 1,
    LOHO_TO_LOHO_ROOMS_WEST      = 2,
    LOHO_TO_LOHO_ROOMS_NORTHWEST = 3,
    LOHO_TO_LOHO_ROOMS_SOUTHWEST = 4,
    LOHO_TO_LOHO_ROOMS_EAST      = 5,
    LOHO_TO_LOHO_ROOMS_SOUTH_A   = 6,
    LOHO_TO_WORLD_MAP            = 7,
    LOHO_TO_LOHO_ROOMS_SOUTH_B   = 8,
    LOHO_TO_LOHO_ROOMS_SOUTH_C   = 9,
};

// SceneIdLohoRooms's entrances.
enum
{
    LOHO_ROOMS_FROM_LOHO_NORTHEAST = 1,
    LOHO_ROOMS_FROM_LOHO_WEST      = 2,
    LOHO_ROOMS_FROM_LOHO_NORTHWEST = 3,
    LOHO_ROOMS_FROM_LOHO_SOUTHWEST = 4,
    LOHO_ROOMS_FROM_LOHO_EAST      = 5,
    LOHO_ROOMS_FROM_LOHO_SOUTH     = 6,
};

// SceneIdLohoRooms's exits.
enum
{
    LOHO_ROOMS_TO_LOHO_NORTHEAST = 1,
    LOHO_ROOMS_TO_LOHO_WEST      = 2,
    LOHO_ROOMS_TO_LOHO_NORTHWEST = 3,
    LOHO_ROOMS_TO_LOHO_SOUTHWEST = 4,
    LOHO_ROOMS_TO_LOHO_EAST      = 5,
    LOHO_ROOMS_TO_LOHO_SOUTH     = 6,
};

// SceneIdNorthernReaches's entrances.
enum
{
    NORTHERN_REACHES_FROM_WORLD_MAP_SOUTH = 1,
    NORTHERN_REACHES_FROM_WORLD_MAP_NORTH = 4,
};

// SceneIdNorthernReaches's exits.
enum
{
    NORTHERN_REACHES_TO_WORLD_MAP_SOUTH = 1,
    NORTHERN_REACHES_TO_WORLD_MAP_NORTH = 4,
};

// SceneIdProxSouthGate's entrances.
enum
{
    PROX_SOUTH_GATE_FROM_WORLD_MAP = 1,
    PROX_SOUTH_GATE_FROM_PROX      = 2,
};

// SceneIdProxSouthGate's exits.
enum
{
    PROX_SOUTH_GATE_TO_WORLD_MAP    = 1,
    PROX_SOUTH_GATE_TO_PROX         = 2,
    PROX_SOUTH_GATE_TO_STAFF_CREDIT = 3,
};

// SceneIdProx's entrances.
enum
{
    PROX_FROM_PROX_SOUTH_GATE       = 1,
    PROX_FROM_PROX_HOUSES_SOUTHWEST = 2,
    PROX_FROM_PROX_HOUSES_SOUTH     = 3,
    PROX_FROM_PROX_HOUSES_EAST_A    = 4,
    PROX_FROM_PROX_HOUSES_WEST      = 5,
    PROX_FROM_PROX_HOUSES_NORTHWEST = 6,
    PROX_FROM_PROX_HOUSES_EAST_B    = 7,
    PROX_FROM_PROX_SANCTUM          = 8,
    PROX_FROM_PROX_NORTH_EAST       = 9,
    PROX_FROM_PROX_CAVE_HOMES       = 10,
    PROX_FROM_PROX_NORTH_WEST       = 11,
};

// SceneIdProx's exits.
enum
{
    PROX_TO_PROX_SOUTH_GATE       = 1,
    PROX_TO_PROX_HOUSES_SOUTHWEST = 2,
    PROX_TO_PROX_HOUSES_SOUTH     = 3,
    PROX_TO_PROX_HOUSES_EAST_A    = 4,
    PROX_TO_PROX_HOUSES_WEST      = 5,
    PROX_TO_PROX_HOUSES_NORTHWEST = 6,
    PROX_TO_PROX_HOUSES_EAST_B    = 7,
    PROX_TO_PROX_SANCTUM          = 8,
    PROX_TO_PROX_NORTH_EAST       = 9,
    PROX_TO_PROX_CAVE_HOMES       = 10,
    PROX_TO_PROX_NORTH_WEST       = 11,
};

// SceneIdProxNorth's entrances.
enum
{
    PROX_NORTH_FROM_PROX_WEST   = 1,
    PROX_NORTH_FROM_PROX_EAST   = 2,
    PROX_NORTH_FROM_WORLD_MAP   = 3,
    PROX_NORTH_FROM_PROX_HOUSES = 4,
};

// SceneIdProxNorth's exits.
enum
{
    PROX_NORTH_TO_PROX_WEST   = 1,
    PROX_NORTH_TO_PROX_EAST   = 2,
    PROX_NORTH_TO_WORLD_MAP   = 3,
    PROX_NORTH_TO_PROX_HOUSES = 4,
};

// SceneIdProxHouses's entrances.
enum
{
    PROX_HOUSES_FROM_PROX_SOUTH            = 1,
    PROX_HOUSES_FROM_PROX_EAST_B           = 2,
    PROX_HOUSES_FROM_PROX_CAVE_HOMES_NORTH = 3,
    PROX_HOUSES_FROM_PROX_WEST             = 4,
    PROX_HOUSES_FROM_PROX_NORTHWEST        = 5,
    PROX_HOUSES_FROM_PROX_CAVE_HOMES_WEST  = 6,
    PROX_HOUSES_FROM_PROX_NORTH            = 7,
    PROX_HOUSES_FROM_PROX_SOUTHWEST        = 8,
    PROX_HOUSES_FROM_PROX_CAVE_HOMES_SOUTH = 9,
    PROX_HOUSES_FROM_PROX_EAST_A           = 10,
    PROX_HOUSES_FROM_MARS_LIGHTHOUSE_AERIE = 20, // Once the Mars beacon is lit:
                                                 // Puelle and the elder thank
                                                 // Felix, Isaac and Kraden for
                                                 // it.
};

// SceneIdProxHouses's exits.
enum
{
    PROX_HOUSES_TO_PROX_SOUTH            = 1,
    PROX_HOUSES_TO_PROX_EAST_B           = 2,
    PROX_HOUSES_TO_PROX_CAVE_HOMES_NORTH = 3,
    PROX_HOUSES_TO_PROX_WEST             = 4,
    PROX_HOUSES_TO_PROX_NORTHWEST        = 5,
    PROX_HOUSES_TO_PROX_CAVE_HOMES_WEST  = 6,
    PROX_HOUSES_TO_PROX_NORTH            = 7,
    PROX_HOUSES_TO_PROX_SOUTHWEST        = 8,
    PROX_HOUSES_TO_PROX_CAVE_HOMES_SOUTH = 9,
    PROX_HOUSES_TO_PROX_EAST_A           = 10,
};

// SceneIdProxCaveHomes's entrances.
enum
{
    PROX_CAVE_HOMES_FROM_PROX_HOUSES_NORTH = 6,
    PROX_CAVE_HOMES_FROM_PROX_HOUSES_WEST  = 7,
    PROX_CAVE_HOMES_FROM_PROX_HOUSES_SOUTH = 8,
    PROX_CAVE_HOMES_FROM_PROX              = 9,
};

// SceneIdProxCaveHomes's exits.
enum
{
    PROX_CAVE_HOMES_TO_PROX_HOUSES_NORTH = 6,
    PROX_CAVE_HOMES_TO_PROX_HOUSES_WEST  = 7,
    PROX_CAVE_HOMES_TO_PROX_HOUSES_SOUTH = 8,
    PROX_CAVE_HOMES_TO_PROX              = 9,
};

// SceneIdProxSanctum's entrances.
enum
{
    PROX_SANCTUM_FROM_PROX = 7,
};

// SceneIdProxSanctum's exits.
enum
{
    PROX_SANCTUM_TO_PROX = 7,
};

// SceneIdIndraCavern's entrances.
enum
{
    INDRA_CAVERN_FROM_WORLD_MAP = 1,
};

// SceneIdIndraCavern's exits.
enum
{
    INDRA_CAVERN_TO_WORLD_MAP = 1,
};

// SceneIdOseniaCavern's entrances.
enum
{
    OSENIA_CAVERN_FROM_WORLD_MAP = 1,
};

// SceneIdOseniaCavern's exits.
enum
{
    OSENIA_CAVERN_TO_WORLD_MAP = 1,
};

// SceneIdAttekaCavern's entrances.
enum
{
    ATTEKA_CAVERN_FROM_WORLD_MAP = 5,
};

// SceneIdAttekaCavern's exits.
enum
{
    ATTEKA_CAVERN_TO_WORLD_MAP = 5,
};

// SceneIdAngaraCavern's entrances.
enum
{
    ANGARA_CAVERN_FROM_WORLD_MAP = 1,
};

// SceneIdAngaraCavern's exits.
enum
{
    ANGARA_CAVERN_TO_WORLD_MAP = 1,
};

// SceneIdMarsLighthouseOutside's entrances.
enum
{
    MARS_LIGHTHOUSE_OUTSIDE_FROM_WORLD_MAP                = 1,
    MARS_LIGHTHOUSE_OUTSIDE_FROM_MARS_LIGHTHOUSE_ENTRANCE = 2,
};

// SceneIdMarsLighthouseOutside's exits.
enum
{
    MARS_LIGHTHOUSE_OUTSIDE_TO_WORLD_MAP                = 1,
    MARS_LIGHTHOUSE_OUTSIDE_TO_MARS_LIGHTHOUSE_ENTRANCE = 2,
};

// SceneIdMarsLighthouseIceShaft's entrances.
enum
{
    MARS_LIGHTHOUSE_ICE_SHAFT_FROM_MARS_LIGHTHOUSE_ENTRANCE_WEST   = 1,
    MARS_LIGHTHOUSE_ICE_SHAFT_FROM_MARS_LIGHTHOUSE_HALL            = 2,
    MARS_LIGHTHOUSE_ICE_SHAFT_FROM_MARS_LIGHTHOUSE_ENTRANCE_EAST_A = 3,
    MARS_LIGHTHOUSE_ICE_SHAFT_FROM_MARS_LIGHTHOUSE_BALM_WEST       = 5,
    MARS_LIGHTHOUSE_ICE_SHAFT_FROM_MARS_LIGHTHOUSE_BALM_EAST       = 6,
};

// SceneIdMarsLighthouseIceShaft's exits.
enum
{
    MARS_LIGHTHOUSE_ICE_SHAFT_TO_MARS_LIGHTHOUSE_ENTRANCE_WEST   = 1,
    MARS_LIGHTHOUSE_ICE_SHAFT_TO_MARS_LIGHTHOUSE_HALL            = 2,
    MARS_LIGHTHOUSE_ICE_SHAFT_TO_MARS_LIGHTHOUSE_BALM_WEST       = 5,
    MARS_LIGHTHOUSE_ICE_SHAFT_TO_MARS_LIGHTHOUSE_BALM_EAST       = 6,
    MARS_LIGHTHOUSE_ICE_SHAFT_TO_MARS_LIGHTHOUSE_ENTRANCE_EAST_B = 20,
};

// SceneIdMarsLighthouseEntrance's entrances.
enum
{
    MARS_LIGHTHOUSE_ENTRANCE_FROM_MARS_LIGHTHOUSE_ICE_SHAFT_WEST = 1,
    MARS_LIGHTHOUSE_ENTRANCE_FROM_MARS_LIGHTHOUSE_OUTSIDE        = 2,
    MARS_LIGHTHOUSE_ENTRANCE_FROM_MARS_LIGHTHOUSE_BALM_NORTH     = 3,
    MARS_LIGHTHOUSE_ENTRANCE_FROM_MARS_LIGHTHOUSE_BALM_NORTHEAST = 4,
    MARS_LIGHTHOUSE_ENTRANCE_FROM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE  = 5,
    MARS_LIGHTHOUSE_ENTRANCE_FROM_MARS_LIGHTHOUSE_BALM_SOUTH     = 16,
    MARS_LIGHTHOUSE_ENTRANCE_FROM_MARS_LIGHTHOUSE_ICE_SHAFT_EAST = 20,
};

// SceneIdMarsLighthouseEntrance's exits.
enum
{
    MARS_LIGHTHOUSE_ENTRANCE_TO_MARS_LIGHTHOUSE_ICE_SHAFT_WEST = 1,
    MARS_LIGHTHOUSE_ENTRANCE_TO_MARS_LIGHTHOUSE_OUTSIDE        = 2,
    MARS_LIGHTHOUSE_ENTRANCE_TO_MARS_LIGHTHOUSE_BALM_NORTH     = 3,
    MARS_LIGHTHOUSE_ENTRANCE_TO_MARS_LIGHTHOUSE_BALM_NORTHEAST = 4,
    MARS_LIGHTHOUSE_ENTRANCE_TO_MARS_LIGHTHOUSE_HIDDEN_CIRCLE  = 5,
    MARS_LIGHTHOUSE_ENTRANCE_TO_MARS_LIGHTHOUSE_BALM_SOUTH     = 16,
    MARS_LIGHTHOUSE_ENTRANCE_TO_MARS_LIGHTHOUSE_ICE_SHAFT_EAST = 20,
};

// SceneIdMarsLighthouseBalm's entrances.
enum
{
    MARS_LIGHTHOUSE_BALM_FROM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_SOUTH   = 1,
    MARS_LIGHTHOUSE_BALM_FROM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_NORTH_A = 2,
    MARS_LIGHTHOUSE_BALM_FROM_MARS_LIGHTHOUSE_ENTRANCE_NORTH        = 3,
    MARS_LIGHTHOUSE_BALM_FROM_MARS_LIGHTHOUSE_ENTRANCE_NORTHEAST    = 4,
    MARS_LIGHTHOUSE_BALM_FROM_MARS_LIGHTHOUSE_ICE_SHAFT_WEST        = 5,
    MARS_LIGHTHOUSE_BALM_FROM_MARS_LIGHTHOUSE_ICE_SHAFT_EAST        = 6,
    MARS_LIGHTHOUSE_BALM_FROM_MARS_LIGHTHOUSE_DRAGON_FACE           = 7,
    MARS_LIGHTHOUSE_BALM_FROM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_NORTH_B = 14,
    MARS_LIGHTHOUSE_BALM_FROM_MARS_LIGHTHOUSE_ENTRANCE_SOUTH        = 16,
};

// SceneIdMarsLighthouseBalm's exits.
enum
{
    MARS_LIGHTHOUSE_BALM_TO_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_SOUTH   = 1,
    MARS_LIGHTHOUSE_BALM_TO_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_NORTH_A = 2,
    MARS_LIGHTHOUSE_BALM_TO_MARS_LIGHTHOUSE_ENTRANCE_NORTH        = 3,
    MARS_LIGHTHOUSE_BALM_TO_MARS_LIGHTHOUSE_ENTRANCE_NORTHEAST    = 4,
    MARS_LIGHTHOUSE_BALM_TO_MARS_LIGHTHOUSE_ICE_SHAFT_WEST        = 5,
    MARS_LIGHTHOUSE_BALM_TO_MARS_LIGHTHOUSE_ICE_SHAFT_EAST        = 6,
    MARS_LIGHTHOUSE_BALM_TO_MARS_LIGHTHOUSE_DRAGON_FACE           = 7,
    MARS_LIGHTHOUSE_BALM_TO_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_NORTH_B = 14,
    MARS_LIGHTHOUSE_BALM_TO_MARS_LIGHTHOUSE_ENTRANCE_SOUTH        = 16,
};

// SceneIdMarsLighthouseHiddenCircle's entrances.
enum
{
    MARS_LIGHTHOUSE_HIDDEN_CIRCLE_FROM_MARS_LIGHTHOUSE_BALM_SOUTH   = 1,
    MARS_LIGHTHOUSE_HIDDEN_CIRCLE_FROM_MARS_LIGHTHOUSE_BALM_NORTH_A = 2,
    MARS_LIGHTHOUSE_HIDDEN_CIRCLE_FROM_MARS_LIGHTHOUSE_ENTRANCE     = 5,
    MARS_LIGHTHOUSE_HIDDEN_CIRCLE_FROM_MARS_LIGHTHOUSE_BALM_NORTH_B = 14,
};

// SceneIdMarsLighthouseHiddenCircle's exits.
enum
{
    MARS_LIGHTHOUSE_HIDDEN_CIRCLE_TO_MARS_LIGHTHOUSE_BALM_SOUTH   = 1,
    MARS_LIGHTHOUSE_HIDDEN_CIRCLE_TO_MARS_LIGHTHOUSE_BALM_NORTH_A = 2,
    MARS_LIGHTHOUSE_HIDDEN_CIRCLE_TO_MARS_LIGHTHOUSE_ENTRANCE     = 5,
    MARS_LIGHTHOUSE_HIDDEN_CIRCLE_TO_MARS_LIGHTHOUSE_BALM_NORTH_B = 14,
};

// SceneIdMarsLighthouseDragonFace's entrances.
enum
{
    MARS_LIGHTHOUSE_DRAGON_FACE_FROM_MARS_LIGHTHOUSE_CRACKED_ICE         = 1,
    MARS_LIGHTHOUSE_DRAGON_FACE_FROM_MARS_LIGHTHOUSE_STAR_ROOM_SOUTHEAST = 6,
    MARS_LIGHTHOUSE_DRAGON_FACE_FROM_MARS_LIGHTHOUSE_BALM                = 7,
    MARS_LIGHTHOUSE_DRAGON_FACE_FROM_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST = 8,
};

// SceneIdMarsLighthouseDragonFace's exits.
enum
{
    MARS_LIGHTHOUSE_DRAGON_FACE_TO_MARS_LIGHTHOUSE_CRACKED_ICE         = 1,
    MARS_LIGHTHOUSE_DRAGON_FACE_TO_MARS_LIGHTHOUSE_STAR_ROOM_SOUTHEAST = 6,
    MARS_LIGHTHOUSE_DRAGON_FACE_TO_MARS_LIGHTHOUSE_BALM                = 7,
    MARS_LIGHTHOUSE_DRAGON_FACE_TO_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST = 8,
    MARS_LIGHTHOUSE_DRAGON_FACE_TO_MARS_LIGHTHOUSE_STAR_ROOM_EAST      = 9,
    MARS_LIGHTHOUSE_DRAGON_FACE_TO_MARS_LIGHTHOUSE_STAR_ROOM_WEST      = 16,
};

// SceneIdMarsLighthouseCrackedIce's entrances.
enum
{
    MARS_LIGHTHOUSE_CRACKED_ICE_FROM_MARS_LIGHTHOUSE_DRAGON_FACE           = 1,
    MARS_LIGHTHOUSE_CRACKED_ICE_FROM_MARS_LIGHTHOUSE_STAR_ROOM_SOUTHEAST   = 5,
    MARS_LIGHTHOUSE_CRACKED_ICE_FROM_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST_A = 7,
};

// SceneIdMarsLighthouseCrackedIce's exits.
enum
{
    MARS_LIGHTHOUSE_CRACKED_ICE_TO_MARS_LIGHTHOUSE_DRAGON_FACE           = 1,
    MARS_LIGHTHOUSE_CRACKED_ICE_TO_MARS_LIGHTHOUSE_STAR_ROOM_SOUTHEAST   = 5,
    MARS_LIGHTHOUSE_CRACKED_ICE_TO_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST_A = 7,
    MARS_LIGHTHOUSE_CRACKED_ICE_TO_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST_B = 11,
};

// SceneIdMarsLighthouseStarRoom's entrances.
enum
{
    MARS_LIGHTHOUSE_STAR_ROOM_FROM_MARS_LIGHTHOUSE_CRACKED_ICE_SOUTHEAST   = 5,
    MARS_LIGHTHOUSE_STAR_ROOM_FROM_MARS_LIGHTHOUSE_DRAGON_FACE_SOUTHEAST   = 6,
    MARS_LIGHTHOUSE_STAR_ROOM_FROM_MARS_LIGHTHOUSE_CRACKED_ICE_NORTHWEST_A = 7,
    MARS_LIGHTHOUSE_STAR_ROOM_FROM_MARS_LIGHTHOUSE_DRAGON_FACE_NORTHWEST   = 8,
    MARS_LIGHTHOUSE_STAR_ROOM_FROM_MARS_LIGHTHOUSE_DRAGON_FACE_EAST        = 9,
    MARS_LIGHTHOUSE_STAR_ROOM_FROM_MARS_LIGHTHOUSE_DRAGON_FACE_WEST        = 10,
    MARS_LIGHTHOUSE_STAR_ROOM_FROM_MARS_LIGHTHOUSE_CRACKED_ICE_NORTHWEST_B = 11,
    MARS_LIGHTHOUSE_STAR_ROOM_AFTER_FLAME_DRAGONS_BATTLE =
        20, // Where the battle
            // with the Flame
            // Dragons returns the
            // party.
};

// SceneIdMarsLighthouseStarRoom's exits.
enum
{
    MARS_LIGHTHOUSE_STAR_ROOM_TO_MARS_LIGHTHOUSE_CRACKED_ICE_SOUTHEAST   = 5,
    MARS_LIGHTHOUSE_STAR_ROOM_TO_MARS_LIGHTHOUSE_DRAGON_FACE_SOUTHEAST   = 6,
    MARS_LIGHTHOUSE_STAR_ROOM_TO_MARS_LIGHTHOUSE_CRACKED_ICE_NORTHWEST_A = 7,
    MARS_LIGHTHOUSE_STAR_ROOM_TO_MARS_LIGHTHOUSE_DRAGON_FACE_NORTHWEST   = 8,
};

// SceneIdMarsLighthouseHall's entrances.
enum
{
    MARS_LIGHTHOUSE_HALL_FROM_MARS_LIGHTHOUSE_AERIE         = 1,
    MARS_LIGHTHOUSE_HALL_FROM_MARS_LIGHTHOUSE_ICE_SHAFT     = 2,
    MARS_LIGHTHOUSE_HALL_FROM_MARS_LIGHTHOUSE_VENUS_LEDGE   = 3,
    MARS_LIGHTHOUSE_HALL_FROM_MARS_LIGHTHOUSE_MERCURY_LEDGE = 4,
    MARS_LIGHTHOUSE_HALL_FROM_MARS_LIGHTHOUSE_MARS_LEDGE    = 5,
    MARS_LIGHTHOUSE_HALL_FROM_MARS_LIGHTHOUSE_JUPITER_LEDGE = 6,
};

// SceneIdMarsLighthouseHall's exits.
enum
{
    MARS_LIGHTHOUSE_HALL_TO_MARS_LIGHTHOUSE_AERIE         = 1,
    MARS_LIGHTHOUSE_HALL_TO_MARS_LIGHTHOUSE_ICE_SHAFT     = 2,
    MARS_LIGHTHOUSE_HALL_TO_MARS_LIGHTHOUSE_VENUS_LEDGE   = 3,
    MARS_LIGHTHOUSE_HALL_TO_MARS_LIGHTHOUSE_MERCURY_LEDGE = 4,
    MARS_LIGHTHOUSE_HALL_TO_MARS_LIGHTHOUSE_MARS_LEDGE    = 5,
    MARS_LIGHTHOUSE_HALL_TO_MARS_LIGHTHOUSE_JUPITER_LEDGE = 6,
};

// SceneIdMarsLighthouseMercuryLedge's entrances.
enum
{
    MARS_LIGHTHOUSE_MERCURY_LEDGE_FROM_MARS_LIGHTHOUSE_HALL          = 1,
    MARS_LIGHTHOUSE_MERCURY_LEDGE_FROM_MARS_LIGHTHOUSE_MERCURY_TOWER = 2,
};

// SceneIdMarsLighthouseMercuryLedge's exits.
enum
{
    MARS_LIGHTHOUSE_MERCURY_LEDGE_TO_MARS_LIGHTHOUSE_HALL          = 1,
    MARS_LIGHTHOUSE_MERCURY_LEDGE_TO_MARS_LIGHTHOUSE_MERCURY_TOWER = 2,
};

// SceneIdMarsLighthouseJupiterLedge's entrances.
enum
{
    MARS_LIGHTHOUSE_JUPITER_LEDGE_FROM_MARS_LIGHTHOUSE_HALL          = 1,
    MARS_LIGHTHOUSE_JUPITER_LEDGE_FROM_MARS_LIGHTHOUSE_JUPITER_TOWER = 2,
};

// SceneIdMarsLighthouseJupiterLedge's exits.
enum
{
    MARS_LIGHTHOUSE_JUPITER_LEDGE_TO_MARS_LIGHTHOUSE_HALL          = 1,
    MARS_LIGHTHOUSE_JUPITER_LEDGE_TO_MARS_LIGHTHOUSE_JUPITER_TOWER = 2,
};

// SceneIdMarsLighthouseMarsLedge's entrances.
enum
{
    MARS_LIGHTHOUSE_MARS_LEDGE_FROM_MARS_LIGHTHOUSE_HALL       = 1,
    MARS_LIGHTHOUSE_MARS_LEDGE_FROM_MARS_LIGHTHOUSE_MARS_TOWER = 2,
};

// SceneIdMarsLighthouseMarsLedge's exits.
enum
{
    MARS_LIGHTHOUSE_MARS_LEDGE_TO_MARS_LIGHTHOUSE_HALL       = 1,
    MARS_LIGHTHOUSE_MARS_LEDGE_TO_MARS_LIGHTHOUSE_MARS_TOWER = 2,
};

// SceneIdMarsLighthouseVenusLedge's entrances.
enum
{
    MARS_LIGHTHOUSE_VENUS_LEDGE_FROM_MARS_LIGHTHOUSE_HALL        = 1,
    MARS_LIGHTHOUSE_VENUS_LEDGE_FROM_MARS_LIGHTHOUSE_VENUS_TOWER = 2,
};

// SceneIdMarsLighthouseVenusLedge's exits.
enum
{
    MARS_LIGHTHOUSE_VENUS_LEDGE_TO_MARS_LIGHTHOUSE_HALL        = 1,
    MARS_LIGHTHOUSE_VENUS_LEDGE_TO_MARS_LIGHTHOUSE_VENUS_TOWER = 2,
};

// SceneIdMarsLighthouseMarsTower's entrances.
enum
{
    MARS_LIGHTHOUSE_MARS_TOWER_FROM_MARS_LIGHTHOUSE_MARS_LEDGE   = 1,
    MARS_LIGHTHOUSE_MARS_TOWER_FROM_MARS_LIGHTHOUSE_BEACON_LEDGE = 4,
};

// SceneIdMarsLighthouseMarsTower's exits.
enum
{
    MARS_LIGHTHOUSE_MARS_TOWER_TO_MARS_LIGHTHOUSE_MARS_LEDGE   = 1,
    MARS_LIGHTHOUSE_MARS_TOWER_TO_MARS_LIGHTHOUSE_BEACON_LEDGE = 4,
};

// SceneIdMarsLighthouseMercuryTower's entrances.
enum
{
    MARS_LIGHTHOUSE_MERCURY_TOWER_FROM_MARS_LIGHTHOUSE_MERCURY_LEDGE = 1,
    MARS_LIGHTHOUSE_MERCURY_TOWER_FROM_MARS_LIGHTHOUSE_BEACON_LEDGE  = 8,
};

// SceneIdMarsLighthouseMercuryTower's exits.
enum
{
    MARS_LIGHTHOUSE_MERCURY_TOWER_TO_MARS_LIGHTHOUSE_MERCURY_LEDGE = 1,
    MARS_LIGHTHOUSE_MERCURY_TOWER_TO_MARS_LIGHTHOUSE_BEACON_LEDGE  = 8,
};

// SceneIdMarsLighthouseJupiterTower's entrances.
enum
{
    MARS_LIGHTHOUSE_JUPITER_TOWER_FROM_MARS_LIGHTHOUSE_JUPITER_LEDGE = 1,
    MARS_LIGHTHOUSE_JUPITER_TOWER_FROM_MARS_LIGHTHOUSE_BEACON_LEDGE  = 15,
};

// SceneIdMarsLighthouseJupiterTower's exits.
enum
{
    MARS_LIGHTHOUSE_JUPITER_TOWER_TO_MARS_LIGHTHOUSE_JUPITER_LEDGE = 1,
    MARS_LIGHTHOUSE_JUPITER_TOWER_TO_MARS_LIGHTHOUSE_BEACON_LEDGE  = 15,
};

// SceneIdMarsLighthouseVenusTower's entrances.
enum
{
    MARS_LIGHTHOUSE_VENUS_TOWER_FROM_MARS_LIGHTHOUSE_VENUS_LEDGE  = 1,
    MARS_LIGHTHOUSE_VENUS_TOWER_FROM_MARS_LIGHTHOUSE_BEACON_LEDGE = 5,
};

// SceneIdMarsLighthouseVenusTower's exits.
enum
{
    MARS_LIGHTHOUSE_VENUS_TOWER_TO_MARS_LIGHTHOUSE_VENUS_LEDGE  = 1,
    MARS_LIGHTHOUSE_VENUS_TOWER_TO_MARS_LIGHTHOUSE_BEACON_LEDGE = 5,
};

// SceneIdMarsLighthouseBeaconLedge's entrances.
enum
{
    MARS_LIGHTHOUSE_BEACON_LEDGE_FROM_MARS_LIGHTHOUSE_VENUS_TOWER   = 1,
    MARS_LIGHTHOUSE_BEACON_LEDGE_FROM_MARS_LIGHTHOUSE_MERCURY_TOWER = 2,
    MARS_LIGHTHOUSE_BEACON_LEDGE_FROM_MARS_LIGHTHOUSE_MARS_TOWER    = 3,
    MARS_LIGHTHOUSE_BEACON_LEDGE_FROM_MARS_LIGHTHOUSE_JUPITER_TOWER = 4,
};

// SceneIdMarsLighthouseBeaconLedge's exits.
enum
{
    MARS_LIGHTHOUSE_BEACON_LEDGE_TO_MARS_LIGHTHOUSE_VENUS_TOWER   = 1,
    MARS_LIGHTHOUSE_BEACON_LEDGE_TO_MARS_LIGHTHOUSE_MERCURY_TOWER = 2,
    MARS_LIGHTHOUSE_BEACON_LEDGE_TO_MARS_LIGHTHOUSE_MARS_TOWER    = 3,
    MARS_LIGHTHOUSE_BEACON_LEDGE_TO_MARS_LIGHTHOUSE_JUPITER_TOWER = 4,
};

// SceneIdMarsLighthouseAerie's entrances.
enum
{
    MARS_LIGHTHOUSE_AERIE_FROM_MARS_LIGHTHOUSE_HALL  = 1,
    MARS_LIGHTHOUSE_AERIE_FROM_MARS_LIGHTHOUSE_AERIE = 3, // At the beacon, from
                                                          // the fallen Doom
                                                          // Dragon: Jenna's
                                                          // parents and Kyle
                                                          // lie dying.
    MARS_LIGHTHOUSE_AERIE_FROM_MERCURY_LIGHTHOUSE_EAST_B =
        5,                                                // Back from Imil once
                                                          // the beacon is lit:
                                                          // the Golden Sun
                                                          // begins to rise.
};

// SceneIdMarsLighthouseAerie's exits.
enum
{
    MARS_LIGHTHOUSE_AERIE_TO_MARS_LIGHTHOUSE_HALL = 1,
    MARS_LIGHTHOUSE_AERIE_TO_MERCURY_LIGHTHOUSE_EAST_A =
        3,                                    // Once the Mars Star
                                              // lights the beacon:
                                              // to Imil, where two
                                              // children hear the
                                              // party's voices.
    MARS_LIGHTHOUSE_AERIE_TO_PROX_HOUSES = 4, // Once the Golden Sun begins to
                                              // rise: to Prox, where the elder
                                              // thanks the party.
};

// SceneIdTreasureIsleEntrance's entrances.
enum
{
    TREASURE_ISLE_ENTRANCE_FROM_WORLD_MAP            = 1,
    TREASURE_ISLE_ENTRANCE_FROM_TREASURE_ISLE_CHESTS = 8,
};

// SceneIdTreasureIsleEntrance's exits.
enum
{
    TREASURE_ISLE_ENTRANCE_TO_WORLD_MAP            = 1,
    TREASURE_ISLE_ENTRANCE_TO_TREASURE_ISLE_CHESTS = 8,
};

// SceneIdTreasureIsleChests's entrances.
enum
{
    TREASURE_ISLE_CHESTS_FROM_TREASURE_ISLE_ENTRANCE         = 1,
    TREASURE_ISLE_CHESTS_FROM_TREASURE_ISLE_SPIKY_ROCKS_EAST = 4,
    TREASURE_ISLE_CHESTS_FROM_TREASURE_ISLE_SPIKY_ROCKS_WEST = 5,
};

// SceneIdTreasureIsleChests's exits.
enum
{
    TREASURE_ISLE_CHESTS_TO_TREASURE_ISLE_ENTRANCE         = 1,
    TREASURE_ISLE_CHESTS_TO_TREASURE_ISLE_SPIKY_ROCKS_EAST = 4,
    TREASURE_ISLE_CHESTS_TO_TREASURE_ISLE_SPIKY_ROCKS_WEST = 5,
};

// SceneIdTreasureIsleSpikyRocks's entrances.
enum
{
    TREASURE_ISLE_SPIKY_ROCKS_FROM_TREASURE_ISLE_CHESTS_EAST = 1,
    TREASURE_ISLE_SPIKY_ROCKS_FROM_TREASURE_ISLE_CHESTS_WEST = 2,
    TREASURE_ISLE_SPIKY_ROCKS_FROM_TREASURE_ISLE_GALE        = 5,
};

// SceneIdTreasureIsleSpikyRocks's exits.
enum
{
    TREASURE_ISLE_SPIKY_ROCKS_TO_TREASURE_ISLE_CHESTS_EAST = 1,
    TREASURE_ISLE_SPIKY_ROCKS_TO_TREASURE_ISLE_CHESTS_WEST = 2,
    TREASURE_ISLE_SPIKY_ROCKS_TO_TREASURE_ISLE_GALE        = 5,
};

// SceneIdTreasureIsleGale's entrances.
enum
{
    TREASURE_ISLE_GALE_FROM_TREASURE_ISLE_SPIKY_ROCKS = 1,
    TREASURE_ISLE_GALE_FROM_TREASURE_ISLE_GUARDIAN    = 6,
};

// SceneIdTreasureIsleGale's exits.
enum
{
    TREASURE_ISLE_GALE_TO_TREASURE_ISLE_SPIKY_ROCKS = 1,
    TREASURE_ISLE_GALE_TO_TREASURE_ISLE_GUARDIAN    = 6,
};

// SceneIdTreasureIsleGuardian's entrances.
enum
{
    TREASURE_ISLE_GUARDIAN_FROM_TREASURE_ISLE_GALE = 1,
};

// SceneIdTreasureIsleGuardian's exits.
enum
{
    TREASURE_ISLE_GUARDIAN_TO_TREASURE_ISLE_GALE = 1,
};

// SceneIdAnemosInnerSanctumGate's entrances.
enum
{
    ANEMOS_INNER_SANCTUM_GATE_FROM_ANEMOS_INNER_SANCTUM_DULLAHAN     = 1,
    ANEMOS_INNER_SANCTUM_GATE_FROM_ANEMOS_INNER_SANCTUM_MIMIC_STONES = 2,
    ANEMOS_INNER_SANCTUM_GATE_FROM_CONTIGO = 99, // Where Teleport from
                                                 // Contigo's circle lands
                                                 // (scContigoTeleportOut).
};

// SceneIdAnemosInnerSanctumGate's exits.
enum
{
    ANEMOS_INNER_SANCTUM_GATE_TO_ANEMOS_INNER_SANCTUM_DULLAHAN     = 1,
    ANEMOS_INNER_SANCTUM_GATE_TO_ANEMOS_INNER_SANCTUM_MIMIC_STONES = 2,
    ANEMOS_INNER_SANCTUM_GATE_TO_CONTIGO                           = 99,
};

// SceneIdAnemosInnerSanctumElevator's entrances.
enum
{
    ANEMOS_INNER_SANCTUM_ELEVATOR_FROM_ANEMOS_INNER_SANCTUM_BOULDER = 4,
    ANEMOS_INNER_SANCTUM_ELEVATOR_FROM_ANEMOS_INNER_SANCTUM_MIMIC_STONES_NORTHWEST =
        6,
    ANEMOS_INNER_SANCTUM_ELEVATOR_FROM_ANEMOS_INNER_SANCTUM_MIMIC_STONES_WEST =
        8,
    ANEMOS_INNER_SANCTUM_ELEVATOR_FROM_ANEMOS_INNER_SANCTUM_MIMIC_STONES_EAST =
        16,
};

// SceneIdAnemosInnerSanctumElevator's exits.
enum
{
    ANEMOS_INNER_SANCTUM_ELEVATOR_TO_ANEMOS_INNER_SANCTUM_BOULDER = 4,
    ANEMOS_INNER_SANCTUM_ELEVATOR_TO_ANEMOS_INNER_SANCTUM_MIMIC_STONES_NORTHWEST =
        6,
    ANEMOS_INNER_SANCTUM_ELEVATOR_TO_ANEMOS_INNER_SANCTUM_MIMIC_STONES_WEST = 8,
    ANEMOS_INNER_SANCTUM_ELEVATOR_TO_ANEMOS_INNER_SANCTUM_MIMIC_STONES_EAST =
        16,
};

// SceneIdAnemosInnerSanctumBoulder's entrances.
enum
{
    ANEMOS_INNER_SANCTUM_BOULDER_FROM_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_SOUTHEAST =
        2,
    ANEMOS_INNER_SANCTUM_BOULDER_FROM_ANEMOS_INNER_SANCTUM_MIMIC_STONES_SOUTHWEST =
        6,
    ANEMOS_INNER_SANCTUM_BOULDER_FROM_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_NORTH =
        7,
    ANEMOS_INNER_SANCTUM_BOULDER_FROM_ANEMOS_INNER_SANCTUM_ELEVATOR = 8,
    ANEMOS_INNER_SANCTUM_BOULDER_FROM_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_NORTHWEST =
        9,
    ANEMOS_INNER_SANCTUM_BOULDER_FROM_ANEMOS_INNER_SANCTUM_MIMIC_STONES_NORTHEAST =
        12,
    ANEMOS_INNER_SANCTUM_BOULDER_FROM_ANEMOS_INNER_SANCTUM_MIMIC_STONES_EAST =
        16,
};

// SceneIdAnemosInnerSanctumBoulder's exits.
enum
{
    ANEMOS_INNER_SANCTUM_BOULDER_TO_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_SOUTHEAST =
        2,
    ANEMOS_INNER_SANCTUM_BOULDER_TO_ANEMOS_INNER_SANCTUM_MIMIC_STONES_SOUTHWEST =
        6,
    ANEMOS_INNER_SANCTUM_BOULDER_TO_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_NORTH =
        7,
    ANEMOS_INNER_SANCTUM_BOULDER_TO_ANEMOS_INNER_SANCTUM_ELEVATOR = 8,
    ANEMOS_INNER_SANCTUM_BOULDER_TO_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_NORTHWEST =
        9,
    ANEMOS_INNER_SANCTUM_BOULDER_TO_ANEMOS_INNER_SANCTUM_MIMIC_STONES_NORTHEAST =
        12,
    ANEMOS_INNER_SANCTUM_BOULDER_TO_ANEMOS_INNER_SANCTUM_MIMIC_STONES_EAST = 16,
};

// SceneIdAnemosInnerSanctumCrackedFloor's entrances.
enum
{
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_FROM_ANEMOS_INNER_SANCTUM_BOULDER_NORTHWEST =
        1,
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_FROM_ANEMOS_INNER_SANCTUM_BOULDER_NORTH =
        2,
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_FROM_ANEMOS_INNER_SANCTUM_DULLAHAN = 5,
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_FROM_ANEMOS_INNER_SANCTUM_MIMIC_STONES_EAST =
        6,
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_FROM_ANEMOS_INNER_SANCTUM_BOULDER_SOUTHEAST =
        7,
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_FROM_ANEMOS_INNER_SANCTUM_MIMIC_STONES_NORTHEAST =
        10,
};

// SceneIdAnemosInnerSanctumCrackedFloor's exits.
enum
{
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_TO_ANEMOS_INNER_SANCTUM_BOULDER_NORTHWEST =
        1,
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_TO_ANEMOS_INNER_SANCTUM_BOULDER_NORTH =
        2,
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_TO_ANEMOS_INNER_SANCTUM_DULLAHAN = 5,
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_TO_ANEMOS_INNER_SANCTUM_MIMIC_STONES_EAST =
        6,
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_TO_ANEMOS_INNER_SANCTUM_BOULDER_SOUTHEAST =
        7,
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_TO_ANEMOS_INNER_SANCTUM_MIMIC_STONES_NORTHEAST =
        10,
    ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_TO_ANEMOS_INNER_SANCTUM_MIMIC_STONES_SOUTHWEST =
        13,
};

// SceneIdAnemosInnerSanctumMimicStones's entrances.
enum
{
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_FROM_ANEMOS_INNER_SANCTUM_ELEVATOR_WEST =
        1,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_FROM_ANEMOS_INNER_SANCTUM_ELEVATOR_NORTHWEST =
        2,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_FROM_ANEMOS_INNER_SANCTUM_BOULDER_EAST =
        3,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_FROM_ANEMOS_INNER_SANCTUM_BOULDER_NORTHEAST =
        4,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_FROM_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_EAST =
        5,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_FROM_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_NORTHEAST =
        6,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_FROM_ANEMOS_INNER_SANCTUM_BOULDER_SOUTHWEST =
        7,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_FROM_ANEMOS_INNER_SANCTUM_ELEVATOR_EAST =
        9,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_FROM_ANEMOS_INNER_SANCTUM_GATE = 10,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_FROM_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_SOUTHWEST =
        12,
};

// SceneIdAnemosInnerSanctumMimicStones's exits.
enum
{
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_TO_ANEMOS_INNER_SANCTUM_ELEVATOR_WEST = 1,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_TO_ANEMOS_INNER_SANCTUM_ELEVATOR_NORTHWEST =
        2,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_TO_ANEMOS_INNER_SANCTUM_BOULDER_EAST = 3,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_TO_ANEMOS_INNER_SANCTUM_BOULDER_NORTHEAST =
        4,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_TO_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_EAST =
        5,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_TO_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_NORTHEAST =
        6,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_TO_ANEMOS_INNER_SANCTUM_BOULDER_SOUTHWEST =
        7,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_TO_ANEMOS_INNER_SANCTUM_ELEVATOR_EAST = 9,
    ANEMOS_INNER_SANCTUM_MIMIC_STONES_TO_ANEMOS_INNER_SANCTUM_GATE = 10,
};

// SceneIdAnemosInnerSanctumDullahan's entrances.
enum
{
    ANEMOS_INNER_SANCTUM_DULLAHAN_FROM_CONTIGO_GEOGLYPH_NORTHEAST         = 1,
    ANEMOS_INNER_SANCTUM_DULLAHAN_FROM_ANEMOS_INNER_SANCTUM_GATE          = 2,
    ANEMOS_INNER_SANCTUM_DULLAHAN_FROM_CONTIGO_GEOGLYPH_NORTH             = 3,
    ANEMOS_INNER_SANCTUM_DULLAHAN_FROM_CONTIGO_GEOGLYPH_SOUTH             = 4,
    ANEMOS_INNER_SANCTUM_DULLAHAN_FROM_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR = 5,
};

// SceneIdAnemosInnerSanctumDullahan's exits.
enum
{
    ANEMOS_INNER_SANCTUM_DULLAHAN_TO_CONTIGO_GEOGLYPH_NORTHEAST         = 1,
    ANEMOS_INNER_SANCTUM_DULLAHAN_TO_ANEMOS_INNER_SANCTUM_GATE          = 2,
    ANEMOS_INNER_SANCTUM_DULLAHAN_TO_CONTIGO_GEOGLYPH_NORTH             = 3,
    ANEMOS_INNER_SANCTUM_DULLAHAN_TO_CONTIGO_GEOGLYPH_SOUTH             = 4,
    ANEMOS_INNER_SANCTUM_DULLAHAN_TO_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR = 5,
};

// SceneIdMercuryLighthouse's entrances: only the ending's view of Imil as the
// Mars beacon is lit (scMercuryLighthouseHearVoices), whose one exit leads back
// to Mars Lighthouse's aerie.
enum
{
    MERCURY_LIGHTHOUSE_FROM_MARS_LIGHTHOUSE_AERIE_EAST_A = 2,
};

// SceneIdMercuryLighthouse's exits.
enum
{
    MERCURY_LIGHTHOUSE_TO_MARS_LIGHTHOUSE_AERIE_EAST_B = 3,
};

#endif
