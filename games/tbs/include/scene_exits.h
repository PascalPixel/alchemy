#ifndef ALCHEMY_SCENE_EXITS_H
#define ALCHEMY_SCENE_EXITS_H

// The ways between scenes. A door has one number in its scene, which is both
// its row in the exit table for leaving through it (SCENE_EXIT) and the
// entrance the party arrives at when it comes back through it, so it has one
// name: the scene's, then where the door leads (BILIBIN_INN). Where Camelot
// gave a door's two sides different numbers, or a way goes only one way, the
// entrance is named by where the party arrives from (_FROM_) and the exit by
// where it leads (_TO_). Doors between rooms of one map are named by their
// rooms. The regional entrance and exit numbers live in scene/exits/.

// The entrance a scene's table lists first: gmTakeExit sends the party there
// when an exit has no row of its own, and the debug scene selector starts
// there. Some scenes also name this entrance in their regional headers.
typedef enum DEFAULT_ENTRANCE
{
    ENTRANCE_DEFAULT = 0
} DEFAULT_ENTRANCE;

// SceneIdTitle's entrances and exits.
enum
{
    TITLE_FROM_VALE_PLAZA    = 1,
    TITLE_AFTER_RUN          = 2,
    TITLE_FROM_LEMURIAN_SHIP = 9,
    TITLE_FROM_WORLD_MAP     = 10,
};

// SceneIdFileScreen's entrances and exits.
enum
{
    FILE_SCREEN_FROM_SANCTUM = 1,
    FILE_SCREEN_FROM_TITLE   = 2,
};

// SceneIdBattleArena's entrances and exits.
enum
{
    BATTLE_ARENA_FROM_FILE_SCREEN   = 1,
    BATTLE_ARENA_AFTER_MONSTER_WIN  = 8,
    BATTLE_ARENA_AFTER_MONSTER_LOSS = 9,
    BATTLE_ARENA_AFTER_LINK_WIN     = 10, // or after a linked battle broken off
    BATTLE_ARENA_AFTER_LINK_LOSS    = 11,
};

#endif
