#ifndef ALCHEMY_SCENE_EXITS_GABOMBA_H
#define ALCHEMY_SCENE_EXITS_GABOMBA_H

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

#endif
