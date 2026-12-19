#ifndef ALCHEMY_SCENE_EXITS_PROLOGUE_H
#define ALCHEMY_SCENE_EXITS_PROLOGUE_H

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

#endif
