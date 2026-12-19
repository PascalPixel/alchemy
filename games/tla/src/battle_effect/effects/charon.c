// The Charon summon, and btRenderBuildQuadStrip, which builds the strip meshes
// many effects lay their bands, ribbons and flames on (Catastrophe's smoke,
// Cruel Ruin's ribbons, Megiddo's corona).

#include "../battle_effect_internal.h"
#include "../effect_canvas.h"
#include "../effect_constants.h"
#include "../effect_models.h"
#include "../effect_pictures.h"
#include "../effect_sprites.h"
#include "../effect_summons.h"
#include "../effect_tables.h"
#include "battle/battle_side.h"
#include "battle/battle_state.h"
#include "field/actor.h"
#include "field/stubs.h"

// Steps a colour's levels, red, green and blue, down toward a target's by step
// in each channel that is more than a step above it.
#define COLOR_STEP_DOWN(                                                       \
    red, green, blue, targetRed, targetGreen, targetBlue, step)                \
    do                                                                         \
    {                                                                          \
        if ((blue) > (targetBlue) + (step) - 1)                                \
        {                                                                      \
            (blue) -= (step);                                                  \
        }                                                                      \
        if ((green) > (targetGreen) + (step) - 1)                              \
        {                                                                      \
            (green) -= (step);                                                 \
        }                                                                      \
        if ((red) > (targetRed) + (step) - 1)                                  \
        {                                                                      \
            (red) -= (step);                                                   \
        }                                                                      \
    } while (0)

#define OBJ_64X64_4BPP_BYTES       (64 * 64 / 2)

// The attack's particles in the effect state: the bubbles, each target's curse
// (where on the screen it caught the target, and the ticks since, -1 before)
// and its home, then the shadow's four bands; the last particle's variant holds
// the radius of the disc the shadow closes in as.
//
// The attack's canvas ramp runs from pink violet at its faintest to black at
// its brightest, so what it draws brightest shows as the black of the shadow.
#define BUBBLES                    (state->particles)
#define CURSES                     (state->particles + 16)
#define HOMES                      (state->particles + 32)
#define SHADOW_BANDS               (state->particles + 48)
#define SHADOW_RADIUS              (state->particles[63].variant)
// The bubbles that billow off the shadow's edge, rising and drifting left:
// their particles, how many are drawn, and their size, shaded circles of this
// radius in the act's pictures.
#define CHARON_BUBBLE_SLOTS        16
#define CHARON_BUBBLES             12
#define CHARON_BUBBLE_RADIUS       16
// The shadow is drawn as four bands, each this tall and the next this much
// lower, its left end rounded by a shaded quarter circle of size
// CHARON_SHADOW_EDGE.
#define CHARON_SHADOW_BANDS        4
#define CHARON_SHADOW_BAND_HEIGHT  30
#define CHARON_SHADOW_EDGE         56
// The summon's sprites in the effect state: the red dome's until
// CHARON_ARRIVAL_TICK, then Charon's.
#define SUMMON_SPRITES             (state->sprites)
// Charon (CrimsonBeastTiles) as a grid of sprites four across and three down,
// its wisp (WhiteWispsTiles, in a sprite palette of its own) and the 64x64
// sprite the red orb is revealed in.
#define CHARON_BEAST_SPRITES       12
#define CHARON_BEAST_COLUMNS       4
#define CHARON_BEAST_SPRITE_SIZE   32
#define CHARON_WISP                12
#define CHARON_REVEAL              13
#define CHARON_SUMMON_SPRITE_COUNT 14
#define CHARON_WISP_PALETTE        14
// The dark shards (TumblingShardTiles, in a sprite palette of their own): the
// pictures of an 8x8 shard tumbling, and the sprites that swarm with them. A
// shard's tumble counts CHARON_SHARD_TURN to a turn of its pictures.
#define CHARON_SHARD_PICTURES      16
#define CHARON_SHARDS              48
#define CHARON_SHARD_PALETTE       15
#define CHARON_SHARD_TURN          256

// The map cell buffer: the shards' sprites from its start, where the attack
// later decodes FlashBurstSheet's pictures. At 16384, a list of
// CHARON_HIDDEN_SPRITES sprites' OAM entries built at tick 0, which the summon
// never reads; from the tick before CHARON_ORB_TICK the red orb's 64x64 picture
// (RedOrbTiles) over it, which the reveal copies from (REVEAL_SOURCE is
// ORB_PICTURE), and the order it is revealed in after it. Then the particles.
#define SHARD_SPRITES              ((void **)RamMapMetatileBuffer)
#define BURST_PICTURES             MapGridMetatileBuffer
#define HIDDEN_SPRITE_LIST         ((Uint32 *)(MapGridMetatileBuffer + 16384))
#define CHARON_HIDDEN_SPRITES      64
#define ORB_PICTURE                (MapGridMetatileBuffer + 16384)
#define REVEAL_SOURCE              (RamMapMetatileBuffer + 16384)
#define CHARON_PARTICLES           ((PARTICLE *)(RamMapMetatileBuffer + 16896))
// The swarm: CHARON_SWARM particles fly up from CHARON_ARRIVAL_TICK, the shards
// ride those from CHARON_SWARM_SHARDS on, the first CHARON_LARGE_SHARDS a
// quarter larger, and each CHARON_SWARM_GROUP particles tumble a step faster
// than the group before.
#define CHARON_SWARM               128
#define CHARON_SWARM_SHARDS        (CHARON_PARTICLES + 64)
#define CHARON_LARGE_SHARDS        10
#define CHARON_SWARM_GROUP         16
// The attack's particles: the motes of each target's curse, the flash bursts
// (FlashBurstSheet's six pictures, four ticks each) and the sparks among them.
#define CHARON_CURSE_MOTES         16 // for each target
#define CHARON_MOTE_COUNT          (ENEMY_BATTLE_SIZE * CHARON_CURSE_MOTES)
#define CHARON_BURSTS              (CHARON_PARTICLES + CHARON_MOTE_COUNT)
#define CHARON_BURST_COUNT         32
#define CHARON_BURSTS_DRAWN        16
#define CHARON_BURST_TICKS         24
#define CHARON_SPARKS              (CHARON_BURSTS + CHARON_BURST_COUNT)
#define CHARON_SPARK_COUNT         128
// The colours of the 256-colour sprites: the red dome's (RedDomeTiles) from
// CHARON_DOME_FIRST_COLOR, Charon's from the first, and the red orb's
// (RedOrbTiles) in the two palettes from CHARON_ORB_PALETTE.
#define CHARON_DOME_FIRST_COLOR    32
#define CHARON_DOME_COLORS         160
#define CHARON_BEAST_COLORS        192
#define CHARON_ORB_PALETTE         12
#define CHARON_ORB_FIRST_COLOR     (CHARON_ORB_PALETTE * PALETTE_COLORS)
#define CHARON_ORB_COLORS          32
// The red orb is revealed in its sprite two pixels at a time, the same pair in
// each of its tiles, in a shuffled order of the tile's pairs.
#define CHARON_REVEAL_TILES        (OBJ_64X64_8BPP_BYTES / TILE_SIZE_8BPP)
#define CHARON_DISSOLVE_PAIRS      (TILE_SIZE_8BPP / 2)
// The battle background's tiles from column 4 of row 5, where the rune seal is
// stamped.
#define CHARON_SEAL_TILES          (BG_CHAR_BLOCK(2) + (5 * 32 + 4) * 64)
// The rune seal's colours take a background palette of their own: a seal pixel
// of colour c is stamped as the byte c + CHARON_SEAL_COLOR, which wraps to
// colour c of that palette.
#define CHARON_SEAL_PALETTE        14
#define CHARON_SEAL_COLOR                                                      \
    (CHARON_SEAL_PALETTE * PALETTE_COLORS - BG_PLTT_COLORS)

// Where the pictures that load once are decoded in the effect's sprite sheet:
// the rune seal as it is stamped (RuneSealSheet, 184 by 80), then at
// CHARON_ARRIVAL_TICK Charon's, its wisp's and BlueGlowSheet's in turn.
#define CHARON_BEAST_PICTURES    9216
#define CHARON_RUNE_SEAL         9216
#define RUNE_SEAL_WIDTH          184
#define RUNE_SEAL_HEIGHT         80
// Where each act decodes its own sprite sheet in the effect's pictures:
// SwirlTexture with CharmRingSheet, CurseSealSheet, FireRingTexture or shaded
// circles.
#define CHARON_ACT_PICTURES      4096
// A block at the canvas's brightest level, which the shadow's bands are drawn
// from, and GlowRingTexture made all bright.
#define CHARON_SHADOW_BLOCK      8192
#define CHARON_GLOW_RING         12288
// The bytes of either, a 64x64 texture.
#define CHARON_TEXTURE_BYTES     (64 * 64)

// The ring of motes the seal sends out: CHARON_RING_MOTES motes of mote picture
// CHARON_RING_MOTE (4 pixels wide, 8 tall), drawn from CHARON_RING_SHADES
// copies in the battle sprite sheet, each 7 levels darker than the last.
#define CHARON_RING_MOTES        256
#define CHARON_RING_MOTE         4
#define CHARON_RING_SHADES       10
#define CHARON_RING_MOTE_BYTES   (CHARON_RING_MOTE * CHARON_RING_MOTE * 2)

// The opening's swirl: it shrinks from CHARON_SWIRL_SCALE by CHARON_SCALE_STEP
// a tick until the seal is stamped, then grows again from half its size. A
// second swirl, mirrored, turns the other way inside it, and from the seal on
// the charm ring turns with a smaller mirrored one inside it. The swirls are
// drawn only while brighter than CHARON_SWIRL_SHADE_MIN.
#define CHARON_SWIRL_SCALE       115536
#define CHARON_SCALE_STEP        1524
#define CHARON_INNER_SWIRL_SCALE 42768
#define CHARON_CHARM_RING_SCALE  22768
#define CHARON_INNER_RING_SCALE  12768
#define CHARON_SWIRL_SHADE_MIN   (-48)
// The curse seal falls at tick 200 and the swirl under it at 232, both from
// CHARON_FALL_SCALE: the seal shrinks CHARON_SCALE_STEP a tick down to
// CHARON_SEAL_SCALE_MIN, the swirl CHARON_SWIRL_SHRINK.
#define CHARON_FALL_SCALE        100000
#define CHARON_SEAL_SCALE_MIN    13800
#define CHARON_SWIRL_SHRINK      1200
// The glow ring that rises at each cursed target grows this much a step.
#define CHARON_GLOW_RING_GROWTH  1016

// The ticks of Charon's coming, unless A or B skips it.
#define CHARON_TICKS             394
// The attack starts its own count. A or B jumps to the end of the
// sweep. The shadow closes into a disc and bursts before damage appears.
#define CHARON_SWEEP_END_TICK    120
#define CHARON_FINALE_TICK       140
#define CHARON_SHADOW_END_TICK   148
#define CHARON_DAMAGE_TICK       160
#define CHARON_ATTACK_TICKS      180
// The backdrop's flashes, at CharonFlashTicks.
#define CHARON_FLASHES           3
// Charon's coming, in ticks. From CHARON_DRAIN_TICK the backdrop's red drains
// away and its blue comes back; the rune seal is stamped on the ground after
// the canvas flashes (CHARON_SEAL_TICK), and the swirls fade from
// CHARON_SWIRL_FADE_TICK. The backdrop's green and then its red drain away from
// CHARON_GREEN_DRAIN_TICK, and in a white flash Charon appears among a swarm of
// shards (CHARON_ARRIVAL_TICK); the backdrop fades toward a red dusk from
// CHARON_DUSK_TICK. The curse seal falls turning (CHARON_CURSE_TICK), the swirl
// turns under it from CHARON_CURSE_SWIRL_TICK, and it fades from
// CHARON_CURSE_FADE_TICK; the red orb is revealed from CHARON_ORB_TICK and is
// gone at CHARON_ORB_GONE_TICK. A white flash brings three rings of fire
// (CHARON_RINGS_TICK); the orb comes back magenta and swells
// (CHARON_MAGENTA_TICK), and the dark disc rimmed in magenta swells over the
// canvas from CHARON_DISC_TICK. Charon's own colours are tinted toward violet
// from CHARON_VIOLET_TICK, back from CHARON_VIOLET_FADE_TICK, and toward red
// from CHARON_REDDEN_TICK.
#define CHARON_DRAIN_TICK        32
#define CHARON_SEAL_TICK         56
#define CHARON_SWIRL_FADE_TICK   96
#define CHARON_GREEN_DRAIN_TICK  108
#define CHARON_ARRIVAL_TICK      132
#define CHARON_DUSK_TICK         168
#define CHARON_CURSE_TICK        200
#define CHARON_VIOLET_TICK       214
#define CHARON_CURSE_SWIRL_TICK  232
#define CHARON_ORB_TICK          244
#define CHARON_VIOLET_FADE_TICK  251
#define CHARON_CURSE_FADE_TICK   254
#define CHARON_RINGS_TICK        302
#define CHARON_ORB_GONE_TICK     310
#define CHARON_MAGENTA_TICK      330
#define CHARON_DISC_TICK         347
#define CHARON_REDDEN_TICK       348
// The shards swarm, and the backdrop and Charon's colours fade in from the
// flash's white, until CHARON_SWARM_END_TICK. The tints toward violet and back
// take CHARON_TINT_TICKS each.
#define CHARON_SWARM_END_TICK    240
#define CHARON_TINT_TICKS        32
// As the red drains, the backdrop's green is held this many levels darker, and
// its blue comes back from as dark; at the seal, half as dark in green and as
// dark in blue.
#define CHARON_DRAIN_DIMMING     20
// The rune seal glows this many levels brighter than its own colours, pulsing
// by CHARON_SEAL_GLOW_PULSE either way.
#define CHARON_SEAL_GLOW         16
#define CHARON_SEAL_GLOW_PULSE   12
// The red dusk the backdrop fades toward: its own colours this many levels
// darker in green and blue and CHARON_DUSK_REDDENING redder, and after the
// flash that brings the rings of fire, CHARON_DEEP_DUSK_DIMMING darker.
#define CHARON_DUSK_DIMMING      16
#define CHARON_DEEP_DUSK_DIMMING 20
#define CHARON_DUSK_REDDENING    8
// The deep red the wisp darkens to from white.
#define CHARON_WISP_RED_MIN      12
#define CHARON_WISP_GREEN_MIN    4
#define CHARON_WISP_BLUE_MIN     4
// The dark disc rimmed in magenta swells at this x on the canvas, and from
// CHARON_DISC_SWAY_TICK sways as far either side of it.
#define CHARON_DISC_X            54
#define CHARON_DISC_SWAY_TICK    350
// The top of the attack's ramp, a pink violet: full red with these levels of
// green and blue.
#define CHARON_RAMP_GREEN        8
#define CHARON_RAMP_BLUE         27
// Each flash as the targets are drawn in fades the background back to this many
// levels darker in green, and half that in red and blue.
#define CHARON_FLASH_DIMMING     20

// Charon: over a red wasteland a violet whirlpool turns about a red dome that
// rises out of it; in a white flash among dark shards Charon appears and
// slashes across the vortex. Then a black shadow rimmed in pink violet draws
// back to the right, the foes are carried into it from the left, and it sweeps
// back over the screen, closes into a disc and bursts, throwing them out.
//
// Abilities: Charon.
void btEffectRunCharon(BATTLE_EFFECT_PARM *args)
{
    Uint16                   tiles[CHARON_SHARD_PICTURES];
    Sint16                   emptyList[UNIT_MAX];
    FIXED                    swarmPlace[4];
    FIXED                    pulsePlace[4];
    FIXED                    objectPlace[4];
    FIXED                    revealPlace[4];
    FIXED                    finalePlace[4];
    DRAW_RECTANGLE           blitters[2];
    MODEL_TEXTURE            sealTexture;
    MODEL_TEXTURE            fireRingTexture;
    MODEL_TEXTURE            swirlTexture;
    MODEL_TEXTURE            glowRingTexture;
    Uint8                   *canvas;
    BATTLE_EFFECT_STATE     *state;
    BATTLE_BACKGROUND_STATE *backgroundView;
    Sint32                   j;
    Sint32                   tick;
    Uint32                   savedScrollX;
    Uint8                   *motePictures;
    BATTLE_STATE            *battle;
    DRAW_RECTANGLE          *blit;
    FIXED                    beastX;
    FIXED                    beastZ;
    Sint32                   sealTick;
    Sint32                   tintRed;
    Sint32                   tintGreen;
    Sint32                   tintBlue;
    BATTLE_CAMERA           *camera;
    Sint32                   shadowEdge;
    Sint16                   savedYaw;
    Sint32                   i;
    UNUSED Uint16           *palette;
    Uint8                   *src;
    void                   **shardSprites;
    VRAM_CACHE_ENTRY        *slots;
    Sint32                   dimming;
    Sint32                   width;

    canvas         = RamHeapSlots->battleCanvas;
    state          = RamHeapSlots->battleEffect;
    backgroundView = RamHeapSlots->battleBg;
    savedScrollX   = BgScrollWork[1].x;
    motePictures   = RamHeapSlots->battleSheet;
    shardSprites   = (void **)MapGridMetatileBuffer;
    battle         = RamHeapSlots->battleState;
    btEffectStartCanvasLayer(0);
    btEffectConfigureEffectDisplay();
    REG_BG2CNT = BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
    PLTT_BACKDROP       = 0;
    BG_PLTT_COLOR(0, 1) = 0;
    state->transferMode = CANVAS_COPY;
    {
        Sint32 priority = EVENT_PASS_VBLANK;

        slSetEvent(btEffectTransferCanvas, priority);
    }
    btEffectWipeCanvas(CANVAS_WIPE_ACROSS, CANVAS_WIPE_FILL);
    ProjectionWork.centerY = SUMMON_PROJECTION_CENTER_Y;
    backgroundView->busy   = 1;
    BgScrollWork[1].x      = 0;
    emptyList[0]           = BATTLE_UNIT_LIST_END;
    btActorSpawnObjectsForListStub(emptyList, 0);
    REG_WININ = EFFECT_WIN0_LAYERS | WININ_WIN1_BG0 | WININ_WIN1_BG1
              | WININ_WIN1_BG2 | WININ_WIN1_CLR;
    REG_WIN0H = WIN_RANGE(0, DISPLAY_WIDTH);
    slSynch(1);
    slPaletteLoadBasicSpriteColors();
    battle->keepBackdropPalette = 1;
    btBackgroundLoadStub(
        BATTLE_BACKGROUND_FIXED, RESOURCE_AERIAL_VIEW_BACKDROP, 0);
    btPaletteBrightenSavedBattleBg(0, -20, -20);
    btEffectWipeCanvas(CANVAS_WIPE_ACROSS, CANVAS_WIPE_CLEAR);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    REG_BLDCNT   = BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
    REG_BG2PA    = Q_8_8(0.5);
    REG_BG2X     = 0;
    blit         = blitters;
    btEffectBuildCanvasBlitters(0, blit);

    src = (Uint8 *)slResourceGetTableEntry(RESOURCE_RED_DOME_TILES);
    slWordsCopy((Uint16 *)&OBJ_PLTT_COLOR(2, 0), src, CHARON_DOME_COLORS * 2);
    src += CHARON_DOME_COLORS * 2;
    slDecompressTaggedLZ(src, state->sheet);
    for (i = 0; i != OBJ_64X64_8BPP_BYTES; i++)
    {
        if (state->sheet[i] != 0)
        {
            state->sheet[i] += CHARON_DOME_FIRST_COLOR;
        }
    }
    {
        SPR *object = btEffectSpriteCreateWithTiles(
            64, 64, OBJ_SIZE_64X64 | OBJ_256_COLORS, 0);

        SUMMON_SPRITES[0]      = object;
        object->image.priority = 3;
        slots                  = VramCacheEntries;
        slWordsCopy(OBJ_VRAM + slots[object->slot].offset,
                    state->sheet,
                    OBJ_64X64_8BPP_BYTES);
    }
    ((SPR *)SUMMON_SPRITES[0])->image.objectMode = 0;
    ((SPR *)SUMMON_SPRITES[0])->offsetY          = 32;

    src = (Uint8 *)slResourceGetTableEntry(RESOURCE_TUMBLING_SHARD_TILES);
    slWordsCopy((Uint16 *)&OBJ_PLTT_COLOR(CHARON_SHARD_PALETTE, 0),
                src,
                PALETTE_BANK_BYTES);
    src += PALETTE_BANK_BYTES;
    slDecompressTaggedLZ(src, state->sheet);
    for (i = 0; i != CHARON_SHARD_PICTURES; i++)
    {
        SPR *object = btEffectSpriteCreateWithTiles(
            16, 16, 0, OBJ_PALETTE(CHARON_SHARD_PALETTE));
        SHARD_SPRITES[i]       = object;
        object->image.priority = 1;
        slWordsCopy(OBJ_VRAM + slots[object->slot].offset,
                    state->sheet + i * TILE_SIZE_4BPP,
                    TILE_SIZE_4BPP);
        tiles[i] = ((SPR *)SHARD_SPRITES[i])->image.tile;
    }
    for (i = 0; i != CHARON_SHARDS - CHARON_SHARD_PICTURES; i++)
    {
        SPR *object =
            btEffectSpriteAcquire(8, 8, 0, OBJ_PALETTE(CHARON_SHARD_PALETTE));
        SHARD_SPRITES[CHARON_SHARD_PICTURES + i] = object;
        slWordsCopy(object, shardSprites[0], offsetof(SPR, lastNo));
    }
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, motePictures, 0, 0);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, state->sheet, 0, 0);
    for (j = 0; j != CHARON_RING_SHADES; j++)
    {
        Sint32 moteSize = CHARON_RING_MOTE;

        for (i = 0; i != moteSize * moteSize * 2; i++)
        {
            Sint32 level =
                state->sheet[BattleEffectMotePictures[moteSize - 1] + i];

            if (level != 0)
            {
                level -= j * 7;
                if (level <= 0)
                {
                    level = 1;
                }
            }
            motePictures[moteSize * moteSize * j * 2 + i] = level;
        }
    }
    btResourceLoadAndDecompress(RESOURCE_SWIRL_TEXTURE, state->sheet, 0, 0);
    btResourceLoadAndDecompress(
        RESOURCE_CHARM_RING_SHEET, state->sheet + CHARON_ACT_PICTURES, 1, 1);
    src = (Uint8 *)slResourceGetTableEntry(RESOURCE_BOLT_SHEET);
    slWordsCopy(BG_PLTT, src, SHEET_PALETTE_BYTES);
    REG_BG2CNT = BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
    REG_BG2X   = Q_8_8(8);
    beastX     = 0;
    beastZ     = 0;

    // Act 1. The dome owns the first sprite until Charon arrives. A or B
    // leaves this loop at once, so either set of sprites may need freeing.
    for (tick = 0; tick != CHARON_TICKS && !(PerWork.repeat & (KEY_A | KEY_B));
         tick++)
    {
        Sint32 tinted;
        Uint8 *indices;
        Sint32 revealOffset = (tick - CHARON_ORB_TICK) * 2;
        Sint32 drainTick    = tick - CHARON_DRAIN_TICK;

        // The backdrop's red drains away and its blue comes back.
        if (drainTick >= 0 && drainTick < 22)
        {
            btPaletteBrightenSavedBattleBg(
                -drainTick,
                -CHARON_DRAIN_DIMMING,
                tick - (CHARON_DRAIN_TICK + CHARON_DRAIN_DIMMING));
        }
        if (tick == CHARON_SEAL_TICK - 1)
        {
            btPaletteBrightenSavedBattleBg(
                0, -CHARON_DRAIN_DIMMING / 2, -CHARON_DRAIN_DIMMING);
        }
        if (tick == 4)
        {
            slSoundPlayStub(SE_TREMOR);
        }
        if (tick == CHARON_SEAL_TICK - 1)
        {
            slSoundPlayStub(SE_BANE_ESCAPE);
        }
        if (tick == 78)
        {
            slSoundPlayStub(SE_GUSH);
        }
        if (tick == CHARON_ARRIVAL_TICK - 5)
        {
            slSoundPlayStub(SE_POWER_UP);
        }
        if (tick == CHARON_ARRIVAL_TICK - 1)
        {
            slSoundPlayStub(SE_MONSTER_ROAR);
        }
        if (tick == CHARON_CURSE_TICK + 6)
        {
            slSoundPlayStub(SE_SWIRL);
        }
        if (tick == CHARON_ORB_TICK)
        {
            slSoundPlayStub(SE_POWER_UP);
        }
        if (tick == CHARON_RINGS_TICK)
        {
            slSoundPlayStub(SE_POWER_UP);
        }
        if (tick == CHARON_RINGS_TICK + 6)
        {
            slSoundPlayStub(SE_POWER_UP);
        }
        if (tick == CHARON_RINGS_TICK + 10)
        {
            slSoundPlayStub(SE_POWER_UP);
        }
        if (tick == CHARON_DISC_SWAY_TICK)
        {
            slSoundPlayStub(SE_LAUNCH);
        }
        if (tick == 0)
        {
            EFFECT_SET_TRANSFER(
                state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
            REG_BLDALPHA = EFFECT_BLEND_ADD;
            // A list of sprites off the screen's corner, each showing the shard
            // picture of a particle's tumble; the particles hold nothing yet.
            {
                Uint32           hidden;
                EFFECT_OBJ_ATTR2 palette;
                Uint32          *attributes;
                Uint32          *placement;

                i           = 0;
                hidden      = OBJ_X(DISPLAY_WIDTH) + DISPLAY_HEIGHT;
                palette.all = OBJ_PALETTE(CHARON_SHARD_PALETTE);
                indices     = PARTICLE_VARIANTS(CHARON_PARTICLES);
                attributes  = (Uint32 *)(REVEAL_SOURCE + 4);
                placement   = HIDDEN_SPRITE_LIST;
                while (i != CHARON_HIDDEN_SPRITES)
                {
                    Sint32 turn;

                    *placement = hidden;
#if FIX_TYPE_PUNNING
                    memcpy(&turn, indices, sizeof(turn));
#else
                    turn = *(Sint32 *)indices;
#endif
                    btAdvanceParticleVariant(&indices);
                    *attributes =
                        tiles[turn
                              / (CHARON_SHARD_TURN / CHARON_SHARD_PICTURES)]
                        | palette.all;
                    attributes += 2;
                    placement  += 2;
                    i++;
                }
            }
        }
        if (tick >= CHARON_ARRIVAL_TICK && tick < CHARON_SWARM_END_TICK)
        {
            SCALE swarmScale = CharonSwarmScale;

            swarmScale.y     = toFIXED(5) / 4;
            swarmScale.x     = toFIXED(5) / 4;
            if (tick == CHARON_ARRIVAL_TICK)
            {
                for (i = 0; i != CHARON_SWARM; i++)
                {
                    CHARON_PARTICLES[i].x = INTtoFIXED(slRandom() % 160 + 40);
                    CHARON_PARTICLES[i].y = INTtoFIXED((slRandom() & 63) + 32);
                    CHARON_PARTICLES[i].variant =
                        slRandom() & (CHARON_SHARD_TURN - 1);
                    CHARON_PARTICLES[i].velocityX = ((slRandom() & 255) - 127)
                                                 << 9;
                    CHARON_PARTICLES[i].velocityY = (-(slRandom() & 255) - 128)
                                                 << 8;
                }
            }
            for (i = 0; i != CHARON_SHARDS; i++)
            {
                if (i == CHARON_LARGE_SHARDS)
                {
                    swarmScale.y = toFIXED(1);
                    swarmScale.x = toFIXED(1);
                }
                swarmPlace[3] = 0;
                swarmPlace[1] = toFIXED(255);
                swarmPlace[0] = CHARON_SWARM_SHARDS[i].x;
                swarmPlace[2] = CHARON_SWARM_SHARDS[i].y + toFIXED(32);
                fdRenderApplyProjectedPlacementStub(
                    SHARD_SPRITES[i], swarmPlace, &swarmScale.x, 0);
                ((SPR *)SHARD_SPRITES[i])->image.tile =
                    tiles[CHARON_SWARM_SHARDS[i].variant
                          / (CHARON_SHARD_TURN / CHARON_SHARD_PICTURES)];
            }
            for (i = 0; i != CHARON_SWARM; i++)
            {
                if (CHARON_PARTICLES[i].y > -toFIXED(16)
                    && CHARON_PARTICLES[i].x > -toFIXED(16)
                    && CHARON_PARTICLES[i].x < toFIXED(256))
                {
                    CHARON_PARTICLES[i].x += CHARON_PARTICLES[i].velocityX;
                    CHARON_PARTICLES[i].y += CHARON_PARTICLES[i].velocityY;
                }
                CHARON_PARTICLES[i].variant += i / CHARON_SWARM_GROUP + 2;
                if (CHARON_PARTICLES[i].variant >= CHARON_SHARD_TURN)
                {
                    CHARON_PARTICLES[i].variant -= CHARON_SHARD_TURN;
                }
            }
        }
        sealTick = tick - CHARON_SEAL_TICK;
        if (sealTick >= 0 && sealTick < 76)
        {
            SCALE pulseScale = CharonPulseScale;

            pulseScale.x     = pulseScale.y =
                slSin(sealTick << 7) * 2 + toFIXED(1) / 4;
            pulsePlace[3] = 0;
            pulsePlace[1] = toFIXED(255);
            pulsePlace[0] = toFIXED(114);
            // DEAD: sealTick is never negative here; the ROM keeps the test and
            // its other height.
            pulsePlace[2] = sealTick >= 0 ? toFIXED(78) : toFIXED(100);
            fdRenderApplyProjectedPlacementStub(
                SUMMON_SPRITES[0], pulsePlace, &pulseScale.x, 0);
        }
        if (tick == CHARON_ARRIVAL_TICK - 1)
        {
            btBackgroundLoadStub(
                BATTLE_BACKGROUND_FIXED, RESOURCE_AERIAL_VIEW_BACKDROP, 0);
            slWordsFill((Uint16 *)&BG_PLTT_COLOR(6, 0),
                        BATTLE_BACKGROUND_COLORS * 2,
                        COLOR_PAIR(RGB_WHITE));
            slWordsFill(canvas,
                        CANVAS_VIEW_BYTES,
                        CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
        }
        if (tick >= CHARON_ARRIVAL_TICK && tick < CHARON_ARRIVAL_TICK + 15)
        {
            slWordsFill(canvas,
                        CANVAS_VIEW_BYTES,
                        CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST
                                         - (tick - CHARON_ARRIVAL_TICK) * 4));
        }
        // Every fourth tick the backdrop fades a step from the flash's white to
        // its own colours, and from CHARON_DUSK_TICK on toward a red dusk; the
        // wisp darkens from white to a deep red.
        if ((tick & 3) == 0
            && (tick >= CHARON_ARRIVAL_TICK && tick < CHARON_SWARM_END_TICK))
        {
            Uint16 *target =
                slResourceGetTableEntry(RESOURCE_AERIAL_VIEW_BACKDROP);
            Uint16 *color = (Uint16 *)&BG_PLTT_COLOR(6, 0);

            for (i = 0; i != BATTLE_BACKGROUND_COLORS; i++, target++, color++)
            {
                Sint32 blue  = RGB_BLUE(*color);
                Sint32 green = RGB_GREEN(*color);
                Sint32 red   = RGB_RED(*color);
                Sint32 targetBlue;
                Sint32 targetGreen;
                Sint32 targetRed;

                if (tick < CHARON_DUSK_TICK)
                {
                    targetBlue  = RGB_BLUE(*target);
                    targetGreen = RGB_GREEN(*target);
                    targetRed   = RGB_RED(*target);
                }
                else
                {
                    targetBlue  = RGB_BLUE(*target) - CHARON_DUSK_DIMMING;
                    targetGreen = RGB_GREEN(*target) - CHARON_DUSK_DIMMING;
                    targetRed   = RGB_RED(*target) + CHARON_DUSK_REDDENING;
                }
                if (targetBlue < 0)
                {
                    targetBlue = 0;
                }
                if (targetGreen < 0)
                {
                    targetGreen = 0;
                }
                if (targetRed > RGB_LEVEL_MAX)
                {
                    targetRed = RGB_LEVEL_MAX;
                }
                COLOR_STEP_DOWN(
                    red, green, blue, targetRed, targetGreen, targetBlue, 1);
                *color = RGB(red, green, blue);
            }
            for (i = 0; i != PALETTE_COLORS - 1; i++)
            {
                Sint32 red   = RGB_LEVEL_MAX - (tick - CHARON_ARRIVAL_TICK) / 4;
                Sint32 green = red;
                Sint32 blue  = red;

                if (red > RGB_LEVEL_MAX)
                {
                    red = RGB_LEVEL_MAX;
                }
                if (red < CHARON_WISP_RED_MIN)
                {
                    red = CHARON_WISP_RED_MIN;
                }
                if (green > RGB_LEVEL_MAX)
                {
                    green = RGB_LEVEL_MAX;
                }
                if (green < CHARON_WISP_GREEN_MIN)
                {
                    green = CHARON_WISP_GREEN_MIN;
                }
                if (blue > RGB_LEVEL_MAX)
                {
                    blue = RGB_LEVEL_MAX;
                }
                if (blue < CHARON_WISP_BLUE_MIN)
                {
                    blue = CHARON_WISP_BLUE_MIN;
                }
                OBJ_PLTT_COLOR(CHARON_WISP_PALETTE, 1 + i) =
                    RGB(red, green, blue);
            }
        }
        if (tick >= CHARON_ARRIVAL_TICK && tick < CHARON_SWARM_END_TICK)
        {
            Uint16 *target =
                slResourceGetTableEntry(RESOURCE_CRIMSON_BEAST_TILES);
            Uint16 *color = (Uint16 *)&OBJ_PLTT_COLOR(0, 0);

            for (i = 0; i != CHARON_BEAST_COLORS; i++, target++, color++)
            {
                Sint32 blue        = RGB_BLUE(*color);
                Sint32 green       = RGB_GREEN(*color);
                Sint32 red         = RGB_RED(*color);
                Sint32 targetBlue  = RGB_BLUE(*target);
                Sint32 targetGreen = RGB_GREEN(*target);
                Sint32 targetRed   = RGB_RED(*target);

                COLOR_STEP_DOWN(
                    red, green, blue, targetRed, targetGreen, targetBlue, 1);
                *color = RGB(red, green, blue);
            }
        }
        // Charon's own colours are tinted toward violet, back, and toward red.
        tinted = 0;
        if (tick >= CHARON_VIOLET_TICK
            && tick < CHARON_VIOLET_TICK + CHARON_TINT_TICKS)
        {
            Sint32 level = (tick - CHARON_VIOLET_TICK) / 4;

            tintRed      = level / 2;
            tintGreen    = 0;
            tintBlue     = level;
            tinted       = 1;
        }
        if (tick >= CHARON_VIOLET_FADE_TICK
            && tick < CHARON_VIOLET_FADE_TICK + CHARON_TINT_TICKS)
        {
            Sint32 level = (tick - CHARON_VIOLET_FADE_TICK) / 2;

            tintRed      = 4 - level / 4;
            tintGreen    = -(level / 2);
            tintBlue     = 8 - level / 2;
            tinted       = 1;
        }
        // DEAD: tick never reaches 412 before CHARON_TICKS; the ROM keeps the
        // test.
        if (tick >= CHARON_REDDEN_TICK && tick < 412)
        {
            tintRed   = (tick - CHARON_REDDEN_TICK) / 4;
            tintGreen = tintRed / 2 - 8;
            tintBlue  = tintRed / 8 - 4;
            tinted    = 1;
        }
        if (tinted == 1)
        {
            Uint16 *color =
                slResourceGetTableEntry(RESOURCE_CRIMSON_BEAST_TILES);

            for (i = 0; i != CHARON_BEAST_COLORS; i++, color++)
            {
                Sint32 red   = RGB_RED(*color) + tintRed;
                Sint32 green = RGB_GREEN(*color) + tintGreen;
                Sint32 blue  = RGB_BLUE(*color) + tintBlue;

                COLOR_LEVELS_CLAMP(red, green, blue);
                OBJ_PLTT_COLOR(0, i) = RGB(red, green, blue);
            }
        }
        // DEAD: tick never reaches 860 before CHARON_TICKS; the ROM keeps the
        // test.
        if (tick >= CHARON_ARRIVAL_TICK && tick < 860)
        {
            if (tick == CHARON_ARRIVAL_TICK)
            {
                VRAM_CACHE_ENTRY *objectSlots;

                fdSpriteDestroyStub((SPR *)SUMMON_SPRITES[0]);
                src = (Uint8 *)slResourceGetTableEntry(
                    RESOURCE_CRIMSON_BEAST_TILES);
                slWordsFill((Uint16 *)&OBJ_PLTT_COLOR(0, 0),
                            CHARON_BEAST_COLORS * 2,
                            COLOR_PAIR(RGB_WHITE));
                src += CHARON_BEAST_COLORS * 2;
                slDecompressTaggedLZ(src, state->sheet + CHARON_BEAST_PICTURES);
                for (i = 0, objectSlots = VramCacheEntries;
                     i != CHARON_BEAST_SPRITES;
                     i++)
                {
                    SPR *object = btEffectSpriteCreateWithTiles(
                        CHARON_BEAST_SPRITE_SIZE,
                        CHARON_BEAST_SPRITE_SIZE,
                        OBJ_SIZE_32X32 | OBJ_256_COLORS,
                        0);

                    object->image.priority = 3;
                    SUMMON_SPRITES[i]      = object;
                    slWordsCopy(OBJ_VRAM + objectSlots[object->slot].offset,
                                state->sheet + CHARON_BEAST_PICTURES
                                    + i * OBJ_32X32_8BPP_BYTES,
                                OBJ_32X32_8BPP_BYTES);
                }
                src = (Uint8 *)slResourceGetTableEntry(
                    RESOURCE_WHITE_WISPS_TILES);
                slWordsCopy((Uint16 *)&OBJ_PLTT_COLOR(CHARON_WISP_PALETTE, 0),
                            src,
                            PALETTE_BANK_BYTES);
                slWordsFill((Uint16 *)&OBJ_PLTT_COLOR(CHARON_WISP_PALETTE, 0),
                            PALETTE_BANK_BYTES,
                            COLOR_PAIR(RGB_WHITE));
                src += PALETTE_BANK_BYTES;
                slDecompressTaggedLZ(src, state->sheet + CHARON_BEAST_PICTURES);
                {
                    SPR *object = btEffectSpriteCreateWithTiles(
                        64,
                        64,
                        OBJ_SIZE_64X64,
                        OBJ_PALETTE(CHARON_WISP_PALETTE));
                    VRAM_CACHE_ENTRY *tileSlots;

                    SUMMON_SPRITES[CHARON_WISP] = object;
                    object->image.priority      = 3;
                    tileSlots                   = VramCacheEntries;
                    {
                        Uint8 *vram  = OBJ_VRAM;

                        vram        += tileSlots[object->slot].offset;
                        slWordsCopy(vram,
                                    state->sheet + CHARON_BEAST_PICTURES,
                                    OBJ_64X64_4BPP_BYTES);
                    }
                    object = btEffectSpriteCreateWithTiles(
                        64, 64, OBJ_SIZE_64X64 | OBJ_256_COLORS, 0);
                    SUMMON_SPRITES[CHARON_REVEAL] = object;
                    object->image.priority        = 2;
                    object->offsetY               = 32;
                    slWordsFill(OBJ_VRAM + tileSlots[object->slot].offset,
                                OBJ_64X64_8BPP_BYTES,
                                0);
                }
                src =
                    (Uint8 *)slResourceGetTableEntry(RESOURCE_VIOLET_PALETTE_E);
                slWordsCopy(BG_PLTT, src, SHEET_PALETTE_BYTES);
                btResourceLoadAndDecompress(RESOURCE_BLUE_GLOW_SHEET,
                                            state->sheet
                                                + CHARON_BEAST_PICTURES,
                                            0,
                                            0);
                slWordsCopy(motePictures,
                            state->sheet + CHARON_BEAST_PICTURES,
                            MOTE_SET_BYTES);
                btResourceLoadAndDecompress(RESOURCE_CURSE_SEAL_SHEET,
                                            state->sheet + CHARON_ACT_PICTURES,
                                            1,
                                            1);
                beastX = toFIXED(72);
                beastZ = toFIXED(56);
            }
            if (tick == CHARON_ORB_TICK - 1)
            {
                Sint32 bytes = CHARON_ORB_COLORS * 2;

                src = (Uint8 *)slResourceGetTableEntry(RESOURCE_RED_ORB_TILES);
                slWordsFill(
                    (Uint16 *)&OBJ_PLTT_COLOR(CHARON_ORB_PALETTE, 0), bytes, 0);
                src += bytes;
                slDecompressTaggedLZ(src, ORB_PICTURE);
                for (i = 0; i != OBJ_64X64_8BPP_BYTES; i++)
                {
                    if (ORB_PICTURE[i] != 0)
                    {
                        ORB_PICTURE[i] += CHARON_ORB_FIRST_COLOR;
                    }
                }
                // The order the pixel pairs are revealed in, after the picture:
                // each pair is swapped with one picked at random.
                for (i = 0; i != CHARON_DISSOLVE_PAIRS; i++)
                {
                    REVEAL_SOURCE[OBJ_64X64_8BPP_BYTES + i] = i;
                }
                {
                    Uint8 *slot;

                    for (i = 0, slot = REVEAL_SOURCE + OBJ_64X64_8BPP_BYTES;
                         i != CHARON_DISSOLVE_PAIRS;)
                    {
                        Uint8 *other;
                        Uint8  swap;
                        Uint8  value;
                        Uint8  mask  = CHARON_DISSOLVE_PAIRS - 1;
                        Uint8  pick  = slRandom();

                        pick        &= mask;
                        bytes        = OBJ_64X64_8BPP_BYTES;
                        other        = pick + ORB_PICTURE;
                        other       += bytes;
                        swap         = *slot;
                        value        = *other;
                        i++;
                        *slot  = value;
                        *other = swap;
                        slot++;
                    }
                }
            }
            {
                FIXED objectScale[2];

                objectPlace[3] = 0;
                objectPlace[1] = toFIXED(255);
                // Charon drifts right, rising until tick 160 and sinking slowly
                // until 332.
                if (tick < 160)
                {
                    beastX += toFIXED(1) / 8;
                    beastZ -= toFIXED(1) / 4;
                }
                else if (tick < 332)
                {
                    beastX += toFIXED(1) / 8;
                    beastZ += toFIXED(1) / 16;
                }
                else
                {
                    beastX += toFIXED(1) / 8;
                }
                // DEAD: a scale of 5/4, overwritten at once by the wisp's own;
                // the ROM keeps both stores.
                objectScale[1] = toFIXED(5) / 4;
                objectScale[0] = toFIXED(5) / 4;
                // The wisp shrinks as Charon rises and grows as it sinks.
                objectScale[0] = objectScale[1] = beastZ / 48 + toFIXED(1) / 4;
                objectPlace[0]                  = beastX + toFIXED(64);
                objectPlace[2]                  = toFIXED(144);
                fdRenderApplyProjectedPlacementStub(
                    SUMMON_SPRITES[CHARON_WISP], objectPlace, objectScale, 0);
                objectScale[1] = toFIXED(1);
                objectScale[0] = toFIXED(1);
                for (i = 0; i != CHARON_BEAST_SPRITES; i++)
                {
                    objectPlace[0] = toFIXED((i % CHARON_BEAST_COLUMNS)
                                             * CHARON_BEAST_SPRITE_SIZE)
                                   + beastX;
                    objectPlace[2] = toFIXED((i / CHARON_BEAST_COLUMNS)
                                             * CHARON_BEAST_SPRITE_SIZE)
                                   + beastZ;
                    fdRenderApplyProjectedPlacementStub(
                        SUMMON_SPRITES[i], objectPlace, objectScale, 0);
                }
            }
            if (tick == CHARON_CURSE_TICK)
            {
                src = (Uint8 *)slResourceGetTableEntry(RESOURCE_BOLT_SHEET);
                slWordsCopy(BG_PLTT, src, SHEET_PALETTE_BYTES);
            }
            // The curse seal falls turning onto the ground and fades; the swirl
            // turns under it.
            if (tick >= CHARON_CURSE_TICK && tick < CHARON_RINGS_TICK)
            {
                void         *vertices = slHeapAllocateEWRAM(32);
                RENDER_MODEL *model    = btRenderAllocateModelList(1);
                Sint32        fallTick = tick - CHARON_CURSE_TICK;
                Sint32        shade;
                Sint32        scale;

                shade = fallTick * 4 + MODEL_SHADE_INVISIBLE;
                scale = CHARON_FALL_SCALE - fallTick * CHARON_SCALE_STEP;
                if (tick > CHARON_CURSE_FADE_TICK - 1)
                {
                    shade = (CHARON_CURSE_FADE_TICK - tick) * 8;
                }
                if (scale < CHARON_SEAL_SCALE_MIN)
                {
                    scale = CHARON_SEAL_SCALE_MIN;
                }
                if (shade > 0)
                {
                    shade = 0;
                }
                model->shade = shade;
                EFFECT_SET_TRANSFER(
                    state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
                sealTexture.logWidth  = 7;
                sealTexture.logHeight = 7;
                sealTexture.pixels    = state->sheet + CHARON_ACT_PICTURES;
                model->kind           = MODEL_SHADED_ADDITIVE;
                model->texture        = &sealTexture;
                model->mesh           = BattleEffectLargeSquareMesh;
                model->vertices       = vertices;
                if (tick <= 282)
                {
                    slInitMatrix();
                    slScale(scale * 2, scale * 2, scale * 2);
                    slTranslate(-toFIXED(16), -toFIXED(8), 0);
                    slRotX(TRIG_TURN * 7 / 8);
                    slRotZ(DEGtoANG(90) - fallTick * (TRIG_TURN / 256));
                    slRotY(-fallTick * (TRIG_TURN / 64));
                    btRenderTransformVertices(
                        BattleEffectGroundSquareCorners, vertices, 4);
                    btRenderDrawModelList(model);
                }
                if (tick > CHARON_CURSE_SWIRL_TICK - 1)
                {
                    fallTick = tick - CHARON_CURSE_SWIRL_TICK;
                    shade    = fallTick * 2 + MODEL_SHADE_INVISIBLE;
                    scale = CHARON_FALL_SCALE - fallTick * CHARON_SWIRL_SHRINK;
                    if (shade < MODEL_SHADE_INVISIBLE)
                    {
                        shade = MODEL_SHADE_INVISIBLE;
                    }
                    if (shade > 0)
                    {
                        shade = 0;
                    }
                    sealTexture.logWidth  = 6;
                    sealTexture.logHeight = 6;
                    model->shade          = shade;
                    sealTexture.pixels    = state->sheet;
                    model->texture        = &sealTexture;
                    model->mesh           = BattleEffectSquareMesh;
                    model->kind           = MODEL_SHADED_ADDITIVE;
                    model->vertices       = vertices;
                    slInitMatrix();
                    slTranslate(-toFIXED(8), -toFIXED(8), 0);
                    slScale(scale, scale, scale);
                    slRotX(TRIG_TURN * 3 / 4);
                    slRotY(-fallTick * (TRIG_TURN / 64));
                    btRenderTransformVertices(
                        BattleEffectGroundSquareCorners, vertices, 4);
                    btRenderDrawModelList(model);
                }
                slHeapRelease(model);
                slHeapRelease(vertices);
            }
            // The red orb is revealed in its sprite, two pixel pairs of every
            // tile a tick, as its colours rise from black, and it shrinks away
            // to nothing.
            if (tick >= CHARON_ORB_TICK && tick < CHARON_ORB_GONE_TICK)
            {
                SCALE revealScale = CharonRevealScale;

                if (tick < CHARON_ORB_TICK + CHARON_DISSOLVE_PAIRS / 2)
                {
                    Uint8 *low  = REVEAL_SOURCE;
                    Uint8 *high = REVEAL_SOURCE + 1;

                    indices     = REVEAL_SOURCE + revealOffset;
                    for (i = 0; i != CHARON_REVEAL_TILES; i++)
                    {
                        Sint32 pair         = indices[OBJ_64X64_8BPP_BYTES] * 2;
                        Sint32 tile         = i * TILE_SIZE_8BPP;
                        Sint32 pixel        = tile + pair;
                        Uint8 *lowByte      = low + pixel;
                        Uint8 *highByte     = high + pixel;
                        Sint32 texel        = *lowByte | (*highByte << 8);

                        *(Uint16 *)(OBJ_VRAM
                                    + (tile
                                       + VramCacheEntries[((SPR *)SUMMON_SPRITES
                                                               [CHARON_REVEAL])
                                                              ->slot]
                                             .offset)
                                    + pair) = texel;
                        pair     = indices[OBJ_64X64_8BPP_BYTES + 1] * 2;
                        pixel    = tile + pair;
                        lowByte  = low + pixel;
                        highByte = high + pixel;
                        texel    = *lowByte | (*highByte << 8);
                        *(Uint16 *)(OBJ_VRAM
                                    + (tile
                                       + VramCacheEntries[((SPR *)SUMMON_SPRITES
                                                               [CHARON_REVEAL])
                                                              ->slot]
                                             .offset)
                                    + pair) = texel;
                    }
                }
                revealScale.y = revealScale.x =
                    CHARON_ORB_GONE_TICK * (toFIXED(1) / 32)
                    - tick * (toFIXED(1) / 32);
                revealPlace[3] = 0;
                revealPlace[1] = toFIXED(255);
                revealPlace[0] = toFIXED(92);
                revealPlace[2] = toFIXED(72);
                fdRenderApplyProjectedPlacementStub(
                    SUMMON_SPRITES[CHARON_REVEAL],
                    revealPlace,
                    &revealScale.x,
                    0);
                {
                    Uint16 *target =
                        slResourceGetTableEntry(RESOURCE_RED_ORB_TILES);
                    Uint16 *color =
                        (Uint16 *)&OBJ_PLTT_COLOR(CHARON_ORB_PALETTE, 0);

                    for (i = 0; i != CHARON_ORB_COLORS; i++, target++, color++)
                    {
                        Sint32 blue        = RGB_BLUE(*color);
                        Sint32 green       = RGB_GREEN(*color);
                        Sint32 red         = RGB_RED(*color);
                        Sint32 targetBlue  = RGB_BLUE(*target);
                        Sint32 targetGreen = RGB_GREEN(*target);
                        Sint32 targetRed   = RGB_RED(*target);

                        if (blue < targetBlue)
                        {
                            blue++;
                        }
                        if (green < targetGreen)
                        {
                            green++;
                        }
                        if (red < targetRed)
                        {
                            red++;
                        }
                        *color = RGB(red, green, blue);
                    }
                }
            }
            // A white flash; the backdrop comes back and fades toward a deeper
            // dusk, and three rings of fire spread, eight ticks apart.
            if (tick > CHARON_RINGS_TICK - 1)
            {
                if (tick == CHARON_RINGS_TICK)
                {
                    slWordsFill(canvas,
                                CANVAS_VIEW_BYTES,
                                CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
                    slWordsFill(
                        (Uint16 *)&OBJ_PLTT_COLOR(CHARON_ORB_PALETTE, 0),
                        CHARON_ORB_COLORS * 2,
                        COLOR_PAIR(RGB_WHITE));
                    slWordsCopy(
                        (Uint16 *)&BG_PLTT_COLOR(6, 0),
                        slResourceGetTableEntry(RESOURCE_AERIAL_VIEW_BACKDROP),
                        BATTLE_BACKGROUND_COLORS * 2);
                    src = (Uint8 *)slResourceGetTableEntry(RESOURCE_BOLT_SHEET);
                    slWordsCopy(BG_PLTT, src, SHEET_PALETTE_BYTES);
                    btResourceLoadAndDecompress(RESOURCE_FIRE_RING_TEXTURE,
                                                state->sheet
                                                    + CHARON_ACT_PICTURES,
                                                0,
                                                0);
                    btGraphicsLoadGreyRamp();
                }
                if (tick > CHARON_RINGS_TICK + 1)
                {
                    Uint16 *target =
                        slResourceGetTableEntry(RESOURCE_AERIAL_VIEW_BACKDROP);
                    Uint16 *color = (Uint16 *)&BG_PLTT_COLOR(6, 0);

                    for (i = 0; i != BATTLE_BACKGROUND_COLORS;
                         i++, target++, color++)
                    {
                        Sint32 blue  = RGB_BLUE(*color);
                        Sint32 green = RGB_GREEN(*color);
                        Sint32 red   = RGB_RED(*color);
                        Sint32 targetBlue =
                            RGB_BLUE(*target) - CHARON_DEEP_DUSK_DIMMING;
                        Sint32 targetGreen =
                            RGB_GREEN(*target) - CHARON_DEEP_DUSK_DIMMING;
                        Sint32 targetRed =
                            RGB_RED(*target) + CHARON_DUSK_REDDENING;

                        if (targetBlue < 0)
                        {
                            targetBlue = 0;
                        }
                        if (targetGreen < 0)
                        {
                            targetGreen = 0;
                        }
                        if (targetRed > RGB_LEVEL_MAX)
                        {
                            targetRed = RGB_LEVEL_MAX;
                        }
                        COLOR_STEP_DOWN(red,
                                        green,
                                        blue,
                                        targetRed,
                                        targetGreen,
                                        targetBlue,
                                        1);
                        *color = RGB(red, green, blue);
                    }
                }
                if (tick > CHARON_RINGS_TICK - 1)
                {
                    Sint32        k;
                    Sint32        ringTick;
                    Sint32        ringShade;
                    Sint32        size;
                    void         *vertices    = slHeapAllocateEWRAM(32);
                    RENDER_MODEL *model       = btRenderAllocateModelList(1);

                    fireRingTexture.logWidth  = 7;
                    fireRingTexture.logHeight = 7;
                    fireRingTexture.pixels = state->sheet + CHARON_ACT_PICTURES;
                    model->kind            = MODEL_SHADED_ADDITIVE;
                    model->texture         = &fireRingTexture;
                    model->mesh            = BattleEffectLargeSquareMesh;
                    model->vertices        = vertices;
                    for (k = 0; k != 3; k++)
                    {
                        ringTick = tick - CHARON_RINGS_TICK - k * 8;
                        if (ringTick >= 0)
                        {
                            ringShade = ringTick * 4 - 16;
                            size      = 140000 - ringTick * 6192;
                            if (size < 0)
                            {
                                size = 0;
                            }
                            if (ringShade > 0)
                            {
                                ringShade = 0;
                            }
                            model->shade = ringShade;
                            slInitMatrix();
                            slTranslate(-toFIXED(8), -toFIXED(8), 0);
                            slScale(size / 2, size, size / 2);
                            if (k == 0)
                            {
                                slRotZ(TRIG_TURN * 15 / 16);
                            }
                            else if (k == 1)
                            {
                                slRotZ(DEGtoANG(45));
                            }
                            else
                            {
                                slRotZ(TRIG_TURN * 7 / 8);
                            }
                            slRotX(TRIG_TURN / 32);
                            btRenderTransformVertices(
                                BattleEffectGroundSquareCorners, vertices, 4);
                            btRenderDrawModelList(model);
                        }
                    }
                    slHeapRelease(model);
                    slHeapRelease(vertices);
                }
            }
            // The orb turns magenta and swells from nothing, shaking from the
            // disc's tick on.
            if (tick == CHARON_MAGENTA_TICK)
            {
                slWordsFill((Uint16 *)&OBJ_PLTT_COLOR(CHARON_ORB_PALETTE, 0),
                            CHARON_ORB_COLORS * 2,
                            COLOR_PAIR(RGB(RGB_LEVEL_MAX, 0, RGB_LEVEL_MAX)));
            }
            if (tick >= CHARON_MAGENTA_TICK && tick < 351)
            {
                SCALE  finaleScale = CharonFinaleScale;
                Sint32 dx          = 0;
                Sint32 dz          = 0;

                if (tick > CHARON_DISC_TICK - 1)
                {
                    dx = CHARON_DISC_TICK - tick;
                    dz = (tick - CHARON_DISC_TICK) / 4;
                }
                finaleScale.x = finaleScale.y =
                    tick * (toFIXED(1) / 32)
                    - CHARON_MAGENTA_TICK * (toFIXED(1) / 32);
                finalePlace[3] = 0;
                finalePlace[1] = toFIXED(255);
                finalePlace[0] = toFIXED(dx) + toFIXED(92);
                finalePlace[2] = toFIXED(dz) + toFIXED(72);
                fdRenderApplyProjectedPlacementStub(
                    SUMMON_SPRITES[CHARON_REVEAL],
                    finalePlace,
                    &finaleScale.x,
                    0);
            }
            // The canvas is drawn opaque in magenta: a dark disc rimmed in
            // magenta swells, and from CHARON_DISC_SWAY_TICK sways across; the
            // backdrop flashes white twice, 19 ticks apart, from ten ticks on.
            if (tick == CHARON_DISC_TICK)
            {
                EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_CLEAR, 0);
                REG_BLDCNT = 0;
                {
                    Uint16 *entry = (Uint16 *)&BG_PLTT_COLOR(0, 1);
                    for (i = 0; i != SHEET_PALETTE_COLORS - 1; i++, entry++)
                    {
                        Sint32 red  = RGB_LEVEL_MAX - i;
                        Sint32 blue = red;

                        if (red < 0)
                        {
                            red = 0;
                        }
                        if (blue < 0)
                        {
                            blue = 0;
                        }
                        *entry = RGB(red, 0, blue);
                    }
                }
            }
            if (tick > CHARON_DISC_TICK - 1)
            {
                Sint32 radius  = (tick - (CHARON_DISC_TICK - 2)) * 4;
                Sint32 centerX = CHARON_DISC_X;

                if (tick >= CHARON_DISC_SWAY_TICK)
                {
                    centerX = (FIXEDtoINT(-(slSin((tick - CHARON_DISC_SWAY_TICK)
                                                  * (TRIG_TURN / 64))
                                            * CHARON_DISC_X)))
                            + CHARON_DISC_X;
                }
                if (tick == 360)
                {
                    state->transferMode = CANVAS_COPY;
                }
                if (tick <= 371)
                {
                    btEffectDrawShadedDiscQuarter(
                        state->sheet + CHARON_ACT_PICTURES, radius, toFIXED(1));
                }
                else
                {
                    radius = 104;
                }
                slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
                btCanvasBlitMirroredQuarters(
                    state->sheet + CHARON_ACT_PICTURES, centerX, 58, radius);
                EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                    EFFECT_CLIP_BOUNDS,
                                    BLITTER_ADDITIVE);
                blit[1] = RamHeapSlots->ramCodePaired;
            }
            for (j = 0; j != 2; j++)
            {
                Sint32 flashTick = tick - (CHARON_DISC_TICK + 10) - j * 19;

                if (flashTick == 0)
                {
                    slWordsFill((Uint16 *)&BG_PLTT_COLOR(6, 0),
                                BATTLE_BACKGROUND_COLORS * 2,
                                COLOR_PAIR(RGB_WHITE));
                }
                if (flashTick >= 0 && flashTick < 160)
                {
                    Uint16 *target =
                        slResourceGetTableEntry(RESOURCE_AERIAL_VIEW_BACKDROP);
                    Uint16 *color = (Uint16 *)&BG_PLTT_COLOR(6, 0);

                    for (i = 0; i != BATTLE_BACKGROUND_COLORS;
                         i++, target++, color++)
                    {
                        Sint32 blue  = RGB_BLUE(*color);
                        Sint32 green = RGB_GREEN(*color);
                        Sint32 red   = RGB_RED(*color);
                        Sint32 targetBlue;
                        Sint32 targetGreen;
                        Sint32 targetRed;

                        if (flashTick < 8)
                        {
                            targetBlue  = RGB_BLUE(*target);
                            targetGreen = RGB_GREEN(*target);
                            targetRed   = RGB_RED(*target);
                        }
                        else
                        {
                            targetBlue =
                                RGB_BLUE(*target) - CHARON_DUSK_DIMMING;
                            targetGreen =
                                RGB_GREEN(*target) - CHARON_DUSK_DIMMING;
                            targetRed =
                                RGB_RED(*target) + CHARON_DUSK_REDDENING;
                        }
                        if (targetBlue < 0)
                        {
                            targetBlue = 0;
                        }
                        if (targetGreen < 0)
                        {
                            targetGreen = 0;
                        }
                        if (targetRed > RGB_LEVEL_MAX)
                        {
                            targetRed = RGB_LEVEL_MAX;
                        }
                        COLOR_STEP_DOWN(red,
                                        green,
                                        blue,
                                        targetRed,
                                        targetGreen,
                                        targetBlue,
                                        2);
                        *color = RGB(red, green, blue);
                    }
                }
            }
        }
        // As the seal is stamped a ring of motes spreads from it, darker as it
        // grows.
        if (sealTick >= 0 && sealTick < 24)
        {
            Sint32 radius = tick * 2 - 104;
            Sint32 shade  = (radius - 10) / 6;
            Sint32 x;
            Sint32 y;
            Sint32 moteWidth;
            Sint32 moteHeight;
            FIXED  cosine;

            if (shade < 0)
            {
                shade = 0;
            }
            moteWidth = CHARON_RING_MOTE;
            for (i = 0, moteHeight = CHARON_RING_MOTE * 2;
                 i != CHARON_RING_MOTES;
                 i++)
            {
                x       = FIXEDtoINT(slSin(i * (TRIG_TURN / CHARON_RING_MOTES))
                               * radius * 2);
                cosine  = slCos(i * (TRIG_TURN / CHARON_RING_MOTES));
                y       = (FIXEDtoINT(cosine * radius)) + 68;
                x      += 66;
                blitters[0](canvas,
                            motePictures + shade * CHARON_RING_MOTE_BYTES,
                            x - moteWidth / 2,
                            y,
                            moteWidth,
                            moteHeight);
            }
        }
        // Before Charon comes the backdrop's green drains away, then its red.
        if (tick >= CHARON_GREEN_DRAIN_TICK && tick < CHARON_ARRIVAL_TICK)
        {
            Uint16 *color;

            for (i = 0, color = (Uint16 *)&BG_PLTT_COLOR(6, 0);
                 i != BATTLE_BACKGROUND_COLORS;
                 i++, color++)
            {
                Sint32 red   = RGB_RED(*color);
                Sint32 green = RGB_GREEN(*color);
                Sint32 blue  = RGB_BLUE(*color);

                green--;
                if (green < 0)
                {
                    red--;
                }
                if (red > RGB_LEVEL_MAX)
                {
                    red = RGB_LEVEL_MAX;
                }
                else if (red < 0)
                {
                    red = 0;
                }
                if (green > RGB_LEVEL_MAX)
                {
                    green = RGB_LEVEL_MAX;
                }
                else if (green < 0)
                {
                    green = 0;
                }
                if (blue > RGB_LEVEL_MAX)
                {
                    blue = RGB_LEVEL_MAX;
                }
                else if (blue < 0)
                {
                    blue = 0;
                }
                *color = RGB(red, green, blue);
            }
        }
        // The rune seal is stamped into the battle background's own tiles, on
        // the ground, and its colours pulse for 32 ticks.
        if (sealTick >= 0 && sealTick < 36)
        {
            if (tick == CHARON_SEAL_TICK)
            {
                Sint32 x;
                Sint32 y;

                EFFECT_SET_TRANSFER(
                    state, CANVAS_COPY_AND_DARKEN, CANVAS_FILL_WORD(4));
                src =
                    (Uint8 *)slResourceGetTableEntry(RESOURCE_RUNE_SEAL_SHEET);
                src += PALETTE_BANK_BYTES;
                slDecompressTaggedLZ(src, state->sheet + CHARON_RUNE_SEAL);
                for (y = 0; y != RUNE_SEAL_HEIGHT; y++)
                {
                    for (x = 0; x != RUNE_SEAL_WIDTH; x += 2)
                    {
                        Uint16 *dest =
                            (Uint16 *)(CHARON_SEAL_TILES
                                       + ((((y / 8) * 32 + x / 8) * 8 + (y & 7))
                                              * 8
                                          + (x & 7)));
                        Uint8 right = *dest >> 8;
                        Uint8 left  = *dest;

                        if (state->sheet[CHARON_RUNE_SEAL + y * RUNE_SEAL_WIDTH
                                         + x + 1]
                            != 0)
                        {
                            right = state->sheet[CHARON_RUNE_SEAL
                                                 + y * RUNE_SEAL_WIDTH + x + 1]
                                  + CHARON_SEAL_COLOR;
                        }
                        if (state->sheet[CHARON_RUNE_SEAL + y * RUNE_SEAL_WIDTH
                                         + x]
                            != 0)
                        {
                            left = state->sheet[CHARON_RUNE_SEAL
                                                + y * RUNE_SEAL_WIDTH + x]
                                 + CHARON_SEAL_COLOR;
                        }
                        *dest = (right << 8) | left;
                    }
                }
            }
            if (tick < CHARON_SEAL_TICK + 32)
            {
                Uint16 *color =
                    slResourceGetTableEntry(RESOURCE_RUNE_SEAL_SHEET);
                Uint16 *entry =
                    (Uint16 *)&BG_PLTT_COLOR(CHARON_SEAL_PALETTE, 0);

                for (i = 0; i != PALETTE_COLORS; i++, color++, entry++)
                {
                    Sint32 glow = (FIXEDtoINT(slCos(sealTick << 9)
                                              * CHARON_SEAL_GLOW_PULSE))
                                + CHARON_SEAL_GLOW;
                    Sint32 red   = RGB_RED(*color) + glow;
                    Sint32 green = RGB_GREEN(*color) + glow;
                    Sint32 blue  = RGB_BLUE(*color) + glow;

                    COLOR_LEVELS_CAP(red, green, blue);
                    *entry = RGB(red, green, blue);
                }
            }
        }
        // The canvas flashes as the seal comes: half bright, then white.
        if (tick == CHARON_SEAL_TICK - 2)
        {
            slWordsFill(canvas,
                        CANVAS_VIEW_BYTES,
                        CANVAS_FILL_WORD((CANVAS_LEVEL_BRIGHTEST + 1) / 2));
        }
        if (tick == CHARON_SEAL_TICK - 1)
        {
            slWordsFill(canvas,
                        CANVAS_VIEW_BYTES,
                        CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
        }
        // Until Charon comes the swirl turns on the ground, a second inside it
        // the other way; from the seal on, the charm ring and a smaller one
        // inside it turn with them.
        if (tick < CHARON_ARRIVAL_TICK)
        {
            Sint32 risingScale;
            Sint32 shade;
            Sint32 rise = toFIXED(1) / 2 - CHARON_SEAL_TICK * CHARON_SCALE_STEP;
            Sint32 base;
            Sint32 quarter;
            Sint32 twice;
            void  *vertices     = slHeapAllocateEWRAM(32);
            RENDER_MODEL *model = btRenderAllocateModelList(1);

            EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
            twice       = tick * 2;
            quarter     = tick * (CHARON_SCALE_STEP / 4);
            shade       = twice + MODEL_SHADE_INVISIBLE;
            base        = quarter * 4;
            risingScale = CHARON_SWIRL_SCALE - base;
            if (tick >= CHARON_SEAL_TICK)
            {
                risingScale = base + rise;
            }
            if (shade >= -8)
            {
                shade = -8;
            }
            if (tick > CHARON_SWIRL_FADE_TICK - 1)
            {
                shade        = 184 - tick * 2;
                model->shade = shade;
            }
            swirlTexture.logWidth  = 6;
            swirlTexture.logHeight = 6;
            swirlTexture.pixels    = state->sheet;
            model->kind            = MODEL_SHADED_ADDITIVE;
            model->texture         = &swirlTexture;
            model->mesh            = BattleEffectSquareMesh;
            model->vertices        = vertices;
            if (shade > CHARON_SWIRL_SHADE_MIN)
            {
                model->shade = shade;
                slInitMatrix();
                slTranslate(toFIXED(4), 0, 0);
                slScale(risingScale, risingScale, risingScale);
                slRotX(DEGtoANG(45));
                if (tick >= CHARON_SEAL_TICK)
                {
                    slRotY(tick * (TRIG_TURN / 64));
                }
                else
                {
                    slRotY(-tick * (TRIG_TURN / 64));
                }
                btRenderTransformVertices(
                    BattleEffectGroundSquareCorners, vertices, 4);
                btRenderDrawModelList(model);
            }
            if (tick > CHARON_SWIRL_FADE_TICK - 1)
            {
                shade        = 568 - tick * 6;
                model->shade = shade;
            }
            if (shade > CHARON_SWIRL_SHADE_MIN)
            {
                slInitMatrix();
                slTranslate(toFIXED(4), -toFIXED(16), 0);
                slMatrixScaleUniform(-CHARON_INNER_SWIRL_SCALE);
                slRotX(DEGtoANG(45));
                slRotY(-tick * (TRIG_TURN / 128));
                btRenderTransformVertices(
                    BattleEffectGroundSquareCorners, vertices, 4);
                btRenderDrawModelList(model);
            }
            if (tick >= CHARON_SEAL_TICK)
            {
                Sint32 ringShade    = tick * 2 - 208;

                swirlTexture.pixels = state->sheet + CHARON_ACT_PICTURES;
                if (ringShade >= MODEL_SHADE_INVISIBLE / 2)
                {
                    ringShade = MODEL_SHADE_INVISIBLE / 2;
                }
                model->shade = ringShade;
                slInitMatrix();
                slTranslate(toFIXED(2), -toFIXED(32), 0);
                slMatrixScaleUniform(CHARON_CHARM_RING_SCALE);
                slRotX(DEGtoANG(45));
                slRotY(tick * (TRIG_TURN / 64));
                btRenderTransformVertices(
                    BattleEffectGroundSquareCorners, vertices, 4);
                btRenderDrawModelList(model);
                // FAKEMATCH(dead): twice raised to tick though nothing reads
                // * it again.
                // * Plain drop (or using twice in ringShade/shade) is d=564
                // * (+2): 12.life drops twice = tick, while if (tick > twice)
                // * survives to 19.flow2 and rotates reload1 last_spill_reg by
                // * 2 (r2 -> r4) through the end of the function.
                if (tick > twice)
                {
                    twice = tick;
                }
                // DEAD: the swirls' test of their shade, made of tick, which is
                // never that low; the ROM keeps the test.
                if (tick > CHARON_SWIRL_SHADE_MIN)
                {
                    slInitMatrix();
                    slTranslate(toFIXED(2), -toFIXED(48), 0);
                    slMatrixScaleUniform(-CHARON_INNER_RING_SCALE);
                    slRotX(DEGtoANG(45));
                    slRotY(-tick * (TRIG_TURN / 64));
                    btRenderTransformVertices(
                        BattleEffectGroundSquareCorners, vertices, 4);
                    btRenderDrawModelList(model);
                }
            }
            slHeapRelease(model);
            slHeapRelease(vertices);
            // DEAD: each test reads the count twice and drops the first read;
            // the ROM keeps both loads.
            while (state->framesSinceTransfer, state->framesSinceTransfer <= 1)
            {
            }
        }
        state->transferPending = 1;
        slSynch(1);
    }

    slSoundPlayStub(SE_WAVE);
    if (tick < CHARON_ARRIVAL_TICK)
    {
        fdSpriteDestroyStub((SPR *)SUMMON_SPRITES[0]);
    }
    else
    {
        for (i = 0; i != CHARON_SUMMON_SPRITE_COUNT; i++)
        {
            fdSpriteDestroyStub((SPR *)SUMMON_SPRITES[i]);
        }
    }

    // Act 2. Once the shards are gone their sprite list can give way to the
    // burst pictures. The swarm's particle slots now hold the curse motes,
    // bursts and sparks over the battlefield.
    for (i = 0; i != CHARON_SHARDS; i++)
    {
        fdSpriteDestroyStub((SPR *)SHARD_SPRITES[i]);
    }
    EFFECT_RELEASE_BLITTERS();
    slPaletteLoadBasicSpriteColors();
    REG_DISPCNT = DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON;
    slSynch(1);
    battle->keepBackdropPalette = 0;
    btBackgroundLoadStub(
        BATTLE_BACKGROUND_FIXED, battle->bg, BACKGROUND_DARKENED_LEVEL);
    IWRAM_FILL_WORDS(canvas, CANVAS_BYTES, 0);
    IWRAM_FILL_WORDS((void *)BG_CHAR_BLOCK(1), CANVAS_BYTES, 0);
    ProjectionWork.centerY = BATTLE_PROJECTION_CENTER_Y;
    camera                 = RamHeapSlots->cameraState;
    shadowEdge             = 0;
    // The camera faces straight ahead through the last tick of the sweep.
    savedYaw               = camera->yaw;
    camera->yaw            = shadowEdge;
    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_CLEAR, 0);
    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    REG_BLDALPHA = BLEND_ALPHA(BLEND_WEIGHT_MAX, 4);
    REG_BG2X     = 0;
    REG_BG2CNT   = BGCNT_PRIORITY(2) | BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS
               | BGCNT_SCREEN_BASE(7);
    // The attack's ramp runs from a pink violet down to black.
    for (i = 1; i != SHEET_PALETTE_COLORS; i++)
    {
        Sint32 darkening = i * 2 / 3;
        Sint32 red       = RGB_LEVEL_MAX - darkening;
        Sint32 green     = CHARON_RAMP_GREEN - i / 2;
        Sint32 blue      = CHARON_RAMP_BLUE - darkening;

        if (red < 0)
        {
            red = 0;
        }
        if (green < 0)
        {
            green = 0;
        }
        if (blue < 0)
        {
            blue = 0;
        }
        BG_PLTT[i] = RGB(red, green, blue);
    }
    args->targets[args->targetCount] = BATTLE_UNIT_LIST_END;
    btActorSpawnObjectsForListStub(args->targets, 0);
    btEffectDrawShadedDiscQuarter(state->sheet, CHARON_SHADOW_EDGE, toFIXED(1));
    btEffectDrawShadedDiscQuarter(
        state->sheet + CHARON_ACT_PICTURES, CHARON_BUBBLE_RADIUS, toFIXED(1));
    slWordsFill(state->sheet + CHARON_SHADOW_BLOCK,
                CHARON_TEXTURE_BYTES,
                CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
    btResourceLoadAndDecompress(
        RESOURCE_GLOW_RING_TEXTURE, state->sheet + CHARON_GLOW_RING, 0, 0);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, motePictures, 0, 0);
    // DEAD: i counts to MOTE_SET_BYTES by 35, and nothing reads it; the ROM
    // keeps the add and the test.
    {
        Sint32 limit;

        i     = 0;
        limit = MOTE_SET_BYTES;
    empty:
        i += 35;
        if (i != limit)
        {
            goto empty;
        }
    }
    for (i = 0; i != CHARON_TEXTURE_BYTES; i++)
    {
        if (state->sheet[CHARON_GLOW_RING + i] != 0)
        {
            state->sheet[CHARON_GLOW_RING + i] = CANVAS_LEVEL_BRIGHTEST;
        }
    }
    IO_WRITE_QUEUE_PUSH(
        (Uint32)&REG_DISPCNT, EFFECT_DISPCNT, IO_WRITE_HALFWORD);
    for (i = 0; i != CHARON_BUBBLE_SLOTS; i++)
    {
        BUBBLES[i].variant = -i;
    }
    EFFECT_FREE_PARTICLES(
        i, CHARON_PARTICLES, CHARON_MOTE_COUNT + CHARON_BURST_COUNT);
    for (i = 0; i != args->targetCount; i++)
    {
        ACTOR *actor = (ACTOR *)btObjectGetStub(args->targets[i])->object;

        HOMES[i].x   = actor->x.fixed;
        HOMES[i].y   = actor->y.fixed;
        HOMES[i].z   = actor->z.fixed;
    }

    width   = CHARON_SHADOW_EDGE;
    dimming = CHARON_FLASH_DIMMING;
    tick    = 0;
    do
    {
        if ((PerWork.repeat & (KEY_A | KEY_B)) && tick < CHARON_SWEEP_END_TICK)
        {
            tick = CHARON_SWEEP_END_TICK;
        }
        if (tick == 0)
        {
            slSoundPlayStub(SE_WAVE);
            SHADOW_RADIUS = 160;
            shadowEdge    = 0;
            for (i = 0; i != args->targetCount; i++)
            {
                CURSES[i].variant = -1;
            }
            for (i = 0; i != args->targetCount; i++)
            {
                ACTOR *actor =
                    (ACTOR *)btObjectGetStub(args->targets[i])->object;

                btEffectTintBattler(args->targets[i],
                                    SPRITE_COLOR_NORMAL,
                                    POSE_DAMAGE,
                                    TINT_KEEP,
                                    -1);
                actor->x.fixed = -(i + 4) * toFIXED(128);
                actor->z.fixed = 0;
                actor->y.fixed = toFIXED(20);
                actor->gravity = 0;
            }
        }
        if (tick == CHARON_SWEEP_END_TICK)
        {
            EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_CLEAR, 0);
            // The battle's own background comes back as dark as a canvas
            // effect's fade leaves it.
            btColorBufferScaleStub(
                battle->palette,
                (Uint16 *)&BG_PLTT_COLOR(6, 0),
                toFIXED(1) - BACKGROUND_DARKEN_TICKS * BACKGROUND_LEVEL_STEP,
                BATTLE_BACKGROUND_COLORS);
            for (i = 0; i != args->targetCount; i++)
            {
                ACTOR *actor =
                    (ACTOR *)btObjectGetStub(args->targets[i])->object;

                SET_ACTOR_POSITION(actor, 0, toFIXED(124), 0);
                actor->gravity = 0;
            }
        }
        if (tick == CHARON_DAMAGE_TICK)
        {
            EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
        }

        // The blast begins as the disc closes. Sparks fly from the
        // middle and the targets are thrown up, flashing white.
        if (tick >= CHARON_FINALE_TICK)
        {
            if (tick == CHARON_FINALE_TICK)
            {
                for (i = 0; i != CHARON_BURST_COUNT; i++)
                {
                    Sint32 speed               = (slRandom() & 511) + 32;
                    Sint32 angle               = slRandom();

                    CHARON_BURSTS[i].x         = toFIXED(60);
                    CHARON_BURSTS[i].y         = toFIXED(60);
                    CHARON_BURSTS[i].velocityX = (slSin(angle) * speed) >> 5;
                    CHARON_BURSTS[i].velocityY = (slCos(angle) * speed) >> 5;
                    CHARON_BURSTS[i].variant   = 0;
                }
                for (i = 0; i != CHARON_SPARK_COUNT; i++)
                {
                    Sint32 speed               = (slRandom() & 255) + 32;
                    Sint32 angle               = slRandom();

                    CHARON_SPARKS[i].x         = toFIXED(60);
                    CHARON_SPARKS[i].y         = toFIXED(60);
                    CHARON_SPARKS[i].velocityX = (slSin(angle) * speed) >> 6;
                    CHARON_SPARKS[i].velocityY = (slCos(angle) * speed) >> 6;
                    CHARON_SPARKS[i].variant   = (slRandom() & 15) + 16;
                }
                btResourceLoadAndDecompress(
                    RESOURCE_FLASH_BURST_SHEET, BURST_PICTURES, 1, 0);
                slSoundPlayStub(SE_CLATTER);
                slWordsFill(canvas,
                            CANVAS_VIEW_BYTES,
                            CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
                REG_BG2CNT = BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS
                           | BGCNT_SCREEN_BASE(7);
                EFFECT_SET_TRANSFER(
                    state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
                for (i = 0; i != args->targetCount; i++)
                {
                    ACTOR *actor =
                        (ACTOR *)btObjectGetStub(args->targets[i])->object;

                    SET_ACTOR_POSITION(actor, 0, toFIXED(32), HOMES[i].z);
                }
                for (i = 0; i != args->targetCount; i++)
                {
                    Sint32 roll      = slRandom();
                    Sint32 percent   = (slRandom() & 31) + 120;
                    Sint32 velocityY = roll * 2 + toFIXED(2);

                    btEffectStartActorMotion(args->targets[i],
                                             1,
                                             toFIXED(4),
                                             toFIXED(8),
                                             velocityY,
                                             percent);
                    btEffectTintBattler(args->targets[i],
                                        SPRITE_COLOR_WHITE,
                                        POSE_DAMAGE,
                                        i,
                                        32);
                }
                state->shakeFrame = 3;
            }
            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                                EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP,
                                BLITTER_MAX);
            blitters[0] = (RamHeapSlots->ramCode);
            for (i = 0; i != CHARON_BURSTS_DRAWN; i++)
            {
                PARTICLE *burst = &CHARON_BURSTS[i];

                if (burst->variant >= 0 && burst->variant < CHARON_BURST_TICKS)
                {
                    Sint32 row =
                        (burst->variant / 4) * PICTURE_BYTES(FLASH_BURST);
                    Uint8 *buf = BURST_PICTURES;
                    Sint32 x   = (FIXEDtoINT(burst->x)) - FLASH_BURST_WIDTH / 2;

                    row += (Sint32)buf;
                    buf  = (Uint8 *)row;
                    blitters[0](canvas,
                                buf,
                                x,
                                (FIXEDtoINT(burst->y)) - FLASH_BURST_HEIGHT / 2,
                                FLASH_BURST_WIDTH,
                                FLASH_BURST_HEIGHT);
                    btParticleAdvanceWithGravity2D(burst, 60, -toFIXED(1) / 8);
                }
                burst->variant++;
            }
            for (i = 0; i != CHARON_SPARK_COUNT; i++)
            {
                PARTICLE *spark = &CHARON_SPARKS[i];

                if (spark->variant >= 0)
                {
                    Sint32 size = (spark->variant >> 3) + 2;
                    Sint32 k;

                    for (k = 0; k != 4; k++)
                    {
                        blitters[0](canvas,
                                    motePictures
                                        + BattleEffectMotePictures[size - 1],
                                    (FIXEDtoINT(spark->x)) - size / 2,
                                    (FIXEDtoINT(spark->y)) - size,
                                    size,
                                    size * 2);
                        btParticleAdvanceWithGravity2D(spark, 63, 0);
                        if (spark->y > toFIXED(112))
                        {
                            spark->velocityY = -spark->velocityY;
                        }
                    }
                    spark->variant--;
                }
            }
            slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
        }
        // The backdrop flashes white three times as the targets are drawn in.
        if (tick < CHARON_SWEEP_END_TICK)
        {
            for (i = 0; i != CHARON_FLASHES; i++)
            {
                const Uint8 *flashTicks = CharonFlashTicks;
                if (tick == flashTicks[i])
                {
                    slWordsFill((Uint16 *)&BG_PLTT_COLOR(6, 0),
                                BATTLE_BACKGROUND_COLORS * 2,
                                COLOR_PAIR(RGB_WHITE));
                }
                if (tick >= flashTicks[i] + 1 && tick < flashTicks[i] + 16)
                {
                    Uint16 *target = RamHeapSlots->battleState->palette;
                    Uint16 *color  = (Uint16 *)&BG_PLTT_COLOR(6, 0);

                    for (j = 0; j != BATTLE_BACKGROUND_COLORS; j++)
                    {
                        Sint32 targetRed = RGB_RED(target[j]) - dimming / 2;
                        Sint32 targetGreen =
                            RGB_GREEN(target[j]) - CHARON_FLASH_DIMMING;
                        Sint32 targetBlue = RGB_BLUE(target[j]) - dimming / 2;
                        Sint32 red        = RGB_RED(color[j]);
                        Sint32 green      = RGB_GREEN(color[j]);
                        Sint32 blue       = RGB_BLUE(color[j]);

                        if (targetRed < 0)
                        {
                            targetRed = 0;
                        }
                        if (targetGreen < 0)
                        {
                            targetGreen = 0;
                        }
                        if (targetBlue < 0)
                        {
                            targetBlue = 0;
                        }
                        // COLOR_STEP_DOWN's step of 2, red first and each test
                        // target first: written out, as the macro's form would
                        // not build the same code here.
                        if (targetRed < red - 1)
                        {
                            red -= 2;
                        }
                        if (targetGreen < green - 1)
                        {
                            green -= 2;
                        }
                        if (targetBlue < blue - 1)
                        {
                            blue -= 2;
                        }
                        color[j] = RGB(red, green, blue);
                    }
                }
            }
        }

        // Only the sweep scrolls the background. The disc closes with
        // the camera back at its battle angle.
        if (tick > CHARON_SWEEP_END_TICK)
        {
            if (tick == CHARON_SWEEP_END_TICK + 1)
            {
                BgScrollWork[1].x    = savedScrollX;
                backgroundView->busy = 0;
                camera->yaw          = savedYaw;
            }
            if (tick < CHARON_SHADOW_END_TICK)
            {
                Sint32 step   = 8 - (tick - CHARON_SWEEP_END_TICK) / 6;
                Sint32 wave   = SHADOW_RADIUS;

                SHADOW_RADIUS = wave - step;
                if (wave > 0)
                {
                    btEffectDrawShadedDiscQuarter(
                        state->sheet, wave, toFIXED(1));
                    btCanvasBlitMirroredQuarters(state->sheet, 60, 60, wave);
                }
            }
        }
        else
        {
            // The shadow draws back to the right from tick 4, and sweeps back
            // from tick 108.
            if (tick >= 4 && tick < 26)
            {
                shadowEdge += 4;
            }
            if (tick > 107)
            {
                shadowEdge -= 8;
                if (shadowEdge < 0)
                {
                    shadowEdge = 0;
                }
            }
            for (i = 0; i != args->targetCount; i++)
            {
                ACTOR *actor =
                    (ACTOR *)btObjectGetStub(args->targets[i])->object;
                PARTICLE *curse  = &CURSES[i];
                Sint32    caught = 0;

                if (actor->y.fixed < toFIXED(100))
                {
                    if (curse->variant == -1)
                    {
                        actor->x.fixed += toFIXED(10);
                    }
                    else
                    {
                        actor->x.fixed += toFIXED(2);
                    }
                    if (curse->variant == -1)
                    {
                        if (actor->x.fixed > toFIXED(48))
                        {
                            caught = 1;
                        }
                        if (caught == 1)
                        {
                            curse->variant = 0;
                            btEffectPosProjectScaledBattler(
                                args->targets[i], (SCREEN_POINT *)curse);
                            slSoundPlayStub(SE_CURSE);
                            for (j = 0; j != CHARON_CURSE_MOTES; j++)
                            {
                                Sint32 angle = slRandom() & (TRIG_TURN / 2 - 1);
                                Sint32 speed;
                                PARTICLE *mote =
                                    &CHARON_PARTICLES[i * CHARON_CURSE_MOTES
                                                      + j];

                                speed           = (slRandom() & 255) + 256;

                                // The canvas is half the screen's width.
                                mote->x         = curse->x * (toFIXED(1) / 2);
                                mote->y         = toFIXED(curse->y);
                                mote->velocityX = -(slSin(angle) * speed) >> 7;
                                mote->velocityY = (slCos(angle) * speed) >> 6;
                                mote->variant   = (slRandom() & 15) + 16;
                            }
                        }
                    }
                }
                if (curse->variant == 2 || curse->variant == 7)
                {
                    btEffectTintBattler(args->targets[i],
                                        SPRITE_COLOR_WHITE,
                                        POSE_DAMAGE,
                                        i,
                                        32);
                }
                // FAKEMATCH(dead): nothing reads caught again. 12.life drops
                // the store, but the test survives register allocation.
                // Removing it drops actor from 33 weighted uses across 97
                // instructions to 30 across 96. Below 32 uses, the allocator's
                // floor_log2 factor falls from 5 to 4, putting actor behind
                // i and swapping r9 and sl. Giving the other loops separate
                // counters also shortens i's live range, leaving i ahead.
                if (actor == 0)
                {
                    caught = 2;
                }
                if (curse->variant == 6)
                {
                    btEffectTintBattler(args->targets[i],
                                        SPRITE_COLOR_HIDDEN,
                                        TINT_KEEP,
                                        i,
                                        32);
                }
                if (curse->variant == 8)
                {
                    SET_ACTOR_POSITION(actor, 0, toFIXED(148), 0);
                }
            }
            if (tick >= 0)
            {
                BgScrollWork[1].x -= 12;
                EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                                    EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_Y,
                                    BLITTER_MAX);
                {
                    Sint32    phase;
                    Sint32    halfWidth;
                    PARTICLE *band;
                    Sint32    x;
                    Sint32    y;
                    Sint32    lastEndY;

                    // The shadow's edge slants right down the screen, 8 pixels
                    // a band, each band wavering on a sine. The last band's
                    // rounded end is drawn the other way up, from y 64, under
                    // the third's.
                    for (i        = 0,
                        lastEndY  = -26,
                        y         = 0,
                        x         = shadowEdge,
                        phase     = tick * (TRIG_TURN / 64),
                        band      = SHADOW_BANDS,
                        halfWidth = width / 2;
                         i != CHARON_SHADOW_BANDS;
                         lastEndY += CHARON_SHADOW_BAND_HEIGHT,
                        y         += CHARON_SHADOW_BAND_HEIGHT,
                        x         += 8,
                        phase     += DEGtoANG(45),
                        band++,
                        i++)
                    {
                        band->x = x + (FIXEDtoINT(slSin(phase) * 4));
                        band->y = y;
                        if (i == CHARON_SHADOW_BANDS - 1)
                        {
                            band->x -= 8;
                            band->y  = lastEndY;
                            slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
                            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                                                EFFECT_CLIP_BOUNDS,
                                                BLITTER_MAX);
                        }
                        (RamHeapSlots->ramCode)(canvas,
                                                state->sheet,
                                                band->x - halfWidth,
                                                band->y,
                                                halfWidth,
                                                width);
                    }
                }
                slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
                for (i = 0; i != CHARON_BUBBLES; i++)
                {
                    PARTICLE *bubble = &BUBBLES[i];

                    if (++bubble->variant == 4)
                    {
                        bubble->variant = 0;
                    }
                    if (bubble->variant == 0)
                    {
                        bubble->x =
                            toFIXED(slRandom() % 24 + shadowEdge - i * 2);
                        bubble->y = toFIXED(80) + i * toFIXED(3);
                        bubble->velocityX =
                            -(slRandom() & TRIG_ANGLE_MASK) - toFIXED(0.25);
                        bubble->velocityY = -toFIXED(1);
                    }
                    if (bubble->variant >= 0)
                    {
                        btCanvasBlitMirroredQuarters(state->sheet
                                                         + CHARON_ACT_PICTURES,
                                                     FIXEDtoINT(bubble->x),
                                                     FIXEDtoINT(bubble->y),
                                                     CHARON_BUBBLE_RADIUS);
                        bubble->x += bubble->velocityX;
                        bubble->y += bubble->velocityY;
                    }
                }
                EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                                    EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP,
                                    BLITTER_MAX);
                blitters[0] = (RamHeapSlots->ramCode);
                for (i = 0; i != CHARON_SHADOW_BANDS; i++)
                {
                    Sint32 length = 120 - SHADOW_BANDS[i].x;

                    if (length > 0)
                    {
                        blitters[0](canvas,
                                    state->sheet + CHARON_SHADOW_BLOCK,
                                    SHADOW_BANDS[i].x,
                                    i * CHARON_SHADOW_BAND_HEIGHT,
                                    length,
                                    CHARON_SHADOW_BAND_HEIGHT);
                    }
                }
                slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
                EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                                    EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP,
                                    BLITTER_TRANSPARENT);
                blitters[0] = (RamHeapSlots->ramCode);
                for (i = 0; i != CHARON_MOTE_COUNT; i++)
                {
                    PARTICLE *mote = &CHARON_PARTICLES[i];

                    if (mote->variant >= 0)
                    {
                        Sint32 size = (mote->variant >> 3) + 2;

                        blitters[0](canvas,
                                    motePictures
                                        + BattleEffectMotePictures[size - 1],
                                    (FIXEDtoINT(mote->x)) - size / 2,
                                    (FIXEDtoINT(mote->y)) - size,
                                    size,
                                    size * 2);
                        btParticleAdvanceWithGravity2D(mote, 60, 0);
                        mote->variant--;
                    }
                }
                slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
            }
            {
                void         *vertices    = slHeapAllocateEWRAM(32);
                RENDER_MODEL *model       = btRenderAllocateModelList(1);

                glowRingTexture.logWidth  = 6;
                glowRingTexture.logHeight = 6;
                glowRingTexture.pixels    = state->sheet + CHARON_GLOW_RING;
                model->kind               = MODEL_SHADED;
                model->mesh               = BattleEffectSquareMesh;
                model->texture            = &glowRingTexture;
                model->vertices           = vertices;
                for (i = 0; i != args->targetCount; i++)
                {
                    PARTICLE *curse = &CURSES[i];
                    Sint32    timer = curse->variant;

                    if (timer >= 0 && timer < 18)
                    {
                        Sint32 step  = timer * 3;
                        Sint32 shade = step + MODEL_SHADE_INVISIBLE;
                        Sint32 size =
                            step * CHARON_GLOW_RING_GROWTH + toFIXED(1) / 32;

                        curse->variant = timer + 1;
                        model->shade   = shade;
                        slInitMatrix();
                        slTranslate(INTtoFIXED(curse->x / 2 - 56),
                                    INTtoFIXED(curse->y - 56),
                                    0);
                        slScale(size / 3, size, size);
                        slRotX(TRIG_TURN * 3 / 4);
                        btRenderTransformVertices(
                            BattleEffectGroundSquareCorners, vertices, 4);
                        btRenderDrawModelList(model);
                    }
                    // A release only sets its pool back to the block, so the
                    // next target still draws from the same model.
                    slHeapRelease(model);
                    slHeapRelease(vertices);
                }
            }
        }
        btCameraApplyVerticalShake(8);
        btEffectCountDownBattlerTints();
        state->transferPending = 1;
        slSynch(1);
        tick++;
    } while (tick != CHARON_ATTACK_TICKS);
    // DEAD: an empty loop over the targets; the ROM keeps its count and test.
    for (i = 0; i != args->targetCount; i++)
    {
    }
    slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
    slCloseEvent(btEffectTransferCanvas);
    btEffectEndCanvasLayer();
}

// One quad of a vertex strip: its upper and lower triangles.
typedef struct STRIP_QUAD
{
    MESH_TRIANGLE upper;
    MESH_TRIANGLE lower;
} STRIP_QUAD;

// Builds count quads of a vertex strip two vertices apart, each width texels
// wide and height texels tall, and ends the list with an empty triangle.
void btRenderBuildQuadStrip(void  *rawQuad,
                            Sint32 width,
                            Sint32 height,
                            Sint32 count)
{
    STRIP_QUAD *quad = rawQuad;
    Sint32      i;

    for (i = 0; i != count; i++)
    {
        quad[i].upper.uv[0][1]  = 1;
        quad[i].upper.uv[2][1]  = 1;
        quad[i].lower.uv[2][1]  = 1;
        quad[i].upper.vertex[0] = i * 2;
        quad[i].upper.uv[0][0]  = i * width;
        quad[i].upper.uv[1][0]  = i * width;
        quad[i].upper.uv[2][0]  = i * width + width - 1;
        quad[i].lower.uv[0][0]  = i * width;
        quad[i].lower.uv[1][0]  = i * width + width - 1;
        quad[i].lower.uv[2][0]  = i * width + width - 1;
        quad[i].upper.vertex[1] = i * 2 + 1;
        quad[i].upper.vertex[2] = i * 2 + 2;
        quad[i].lower.vertex[0] = i * 2 + 1;
        quad[i].lower.vertex[2] = i * 2 + 2;
        quad[i].lower.vertex[1] = i * 2 + 3;
        quad[i].upper.uv[1][1]  = height - 1;
        quad[i].lower.uv[0][1]  = height - 1;
        quad[i].lower.uv[1][1]  = height - 1;
    }
    SET_VECTOR(quad[count].upper.vertex, 0, 0, 0);
}
