// The Haures summon, and the open cylinder a summon's band is drawn on.

#include "../battle_effect_internal.h"
#include "../effect_canvas.h"
#include "../effect_models.h"
#include "../effect_pictures.h"
#include "../effect_sprites.h"
#include "../effect_summons.h"
#include "battle/battle_state.h"
#include "field/field_sprite.h"
#include "field/stubs.h"
#include "sprite_ids.h"

// Haures's scales as he charges, as he circles and as he opens.
extern const SCALE     HauresChargeScale;
extern const SCALE     HauresOrbitScale;
extern const SCALE     HauresOpeningScale;

// Haures's band mesh.
extern const Uint16    HauresBandMesh[];
// Haures's burst mesh.
extern const Uint16    HauresBurstMesh[];
// Haures: the particles, his scale, the wings' shapes and morphs, the parts and
// the bands.
extern const Uint8     HauresParticleX[];
extern const Sint32    HauresUnitScale[];
extern const Uint8     HauresMoundShapes[];
extern ROM_TABLE Uint8 HauresMoundMorphSteps[];
extern const Uint8     HauresPartPoints[];
extern const Uint8     HauresBandStarts[];

// Two corners of the mound: its upper edge, then its lower.
typedef struct MOUND_VERTEX
{
    MODEL_VERTEX upper;
    MODEL_VERTEX lower;
} MOUND_VERTEX;

// The rune, ChainTexture mirrored into its four quarters, laid in the map cell
// buffer past its first 16 KB, where the charge later keeps its sparks
// (EXTRA_PARTICLES).
#define HAURES_RUNE_PICTURE (RamMapMetatileBuffer + 16384)
// The mound strip's corners, rebuilt each tick from the morphing shapes.
extern MOUND_VERTEX HauresMoundCorners[];
extern const Uint16 HauresBodyPiecePoints[][2];

// Haures's coming lasts HAURES_COMING_TICKS unless A or B skips it, and the
// charge that follows HAURES_TICKS. In the coming the claw slashes across the
// rune at HAURES_SLASH_TICK, Haures rears at HAURES_REAR_TICK, and he dives
// away from HAURES_DIVE_TICK.
#define HAURES_COMING_TICKS       440
#define HAURES_TICKS              92
#define HAURES_SLASH_TICK         267
#define HAURES_REAR_TICK          277
#define HAURES_DIVE_TICK          397
// The coming's other moments. Drop i starts falling after tick i *
// HAURES_DROP_INTERVAL, and a whoosh plays as each lands, the first at
// HAURES_FIRST_LANDING. The red swirl opens at HAURES_SWIRL_TICK and comes up
// from dark over HAURES_SWIRL_FADE_IN ticks; a rumble plays at
// HAURES_RUMBLE_TICK. The pool heaves up through the mound's shapes from
// HAURES_MOUND_TICK and glows brighter a level a tick for the HAURES_GLOW_TICKS
// from HAURES_GLOW_TICK, while the cave's red rises a level every other tick
// for the HAURES_REDDEN_TICKS from HAURES_REDDEN_TICK. A clatter follows the
// slash at HAURES_CLATTER_TICK. From HAURES_CAVE_COOL_TICK the reddened cave
// cools, its red down a level every four ticks and its blue up one every eight.
#define HAURES_DROP_INTERVAL      26
#define HAURES_FIRST_LANDING      48
#define HAURES_SWIRL_TICK         47
#define HAURES_SWIRL_FADE_IN      64
#define HAURES_RUMBLE_TICK        140
#define HAURES_MOUND_TICK         74
#define HAURES_GLOW_TICK          236
#define HAURES_GLOW_TICKS         32
#define HAURES_REDDEN_TICK        242
#define HAURES_REDDEN_TICKS       22
#define HAURES_CLATTER_TICK       271
#define HAURES_CAVE_COOL_TICK     360
// Haures's sprites: the beast's eleven pieces (SPRITE_HAURES), four violet
// flames (SPRITE_HAURES_FLAME) and two drops (SPRITE_HAURES_DOT), then the
// 64x64 stamp. The coming shows only the first two pieces, its raised claw,
// until the tick he rears.
#define HAURES_BODY_PIECES        11
#define HAURES_CLAW_PIECES        2
#define HAURES_FIRST_FLAME        12
#define HAURES_FLAME_COUNT        4
#define HAURES_FIRST_DROP_SPRITE  16
#define HAURES_DROP_SPRITE_COUNT  2
#define HAURES_STAMP              18
// The drops: four fall one after another, drawn by the two drop sprites in
// turn, and land at HAURES_DROP_LAND_Y, each then bursting into a flame that
// plays its four pictures over HAURES_FLAME_TICKS.
#define HAURES_DROPS              4
#define HAURES_DROP_LAND_Y        120
#define HAURES_FLAME_TICKS        24
// The stamp's colours: OBJ palette HAURES_STAMP_PALETTE, a violet ramp the
// ember puffs are drawn in, each puff level a quarter of its own.
#define HAURES_STAMP_PALETTE      14
#define HAURES_STAMP_FIRST_COLOR  (HAURES_STAMP_PALETTE * PALETTE_COLORS)
// From HAURES_CLAW_RISE_TICK the claw rises out of the mound, and the stamp
// grows from its own size by HAURES_STAMP_GROWTH a tick in height and twice
// that across, to twice its height and four times its width.
#define HAURES_CLAW_RISE_TICK     150
// The claw speeds upward for its first HAURES_CLAW_LIFT_TICKS, drifts up and to
// the left for the HAURES_CLAW_DRIFT_TICKS from HAURES_CLAW_DRIFT_TICK, and
// swings up and to the right for the HAURES_CLAW_SWING_TICKS from
// HAURES_GLOW_TICK, slowing between.
#define HAURES_CLAW_LIFT_TICKS    10
#define HAURES_CLAW_DRIFT_TICK    210
#define HAURES_CLAW_DRIFT_TICKS   14
#define HAURES_CLAW_SWING_TICKS   4
#define HAURES_STAMP_GROWTH       564
// The ember puffs that rise in the stamp: EmberStreakSheet's six pictures,
// which take HAURES_PUFF_BYTES at the start of the effect's pictures, four
// ticks each.
#define HAURES_PUFFS              8
#define HAURES_PUFF_BYTES         6017
#define HAURES_PUFF_PICTURE_COUNT 6
#define HAURES_PUFF_PICTURE_TICKS 4
#define HAURES_PUFF_TICKS                                                      \
    (HAURES_PUFF_PICTURE_COUNT * HAURES_PUFF_PICTURE_TICKS)
// The mound: a strip of 32 points, upper and lower edge each, so 31 quads,
// first an ellipse HAURES_POOL_WIDTH across and twice HAURES_POOL_DEPTH tall
// whose points step HAURES_POOL_STEP round it.
#define HAURES_MOUND_POINTS    32
#define HAURES_MOUND_QUADS     (HAURES_MOUND_POINTS - 1)
#define HAURES_POOL_WIDTH      128
#define HAURES_POOL_DEPTH      18
#define HAURES_POOL_STEP       992
// The shapes the mound's upper edge morphs through in turn, HAURES_MOUND_POINTS
// heights each.
#define HAURES_MOUND_SHAPES    13
// The red swirl the mound stands on: tilted back about 22 degrees, turning and
// growing to HAURES_SWIRL_SCALE_MAX, where the mound grows to
// HAURES_MOUND_SCALE_MAX.
#define HAURES_SWIRL_TILT      4000
#define HAURES_SWIRL_SCALE_MAX (toFIXED(1875) / 2048)
#define HAURES_MOUND_SCALE_MAX (toFIXED(2423) / 4096)
// Where SwirlTexture, 64 x 64 and dimmed to half, is decoded in the effect's
// pictures.
#define HAURES_SWIRL_TEXTURE   16384
#define HAURES_SWIRL_WIDTH     64
#define HAURES_SWIRL_HEIGHT    64
// ChainTexture is a quarter of the rune, mirrored into the other three.
#define HAURES_CHAIN_WIDTH     64
#define HAURES_CHAIN_HEIGHT    64
// The canvas levels' colours: levels below HAURES_RED_LEVELS are red, the rest
// violet, from black to white.
#define HAURES_RED_LEVELS      32
// The cave turns red as Haures rears: its red raised by HAURES_CAVE_FADE_RED,
// its green and blue lowered by HAURES_CAVE_FADE_DARK.
#define HAURES_CAVE_FADE_RED   8
#define HAURES_CAVE_FADE_DARK  12
// The rune's scale on a tick: it holds its size at HAURES_RUNE_GROW_TICK until
// then, and from then grows a sixteenth a tick (its height; it is half as
// wide).
#define HAURES_RUNE_SCALE(tick)                                                \
    (((tick) - HAURES_RUNE_GROW_TICK) * (toFIXED(1) / 16)                      \
     + HAURES_RUNE_HELD_SCALE)
#define HAURES_RUNE_GROW_TICK     269
#define HAURES_RUNE_HELD_SCALE    (toFIXED(7567) / 4096)
// BlueArcSheetB's six arcs (BLUE_ARC_WIDTH by BLUE_ARC_HEIGHT), each laid in a
// texture HAURES_ARC_TEXTURE_WIDTH wide.
#define HAURES_ARCS               6
#define HAURES_ARC_TEXTURE_WIDTH  64
#define HAURES_ARC_TEXTURE_BYTES  (HAURES_ARC_TEXTURE_WIDTH * BLUE_ARC_HEIGHT)
// The shards the view breaks into as Haures rears: a row of HauresPartPoints
// each, its middle then its four corners in screen pixels. Each is built in the
// effect's pictures as its corners, then from HAURES_SHARD_MESHES its mesh: two
// faces and the empty one that ends it.
#define HAURES_SHARDS             31
#define HAURES_SHARD_ROW          10
#define HAURES_SHARD_CORNERS      4
#define HAURES_SHARD_CORNER_BYTES (HAURES_SHARD_CORNERS * sizeof(MODEL_VERTEX))
#define HAURES_SHARD_MESHES       2048
#define HAURES_SHARD_MESH_BYTES   12
// Face `face` of shard j's mesh: its three corners, then a byte no face sets.
#define SHARD_FACE(mesh, j, face)                                              \
    ((mesh) + (j) * HAURES_SHARD_MESH_BYTES + (face) * 4)
// The point the shards fly apart from: the right edge of the view, whose width
// the canvas halves, at its middle height. Each shard starts a sixteenth of a
// pixel a tick across (toFIXED(1) >> (16 - HAURES_SHATTER_SPREAD_X_SHIFT)) and
// a sixty-fourth up or down for each pixel it lies from it.
#define HAURES_SHATTER_X              120
#define HAURES_SHATTER_Y              60
#define HAURES_SHATTER_SPREAD_X_SHIFT 12
// A shard is drawn while its middle is no more than HAURES_SHARD_REACH outside
// the view.
#define HAURES_SHARD_REACH            16
// As Haures dives away up and to the left, each tick adds to his speed a
// quarter of a pixel a tick more than the one before (toFIXED(1) >> (16 -
// HAURES_DIVE_PULL_X_SHIFT)); the eighth more that would lift him goes unused.
#define HAURES_DIVE_PULL_X_SHIFT      14
#define HAURES_DIVE_PULL_Y_SHIFT      13
// The charge's sparks: HAURES_SPARKS_PER_TICK start each tick of the first two
// passes, each living HAURES_SPARK_LIFE ticks.
#define HAURES_SPARK_COUNT            512
#define HAURES_SPARKS_PER_TICK        12
#define HAURES_SPARK_LIFE             16
// Haures charges through the foes three times, a pass every
// HAURES_CHARGE_PASS_TICKS: from the right, from the left drawn mirrored, then
// from the right again.
#define HAURES_CHARGE_PASS_TICKS      20
// Each of the first two passes' streaks of fire lasts HAURES_STREAK_TICKS from
// its HauresBandStarts tick, swelling and narrowing again over half a turn of a
// sine.
#define HAURES_STREAK_TICKS           16
// The second pass's streaks of fire slash at about 56 degrees, where the
// first's slash at -45.
#define HAURES_SECOND_BAND_ROLL       10192
// The band that opens across the canvas from tick 56, HAURES_BAND_INSET in from
// each side, its edges HAURES_BAND_REACH above and below its middle.
#define HAURES_BAND_INSET             4
#define HAURES_BAND_MIDDLE            60
#define HAURES_BAND_REACH             80

// Haures: in a blue cavern four drops fall and burst into violet flames, a red
// swirl opens on the ground and a dark pool on it heaves up into a mound; the
// beast's claw rises from it in violet flame, a rune flashes as the claw
// slashes, and the dark breaks into shards to show him circling in a reddened
// cave; then he charges through the foes three times in streaks of fire that
// end in a flash of light.
//
// Abilities: Haures.
void btEffectRunHaures(BATTLE_EFFECT_PARM *args)
{
    BATTLE_STATE            *battle;
    Uint8                   *canvas;
    BATTLE_EFFECT_STATE     *state;
    DRAW_RECTANGLE           draw[2];
    Sint32                   tick;
    Uint8                   *sprites;
    BATTLE_BACKGROUND_STATE *background;
#if FIX_UNINITIALIZED_READ
    VECTOR2 pos      = {0, 0};
    VECTOR2 velocity = {0, 0};
#else
    VECTOR2 pos;
    VECTOR2 velocity;
#endif
    Sint32        morph;
    Sint32        morphStep;
    Sint32        dived;
    Sint32        i;
    Sint32        dropPlace[4];
    FIXED         bodyPlace[4];
    SCALE         riseScale;
    SCALE         chargeScale;
    SCALE         orbitScale;
    MODEL_TEXTURE texture;
    MODEL_TEXTURE burstTexture;
    MODEL_TEXTURE wideTexture;
    MODEL_TEXTURE bandTexture;
    FIELD_SPR    *sprite;
    const Uint8  *particleX;
    Uint8        *buf;
    Uint8        *shades;
    Uint16       *dest;

    buf        = MapGridMetatileBuffer;
    shades     = HauresMoundShades;
    battle     = RamHeapSlots->battleState;
    canvas     = RamHeapSlots->battleCanvas;
    state      = RamHeapSlots->battleEffect;
    sprites    = RamHeapSlots->battleSheet;
    background = RamHeapSlots->battleBg;
    btEffectStartCanvasLayer(0);
    btEffectConfigureEffectDisplay();
    PLTT_BACKDROP       = 0;
    BG_PLTT_COLOR(0, 1) = 0;
    state->transferMode = CANVAS_COPY;
    slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);
    btEffectWipeCanvas(CANVAS_WIPE_ACROSS, CANVAS_WIPE_FILL);
    REG_BLDCNT             = BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
    REG_BG2X               = Q_8_8(4);
    ProjectionWork.centerY = SUMMON_PROJECTION_CENTER_Y;
    btEffectShowLivingTargets(state->args);
    background->busy  = 1;
    BgScrollWork[1].x = 0;
    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_CLEAR, 0);
    slSetEvent(btEffectProcessPendingStampTransfer, EVENT_PASS_VBLANK);
    morph     = 0;
    morphStep = 0;
    dived     = 0;
    btEffectCreateSprites(HAURES_CLAW_PIECES, SPRITE_HAURES, 2);
    for (i = 0; i != HAURES_FLAME_COUNT; i++)
    {
        sprite = (FIELD_SPR *)fdSpriteCreateStub(SPRITE_HAURES_FLAME);
        state->sprites[HAURES_FIRST_FLAME + i] = sprite;
        if (sprite != NULL)
        {
            sprite->flags = 0;
            fdSpriteStartAnimationStub(sprite, 0);
            {
                FIELD_SPR *added  = state->sprites[HAURES_FIRST_FLAME + i];

                added->priority   = 1;
                added->objectMode = OBJ_MODE_SEMI_TRANSPARENT;
            }
        }
    }
    for (i = 0; i != HAURES_DROP_SPRITE_COUNT; i++)
    {
        sprite = (FIELD_SPR *)fdSpriteCreateStub(SPRITE_HAURES_DOT);
        state->sprites[HAURES_FIRST_DROP_SPRITE + i] = sprite;
        if (sprite != NULL)
        {
            sprite->flags = 0;
            fdSpriteStartAnimationStub(sprite, 0);
            {
                FIELD_SPR *added = state->sprites[HAURES_FIRST_DROP_SPRITE + i];

                added->priority  = 1;
            }
        }
    }
    sprite = btEffectSpriteCreateWithTiles(
        64, 64, OBJ_SIZE_64X64 | OBJ_256_COLORS, 0);
    ((FIELD_SPR **)state->sprites)[HAURES_STAMP] = sprite;
    sprite->objectMode                           = OBJ_MODE_SEMI_TRANSPARENT;
    STAMP_TILES(state) = VramCacheEntries[sprite->slot].offset + OBJ_VRAM0;
    {
        Uint8 *picture = state->sheet;

        btResourceLoadAndDecompress(RESOURCE_CHAIN_TEXTURE, picture, 0, 0);
        btPictureMirrorIntoQuadrants(picture,
                                     HAURES_RUNE_PICTURE,
                                     HAURES_CHAIN_WIDTH,
                                     HAURES_CHAIN_HEIGHT);
        btResourceLoadAndDecompress(RESOURCE_EMBER_STREAK_SHEET, picture, 1, 0);
        for (i = 0; i != HAURES_PUFF_BYTES; i++, picture++)
        {
            Uint8 level = *picture;

            if (level != 0)
            {
                *picture = (level >> 2) + HAURES_STAMP_FIRST_COLOR;
            }
        }
    }
    {
        Uint32 *words;
        Uint32  mask;

        btResourceLoadAndDecompress(
            RESOURCE_SWIRL_TEXTURE,
            words = (Uint32 *)(state->sheet + HAURES_SWIRL_TEXTURE),
            0,
            0);
        // Halves the swirl's levels four pixels at a time.
        mask = PIXELS_8BPP(0x7f);
        for (i = 0; i != PICTURE_BYTES(HAURES_SWIRL) / 4; i++)
        {
            words[i] = (words[i] >> 1) & mask;
        }
    }
    for (i = 0; i != HAURES_MOUND_QUADS; i++)
    {
        HauresMoundStrip[i * 8 + 0] = i * 2;
        HauresMoundStrip[i * 8 + 1] = i * 2 + 1;
        HauresMoundStrip[i * 8 + 2] = i * 2 + 2;
        HauresMoundStrip[i * 8 + 4] = i * 2 + 1;
        HauresMoundStrip[i * 8 + 5] = i * 2 + 3;
        HauresMoundStrip[i * 8 + 6] = i * 2 + 2;
    }
    // The strip ends with a face of no corners, cleared through the end's own
    // name.
    HauresMoundStripEnd[0] = 0;
    HauresMoundStripEnd[1] = 0;
    HauresMoundStripEnd[2] = 0;
    {
        dest = (Uint16 *)&BG_PLTT_COLOR(0, 1);

        for (i = 1; i != SHEET_PALETTE_COLORS; i++)
        {
            Sint32 b;
            Sint32 r;
            Sint32 g;

            if (i < HAURES_RED_LEVELS)
            {
                b = 0;
                g = 0;
                r = i;
                if (i < 0)
                {
                    r = 0;
                }
                *dest = r;
            }
            else
            {
                Sint32 t = i - HAURES_RED_LEVELS;

                b        = t * 4;
                g        = t;
                r        = b;
                if (r > RGB_LEVEL_MAX)
                {
                    r = RGB_LEVEL_MAX;
                }
                if (b > RGB_LEVEL_MAX)
                {
                    b = RGB_LEVEL_MAX;
                }
            }
            *dest++ = RGB(r, g, b);
        }
    }
    {
        dest = (Uint16 *)&OBJ_PLTT_COLOR(HAURES_STAMP_PALETTE, 0);

        for (i = 0; i != PALETTE_COLORS; i++, dest++)
        {
            Sint32 b = i * 3 + 2;
            Sint32 r = i * 2 + 2;

            if (r > RGB_LEVEL_MAX)
            {
                r = RGB_LEVEL_MAX;
            }
            if (b > RGB_LEVEL_MAX)
            {
                b = RGB_LEVEL_MAX;
            }
            *dest = RGB(r, i + 2, b);
        }
    }
    btBackgroundLoadStub(
        BATTLE_BACKGROUND_FIXED, RESOURCE_MOSS_CAVE_BACKDROP, 0);
    // The coming, which A or B skips.
    tick = 0;
    if (!(PerWork.repeat & (KEY_A | KEY_B)))
    {
        do
        {
            Sint32 slash = tick - HAURES_SLASH_TICK;

            if (tick == 0)
            {
                state->transferValue = tick;
                pos.x                = toFIXED(108);
                pos.y                = toFIXED(120);
                velocity.x           = 0;
                velocity.y           = 0;
                slWordsCopyEntry((void *)&BG_PLTT_COLOR(6, 0),
                                 battle->palette,
                                 sizeof(battle->palette));
                {
                    Uint8 *shade = shades;

                    for (i = 0; i != HAURES_MOUND_QUADS; i++, shade += 2)
                    {
                        shade[0] = 1;
                        shade[1] = 1;
                    }
                }
                particleX = HauresParticleX;
                {
                    PARTICLE *p = state->particles;

                    for (i = 0; i != HAURES_DROPS; i++, p++, particleX++)
                    {
                        p->x         = toFIXED(*particleX);
                        p->y         = toFIXED(16);
                        p->velocityX = 0;
                        p->velocityY = 0;
                        p->variant   = 0;
                    }
                }
                for (i = 0; i != HAURES_PUFFS; i++)
                {
                    PARTICLE *p  = &state->particles[i + HAURES_DROPS];
                    p->x         = (slRandom() & 15) + 24;
                    p->y         = slRandom() & 7;
                    p->variant   = i * 3;
                    p->velocityX = 0;
                    p->velocityY = 0;
                }
                // DEAD: the last particle is placed and nothing reads it; the
                // ROM keeps its stores.
                {
                    PARTICLE *p =
                        &state->particles[ARRAY_COUNT(state->particles) - 1];

                    p->x       = toFIXED(60);
                    p->y       = toFIXED(112);
                    p->variant = 0;
                }
                for (i = 0; i != HAURES_MOUND_POINTS; i++)
                {
                    HauresMoundCorners[i].upper.x = FIXEDtoINT(-(
                        slCos(i * HAURES_POOL_STEP) * (HAURES_POOL_WIDTH / 2)));
                    HauresMoundCorners[i].upper.y = FIXEDtoINT(
                        -(slSin(i * HAURES_POOL_STEP) * HAURES_POOL_DEPTH));
                    // DEAD: lower.x is set again two lines on; the ROM keeps
                    // this store.
                    HauresMoundCorners[i].lower.x = i * 4 - 64;
                    HauresMoundCorners[i].upper.z = 0;
                    HauresMoundCorners[i].lower.x = FIXEDtoINT(-(
                        slCos(i * HAURES_POOL_STEP) * (HAURES_POOL_WIDTH / 2)));
                    HauresMoundCorners[i].lower.y =
                        (Uint32)(slSin(i * HAURES_POOL_STEP)
                                 * (HAURES_POOL_DEPTH / 2))
                        / (toFIXED(1) / 2);
                    HauresMoundCorners[i].lower.z = 0;
                }
            }
            // The cave comes up out of the dark over the first 32 ticks, its
            // blue faster than its red and green.
            if ((Uint32)tick <= 31)
            {
                Sint32 level = tick * 2 / 3 - 35;

                btPaletteBrightenSavedBattleBg(level, level, tick - 35);
            }
            if ((Uint32)(tick - HAURES_REDDEN_TICK) < HAURES_REDDEN_TICKS
                && (tick & 1))
            {
                btPaletteBrightenBattleBg(1, 0, 0);
            }
            if (tick == HAURES_REAR_TICK)
            {
                btPaletteBrightenSavedBattleBg(HAURES_CAVE_FADE_RED,
                                               -HAURES_CAVE_FADE_DARK,
                                               -HAURES_CAVE_FADE_DARK);
            }
            if (tick >= HAURES_CAVE_COOL_TICK)
            {
                btPaletteBrightenSavedBattleBg(
                    HAURES_CAVE_FADE_RED - (tick - HAURES_CAVE_COOL_TICK) / 4,
                    -HAURES_CAVE_FADE_DARK,
                    (tick - HAURES_CAVE_COOL_TICK) / 8 - HAURES_CAVE_FADE_DARK);
            }
            // A whoosh as each drop lands.
            if (tick == HAURES_FIRST_LANDING)
            {
                slSoundPlayStub(SE_WHOOSH);
            }
            if (tick == HAURES_FIRST_LANDING + HAURES_DROP_INTERVAL)
            {
                slSoundPlayStub(SE_WHOOSH);
            }
            if (tick == HAURES_FIRST_LANDING + HAURES_DROP_INTERVAL * 2)
            {
                slSoundPlayStub(SE_WHOOSH);
            }
            if (tick == HAURES_FIRST_LANDING + HAURES_DROP_INTERVAL * 3)
            {
                slSoundPlayStub(SE_WHOOSH);
            }
            if (tick == HAURES_RUMBLE_TICK)
            {
                slSoundPlayStub(SE_RUMBLE);
            }
            if (tick < HAURES_SLASH_TICK)
            {
                // DEAD: tick <= 639 always holds here; the ROM keeps the
                // compare.
                if (tick <= 639)
                {
                    // The drops fall one after another, each bursting into a
                    // flame where it lands.
                    dropPlace[1] = 0;
                    dropPlace[3] = 0;
                    {
                        PARTICLE *p = state->particles;

                        for (i = 0; i != HAURES_DROPS; i++, p++)
                        {
                            if (tick > i * HAURES_DROP_INTERVAL)
                            {
                                if (p->variant == 0)
                                {
                                    dropPlace[0] = p->x;
                                    dropPlace[2] = p->y;
                                    fdRenderApplyProjectedPlacementStub(
                                        state->sprites[HAURES_FIRST_DROP_SPRITE
                                                       + (i & 1)],
                                        dropPlace,
                                        HauresUnitScale,
                                        0);
                                    btParticleAdvanceWithGravity2D(
                                        p, 63, toFIXED(1) / 8);
                                    if (FIXED_INTEGER_PART(p->y)
                                        >= HAURES_DROP_LAND_Y)
                                    {
                                        p->variant = 1;
                                    }
                                }
                                else if (p->variant < HAURES_FLAME_TICKS)
                                {
                                    dropPlace[0] = p->x;
                                    dropPlace[2] = p->y;
                                    fdSpriteStartAnimationStub(
                                        state->sprites[HAURES_FIRST_FLAME
                                                       + (i & 1)],
                                        (p->variant / 6) & 3);
                                    fdRenderApplyProjectedPlacementStub(
                                        state->sprites[HAURES_FIRST_FLAME
                                                       + (i & 1)],
                                        dropPlace,
                                        HauresUnitScale,
                                        0);
                                    p->variant++;
                                }
                            }
                        }
                    }
                }
                // The red swirl turns on the ground under the dark pool, which
                // heaves up through the mound's shapes and then glows.
                if (tick >= HAURES_SWIRL_TICK)
                {
                    RENDER_MODEL *model;
                    void         *vertices;
                    Sint32        age;
                    Sint32        shade;
                    Sint32        scale;
                    Uint8        *strip = HauresMoundStrip;

                    vertices            = slHeapAllocateEWRAM(32);
                    model               = btRenderAllocateModelList(1);
                    texture.logWidth    = 6;
                    age                 = tick - HAURES_SWIRL_TICK;
                    texture.logHeight   = 6;
                    texture.pixels      = state->sheet + HAURES_SWIRL_TEXTURE;
                    shade = tick - (HAURES_SWIRL_TICK + HAURES_SWIRL_FADE_IN);
                    if (shade > 0)
                    {
                        shade = 0;
                    }
                    model->kind     = MODEL_SHADED_MAX;
                    model->shade    = shade;
                    model->texture  = &texture;
                    model->mesh     = BattleEffectSquareMesh;
                    model->vertices = vertices;
                    slInitMatrix();
                    slTranslate(0, toFIXED(36), 0);
                    slRotX(HAURES_SWIRL_TILT);
                    slRotY(-age << 8);
                    scale = age * (toFIXED(1) / 64);
                    if (scale > HAURES_SWIRL_SCALE_MAX)
                    {
                        scale = HAURES_SWIRL_SCALE_MAX;
                    }
                    slMatrixScaleUniform(scale);
                    btRenderTransformVertices(
                        BattleEffectGroundSquareCorners, vertices, 4);
                    btRenderDrawModelList(model);
                    // DEAD: a second square, textured from the sprite sheet
                    // past where ChainTexture was decoded, is set up and never
                    // drawn, the mound's settings replacing it before the draw;
                    // the ROM keeps its stores.
                    texture.logWidth  = 5;
                    texture.logHeight = 5;
                    texture.pixels = state->sheet + PICTURE_BYTES(HAURES_CHAIN);
                    model->kind    = MODEL_SHADED;
                    model->texture = &texture;
                    model->mesh    = BattleEffectSmallSquareMeshReversed;
                    model->vertices = vertices;
                    model->shade    = shade;
                    slInitMatrix();
                    slTranslate(0, toFIXED(36), 0);
                    scale = age * 3 * (toFIXED(1) / 256) + toFIXED(1) / 64;
                    if (scale > HAURES_MOUND_SCALE_MAX)
                    {
                        scale = HAURES_MOUND_SCALE_MAX;
                    }
                    slMatrixScaleUniform(scale);
                    if (tick >= HAURES_MOUND_TICK)
                    {
                        Sint32        shape;
                        Sint32        nextShape;
                        Sint32        step;
                        Sint32        next;
                        MOUND_VERTEX *mound = HauresMoundCorners;

                        if (tick == HAURES_MOUND_TICK)
                        {
                            morph     = 0;
                            morphStep = 0;
                        }
                        shape     = morph % HAURES_MOUND_SHAPES;
                        next      = morph + 1;
                        nextShape = next % HAURES_MOUND_SHAPES;
                        step      = morphStep;
                        morphStep = step + 1;
                        if (morphStep == HauresMoundMorphSteps[shape])
                        {
                            morphStep = 0;
                            morph     = next;
                        }
                        for (i = 0; i != HAURES_MOUND_POINTS; i++)
                        {
                            mound[i].upper.y = -(
                                HauresMoundShapes[i
                                                  + shape * HAURES_MOUND_POINTS]
                                + step
                                      * (HauresMoundShapes
                                             [i
                                              + nextShape * HAURES_MOUND_POINTS]
                                         - HauresMoundShapes
                                             [i + shape * HAURES_MOUND_POINTS])
                                      / HauresMoundMorphSteps[shape]);
                        }
                        for (i = 0; i != HAURES_MOUND_POINTS; i++)
                        {
                            HauresMoundCorners[i].upper.x = i * 4 - 64;
                        }
                    }
                    model->flags    = 0;
                    model->kind     = MODEL_SOLID;
                    model->mesh     = (const Uint16 *)strip;
                    model->vertices = (Sint16 *)buf;
                    if ((Uint32)(tick - HAURES_GLOW_TICK) < HAURES_GLOW_TICKS)
                    {
                        Sint32 glow = tick - (HAURES_GLOW_TICK - 1);

                        for (i = 0; i != HAURES_MOUND_QUADS; i++)
                        {
                            HauresMoundShades[i * 2]     = glow;
                            HauresMoundShades[i * 2 + 1] = glow;
                        }
                    }
                    // A solid model's shade is the address of its faces'
                    // colours, a byte each.
                    model->shade = (long)shades;
                    btRenderTransformVertices(
                        HauresMoundCorners, buf, HAURES_MOUND_POINTS * 2);
                    btRenderDrawModelList(model);
                    slHeapRelease(model);
                    slHeapRelease(vertices);
                }
                riseScale    = HauresChargeScale;
                bodyPlace[3] = 0;
                // The claw rises out of the mound amid violet puffs of embers.
                if (tick > HAURES_CLAW_RISE_TICK - 1)
                {
                    pos.x += velocity.x;
                    pos.y += velocity.y;
                    if (tick < HAURES_CLAW_RISE_TICK + HAURES_CLAW_LIFT_TICKS)
                    {
                        velocity.y += -toFIXED(1) / 4;
                    }
                    else if ((Uint32)(tick - HAURES_CLAW_DRIFT_TICK)
                             < HAURES_CLAW_DRIFT_TICKS)
                    {
                        velocity.x += -toFIXED(1) / 32;
                        velocity.y += -toFIXED(1) / 16;
                    }
                    else if ((Uint32)(tick - HAURES_GLOW_TICK)
                             < HAURES_CLAW_SWING_TICKS)
                    {
                        velocity.x += toFIXED(1) / 8;
                        velocity.y += -toFIXED(1) / 4;
                    }
                    velocity.x  = velocity.x * 60 / DAMPING_SCALE;
                    velocity.y  = velocity.y * 60 / DAMPING_SCALE;
                    riseScale.x = toFIXED(1);
                    riseScale.y = toFIXED(1);
                    for (i = 0; i != HAURES_CLAW_PIECES; i++)
                    {
                        bodyPlace[0] = pos.x;
                        bodyPlace[1] = toFIXED(272) - (pos.y + i * toFIXED(32));
                        bodyPlace[2] = toFIXED(256);
                        fdRenderApplyProjectedPlacementStub(
                            state->sprites[i],
                            bodyPlace,
                            (Sint32 *)&riseScale,
                            0);
                    }
                    if ((Uint32)(tick - HAURES_CLAW_RISE_TICK)
                        < HAURES_SLASH_TICK - HAURES_CLAW_RISE_TICK)
                    {
                        btEffectBuildBlitter(HEAP_SLOT_RAM_CODE_PAIRED,
                                             6,
                                             6,
                                             EFFECT_CLIP_BOUNDS,
                                             BLITTER_MAX);
                        draw[1] = RamHeapSlots->ramCodePaired;
                        for (i = 0; i != HAURES_PUFFS; i++)
                        {
                            PARTICLE *p = &state->particles[i + HAURES_DROPS];
                            Sint32    picture =
                                (p->variant / HAURES_PUFF_PICTURE_TICKS)
                                % HAURES_PUFF_PICTURE_COUNT;
                            Uint8 *src =
                                state->sheet
                                + BattleEffectEmberStreakPictures[picture];
                            Uint32 width =
                                BattleEffectEmberStreakPictureWidths[picture];

                            draw[1](
                                STAMP_CANVAS(state),
                                src,
                                p->x - (width >> 1),
                                p->y
                                    + BattleEffectEmberStreakPictureBiasY
                                        [picture],
                                width,
                                BattleEffectEmberStreakPictureHeights[picture]);
                            if (++p->variant == HAURES_PUFF_TICKS)
                            {
                                p->variant = 0;
                                p->x       = (slRandom() & 15) + 24;
                                p->y       = slRandom() & 7;
                            }
                        }
                        slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
                    }
                    riseScale.x = (tick - HAURES_CLAW_RISE_TICK)
                                    * (HAURES_STAMP_GROWTH * 2)
                                + toFIXED(1);
                    if (riseScale.x > toFIXED(4))
                    {
                        riseScale.x = toFIXED(4);
                    }
                    riseScale.y =
                        (tick - HAURES_CLAW_RISE_TICK) * HAURES_STAMP_GROWTH
                        + toFIXED(1);
                    if (riseScale.y > toFIXED(2))
                    {
                        riseScale.y = toFIXED(2);
                    }
                    bodyPlace[0] = pos.x;
                    bodyPlace[1] = toFIXED(120) - pos.y;
                    bodyPlace[2] = toFIXED(128);
                    fdRenderApplyProjectedPlacementStub(
                        state->sprites[HAURES_STAMP],
                        bodyPlace,
                        (Sint32 *)&riseScale,
                        0);
                }
            }
            if (tick == HAURES_SLASH_TICK)
            {
                slSoundPlayStub(SE_POWER_UP);
            }
            if (tick == HAURES_CLATTER_TICK)
            {
                slSoundPlayStub(SE_CLATTER);
            }
            // The rune flashes and grows behind the dark, and for six ticks the
            // claw slashes across it, one of BlueArcSheetB's arcs a tick.
            if ((Uint32)slash <= 9)
            {
                RENDER_MODEL *model;
                void         *vertices;
                Sint32        scale;

                if (tick == HAURES_SLASH_TICK)
                {
                    Uint16 *dest = (Uint16 *)&BG_PLTT_COLOR(0, 1);

                    // DEAD: a ramp of reds that MarsDjinnSheet's colours
                    // replace before the tick shows it; the ROM keeps its loop.
                    for (i = 1; i != SHEET_PALETTE_COLORS; i++)
                    {
                        Sint32 red = i;

                        if (red > RGB_LEVEL_MAX)
                        {
                            red = RGB_LEVEL_MAX;
                        }
                        if (red < 0)
                        {
                            red = 0;
                        }
                        *dest++ = red;
                    }
                    btResourceLoadAndDecompress(
                        RESOURCE_BLUE_ARC_SHEET_B, state->sheet, 1, 0);
                    slWordsCopyEntry(
                        (void *)BG_PLTT,
                        slResourceGetTableEntry(RESOURCE_MARS_DJINN_SHEET),
                        SHEET_PALETTE_BYTES);
                    EFFECT_SET_TRANSFER(
                        state, CANVAS_COPY_AND_CLEAR, CANVAS_FILL_WORD(1));
                }
                vertices               = slHeapAllocateEWRAM(32);
                model                  = btRenderAllocateModelList(1);
                burstTexture.logWidth  = 7;
                burstTexture.logHeight = 7;
                burstTexture.pixels    = HAURES_RUNE_PICTURE;
                model->shade           = 0;
                model->kind            = MODEL_SHADED_ADDITIVE;
                model->texture         = &burstTexture;
                model->mesh            = BattleEffectLargeSquareMesh;
                model->vertices        = vertices;
                slInitMatrix();
                slTranslate(0, -toFIXED(4), 0);
                scale = HAURES_RUNE_HELD_SCALE;
                if (tick >= HAURES_RUNE_GROW_TICK)
                {
                    scale = HAURES_RUNE_SCALE(tick);
                }
                slScale(scale >> 1, scale, scale >> 1);
                btRenderTransformVertices(
                    BattleEffectSquareCorners, vertices, 4);
                btRenderDrawModelList(model);
                if ((Uint32)slash <= 5)
                {
                    Sint32 j;

                    slWordsClear(buf, PICTURE_BYTES(BLUE_ARC));
                    for (j = 0; j != BLUE_ARC_HEIGHT; j++)
                    {
                        Sint32 m;

                        for (m = 0; m != BLUE_ARC_WIDTH; m++)
                        {
                            buf[j * HAURES_ARC_TEXTURE_WIDTH + m] =
                                state->sheet[slash * PICTURE_BYTES(BLUE_ARC)
                                             + j * BLUE_ARC_WIDTH + m];
                        }
                    }
                    if ((Uint32)(tick - HAURES_SLASH_TICK) <= 5)
                    {
                        burstTexture.logWidth  = 6;
                        burstTexture.logHeight = 7;
                        burstTexture.pixels    = buf;
                        model->mesh            = HauresBurstMesh;
                        slInitMatrix();
                        slTranslate(0, -toFIXED(4), 0);
                        slScale(toFIXED(1.69483), toFIXED(2.61036), toFIXED(2));
                        btRenderTransformVertices(
                            BattleEffectSquareCorners, vertices, 4);
                        btRenderDrawModelList(model);
                    }
                }
                slHeapRelease(model);
                slHeapRelease(vertices);
            }
            // Haures rears: the dark breaks into shards that fly apart, and he
            // circles in the reddened cave until, from HAURES_DIVE_TICK, he
            // dives away.
            if (tick >= HAURES_REAR_TICK)
            {
                RENDER_MODEL *model;
                void         *vertices;
                Uint8        *cells;
                Uint8        *mesh;

                if (tick == HAURES_REAR_TICK)
                {
                    const Uint8 *points;

                    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_CLEAR, 0);
                    dived = 1;
                    fdSpriteDestroyStub(state->sprites[0]);
                    fdSpriteDestroyStub(state->sprites[1]);
                    for (i = 0; i != HAURES_FLAME_COUNT; i++)
                    {
                        fdSpriteDestroyStub(
                            state->sprites[HAURES_FIRST_FLAME + i]);
                    }
                    for (i = 0; i != HAURES_DROP_SPRITE_COUNT; i++)
                    {
                        fdSpriteDestroyStub(
                            state->sprites[HAURES_FIRST_DROP_SPRITE + i]);
                    }
                    fdSpriteDestroyStub(state->sprites[HAURES_STAMP]);
                    btEffectCreateSprites(HAURES_BODY_PIECES, SPRITE_HAURES, 2);
                    points = HauresPartPoints;
                    {
                        PARTICLE *p = state->particles;

                        for (i = 0; i != HAURES_SHARDS;
                             i++, points += HAURES_SHARD_ROW, p++)
                        {
                            Sint32 x = points[0] >> 1;
                            Sint32 y = points[1];

                            p->x     = toFIXED(x);
                            p->y     = toFIXED(y);
                            {
                                Sint32 velocityY =
                                    (HAURES_SHATTER_Y - y) * (toFIXED(1) / 64);

                                p->velocityX = (x - HAURES_SHATTER_X)
                                            << HAURES_SHATTER_SPREAD_X_SHIFT;
                                p->velocityY = velocityY;
                            }
                            p->z          = 0;
                            p->velocityX += ((slRandom() & 31) - 16) << 13;
                            p->velocityY += ((slRandom() & 31) - 16) << 13;
                            p->velocityZ  = (slRandom() & 127) * 5 + 640;
                            if (slRandom() & 1)
                            {
                                p->velocityZ = -p->velocityZ;
                            }
                        }
                    }
                    velocity.x = 0;
                }
                BgScrollWork[1].x -= 12;
                orbitScale         = HauresOrbitScale;
                bodyPlace[3]       = 0;
                pos.x              = (slSin(tick << 9) << 3) + toFIXED(108);
                pos.y              = toFIXED(56) - (slCos(tick << 9) << 3);
                if (tick >= HAURES_DIVE_TICK)
                {
                    velocity.x -= (tick - HAURES_DIVE_TICK)
                               << HAURES_DIVE_PULL_X_SHIFT;
                    pos.x      += velocity.x;
                    velocity.y -= (tick - HAURES_DIVE_TICK)
                               << HAURES_DIVE_PULL_Y_SHIFT;
                    // BUG: the fall adds the horizontal speed; velocity.y is
                    // never used.
#if FIX_HAURES_DIVE_VERTICAL_SPEED
                    pos.y += velocity.y;
#else
                    pos.y += velocity.x;
#endif
                }
                for (i = 0; i != HAURES_BODY_PIECES; i++)
                {
                    bodyPlace[0] = toFIXED(HauresBodyPiecePoints[i][0]) + pos.x;
                    bodyPlace[1] =
                        toFIXED(272)
                        - (toFIXED(HauresBodyPiecePoints[i][1]) + pos.y);
                    bodyPlace[2] = toFIXED(256);
                    fdRenderApplyProjectedPlacementStub(
                        state->sprites[i], bodyPlace, (Sint32 *)&orbitScale, 0);
                }
                vertices = slHeapAllocateEWRAM(32);
                model    = btRenderAllocateModelList(1);
                cells    = state->sheet;
                mesh     = state->sheet + HAURES_SHARD_MESHES;
                if (tick == HAURES_REAR_TICK)
                {
                    Sint32 j;

                    for (j = 0; j != HAURES_SHARDS; j++)
                    {
                        for (i = 0; i != HAURES_SHARD_CORNERS; i++)
                        {
                            MODEL_VERTEX *corner = (MODEL_VERTEX *)cells
                                                 + j * HAURES_SHARD_CORNERS + i;

                            corner->z = 0;
                            corner->x = HauresPartPoints[j * HAURES_SHARD_ROW
                                                         + i * 2 + 2]
                                      - HauresPartPoints[j * HAURES_SHARD_ROW];
                            corner->y =
                                HauresPartPoints[j * HAURES_SHARD_ROW + i * 2
                                                 + 3]
                                - HauresPartPoints[j * HAURES_SHARD_ROW + 1];
                        }
                        SHARD_FACE(mesh, j, 0)[1] = 1;
                        SHARD_FACE(mesh, j, 0)[2] = 2;
                        SHARD_FACE(mesh, j, 1)[1] = 2;
                        SHARD_FACE(mesh, j, 1)[2] = 3;
                        SHARD_FACE(mesh, j, 0)[0] = 0;
                        SHARD_FACE(mesh, j, 1)[0] = 0;
                        SHARD_FACE(mesh, j, 2)[0] = 0;
                        SHARD_FACE(mesh, j, 2)[1] = 0;
                        SHARD_FACE(mesh, j, 2)[2] = 0;
                    }
                }
                // DEAD: the shards are solid and draw no texture; the ROM keeps
                // the stores that set one up.
                wideTexture.logWidth  = 8;
                wideTexture.logHeight = 7;
                wideTexture.pixels    = buf;
                model->kind           = MODEL_SOLID;
                model->texture        = &wideTexture;
                model->vertices       = vertices;
                // The shards' colours, a byte a face, as the mound's.
                model->shade          = (long)shades;
                {
                    // FAKEMATCH(dead): a never-true test of the byte scroll.
                    // Both loads of HauresMoundShades survive 17.lreg. Without
                    // the block boundary, 18.greg replaces the loop's load
                    // into r3 with a copy of r0 from the store to model->shade.
                    Sint32 scroll = model->scrollU;

                    if (scroll > 255)
                    {
                        i = 0;
                    }
                }
                for (i = 0; i != HAURES_SHARDS; i++)
                {
                    HauresMoundShades[i] = 1;
                }
                for (i = 0; i != HAURES_SHARDS; i++)
                {
                    PARTICLE *p = &state->particles[i];
                    model->mesh =
                        (const Uint16 *)(mesh + i * HAURES_SHARD_MESH_BYTES);
                    if ((Uint32)(FIXED_INTEGER_PART(p->x) + HAURES_SHARD_REACH)
                            <= DISPLAY_WIDTH / 2 + 2 * HAURES_SHARD_REACH
                        && FIXEDtoINT(p->y) >= -HAURES_SHARD_REACH
                        && FIXEDtoINT(p->y)
                               <= BATTLE_VIEW_HEIGHT + HAURES_SHARD_REACH)
                    {
                        slInitMatrix();
                        slTranslate(p->x - toFIXED(64), p->y - toFIXED(64), 0);
                        slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                        switch (i & 3)
                        {
                            case 0:
                                slRotX(p->z);
                                slRotZ(p->z);
                                break;
                            case 1:
                                slRotX(p->z);
                                slRotZ(-p->z);
                                break;
                            case 2:
                                slRotX(p->z);
                                slRotY(p->z);
                                break;
                            case 3:
                                slRotZ(p->z);
                                slRotY(-p->z);
                                break;
                        }
                        btRenderTransformVertices(
                            cells + i * HAURES_SHARD_CORNER_BYTES,
                            vertices,
                            HAURES_SHARD_CORNERS);
                        btRenderDrawModelList(model);
                    }
                    btParticleAdvanceWithGravity3D(p, 62, 0);
                    p->x += toFIXED(4);
                }
                slHeapRelease(model);
                slHeapRelease(vertices);
            }
            btEffectCountDownBattlerTints();
            state->transferPending = 1;
            if (tick < HAURES_SLASH_TICK)
            {
                state->stampPending = 1;
            }
            slSynch(1);
            tick++;
        } while (tick != HAURES_COMING_TICKS
                 && !(PerWork.repeat & (KEY_A | KEY_B)));
    }
    if (dived == 0)
    {
        fdSpriteDestroyStub(state->sprites[0]);
        fdSpriteDestroyStub(state->sprites[1]);
        for (i = 0; i != HAURES_FLAME_COUNT; i++)
        {
            fdSpriteDestroyStub(state->sprites[HAURES_FIRST_FLAME + i]);
        }
        for (i = 0; i != HAURES_DROP_SPRITE_COUNT; i++)
        {
            fdSpriteDestroyStub(state->sprites[HAURES_FIRST_DROP_SPRITE + i]);
        }
        fdSpriteDestroyStub(state->sprites[HAURES_STAMP]);
    }
    else
    {
        for (i = 0; i != HAURES_BODY_PIECES; i++)
        {
            fdSpriteDestroyStub(state->sprites[i]);
        }
    }
    background->busy = 0;
    slCloseEvent(btEffectProcessPendingStampTransfer);
    btEffectSetupBlendedDisplay();
    ProjectionWork.centerY = BATTLE_PROJECTION_CENTER_Y;
    btEffectCreateSprites(HAURES_BODY_PIECES, SPRITE_HAURES, 2);
    slWordsCopyEntry((void *)BG_PLTT,
                     slResourceGetTableEntry(RESOURCE_ORANGE_PALETTE_B),
                     SHEET_PALETTE_BYTES);
    // DEAD: the claw's six slashes are laid out as textures the charge never
    // draws; the ROM keeps the loading and the copy.
    btResourceLoadAndDecompress(RESOURCE_BLUE_ARC_SHEET_B, state->sheet, 1, 0);
    slWordsClear(buf, HAURES_ARCS * HAURES_ARC_TEXTURE_BYTES);
    for (i = 0; i != HAURES_ARCS; i++)
    {
        Sint32 j;

        for (j = 0; j != BLUE_ARC_HEIGHT; j++)
        {
            Sint32 m;

            for (m = 0; m != BLUE_ARC_WIDTH; m++)
            {
                buf[(i * HAURES_ARC_TEXTURE_BYTES)
                    + j * HAURES_ARC_TEXTURE_WIDTH + m] =
                    state->sheet[i * PICTURE_BYTES(BLUE_ARC)
                                 + j * BLUE_ARC_WIDTH + m];
            }
        }
    }
    btResourceLoadAndDecompress(RESOURCE_SMOKE_BAND_SHEET, state->sheet, 1, 0);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sprites, 0, 0);
    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
    draw[0] = RamHeapSlots->ramCode;
    // The charge: three passes through the foes, sparks streaming behind.
    for (tick = 0; tick != HAURES_TICKS; tick++)
    {
        RENDER_MODEL *model;
        void         *vertices;

        if (tick == 0)
        {
            pos.x      = toFIXED(270);
            pos.y      = -toFIXED(22);
            velocity.x = -toFIXED(12);
            velocity.y = toFIXED(6);
            {
                Uint8 *variant = PARTICLE_VARIANTS(EXTRA_PARTICLES);

                for (i = 0; i != HAURES_SPARK_COUNT; i++)
                {
                    btWriteParticleVariant(variant, -1);
                    btAdvanceParticleVariant(&variant);
                }
            }
        }
        if (tick == HAURES_CHARGE_PASS_TICKS)
        {
            pos.x      = -toFIXED(10);
            pos.y      = -toFIXED(22);
            velocity.x = toFIXED(12);
            velocity.y = toFIXED(6);
        }
        if (tick == 2 * HAURES_CHARGE_PASS_TICKS)
        {
            pos.x      = toFIXED(260);
            pos.y      = toFIXED(64);
            velocity.x = -toFIXED(8);
            velocity.y = 0;
        }
        for (i = 0; i != HAURES_SPARK_COUNT; i++)
        {
            PARTICLE *p = &EXTRA_PARTICLES[i];
            if (p->variant >= 0)
            {
                Sint32 size = (p->variant >> 3) + 1;

                EFFECT_DRAW_MOTE(draw[0],
                                 canvas,
                                 sprites,
                                 FIXED_INTEGER_PART(p->x),
                                 FIXED_INTEGER_PART(p->y),
                                 size);
                btParticleAdvanceWithGravity2D(p, 63, -toFIXED(1) / 2);
                p->variant--;
            }
        }
        if (tick <= 2 * HAURES_CHARGE_PASS_TICKS - 1)
        {
            PARTICLE *p;

            // This tick's sparks take the HAURES_SPARKS_PER_TICK after the last
            // tick's, counted as three rows of four.
            for (i = 0, p = ((PARTICLE(*)[4])EXTRA_PARTICLES)[tick * 2 + tick];
                 i != HAURES_SPARKS_PER_TICK;
                 i++, p++)
            {
                Sint32 angle;
                Sint32 speed;

                p->x         = toFIXED((slRandom() & 63) - 16) + pos.x / 2;
                p->y         = toFIXED(slRandom() & 31) + pos.y;
                angle        = slRandom();
                speed        = (slRandom() & 127) + 128;
                p->velocityX = slSin(angle) * speed >> 7;
                p->velocityY = slCos(angle) * speed >> 6;
                p->variant   = HAURES_SPARK_LIFE;
            }
        }
        if (tick <= 73)
        {
            Sint32 secondPass;

            chargeScale  = HauresOpeningScale;
            bodyPlace[3] = 0;
            secondPass   = tick - HAURES_CHARGE_PASS_TICKS;
            if ((Uint32)secondPass < HAURES_CHARGE_PASS_TICKS)
            {
                // Mirrored for the pass from the left.
                chargeScale.x = -(toFIXED(1) + 1);
                for (i = 0; i != HAURES_BODY_PIECES; i++)
                {
                    bodyPlace[0] = pos.x - toFIXED(HauresBodyPiecePoints[i][0]);
                    bodyPlace[1] =
                        toFIXED(272)
                        - (toFIXED(HauresBodyPiecePoints[i][1]) + pos.y);
                    bodyPlace[2] = toFIXED(256);
                    fdRenderApplyProjectedPlacementStub(state->sprites[i],
                                                        bodyPlace,
                                                        (Sint32 *)&chargeScale,
                                                        0);
                }
            }
            else
            {
                for (i = 0; i != HAURES_BODY_PIECES; i++)
                {
                    bodyPlace[0] = toFIXED(HauresBodyPiecePoints[i][0]) + pos.x;
                    bodyPlace[1] =
                        toFIXED(272)
                        - (toFIXED(HauresBodyPiecePoints[i][1]) + pos.y);
                    bodyPlace[2] = toFIXED(256);
                    fdRenderApplyProjectedPlacementStub(state->sprites[i],
                                                        bodyPlace,
                                                        (Sint32 *)&chargeScale,
                                                        0);
                }
            }
            pos.x += velocity.x;
            pos.y += velocity.y;
            if ((Uint32)tick < HAURES_CHARGE_PASS_TICKS)
            {
                velocity.x += -toFIXED(1) / 2;
                velocity.y += toFIXED(1) / 2;
            }
            else if ((Uint32)secondPass < HAURES_CHARGE_PASS_TICKS)
            {
                velocity.x += toFIXED(1) / 2;
                velocity.y += toFIXED(1) / 4;
            }
            else if ((Uint32)(tick - 2 * HAURES_CHARGE_PASS_TICKS)
                     < HAURES_CHARGE_PASS_TICKS)
            {
                velocity.x += -toFIXED(1) / 2;
            }
        }
        // A power-up sound as each of the first two passes' streaks start, and
        // a strike four ticks later; the third pass strikes at tick 58 with a
        // crash.
        if (tick == 10)
        {
            slSoundPlayStub(SE_POWER_UP);
        }
        // Each pass strikes the foes, the last hardest.
        if (tick == 14)
        {
            slSoundPlayStub(SE_CLATTER);
            for (i = 0; i != args->targetCount; i++)
            {
                btEffectStartActorMotion(args->targets[i],
                                         1,
                                         toFIXED(4),
                                         toFIXED(8),
                                         toFIXED(4),
                                         150);
                btEffectTintBattler(
                    args->targets[i], SPRITE_COLOR_WHITE, POSE_DAMAGE, i, 16);
                state->shakeFrame = 8;
            }
        }
        if (tick == 30)
        {
            slSoundPlayStub(SE_POWER_UP);
        }
        if (tick == 34)
        {
            slSoundPlayStub(SE_CLATTER);
            for (i = 0; i != args->targetCount; i++)
            {
                btEffectStartActorMotion(args->targets[i],
                                         1,
                                         toFIXED(4),
                                         toFIXED(8),
                                         toFIXED(4),
                                         50);
                btEffectTintBattler(
                    args->targets[i], SPRITE_COLOR_WHITE, POSE_DAMAGE, i, 16);
                state->shakeFrame = 8;
            }
        }
        if (tick == 58)
        {
            slSoundPlayStub(SE_CRASH);
            for (i = 0; i != args->targetCount; i++)
            {
                btEffectStartActorMotion(args->targets[i],
                                         1,
                                         toFIXED(4),
                                         toFIXED(8),
                                         toFIXED(4),
                                         200);
                btEffectTintBattler(
                    args->targets[i], SPRITE_COLOR_WHITE, POSE_DAMAGE, i, 16);
                state->shakeFrame = 8;
            }
        }
        // Three streaks of fire across each of the first two passes, then from
        // tick 56 a band of light that opens over the whole view.
        vertices              = slHeapAllocateEWRAM(32);
        model                 = btRenderAllocateModelList(1);
        model->shade          = -8;
        model->kind           = MODEL_SHADED_ADDITIVE;
        model->texture        = &bandTexture;
        bandTexture.logWidth  = 6;
        bandTexture.logHeight = 5;
        model->mesh           = HauresBandMesh;
        model->vertices       = vertices;
        bandTexture.pixels    = state->sheet;
        model->scrollU        = (tick * 8) & TEXTURE_SCROLL_MASK;
        for (i = 0; i != 2; i++)
        {
            Sint32 start = HauresBandStarts[i];

            if (tick >= start && tick < start + HAURES_STREAK_TICKS)
            {
                FIXED swell = slSin((tick - start)
                                    * (DEGtoANG(180) / HAURES_STREAK_TICKS))
                            / 8;
                Sint32 x;
                Sint32 m;

                for (m = 0; m != 3; m++)
                {
                    Sint32 y = -4;
                    x        = m * 20 - 16;
                    slInitMatrix();
                    if (i == 0)
                    {
                        slTranslate(toFIXED(x), toFIXED(y), 0);
                        slRotZ(-DEGtoANG(45));
                    }
                    else
                    {
                        slTranslate(INTtoFIXED(x - 16), toFIXED(y), 0);
                        slRotZ(HAURES_SECOND_BAND_ROLL);
                    }
                    slScale(toFIXED(3), swell, toFIXED(2));
                    btRenderTransformVertices(
                        BattleEffectSquareCorners, vertices, 4);
                    btRenderDrawModelList(model);
                }
            }
        }
        bandTexture.logWidth  = 6;
        bandTexture.logHeight = 5;
        model->mesh           = HauresBandMesh;
        model->kind           = MODEL_SHADED_ADDITIVE;
        if ((Uint32)(tick - 56) <= 31)
        {
            Sint32            shade = 0;
            Sint32            reach;
            Sint32            left;
            Sint32            right;
            PROJECTED_VERTEX *corner = vertices;

            if (tick > 79)
            {
                shade = (80 - tick) * 8;
            }
            model->shade       = shade;
            model->scrollU     = (tick * 8) & TEXTURE_SCROLL_MASK;
            bandTexture.pixels = state->sheet;
            if (tick <= 71)
            {
                reach =
                    FIXEDtoINT(slSin(tick * (TRIG_TURN / 64) - DEGtoANG(315))
                               * HAURES_BAND_REACH);
            }
            else if (tick > 79)
            {
                reach = FIXEDtoINT(slSin(tick * (TRIG_TURN / 64) + -TRIG_TURN)
                                   * HAURES_BAND_REACH);
            }
            else
            {
                reach = HAURES_BAND_REACH;
            }
            left        = HAURES_BAND_INSET;
            corner[0].y = HAURES_BAND_MIDDLE - reach;
            corner[1].y = HAURES_BAND_MIDDLE - reach;
            right       = CANVAS_SIZE - 1 - HAURES_BAND_INSET;
            corner[0].x = left;
            corner[1].x = right;
            corner[2].x = left;
            corner[2].y = reach + HAURES_BAND_MIDDLE;
            corner[3].x = right;
            corner[3].y = reach + HAURES_BAND_MIDDLE;
            btRenderDrawModelList(model);
        }
        slHeapRelease(model);
        slHeapRelease(vertices);
        btCameraShake(8, 8);
        EFFECT_END_TICK(state);
    }
    for (i = 0; i != HAURES_BODY_PIECES; i++)
    {
        fdSpriteDestroyStub(state->sprites[i]);
    }
    EFFECT_FINISH_CANVAS_ONE_BLITTER();
}

// The two rings sit at y = -36 and y = -18.
#define FIRST_RING_Y    -36
#define RING_SPACING    18

// Each side of the band shows an 8 x 16 column of the texture.
#define COLUMN_WIDTH    8
#define COLUMN_HEIGHT   16

#define CYLINDER_RADIUS 96

// Builds the mesh of an open cylinder, the band Coatlicue's coil and Eclipse's
// rings are drawn on: two rings of `segments` vertices of radius
// CYLINDER_RADIUS around the y axis, and two textured triangles for each side
// of the band, joining the first ring (texture row 0) to the second (row 15). A
// triangle whose three vertices are 0 ends the list. Both summons build it with
// 32 segments.
void btMeshBuildCylinderBand(MESH_VERTEX   *vertices,
                             MESH_TRIANGLE *triangles,
                             Sint32         segments)
{
    Sint32 ring;
    Sint32 i;

    for (ring = 0; ring != 2; ring++)
    {
        for (i = 0; i != segments; i++)
        {
            // The vertex: a point on the ring, CYLINDER_RADIUS out.
            vertices[ring * segments + i].x =
                (Uint32)(slSin(i * (TRIG_TURN / segments))
                         * (CYLINDER_RADIUS / 32))
                / (toFIXED(1) / 32);
            vertices[ring * segments + i].y =
                ring * RING_SPACING + FIRST_RING_Y;
            vertices[ring * segments + i].z =
                (Uint32)(slCos(i * (TRIG_TURN / segments))
                         * (CYLINDER_RADIUS / 32))
                / (toFIXED(1) / 32);

            // The side from this vertex to the next, as two triangles.
            if (ring < 1)
            {
                MESH_TRIANGLE *triangle =
                    (MESH_TRIANGLE *)((ring * segments + i)
                                          * (2 * sizeof(MESH_TRIANGLE))
                                      + (Uint32)triangles);
                Sint32 left          = i * COLUMN_WIDTH;
                Sint32 right         = left + COLUMN_WIDTH - 1;

                triangle[0].uv[0][0] = right;
                triangle[0].uv[0][1] = 0;
                triangle[0].uv[1][0] = right;
                triangle[0].uv[1][1] = COLUMN_HEIGHT - 1;
                triangle[0].uv[2][0] = left;
                triangle[0].uv[2][1] = COLUMN_HEIGHT - 1;
                {
                    MESH_TRIANGLE *second = triangle + 1;

                    second->uv[0][0]      = left;
                    second->uv[0][1]      = 0;
                    second->uv[1][0]      = right;
                    second->uv[1][1]      = 0;
                    second->uv[2][0]      = left;
                    second->uv[2][1]      = COLUMN_HEIGHT - 1;

                    // (next, next on ring 1, this on ring 1), then (this, next,
                    // this on ring 1).
                    triangle->vertex[0] = (i + 1) % segments + ring * segments;
                    triangle->vertex[1] =
                        (i + 1) % segments + segments + ring * segments;
                    triangle->vertex[2] =
                        i % segments + segments + ring * segments;
                    second->vertex[0] = i % segments + ring * segments;
                    second->vertex[1] = (i + 1) % segments + ring * segments;
                    second->vertex[2] =
                        i % segments + segments + ring * segments;
                }
            }
        }
    }

    // The end of the list.
    triangles[segments * 2].vertex[0] = 0;
    triangles[segments * 2].vertex[1] = 0;
    triangles[segments * 2].vertex[2] = 0;
}
