// The Mars Lighthouse's dragon hall, high in the frozen lighthouse, where two
// Flame Dragons sleep in a block of ice below a great dragon's head carved in
// the north wall, with the corridor and the small room that lead to it.
//
// Two torches stand on stands before the frozen dragons, the east one burning.
// Blaze from the burning torch lights the other, which sends two sparkles round
// the hall, each launching a fireball into the ice, which cracks; Burst on the
// crack frees the dragons, which wake and fight. Beaten, they are Agatio and
// Karst, too weak and cold to go on: they ask Felix to light the beacon and
// leave him the Mars Star. Taken up into the Mythril Bag and set in the dragon
// head's face, the star turns the lighthouse back to fire and its ice is gone,
// here and in every room below.

#include "graphics/palette_buffers.h"
#include "scene/flame_throwers.h"
#include "item_ids.h"
#include "field/field_engine.h"
#include "field/script_inline.h"
#include "scene/exits/mars_lighthouse.h"
#include "scene/scene_actors.h"
#include "scene/scene_puzzles.h"
#include "edition.h"
#include "field/field_engine_script.h"
#include "field/sprite.h"
#include "scene/mars_lighthouse_shared.h"
#include "macros.h"
#include "scene/script_check_spheres_overlap.h"
#include "field/actor_script.h"
#include "graphics/glyph.h"
#include "text/msg_ids.h"

#include "field/metatile_target.h"

static Sint32 fdLeaderKnockBack(void);
static void   fdActorLaunchAhead(struct ACTOR *actor);
static void   scFlameThrowersPuff(void);
static void   gmPartyTakeFallDamage(void);
static void   scActorRollAndCrumble(struct ACTOR *actor);
static void   fdLeaderStopIfPending(void);
static void   fdActorSteerByPad(struct ACTOR *actor);

static void   scMarsLighthouseStarRoomBlazeWestTorch(void);
static void   scMarsLighthouseStarRoomEastFireballCracksIce(void);
static void   scMarsLighthouseStarRoomEndBlazeOnWestTorch(void);
static void   scMarsLighthouseStarRoomHoldWarmHand(void);
static void   scMarsLighthouseStarRoomShootFireballs(void);
static void   scMarsLighthouseStarRoomStartBlazeOnEastTorch(void);
static void   scMarsLighthouseStarRoomTakeMarsStar(void);
static void   scMarsLighthouseStarRoomUseMarsStar(void);
static void   scMarsLighthouseStarRoomWakeFlameDragons(void);
static void   scMarsLighthouseStarRoomWestFireballCracksIce(void);

static Sint32 scActorAttach(Sint32      torchId,
                            Sint32      sparkleId,
                            Sint32      fireballId,
                            Sint32      facing,
                            const void *path);
static void   scFlameThrowersStart(Uint16 *targets,
                                   Uint16 *stops,
                                   Sint32  onBlocked,
                                   Sint32  hitCue);

// Felix has taken the Mars Star from the floor by Agatio.
#define FLAG_MARS_STAR_TAKEN            0xa3a
// Agatio and Karst have woken after the battle and asked Felix to light the
// beacon.
#define FLAG_ADEPTS_WOKE                0xa3b
// The east fireball cracked the ice.
#define FLAG_DRAGON_ICE_CRACKED         0xa4a
// Set on coming back from the Flame Dragons' battle.
#define FLAG_FLAME_DRAGONS_BEATEN       0xa4b
// In every edition but the Japanese: the Mars Star was set in the statue once,
// and the lighthouse thawed; set again, it only rises and falls back.
#define FLAG_MARS_STAR_SET              0xa9e
// Both fireballs have reached the ice: Burst can break it.
#define FLAG_BURST_CAN_BREAK_DRAGON_ICE FLAG_SCENE_TEMP(0x33)
// In every edition but the Japanese: the ice is burst, and fireballs still on
// their way no longer crack it.
#define FLAG_DRAGON_ICE_BURST           FLAG_SCENE_TEMP(0x38)

// The room's own ways between its parts: the dragon hall's south end and the
// west doorway of a long corridor lead to each other, and the corridor's east
// doorway to the south end of a small room, whose north doorway leads out. Each
// exit leads to the entrance of the same name.
enum
{
    ENTRANCE_HALL_SOUTH_END = 1,
    ENTRANCE_CORRIDOR_WEST_DOORWAY,
    ENTRANCE_CORRIDOR_EAST_DOORWAY,
    ENTRANCE_SMALL_ROOM_SOUTH_END
};

// The exits, each to the entrance of the same name.
enum
{
    EXIT_TO_CORRIDOR_WEST_DOORWAY = 1,
    EXIT_TO_HALL_SOUTH_END,
    EXIT_TO_SMALL_ROOM_SOUTH_END,
    EXIT_TO_CORRIDOR_EAST_DOORWAY
};

// Raised by Burst once the ice is gone: the dragons wake.
#define DRAGON_WAKE_CUE      20
// The metatiles of the ice the dragons sleep in, which Burst breaks.
#define METATILE_DRAGON_ICE  20
// The metatile before the great dragon head on the north wall, which asks for
// something to be placed in it, and on which the Mars Star is used.
#define METATILE_STATUE_FACE 21

enum
{
    ACTOR_EAST_TORCH    = 8,  // The two torches on stands before the frozen
                              // dragons: the east one burns, the west one is
                              // unlit. Blaze's cast starts at the east one and
                              // hits the west one, which sends out the
                              // sparkles.
    ACTOR_WEST_TORCH    = 9,
    ACTOR_ICE_CRACK     = 10, // The crack the fireballs leave in the ice the
                              // dragons sleep in.
    ACTOR_AGATIO_DRAGON = 11, // The Flame Dragon that was Agatio.
    // The Flame Dragon that was Karst.
    ACTOR_KARST_DRAGON  = 12,
    ACTOR_AGATIO        = 13,
    ACTOR_KARST         = 14,
    ACTOR_AGATIO_LIGHT  = 15, // The lights that rise from the dragons as they
                              // turn back into Adepts.
    ACTOR_KARST_LIGHT   = 16,
    // The sparkles Blaze sends from the west torch round each side of the hall;
    // at the end of its way each launches its fireball, which rolls into the
    // ice and cracks it.
    ACTOR_EAST_SPARKLE  = 17,
    ACTOR_WEST_SPARKLE  = 18,
    ACTOR_EAST_FIREBALL = 19,
    ACTOR_WEST_FIREBALL = 20
};

// A torch's script call: the torches stand without a shadow.
static Sint32 scMarsLighthouseStarRoomSetUpTorch(ACTOR *actor)
{
    fdActorSetSpriteFlags(actor, 0);
    return 0;
}

const SCENE_ENTRANCE *scGetEntrances(void)
{
    return SceneEntrances;
}

const SCENE_REGION *scGetExitRegions(void)
{
    return 0;
}

const Uint32 *scGetExits(void)
{
    return SceneExits;
}

const ACTOR_PLACE *scGetActorPlacements(void)
{
    return ActorPlacements;
}

// Felix casts Blaze at the burning torch on the east stand before the frozen
// dragons, and its jet of flame comes out long and fast. Cast westward from
// beside it, the jet runs through the torch and on across the floor to the
// unlit torch on the west stand, which flashes white and gives off sparks.
//
// The cast sets `blazeLongSpray`, which gives Blaze its long jet in place of
// the short one; every cast clears it again as it starts.
static void scMarsLighthouseStarRoomStartBlazeOnEastTorch(void)
{
    FIELD_STATE *state    = RamHeapSlots->fieldState;

    state->blazeLongSpray = 1;
}

// Blaze's flame reaches the unlit torch on the west stand before the frozen
// dragons, which sends out the two sparkles that launch the fireballs.
static void scMarsLighthouseStarRoomBlazeWestTorch(void)
{
    scMarsLighthouseStarRoomShootFireballs();
}

// Nothing happens when Blaze ends at the west torch; the sparkles and fireballs
// go on alone.
static void scMarsLighthouseStarRoomEndBlazeOnWestTorch(void)
{
}

static void scActorSetupScriptedPart(ACTOR *actor, Sint32 priority);

// Creates one of the dragon hall's effects at a point in the room.
static __inline__ ACTOR *
scMarsLighthouseStarRoomCreateActor(Sint32 kind, Sint32 x, Sint32 y, Sint32 z)
{
    return slImportActorCreate(kind, x, y, z);
}

extern Sint16 SlideOnIceSteerAngles[];

extern Uint32 DebrisScript[];

// Six chips of ice burst from an actor and bounce away: the wind stone's
// sprite, tinted to ice. Each flies off on a random heading at up to 8 pixels a
// tick, and rises at 2 to 6, higher the further round its heading is.
static void   scMarsLighthouseStarRoomScatterIceChips(Sint32 id)
{
    ACTOR *src = fdActorGet(id);
    Sint32 i;

    for (i = 0; i < 6; i++)
    {
        FIXED  x     = src->x.fixed + (slRandom() << 4) - (slRandom() << 4);
        ACTOR *actor = scMarsLighthouseStarRoomCreateActor(
            SPRITE_WIND_STONE,
            x,
            (slRandom() << 3) + src->y.fixed + toFIXED(4),
            src->z.fixed + (slRandom() << 4) - (slRandom() << 4));

        if (actor != NULL)
        {
            Sint32 heading;
            Sint32 speed;
            Sint32 scale;

            heading = slRandom();
            speed   = slRandom();
            scale   = ((Uint32)slRandom() >> 1) + toFIXED(1) / 4;
            fdActorStartScript(actor, DebrisScript);
            fdActorSetSpriteFlags(actor, 0);
            actor->velocityY    = heading * 4 + toFIXED(2);
            actor->velocityZ    = slMulFX(speed * 8, slCos(heading));
            actor->velocityX    = slMulFX(speed * 8, slSin(heading));
            actor->acceleration = 0;
            actor->gravity      = toFIXED(33) / 100;
            actor->scaleX       = scale;
            actor->scaleY       = scale;
            actor->bounce       = toFIXED(1) / 2;
            fdActorSetSpriteColorMode(actor, SPRITE_COLOR_GRB);
        }
    }
}

// The west fireball reaches the ice: a small crack shows, unless the east one
// came first.
static void scMarsLighthouseStarRoomWestFireballCracksIce(void)
{
    ACTOR *actor = fdActorGet(ACTOR_ICE_CRACK);

#if !DRAGON_ICE_CRACK_CHECKS_BURST
    if (fdScriptGetFlag(FLAG_FLAME_DRAGONS_BEATEN) == 0)
    {
#elif !DRAGON_ICE_STAYS_BROKEN
    if (fdScriptGetFlag(FLAG_DRAGON_ICE_BURST) == 0
        || fdScriptGetFlag(FLAG_FLAME_DRAGONS_BEATEN) == 0)
    {
#else
    if (fdScriptGetFlag(FLAG_DRAGON_ICE_BURST) == 0
        && fdScriptGetFlag(FLAG_FLAME_DRAGONS_BEATEN) == 0)
    {
#endif
        fdScriptPlaySound(SE_ICE_CRACK);
        actor->x.fixed = toFIXED(actor->homeX);
        actor->z.fixed = toFIXED(actor->homeZ);
        if (fdScriptGetFlag(FLAG_DRAGON_ICE_CRACKED) == 0)
        {
            actor->scaleX = toFIXED(3) / 5;
            actor->scaleY = toFIXED(3) / 5;
        }
    }
}

// The east fireball reaches the ice: the whole crack shows, and Burst can break
// it.
static void scMarsLighthouseStarRoomEastFireballCracksIce(void)
{
    ACTOR *actor = fdActorGet(ACTOR_ICE_CRACK);

#if !DRAGON_ICE_CRACK_CHECKS_BURST
    if (fdScriptGetFlag(FLAG_FLAME_DRAGONS_BEATEN) == 0)
    {
#elif !DRAGON_ICE_STAYS_BROKEN
    if (fdScriptGetFlag(FLAG_DRAGON_ICE_BURST) == 0
        || fdScriptGetFlag(FLAG_FLAME_DRAGONS_BEATEN) == 0)
    {
#else
    if (fdScriptGetFlag(FLAG_DRAGON_ICE_BURST) == 0
        && fdScriptGetFlag(FLAG_FLAME_DRAGONS_BEATEN) == 0)
    {
#endif
        fdScriptPlaySound(SE_ICE_CRACK);
        fdScriptSetFlag(FLAG_BURST_CAN_BREAK_DRAGON_ICE);
        actor->x.fixed = toFIXED(actor->homeX);
        actor->z.fixed = toFIXED(actor->homeZ);
        actor->scaleX  = toFIXED(1);
        actor->scaleY  = toFIXED(1);
        fdScriptSetFlag(FLAG_DRAGON_ICE_CRACKED);
    }
}

static void scMarsLighthouseStarRoomClearDragonIce(void);

// Felix casts Burst on the cracked ice the Flame Dragons sleep in, metatiles
// (41, 14) to (43, 14): a flash, the ice gone, chips flying, and the dragons
// wake.
static void scMarsLighthouseStarRoomBurstIce(Sint32 phase, Sint32 frame)
{
    if (phase == 1)
    {
        fdScriptPlaySound(SE_FLASH);
        fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_ALL);
        fdPaletteFadeInterpolate(60);
        scMarsLighthouseStarRoomClearDragonIce();
        fdActorSetPos(ACTOR_ICE_CRACK, 0, 0);
#if DRAGON_ICE_CRACK_CHECKS_BURST
        fdScriptSetFlag(FLAG_DRAGON_ICE_BURST);
#endif
        FieldStateWork->raisedCue = DRAGON_WAKE_CUE;
    }
    // From tick 97 to 271, chips burst from the ice every 30 ticks.
    if ((Uint32)(frame - 97) <= 174 && frame % 30 == 0)
        scMarsLighthouseStarRoomScatterIceChips(ACTOR_ICE_CRACK);
    if (frame == 276)
    {
        fdPaletteFadeApplyTarget(RGB_WHITE, PALETTES_ALL);
        fdPaletteFadeInterpolate(20);
    }
}

const CUE *scGetCues(void)
{
    return SceneCues;
}

#include "shared/actor_freeze.c"

static void scMarsLighthouseStarRoomWakeAfterBattle(void);
static void scMarsLighthouseStarRoomCreateMarsStar(Sint32 rise);
static void scMarsLighthouseStarRoomLayDownAdept(Sint32 actor);
static void scFlameThrowersCreate(void);
void        scCrackedTileDropIn(void);
ACTOR *MarsLighthouseStarRoomMarsStar BSS_DATA;

Sint32                                scInit(void)
{
    Sint32 scene    = MainRoutineStateWork.next;
    Sint32 entrance = MainRoutineStateWork.entrance;

    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    MarsLighthouseStarRoomMarsStar = NULL;
    fdScriptSetFlag(FLAG_IN_MARS_LIGHTHOUSE);
    scFlameThrowersCreate();
    scFlameThrowersStart(0, 0, 0, STEP_CUE_FLAME_HIT);
    if (scene == (Sint32)&SceneIdMarsLighthouseStarRoom)
    {
        fdEffectStartBlankOverlay(0);
        if (fdScriptGetFlag(FLAG_MARS_LIGHTHOUSE_THAWED))
        {
            // The ice is gone from the hall.
            fdMapGridCopyMetatileAttributes(65, 65, 9, 21, 38, 24);
            fdMapGridCopyMetatilesLayered(65, 65, 9, 21, 38, 24);
            fdMapGridCopyMetatilesLayered(76, 64, 9, 22, 38, 87);
            fdMapGridCopyMetatilesLayered(76, 64, 9, 22, 102, 23);
        }
        // Through the crack in the floor above: the party lands below it.
        if (entrance
            == MARS_LIGHTHOUSE_STAR_ROOM_FROM_MARS_LIGHTHOUSE_CRACKED_ICE_NORTHWEST_B)
        {
            ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
            FIELD_STATE *state  = RamHeapSlots->fieldState;
            Sint32       column = scFieldGameFlagGetByte(FLAG_BYTE_FALL_COLUMN);
            Sint32       row    = scFieldGameFlagGetByte(FLAG_BYTE_FALL_ROW);
            ACTOR       *other;
            Sint32       x;

            x               = FIELD_METATILE_CENTER(column);
            leader->x.fixed = x;
            leader->z.fixed = FIELD_METATILE_ORIGIN(row) - toFIXED(296);
            other           = state->camera;
            other->x.fixed  = x;
            other->z.fixed  = leader->z.fixed;
            fdMapGridCenterOnFollowedPoint();
            if (!fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION))
                scCrackedTileDropIn();
        }
        if (entrance
                == MARS_LIGHTHOUSE_STAR_ROOM_FROM_MARS_LIGHTHOUSE_DRAGON_FACE_EAST
            || entrance
                   == MARS_LIGHTHOUSE_STAR_ROOM_FROM_MARS_LIGHTHOUSE_DRAGON_FACE_WEST)
        {
            if (!fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION))
                scCrackedTileDropIn();
        }
        if (entrance == ENTRANCE_HALL_SOUTH_END
            || entrance == MARS_LIGHTHOUSE_STAR_ROOM_AFTER_FLAME_DRAGONS_BATTLE)
        {
            if (!fdScriptGetFlag(FLAG_MARS_LIGHTHOUSE_THAWED))
            {
                scFieldActorSetSpritePriority(ACTOR_AGATIO_DRAGON, 3);
                scFieldActorSetSpritePriority(ACTOR_KARST_DRAGON, 3);
                fdActorGetById(ACTOR_KARST_DRAGON)->scaleX = -toFIXED(1);
            }
            if (fdScriptGetFlag(FLAG_FLAME_DRAGONS_BEATEN))
            {
                scMarsLighthouseStarRoomClearDragonIce();
                fdActorSetPos(ACTOR_ICE_CRACK, 0, 0);
            }
            else if (fdScriptGetFlag(FLAG_DRAGON_ICE_CRACKED))
            {
                fdScriptSetFlag(FLAG_BURST_CAN_BREAK_DRAGON_ICE);
            }
            else
            {
                fdActorSetPos(ACTOR_ICE_CRACK, 0, 0);
            }
            if (fdScriptGetFlag(FLAG_ADEPTS_WOKE))
            {
                if (!fdScriptGetFlag(FLAG_MARS_LIGHTHOUSE_THAWED))
                {
                    fdActorSetPos(ACTOR_AGATIO_DRAGON, 0, 0);
                    fdActorSetPos(ACTOR_KARST_DRAGON, 0, 0);
                }
                scMarsLighthouseStarRoomClearDragonIce();
                slSynch(10);
                if (!fdScriptGetFlag(FLAG_MARS_STAR_TAKEN))
                {
                    scMarsLighthouseStarRoomCreateMarsStar(0);
                    if (!fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION))
                    {
                        scMarsLighthouseStarRoomLayDownAdept(ACTOR_AGATIO);
                        scMarsLighthouseStarRoomLayDownAdept(ACTOR_KARST);
                    }
                }
                // With the Adepts lying in the hall, the cells under them take
                // the attributes scMarsLighthouseStarRoomLayDownAdept gives
                // them.
                if (fdActorGetById(ACTOR_AGATIO)->x.fixed > toFIXED(400))
                {
                    fdMapGridCopyMetatileAttributes(39, 22, 2, 1, 43, 13);
                    fdMapGridCopyMetatileAttributes(31, 21, 2, 2, 40, 12);
                }
            }
            else if (entrance
                     == MARS_LIGHTHOUSE_STAR_ROOM_AFTER_FLAME_DRAGONS_BATTLE)
            {
                scMarsLighthouseStarRoomWakeAfterBattle();
            }
        }
    }
    return 0;
}

Sint32 scPrepareMap(void)
{
    if (fdScriptGetFlag(FLAG_MARS_LIGHTHOUSE_THAWED))
        fdMapCopyPalette(MainRoutineStateWork.mapId
                             + MARS_LIGHTHOUSE_THAWED_MAPS,
                         (void *)BG_PLTT);
    if (MainRoutineStateWork.entrance
        == MARS_LIGHTHOUSE_STAR_ROOM_AFTER_FLAME_DRAGONS_BATTLE)
        fdScriptSetFlag(FLAG_FLAME_DRAGONS_BEATEN);
    return 0;
}

// Free of the ice, the Flame Dragons rise and roar, and the battle begins.
static void scMarsLighthouseStarRoomWakeFlameDragons(void)
{
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    scMarsLighthouseStarRoomClearDragonIce();
    fdScriptPlaySound(MUS_SILENCE);
    scFieldScriptWait(40);
    fdActorGet(MainRoutineStateWork.leaderActorId)->steeringFlags &=
        ~ACTOR_FACES_MOTION;
    fdActorSetAttachedEffect(MainRoutineStateWork.leaderActorId,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 1.6);
    fdActorSetDestinationOffset(MainRoutineStateWork.leaderActorId, 0, 8);
    scFieldActorJump(MainRoutineStateWork.leaderActorId, 4, 10);
    fdActorSetDestinationOffset(MainRoutineStateWork.leaderActorId, 0, 16);
    scFieldActorJump(MainRoutineStateWork.leaderActorId, 6, 20);
    fdScriptPlaySound(MUS_BATTLE_WITH_FLAME_DRAGON);
    fdActorSetAnimation(ACTOR_AGATIO_DRAGON, 2);
    fdActorSetAnimation(ACTOR_KARST_DRAGON, 2);
    scFieldScriptWait(24);
    fdActorSetPos(ACTOR_AGATIO_DRAGON, 696, 232);
    fdActorSetPos(ACTOR_KARST_DRAGON, 664, 232);
    fdActorSetAnimation(ACTOR_AGATIO_DRAGON, 3);
    fdActorSetAnimation(ACTOR_KARST_DRAGON, 3);
    fdScriptPlaySound(SE_TREMOR);
    fdMapGridSetShake(2, 4, 1);
    scFieldScriptWait(20);
    fdScriptPlaySound(SOUND_FADE_OUT_ACTION_SE);
    fdMapGridSetShake(1, 2, 1);
    scFieldScriptWait(20);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    scFieldScriptWait(20);
    fdScriptPlaySound(SE_BOSS_ROAR);
    fdActorSetAnimation(ACTOR_AGATIO_DRAGON, 4);
    fdActorSetAnimation(ACTOR_KARST_DRAGON, 4);
    scFieldScriptWait(60);
    MainRoutineStateWork.battleType = BATTLE_TYPE_NO_ESCAPE;
    scFieldScriptSetAfterBattleDestination(
        (Sint32)&SceneIdMarsLighthouseStarRoom,
        MARS_LIGHTHOUSE_STAR_ROOM_AFTER_FLAME_DRAGONS_BATTLE);
    MainRoutineStateWork.battleBg = RESOURCE_BEAST_WALL_BACKDROP;
    fdRequestBattleFromEncounterTable(ENCOUNTER_ZONE_SCRIPTED, 0);
}

static Sint32 MarsLighthouseStarRoomLightRiseScript[];
static Sint32 MarsLighthouseStarRoomLightSinkScript[];
static Sint32 MarsLighthouseStarRoomAgatioDragonShrinkScript[];
static Sint32 MarsLighthouseStarRoomKarstDragonShrinkScript[];

// After the battle the dragons shrink into two lights that sink to the floor,
// and Agatio and Karst lie there: lost in the frozen lighthouse, its eye took
// their will, and they ask Felix to light the beacon with the Mars Star.
static void   scMarsLighthouseStarRoomWakeAfterBattle(void)
{
    Sint32 answer;
    ACTOR *dragon, *agatioLight, *karstLight;

    dragon      = fdActorGet(ACTOR_AGATIO_DRAGON);
    agatioLight = fdActorGet(ACTOR_AGATIO_LIGHT);
    karstLight  = fdActorGet(ACTOR_KARST_LIGHT);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    scMarsLighthouseStarRoomClearDragonIce();
    fdActorSetSpriteFlags(fdActorGet(ACTOR_AGATIO), 0);
    fdActorSetSpriteFlags(fdActorGet(ACTOR_KARST), 0);
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_AGATIO_LIGHT),
                               SPRITE_COLOR_WHITE);
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_KARST_LIGHT),
                               SPRITE_COLOR_WHITE);
    slSynch(1);
    scFieldActorSetPosAndResetMotion(
        dragon, dragon->x.fixed, 0, dragon->z.fixed - toFIXED(8));
    agatioLight->motionFlags = 0;
    agatioLight->scaleX      = toFIXED(1) / 4;
    agatioLight->scaleY      = toFIXED(1) / 4;
    karstLight->motionFlags  = 0;
    karstLight->scaleX       = toFIXED(1) / 4;
    karstLight->scaleY       = toFIXED(1) / 4;
    fdCameraMoveTo(680, CAMERA_KEEP, 228, 0);
    fdActorSetPos(MainRoutineStateWork.leaderActorId, 680, 264);
    slSynch(1);
    fdMapGridCenterOnFollowedPoint();
    slSynch(1);
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    fdScriptPlaySound(SOUND_FADE_OUT_BGM);
    scFieldScriptWait(20);
    fdScriptPlaySound(SE_LIGHT_APPEAR);
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_AGATIO_DRAGON),
                               SPRITE_COLOR_WHITE);
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_KARST_DRAGON),
                               SPRITE_COLOR_WHITE);
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_AGATIO), SPRITE_COLOR_WHITE);
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_KARST), SPRITE_COLOR_WHITE);
    scFieldScriptWait(20);
    fdScriptPlaySound(SE_WARP);
    fdActorPlaceOnActor(ACTOR_AGATIO_LIGHT, ACTOR_AGATIO_DRAGON);
    fdActorPlaceOnActor(ACTOR_KARST_LIGHT, ACTOR_KARST_DRAGON);
    slSynch(1);
    fdActorSetScript(ACTOR_AGATIO_DRAGON,
                     (Sint32)&MarsLighthouseStarRoomAgatioDragonShrinkScript);
    fdActorSetScript(ACTOR_KARST_DRAGON,
                     (Sint32)&MarsLighthouseStarRoomKarstDragonShrinkScript);
    fdActorSetScript(ACTOR_AGATIO_LIGHT,
                     (Sint32)&MarsLighthouseStarRoomLightRiseScript);
    fdActorRunScriptAndWait(ACTOR_KARST_LIGHT,
                            MarsLighthouseStarRoomLightRiseScript);
    scMarsLighthouseStarRoomLayDownAdept(ACTOR_AGATIO);
    scMarsLighthouseStarRoomLayDownAdept(ACTOR_KARST);
    fdActorSetScript(ACTOR_AGATIO_LIGHT,
                     (Sint32)&MarsLighthouseStarRoomLightSinkScript);
    fdActorRunScriptAndWait(ACTOR_KARST_LIGHT,
                            MarsLighthouseStarRoomLightSinkScript);
    scFieldScriptWait(10);
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_AGATIO), SPRITE_COLOR_NORMAL);
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_KARST), SPRITE_COLOR_NORMAL);
    scFieldScriptWait(80);
    fdActorRunRepeatedMotion(ACTOR_AGATIO, 2);
    fdActorSetAnimation(ACTOR_AGATIO, 5);
    scFieldScriptWait(20);
    scFieldScriptSetMessageId((Sint32)MsgMarsLighthouseStarRoomWhyWhyAmILying);
    // "Why... Why am I lying here?"
    scFieldScriptShowMessageThenWait(ACTOR_AGATIO, 0, 80);
    fdActorRunRepeatedMotion(ACTOR_AGATIO, 1);
    scFieldScriptWait(20);
    fdScriptPlaySound(MUS_KARST_AND_AGATIO);
    // "Wait, I think I remember... We were going to light the beacon..."
    scFieldScriptShowMessageThenWait(ACTOR_AGATIO, 0, 20);
    fdActorRunRepeatedMotion(ACTOR_KARST, 1);
    fdActorSetAnimation(ACTOR_KARST, 5);
    scFieldScriptWait(20);
    // "But the lighthouse was frozen. We wandered lost inside, trying to..."
    scFieldScriptShowMessageThenWait(ACTOR_KARST, 0, 20);
    // "We must hurry... If we delay, Prox is destroyed."
    fdScriptShowMessage(ACTOR_KARST, 0);
    fdActorRunRepeatedMotion(ACTOR_AGATIO, 2);
    fdActorSetAnimation(ACTOR_AGATIO, 6);
    // "It's no use... I'm absolutely drained... I can't even stand."
    fdScriptShowMessage(ACTOR_AGATIO, 0);
    fdActorSetAnimation(ACTOR_KARST, 6);
    // "And the cold... Why am I so cold? We of the Fire Clan are meant to..."
    scFieldScriptShowMessageThenWait(ACTOR_KARST, 0, 20);
    fdActorShowEmote(ACTOR_AGATIO, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 40);
    // "I feel the cold too, Karst... I... I'm afraid we're going to die up..."
    fdScriptShowMessage(ACTOR_AGATIO, 0);
    scFieldActorShowEmote(ACTOR_KARST, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 20);
    // "I can feel it now... The long, dark sleep creeping into my soul..."
    fdScriptShowMessage(ACTOR_KARST, 0);
    fdActorShowEmote(ACTOR_AGATIO, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    // "Wait... I think I remember..."
    scFieldScriptShowMessageThenWait(ACTOR_AGATIO, 0, 20);
    // "The eye... It told us that we lack the will to go any farther."
    fdScriptShowMessage(ACTOR_AGATIO, 0);
    fdActorSetAnimation(ACTOR_KARST, 7);
    // "The eye... I remember now... I felt its gaze pierce me to the core..."
    fdScriptShowMessage(ACTOR_KARST, 0);
    // "That's right... And I remember fighting against Felix..."
    fdScriptShowMessage(ACTOR_AGATIO, 0);
    // "I do, too... Was it a dream? An illusion?"
    scFieldScriptShowMessageThenWait(ACTOR_KARST, 0, 40);
    fdActorShowEmote(ACTOR_AGATIO, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 20);
    // "Felix? Is that you?"
    fdScriptOpenMessage(ACTOR_AGATIO, 0);
    answer = scFieldScriptAskYesNoWithActorAnimation(
        MainRoutineStateWork.leaderActorId, 0);
    if (answer == 0)
    {
        fdActorWaitForAnimationChange(MainRoutineStateWork.leaderActorId);
        fdActorSetAnimation(ACTOR_AGATIO, 7);
        // Yes: "Amazing... Then our luck hasn't entirely run out yet..."
        fdScriptShowMessage(ACTOR_AGATIO, 0);
        FieldStateWork->msg++;
    }
    else
    {
        FieldStateWork->msg++;
        fdActorWaitForAnimationChange(MainRoutineStateWork.leaderActorId);
        fdActorSetAnimation(ACTOR_AGATIO, 6);
        // No: "How can you play games with us like this?"
        fdScriptShowMessage(ACTOR_AGATIO, 0);
    }
    scFieldScriptWait(40);
    // "Felix, you must complete our quest... Please... You have to light the
    // beacon..."
    fdScriptShowMessage(ACTOR_AGATIO, 0);
    scFieldActorStartRepeatedMotion(ACTOR_KARST, 2);
    // "We can't even stand... We're in no condition to go on. Light the beacon
    // for us... Please."
    fdScriptShowMessage(ACTOR_KARST, 0);
    // "You'll need the Mars Star. Go on... Take it."
    fdScriptShowMessage(ACTOR_AGATIO, 0);
    scMarsLighthouseStarRoomCreateMarsStar(1);
    // "Please hurry... If I can just see the light of the beacon, I'll know
    // that I haven't died..."
    fdScriptShowMessage(ACTOR_KARST, 0);
    fdActorSetAnimationAndWait(ACTOR_AGATIO, 7);
    // "We're counting on you..."
    fdScriptShowMessage(ACTOR_AGATIO, 0);
    fdActorSetAnimation(ACTOR_AGATIO, 10);
    fdActorSetAnimation(ACTOR_KARST, 9);
    fdScriptSetFlag(FLAG_ADEPTS_WOKE);
    gmPlayMusic();
    fdScriptEnd();
}

// The Mars Star's update: drawn at the leader's sprite priority.
static void scMarsLighthouseStarRoomDrawStarWithLeader(ACTOR *actor)
{
    ACTOR *leader = fdActorGet(MainRoutineStateWork.leaderActorId);

    actor->sprite->image.priority = leader->sprite->image.priority;
}

// Loads the Mars Star's item icon into the sprite's tiles, for an actor that
// shows the star.
static __inline__ void scMarsLighthouseStarRoomLoadMarsStarIcon(SPR *sprite)
{
    ICON_TRANSFER *glyph =
        slHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER, sizeof(ICON_TRANSFER));

    gmItemLoadIcon(ITEM_MARS_STAR);
    mnVRAMLoad(sprite->slot, ICON_TILE_BYTES, glyph->tiles);
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
}

// The Mars Star as an actor on the floor by Agatio, rising first when asked.
static void scMarsLighthouseStarRoomCreateMarsStar(Sint32 rise)
{
    ACTOR        **slot = &MarsLighthouseStarRoomMarsStar;
    ICON_TRANSFER *glyph;
    ACTOR         *actor;
    SPR           *sprite;
    Uint8          clear = 0;

    actor =
        scFieldActorCreate(SPRITE_UNSEEN_MARKER, toFIXED(702), 0, toFIXED(224));
    *slot = actor;
    if (actor == NULL)
        return;
    sprite                   = actor->sprite;
    sprite->image.fullColor  = 0;
    sprite->image.palette    = 0;
    sprite->image.priority   = 1;
    actor->motionFlags       = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    actor->retainSpriteCache = ACTOR_KEEP_SPRITE_VRAM;
    actor->update            = scMarsLighthouseStarRoomDrawStarWithLeader;
    sprite->flags            = clear;
    sprite->count            = clear;
    glyph = slHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER, sizeof(ICON_TRANSFER));
    gmItemLoadIcon(ITEM_MARS_STAR);
    mnVRAMLoad(sprite->slot, ICON_TILE_BYTES, glyph->tiles);
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
    if (rise)
    {
        slSynch(1);
        (*slot)->velocityY = toFIXED(5) / 2;
        slSynch(4);
        fdScriptPlaySound(SE_CLICK);
        slSynch(8);
        fdScriptPlaySound(SE_CLICK);
    }
}

// Felix talks to Karst, lying on the floor of the dragon hall where her dragon
// fell: "Your hand...so warm... People have such warm hands..."
static void scMarsLighthouseStarRoomHoldWarmHand(void)
{
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdActorSetAnimation(ACTOR_KARST, 5);
    scFieldScriptSetMessageId(
        (Sint32)MsgMarsLighthouseStarRoomYourHandSoWarmPeople);
    // "Your hand...so warm... People have such warm hands... I had
    // forgotten..."
    fdScriptShowMessage(ACTOR_KARST, 0);
    fdActorSetAnimation(ACTOR_KARST, 9);
    fdScriptEnd();
}

// Felix talks to Agatio, lying on the floor of the dragon hall: "It's too late
// for us now... Hurry, light the beacon." The first time, the Mars Star flies
// up from the floor to Felix and goes into the Mythril Bag, and the view turns
// to the great dragon head on the north wall, which glows and speaks: "You who
// hold the star, open your heart..."
static void scMarsLighthouseStarRoomTakeMarsStar(void)
{
    ACTOR  *leader;
    ACTOR  *actor;
    Sint32  i;
    Uint16 *color = (Uint16 *)&CENTERED_TEXT_COLOR;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorSetAnimation(ACTOR_AGATIO, 5);
    fdScriptSetMessageId((Sint32)MsgMarsLighthouseStarRoomItsTooLateForUs);
    // "It's too late for us now... Hurry, light the beacon."
    fdScriptShowMessage(ACTOR_AGATIO, 0);
    fdActorSetAnimation(ACTOR_AGATIO, 10);
    if (!fdScriptGetFlag(FLAG_MARS_STAR_TAKEN))
    {
        leader = fdActorGet(MainRoutineStateWork.leaderActorId);
        fdActorFaceDirectionAndWait(MainRoutineStateWork.leaderActorId,
                                    FACING_SOUTH);
        fdActorSetAnimation(MainRoutineStateWork.leaderActorId,
                            ANIM_LEADER_ARMS_RAISED);
        actor               = MarsLighthouseStarRoomMarsStar;
        actor->motionFlags  = 0;
        actor->speedLimit   = toFIXED(4);
        actor->acceleration = toFIXED(2);
        scFieldActorSetMoveTargetFX(actor,
                                    leader->x.fixed,
                                    leader->y.fixed + toFIXED(32),
                                    leader->z.fixed);
        scFieldActorWaitForMove(MarsLighthouseStarRoomMarsStar);
        fdScriptPlaySound(MUS_TREASURE_FOUND);
        gmPartyInventoryRemove(ITEM_MYTHRIL_BAG);
        gmInventoryAddItem(FELIX, ITEM_MYTHRIL_BAG_MARS_STAR);
        // "Felix got the Mars Star!"
        mnMessageShowCentered((Sint32)MsgMarsLighthouseStarRoomFelixGotMarsStar,
                              1);
        for (i = 0; i < INVENTORY_SLOTS; i++)
        {
            if ((gmUnitGet(FELIX)->inventory[i] & INVENTORY_ITEM_ID_MASK)
                == ITEM_MYTHRIL_BAG_MARS_STAR)
            {
                gmInventoryEquip(FELIX, i);
                break;
            }
        }
        fdActorSetAnimation(MainRoutineStateWork.leaderActorId, ANIM_STAND);
        fdScriptSetFlag(FLAG_MARS_STAR_TAKEN);
        scFieldActorSetPosAndResetMotion(
            MarsLighthouseStarRoomMarsStar, 0, 0, 0);
        slSynch(1);
        fdActorRelease(MarsLighthouseStarRoomMarsStar);
        slSynch(1);
        fdCameraSetSpeed(4.8);
        fdCameraMoveTo(680, CAMERA_KEEP, 146, 1);
        fdCameraWaitForArrival();
        fdPaletteFadeApplySource(PALETTE_TINT_NONE, PALETTES_ALL);
        fdPaletteFadeApplyTarget(PALETTE_TINT_WARM, PALETTES_ALL);
        fdPaletteFadeInterpolate(20);
        slSynch(20);
        *color = RGB_WHITE;
        slSynch(1);
        mnFieldMessageShowCentered(
            (Sint32)MsgMarsLighthouseStarRoomYouWhoHoldStarOpen, 0, 0);
        fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_ALL);
        fdPaletteFadeInterpolate(20);
        slSynch(20);
    }
    fdScriptEnd();
}

// The block of ice the dragons slept in is gone from the floor.
static void scMarsLighthouseStarRoomClearDragonIce(void)
{
    fdMapGridCopyMetatilesTo(46, 68, 40, 73, 5, 6);
    fdMapGridCopyMetatileAttributes(104, 9, 5, 6, 40, 9);
}

// Agatio or Karst lies on the floor where the dragon fell.
static void scMarsLighthouseStarRoomLayDownAdept(Sint32 id)
{
    ACTOR *actor = fdActorGet(id);

    fdActorSetSpriteFlags(fdActorGet(id), 0);
    scFieldActorSetSpritePriority(id, 3);
    actor->motionFlags     = 0;
    actor->priorityFlags  |= ACTOR_PRIORITY_UNDERFOOT;
    actor->collisionFlags  = 0;
    if (id == ACTOR_AGATIO)
    {
        fdActorSetPos(ACTOR_AGATIO, 700, 224);
        fdActorSetAnimation(ACTOR_AGATIO, 10);
        fdMapGridCopyMetatileAttributes(39, 22, 2, 1, 43, 13);
    }
    else
    {
        fdActorSetPos(ACTOR_KARST, 660, 216);
        fdActorSetAnimation(ACTOR_KARST, 9);
        fdMapGridCopyMetatileAttributes(31, 21, 2, 2, 40, 12);
    }
}

// Felix examines the great dragon head on the north wall of the dragon hall,
// metatile (42, 8): "There's a space for you to place something." Then the
// field menu opens, for the party to choose what to place.
static void scMarsLighthouseStarRoomExamineStatue(void)
{
    FIELD_STATE *state = RamHeapSlots->fieldState;

    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    // "There's a space for you to place something."
    mnMessageShowCentered((Sint32)MsgMarsLighthouseStarRoomTheresSpace, 1);
    state->fieldMenu = 1;
    fdScriptEnd();
}

static void scMarsLighthouseStarRoomSpawnRisingSparks(void);

#if !MARS_STAR_REUSE_SHORT_SCENE

// Felix uses the Mars Star on the great dragon head on the north wall of the
// dragon hall and sets it in the head's face: the room shakes, sparks rise, the
// ice melts into lava and the lighthouse turns back to fire; the star falls
// back out.
static void scMarsLighthouseStarRoomUseMarsStar(void)
{
    ACTOR       **slot;
    ACTOR        *actor;
    SPR          *sprite;
    PALETTE_FADE *fade;

    fade = RamHeapSlots->paletteFade;
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    // "Felix used the Mars Star!"
    mnMessageShowCentered((Sint32)MsgMarsLighthouseStarRoomFelixUsedMarsStar,
                          1);
    fdScriptPlaySound(SOUND_FADE_OUT_BGM);
    slSynch(1);
    fdScriptPlaySound(SE_GEM_SET);
    slot  = &MarsLighthouseStarRoomMarsStar;
    actor = scFieldActorCreate(
        SPRITE_UNSEEN_MARKER, toFIXED(680), toFIXED(8), toFIXED(147));
    *slot = actor;
    if (actor != 0)
    {
        sprite                    = actor->sprite;
        sprite->flags             = 0;
        sprite->image.fullColor   = 0;
        sprite->image.palette     = 0;
        sprite->image.priority    = 2;
        actor->motionFlags        = 0;
        actor->retainSpriteCache  = ACTOR_KEEP_SPRITE_VRAM;
        sprite->count             = 0;
        actor->priorityFlags     |= ACTOR_PRIORITY_UNDERFOOT;
        scMarsLighthouseStarRoomLoadMarsStarIcon(sprite);
    }
    scFieldScriptWait(20);
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 0.8);
    fdActorWalkToAndWait(MainRoutineStateWork.leaderActorId, 680, 186);
    fdActorFaceDirection(MainRoutineStateWork.leaderActorId, FACING_NORTH, 40);
    fdScriptPlaySound(MUS_SILENCE);
    fdScriptPlaySound(SE_RUMBLE);
    fdMapGridSetShake(2, 2, 1);
    scFieldScriptWait(20);
    fdActorSetAttachedEffect(MainRoutineStateWork.leaderActorId,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    fdMapGridSetShake(1, 1, 1);
    scFieldScriptWait(20);
    fdPaletteFadeApplySource(PALETTE_TINT_NONE, PALETTES_ALL);
    fdPaletteFadeApplyTarget(PALETTE_TINT_RED, PALETTES_ALL);
    fdPaletteFadeInterpolate(80);
    scFieldScriptWait(80);
    slSetTickEvent(scMarsLighthouseStarRoomSpawnRisingSparks, EVENT_PASS_TICK);
    fdCameraSetSpeed(4.8);
    fdCameraMoveTo(680, CAMERA_KEEP, 480, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(80);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdScriptPlaySound(SOUND_FADE_OUT_ACTION_SE);
    fdPaletteFadeApplyTarget(RGB_WHITE, PALETTES_ALL);
    fdPaletteFadeInterpolate(80);
    slSynch(60);
    scFieldCloseEvent(scMarsLighthouseStarRoomSpawnRisingSparks);
    slSynch(20);
    fdMapGridSetShake(0, 0, 0);
    scFieldScriptWait(20);
    fdMapGridCopyMetatileAttributes(65, 65, 9, 21, 38, 24);
    fdMapGridCopyMetatilesLayered(65, 65, 9, 21, 38, 24);
    fdMapGridCopyMetatilesLayered(76, 64, 9, 22, 38, 87);
    fdMapGridCopyMetatilesLayered(76, 64, 9, 22, 102, 23);
    fdMapCopyPalette(MainRoutineStateWork.mapId + MARS_LIGHTHOUSE_THAWED_MAPS,
                     fade);
    fade->palette[0] = RGB(0, 0, 0); // the backdrop
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_ALL);
    fdPaletteFadeInterpolate(120);
    slSynch(160);
    fdCameraMoveTo(680, CAMERA_KEEP, 186, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(40);
    actor = *slot;
    if (actor != 0)
    {
        actor->motionFlags  = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
        actor->velocityY    = toFIXED(2);
        actor->speedLimit   = toFIXED(2);
        actor->acceleration = toFIXED(1);
        scFieldActorSetMoveTarget(actor, 672, 0, 160);
        scFieldActorWaitForMove(*slot);
        fdScriptPlaySound(SE_CLICK);
        actor               = *slot;
        actor->acceleration = toFIXED(1) / 2;
        actor->velocityY    = toFIXED(4);
        actor->speedLimit   = toFIXED(1);
        scFieldActorSetMoveTarget(actor, 664, 0, 158);
        scFieldActorWaitForMove(*slot);
    }
    scFieldScriptWait(20);
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 1.6);
    fdActorGet(MainRoutineStateWork.leaderActorId)->steeringFlags &=
        ~ACTOR_FACES_MOTION;
    fdActorWalkToAndWait(MainRoutineStateWork.leaderActorId, 670, 170);
    scFieldScriptWait(1);
    fdActorGet(MainRoutineStateWork.leaderActorId)->steeringFlags |=
        ACTOR_FACES_MOTION;
    actor = *slot;
    if (actor != 0)
        fdActorRelease(actor);
    fdActorGet(MainRoutineStateWork.leaderActorId)->steeringFlags &=
        ~ACTOR_FACES_MOTION;
    fdActorWalkToAndWait(MainRoutineStateWork.leaderActorId, 680, 186);
    scFieldScriptWait(1);
    fdActorGet(MainRoutineStateWork.leaderActorId)->steeringFlags |=
        ACTOR_FACES_MOTION;
    gmPlayMusic();
    fdScriptSetFlag(FLAG_MARS_LIGHTHOUSE_THAWED);
    MainRoutineStateWork.battleBg = RESOURCE_DRAGON_HALL_A_BACKDROP;
    fdScriptEnd();
}

#else

// Felix uses the Mars Star on the great dragon head on the north wall of the
// dragon hall and sets it in the head's face: the room shakes, sparks rise, the
// ice melts into lava and the lighthouse turns back to fire; the star falls
// back out. Used again once the lighthouse has thawed, the star only falls back
// out while Felix wonders.
static void scMarsLighthouseStarRoomUseMarsStar(void)
{
    ACTOR **slot, **placedStarSlot;
    ACTOR  *actor, *placedStar;
    SPR    *sprite, *placedStarSprite;
    Uint16 *palette;

    if (fdScriptGetFlag(FLAG_MARS_STAR_SET))
    {
        fdScriptStart();
        scFieldScriptEndLastingPsynergy(0);
        // "Felix used the Mars Star!"
        mnMessageShowCentered(
            (Sint32)MsgMarsLighthouseStarRoomFelixUsedMarsStar, 1);
        fdScriptPlaySound(SOUND_FADE_OUT_BGM);
        slSynch(1);
        fdScriptPlaySound(SE_GEM_SET);
        slot  = &MarsLighthouseStarRoomMarsStar;
        actor = (ACTOR *)scFieldActorCreate(
            SPRITE_UNSEEN_MARKER, toFIXED(680), toFIXED(8), toFIXED(147));
        *slot = actor;
        if (actor != 0)
        {
            sprite                    = actor->sprite;
            sprite->flags             = 0;
            sprite->image.fullColor   = 0;
            sprite->image.palette     = 0;
            sprite->image.priority    = 2;
            actor->motionFlags        = 0;
            actor->retainSpriteCache  = ACTOR_KEEP_SPRITE_VRAM;
            sprite->count             = 0;
            actor->priorityFlags     |= ACTOR_PRIORITY_UNDERFOOT;
            scMarsLighthouseStarRoomLoadMarsStarIcon(sprite);
        }
        scFieldScriptWait(20);
        fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 0.8);
        fdActorWalkToAndWait(MainRoutineStateWork.leaderActorId, 680, 186);
        fdActorFaceDirection(
            MainRoutineStateWork.leaderActorId, FACING_NORTH, 80);
        fdActorShowEmote(MainRoutineStateWork.leaderActorId,
                         EMOTE_IN_FRONT | EMOTE_QUESTION,
                         40);
        actor = *slot;
        if (actor != 0)
        {
            actor->motionFlags  = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
            actor->velocityY    = toFIXED(2);
            actor->speedLimit   = toFIXED(2);
            actor->acceleration = toFIXED(1);
            scFieldActorSetMoveTarget(actor, 672, 0, 160);
            scFieldActorWaitForMove(*slot);
            fdScriptPlaySound(SE_CLICK);
            actor               = *slot;
            actor->acceleration = toFIXED(1) / 2;
            actor->velocityY    = toFIXED(4);
            actor->speedLimit   = toFIXED(1);
            scFieldActorSetMoveTarget(actor, 664, 0, 158);
            scFieldActorWaitForMove(*slot);
        }
        scFieldScriptWait(20);
        fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 1.6);
        fdActorGet(MainRoutineStateWork.leaderActorId)->steeringFlags &=
            ~ACTOR_FACES_MOTION;
        fdActorWalkToAndWait(MainRoutineStateWork.leaderActorId, 670, 170);
        scFieldScriptWait(1);
        fdActorGet(MainRoutineStateWork.leaderActorId)->steeringFlags |=
            ACTOR_FACES_MOTION;
        actor = *slot;
        if (actor != 0)
            fdActorRelease(actor);
        fdActorFaceDirectionAndWait(MainRoutineStateWork.leaderActorId,
                                    FACING_SOUTH);
        gmPlayMusic();
        fdScriptEnd();
        return;
    }
    palette = (Uint16 *)RamHeapSlots->paletteFade;
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    // "Felix used the Mars Star!"
    mnMessageShowCentered((Sint32)MsgMarsLighthouseStarRoomFelixUsedMarsStar,
                          1);
    fdScriptPlaySound(SOUND_FADE_OUT_BGM);
    slSynch(1);
    fdScriptPlaySound(SE_GEM_SET);
    // The star set in the dragon head's face, made as the star above.
    placedStarSlot = &MarsLighthouseStarRoomMarsStar;
    placedStar     = scFieldActorCreate(
        SPRITE_UNSEEN_MARKER, toFIXED(680), toFIXED(8), toFIXED(147));
    *placedStarSlot = placedStar;
    if (placedStar != 0)
    {
        placedStarSprite                   = placedStar->sprite;
        placedStarSprite->flags            = 0;
        placedStarSprite->count            = 0;
        placedStarSprite->image.fullColor  = 0;
        placedStarSprite->image.palette    = 0;
        placedStarSprite->image.priority   = 2;
        placedStar->motionFlags            = 0;
        placedStar->retainSpriteCache      = ACTOR_KEEP_SPRITE_VRAM;
        placedStar->priorityFlags         |= ACTOR_PRIORITY_UNDERFOOT;
        scMarsLighthouseStarRoomLoadMarsStarIcon(placedStarSprite);
    }
    scFieldScriptWait(20);
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 0.8);
    fdActorWalkToAndWait(MainRoutineStateWork.leaderActorId, 680, 186);
    fdActorFaceDirection(MainRoutineStateWork.leaderActorId, FACING_NORTH, 40);
    fdScriptPlaySound(MUS_SILENCE);
    fdScriptPlaySound(SE_RUMBLE);
    fdMapGridSetShake(2, 2, 1);
    scFieldScriptWait(20);
    fdActorSetAttachedEffect(MainRoutineStateWork.leaderActorId,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    fdMapGridSetShake(1, 1, 1);
    scFieldScriptWait(20);
    fdPaletteFadeApplySource(PALETTE_TINT_NONE, PALETTES_ALL);
    fdPaletteFadeApplyTarget(PALETTE_TINT_RED, PALETTES_ALL);
    fdPaletteFadeInterpolate(80);
    scFieldScriptWait(80);
    slSetTickEvent(scMarsLighthouseStarRoomSpawnRisingSparks, EVENT_PASS_TICK);
    fdCameraSetSpeed(4.8);
    fdCameraMoveTo(680, CAMERA_KEEP, 480, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(80);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdScriptPlaySound(SOUND_FADE_OUT_ACTION_SE);
    fdPaletteFadeApplyTarget(RGB_WHITE, PALETTES_ALL);
    fdPaletteFadeInterpolate(80);
    slSynch(60);
    scFieldCloseEvent(scMarsLighthouseStarRoomSpawnRisingSparks);
    slSynch(20);
    fdMapGridSetShake(0, 0, 0);
    scFieldScriptWait(20);
    fdMapGridCopyMetatileAttributes(65, 65, 9, 21, 38, 24);
    fdMapGridCopyMetatilesLayered(65, 65, 9, 21, 38, 24);
    fdMapGridCopyMetatilesLayered(76, 64, 9, 22, 38, 87);
    fdMapGridCopyMetatilesLayered(76, 64, 9, 22, 102, 23);
    fdMapCopyPalette(MainRoutineStateWork.mapId + MARS_LIGHTHOUSE_THAWED_MAPS,
                     palette);
    *palette = RGB(0, 0, 0); // the backdrop
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_ALL);
    fdPaletteFadeInterpolate(120);
    slSynch(160);
    fdCameraMoveTo(680, CAMERA_KEEP, 186, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(40);
    placedStar = *placedStarSlot;
    if (placedStar != 0)
    {
        placedStar->motionFlags  = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
        placedStar->velocityY    = toFIXED(2);
        placedStar->speedLimit   = toFIXED(2);
        placedStar->acceleration = toFIXED(1);
        scFieldActorSetMoveTarget(placedStar, 672, 0, 160);
        scFieldActorWaitForMove(*placedStarSlot);
        fdScriptPlaySound(SE_CLICK);
        placedStar               = *placedStarSlot;
        placedStar->acceleration = toFIXED(1) / 2;
        placedStar->velocityY    = toFIXED(4);
        placedStar->speedLimit   = toFIXED(1);
        scFieldActorSetMoveTarget(placedStar, 664, 0, 158);
        scFieldActorWaitForMove(*placedStarSlot);
    }
    scFieldScriptWait(20);
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 1.6);
    fdActorGet(MainRoutineStateWork.leaderActorId)->steeringFlags &=
        ~ACTOR_FACES_MOTION;
    fdActorWalkToAndWait(MainRoutineStateWork.leaderActorId, 670, 170);
    scFieldScriptWait(1);
    fdActorGet(MainRoutineStateWork.leaderActorId)->steeringFlags |=
        ACTOR_FACES_MOTION;
    placedStar = *placedStarSlot;
    if (placedStar != 0)
        fdActorRelease(placedStar);
    fdActorFaceDirectionAndWait(MainRoutineStateWork.leaderActorId,
                                FACING_SOUTH);
    gmPlayMusic();
    fdScriptSetFlag(FLAG_MARS_LIGHTHOUSE_THAWED);
    fdScriptSetFlag(FLAG_MARS_STAR_SET);
    MainRoutineStateWork.battleBg = RESOURCE_DRAGON_HALL_A_BACKDROP;
    fdScriptEnd();
}

#endif

#define RISING_SPARK_TICKS             60 // a spark's life
// The ticks a rising spark has left, kept where an actor keeps its watched
// actor.
#define RISING_SPARK_TICKS_LEFT(actor) ACTOR_WATCHED_TICKS(actor)

// A spark rises and grows for a second, then is gone.
static void scMarsLighthouseStarRoomUpdateRisingSpark(ACTOR *actor)
{
    Sint32 growth;

    actor->y.fixed += toFIXED(1) / 2;
    growth          = toFIXED(1) / 50;
    actor->scaleX  += growth;
    actor->scaleY  += growth;
    RISING_SPARK_TICKS_LEFT(actor)--;
    if (RISING_SPARK_TICKS_LEFT(actor) == 1)
        scFieldActorSetPosAndResetMotion(actor, 0, 0, 0);
    else if (RISING_SPARK_TICKS_LEFT(actor) == 0)
        fdActorRelease(actor);
}

// The two strips of the hall's floor the sparks rise from, each 28 pixels wide
// and 120 deep: their west edges and their north edge.
#define WEST_SPARKS_X 620
#define EAST_SPARKS_X 712
#define SPARKS_Z      460

// While the lighthouse thaws, sparks rise from the floor every other tick.
static void scMarsLighthouseStarRoomSpawnRisingSparks(void)
{
    Uint32 tick = TickCount;
    ACTOR *actor;
    SPR   *sprite;

    if (tick & 1)
        return;
    // Each side makes its own spark, in turn: x is a random 28 pixels from the
    // strip's west edge, z a random 120 from SPARKS_Z.
    if ((tick >> 1) & 1)
    {
        actor = scMarsLighthouseStarRoomCreateActor(
            SPRITE_DUST_CLOUD,
            toFIXED(slRandomBelow(28)) + toFIXED(WEST_SPARKS_X),
            toFIXED(32),
            toFIXED(slRandomBelow(120)) + toFIXED(SPARKS_Z));
    }
    else
    {
        actor = scMarsLighthouseStarRoomCreateActor(
            SPRITE_DUST_CLOUD,
            toFIXED(slRandomBelow(28)) + toFIXED(EAST_SPARKS_X),
            toFIXED(32),
            toFIXED(slRandomBelow(120)) + toFIXED(SPARKS_Z));
    }
    if (actor != NULL)
    {
        actor->retainSpriteCache  = ACTOR_COMPOSE_OFF_SCREEN;
        actor->motionFlags        = 0;
        actor->timer              = 0;
        actor->priorityFlags     &= ~ACTOR_PRIORITY_AUTOMATIC;
        sprite                    = actor->sprite;
        sprite->image.priority    = 2;
        fdActorSetSpriteFlags(actor, 0);
        actor->scaleX                  = toFIXED(1) / 2;
        actor->scaleY                  = toFIXED(1) / 2;
        RISING_SPARK_TICKS_LEFT(actor) = RISING_SPARK_TICKS;
        actor->update = scMarsLighthouseStarRoomUpdateRisingSpark;
        fdActorSelectAnimation(actor, 5);
        fdActorSetBlendMode(actor, OBJ_MODE_SEMI_TRANSPARENT);
    }
}

static Sint32 MarsLighthouseStarRoomWestSparkleRoute[];
static Sint32 MarsLighthouseStarRoomEastSparkleRoute[];

// The west torch sends its two sparkles round the hall, west and east; each
// launches its fireball at the ice, the west one rolling east and the east one
// west.
static void   scMarsLighthouseStarRoomShootFireballs(void)
{
    scActorAttach(ACTOR_WEST_TORCH,
                  ACTOR_WEST_SPARKLE,
                  ACTOR_WEST_FIREBALL,
                  FACING_EAST,
                  MarsLighthouseStarRoomWestSparkleRoute);
    scActorAttach(ACTOR_WEST_TORCH,
                  ACTOR_EAST_SPARKLE,
                  ACTOR_EAST_FIREBALL,
                  FACING_WEST,
                  MarsLighthouseStarRoomEastSparkleRoute);
}

#include "shared/actor_is_touching.c"
#include "shared/actor_is_beside.c"
#include "shared/flame_update_forward.c"

extern Sint32 ScriptedPartScript[];

#include "shared/actor_reset_scripted_for.c"

#include "shared/flame_thrower_send_forward.c"

static Bool fdActorIsTouching(ACTOR *a, ACTOR *b);
static Bool fdActorIsBeside(ACTOR *a, ACTOR *b);

#include "shared/flame_update_sideways.c"
#include "shared/actor_setup_scripted_part.c"
#include "shared/flame_thrower_send_backward.c"
#include "shared/flame_thrower_send_east.c"
#include "shared/flame_thrower_send_west.c"
#include "shared/actor_is_above.c"
#include "shared/flame_thrower_update_spark.c"
#include "shared/actor_setup_scripted_for.c"

static void scFlameThrowerUpdateSpark(ACTOR *actor);

// A flame thrower's spark (FLAME_SPARK): a dust cloud thrown from `pos`, a
// little east or west, up by chance and south at `speed` and more, spinning,
// blended over the room (scFlameThrowerUpdateSpark). It ignores `offScreen`:
// unlike a flame's, a spark's picture is never kept loaded out of sight.
static void scFlameThrowerSendSpark(Sint32 *pos, Sint32 speed, Sint32 offScreen)
{
    ACTOR *actor = scMarsLighthouseStarRoomCreateActor(
        SPRITE_DUST_CLOUD, pos[0], pos[1], pos[2] - toFIXED(2));
    Sint32 spin;

    if (actor != 0)
    {
        actor->bounce =
            slCos((slRandomBelow(TRIG_TURN * 3 / 16)) + TRIG_TURN * 3 / 16);
        actor->gravity   = (Uint16)slRandom();
        actor->sceneWord = (Uint16)(slRandom() << 1) + speed;
        spin             = (Uint16)slRandom() - DEGtoANG(180);
        actor->spin      = spin;
        scActorSetupScriptedFor(actor, 2);
        actor->update = scFlameThrowerUpdateSpark;
        fdActorSetBlendMode(actor, OBJ_MODE_SEMI_TRANSPARENT);
    }
}

#include "shared/flame_throwers_puff.c"

#include "shared/flame_throwers_create.c"

#include "shared/flame_throwers_release_flame.c"

// Sets whether the flames keep going while Psynergy is being cast.
UNUSED static void scFlameThrowersSetMode(Sint16 runsDuringPsynergy)
{
    FLAME_THROWERS_STATE->runsDuringPsynergy = runsDuringPsynergy;
}

#include "shared/beam_start.c"
#include "shared/flame_thrower_is_active.c"

#include "shared/flame_thrower_set_active.c"

UNUSED static Sint32 scFlameThrowersGetCounter(void)
{
    return FLAME_THROWERS_STATE->count;
}

#include "shared/flame_throwers_advance_counter.c"
#include "shared/flame_thrower_set.c"
#include "shared/flame_thrower_set_puffs_off_screen.c"

#include "shared/flame_thrower_get_flags.c"

#include "shared/flame_throwers_set_stop.c"
#include "shared/party_take_fall_damage.c"
#include "shared/field_effect_advance_spin.c"
#include "shared/actor_blink.c"
#include "shared/leader_knock_back.c"

// Hit by the flames, the leader is knocked back.
UNUSED static void scMarsLighthouseStarRoomKnockBackIfHit(void)
{
    if (FLAME_THROWERS_STATE->active)
        fdLeaderKnockBack();
}

// A rolling fireball hits Felix in the dragon hall once the Flame Dragons are
// beaten: he is hurt, sits down blinking, and is carried along with the
// fireball until it stops.
//
// The fireball is the hit state's `car`; Felix moves by its step each tick,
// stopping at the centre of a metatile where the floor ends.
static Sint32 scFireballCarryLeader(void)
{
    FIELD_STATE     *state = RamHeapSlots->fieldState;
    FLAME_HIT_STATE *ride;
    ACTOR           *leader;
    // LEFTOVER(frame): an unused local the ROM's frame reserves and never
    // touches.
    UNUSED Sint32    unused[3];

    if (state->transitionActive == 0)
    {
        fdScreenTransitionStart(state->transition, state->transitionFrame);
        state->transitionActive = 1;
    }
    fdScriptClearFlag(FLAG_MENU_OPEN);
    state->psynergy  = 0;
    state->fieldMenu = 0;
    state->pauseMenu = 0;
    state->aButton   = 0;
    state->encounter = 0;
#if FIX_FUNCTION_SIGNATURES
    gmPartyTakeFallDamage();
#else
    // UB: the fall damage takes no arguments and returns nothing; it is passed
    // the arguments it gives fdPartyAddHp.
    ((Sint32 (*)())gmPartyTakeFallDamage)(-FALL_DAMAGE, 0);
#endif
    fdCameraSetSpeed(7);
    leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    ride   = FLAME_THROWERS_STATE;
    fdScriptSetFlag(FLAG_MENU_OPEN);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdScriptClearFlag(FLAG_MENU_OPEN);
    leader->update = (OBJECT_UPDATE)fdActorBlink;
    leader->facing = FACING_SOUTH;
    fdActorSelectAnimation(leader, ANIM_LEADER_SIT);
    while (ride->car->timer == 0)
    {
        if (fdMapGridGetTerrainKindOrBumpAt(0, leader->x.fixed, leader->z.fixed)
            != TERRAIN_ROUNDED_SQUARE)
        {
            leader->x.fixed += ride->car->stepX;
            leader->z.fixed += ride->car->stepZ;
        }
        else
        {
            if (ride->car->stepX != 0)
                leader->x.fixed =
                    (leader->x.fixed & FIELD_METATILE_MASK) + toFIXED(8);
            if (ride->car->stepZ != 0)
                leader->z.fixed =
                    (leader->z.fixed & FIELD_METATILE_MASK) + toFIXED(8);
        }
        ride->active = 0;
        slSynch(1);
    }
    scFieldScriptWait(30);
    leader->update = NULL;
    fdActorSetSpriteColorMode(leader, SPRITE_COLOR_NORMAL);
    ride->active = 0;
#if FIX_FUNCTION_SIGNATURES
    return 0;
#endif
}

#include "shared/fireball_carry_leader_if_hit.c"

// Whether a flame or fireball has hit the leader (FLAME_HIT_STATE.active).
UNUSED static Sint32 scMarsLighthouseStarRoomIsLeaderHit(void)
{
    return FLAME_THROWERS_STATE->active;
}

extern Uint32 CrumbsScript[];

#include "shared/actor_scatter_crumbs.c"

extern Uint32 IceChipsScript[];

#include "shared/ice_chips_spawn.c"
#include "shared/actor_hold_during_script.c"

#include "shared/actor_roll_and_crumble.c"

#include "shared/actor_attach.c"

#include "shared/actor_launch_ahead.c"

Sint32 fdMapGetTerrainHeight(Sint32 layer, Sint32 x, Sint32 z);

#include "shared/actor_pop_up_slow.c"
#include "shared/actor_pop_up.c"
#include "shared/actor_park.c"
#include "shared/actor_steer_by_pad.c"
#include "shared/leader_stop_if_pending.c"

extern Sint16 SlideOnIceAnglesByKey[];

#include "shared/leader_slide_on_ice.c"

volatile Sint16 SlideOnIceStopped BSS_DATA;
METATILE_TARGET CrackedTiles      BSS_DATA;

#include "shared/slide_on_ice_from_edge.c"

// Stops the leader's slide on the ice where it is (nonzero), or lets it run.
UNUSED static void scLeaderSetSlideStopped(Sint32 value)
{
    SlideOnIceStopped = value;
}

#include "shared/leader_slide_on_ice_ahead.c"
#include "shared/actor_set_sprite_priority.c"
#include "../field/field_effect_move.c"

extern const Sint32 *FieldEffectDurationScripts[];
#define EFFECT_SET_MODE   fdActorSelectAnimation
#define EFFECT_SET_SCRIPT fdActorStartScript
#include "shared/field_effect_spawn.c"

#undef EFFECT_SET_MODE
#undef EFFECT_SET_SCRIPT

#define METATILE_PUSH_SLOT_ENTRY slOAMAddSpriteAtDepth
#include "shared/cracked_tile_mask.c"

#undef METATILE_PUSH_SLOT_ENTRY

static Sint32  MarsLighthouseStarRoomTorchScript[];

// clang-format off
// The west sparkle's way from the west torch round the west side of the hall and up to the ice,
// where it leaves its fireball to roll in.
static Sint32 MarsLighthouseStarRoomWestSparkleRoute[] = {
    SC_CALL(scActorPopUp),
    SC_MOVE(616, 0, 264),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(616, 0, 248),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(568, 0, 240),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(568, 32, 240),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(568, 32, 216),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(576, 32, 216),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(576, 22, 216),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(592, 22, 216),
    SC_SYNC,
    SC_WAIT(2),
    SC_SET(SW_WATCHED_ACTOR, (Sint32)scMarsLighthouseStarRoomWestFireballCracksIce),
    SC_CALL(scActorPark),
    SC_END,
};

// The east sparkle's longer way round the east side of the hall to the ice.
static Sint32 MarsLighthouseStarRoomEastSparkleRoute[] = {
    SC_CALL(scActorPopUp),
    SC_MOVE(680, 0, 264),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(680, 0, 296),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(728, 0, 296),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(728, 0, 264),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(808, 0, 264),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(808, 0, 240),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(808, 24, 240),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(792, 24, 240),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(792, 32, 240),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(792, 32, 216),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(784, 32, 216),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(784, 22, 216),
    SC_SYNC,
    SC_WAIT(2),
    SC_MOVE(768, 22, 216),
    SC_SYNC,
    SC_WAIT(2),
    SC_SET(SW_WATCHED_ACTOR, (Sint32)scMarsLighthouseStarRoomEastFireballCracksIce),
    SC_CALL(scActorPark),
    SC_END,
};

#include "shared/mars_lighthouse_part_scripts.c"

#include "shared/slide_on_ice_angles.c"

#include "shared/field_effect_duration_scripts.c"

static Sint32 MarsLighthouseStarRoomTorchScript[] = {
    SC_CALL(scMarsLighthouseStarRoomSetUpTorch),
    SC_END,
};

// A light rises from a shrinking dragon, growing, for 40 ticks.
static Sint32 MarsLighthouseStarRoomLightRiseScript[] = {
    SC_ADD(SW_SCALE_X, toFIXED(1) / 64),
    SC_ADD(SW_SCALE_Y, toFIXED(1) / 64),
    SC_ADD(SW_Y, -toFIXED(1) / 4),
    SC_WAIT(1),
    SC_LOOP(40, SC_TOP),
    SC_END,
};

// The light sinks to the floor, shrinking, and is put away.
static Sint32 MarsLighthouseStarRoomLightSinkScript[] = {
    SC_ADD(SW_SCALE_X, -toFIXED(1) / 32),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 32),
    SC_ADD(SW_Y, toFIXED(1) / 4),
    SC_WAIT(1),
    SC_LOOP(24, SC_TOP),
    SC_POSITION_ORIGIN,
    SC_WAIT(1),
    SC_END,
};

// The dragons shrink to nothing over 40 ticks and are put away; Karst's, which faces the other way,
// mirrored.
static Sint32 MarsLighthouseStarRoomAgatioDragonShrinkScript[] = {
    SC_ADD(SW_SCALE_X, -toFIXED(1) / 64),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 64),
    SC_WAIT(1),
    SC_LOOP(40, SC_TOP),
    SC_POSITION_ORIGIN,
    SC_WAIT(1),
    SC_END,
};

static Sint32 MarsLighthouseStarRoomKarstDragonShrinkScript[] = {
    SC_ADD(SW_SCALE_X, toFIXED(1) / 64),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 64),
    SC_WAIT(1),
    SC_LOOP(40, SC_TOP),
    SC_POSITION_ORIGIN,
    SC_WAIT(1),
    SC_END,
};
// clang-format on

SCENE_ENTRANCE SceneEntrances[] = {
    {0, CONDITION_ALWAYS, 192, 0, 192, FACING_WEST, 0, -1, -1, -1, -1, 0},
    {SCENE_TABLE_END},
};

Uint32 SceneExits[] = {
    SCENE_EXITS(MarsLighthouseStarRoom),
    SCENE_EXIT(EXIT_TO_CORRIDOR_WEST_DOORWAY,
               MarsLighthouseStarRoom,
               ENTRANCE_CORRIDOR_WEST_DOORWAY),
    SCENE_EXIT(EXIT_TO_HALL_SOUTH_END,
               MarsLighthouseStarRoom,
               ENTRANCE_HALL_SOUTH_END),
    SCENE_EXIT(EXIT_TO_SMALL_ROOM_SOUTH_END,
               MarsLighthouseStarRoom,
               ENTRANCE_SMALL_ROOM_SOUTH_END),
    SCENE_EXIT(EXIT_TO_CORRIDOR_EAST_DOORWAY,
               MarsLighthouseStarRoom,
               ENTRANCE_CORRIDOR_EAST_DOORWAY),
    SCENE_EXIT(MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_CRACKED_ICE_SOUTHEAST,
               MarsLighthouseCrackedIce,
               MARS_LIGHTHOUSE_CRACKED_ICE_MARS_LIGHTHOUSE_STAR_ROOM_SOUTHEAST),
    SCENE_EXIT(MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_DRAGON_FACE_SOUTHEAST,
               MarsLighthouseDragonFace,
               MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_STAR_ROOM_SOUTHEAST),
    SCENE_EXIT(
        MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_CRACKED_ICE_NORTHWEST_A,
        MarsLighthouseCrackedIce,
        MARS_LIGHTHOUSE_CRACKED_ICE_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST_A),
    SCENE_EXIT(MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_DRAGON_FACE_NORTHWEST,
               MarsLighthouseDragonFace,
               MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST),
    SCENE_EXITS_END,
};

ACTOR_PLACE ActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_MARS_TORCH_LIT,
                    CONDITION_ALWAYS,
                    (Sint32)MarsLighthouseStarRoomTorchScript,
                    712,
                    0,
                    264,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_MARS_TORCH,
                    CONDITION_ALWAYS,
                    (Sint32)MarsLighthouseStarRoomTorchScript,
                    648,
                    0,
                    264,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_ICE_CRACK,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_CLEAR_COLLISION,
                    680,
                    0,
                    240,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_FLAME_DRAGON,
                    FLAG_MARS_LIGHTHOUSE_THAWED,
                    MOVEMENT_TYPE_CLEAR_COLLISION,
                    664,
                    0,
                    216,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_FLAME_DRAGON,
                    FLAG_MARS_LIGHTHOUSE_THAWED,
                    MOVEMENT_TYPE_CLEAR_COLLISION,
                    696,
                    0,
                    216,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    1),
    ACTOR_PLACEMENT(SPRITE_AGATIO,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    0,
                    0,
                    0,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_KARST,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    0,
                    0,
                    0,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_BLUE_ORB,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_CLEAR_COLLISION,
                    0,
                    0,
                    0,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_BLUE_ORB,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_CLEAR_COLLISION,
                    0,
                    0,
                    0,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    1),
    ACTOR_PLACEMENT(SPRITE_SPARKLE,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_CLEAR_COLLISION,
                    0,
                    0,
                    0,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_SPARKLE,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_CLEAR_COLLISION,
                    0,
                    0,
                    0,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_FIREBALL,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_CLEAR_COLLISION,
                    0,
                    0,
                    0,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_FIREBALL,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_CLEAR_COLLISION,
                    0,
                    0,
                    0,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    {SCENE_TABLE_END},
};

CUE SceneCues[] = {
    {CUE_EXIT,
     EXIT_TO_CORRIDOR_WEST_DOORWAY, CONDITION_ALWAYS,
     EXIT_TO_CORRIDOR_WEST_DOORWAY},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     EXIT_TO_HALL_SOUTH_END, CONDITION_ALWAYS,
     EXIT_TO_HALL_SOUTH_END},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     EXIT_TO_SMALL_ROOM_SOUTH_END, CONDITION_ALWAYS,
     EXIT_TO_SMALL_ROOM_SOUTH_END},
    {CUE_EXIT,
     EXIT_TO_CORRIDOR_EAST_DOORWAY, CONDITION_ALWAYS,
     EXIT_TO_CORRIDOR_EAST_DOORWAY},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_CRACKED_ICE_SOUTHEAST, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_CRACKED_ICE_SOUTHEAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_DRAGON_FACE_SOUTHEAST, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_DRAGON_FACE_SOUTHEAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_CRACKED_ICE_NORTHWEST_A, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_CRACKED_ICE_NORTHWEST_A},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_DRAGON_FACE_NORTHWEST, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_DRAGON_FACE_NORTHWEST},
    // Unused: no metatile of the map carries exit 9, 10 or 11, and SceneExits
    // has no row for them.
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, 9, CONDITION_ALWAYS, 9},
    {CUE_EXIT, 10, CONDITION_ALWAYS, 10},
    {CUE_EXIT, 11, CONDITION_ALWAYS, 11},
    {CUE_STEP,
     STEP_CUE_FIREBALL_HIT, IF_FLAG_SET(FLAG_FLAME_DRAGONS_BEATEN),
     SCRIPT_REF(scFireballCarryLeader)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_BLAZE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_EAST_TORCH, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseStarRoomStartBlazeOnEastTorch)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_BLAZE, PSYNERGY_PHASE_HITS),
     ACTOR_WEST_TORCH, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseStarRoomBlazeWestTorch)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_BLAZE, PSYNERGY_PHASE_AFTER_END),
     ACTOR_WEST_TORCH, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseStarRoomEndBlazeOnWestTorch)},
    {CUE_RAISED,
     DRAGON_WAKE_CUE, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseStarRoomWakeFlameDragons)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_DRAGON_ICE, IF_FLAG_SET(FLAG_BURST_CAN_BREAK_DRAGON_ICE),
     SCRIPT_REF(scMarsLighthouseStarRoomBurstIce)},
    {CUE_TALK,
     ACTOR_KARST, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseStarRoomHoldWarmHand)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_KARST, CONDITION_ALWAYS,
     MSGNO(MsgMarsLighthouseStarRoomImSoColdColderThan)},
    {CUE_TALK,
     ACTOR_AGATIO, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseStarRoomTakeMarsStar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_AGATIO, CONDITION_ALWAYS,
     MSGNO(MsgMarsLighthouseStarRoomImSoTiredFog)},
    {CUE_EXAMINE,
     METATILE_STATUE_FACE, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseStarRoomExamineStatue)},
    {USE_ITEM(ITEM_MYTHRIL_BAG_MARS_STAR),
     METATILE_STATUE_FACE | CUE_SUBJECT_OWN_EFFECT,
     CONDITION_ALWAYS, SCRIPT_REF(scMarsLighthouseStarRoomUseMarsStar)},
    {CUE_TABLE_END},
};

const Sint32 *FieldEffectDurationScripts[] = {
    FieldEffectShortScript,
    FieldEffectMediumScript,
    FieldEffectLongScript,
};
