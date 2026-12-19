#ifndef ALCHEMY_SCENE_EXITS_TRIAL_ROAD_H
#define ALCHEMY_SCENE_EXITS_TRIAL_ROAD_H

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

#endif
