// Sol Sanctum (SceneIdSolSanctumCorridor), a passage that joins two rooms of
// SceneIdSolSanctumReliefs (sol_sanctum_entrance.c).
//
// It places nobody and has no scripts but its two exits, one at each end.
// SOL_SANCTUM_CORRIDOR_SOL_SANCTUM_RELIEFS_WEST leads into the room with the
// chest, and SOL_SANCTUM_CORRIDOR_SOL_SANCTUM_RELIEFS_EAST into the room
// with the stepping stones.
//
// Its setup, scInit (shared/sol_sanctum_rumble.c), is the one
// SceneIdSolSanctumMaze shares. Once Mt. Aleph has erupted
// (FLAG_SOL_SANCTUM_ERUPTED), the passage rumbles and shakes.

#include "field/script.h"
#include "scene/exits/sol_sanctum.h"

static SCENE_ENTRANCE SolSanctumCorridorEntrances[];
static Uint32         SolSanctumCorridorExits[];
static ACTOR_PLACE    SolSanctumCorridorActorPlacements[];
static CUE            SolSanctumCorridorCues[];

const SCENE_ENTRANCE *scGetEntrances(void)
{
    return SolSanctumCorridorEntrances;
}

const SCENE_REGION *scGetExitRegions(void)
{
    return NULL;
}

const Uint32 *scGetExits(void)
{
    return SolSanctumCorridorExits;
}

const ACTOR_PLACE *scGetActorPlacements(void)
{
    return SolSanctumCorridorActorPlacements;
}

// Returns the passage's two exits, its only scripts.
const CUE *scGetCues(void)
{
    return SolSanctumCorridorCues;
}

static SCENE_ENTRANCE SolSanctumCorridorEntrances[] = {
    {ENTRANCE_DEFAULT,
     CONDITION_ALWAYS, 120,
     0, 100,
     FACING_SOUTH, 0,
     -1,
     -1,
     -1,
     -1,
     0},
    {SOL_SANCTUM_CORRIDOR_SOL_SANCTUM_RELIEFS_EAST,
     CONDITION_ALWAYS, 727,
     0, 92,
     FACING_NORTH, 0,
     -1,
     -1,
     -1,
     -1,
     0},
    {SOL_SANCTUM_CORRIDOR_SOL_SANCTUM_RELIEFS_WEST,
     CONDITION_ALWAYS, 56,
     0, 616,
     FACING_SOUTH, 0,
     -1,
     -1,
     -1,
     -1,
     0},
    {SCENE_TABLE_END},
};

static Uint32 SolSanctumCorridorExits[] = {
    SCENE_EXITS(SolSanctumCorridor),
    SCENE_EXIT(SOL_SANCTUM_CORRIDOR_SOL_SANCTUM_RELIEFS_EAST,
               SolSanctumReliefs,
               SOL_SANCTUM_RELIEFS_SOL_SANCTUM_CORRIDOR_EAST),
    SCENE_EXIT(SOL_SANCTUM_CORRIDOR_SOL_SANCTUM_RELIEFS_WEST,
               SolSanctumReliefs,
               SOL_SANCTUM_RELIEFS_SOL_SANCTUM_CORRIDOR_WEST),
    SCENE_EXITS_END,
};

static ACTOR_PLACE SolSanctumCorridorActorPlacements[] = {
    {SCENE_TABLE_END},
};

static CUE SolSanctumCorridorCues[] = {
    {CUE_EXIT,
     1, CONDITION_ALWAYS,
     SOL_SANCTUM_CORRIDOR_SOL_SANCTUM_RELIEFS_EAST},
    {CUE_EXIT,
     2, CONDITION_ALWAYS,
     SOL_SANCTUM_CORRIDOR_SOL_SANCTUM_RELIEFS_WEST},
    {CUE_TABLE_END},
};
