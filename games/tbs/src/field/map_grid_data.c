// Map ground: the height curve of each metatile kind, the world map's battle environments and the
// sprite viewer's scale; then the actor scripts the field starts itself, the actor script command
// table and the state value handlers SC_SET, SC_ADD and SC_CMP call.

#include "field/actor_script.h"
#include "field/field.h"
#include "field/map_grid.h"
#include "field/script_operands.h"
#include "graphics/render_placement.h"

// Ground height functions, by TERRAIN_KIND, called with (the remaining samples, x within the
// metatile, y within the metatile).
const TERRAIN_HEIGHT_FN MapGridTerrainHeightFunctions[TERRAIN_KIND_COUNT] = {
    [TERRAIN_FLAT]                     = fdTerrainGetFlatHeight,
    [TERRAIN_SLOPE_X]                  = fdTerrainGetSlopeXHeight,
    [TERRAIN_SLOPE_Y]                  = fdTerrainGetSlopeYHeight,
    [TERRAIN_STEP_SUM_DIAGONAL]        = fdTerrainGetStepSumDiagonalHeight,
    [TERRAIN_STEP_DIFFERENCE_DIAGONAL] = fdTerrainGetStepDifferenceDiagonalHeight,
    [TERRAIN_BEND_SUM_DIAGONAL]        = fdTerrainGetBendSumDiagonalHeight,
    [TERRAIN_BEND_DIFFERENCE_DIAGONAL] = fdTerrainGetBendDifferenceDiagonalHeight,
    [TERRAIN_ROUNDED_SQUARE]           = fdTerrainGetRoundedSquareHeight,
    [TERRAIN_STEP_X]                   = fdTerrainGetStepXHeight,
    [TERRAIN_STEP_Y]                   = fdTerrainGetStepYHeight,
    [TERRAIN_BEND_X]                   = fdTerrainGetBendXHeight,
    [TERRAIN_BEND_Y]                   = fdTerrainGetBendYHeight,
    [TERRAIN_SAMPLE_TABLE]             = fdTerrainGetSampleTableHeight,
    [TERRAIN_SAMPLE_TABLE_MIRRORED]    = fdTerrainGetSampleTableMirroredHeight,
    [TERRAIN_FLAT_B]                   = fdTerrainGetFlatBHeight,
    [TERRAIN_FLAT_C]                   = fdTerrainGetFlatCHeight,
};

#define ENV(name) BATTLE_ENVIRONMENT_##name

// World map battle environments (BATTLE_ENVIRONMENT), indexed by the collision value plus 16 when
// the block word's top bit is set, or plus 32 (whatever that bit) for
// WORLD_MAP_ENCOUNTER_REGION_SNOWFIELD.
// clang-format off
const Uint8 WorldMapBattleEnvironments[48] = {
    // Collision values 0 to 15.
    ENV(NONE), ENV(NONE), ENV(NONE), ENV(NONE),
    ENV(NONE), ENV(GRASSLAND), ENV(SHALLOWS), ENV(GRASSLAND),
    ENV(GRASSLAND), ENV(FOREST), ENV(GRASSLAND), ENV(GRASSLAND),
    ENV(GRASSLAND), ENV(GRASSLAND), ENV(NONE), ENV(NONE),
    // The same, where the block word's top bit is set.
    ENV(NONE), ENV(NONE), ENV(NONE), ENV(NONE),
    ENV(NONE), ENV(BEACH), ENV(SHALLOWS), ENV(GRASSLAND),
    ENV(GRASSLAND), ENV(SNOW_FOREST), ENV(GRASSLAND), ENV(GRASSLAND),
    ENV(GRASSLAND), ENV(GRASSLAND), ENV(NONE), ENV(NONE),
    // The same, in the snowfield.
    ENV(NONE), ENV(NONE), ENV(NONE), ENV(NONE),
    ENV(NONE), ENV(SNOWFIELD), ENV(SNOWFIELD), ENV(SNOWFIELD),
    ENV(SNOWFIELD), ENV(SNOW_FOREST), ENV(SNOWFIELD), ENV(SNOWFIELD),
    ENV(SNOWFIELD), ENV(SNOWFIELD), ENV(NONE), ENV(NONE),
};
#undef ENV
// clang-format on

// The eight compass directions as (x, y) offsets of radius 40. No code in The Broken Seal names it.
const Sint8 WorldMapDirectionOffsets[8][2] = {
    {0,   -40},
    {28,  -28},
    {40,  0  },
    {28,  28 },
    {0,   40 },
    {-28, 28 },
    {-40, 0  },
    {-28, -28},
};

// Two 1.0s (16.16). No code in The Broken Seal names it; The Lost Age's battle effects read its
// copy as a unit scale.
const Uint32 WorldMapUnitScale[2] = {
    toFIXED(1),
    toFIXED(1),
};

// The sprite viewer's (x, y) sprite scale, 1.0 each (16.16), which fdSpriteViewerPlaceRing reads.
const SPR_SCALE SpriteViewerScale    = {{{toFIXED(1), toFIXED(1)}}};

// --------------------------------------------------------------------------
// Actor scripts: the ones the field starts itself, the command table and the state value handlers
// SC_SET, SC_ADD and SC_CMP call.
// --------------------------------------------------------------------------

// The script fdActorCreate gives every new actor: it does nothing and returns to the idle script.
const Sint32    ActorDefaultScript[] = {
    SC_END,
};

// Runs SC_KEY_COUNT every tick; started by fdActorStartKeyCheck. This and the scripts below each
// repeat one command every tick.
const Sint32 ActorKeyCheckScript[] = {
    SC_KEY_COUNT,
    SC_WAIT(1),
    SC_LOOP(SC_FOREVER, SC_TOP),
};

const Sint32 ActorKeysScript[] = {
    SC_KEYS,
    SC_WAIT(1),
    SC_LOOP(SC_FOREVER, SC_TOP),
};

const Sint32 ActorPlayerScript[] = {
    SC_PLAYER,
    SC_WAIT(1),
    SC_LOOP(SC_FOREVER, SC_TOP),
};

const Sint32 ActorWorldMapScript[] = {
    SC_WORLD,
    SC_WAIT(1),
    SC_LOOP(SC_FOREVER, SC_TOP),
};

const Sint32 ActorCameraScript[] = {
    SC_CAMERA,
    SC_WAIT(1),
    SC_LOOP(SC_FOREVER, SC_TOP),
};

const Sint32 ActorApproachWatchedScript[] = {
    SC_APPROACH_WATCHED,
    SC_WAIT(1),
    SC_LOOP(SC_FOREVER, SC_TOP),
};

// The idle script fdActorStartIdle gives an actor.
const Sint32 ActorIdleScript[] = {
    SC_END,
};

// The handler for each script command number; the numbers from SCRIPT_COMMAND_COUNT on act as
// SC_END.
const SCRIPT_COMMAND ActorScriptCommandTable[47] = {
    [SCRIPT_COMMAND_WAIT]             = fdActorScriptWait,
    [SCRIPT_COMMAND_SYNC]             = fdActorScriptWaitForArrival,
    [SCRIPT_COMMAND_POSITION]         = fdActorScriptSetPosAndResetMotion,
    [SCRIPT_COMMAND_MOVE]             = fdActorScriptApplyAbsolutePos,
    [SCRIPT_COMMAND_MOVE_BY]          = fdActorScriptApplyRelativePos,
    [SCRIPT_COMMAND_FACE_WATCHED]     = fdActorScriptStoreAngleToWatchedActor,
    [SCRIPT_COMMAND_MOVE_TO_WATCHED]  = fdActorScriptApplyWatchedActorPos,
    [SCRIPT_COMMAND_MOVE_LOCAL]       = fdActorScriptApplyLocalOffsetPos,
    [SCRIPT_COMMAND_WANDER]           = fdActorWander,
    [SCRIPT_COMMAND_WANDER_HOME]      = fdActorScriptWanderNearHome,
    [SCRIPT_COMMAND_APPROACH_WATCHED] = fdActorApproachWatchedActor,
    [SCRIPT_COMMAND_CAMERA]           = fdCameraFollowLeaderInBounds,
    [SCRIPT_COMMAND_LOOP]             = fdActorScriptRepeatOrJump,
    [SCRIPT_COMMAND_JUMP]             = fdActorScriptJumpToLabel,
    [SCRIPT_COMMAND_IF]               = fdActorScriptJumpIfTrue,
    [SCRIPT_COMMAND_IFNOT]            = fdActorScriptJumpIfFalse,
    [SCRIPT_COMMAND_END]              = fdActorScriptEnd,
    [SCRIPT_COMMAND_FLAG_CHECK]       = fdActorScriptTestFlag,
    [SCRIPT_COMMAND_FLAG_ON]          = fdActorScriptSetFlagAndTest,
    [SCRIPT_COMMAND_FLAG_OFF]         = fdActorScriptClearFlagAndTest,
    [SCRIPT_COMMAND_FLAG_REV]         = fdActorScriptToggleFlagAndTest,
    [SCRIPT_COMMAND_SET]              = fdActorScriptApplyOperandSet,
    [SCRIPT_COMMAND_ADD]              = fdActorScriptApplyOperandAdd,
    [SCRIPT_COMMAND_CMP]              = fdActorScriptApplyOperandCompare,
    [SCRIPT_COMMAND_PLAYER]           = fdActorUpdatePlayerControl,
    [SCRIPT_COMMAND_KEYS]             = fdActorMoveByKeys,
    [SCRIPT_COMMAND_WORLD]            = fdActorMoveOnWorldMap,
    [SCRIPT_COMMAND_RELEASE]          = fdActorScriptRelease,
    [SCRIPT_COMMAND_ANIMATION]        = fdActorScriptSetAnimation,
    [SCRIPT_COMMAND_NOP]              = fdActorScriptNoOperation,
    [SCRIPT_COMMAND_SE]               = fdActorScriptPlaySound,
    [SCRIPT_COMMAND_BASE]             = fdActorScriptSetBase,
    [SCRIPT_COMMAND_HIDE_SPRITES]     = fdActorScriptHideSprites,
    [SCRIPT_COMMAND_SHOW_SPRITE]      = fdActorScriptShowSprite,
    [SCRIPT_COMMAND_CALL]             = fdActorScriptInvokeCallback,
    [SCRIPT_COMMAND_KEY_COUNT]        = fdCheckConfiguredKeysAndCount,
    // SCRIPT_COMMAND_COUNT onwards.
    fdActorScriptEnd,
    fdActorScriptEnd,
    fdActorScriptEnd,
    fdActorScriptEnd,
    fdActorScriptEnd,
    fdActorScriptEnd,
    fdActorScriptEnd,
    fdActorScriptEnd,
    fdActorScriptEnd,
    fdActorScriptEnd,
    fdActorScriptEnd,
};

// The handler for each state value number (ACTOR_SCRIPT_VALUE).
const OPERAND_FUNC ActorScriptOperandHandlerTable[41] = {
    fdActorScriptSetOrCompareScriptAddress,     // 0 SW_SCRIPT
    fdActorScriptSetOrCompareCursor,            // 1 SW_CURSOR
    fdActorScriptSetOrCompareFacing,            // 2, as SW_FACING
    fdActorScriptSetOrCompareFacing,            // 3 SW_FACING
    fdActorScriptSetOrCompareFacing,            // 4, as SW_FACING
    fdActorScriptSetOrCompareX,                 // 5 SW_X
    fdActorScriptSetOrCompareY,                 // 6 SW_Y
    fdActorScriptSetOrCompareZ,                 // 7 SW_Z
    fdActorScriptSetOrCompareRadius,            // 8 SW_RADIUS
    fdActorScriptSetOrCompareScaleX,            // 9 SW_SCALE_X
    fdActorScriptSetOrCompareScaleY,            // 10 SW_SCALE_Y
    fdActorScriptSetOrCompareScaleY,            // 11, as SW_SCALE_Y
    fdActorScriptSetOrCompareVelocityX,         // 12 SW_VELOCITY_X
    fdActorScriptSetOrCompareVelocityY,         // 13 SW_VELOCITY_Y
    fdActorScriptSetOrCompareVelocityZ,         // 14 SW_VELOCITY_Z
    fdActorScriptSetOrCompareSpeedLimit,        // 15 SW_SPEED
    fdActorScriptSetOrCompareAcceleration,      // 16 SW_ACCELERATION
    fdActorScriptSetOrCompareTargetX,           // 17 SW_TARGET_X
    fdActorScriptSetOrCompareTargetY,           // 18 SW_TARGET_Y
    fdActorScriptSetOrCompareTargetZ,           // 19 SW_TARGET_Z
    fdActorScriptSetOrCompareBounce,            // 20 SW_BOUNCE
    fdActorScriptSetOrCompareGravity,           // 21 SW_GRAVITY
    fdActorScriptSetOrCompareTerrainHeight,     // 22 SW_GROUND
    fdActorScriptSetOrCompareSceneWord,         // 23 SW_SCENE_WORD
    fdActorScriptSetOrCompareSprite,            // 24 SW_SPRITE
    fdActorScriptSetOrCompareSpriteStorageKind, // 25 SW_SPRITE_KIND
    fdActorScriptSetOrCompareMotionFlags,       // 26 SW_MOTION
    fdActorScriptSetOrCompareArrivalAxis,       // 27 SW_ARRIVAL
    fdActorScriptSetOrCompareComparisonResult,  // 28 SW_RESULT
    fdActorScriptSetOrCompareSnapToTarget,      // 29 SW_SNAP
    fdActorScriptSetOrCompareCollisionFlags,    // 30 SW_COLLISION
    fdActorScriptSetOrCompareSteeringFlags,     // 31 SW_STEERING
    fdActorScriptSetOrComparePaused,            // 32 SW_PAUSED
    fdActorScriptSetOrCompareRepeatCount,       // 33 SW_REPEAT
    fdActorScriptSetOrCompareWait,              // 34 SW_WAIT
    fdActorScriptSetOrCompareTimer,             // 35 SW_TIMER
    fdActorScriptSetOrCompareUserValue,         // 36 SW_USER_VALUE
    fdActorScriptSetOrCompareWatchedActor,      // 37 SW_WATCHED_ACTOR
    fdActorScriptSetOrCompareUpdateAddress,     // 38 SW_HOOK
    fdActorScriptSetOrCompareSceneCounter,      // 39 SW_SCENE_COUNTER
    fdActorScriptSetOrCompareSceneByte,         // 40 SW_SCENE_BYTE
};
