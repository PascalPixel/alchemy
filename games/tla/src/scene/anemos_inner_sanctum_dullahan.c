// The small stone rooms with dragon statues behind the doors at the head of the
// Anemos Sanctum's steps by Contigo's geoglyph, and in the same map the Inner
// Sanctum's last room, reached from its Dragon Skin and Orihalcon chests' rooms
// (SceneIdAnemosInnerSanctumDullahan).
//
// In the last room six grey stone blocks, each with a glowing symbol on top,
// stand around a dark square. Felix pushes them or moves them with Move until
// all six stand on the square; their symbols light up, and Hover cast standing
// on them floats the party north across the gap to the shadow who keeps the
// light. He challenges them, and the battle with the Dullahan begins; once he
// is beaten, his light rises in his place.
#include "field/actor_script.h"
#include "field/field_engine.h"

// Compressed tiles the Dullahan's room unpacks into the VRAM cache for its glow
// sprites (graphics/field/cached_d.png).
extern Uint8 FieldCachedTilesD[];

#include "graphics/palette_buffers.h"

// Set once the Dullahan, the shadow keeping the light, has been beaten; he is
// gone.
#define FLAG_DULLAHAN_BEATEN 0xa9f

// Set once the six blocks stand on the dark square: their symbols are lit, for
// the rest of the visit.
#define FLAG_SYMBOLS_LIT     FLAG_SCENE_TEMP(0x00)
// Set as the battle with the Dullahan starts, for the light to rise when the
// party returns.
#define FLAG_DULLAHAN_FOUGHT FLAG_SCENE_TEMP(0x01)

// The last room's metatile behaviours: its floor, where walking into a block
// pushes it, and the metatiles where Hover, cast once the six blocks stand in
// their places, floats the party across the gap.
enum
{
    METATILE_BEHAVIOR_ANEMOS_INNER_SANCTUM_DULLAHAN_BLOCK_FLOOR = 33,
    METATILE_BEHAVIOR_ANEMOS_INNER_SANCTUM_DULLAHAN_HOVER       = 77
};

// A glow's value with this bit drawn mirrored left to right; its low three bits
// are its tick.
#define LIGHT_SPRITE_MIRRORED (1 << 7)

// Where a glow joins the depth list: its actor's y + z plus this, where the
// actor's own sprite goes at + 62.
enum
{
    GLOW_DEPTH = 58
};

static void scAnemosInnerSanctumDullahanPlaceBlocks(void);
static void scAnemosInnerSanctumDullahanSetLightPicture(Uint16 picture);
#include "field/script_inline.h"
#include "scene/exits/anemos_inner_sanctum.h"
#include "scene/exits/atteka.h"
#include "field/map_grid.h"
#include "scene/scene_effects.h"
#include "flags.h"
#include "edition.h"
#include "macros.h"

// The hall's and the last room's actors (AnemosInnerSanctumDullahanPlacements).
typedef enum ANEMOS_INNER_SANCTUM_DULLAHAN_ACTOR_ID
{
    ACTOR_SHADOW = ACTOR_FIRST_PLACED, // "I am the shadow, the keeper of
                                       // light."
    // The six grey stone blocks, each with a glowing symbol on top, that Move
    // sets in place before the way opens.
    ACTOR_SYMBOL_BLOCK_A,
    ACTOR_SYMBOL_BLOCK_B,
    ACTOR_SYMBOL_BLOCK_C,
    ACTOR_SYMBOL_BLOCK_D,
    ACTOR_SYMBOL_BLOCK_E,
    ACTOR_SYMBOL_BLOCK_F,
    ACTOR_LIGHT,              // The light the shadow keeps, a blue orb: once
                              // the Dullahan is beaten it flashes white, swells
                              // over him and rises.
    ACTOR_FIRST_DRAGON_STATUE // The fourteen coiled dragon statues, drawn
                              // without shadows by their script.
} ANEMOS_INNER_SANCTUM_DULLAHAN_ACTOR_ID;

#define EFFECT_SET_MODE   fdActorSelectAnimation
#define EFFECT_SET_SCRIPT fdActorStartScript
#define EFFECT_SPRITE_PRIORITY
#include "shared/field_effect_spawn.c"

static Sint32 AnemosInnerSanctumDullahanLightGrowsScript[];
static Sint32 AnemosInnerSanctumDullahanLightShrinksScript[];
static Sint32 AnemosInnerSanctumDullahanShadowScript[];
static Sint8  AnemosInnerSanctumDullahanBlockOrder[];
static void   scAnemosInnerSanctumDullahanStartLightSprites(void);
static void   scAnemosInnerSanctumDullahanSetLightPriority(Uint16 priority);
static void   scAnemosInnerSanctumDullahanOpenTheWay(void);

static Sint32 AnemosInnerSanctumDullahanDragonStatueScript[];

struct ACTOR;

// The glows drawn over the symbol blocks (scLightSpritesDraw): the VRAM cache
// entry of their tiles, how many actors carry one and which, their sprites, the
// large mode, the priority (-1 for each actor's own) and the picture row.
Sint16 LightSpriteTile                        BSS_DATA;
Sint16 LightSpriteCount                       BSS_DATA;
ACTOR                                        *LightSpriteActors[16] BSS_DATA;
LIGHT_OAM                                     LightSpriteOams[16] BSS_DATA;
Sint16 LightSpritesLarge                      BSS_DATA;
Sint16 LightSpritePriority                    BSS_DATA;
Sint16 AnemosInnerSanctumDullahanLightPicture BSS_DATA;

#include "text/msg_ids.h"

UNREAD_RESULT scLightSpritesAdd(Sint32 id, Sint32 glow);

// The call AnemosInnerSanctumDullahanDragonStatueScript makes: the actor's
// shadow is no longer drawn.
static Sint32 scAnemosInnerSanctumDullahanRemoveShadow(ACTOR *actor)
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

static LATE_DATA ACTOR_PLACE AnemosInnerSanctumDullahanEmptyPlacements[];
static ACTOR_PLACE           AnemosInnerSanctumDullahanPlacements[];

const ACTOR_PLACE           *scGetActorPlacements(void)
{
    if (MainRoutineStateWork.next == (Sint32)&SceneIdAnemosInnerSanctumDullahan)
        return AnemosInnerSanctumDullahanPlacements;
    return AnemosInnerSanctumDullahanEmptyPlacements;
}

// As the blocks set the party down before him, the shadow at the door speaks,
// the room's colours warm, and the battle with the Dullahan starts, one the
// party cannot run from.
static void scAnemosInnerSanctumDullahanShadowChallenges(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorStartRepeatedMotion(ACTOR_SHADOW, 2);
    fdScriptWait(20);
    fdPaletteFadeSetSource(PALETTE_TINT_NONE, PALETTES_ALL);
    fdPaletteFadeSetTarget(PALETTE_TINT_WARM, PALETTES_BG);
    fdPaletteFadeStartInterpolation(60);
    fdScriptWait(60);
    // "I am the shadow, the keeper of light. If you want the sun's power, show
    // me your own."
    mnFieldMessageShowCentered((Sint32)MsgIAmTheShadow, 0, 6);
    MainRoutineStateWork.pendingDjinni = IF_FLAG_SET(FLAG_DULLAHAN_BEATEN);
    SET_BATTLE_TYPE(BATTLE_TYPE_NO_ESCAPE);
    fdRequestBattleFromEncounterTable(ENCOUNTER_ZONE_HIDDEN_BOSSES,
                                      HIDDEN_BOSS_ANEMOS);
    slGameFlagSet(FLAG_DULLAHAN_FOUGHT);
}

// Back from beating the Dullahan, the shadow and his light flash white, and the
// light swells and rises over him while he shrinks away.
static void scAnemosInnerSanctumDullahanLightRises(void)
{
    ACTOR *actor       = fdActorGetById(ACTOR_LIGHT);

    actor->motionFlags = 0;
    actor->scaleX      = toFIXED(1) / 4;
    actor->scaleY      = toFIXED(1) / 4;
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    slSoundPlay(SE_LIGHT_APPEAR);
    fdActorSetSpriteColor(fdActorGetById(ACTOR_SHADOW), SPRITE_COLOR_WHITE);
    fdActorSetSpriteColor(fdActorGetById(ACTOR_LIGHT), SPRITE_COLOR_WHITE);
    fdScriptWait(20);
    slSoundPlay(SE_WARP);
    fdActorPlaceOnActor(ACTOR_LIGHT, ACTOR_SHADOW);
    slSynch(1);
    fdActorSetMovementTypeById(ACTOR_SHADOW,
                               AnemosInnerSanctumDullahanShadowScript);
    fdActorSetMovementTypeAndWaitById(
        ACTOR_LIGHT, AnemosInnerSanctumDullahanLightGrowsScript);
    fdActorSetMovementTypeAndWaitById(
        ACTOR_LIGHT, AnemosInnerSanctumDullahanLightShrinksScript);
    fdScriptWait(10);
    fdScriptEnd();
}

// Nothing visible: leaves the six blocks standing where they are, no longer
// pushed.
static void scAnemosInnerSanctumDullahanPlaceBlocks(void)
{
    Sint32 i;

    for (i = ACTOR_SYMBOL_BLOCK_A; i <= ACTOR_SYMBOL_BLOCK_F; i++)
    {
        ACTOR *actor      = fdActorGetById(i);

        actor->sceneCount = 1;
        actor->update     = 0;
    }
}

// A floating block's shadow shows on the ground while the ground is near under
// it, and not over the gap.
static void scAnemosInnerSanctumDullahanShadowByHeight(ACTOR *actor)
{
    if ((actor->groundHeight =
             fdMapGetTerrainHeight(0, actor->x.fixed, actor->z.fixed))
        >= -toFIXED(32))
        fdActorSetSpriteFlags(actor, SPRITE_FLAG_SHADOW);
    else
        fdActorSetSpriteFlags(actor, 0);
}

static Sint8 AnemosInnerSanctumDullahanBlockSpots[][2];

// Felix moves one of the six symbol blocks in the last room, with Move or by
// pushing it. Once all six stand together on the dark square in the middle of
// the room (metatiles (11, 27) to (13, 28)), their symbols light up and flicker
// with a rising sound, and the blocks stay put for the rest of the visit.
//
// Each block has its own spot, in AnemosInnerSanctumDullahanBlockSpots.
static void  scAnemosInnerSanctumDullahanMoveBlock(Sint32 unused, Sint32 block)
{
    Sint32       i;
    const Sint8 *x = &AnemosInnerSanctumDullahanBlockSpots[0][0];
    const Sint8 *z = &AnemosInnerSanctumDullahanBlockSpots[0][1];

    for (i = ACTOR_SYMBOL_BLOCK_A; i <= ACTOR_SYMBOL_BLOCK_F; i++)
    {
        ACTOR *actor = fdActorGetById(i);

        if (FIELD_METATILE(actor->x.fixed) != *x)
            return;
        {
            Sint32 metatileZ  = *z;

            z                += 2;
            x                += 2;
            if (FIELD_METATILE(actor->z.fixed) != metatileZ)
                return;
        }
    }
    slGameFlagSet(FLAG_SYMBOLS_LIT);
    slSoundPlay(SE_ASCEND);
    scAnemosInnerSanctumDullahanSetLightPicture(1);
    scAnemosInnerSanctumDullahanPlaceBlocks();
}

// Felix walks into one of the six symbol blocks on the last room's floor and
// pushes it a metatile ahead, as scAnemosInnerSanctumDullahanMoveBlock. With no
// block to push, he jumps two metatiles ahead where the ground allows
// (fdTryJumpForward), but only while he stands less than 28 pixels below the
// room's ground: never on the sunken floor itself, which lies 32 pixels down
// (metatiles (7, 25) to (17, 30)); only up on the blocks, which he walks on as
// platforms, or on the step at metatile (12, 25) and the landing at metatile
// (12, 9) north of the gap, each 16 pixels down.
static void scAnemosInnerSanctumDullahanStepWhilePushing(Sint32 behavior)
{
    MAIN_ROUTINE_STATE *party;
    Sint32              held = fdLeaderCanPushObjectAhead();

    party                    = &MainRoutineStateWork;
    if (held)
    {
        if (fdFindNearbyTalkTarget(party->leaderActorId) != -1)
        {
            fdLeaderPushObjectAhead();
            scAnemosInnerSanctumDullahanMoveBlock(0, behavior);
        }
    }
    else
    {
        if (fdActorGetById(party->leaderActorId)->y.fixed > -toFIXED(28))
            fdTryJumpForward();
    }
}

// Felix casts Hover standing on the six blocks once their symbols are lit: one
// after another they hop up, then float the party 19 metatiles north across the
// gap (from metatile (12, 28) to (12, 9)) and settle with a thump. If the
// Dullahan is not yet beaten, the shadow then challenges the party
// (scAnemosInnerSanctumDullahanShadowChallenges). Cast again on the far side,
// it floats them back south.
static void scAnemosInnerSanctumDullahanOpenTheWay(void)
{
    ACTOR *actor = fdActorGetById(MainRoutineStateWork.leaderActorId);
    Sint32 shift = toFIXED(304);
    Sint32 i;

    if (FIELD_METATILE(actor->z.fixed) <= 9)
        shift = -shift;
    fdScriptEndLastingPsynergy(0);
    if (!slGameFlagGet(FLAG_SYMBOLS_LIT))
        return;
    if (fdMapGridGetMetatileBehaviorAt(
            actor->layer, actor->x.fixed, actor->z.fixed)
        != METATILE_BEHAVIOR_ANEMOS_INNER_SANCTUM_DULLAHAN_HOVER)
        return;
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId, ANIM_STAND);
#if ANEMOS_HOVER_CENTRES_LEADER
    scFieldActorSetMoveTargetFX(
        actor,
        (actor->x.fixed & FIELD_METATILE_MASK) + toFIXED(8),
        actor->y.fixed,
        (actor->z.fixed & FIELD_METATILE_MASK) + toFIXED(8));
#endif
    {
        Sint32 id = MainRoutineStateWork.leaderActorId;

        if (shift > 0)
            fdActorFaceDirectionById(id, FACING_NORTH, 0);
        else
            fdActorFaceDirectionById(id, FACING_SOUTH, 0);
    }
    slSynch(10);
    i = 0;
    // BUG: the loop runs seven times, reading one byte past the six blocks of
    // AnemosInnerSanctumDullahanBlockOrder; BUGFIX stops at the sixth.
    do
    {
        actor = fdActorGetById(AnemosInnerSanctumDullahanBlockOrder[i]);
        actor->motionFlags   = 0;
        actor->y.fixed      += toFIXED(1) / 2;
        actor->acceleration  = toFIXED(1) / 16;
        actor->speedLimit    = toFIXED(2);
        fdActorSetSpriteFlags(actor, SPRITE_FLAG_SHADOW);
        fdActorSetMoveTarget(
            actor, actor->x.fixed, -toFIXED(8), actor->z.fixed);
        actor->update = scAnemosInnerSanctumDullahanShadowByHeight;
        slSoundPlay(SE_JUMP);
        slSynch((slRandomBelow(4)) + 3);
#if FIX_ANEMOS_BLOCK_HOP_OVERRUN
    } while (++i < 6);
#else
    } while (++i <= 6);
#endif
    slSynch(40);
    slSoundPlay(SE_KOLIMA_BRIDGE_POST);
    for (i = ACTOR_SYMBOL_BLOCK_A; i <= ACTOR_SYMBOL_BLOCK_F; i++)
    {
        actor = fdActorGetById(i);
        {
            FIXED z = actor->z.fixed - shift;

            fdActorSetMoveTarget(actor, actor->x.fixed, -toFIXED(8), z);
        }
    }
    fdActorWaitForMove(fdActorGetById(ACTOR_SYMBOL_BLOCK_A));
    slSynch(40);
    for (i = ACTOR_SYMBOL_BLOCK_A; i <= ACTOR_SYMBOL_BLOCK_F; i++)
    {
        actor          = fdActorGetById(i);
        actor->z.fixed = (actor->z.fixed & FIELD_METATILE_MASK) + toFIXED(8);
        actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
        actor->update      = 0;
    }
    slSynch(3);
    slSoundPlay(SE_THUMP);
    slSynch(10);
    if (!slGameFlagGet(FLAG_DULLAHAN_BEATEN) && shift > 0)
        scAnemosInnerSanctumDullahanShadowChallenges();
}

// Unused: does nothing.
UNUSED static void scAnemosInnerSanctumDullahanNoOperation(void)
{
}

static CUE AnemosInnerSanctumDullahanEmptyCues[];
static CUE AnemosInnerSanctumDullahanCues[];

const CUE *scGetCues(void)
{
    if (MainRoutineStateWork.next == (Sint32)&SceneIdAnemosInnerSanctumDullahan)
        return AnemosInnerSanctumDullahanCues;
    return AnemosInnerSanctumDullahanEmptyCues;
}

// Opens with the window transition. In the last room, gives the six blocks
// their symbols, lets the leader stand on them, and once they are placed this
// visit leaves them placed and flickering. Back from the Dullahan's battle, the
// light rises.
Sint32 scInit(void)
{
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    if (MainRoutineStateWork.next == (Sint32)&SceneIdAnemosInnerSanctumDullahan)
    {
        scAnemosInnerSanctumDullahanStartLightSprites();
        scAnemosInnerSanctumDullahanSetLightPriority(2);
        // scLightSpritesAdd, defined below, is called with no prototype in
        // scope.
        scLightSpritesAdd(ACTOR_SYMBOL_BLOCK_A, 0);
        scLightSpritesAdd(ACTOR_SYMBOL_BLOCK_B, 1);
        scLightSpritesAdd(ACTOR_SYMBOL_BLOCK_C, 2);
        scLightSpritesAdd(ACTOR_SYMBOL_BLOCK_D, 3);
        scLightSpritesAdd(ACTOR_SYMBOL_BLOCK_E, LIGHT_SPRITE_MIRRORED | 0);
        scLightSpritesAdd(ACTOR_SYMBOL_BLOCK_F, LIGHT_SPRITE_MIRRORED | 1);
        fdActorGetById(MainRoutineStateWork.leaderActorId)->priorityFlags |=
            ACTOR_PRIORITY_WALKS_ON_PLATFORMS;
        fdActorGetById(ACTOR_SYMBOL_BLOCK_A)->priorityFlags |=
            ACTOR_PRIORITY_WALKS_ON_PLATFORMS | ACTOR_PRIORITY_PLATFORM;
        fdActorGetById(ACTOR_SYMBOL_BLOCK_B)->priorityFlags |=
            ACTOR_PRIORITY_PLATFORM;
        fdActorGetById(ACTOR_SYMBOL_BLOCK_C)->priorityFlags |=
            ACTOR_PRIORITY_PLATFORM;
        fdActorGetById(ACTOR_SYMBOL_BLOCK_D)->priorityFlags |=
            ACTOR_PRIORITY_PLATFORM;
        fdActorGetById(ACTOR_SYMBOL_BLOCK_E)->priorityFlags |=
            ACTOR_PRIORITY_PLATFORM;
        fdActorGetById(ACTOR_SYMBOL_BLOCK_F)->priorityFlags |=
            ACTOR_PRIORITY_PLATFORM;
        if (slGameFlagGet(FLAG_SYMBOLS_LIT))
        {
            scAnemosInnerSanctumDullahanSetLightPicture(1);
            scAnemosInnerSanctumDullahanPlaceBlocks();
        }
    }
    if (fdScriptGetFlag(FLAG_DULLAHAN_FOUGHT))
    {
        fdScriptStartScreenTransition();
        fdScriptWaitTransitionTicks();
        scAnemosInnerSanctumDullahanLightRises();
        slGameFlagClear(FLAG_DULLAHAN_FOUGHT);
    }
    return 0;
}

Sint32 scPrepareMap(void)
{
    return 0;
}

// Draws each listed actor's glow: a small 16-pixel glow on its tick, or, in the
// large mode, a 32 by 64 one.
void scLightSpritesDraw(void)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;
    Sint32     viewX, viewZ, picture, tile, viewY;
    LIGHT_OAM *oam;
    Sint32     i;

    viewX   = fdMapStateView(map)[0] & FIELD_PIXEL_MASK;
    viewZ   = fdMapStateView(map)[1] & FIELD_PIXEL_MASK;
    tile    = VramCacheEntries[LightSpriteTile].offset >> 5;
    viewY   = map->origin[1];
    oam     = LightSpriteOams;
    picture = AnemosInnerSanctumDullahanLightPicture
            * ((TickCount >> 2) % 5 * 32 + 32);

    for (i = 0; i < LightSpriteCount; i++)
    {
        ACTOR *actor = LightSpriteActors[i];

        if (actor != 0 && actor->x.fixed != 0)
        {
            Sint32  screenX = actor->x.fixed - viewX;
            FIXED   y       = actor->y.fixed - viewY + toFIXED(8);
            FIXED   z       = actor->z.fixed - viewZ - viewY;
            Sint32  screenY = z - y;
            Sint32  depth   = FIXEDtoINT(y + z) + GLOW_DEPTH;
            Sint32  mode    = LightSpritesLarge;
            Uint32 *word;

            if (mode == 0)
            {
                Sint32 frame  = actor->timer;
                Sint32 pixelX = FIXEDtoINT(screenX);
                Sint32 pixelY = FIXEDtoINT(screenY);
                screenX       = pixelX - 8;
                screenY       = pixelY - 16;
                if ((Uint32)(pixelX + 7) > 334 || screenY <= -16
                    || screenY > 239)
                    continue;
                screenX &= OBJ_X_MASK;
                screenY &= OBJ_Y_MASK;
                word     = (Uint32 *)oam;
                *word++  = 0;
                *word++  = screenY | OBJ_X(screenX)
                        | (frame & LIGHT_SPRITE_MIRRORED)
                              * (OBJ_HFLIP / LIGHT_SPRITE_MIRRORED)
                        | OBJ_SIZE_16X16 | OBJ_256_COLORS;
                *word = (tile + picture + (frame & 7) * 8) | OBJ_PRIORITY(2);
                if (LightSpritePriority == -1)
                    oam->priority = fdActorGetSpritePriority(actor);
                else
                    oam->priority = LightSpritePriority;
                slOAMAddSpriteAtDepthClamped(oam, depth);
                oam++;
            }
            else
            {
                Sint32 frame  = actor->timer;
                Sint32 pixelX = FIXEDtoINT(screenX);
                Sint32 pixelY = FIXEDtoINT(screenY);
                screenX       = pixelX - 8;
                screenY       = pixelY - 64;
                if ((Uint32)(pixelX + 23) > 350 || screenY <= -64
                    || screenY > 175)
                    continue;
                screenX &= OBJ_X_MASK;
                screenY &= OBJ_Y_MASK;
                word     = (Uint32 *)oam;
                *word++  = 0;
                *word++ =
                    screenY | OBJ_X(screenX) | OBJ_SIZE_32X64 | OBJ_256_COLORS;
                *word = (tile + frame * 8) | OBJ_PRIORITY(2);
                if (LightSpritePriority == -1)
                    oam->priority = fdActorGetSpritePriority(actor);
                else
                    oam->priority = LightSpritePriority;
                slOAMAddSpriteAtDepthClamped(oam, depth);
                oam++;
            }
        }
    }
}

#include "shared/light_sprites_init_channel_pieces.c"

// Sets up the glow sprites from the field engine's cached tiles D, with no
// picture row chosen yet.
static void scAnemosInnerSanctumDullahanStartLightSprites(void)
{
    Uint8 *buf = slHeapCallAlternatePool(slHeapAllocate, 6144);

    slWordsClearEntry(LightSpriteActors, sizeof(LightSpriteActors));
    slDecompressTaggedLZ(FieldCachedTilesD, buf);
    LightSpriteTile = slVRAMCacheFindFreeEntry();
    slVRAMCacheLoad(LightSpriteTile, 6144, buf);
    slHeapRelease(buf);
    slSetEvent(scLightSpritesDraw, EVENT_PASS_TICK);
    LightSpriteCount                       = 0;
    LightSpritesLarge                      = 0;
    LightSpritePriority                    = -1;
    AnemosInnerSanctumDullahanLightPicture = 0;
}

// Gives actor `id` a glow: `glow` is its tick, with LIGHT_SPRITE_MIRRORED to
// draw it mirrored.
UNREAD_RESULT scLightSpritesAdd(Sint32 id, Sint32 glow)
{
    ACTOR *actor = fdActorGetById(id);

    if (actor != NULL)
    {
        actor->timer                        = glow;
        LightSpriteActors[LightSpriteCount] = actor;
        LightSpriteCount++;
    }
}

// Sets the glow sprites' priority; -1 takes each actor's own.
static void scAnemosInnerSanctumDullahanSetLightPriority(Uint16 priority)
{
    LightSpritePriority = priority;
}

// Chooses the glows' picture: 0 the still glow, 1 the five-tick flicker.
static void scAnemosInnerSanctumDullahanSetLightPicture(Uint16 picture)
{
    AnemosInnerSanctumDullahanLightPicture = picture;
}

// clang-format off
// The light's rise: it grows and climbs for 40 ticks.
static Sint32 AnemosInnerSanctumDullahanLightGrowsScript[] = {
    SC_ADD(SW_SCALE_X, toFIXED(1) / 64),
    SC_ADD(SW_SCALE_Y, toFIXED(1) / 64),
    SC_ADD(SW_Y, -toFIXED(1) / 4),
    SC_WAIT(1),
    SC_LOOP(40, SC_TOP),
    SC_END,
};

// The light shrinking back as it sinks, then gone.
static Sint32 AnemosInnerSanctumDullahanLightShrinksScript[] = {
    SC_ADD(SW_SCALE_X, -toFIXED(1) / 32),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 32),
    SC_ADD(SW_Y, toFIXED(1) / 4),
    SC_WAIT(1),
    SC_LOOP(24, SC_TOP),
    SC_POSITION_ORIGIN,
    SC_WAIT(1),
    SC_END,
};

// The shadow shrinking away for 40 ticks, then gone.
static Sint32 AnemosInnerSanctumDullahanShadowScript[] = {
    SC_ADD(SW_SCALE_X, -toFIXED(1) / 64),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 64),
    SC_WAIT(1),
    SC_LOOP(40, SC_TOP),
    SC_POSITION_ORIGIN,
    SC_WAIT(1),
    SC_END,
};
// clang-format on

// The metatiles, x then z, where the six blocks must stand before Hover opens
// the way: the dark square in the middle of the room.
static Sint8 AnemosInnerSanctumDullahanBlockSpots[][2] = {
    {11, 27},
    {11, 28},
    {12, 27},
    {12, 28},
    {13, 27},
    {13, 28}
};

// The order the blocks hop up in when the way opens.
static Sint8 AnemosInnerSanctumDullahanBlockOrder[] = {
    ACTOR_SYMBOL_BLOCK_D,
    ACTOR_SYMBOL_BLOCK_F,
    ACTOR_SYMBOL_BLOCK_A,
    ACTOR_SYMBOL_BLOCK_C,
    ACTOR_SYMBOL_BLOCK_E,
    ACTOR_SYMBOL_BLOCK_B,
};

#undef EFFECT_SET_MODE
#undef EFFECT_SET_SCRIPT
#undef EFFECT_SPRITE_PRIORITY

LATE_DATA const Sint32 *FieldEffectDurationScripts[] = {
    FieldEffectShortScript,
    FieldEffectMediumScript,
    FieldEffectLongScript,
};

// The coiled dragon statues' script, from ACTOR_FIRST_DRAGON_STATUE on: hides
// each one's sprite, then stops.
static LATE_DATA Sint32 AnemosInnerSanctumDullahanDragonStatueScript[] = {
    SC_CALL(scAnemosInnerSanctumDullahanRemoveShadow),
    SC_END,
};

#define SCENE_ENTRANCES_SECTION LATE_DATA
#include "shared/scene_entrances_default.c"

LATE_DATA Uint32 SceneExits[] = {
    SCENE_EXITS(AnemosInnerSanctumDullahan),
    SCENE_EXIT_UNLESS(ANEMOS_INNER_SANCTUM_DULLAHAN_CONTIGO_GEOGLYPH_NORTHEAST,
                      ContigoGeoglyph,
                      CONTIGO_GEOGLYPH_ANEMOS_INNER_SANCTUM_DULLAHAN_NORTHEAST,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(ANEMOS_INNER_SANCTUM_DULLAHAN_ANEMOS_INNER_SANCTUM_GATE,
                      AnemosInnerSanctumGate,
                      ANEMOS_INNER_SANCTUM_GATE_ANEMOS_INNER_SANCTUM_DULLAHAN,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(ANEMOS_INNER_SANCTUM_DULLAHAN_CONTIGO_GEOGLYPH_NORTH,
                      ContigoGeoglyph,
                      CONTIGO_GEOGLYPH_ANEMOS_INNER_SANCTUM_DULLAHAN_NORTH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(ANEMOS_INNER_SANCTUM_DULLAHAN_CONTIGO_GEOGLYPH_SOUTH,
                      ContigoGeoglyph,
                      CONTIGO_GEOGLYPH_ANEMOS_INNER_SANCTUM_DULLAHAN_SOUTH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(
        ANEMOS_INNER_SANCTUM_DULLAHAN_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR,
        AnemosInnerSanctumCrackedFloor,
        ANEMOS_INNER_SANCTUM_CRACKED_FLOOR_ANEMOS_INNER_SANCTUM_DULLAHAN,
        EXIT_FLAG_NONE),
    SCENE_EXITS_END,
};

// The scene's other room's actors: none.
static LATE_DATA ACTOR_PLACE AnemosInnerSanctumDullahanEmptyPlacements[] = {
    {SCENE_TABLE_END},
};

// The hall's and the last room's actors, in
// ANEMOS_INNER_SANCTUM_DULLAHAN_ACTOR_ID's order.
static LATE_DATA ACTOR_PLACE AnemosInnerSanctumDullahanPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_DULLAHAN,
                    FLAG_DULLAHAN_BEATEN,
                    MOVEMENT_TYPE_STAND,
                    200,
                    0,
                    104,
                    FACING_EAST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_SYMBOL_BLOCK,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    232,
                    0,
                    424,
                    FACING_EAST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_SYMBOL_BLOCK,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    264,
                    0,
                    456,
                    FACING_EAST,
                    TALK_FACING_PARTY_AND_BACK,
                    1),
    ACTOR_PLACEMENT(SPRITE_SYMBOL_BLOCK,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    168,
                    0,
                    472,
                    FACING_EAST,
                    TALK_FACING_PARTY_AND_BACK,
                    1),
    ACTOR_PLACEMENT(SPRITE_SYMBOL_BLOCK,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    168,
                    0,
                    424,
                    FACING_EAST,
                    TALK_FACING_PARTY_AND_BACK,
                    1),
    ACTOR_PLACEMENT(SPRITE_SYMBOL_BLOCK,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    136,
                    0,
                    456,
                    FACING_EAST,
                    TALK_FACING_PARTY_AND_BACK,
                    1),
    ACTOR_PLACEMENT(SPRITE_SYMBOL_BLOCK,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    232,
                    0,
                    472,
                    FACING_EAST,
                    TALK_FACING_PARTY_AND_BACK,
                    1),
    ACTOR_PLACEMENT(SPRITE_BLUE_ORB,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_CLEAR_COLLISION,
                    0,
                    0,
                    0,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_COILED_DRAGON_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)AnemosInnerSanctumDullahanDragonStatueScript,
                    152,
                    0,
                    168,
                    FACING_WEST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_COILED_DRAGON_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)AnemosInnerSanctumDullahanDragonStatueScript,
                    152,
                    0,
                    216,
                    FACING_WEST,
                    TALK_FACING_PARTY_AND_BACK,
                    1),
    ACTOR_PLACEMENT(SPRITE_COILED_DRAGON_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)AnemosInnerSanctumDullahanDragonStatueScript,
                    248,
                    0,
                    168,
                    FACING_EAST,
                    TALK_FACING_PARTY_AND_BACK,
                    1),
    ACTOR_PLACEMENT(SPRITE_COILED_DRAGON_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)AnemosInnerSanctumDullahanDragonStatueScript,
                    248,
                    0,
                    216,
                    FACING_EAST,
                    TALK_FACING_PARTY_AND_BACK,
                    1),
    ACTOR_PLACEMENT(SPRITE_COILED_DRAGON_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)AnemosInnerSanctumDullahanDragonStatueScript,
                    696,
                    0,
                    240,
                    FACING_WEST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_COILED_DRAGON_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)AnemosInnerSanctumDullahanDragonStatueScript,
                    744,
                    0,
                    240,
                    FACING_EAST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_COILED_DRAGON_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)AnemosInnerSanctumDullahanDragonStatueScript,
                    424,
                    0,
                    232,
                    FACING_WEST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_COILED_DRAGON_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)AnemosInnerSanctumDullahanDragonStatueScript,
                    424,
                    0,
                    288,
                    FACING_WEST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_COILED_DRAGON_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)AnemosInnerSanctumDullahanDragonStatueScript,
                    504,
                    0,
                    232,
                    FACING_EAST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_COILED_DRAGON_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)AnemosInnerSanctumDullahanDragonStatueScript,
                    504,
                    0,
                    288,
                    FACING_EAST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_COILED_DRAGON_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)AnemosInnerSanctumDullahanDragonStatueScript,
                    424,
                    0,
                    712,
                    FACING_WEST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_COILED_DRAGON_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)AnemosInnerSanctumDullahanDragonStatueScript,
                    424,
                    0,
                    768,
                    FACING_WEST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_COILED_DRAGON_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)AnemosInnerSanctumDullahanDragonStatueScript,
                    504,
                    0,
                    712,
                    FACING_EAST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_COILED_DRAGON_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)AnemosInnerSanctumDullahanDragonStatueScript,
                    504,
                    0,
                    768,
                    FACING_EAST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    {SCENE_TABLE_END},
};

// The scene's other room's cues: none.
static LATE_DATA CUE AnemosInnerSanctumDullahanEmptyCues[] = {
    {CUE_TABLE_END},
};

// The scene's exits, the last room's floor for pushing, Move on each block and
// Hover on the blocks' metatiles.
static LATE_DATA CUE AnemosInnerSanctumDullahanCues[] = {
    {CUE_EXIT,
     1, CONDITION_ALWAYS,
     ANEMOS_INNER_SANCTUM_DULLAHAN_CONTIGO_GEOGLYPH_NORTHEAST},
    {CUE_EXIT,
     2, CONDITION_ALWAYS,
     ANEMOS_INNER_SANCTUM_DULLAHAN_ANEMOS_INNER_SANCTUM_GATE},
    {CUE_EXIT,
     3, CONDITION_ALWAYS,
     ANEMOS_INNER_SANCTUM_DULLAHAN_CONTIGO_GEOGLYPH_NORTH},
    {CUE_EXIT,
     4, CONDITION_ALWAYS,
     ANEMOS_INNER_SANCTUM_DULLAHAN_CONTIGO_GEOGLYPH_SOUTH},
    {CUE_EXIT,
     5, CONDITION_ALWAYS,
     ANEMOS_INNER_SANCTUM_DULLAHAN_ANEMOS_INNER_SANCTUM_CRACKED_FLOOR},
    {STEP_CUE_WALKING,
     METATILE_BEHAVIOR_ANEMOS_INNER_SANCTUM_DULLAHAN_BLOCK_FLOOR, CONDITION_ALWAYS,
     SCRIPT_REF(scAnemosInnerSanctumDullahanStepWhilePushing)},
    {STEP_CUE_WALKING,
     METATILE_BEHAVIOR_ANEMOS_INNER_SANCTUM_DULLAHAN_HOVER, CONDITION_ALWAYS,
     SCRIPT_REF(scAnemosInnerSanctumDullahanStepWhilePushing)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_SYMBOL_BLOCK_A, FLAG_SYMBOLS_LIT,
     SCRIPT_REF(scAnemosInnerSanctumDullahanMoveBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_SYMBOL_BLOCK_B, FLAG_SYMBOLS_LIT,
     SCRIPT_REF(scAnemosInnerSanctumDullahanMoveBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_SYMBOL_BLOCK_C, FLAG_SYMBOLS_LIT,
     SCRIPT_REF(scAnemosInnerSanctumDullahanMoveBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_SYMBOL_BLOCK_D, FLAG_SYMBOLS_LIT,
     SCRIPT_REF(scAnemosInnerSanctumDullahanMoveBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_SYMBOL_BLOCK_E, FLAG_SYMBOLS_LIT,
     SCRIPT_REF(scAnemosInnerSanctumDullahanMoveBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_SYMBOL_BLOCK_F, FLAG_SYMBOLS_LIT,
     SCRIPT_REF(scAnemosInnerSanctumDullahanMoveBlock)},
    {PSYNERGY_ANYWHERE(ABILITY_HOVER, PSYNERGY_PHASE_AFTER_CAST),
     METATILE_BEHAVIOR_ANEMOS_INNER_SANCTUM_DULLAHAN_HOVER, IF_FLAG_SET(FLAG_SYMBOLS_LIT),
     SCRIPT_REF(scAnemosInnerSanctumDullahanOpenTheWay)},
    {CUE_TABLE_END},
};
