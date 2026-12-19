#ifndef ALCHEMY_SCENE_EXITS_MARS_LIGHTHOUSE_H
#define ALCHEMY_SCENE_EXITS_MARS_LIGHTHOUSE_H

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
