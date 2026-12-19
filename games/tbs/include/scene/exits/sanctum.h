#ifndef ALCHEMY_SCENE_EXITS_SANCTUM_H
#define ALCHEMY_SCENE_EXITS_SANCTUM_H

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

#endif
