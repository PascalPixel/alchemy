#ifndef ALCHEMY_SCENE_EXITS_KIBOMBO_H
#define ALCHEMY_SCENE_EXITS_KIBOMBO_H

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

#endif
