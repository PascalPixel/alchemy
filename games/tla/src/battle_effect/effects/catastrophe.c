// The Catastrophe summon: the chained demon over a red sky, its sword's orb
// landing far below, and lightning and smoke sweeping over the foes.

#include "../battle_effect_internal.h"
#include "../effect_canvas.h"
#include "../effect_models.h"
#include "../effect_pictures.h"
#include "../effect_sprites.h"
#include "../effect_summons.h"
#include "battle/battle_side.h"
#include "battle/battle_state.h"
#include "battle_effect/battle_effect_table.h"
#include "field/stubs.h"

extern const SCALE  CatastropheUnitScale;

// Catastrophe's burst mesh.
extern const Uint16 CatastropheForkMesh[];
// Catastrophe: the flashes, the demon's, armour's and mirrored demon's sprites,
// the bursts of lightning and the glints.
extern const Uint16 CatastropheFlashTicks[];
extern const Uint16 CatastropheFlashLengths[];
extern const Uint8  CatastropheDemonX[];
extern const Uint8  CatastropheDemonZ[];
extern const Uint8  CatastropheArmourX[];
extern const Uint16 CatastropheArmourZ[];
extern const Uint8  CatastropheMirroredDemonX[];
extern const Uint8  CatastropheMirroredDemonZ[];
extern const Uint16 CatastropheForkStarts[];
extern const Uint8  CatastropheForkX[];
extern const Uint8  CatastropheForkY[];
extern const Uint8  CatastropheForkPictures[];
extern const Uint16 CatastropheCanvasFlashTicks[];
extern const Uint8  CatastropheGlintFlips[];
extern const Sint16 CatastropheBoltRolls[];
// Catastrophe's lightning strikes, by bolt and step.
extern const Uint8  CatastropheStrikeX[CATASTROPHE_STRIKES]
                                     [CATASTROPHE_STRIKE_STEPS];
extern const Uint8 CatastropheStrikeY[CATASTROPHE_STRIKES]
                                     [CATASTROPHE_STRIKE_STEPS];
extern const Uint16 CatastropheStrikeTicks[CATASTROPHE_STRIKES]
                                          [CATASTROPHE_STRIKE_STEPS + 1];
extern const Uint8 CatastropheStrikeSpeedsY[CATASTROPHE_STRIKES]
                                           [CATASTROPHE_STRIKE_STEPS];
extern const CATASTROPHE_STRIKE_TABLE CatastropheStrikeRolls;
extern const CATASTROPHE_STRIKE_TABLE CatastropheStrikeTurns;
extern const CATASTROPHE_STRIKE_TABLE CatastropheStrikePictures;

// Where FlashBurstSheet is decoded in the effect's pictures.
#define CATASTROPHE_FLASH_BURST_PICTURES 6144

// Where Catastrophe decodes its pictures: JaggedStreakSheet in act one;
// PentagonSealTexture after TriangleSealTexture, in the pictures in act one and
// the map cell buffer in act two; SwirlTexture and then FireRingTexture in the
// map cell buffer; and TornadoSheet (act two) or ClawSlashSheet (act three),
// whose glints and slash the last acts sweep across.
#define CATASTROPHE_JAGGED_STREAKS       8192
#define CATASTROPHE_PENTAGON_SEAL        4096
#define CATASTROPHE_RING                 8192
#define CATASTROPHE_SWEEP_PICTURES       2048

// LightningTexture's two 32x48 forks, which flash in act one's sky.
#define LIGHTNING_FORK_WIDTH             32
#define LIGHTNING_FORK_HEIGHT            48
// JaggedStreakSheet's three streaks (defined in battle_effect_internal.h), and
// the four 32x128 textures act two copies LightningBoltSheet's bolts into,
// each bolt in the middle of its own, after TornadoSheet's glints.
#define BOLT_TEXTURE_WIDTH               32
#define BOLT_TEXTURE_HEIGHT              128
#define CATASTROPHE_BOLT_TEXTURES        (CATASTROPHE_SWEEP_PICTURES + GLINT_SET_BYTES)
#define CATASTROPHE_BOLT_TEXTURE_COUNT   4

// Catastrophe's sprites, all 32x32: the chained demon (ChainedDemonTiles), its
// mirrored copy's six, the golden shield, and the eleven of the sword (its
// hilt's five, then its white blade's six). The demon's lowest four are copies
// of its top row, sharing their tiles: those show the sprite sheet's last four
// pictures, and the top row's own between CATASTROPHE_ROW_SWAP_TICK and
// CATASTROPHE_ROW_RESTORE_TICK.
#define CATASTROPHE_DEMON                0
#define CATASTROPHE_DEMON_TILED          24
#define CATASTROPHE_DEMON_SWAPPED        24
#define CATASTROPHE_DEMON_SWAPPED_COUNT  4
#define CATASTROPHE_DEMON_COUNT          28
#define CATASTROPHE_MIRRORED_DEMON       28
#define CATASTROPHE_MIRRORED_DEMON_COUNT 6
#define CATASTROPHE_SHIELD               34
#define CATASTROPHE_SHIELD_COUNT         5
#define CATASTROPHE_SWORD                39
#define CATASTROPHE_HILT_COUNT           5
#define CATASTROPHE_BLADE                44
#define CATASTROPHE_BLADE_COUNT          6
#define CATASTROPHE_SWORD_COUNT                                                \
    (CATASTROPHE_HILT_COUNT + CATASTROPHE_BLADE_COUNT)
#define CATASTROPHE_SPRITES      50
// ChainedDemonTiles' colours, OBJ palette 0 to 191.
#define CATASTROPHE_DEMON_COLORS 192
// Where the decoded ChainedDemonTiles keeps its last four pictures in the map
// cell buffer, and where they are kept again, after the top row's.
#define CATASTROPHE_DEMON_LOWEST_PICTURES                                      \
    (CATASTROPHE_DEMON_TILED * OBJ_32X32_8BPP_BYTES)
#define CATASTROPHE_DEMON_KEPT_PICTURES                                        \
    (CATASTROPHE_DEMON_SWAPPED_COUNT * OBJ_32X32_8BPP_BYTES)
// The OBJ palettes of the shield, the sword's hilt and its blade.
#define CATASTROPHE_SHIELD_PALETTE       12
#define CATASTROPHE_HILT_PALETTE         13
#define CATASTROPHE_BLADE_PALETTE        14
// The ticks of act one, unless A or B skips it, and its turns. Out of the dark
// the sword's blade comes down and shows dark blue (CATASTROPHE_BLADE_TICK),
// gleams pale and darkens again (CATASTROPHE_GLEAM_TICK); the chained demon
// comes out of the dark in blue (CATASTROPHE_EMERGE_TICK), is held there from
// CATASTROPHE_BLUE_TICK and darkens (CATASTROPHE_DARKEN_TICK); it shows in its
// colours, washed with blue, and darkens to black (CATASTROPHE_GLIMPSE_TICK).
// Then it flashes white (CATASTROPHE_REVEAL_TICK) and its colours come back out
// of the white from CATASTROPHE_REVEAL_FADE_TICK, while the view bobs
// (CATASTROPHE_BOB_TICK) and sinks (CATASTROPHE_SINK_TICK). The shield and the
// sword draw apart (CATASTROPHE_DRAW_BACK_TICK) and the demon swings
// (CATASTROPHE_SWING_TICK to CATASTROPHE_SWING_END_TICK), reddening as its
// three strikes flash from CATASTROPHE_STRIKE_TICK; the canvas flickers white
// from CATASTROPHE_FLICKER_TICK, the seal opens below (CATASTROPHE_SEAL_TICK)
// and the orb swells over it as the red haze dims (CATASTROPHE_ORB_TICK), the
// view dives after the blade (CATASTROPHE_DIVE_TICK), and the blade's orb lands
// in a white flash and a ring of fire (CATASTROPHE_LANDING_TICK), the canvas
// flashing twice more from CATASTROPHE_AFTERFLASH_TICK.
#define CATASTROPHE_ACT_ONE_TICKS        637
#define CATASTROPHE_BLADE_TICK           106
#define CATASTROPHE_GLEAM_TICK           154
#define CATASTROPHE_EMERGE_TICK          226
#define CATASTROPHE_BLUE_TICK            242
#define CATASTROPHE_DARKEN_TICK          256
#define CATASTROPHE_GLIMPSE_TICK         282
#define CATASTROPHE_REVEAL_TICK          324
#define CATASTROPHE_REVEAL_FADE_TICK     332
#define CATASTROPHE_BOB_TICK             370
#define CATASTROPHE_SINK_TICK            390
#define CATASTROPHE_DRAW_BACK_TICK       420
#define CATASTROPHE_SWING_TICK           472
#define CATASTROPHE_SWING_END_TICK       486
#define CATASTROPHE_STRIKE_TICK          489
#define CATASTROPHE_DIVE_TICK            506
#define CATASTROPHE_FLICKER_TICK         537
#define CATASTROPHE_SEAL_TICK            552
#define CATASTROPHE_ORB_TICK             554
#define CATASTROPHE_LANDING_TICK         602
#define CATASTROPHE_AFTERFLASH_TICK      630
// From CATASTROPHE_WITHDRAW_TICK the shield and the sword rise out of sight, 8
// pixels a tick for CATASTROPHE_WITHDRAW_TICKS, after which no sprite is drawn.
#define CATASTROPHE_WITHDRAW_TICK        584
#define CATASTROPHE_WITHDRAW_TICKS       10
// The seal lies CATASTROPHE_SEAL_Y pixels below the demon's sprites, moving
// with them as the view climbs and dives (cameraZ); the swirl over it, the
// jagged streak that strikes it and the streaks that burst where the orb lands
// stand a little higher.
#define CATASTROPHE_SEAL_Y               230
// The seal's triangles fold up from CATASTROPHE_SEAL_FOLD_TICK, and the swirl
// over it swells faster from CATASTROPHE_SWIRL_SWELL_TICK.
#define CATASTROPHE_SEAL_FOLD_TICK       580
#define CATASTROPHE_SWIRL_SWELL_TICK     590
// The demon's lowest four sprites show its top row's pictures from
// CATASTROPHE_ROW_SWAP_TICK until CATASTROPHE_ROW_RESTORE_TICK.
#define CATASTROPHE_ROW_SWAP_TICK        339
#define CATASTROPHE_ROW_RESTORE_TICK     450
// From this tick the canvas is drawn in front of the sprites.
#define CATASTROPHE_CANVAS_FRONT_TICK    440
// The jagged streaks that burst where the orb lands start five times their
// width and narrow by this much a tick from ten ticks on, to their own.
#define CATASTROPHE_LANDING_BURST_SHRINK 61845
// As the demon swings its sword (ticks 472 to 485), the shield moves right and
// the sword left by CATASTROPHE_SWING_DRIFT a tick, less a sixteenth of a pixel
// more each tick, and both sink CATASTROPHE_SWING_SINK a tick.
#define CATASTROPHE_SWING_DRIFT          120000
#define CATASTROPHE_SWING_SINK           (toFIXED(1) + 10000)
// From CATASTROPHE_DIVE_TICK the view dives after the sword's blade, the demon
// rising out of sight, at twice a speed that starts at
// CATASTROPHE_DIVE_SPEED_START and grows by CATASTROPHE_DIVE_ACCELERATION a
// tick to CATASTROPHE_DIVE_SPEED_MAX, ten ticks on.
#define CATASTROPHE_DIVE_SPEED_START     50768
#define CATASTROPHE_DIVE_ACCELERATION    7296
#define CATASTROPHE_DIVE_SPEED_MAX       120000
// Where the objects' first 240 colours are kept in the effect's pictures, which
// the objects fade from.
#define CATASTROPHE_SAVED_OBJ_PALETTE    20480
#define CATASTROPHE_SAVED_OBJ_COLORS     240
// Act one's claps of thunder, each flashing the backdrop blue, and the ticks
// after CATASTROPHE_CANVAS_FLASH_START on which the canvas flashes white.
#define CATASTROPHE_FLASHES              18
#define CATASTROPHE_CANVAS_FLASHES       17
#define CATASTROPHE_CANVAS_FLASH_START   242
// The level the canvas flashes to: on those ticks, every other tick from 537 to
// 592, and at 630 and 634.
#define CATASTROPHE_FLASH_LEVEL          31
// The sparks each step throws. The strike tables count ticks at twice the
// act's pace from the first strike's first step,
// CATASTROPHE_STRIKE_TABLE_START.
#define CATASTROPHE_STRIKE_SPARKS        10
#define CATASTROPHE_STRIKE_TABLE_START   492
// The forks of lightning that flash in act one's sky.
#define CATASTROPHE_FORKS                7
// The seal's three triangles, round its pentagon.
#define CATASTROPHE_SEAL_TRIANGLES       3
// The orb's disc is drawn this much brighter than full, its middle held at the
// brightest level.
#define CATASTROPHE_ORB_BRIGHTNESS       (toFIXED(1) + 30000)
// Act two's orb is centred at this x on the canvas, and at this y as it starts,
// before it rises and swells; its sparks fly out from (x, y).
#define CATASTROPHE_ORB_CENTER           60
// The seal: the pentagon laid back by CATASTROPHE_SEAL_TILT, its three
// triangles turned up from its edges by as much as CATASTROPHE_SEAL_SIDE_TILT,
// and its largest scale.
#define CATASTROPHE_SEAL_TILT            18768
#define CATASTROPHE_SEAL_SIDE_TILT       19712
#define CATASTROPHE_SEAL_SCALE_MAX       140600
// The pentagon swells by CATASTROPHE_SEAL_GROWTH a tick; its triangles fold up
// by CATASTROPHE_SEAL_FOLD a tick, and the swirl over it swells
// CATASTROPHE_SWIRL_GROWTH a tick faster still.
#define CATASTROPHE_SEAL_GROWTH          4424
#define CATASTROPHE_SEAL_FOLD            1096
#define CATASTROPHE_SWIRL_GROWTH         11060
// The swirl and the rings of fire are drawn squashed to under half their
// height, as ellipses.
#define CATASTROPHE_GROUND_FLATTEN       32000
// The swirl over the seal rises this much a tick for its first
// CATASTROPHE_SWIRL_RISE_TICKS ticks.
#define CATASTROPHE_SWIRL_RISE           120000
#define CATASTROPHE_SWIRL_RISE_TICKS     7
// The seal's scale as act two opens, under the orb, before it swells.
#define CATASTROPHE_AERIAL_SEAL_SCALE    (toFIXED(1) + 20000)
// How fast the rings of fire grow, a tick.
#define CATASTROPHE_RING_GROWTH          12192
// Act two, CATASTROPHE_AERIAL_TICKS long: at CATASTROPHE_AERIAL_FLASH_TICK the
// backdrop shows in negative for three ticks, the canvas flashing white on the
// third, and rings of fire spread; at CATASTROPHE_AERIAL_LAUNCH_TICK the
// backdrop's red drains to blue and glints sparkle round the orb; at
// CATASTROPHE_AERIAL_BURST_TICK the backdrop turns negative again, to gold and
// green, and bolts shoot out; from CATASTROPHE_AERIAL_WASH_TICK the canvas
// washes out pale, then white.
#define CATASTROPHE_AERIAL_TICKS         160
#define CATASTROPHE_AERIAL_FLASH_TICK    80
#define CATASTROPHE_AERIAL_LAUNCH_TICK   96
#define CATASTROPHE_AERIAL_BURST_TICK    128
#define CATASTROPHE_AERIAL_WASH_TICK     140
// Act two's bolts, and the sparks after them in state->particles.
#define CATASTROPHE_BOLTS                16
#define CATASTROPHE_SPARKS               48
// Late in act two the canvas is cleared each tick to this pale level, the land
// washing out, and then to the brightest, white.
#define CATASTROPHE_WASH_LEVEL           16
// Act three's buffers in the map cell buffer: the smoke band's corners at its
// start, their transformed vertices, its strip mesh, LightningBoltSheet's four
// bolts, and the particles: the flash bursts fragment off the band, then the
// debris; and the ticks each lives.
#define CATASTROPHE_SWEEP_VERTICES       4096
#define CATASTROPHE_SWEEP_STRIP          8192
#define CATASTROPHE_BOLT_PICTURES        16384
#define CATASTROPHE_PARTICLES                                                  \
    ((PARTICLE *)(RamMapMetatileBuffer + CATASTROPHE_BOLT_PICTURES             \
                  + 4 * LIGHTNING_BOLT_PICTURE_BYTES))
#define CATASTROPHE_BURSTS            64
#define CATASTROPHE_DEBRIS            100
#define CATASTROPHE_BURST_LIFE        12
#define CATASTROPHE_DEBRIS_LIFE       16
// The bolts that strike as the smoke band sweeps in, one every eight ticks.
#define CATASTROPHE_SWEEP_BOLTS       6
// The debris each target throws when struck, and each bolt where it lands.
#define CATASTROPHE_TARGET_DEBRIS     16
#define CATASTROPHE_BOLT_DEBRIS       12
// The smoke band's rows of two corners, and its wave's phase a tick.
#define CATASTROPHE_SWEEP_ROWS        12
#define CATASTROPHE_SWEEP_WAVE        6096
// The sweep's scale, the smoke band's and the slash's, and the band's own
// further scale, turned upright.
#define CATASTROPHE_SWEEP_SCALE       (toFIXED(1) - 10000)
#define CATASTROPHE_BAND_SCALE        274144
// The claw slash over the band, about twice as wide and half as tall again.
#define CATASTROPHE_SLASH_SCALE_X     135536
#define CATASTROPHE_SLASH_SCALE_Y     105536
// Act three, CATASTROPHE_SWEEP_TICKS long. From CATASTROPHE_SWEEP_START_TICK
// the smoke band sweeps in from the right and the bolts strike; it is pushed
// back for six ticks from CATASTROPHE_SWEEP_PUSH_TICK and from
// CATASTROPHE_SWEEP_RUSH_TICK rushes left over the foes, who are struck at
// CATASTROPHE_SWEEP_STRIKE_TICK; from CATASTROPHE_SWEEP_WHITEN_TICK the screen
// brightens to white, and at CATASTROPHE_SWEEP_DAMAGE_TICK the damage shows,
// where A or B skips to.
#define CATASTROPHE_SWEEP_TICKS       104
#define CATASTROPHE_SWEEP_START_TICK  16
#define CATASTROPHE_SWEEP_PUSH_TICK   48
#define CATASTROPHE_SWEEP_RUSH_TICK   60
#define CATASTROPHE_SWEEP_STRIKE_TICK 66
#define CATASTROPHE_SWEEP_WHITEN_TICK 72
#define CATASTROPHE_SWEEP_DAMAGE_TICK 88
// Act three opens CATASTROPHE_PAN pixels right of the battle and pans back at
// CATASTROPHE_PAN_SPEED pixels a tick, slowing to a stop from tick 62.
#define CATASTROPHE_PAN               1088
#define CATASTROPHE_PAN_SPEED         16

// Catastrophe: over a red sky the chained demon with its golden shield spreads
// its wings and drives down a sword of light; the blade's orb falls on the land
// far below and bursts in a ring and a white flash; then violet lightning and
// smoke sweep in from the right over the foes. Holding A or B shortens each
// act.
//
// Structure:
//   Setup - load red sky haze, demon sprites, and sword/seal textures
//   Act 1 - demon breaks out of its chains and drives down its sword
//   Act 2 - aerial view as the orb drops and bursts into shockwave rings
//   Act 3 - battlefield pan as violet lightning and smoke sweep the foes
//
// Abilities: Catastrophe.
void btEffectRunCatastrophe(BATTLE_EFFECT_PARM *args)
{
    Uint8                   *canvas;
    BATTLE_EFFECT_STATE     *state;
    DRAW_RECTANGLE           blit[2];
    Sint32                   savedScroll;
    BATTLE_BACKGROUND_STATE *background;
    Uint8                   *sprites;
    BATTLE_STATE            *battle;
    FIXED                    cameraZ;
    Sint32                   swapped;
    Sint32                   drift;
    Sint32                   sway;
    Sint32                   flashTimer;
    Sint32                   flash;
    void                    *vertices;
    Sint32                   shade;
    RENDER_MODEL            *model;
    RENDER_MODEL            *aerialModel;
    RENDER_MODEL            *sweepModel;
    Sint32                   tick;
    Sint32                   i;
    Sint32                   j;
    PARTICLE                *particle;
    PARTICLE                *fragment;
    SPR                     *object;
    MODEL_TEXTURE            aerialTexture;
    Sint16                   list[UNIT_MAX];
    FIXED                    place[4];
    SCREEN_POINT             pos;
    SCALE                    spriteScale;
    MODEL_TEXTURE            texture;
    MODEL_TEXTURE            sweepTexture;
    PARTICLE                *bolt;
    PARTICLE                *spark;
    PARTICLE                *burst;
    Uint16                  *backdropColor;
    Uint8                   *resource;
    Uint8                   *cellBuffer = RamMapMetatileBuffer;
    // The strikes, the seal and its swirl stand at swordX less the sword's
    // drift, so they move with the blade.
    Sint32                   swordX     = toFIXED(8);
    // The bytes from one row of the smoke band's corners to the next.
    Sint32                   rowStep    = 8;

    canvas                              = RamHeapSlots->battleCanvas;
    state                               = RamHeapSlots->battleEffect;
    savedScroll                         = BgScrollWork[1].x;
    background                          = RamHeapSlots->battleBg;
    sprites                             = RamHeapSlots->battleSheet;
    battle                              = RamHeapSlots->battleState;
    slVRAMCacheFreeEntry(battle->arrowTiles);
    fdActorShadowFreeTilesStub();
    EFFECT_START_NARROW_CANVAS(BGCNT_WRAP);
    btEffectConfigureEffectDisplay();
    PLTT_BACKDROP       = 0;
    BG_PLTT_COLOR(0, 1) = 0;
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_ADDITIVE);
    blit[0]             = RamHeapSlots->ramCode;
    state->transferMode = CANVAS_COPY;
    slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);
    btEffectWipeCanvas(CANVAS_WIPE_DOWN, CANVAS_WIPE_FILL);
    list[0] = BATTLE_UNIT_LIST_END;
    btActorSpawnObjectsForListStub(list, 0);
    ProjectionWork.centerY = SUMMON_PROJECTION_CENTER_Y;
    slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
    btBackgroundLoadStub(
        BATTLE_BACKGROUND_FIXED, RESOURCE_RED_HAZE_BACKDROP, 0);
    btPaletteBrightenSavedBattleBg(
        -RGB_LEVEL_MAX, -RGB_LEVEL_MAX, -RGB_LEVEL_MAX);
    background->busy  = 1;
    BgScrollWork[1].x = 0;
    REG_BG2PA         = Q_8_8(0.5);
    REG_BLDALPHA      = EFFECT_BLEND_ADD;
    REG_BLDCNT        = BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
    // BG1 shows the red haze as one picture 128 wide and 240 tall, each row
    // twice across: its upper 15 rows are the battle background's left half
    // (from tile 512, at BG character block 2), its lower 15 the right half.
    {
        Uint16 *map = (Uint16 *)BG_SCREEN_BLOCK(BATTLE_BG1_SCREEN_BLOCK);
        Sint32  row;
        Sint32  column;

        for (row = 0; row != 30; row++)
        {
            if (row > 14)
            {
                for (column = 0; column != 32; column++)
                {
                    *map++ = row * 32 + (column & 15) + 48;
                }
            }
            else
            {
                for (column = 0; column != 32; column++)
                {
                    *map++ = row * 32 + (column & 15) + 512;
                }
            }
        }
    }
    {
        Uint8 *cells;

        LOAD_OBJ_PALETTE(resource,
                         RESOURCE_CHAINED_DEMON_TILES,
                         CATASTROPHE_DEMON_COLORS * 2,
                         slWordsCopy);
        resource += CATASTROPHE_DEMON_COLORS * 2;
        slDecompressTaggedLZ(resource, cellBuffer);
        cells = RamMapMetatileBuffer;
        for (i      = 0; i != CATASTROPHE_DEMON_TILED;
             cells += OBJ_32X32_8BPP_BYTES, i++)
        {
            object = btEffectSpriteCreateWithTiles(
                32, 32, OBJ_SIZE_32X32 | OBJ_256_COLORS, 0);
            object->image.priority = 2;
            state->sprites[i]      = object;
            slWordsCopy((void *)OBJ_TILES(object), cells, OBJ_32X32_8BPP_BYTES);
        }
        {
            Uint8 *cells =
                RamMapMetatileBuffer + CATASTROPHE_DEMON_LOWEST_PICTURES;

            for (i = 0; i != CATASTROPHE_DEMON_SWAPPED_COUNT; i++)
            {
                object = btEffectSpriteAcquire(
                    32, 32, OBJ_SIZE_32X32 | OBJ_256_COLORS, 0);
                state->sprites[CATASTROPHE_DEMON_SWAPPED + i] = object;
                slWordsCopy(object, state->sprites[i], offsetof(SPR, lastNo));
                slWordsCopy((void *)OBJ_TILES(
                                state->sprites[CATASTROPHE_DEMON_SWAPPED + i]),
                            cells + i * OBJ_32X32_8BPP_BYTES,
                            OBJ_32X32_8BPP_BYTES);
            }
        }
        slWordsCopy(cellBuffer + CATASTROPHE_DEMON_KEPT_PICTURES,
                    RamMapMetatileBuffer + CATASTROPHE_DEMON_LOWEST_PICTURES,
                    CATASTROPHE_DEMON_SWAPPED_COUNT * OBJ_32X32_8BPP_BYTES);
    }
    for (i = 0; i != CATASTROPHE_MIRRORED_DEMON_COUNT; i++)
    {
        object =
            btEffectSpriteAcquire(32, 32, OBJ_SIZE_32X32 | OBJ_256_COLORS, 0);
        state->sprites[CATASTROPHE_MIRRORED_DEMON + i] = object;
        slWordsCopy(object, state->sprites[i], offsetof(SPR, lastNo));
    }
    {
        Uint8 *cells;

        resource = slResourceGetTableEntry(RESOURCE_GOLDEN_SCALES_TILES);
        slWordsCopy((void *)&OBJ_PLTT_COLOR(CATASTROPHE_SHIELD_PALETTE, 0),
                    resource,
                    PALETTE_BANK_BYTES);
        resource += PALETTE_BANK_BYTES;
        slDecompressTaggedLZ(resource, state->sheet);
        cells = state->sheet;
        for (i      = 0; i != CATASTROPHE_SHIELD_COUNT;
             cells += OBJ_32X32_4BPP_BYTES, i++)
        {
            object = btEffectSpriteCreateWithTiles(
                32,
                32,
                OBJ_SIZE_32X32,
                OBJ_PALETTE(CATASTROPHE_SHIELD_PALETTE));
            object->image.priority                 = 1;
            state->sprites[CATASTROPHE_SHIELD + i] = object;
            slWordsCopy((void *)OBJ_TILES(object), cells, OBJ_32X32_4BPP_BYTES);
        }
    }
    {
        Uint8 *cells;

        resource = slResourceGetTableEntry(RESOURCE_PURPLE_ARMOUR_TILES);
        slWordsCopy((void *)&OBJ_PLTT_COLOR(CATASTROPHE_HILT_PALETTE, 0),
                    resource,
                    PALETTE_BANK_BYTES);
        resource += PALETTE_BANK_BYTES;
        slDecompressTaggedLZ(resource, state->sheet);
        cells = state->sheet;
        for (i      = 0; i != CATASTROPHE_HILT_COUNT;
             cells += OBJ_32X32_4BPP_BYTES, i++)
        {
            object = btEffectSpriteCreateWithTiles(
                32, 32, OBJ_SIZE_32X32, OBJ_PALETTE(CATASTROPHE_HILT_PALETTE));
            object->image.priority                = 1;
            state->sprites[CATASTROPHE_SWORD + i] = object;
            slWordsCopy((void *)OBJ_TILES(object), cells, OBJ_32X32_4BPP_BYTES);
        }
    }
    {
        Uint8 *cells;

        resource = slResourceGetTableEntry(RESOURCE_WHITE_SPIKES_TILES);
        slWordsCopy((void *)&OBJ_PLTT_COLOR(CATASTROPHE_BLADE_PALETTE, 0),
                    resource,
                    PALETTE_BANK_BYTES);
        resource += PALETTE_BANK_BYTES;
        slDecompressTaggedLZ(resource, state->sheet);
        cells = state->sheet;
        for (i      = 0; i != CATASTROPHE_BLADE_COUNT;
             cells += OBJ_32X32_4BPP_BYTES, i++)
        {
            object = btEffectSpriteCreateWithTiles(
                32, 32, OBJ_SIZE_32X32, OBJ_PALETTE(CATASTROPHE_BLADE_PALETTE));
            object->image.priority                = 1;
            state->sprites[CATASTROPHE_BLADE + i] = object;
            slWordsCopy((void *)OBJ_TILES(object), cells, OBJ_32X32_4BPP_BYTES);
        }
    }
    slWordsCopy(state->sheet + CATASTROPHE_SAVED_OBJ_PALETTE,
                (void *)OBJ_PLTT,
                CATASTROPHE_SAVED_OBJ_COLORS * 2);
    btResourceLoadAndDecompress(RESOURCE_LIGHTNING_TEXTURE, state->sheet, 0, 0);
    btResourceLoadAndDecompress(RESOURCE_JAGGED_STREAK_SHEET,
                                state->sheet + CATASTROPHE_JAGGED_STREAKS,
                                0,
                                0);
    slWordsCopy((void *)BG_PLTT,
                slResourceGetTableEntry(RESOURCE_LIGHTNING_BOLT_SHEET),
                SHEET_PALETTE_BYTES);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sprites, 0, 0);
    btResourceLoadAndDecompress(
        RESOURCE_SWIRL_TEXTURE, RamMapMetatileBuffer + CATASTROPHE_RING, 0, 0);
    cameraZ    = 0;
    swapped    = 0;
    drift      = 0;
    sway       = 0;
    flashTimer = 0;
    flash      = 0;
    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
    blit[0] = RamHeapSlots->ramCode;
    // --- Act 1: demon breaks out of its chains and drives down its sword ---
    // Act one: the demon breaks out of its chains and drives down its sword.
    tick    = 0;
    while (tick != CATASTROPHE_ACT_ONE_TICKS)
    {
        Sint32 level;
        Sint32 bobTick;

        // The backdrop fades in over the first 16 ticks; A or B skips the act.
        if (tick <= 15)
        {
            Sint32 fade = tick * 2 - 30;

            btPaletteBrightenSavedBattleBg(fade, fade, fade);
        }
        if (PerWork.repeat & (KEY_A | KEY_B))
        {
            break;
        }
        if (tick == 0)
        {
            REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHAR_BASE(1)
                       | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
            for (i = CATASTROPHE_STRIKES; i != ARRAY_COUNT(state->particles);
                 i++)
            {
                state->particles[i].variant = -1;
            }
        }
        if (tick == CATASTROPHE_CANVAS_FRONT_TICK)
        {
            REG_BG2CNT =
                BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
        }
        if (tick <= 369)
        {
            cameraZ = toFIXED(tick * 334 / 379) + -toFIXED(282);
        }
        else if ((Uint32)(bobTick = tick - CATASTROPHE_BOB_TICK) <= 19)
        {
            cameraZ = slSin(bobTick * (TRIG_TURN / 40)) * 9 + toFIXED(43);
        }
        else if ((Uint32)(tick - CATASTROPHE_SINK_TICK) <= 95)
        {
            cameraZ += -toFIXED(1) / 2;
        }
        else if ((Uint32)(tick - CATASTROPHE_SWING_END_TICK) <= 19)
        {
            cameraZ += -toFIXED(1);
        }
        else if ((Uint32)(tick - CATASTROPHE_DIVE_TICK) <= 47)
        {
            Sint32 speed =
                (tick - CATASTROPHE_DIVE_TICK) * CATASTROPHE_DIVE_ACCELERATION
                + CATASTROPHE_DIVE_SPEED_START;

            if (speed > CATASTROPHE_DIVE_SPEED_MAX)
            {
                speed = CATASTROPHE_DIVE_SPEED_MAX;
            }
            cameraZ -= speed << 1;
        }
        if (tick <= 379)
        {
            BgScrollWork[1].y = 104 - tick * 104 / 379;
        }
        else
        {
            Sint32 scroll;

            BgScrollWork[1].y = scroll = (tick - 380) / 4;
            if ((Uint32)toFIXED(scroll) > toFIXED(104))
            {
                BgScrollWork[1].y = 104;
            }
        }
        {
            Sint32 swayTick = tick - CATASTROPHE_BOB_TICK;
            if ((Uint32)swayTick <= 59)
            {
                sway = slSin(swayTick * (TRIG_TURN / 240) / 2) << 4;
            }
        }
        if ((Uint32)(tick - CATASTROPHE_DRAW_BACK_TICK) <= 51)
        {
            drift  = (CATASTROPHE_DRAW_BACK_TICK - tick) * (toFIXED(1) / 16);
            sway  += -toFIXED(1) / 4;
        }
        else if ((Uint32)(tick - CATASTROPHE_SWING_TICK) <= 13)
        {
            Sint32 swingTick = tick - CATASTROPHE_SWING_TICK;

            drift =
                drift - swingTick * (toFIXED(1) / 16) + CATASTROPHE_SWING_DRIFT;
            sway += CATASTROPHE_SWING_SINK;
        }
        else if ((Uint32)(tick - CATASTROPHE_SWING_END_TICK) <= 8)
        {
            drift += toFIXED(0.125);
            sway -=
                slSin((tick - CATASTROPHE_SWING_END_TICK) * (TRIG_TURN / 512));
        }
        else if ((Uint32)(tick - CATASTROPHE_ORB_TICK) <= 29)
        {
            sway += -toFIXED(1);
        }
        else if ((Uint32)(tick - CATASTROPHE_WITHDRAW_TICK)
                 <= CATASTROPHE_WITHDRAW_TICKS - 1)
        {
            sway += -toFIXED(8);
        }
        if (tick == 0)
        {
            flashTimer = -1;
            flash      = 0;
        }
        // Each clap of thunder flashes the backdrop blue, fading over its
        // length.
        if (flash < CATASTROPHE_FLASHES)
        {
            level = -1;
            if (tick == CatastropheFlashTicks[flash])
            {
                flashTimer = CatastropheFlashLengths[flash];
                switch (flash & 3)
                {
                    case 0: slSoundPlayStub(SE_TOPPLE); break;
                    case 1: slSoundPlayStub(SE_THUNDER); break;
                    case 2: slSoundPlayStub(SE_BANE_ESCAPE); break;
                    case 3: slSoundPlayStub(SE_THUNDER_LOUD); break;
                }
            }
            if (flashTimer >= 0)
            {
                level =
                    flashTimer * RGB_LEVEL_MAX / CatastropheFlashLengths[flash];
                if (--flashTimer == -1)
                {
                    flash++;
                }
            }
            if (level >= 0)
            {
                Uint16 *dest  = (Uint16 *)&BG_PLTT_COLOR(6, 0);
                backdropColor = battle->palette;

                for (i = 0; i != BATTLE_BACKGROUND_COLORS; i++)
                {
                    Sint32 red   = RGB_RED(*backdropColor);
                    Sint32 green = RGB_GREEN(*backdropColor);
                    Sint32 blue  = RGB_BLUE(*backdropColor) + level;

                    COLOR_LEVELS_CAP(red, green, blue);
                    backdropColor++;
                    *dest++ = RGB(red, green, blue);
                }
            }
        }
        // The sprites' colours step through these levels from their saved ones,
        // and the backdrop's too from CATASTROPHE_REVEAL_TICK, when both flash
        // white.
        {
            Sint32 fadeRed;
            Sint32 fadeGreen;
            Sint32 fadeBlue;
            Sint32 apply[2] = {0, 0};

            fadeRed         = 0;
            fadeGreen       = 0;
            fadeBlue        = 0;
            if (tick == 0)
            {
                fadeGreen = -RGB_LEVEL_MAX;
                fadeRed   = fadeGreen;
                fadeBlue  = fadeGreen;
                apply[0]  = 1;
            }
            else if (tick == CATASTROPHE_BLADE_TICK)
            {
                fadeGreen = -RGB_LEVEL_MAX;
                fadeRed   = fadeGreen;
                fadeBlue  = -15;
                apply[0]  = 1;
            }
            else if ((Uint32)(tick - CATASTROPHE_GLEAM_TICK) <= 59)
            {
                Sint32 step = (tick - CATASTROPHE_GLEAM_TICK) / 2;

                fadeGreen   = 5 - step * 2;
                fadeRed     = fadeGreen;
                fadeBlue    = 5 - step;
                apply[0]    = 1;
            }
            else if ((Uint32)(tick - CATASTROPHE_EMERGE_TICK) <= 15)
            {
                fadeGreen =
                    (tick - CATASTROPHE_EMERGE_TICK) / 2 - RGB_LEVEL_MAX;
                fadeRed  = fadeGreen;
                fadeBlue = tick - 257;
                apply[0] = 1;
            }
            else if (tick == CATASTROPHE_BLUE_TICK)
            {
                fadeRed   = -24;
                fadeGreen = -RGB_LEVEL_MAX;
                apply[0]  = 1;
            }
            else if ((Uint32)(tick - CATASTROPHE_DARKEN_TICK) <= 21)
            {
                Sint32 darkenTick = tick - CATASTROPHE_DARKEN_TICK;

                fadeRed           = -24 - darkenTick * 2;
                fadeGreen         = -RGB_LEVEL_MAX - darkenTick * 2;
                fadeBlue          = -darkenTick;
                apply[0]          = 1;
            }
            else if ((Uint32)(tick - CATASTROPHE_GLIMPSE_TICK) <= 40)
            {
                Sint32 glimpseTick = tick - CATASTROPHE_GLIMPSE_TICK;

                fadeGreen          = -glimpseTick;
                fadeRed            = fadeGreen;
                fadeBlue           = 16 - glimpseTick;
                apply[0]           = 1;
            }
            else if (tick == CATASTROPHE_REVEAL_TICK)
            {
                fadeRed   = RGB_LEVEL_MAX;
                fadeGreen = RGB_LEVEL_MAX;
                fadeBlue  = RGB_LEVEL_MAX;
                apply[0]  = 1;
                apply[1]  = 1;
            }
            else if ((Uint32)(tick - CATASTROPHE_REVEAL_FADE_TICK) <= 59)
            {
                fadeGreen = 30 - (tick - CATASTROPHE_REVEAL_FADE_TICK) / 2;
                apply[0]  = 1;
                fadeRed   = fadeGreen;
                fadeBlue  = fadeGreen;
                apply[1]  = 1;
            }
            else if ((Uint32)(tick - CATASTROPHE_STRIKE_TICK) <= 42)
            {
                Sint32 strikeTick = tick - CATASTROPHE_STRIKE_TICK;

                fadeRed           = strikeTick / 4;
                fadeGreen         = strikeTick / 6;
                fadeBlue          = strikeTick / 16;
                apply[0]          = 1;
            }
            for (j = 0; j != 2; j++)
            {
                if (apply[j] != 0)
                {
                    Uint16 *src;
                    Uint16 *dest;
                    Sint32  count;

                    if (j == 0)
                    {
                        src   = (Uint16 *)(state->sheet
                                         + CATASTROPHE_SAVED_OBJ_PALETTE + 2);
                        count = CATASTROPHE_SAVED_OBJ_COLORS;
                        dest  = (Uint16 *)&OBJ_PLTT_COLOR(0, 1);
                    }
                    else
                    {
                        dest  = (Uint16 *)&BG_PLTT_COLOR(6, 0);
                        src   = battle->palette;
                        count = BATTLE_BACKGROUND_COLORS;
                    }
                    for (i = 1; i != count; i++)
                    {
                        Sint32 red   = RGB_RED(*src) + fadeRed;
                        Sint32 green = RGB_GREEN(*src) + fadeGreen;
                        Sint32 blue  = RGB_BLUE(*src) + fadeBlue;

                        COLOR_LEVELS_CLAMP(red, green, blue);
                        *dest++ = RGB(red, green, blue);
                        src++;
                    }
                }
            }
        }
        // The red haze dims by a 64th every other tick, to about half.
        if ((Uint32)(tick - CATASTROPHE_ORB_TICK) <= 31
            && !((tick - CATASTROPHE_ORB_TICK) & 1))
        {
            Sint32 dimTick = tick - CATASTROPHE_ORB_TICK;

            btColorBufferScaleStub(battle->palette,
                                   (void *)&BG_PLTT_COLOR(6, 0),
                                   toFIXED(1) - dimTick * (toFIXED(1) / 64),
                                   BATTLE_BACKGROUND_COLORS);
        }
        // The top row's pictures stand in for the lowest four's.
        if (swapped == 0)
        {
            if (tick == CATASTROPHE_ROW_SWAP_TICK)
            {
                swapped = 1;
                for (i = 0; i != CATASTROPHE_DEMON_SWAPPED_COUNT; i++)
                {
                    void *tiles = (void *)OBJ_TILES(
                        state->sprites[CATASTROPHE_DEMON_SWAPPED + i]);

                    slWordsCopy(tiles,
                                cellBuffer + i * OBJ_32X32_8BPP_BYTES,
                                OBJ_32X32_8BPP_BYTES);
                }
            }
        }
        else if (tick == CATASTROPHE_ROW_RESTORE_TICK)
        {
            Uint8 *cells;

            swapped = 0;
            cells   = RamMapMetatileBuffer + CATASTROPHE_DEMON_KEPT_PICTURES;
            for (i = 0; i != CATASTROPHE_DEMON_SWAPPED_COUNT; i++)
            {
                slWordsCopy((void *)OBJ_TILES(
                                state->sprites[CATASTROPHE_DEMON_SWAPPED + i]),
                            cells + i * OBJ_32X32_8BPP_BYTES,
                            OBJ_32X32_8BPP_BYTES);
            }
        }
        if (tick < CATASTROPHE_WITHDRAW_TICK + CATASTROPHE_WITHDRAW_TICKS)
        {
            spriteScale = CatastropheUnitScale;
            place[3]    = 0;
            place[1]    = toFIXED(255);

            for (i = 0; i != CATASTROPHE_DEMON_COUNT; i++)
            {
                place[0] = toFIXED(CatastropheDemonX[i]) + toFIXED(8);
                place[2] = toFIXED(CatastropheDemonZ[i]) + cameraZ;
                if (place[2] > toFIXED(16) - 1)
                {
                    if (place[2] <= toFIXED(168))
                    {
                        fdRenderApplyProjectedPlacementStub(
                            state->sprites[i],
                            place,
                            (Sint32 *)&spriteScale,
                            0);
                    }
                }
            }
            for (i = 0; i != CATASTROPHE_SHIELD_COUNT; i++)
            {
                Sint32 row = i / 2;

                place[0]   = toFIXED((i - row * 2) * 32) + drift + toFIXED(72);
                place[2]   = toFIXED(row * 32) + cameraZ + sway + toFIXED(60);
                if (place[2] > toFIXED(16) - 1)
                {
                    if (place[2] <= toFIXED(168))
                    {
                        fdRenderApplyProjectedPlacementStub(
                            state->sprites[CATASTROPHE_SHIELD + i],
                            place,
                            (Sint32 *)&spriteScale,
                            0);
                    }
                }
            }
            for (i = 0; i != CATASTROPHE_SWORD_COUNT; i++)
            {
                place[0] =
                    toFIXED(CatastropheArmourX[i]) - drift + toFIXED(132);
                place[2] = toFIXED(CatastropheArmourZ[i]) + cameraZ + sway
                         + toFIXED(29);
                if (place[2] > toFIXED(16) - 1)
                {
                    if (place[2] <= toFIXED(168))
                    {
                        fdRenderApplyProjectedPlacementStub(
                            state->sprites[CATASTROPHE_SWORD + i],
                            place,
                            (Sint32 *)&spriteScale,
                            0);
                    }
                }
            }
            spriteScale.x = -(toFIXED(1) + 1);
            for (i = 0; i != CATASTROPHE_MIRRORED_DEMON_COUNT; i++)
            {
                place[0] = toFIXED(CatastropheMirroredDemonX[i]) + toFIXED(8);
                place[2] = toFIXED(CatastropheMirroredDemonZ[i]) + cameraZ;
                if (place[2] > toFIXED(16) - 1)
                {
                    if (place[2] <= toFIXED(168))
                    {
                        fdRenderApplyProjectedPlacementStub(
                            state->sprites[CATASTROPHE_MIRRORED_DEMON + i],
                            place,
                            (Sint32 *)&spriteScale,
                            0);
                    }
                }
            }
        }
        vertices          = slHeapAllocateEWRAM(512);
        model             = btRenderAllocateModelList(1);
        texture.logWidth  = 5;
        shade             = 0;
        texture.logHeight = 6;
        model->mesh       = CatastropheForkMesh;
        model->texture    = &texture;
        model->kind       = MODEL_SHADED_MAX;
        model->vertices   = vertices;
        // Forks of lightning flash in the sky, each fading over eight ticks.
        for (i = 0; i != CATASTROPHE_FORKS; i++)
        {
            Sint32 start = CatastropheForkStarts[i];

            if (tick >= start && tick < start + 8)
            {
                Sint32 picture = CatastropheForkPictures[i];

                shade          = (start - tick) << 3;
                model->shade   = shade;
                texture.pixels =
                    state->sheet + picture * PICTURE_BYTES(LIGHTNING_FORK);
                slInitMatrix();
                slTranslate(INTtoFIXED(CatastropheForkX[i] - 48),
                            INTtoFIXED(CatastropheForkY[i] - 44),
                            0);
                slRotZ(0);
                slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                btRenderTransformVertices(
                    BattleEffectSquareCorners, vertices, 4);
                btRenderDrawModelList(model);
            }
        }
        if (tick == CATASTROPHE_STRIKE_TICK)
        {
            for (i = 0; i != CATASTROPHE_STRIKES; i++)
            {
                state->particles[i].variant = 0;
            }
        }
        for (j = CATASTROPHE_STRIKES; j != ARRAY_COUNT(state->particles); j++)
        {
            particle = &state->particles[j];
            if (particle->variant >= 0)
            {
                Sint32 size = (particle->variant >> 3) + 1;

                blit[0](canvas,
                        sprites + BattleEffectMotePictures[size - 1],
                        FIXED_INTEGER_PART(particle->x) - size / 2,
                        FIXED_INTEGER_PART(particle->y) - size,
                        size,
                        size * 2);
                btParticleAdvanceWithGravity2D(particle, 63, 0);
                particle->variant--;
            }
        }
        for (i = 0; i != CATASTROPHE_CANVAS_FLASHES; i++)
        {
            Uint16 flashTick = CatastropheCanvasFlashTicks[i];

            if (tick == flashTick + CATASTROPHE_CANVAS_FLASH_START)
            {
                EFFECT_SET_TRANSFER(state,
                                    CANVAS_COPY_AND_CLEAR,
                                    CANVAS_FILL_WORD(CATASTROPHE_FLASH_LEVEL));
            }
            if (tick == flashTick + CATASTROPHE_CANVAS_FLASH_START + 1)
            {
                EFFECT_SET_TRANSFER(
                    state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
            }
        }
        if ((Uint32)(tick - CATASTROPHE_FLICKER_TICK) <= 55)
        {
            if (tick & 1)
            {
                EFFECT_SET_TRANSFER(state,
                                    CANVAS_COPY_AND_CLEAR,
                                    CANVAS_FILL_WORD(CATASTROPHE_FLASH_LEVEL));
            }
            else
            {
                EFFECT_SET_TRANSFER(
                    state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
            }
        }
        if (tick == CATASTROPHE_REVEAL_TICK)
        {
            slSoundPlayStub(SE_CURSE_FALL);
        }
        if (tick == CATASTROPHE_SEAL_TICK + 8)
        {
            slSoundPlayStub(SE_SHIMMER);
        }
        if (tick == CATASTROPHE_LANDING_TICK)
        {
            slSoundPlayStub(SE_CRASH);
        }
        texture.logWidth  = 5;
        texture.logHeight = 7;
        model->shade      = shade;
        model->kind       = MODEL_SHADED_MAX;
        model->mesh       = BattleEffectColumnMesh;
        model->texture    = &texture;
        model->vertices   = vertices;
        // From CATASTROPHE_STRIKE_TICK three strikes step through their tables
        // at half speed: each step turns its jagged streak, plays its sound and
        // throws sparks.
        if ((Uint32)(tick - CATASTROPHE_STRIKE_TICK) <= 130)
        {
            const CATASTROPHE_STRIKE_TABLE *const startRolls =
                &CatastropheStrikeRolls;
            const CATASTROPHE_STRIKE_TABLE *const turnRates =
                &CatastropheStrikeTurns;
            const CATASTROPHE_STRIKE_TABLE *const pictures =
                &CatastropheStrikePictures;

            shade = 0;
            for (i = 0; i != CATASTROPHE_STRIKES; i++)
            {
                Sint32 index;

                particle = &state->particles[i];
                index    = particle->variant;

                if (tick
                    == (CatastropheStrikeTicks[i][index]
                        - CATASTROPHE_STRIKE_TABLE_START)
                               / 2
                           + CATASTROPHE_STRIKE_TICK)
                {
                    Sint32 count = 0;
                    Sint32 roll  = startRolls->step[i][index];
                    Uint8 *src;
                    Sint32 shift;
                    Sint32 height;
                    Sint32 width;
                    Sint32 x;
                    Sint32 moteLeft;
                    Sint32 moteTop;
                    Sint32 y;

                    if (roll != 0)
                    {
                        SET_POSITION(particle,
                                     CatastropheStrikeX[i][index] << 3,
                                     CatastropheStrikeY[i][index] << 3,
                                     roll << 8);
                    }
                    particle->velocityY =
                        CatastropheStrikeSpeedsY[i][particle->variant];
                    particle->velocityZ = turnRates->step[i][particle->variant];
                    particle->velocityX = pictures->step[i][particle->variant];
                    particle->variant++;
                    if (particle->velocityX == -1)
                    {
                        continue;
                    }
                    width  = 10;
                    height = 20;
                    src = sprites + BattleEffectMotePictures[MOTE_PICTURES - 1];
                    moteLeft = particle->x / 8 - 5;
                    shift    = swordX - drift;
                    x        = moteLeft + (FIXEDtoINT(shift / 2));
                    moteTop  = particle->y / 8 - 10;
                    y        = moteTop + (FIXEDtoINT(cameraZ + sway));
                    blit[0](canvas, src, x, y, width, height);
                    switch (i)
                    {
                        case 0: slSoundPlayStub(SE_SOL_SANCTUM_LIGHT_UP); break;
                        case 1: slSoundPlayStub(SE_FALLING_LIGHT); break;
                        case 2: slSoundPlayStub(SE_WHIRLWIND); break;
                    }
                    {
                        Sint32 half;
                        Sint32 slot;

                        slot     = CATASTROPHE_STRIKES;
                        fragment = &state->particles[CATASTROPHE_STRIKES];
                        half     = (swordX - drift) / 2;
                        for (; slot != ARRAY_COUNT(state->particles);
                             slot++, fragment++)
                        {
                            if (fragment->variant < 0)
                            {
                                Sint32 angle;
                                Sint32 speed;

                                fragment->x =
                                    particle->x * (toFIXED(1) / 8) + half;
                                fragment->y = particle->y * (toFIXED(1) / 8)
                                            + cameraZ + sway;
                                angle               = slRandom();
                                speed               = (slRandom() & 255) + 127;
                                fragment->velocityX = slSin(angle) * speed >> 6;
                                fragment->velocityY = slCos(angle) * speed >> 6;
                                fragment->variant   = (slRandom() & 7) + 16;
                                if (++count == CATASTROPHE_STRIKE_SPARKS)
                                {
                                    break;
                                }
                            }
                        }
                    }
                }
                if (particle->velocityX != -1)
                {
                    Sint32 picture = particle->velocityX;

                    model->shade   = shade;
                    texture.pixels = state->sheet + CATASTROPHE_JAGGED_STREAKS
                                   + picture * PICTURE_BYTES(JAGGED_STREAK);
                    slInitMatrix();
                    {
                        Sint32 left  = particle->x / 8;
                        Sint32 shift = swordX - drift;

                        slTranslate(
                            INTtoFIXED(left - CANVAS_SIZE / 2) + shift / 2,
                            INTtoFIXED(particle->y / 8 - CANVAS_SIZE / 2)
                                + cameraZ + sway,
                            0);
                    }
                    slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1));
                    slRotZ(particle->z);
                    slScale(toFIXED(4), toFIXED(1) + 20000, toFIXED(1) / 2);
                    btRenderTransformVertices(
                        BattleEffectLongBeamCorners, vertices, 4);
                    btRenderDrawModelList(model);
                    particle->y += particle->velocityY * 2;
                    particle->z += particle->velocityZ * 2;
                }
            }
        }
        if (tick == CATASTROPHE_LANDING_TICK)
        {
            slWordsFillEntry(
                canvas, CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
        }
        if (tick == CATASTROPHE_AFTERFLASH_TICK)
        {
            slWordsFillEntry(canvas,
                             CANVAS_BYTES,
                             CANVAS_FILL_WORD(CATASTROPHE_FLASH_LEVEL));
        }
        if (tick == CATASTROPHE_AFTERFLASH_TICK + 4)
        {
            slWordsFillEntry(canvas,
                             CANVAS_BYTES,
                             CANVAS_FILL_WORD(CATASTROPHE_FLASH_LEVEL));
        }
        if ((Uint32)(tick - CATASTROPHE_SEAL_TICK) <= 43)
        {
            particle = state->particles;
            if (!(tick & 1))
            {
                particle->y = (slRandom() & 0x3fff) + toFIXED(0.375);
                particle->z = slRandom() % 3 * PICTURE_BYTES(JAGGED_STREAK)
                            + CATASTROPHE_JAGGED_STREAKS;
            }
            texture.pixels = state->sheet + particle->z;
            slInitMatrix();
            slTranslate((swordX - drift) / 2 + toFIXED(4),
                        cameraZ + toFIXED(CATASTROPHE_SEAL_Y - 26),
                        0);
            slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1));
            slRotZ(particle->y);
            slScale(toFIXED(4), toFIXED(1) + 20000, toFIXED(1) / 2);
            btRenderTransformVertices(BattleEffectLongBeamCorners, vertices, 4);
            btRenderDrawModelList(model);
        }
        // Jagged streaks burst where the orb lands, and at the afterflashes.
        if ((Uint32)(tick - CATASTROPHE_LANDING_TICK) <= 15
            || (Uint32)(tick - CATASTROPHE_AFTERFLASH_TICK) <= 3)
        {
            Sint32 streaks = 1;
            Sint32 stretch = toFIXED(5);
            Sint32 base    = slRandom() % 3;
            Sint32 spread  = 8;

            if (tick > CATASTROPHE_LANDING_TICK + 9)
            {
                stretch -= (tick - (CATASTROPHE_LANDING_TICK + 10))
                         * CATASTROPHE_LANDING_BURST_SHRINK;
            }
            if (stretch < toFIXED(1))
            {
                stretch = toFIXED(1);
            }
            // One streak, two from two ticks after the landing and three from
            // four, back to one from twelve.
            if (tick <= CATASTROPHE_LANDING_TICK + 11)
            {
                if (tick > CATASTROPHE_LANDING_TICK + 3)
                {
                    streaks = 3;
                }
                else if (tick > CATASTROPHE_LANDING_TICK + 1)
                {
                    streaks = 2;
                }
            }
            model->kind  = MODEL_SHADED_MAX;
            model->shade = shade;
            for (i = 0; i != streaks; i++)
            {
                PARTICLE *streak = &state->particles[i];

                SET_POSITION(streak,
                             toFIXED(slRandom() % spread - spread / 2),
                             cameraZ + toFIXED(CATASTROPHE_SEAL_Y - 30),
                             (base + i) % 3 * PICTURE_BYTES(JAGGED_STREAK)
                                 + CATASTROPHE_JAGGED_STREAKS);
                texture.pixels = state->sheet + streak->z;
                slInitMatrix();
                slTranslate(toFIXED(1), streak->y, 0);
                slScale(stretch, toFIXED(1), toFIXED(1) / 2);
                slTranslate(streak->x, 0, 0);
                slScale(toFIXED(1) / 2, toFIXED(2), toFIXED(1));
                slRotZ(DEGtoANG(180));
                btRenderTransformVertices(
                    BattleEffectLongBeamCorners, vertices, 4);
                btRenderDrawModelList(model);
            }
        }
        if (tick == CATASTROPHE_SEAL_TICK)
        {
            btResourceLoadAndDecompress(RESOURCE_SWIRL_TEXTURE,
                                        RamMapMetatileBuffer + CATASTROPHE_RING,
                                        0,
                                        0);
        }
        if (tick == CATASTROPHE_SEAL_TICK - 1)
        {
            btResourceLoadAndDecompress(
                RESOURCE_TRIANGLE_SEAL_TEXTURE, state->sheet, 0, 0);
            btResourceLoadAndDecompress(RESOURCE_PENTAGON_SEAL_TEXTURE,
                                        state->sheet
                                            + CATASTROPHE_PENTAGON_SEAL,
                                        0,
                                        0);
        }
        if (tick == CATASTROPHE_LANDING_TICK)
        {
            btResourceLoadAndDecompress(RESOURCE_FIRE_RING_TEXTURE,
                                        RamMapMetatileBuffer + CATASTROPHE_RING,
                                        0,
                                        0);
        }
        if ((Uint32)(tick - CATASTROPHE_LANDING_TICK) <= 6)
        {
            cameraZ += toFIXED(16);
        }
        // From CATASTROPHE_SEAL_TICK the seal: the pentagon spins as it swells,
        // its triangles fold up from its edges, and the swirl spins over it.
        {
            Sint32 sealTick = tick - CATASTROPHE_SEAL_TICK;

            if ((Uint32)sealTick <= 58)
            {
                Sint32 scale = sealTick * CATASTROPHE_SEAL_GROWTH;
                Sint32 spin;
                Sint32 shift;

                shade = -16;
                if (scale > CATASTROPHE_SEAL_SCALE_MAX)
                {
                    scale = CATASTROPHE_SEAL_SCALE_MAX;
                }
                texture.logWidth  = 6;
                texture.logHeight = 6;
                model->shade      = shade;
                model->kind       = MODEL_SHADED_ADDITIVE;
                model->texture    = &texture;
                model->mesh       = BattleEffectSquareMesh;
                model->vertices   = vertices;
                texture.pixels    = state->sheet + CATASTROPHE_PENTAGON_SEAL;
                slInitMatrix();
                shift = swordX - drift;
                slTranslate(shift / 2 + toFIXED(5),
                            cameraZ + toFIXED(CATASTROPHE_SEAL_Y),
                            0);
                slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                slRotX(CATASTROPHE_SEAL_TILT);
                spin = -tick * (TRIG_TURN / 64);
                slRotZ(spin);
                slMatrixScaleUniform(scale);
                slTranslate(0, -toFIXED(15), 0);
                btRenderTransformVertices(
                    BattleEffectSquareCorners, vertices, 4);
                slTranslate(0, toFIXED(15), 0);
                btRenderDrawModelList(model);
                texture.pixels = state->sheet;
                for (i = 0; i != CATASTROPHE_SEAL_TRIANGLES; i++)
                {
                    slPushMatrix();
                    slRotZ(i * (DEGtoANG(120)) + DEGtoANG(60));
                    {
                        Sint32 phase = i * (DEGtoANG(120)) + DEGtoANG(60);
                        model->shade =
                            -24 - (FIXEDtoINT(slCos(phase + spin) << 3));
                    }
                    slTranslate(0, -toFIXED(16), 0);
                    if (tick >= CATASTROPHE_SEAL_FOLD_TICK)
                    {
                        Sint32 fold = (tick - CATASTROPHE_SEAL_FOLD_TICK)
                                    * CATASTROPHE_SEAL_FOLD;

                        if (fold > CATASTROPHE_SEAL_SIDE_TILT)
                        {
                            fold = CATASTROPHE_SEAL_SIDE_TILT;
                        }
                        slRotX(-fold);
                    }
                    btRenderTransformVertices(
                        BattleEffectStandingSquareCorners, vertices, 4);
                    btRenderDrawModelList(model);
                    slPopMatrix();
                }
                if (tick >= CATASTROPHE_SWIRL_SWELL_TICK)
                {
                    scale += (tick - CATASTROPHE_SWIRL_SWELL_TICK)
                           * CATASTROPHE_SWIRL_GROWTH;
                }
                if (scale > 0 && tick < CATASTROPHE_LANDING_TICK)
                {
                    shade = -16;
                    if (tick >= CATASTROPHE_SWIRL_SWELL_TICK)
                    {
                        shade -= (tick - CATASTROPHE_SWIRL_SWELL_TICK) * 2;
                    }
                    if (shade > MODEL_SHADE_INVISIBLE)
                    {
                        model->shade = shade;
                        texture.pixels =
                            RamMapMetatileBuffer + CATASTROPHE_RING;
                        slInitMatrix();
                        if (tick > CATASTROPHE_ORB_TICK - 1)
                        {
                            Sint32 rise = (CATASTROPHE_ORB_TICK - tick)
                                        * CATASTROPHE_SWIRL_RISE;

                            if (rise < -CATASTROPHE_SWIRL_RISE_TICKS
                                           * CATASTROPHE_SWIRL_RISE)
                            {
                                rise = -CATASTROPHE_SWIRL_RISE_TICKS
                                     * CATASTROPHE_SWIRL_RISE;
                            }
                            slTranslate(0, rise, 0);
                        }
                        slTranslate((swordX - drift) / 2 + toFIXED(5),
                                    cameraZ + toFIXED(CATASTROPHE_SEAL_Y - 10),
                                    0);
                        slScale(
                            toFIXED(1), CATASTROPHE_GROUND_FLATTEN, toFIXED(1));
                        slRotZ(tick * (TRIG_TURN / 32));
                        slMatrixScaleUniform(scale);
                        btRenderTransformVertices(
                            BattleEffectSquareCorners, vertices, 4);
                        btRenderDrawModelList(model);
                    }
                }
            }
        }
        // From the landing a ring of fire spreads, fading ten ticks on.
        if (tick >= CATASTROPHE_LANDING_TICK)
        {
            Sint32 scale =
                (tick - CATASTROPHE_LANDING_TICK) * CATASTROPHE_RING_GROWTH
                + toFIXED(0.125);

            shade = 0;
            if (tick >= CATASTROPHE_LANDING_TICK + 10)
            {
                shade -= (tick - (CATASTROPHE_LANDING_TICK + 10)) * 8;
            }
            if (shade > MODEL_SHADE_INVISIBLE)
            {
                model->shade      = shade;
                model->mesh       = BattleEffectLargeSquareMesh;
                model->kind       = MODEL_SHADED_ADDITIVE;
                texture.pixels    = RamMapMetatileBuffer + CATASTROPHE_RING;
                texture.logWidth  = 7;
                texture.logHeight = 7;
                slInitMatrix();
                slTranslate(toFIXED(1), -toFIXED(16), 0);
                slScale(toFIXED(1), CATASTROPHE_GROUND_FLATTEN, toFIXED(1));
                slRotZ(tick * (TRIG_TURN / 64));
                slMatrixScaleUniform(scale);
                btRenderTransformVertices(
                    BattleEffectSquareCorners, vertices, 4);
                btRenderDrawModelList(model);
            }
        }
        slHeapRelease(model);
        slHeapRelease(vertices);
        // The orb swells, rising a little, and from the tick before the landing
        // it falls.
        if ((Uint32)(tick - CATASTROPHE_ORB_TICK) <= 51)
        {
            Sint32 radius = tick - (CATASTROPHE_ORB_TICK - 1);
            Sint32 y      = 90 - (tick - CATASTROPHE_ORB_TICK) / 2;

            if (tick > 600)
            {
                y += (tick - 601) * 16;
            }
            if (y <= 63)
            {
                y = 64;
            }
            if (radius <= 38)
            {
                btEffectDrawShadedDiscQuarter(
                    cellBuffer, radius, CATASTROPHE_ORB_BRIGHTNESS);
            }
            else
            {
                radius = 38;
            }
            btCanvasBlitMirroredQuarters(cellBuffer, 62, y, radius);
        }
        EFFECT_PRESENT_CANVAS(state);
        tick++;
    }
    for (i = 0; i != CATASTROPHE_SPRITES; i++)
    {
        fdSpriteDestroyStub(state->sprites[i]);
    }
    fdActorShadowLoadTilesStub();
    battle->arrowTiles = slVRAMCacheAllocateEntry(ADVANCE_ARROW_PICTURE_BYTES);
    btEffectShowLivingTargets(state->args);
    for (i = 0; i != args->targetCount; i++)
    {
        btEffectTintBattler(
            args->targets[i], SPRITE_COLOR_GRB, TINT_KEEP, TINT_KEEP, 0);
        btEffectTintBattler(
            args->targets[i], SPRITE_COLOR_NORMAL, TINT_KEEP, TINT_KEEP, 0);
    }
    slPaletteLoadBasicSpriteColors();
    btEffectSetupBlendedDisplay();
    ProjectionWork.centerY = SUMMON_PROJECTION_CENTER_Y;
    state->fadeFrame       = 0;
    state->fadeStep        = 0;
    // --- Act 2: aerial view, falling orb, and expanding shockwave rings ---
    // Act two: the land seen from the sky, where the orb falls and bursts.
    BgScrollWork[1].y      = BATTLE_BACKGROUND_SCROLL_Y;
    btBackgroundLoadStub(
        BATTLE_BACKGROUND_FIXED, RESOURCE_AERIAL_VIEW_BACKDROP, 0);
    btPaletteBrightenSavedBattleBg(0, -16, -16);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    btResourceLoadAndDecompress(
        RESOURCE_LIGHTNING_BOLT_SHEET, cellBuffer, 1, 1);
    btResourceLoadAndDecompress(RESOURCE_TORNADO_SHEET,
                                state->sheet + CATASTROPHE_SWEEP_PICTURES,
                                1,
                                0);
    slWordsClearEntry(state->sheet + CATASTROPHE_BOLT_TEXTURES,
                      CATASTROPHE_BOLT_TEXTURE_COUNT
                          * PICTURE_BYTES(BOLT_TEXTURE));
    for (i = 0; i != CATASTROPHE_BOLT_TEXTURE_COUNT; i++)
    {
        {
            Sint32 y;
            Sint32 boltTexture = i * PICTURE_BYTES(BOLT_TEXTURE);
            Uint8 *cells       = cellBuffer;

            for (y = 0; y != LIGHTNING_BOLT_HEIGHT; y++)
            {
                Uint8 *line =
                    (Uint8 *)state + (boltTexture + y * BOLT_TEXTURE_WIDTH);
                Sint32 offset =
                    i * LIGHTNING_BOLT_PICTURE_BYTES + y * LIGHTNING_BOLT_WIDTH;
                Uint8 *dest =
                    line
                    + (offsetof(BATTLE_EFFECT_STATE, sheet)
                       + CATASTROPHE_BOLT_TEXTURES
                       + (BOLT_TEXTURE_WIDTH - LIGHTNING_BOLT_WIDTH) / 2);
                Uint8 *src = cells + offset;
                Sint32 x;

                for (x = 0; x != LIGHTNING_BOLT_WIDTH; x++)
                {
                    *dest++ = *src++;
                }
            }
        }
    }
    btResourceLoadAndDecompress(
        RESOURCE_TRIANGLE_SEAL_TEXTURE, cellBuffer, 0, 0);
    btResourceLoadAndDecompress(RESOURCE_PENTAGON_SEAL_TEXTURE,
                                RamMapMetatileBuffer
                                    + CATASTROPHE_PENTAGON_SEAL,
                                0,
                                0);
    btResourceLoadAndDecompress(RESOURCE_FIRE_RING_TEXTURE,
                                RamMapMetatileBuffer + CATASTROPHE_RING,
                                0,
                                0);
    {
        FIXED  rise;
        Sint32 top;
        void  *aerialVertices;
        Sint32 aerialShade;
        Sint32 radius;
        Sint32 riseY;

        rise = 0;
        EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
        tick = 0;
        if (!(PerWork.repeat & (KEY_A | KEY_B)))
        {
            do
            {
                if (tick == 0)
                {
                    slWordsFillEntry(canvas, CANVAS_BYTES, 0);
                    rise = -toFIXED(64);
                    btPaletteBrightenSavedBattleBg(0, -16, -16);
                    EFFECT_SET_TRANSFER(
                        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
                    slWordsCopy(
                        (void *)BG_PLTT,
                        slResourceGetTableEntry(RESOURCE_VIOLET_PALETTE_F),
                        SHEET_PALETTE_BYTES);
                }
                if (rise <= toFIXED(16) - 1)
                {
                    rise += toFIXED(1);
                }
                {
                    Sint32 launchTick = tick - CATASTROPHE_AERIAL_LAUNCH_TICK;

                    if ((Uint32)launchTick <= 23)
                    {
                        btPaletteBrightenSavedBattleBg(
                            -launchTick, -16, tick - 112);
                        state->shakeFrame = 8;
                    }
                }
                if (tick >= CATASTROPHE_AERIAL_WASH_TICK)
                {
                    state->transferMode = CANVAS_COPY_AND_CLEAR;
                    if (tick >= CATASTROPHE_AERIAL_WASH_TICK + 14)
                    {
                        state->transferValue =
                            CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST);
                    }
                    else
                    {
                        state->transferValue =
                            CANVAS_FILL_WORD(CATASTROPHE_WASH_LEVEL);
                    }
                    btPaletteBrightenBgEntries(1, 1, 1);
                }
                if (tick == CATASTROPHE_AERIAL_FLASH_TICK
                    || tick == CATASTROPHE_AERIAL_FLASH_TICK + 3)
                {
                    Uint16 *color = (Uint16 *)&BG_PLTT_COLOR(6, 0);

                    for (i = 0; i != BATTLE_BACKGROUND_COLORS; i++, color++)
                    {
                        *color ^= RGB_WHITE;
                    }
                }
                if (tick == CATASTROPHE_AERIAL_FLASH_TICK + 2)
                {
                    state->shakeFrame = 8;
                    slSoundPlayStub(SE_BANE_ESCAPE);
                    IWRAM_FILL_WORDS(canvas,
                                     CANVAS_BYTES,
                                     CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
                }
                if (tick == CATASTROPHE_AERIAL_LAUNCH_TICK)
                {
                    slSoundPlayStub(SE_LAUNCH);
                }
                if (tick == CATASTROPHE_AERIAL_BURST_TICK)
                {
                    Uint16 *color;

                    state->shakeFrame = 16;
                    color             = (Uint16 *)&BG_PLTT_COLOR(6, 0);
                    for (i = 0; i != BATTLE_BACKGROUND_COLORS; i++, color++)
                    {
                        *color ^= RGB_WHITE;
                    }
                }
                if (tick > CATASTROPHE_AERIAL_BURST_TICK)
                {
                    Sint32 level = (tick - CATASTROPHE_AERIAL_BURST_TICK) << 1;

                    btPaletteBrightenSavedBattleBg(
                        level - 11, tick - 136, 3 - level);
                }
                radius = 16;
                riseY  = FIXEDtoINT(rise);
                if (tick > 92)
                {
                    radius = tick - 75;
                }
                if (tick <= 79)
                {
                    radius += FIXEDtoINT(slSin(tick * (TRIG_TURN / 32)) * 2);
                }
                if (radius <= 64)
                {
                    btEffectDrawShadedDiscQuarter(
                        state->sheet, radius, CATASTROPHE_ORB_BRIGHTNESS);
                }
                else
                {
                    radius = 64;
                }
                top = riseY - radius / 2 + CATASTROPHE_ORB_CENTER;
                btCanvasBlitMirroredQuarters(
                    state->sheet, CATASTROPHE_ORB_CENTER, top, radius);
                // Glints sparkle around the orb.
                if (tick >= CATASTROPHE_AERIAL_LAUNCH_TICK)
                {
                    {
                        for (i = 0; i != 4; i++)
                        {
                            Sint32 glint = i & 3;
                            Sint32 angle = slRandom();
                            Sint32 x = (FIXEDtoINT(slSin(angle) * radius) >> 1)
                                     + CATASTROPHE_ORB_CENTER;
                            Sint32 y;
                            Uint32 flip;

                            x -= BattleEffectGlintPictureWidths[glint] >> 1;
                            y  = top + (FIXEDtoINT(slCos(angle) * radius) >> 1)
                              - (BattleEffectGlintPictureHeights[glint] >> 1);
                            flip = slRandom();
                            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                                CatastropheGlintFlips[flip & 3]
                                                    | EFFECT_CLIP_BOUNDS,
                                                BLITTER_ADDITIVE);
                            (RamHeapSlots->ramCodePaired)(
                                canvas,
                                state->sheet + CATASTROPHE_SWEEP_PICTURES
                                    + BattleEffectGlintPictures[glint],
                                x,
                                y,
                                BattleEffectGlintPictureWidths[glint],
                                BattleEffectGlintPictureHeights[glint]);
                            slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
                        }
                    }
                }
                aerialVertices = slHeapAllocateEWRAM(512);
                aerialModel    = btRenderAllocateModelList(1);
                // Until tick 127 the seal turns under the orb, swelling from
                // tick 72, its triangles folding down from tick 64.
                if (tick <= 127)
                {
                    Sint32 scale = CATASTROPHE_AERIAL_SEAL_SCALE;
                    Sint32 spin;

                    if (tick > 71)
                    {
                        scale = (tick - 72) * (toFIXED(1) / 32)
                              + CATASTROPHE_AERIAL_SEAL_SCALE;
                    }
                    aerialShade = -16;
                    if (tick > 119)
                    {
                        aerialShade = 944 - tick * 8;
                    }
                    if (scale > CATASTROPHE_SEAL_SCALE_MAX)
                    {
                        scale = CATASTROPHE_SEAL_SCALE_MAX;
                    }
                    aerialTexture.logWidth  = 6;
                    aerialTexture.logHeight = 6;
                    aerialModel->shade      = aerialShade;
                    aerialModel->kind       = MODEL_SHADED_MAX;
                    aerialModel->texture    = &aerialTexture;
                    aerialModel->mesh       = BattleEffectSquareMesh;
                    aerialModel->vertices   = aerialVertices;
                    aerialTexture.pixels =
                        RamMapMetatileBuffer + CATASTROPHE_PENTAGON_SEAL;
                    slInitMatrix();
                    slTranslate(-toFIXED(2), rise, 0);
                    slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                    slRotX(CATASTROPHE_SEAL_TILT);
                    spin = tick * (TRIG_TURN / 128);
                    slRotZ(spin);
                    slMatrixScaleUniform(scale);
                    slTranslate(0, -toFIXED(15), 0);
                    btRenderTransformVertices(
                        BattleEffectSquareCorners, aerialVertices, 4);
                    slTranslate(0, toFIXED(15), 0);
                    btRenderDrawModelList(aerialModel);
                    aerialTexture.pixels = cellBuffer;
                    for (i = 0; i != CATASTROPHE_SEAL_TRIANGLES; i++)
                    {
                        Sint32 sideAngle = i * (DEGtoANG(120)) + DEGtoANG(60);
                        Sint32 sideShade =
                            aerialShade
                            + (FIXEDtoINT(slCos(spin + sideAngle) << 3)) - 16;
                        Sint32 tilt;

                        slPushMatrix();
                        slRotZ(i * (DEGtoANG(120)) + DEGtoANG(60));
                        aerialModel->shade = sideShade;
                        slTranslate(0, -toFIXED(16), 0);
                        tilt = CATASTROPHE_SEAL_SIDE_TILT;
                        if (tick > 63)
                        {
                            tilt -= (tick - 64) * (TRIG_TURN / 64);
                        }
                        if (tilt < 0)
                        {
                            tilt = 0;
                        }
                        slRotX(-tilt);
                        btRenderTransformVertices(
                            BattleEffectStandingSquareCorners,
                            aerialVertices,
                            4);
                        btRenderDrawModelList(aerialModel);
                        slPopMatrix();
                    }
                }
                // Two rings of fire spread, eight ticks apart, the second at
                // half the speed.
                for (i = 0; i != 2; i++)
                {
                    Sint32 delay = i * 8;
                    Sint32 start = delay + CATASTROPHE_AERIAL_FLASH_TICK;
                    Sint32 scale;

                    if (tick < start)
                    {
                        continue;
                    }
                    aerialShade = 0;
                    if (i == 0)
                    {
                        scale = (tick - start) * CATASTROPHE_RING_GROWTH
                              + toFIXED(0.125);
                        if (tick >= delay + 96)
                        {
                            aerialShade = (start - tick) * 8 + 128;
                        }
                    }
                    else
                    {
                        scale = (tick - start) * (CATASTROPHE_RING_GROWTH / 2)
                              + toFIXED(0.125);
                        if (tick >= delay + 112)
                        {
                            aerialShade = (start - tick) * 8 + 256;
                        }
                    }
                    if (aerialShade > MODEL_SHADE_INVISIBLE)
                    {
                        aerialModel->shade = aerialShade;
                        aerialModel->mesh  = BattleEffectLargeSquareMesh;
                        aerialModel->kind  = MODEL_SHADED_MAX;
                        aerialTexture.pixels =
                            RamMapMetatileBuffer + CATASTROPHE_RING;
                        aerialTexture.logWidth  = 7;
                        aerialTexture.logHeight = 7;
                        slInitMatrix();
                        slTranslate(0, toFIXED(16), 0);
                        slScale(
                            toFIXED(1), CATASTROPHE_GROUND_FLATTEN, toFIXED(1));
                        slRotZ(tick * (TRIG_TURN / 64));
                        slMatrixScaleUniform(scale);
                        btRenderTransformVertices(
                            BattleEffectSquareCorners, aerialVertices, 4);
                        btRenderDrawModelList(aerialModel);
                    }
                }
                aerialTexture.logWidth  = 5;
                aerialTexture.logHeight = 7;
                aerialModel->kind       = MODEL_SHADED_MAX;
                aerialModel->mesh       = BattleEffectColumnMesh;
                shade                   = 0;
                aerialModel->shade      = shade;
                if (tick == 0)
                {
                    particle = state->particles;
                    for (i = 0; i != CATASTROPHE_BOLTS; particle++, i++)
                    {
                        particle->z         = CatastropheBoltRolls[i];
                        particle->velocityZ = (slRandom() & 255) + 128;
                        if (slRandom() & 1)
                        {
                            particle->velocityZ = -particle->velocityZ;
                        }
                        particle->variant = slRandom() & 3;
                    }
                }
                // A clatter every four ticks as the bolts shoot out, eight in
                // all.
                for (i = 0; i != 8; i++)
                {
                    if (tick == CATASTROPHE_AERIAL_BURST_TICK + i * 4)
                    {
                        slSoundPlayStub(SE_CLATTER);
                    }
                }
                // The bolts shoot out from the middle, one a tick, each turning
                // as it grows.
                particle = state->particles;
                for (i = 0; i != CATASTROPHE_BOLTS; i++, particle++)
                {
                    Sint32 startTick = i + CATASTROPHE_AERIAL_BURST_TICK;

                    if (tick >= startTick
                        && tick < i + (CATASTROPHE_AERIAL_BURST_TICK + 16))
                    {
                        Sint32 scale = (tick - startTick) * (toFIXED(1) / 8);

                        if (scale > toFIXED(1))
                        {
                            scale = toFIXED(1);
                        }
                        aerialTexture.pixels =
                            state->sheet + CATASTROPHE_BOLT_TEXTURES
                            + particle->variant * PICTURE_BYTES(BOLT_TEXTURE);
                        slInitMatrix();
                        slRotZ(particle->z);
                        particle->z += particle->velocityZ;
                        slScale(scale << 2, scale, toFIXED(1));
                        btRenderTransformVertices(
                            BattleEffectTaperedBeamCorners, aerialVertices, 4);
                        btRenderDrawModelList(aerialModel);
                    }
                }
                slHeapRelease(aerialModel);
                slHeapRelease(aerialVertices);
                // At tick 134 sparks ring the orb and twinkle out.
                if (tick > 133)
                {
                    if (tick == 134)
                    {
                        PARTICLE *ringSpark;

                        i         = 0;
                        ringSpark = &state->particles[CATASTROPHE_BOLTS];
                        for (; i != CATASTROPHE_SPARKS; i++, ringSpark++)
                        {
                            Sint32 random = slRandom();
                            Sint32 angle = i * (TRIG_TURN / CATASTROPHE_SPARKS);
                            Sint32 distance = (random & 31) + 32;

                            SET_POSITION(ringSpark,
                                         (FIXEDtoINT(slSin(angle) * distance))
                                             + CATASTROPHE_ORB_CENTER,
                                         (FIXEDtoINT(slCos(angle) * distance))
                                             + CATASTROPHE_ORB_CENTER,
                                         (slRandom() & 3) + 5);
                            ringSpark->variant = -(slRandom() & 15);
                        }
                    }
                    i     = 0;
                    spark = &state->particles[CATASTROPHE_BOLTS];
                    for (; i != CATASTROPHE_SPARKS; i++, spark++)
                    {
                        if ((Uint32)spark->variant <= 7)
                        {
                            Sint32 size = (FIXEDtoINT(slSin(spark->variant
                                                            * (TRIG_TURN / 16))
                                                      * spark->z))
                                        + 1;

                            blit[0](canvas,
                                    sprites
                                        + BattleEffectMotePictures[size - 1],
                                    spark->x - size / 2,
                                    spark->y - size,
                                    size,
                                    size * 2);
                        }
                        spark->variant++;
                    }
                }
                if (state->shakeFrame > 0)
                {
                    Sint32 mask        = 7;
                    Sint32 shakeX      = slRandom();
                    Sint32 shakeY      = slRandom();

                    shakeX            &= mask;
                    shakeY            &= mask;
                    shakeX            -= 4;
                    shakeY            += BATTLE_BACKGROUND_SCROLL_Y - 4;
                    BgScrollWork[1].x  = shakeX;
                    BgScrollWork[1].y  = shakeY;
                    state->shakeFrame--;
                }
                else
                {
                    BgScrollWork[1].x = 0;
                    BgScrollWork[1].y = state->savedBg1Y;
                }
                EFFECT_PRESENT_CANVAS(state);
                tick++;
            } while (tick != CATASTROPHE_AERIAL_TICKS
                     && !(PerWork.repeat & (KEY_A | KEY_B)));
        }
    }
    {
        FIXED     slide;
        Sint32    slideStep;
        Uint8    *bolts;
        void     *quads  = RamMapMetatileBuffer + CATASTROPHE_SWEEP_VERTICES;
        void     *strip  = RamMapMetatileBuffer + CATASTROPHE_SWEEP_STRIP;
        PARTICLE *bursts = CATASTROPHE_PARTICLES;
        PARTICLE *debris = &CATASTROPHE_PARTICLES[CATASTROPHE_BURSTS];

        // --- Act 3: battlefield pan with violet lightning and smoke sweep ---
        // Act three: back on the battlefield, lightning and smoke sweep the
        // foes.
        bolts            = RamMapMetatileBuffer + CATASTROPHE_BOLT_PICTURES;
        slide            = 0;
        slideStep        = 0;
        slWordsFill(
            canvas, CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
        EFFECT_PRESENT_CANVAS(state);
        BgScrollWork[1].x = savedScroll;
        btBackgroundLoadStub(
            BATTLE_BACKGROUND_FIXED, battle->bg, BACKGROUND_DARKENED_LEVEL);
        btPaletteBrightenSavedBattleBg(-16, -16, -4);
        btResourceLoadAndDecompress(
            RESOURCE_SMOKE_BAND_SHEET, state->sheet, 1, 1);
        btResourceLoadAndDecompress(RESOURCE_CLAW_SLASH_SHEET,
                                    state->sheet + CATASTROPHE_SWEEP_PICTURES,
                                    1,
                                    0);
        btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sprites, 0, 0);
        btResourceLoadAndDecompress(RESOURCE_FLASH_BURST_SHEET,
                                    state->sheet
                                        + CATASTROPHE_FLASH_BURST_PICTURES,
                                    1,
                                    0);
        btResourceLoadAndDecompress(RESOURCE_LIGHTNING_BOLT_SHEET, bolts, 1, 0);
        btRenderBuildQuadStrip(strip, 4, 32, 11);
        REG_BG2CNT =
            BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
        tick = 0;
        do
        {
            if ((PerWork.repeat & (KEY_A | KEY_B)) && tick > 2
                && tick < CATASTROPHE_SWEEP_DAMAGE_TICK)
            {
                tick = CATASTROPHE_SWEEP_DAMAGE_TICK;
            }
            if (tick == CATASTROPHE_SWEEP_DAMAGE_TICK)
            {
                slWordsFillEntry(canvas,
                                 CANVAS_BYTES,
                                 CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
                EFFECT_SET_TRANSFER(
                    state, CANVAS_COPY_AND_DARKEN, CANVAS_FILL_WORD(2));
                BgScrollWork[1].x      = savedScroll;
                ProjectionWork.centerX = BATTLE_PROJECTION_CENTER_X;
                state->scrollStepX     = 0;
                EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
            }
            if (tick == 0)
            {
                IWRAM_FILL_WORDS(canvas,
                                 CANVAS_BYTES,
                                 CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
                state->scrollStepX = -CATASTROPHE_PAN_SPEED;
                ProjectionWork.centerX =
                    BATTLE_PROJECTION_CENTER_X - CATASTROPHE_PAN;
                ProjectionWork.centerY = BATTLE_PROJECTION_CENTER_Y;
                BgScrollWork[1].x      = savedScroll + CATASTROPHE_PAN;
                btGraphicsLoadGreyRamp();
                EFFECT_SET_TRANSFER(
                    state, CANVAS_COPY_AND_DARKEN, CANVAS_FILL_WORD(2));
                for (i = 0; i != CATASTROPHE_BURSTS + CATASTROPHE_DEBRIS; i++)
                {
                    CATASTROPHE_PARTICLES[i].variant = -1;
                }
                slide     = toFIXED(128);
                slideStep = 0;
            }
            if (tick == CATASTROPHE_SWEEP_START_TICK)
            {
                EFFECT_SET_TRANSFER(
                    state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
            }
            if ((Uint32)(tick - CATASTROPHE_SWEEP_START_TICK) <= 47)
            {
                btEffectStepPaletteToResource(RESOURCE_VIOLET_PALETTE_F);
            }
            // The targets are struck: fragment back, flashing white, debris
            // flying from each.
            if (tick == CATASTROPHE_SWEEP_STRIKE_TICK)
            {
                for (i = 0; i != args->targetCount; i++)
                {
                    btEffectStartActorMotion(args->targets[i],
                                             1,
                                             toFIXED(4),
                                             toFIXED(8),
                                             toFIXED(4),
                                             150);
                    btEffectTintBattler(args->targets[i],
                                        SPRITE_COLOR_WHITE,
                                        POSE_DAMAGE,
                                        i,
                                        16);
                    btEffectPosProjectBattler(args->targets[i], &pos);
                    for (j = 0; j != CATASTROPHE_TARGET_DEBRIS; j++)
                    {
                        Sint32 angle;
                        Sint32 speed;

                        fragment = &debris[i * CATASTROPHE_TARGET_DEBRIS + j];
                        fragment->x = toFIXED(pos.x / 2);
                        fragment->y = toFIXED(80);
                        angle       = (slRandom() & 0x7fff) + DEGtoANG(90);
                        speed       = (slRandom() & 127) + 128;
                        fragment->velocityX = slSin(angle) * speed >> 5;
                        fragment->velocityY = slCos(angle) * speed >> 4;
                        fragment->variant   = CATASTROPHE_DEBRIS_LIFE;
                    }
                }
                state->shakeFrame = 16;
                slSoundPlayStub(SE_CRASH);
            }
            if ((Uint32)(tick - CATASTROPHE_SWEEP_WHITEN_TICK)
                <= CATASTROPHE_SWEEP_DAMAGE_TICK - CATASTROPHE_SWEEP_WHITEN_TICK
                       - 1)
            {
                EFFECT_SET_TRANSFER(
                    state, CANVAS_COPY_AND_BRIGHTEN, CANVAS_FILL_WORD(1));
                btPaletteBrightenBgEntries(1, 1, 1);
            }
            if (tick >= 0)
            {
                Sint32 edgeX = 0;

                // Two flash bursts a tick are fragment from the canvas's right,
                // from 8 pixels further left each tick as the screen whitens.
                if (tick >= CATASTROPHE_SWEEP_WHITEN_TICK)
                {
                    edgeX -= (tick - CATASTROPHE_SWEEP_WHITEN_TICK) * 8;
                }
                for (i = 0; i != 2; i++)
                {
                    Sint32    startX = edgeX + 116;
                    PARTICLE *base   = &bursts[(tick & 31) * 2];
                    PARTICLE *thrown = &base[i];
                    Sint32    angle;
                    Sint32    speed;

                    thrown->x         = toFIXED(startX);
                    thrown->y         = INTtoFIXED(slRandom() % 112 + 4);
                    angle             = (slRandom() & 0x7fff) + DEGtoANG(180);
                    speed             = (slRandom() & 127) + 128;
                    thrown->velocityX = slSin(angle) * speed >> 6;
                    thrown->velocityY = slCos(angle) * speed >> 6;
                    thrown->variant   = 0;
                }
                burst = CATASTROPHE_PARTICLES;
                for (i = 0; i != CATASTROPHE_BURSTS; i++, burst++)
                {
                    if ((Uint32)burst->variant < CATASTROPHE_BURST_LIFE)
                    {
                        blit[0](canvas,
                                state->sheet + CATASTROPHE_FLASH_BURST_PICTURES
                                    + burst->variant / 2
                                          * PICTURE_BYTES(FLASH_BURST),
                                FIXED_INTEGER_PART(burst->x)
                                    - FLASH_BURST_WIDTH / 2,
                                FIXED_INTEGER_PART(burst->y)
                                    - FLASH_BURST_HEIGHT / 2,
                                FLASH_BURST_WIDTH,
                                FLASH_BURST_HEIGHT);
                        btParticleAdvanceWithGravity2D(burst, 63, 0);
                        burst->variant++;
                    }
                }
            }
            if (tick < CATASTROPHE_SWEEP_DAMAGE_TICK)
            {
                Sint32 rowOffset;
                Sint32 jitter = 0;
                Sint32 z;
                Sint32 y;
                Sint32 wavePhase;
                Sint32 swayPhase;
                Sint32 wave;

                j = 0;
                z = 0;
                y = 0;
                for (; j != CATASTROPHE_SWEEP_ROWS; j++)
                {
                    MESH_VERTEX *corner;
                    Sint32       x;

                    rowOffset = j * rowStep;

                    for (i     = 0,
                        x      = 0,
                        corner = (MESH_VERTEX *)(cellBuffer + rowOffset);
                         i != 2;
                         i++, x += 10, corner++)
                    {
                        SET_POSITION(corner,
                                     x
                                         + (FIXEDtoINT(slSin((tick + j * 2)
                                                             * (TRIG_TURN / 64))
                                                       * 2))
                                         + jitter - 5,
                                     y,
                                     z);
                    }
                    jitter  = jitter + (slRandom() & 7) - 4;
                    y      -= 6;
                }
                sweepModel           = btRenderAllocateModelList(1);
                sweepModel->kind     = MODEL_SHADED_MAX;
                sweepModel->texture  = &sweepTexture;
                sweepModel->shade    = 0;
                sweepModel->scrollV  = 0;
                sweepModel->vertices = quads;
                if (tick == CATASTROPHE_SWEEP_START_TICK)
                {
                    slideStep = -toFIXED(8);
                }
                if ((Uint32)(tick - CATASTROPHE_SWEEP_PUSH_TICK) <= 5)
                {
                    slideStep = toFIXED(8);
                }
                if (tick >= CATASTROPHE_SWEEP_RUSH_TICK)
                {
                    slideStep = -toFIXED(16);
                }
                if (tick > 31)
                {
                    slideStep = slideStep * 48 / DAMPING_SCALE;
                }
                slide                  += slideStep;
                sweepTexture.logWidth   = 6;
                sweepTexture.logHeight  = 5;
                sweepTexture.pixels     = state->sheet;
                sweepModel->mesh        = strip;
                sweepModel->scrollU     = (tick << 3) & TEXTURE_SCROLL_MASK;
                slInitMatrix();
                slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                wavePhase = tick * CATASTROPHE_SWEEP_WAVE;
                swayPhase = tick * (TRIG_TURN / 8);
                wave      = slSin(wavePhase);
                slTranslate(slide, (wave << 5) + slCos(swayPhase) * 24, 0);
                slMatrixScaleUniform(CATASTROPHE_SWEEP_SCALE);
                slPushMatrix();
                slRotZ(DEGtoANG(90));
                slMatrixScaleUniform(CATASTROPHE_BAND_SCALE);
                btRenderTransformVertices(cellBuffer, quads, 24);
                btRenderDrawModelList(sweepModel);
                slPopMatrix();
                sweepTexture.logWidth  = 6;
                sweepModel->mesh       = BattleEffectSquareMesh;
                sweepTexture.logHeight = 6;
                sweepModel->scrollU    = 0;
                sweepTexture.pixels = state->sheet + CATASTROPHE_SWEEP_PICTURES;
                slTranslate(-toFIXED(2),
                            (slSin(tick * (TRIG_TURN / 64)) << 2) - toFIXED(6),
                            0);
                slRotZ(-TRIG_TURN / 32);
                // The claw slash leans with the band's wave, by the change in
                // its height to the next tick.
                {
                    FIXED  waveNow = slSin(wavePhase);
                    Sint32 bandY   = (waveNow << 5) + slCos(swayPhase) * 24;
                    FIXED  waveNext;
                    FIXED  nextBandY;

                    wavePhase += CATASTROPHE_SWEEP_WAVE;
                    waveNext   = slSin(wavePhase);
                    swayPhase += DEGtoANG(45);
                    nextBandY  = (waveNext << 5) + slCos(swayPhase) * 24;
                    slRotZ((bandY - nextBandY) / 512 - TRIG_TURN / 64);
                }
                slScale(CATASTROPHE_SLASH_SCALE_X,
                        CATASTROPHE_SLASH_SCALE_Y,
                        toFIXED(1));
                btRenderTransformVertices(BattleEffectSquareCorners, quads, 4);
                btRenderDrawModelList(sweepModel);
                slHeapRelease(sweepModel);
                if (tick < CATASTROPHE_SWEEP_DAMAGE_TICK)
                {
                    // Six bolts strike, one every eight ticks, each with a
                    // clap, a shake and debris fragment up where it lands.
                    i    = 0;
                    bolt = state->particles;

                    for (; i != CATASTROPHE_SWEEP_BOLTS; bolt++, i++)
                    {
                        Sint32 boltTick = i * 8 + CATASTROPHE_SWEEP_START_TICK;

                        if (tick == boltTick)
                        {
                            bolt->x           = (slRandom() & 31) + 64;
                            bolt->variant     = slRandom();
                            state->shakeFrame = 4;
                            switch (i & 3)
                            {
                                case 0: slSoundPlayStub(SE_TOPPLE); break;
                                case 1: slSoundPlayStub(SE_THUNDER); break;
                                case 2: slSoundPlayStub(SE_BANE_ESCAPE); break;
                                case 3: slSoundPlayStub(SE_THUNDER_LOUD); break;
                            }
                            j = 0;
                            fragment =
                                &debris[(i & 7) * CATASTROPHE_BOLT_DEBRIS];
                            for (; j != CATASTROPHE_BOLT_DEBRIS;
                                 j++, fragment++)
                            {
                                Sint32 angle;
                                Sint32 speed;

                                fragment->x = toFIXED(bolt->x);
                                fragment->y = toFIXED(104);
                                angle = (slRandom() & 0x7fff) + DEGtoANG(90);
                                speed = (slRandom() & 127) + 128;
                                fragment->velocityX = slSin(angle) * speed >> 5;
                                fragment->velocityY = slCos(angle) * speed >> 4;
                                fragment->variant   = CATASTROPHE_DEBRIS_LIFE;
                            }
                        }
                        if (tick >= boltTick && tick < boltTick + 8)
                        {
                            Uint8 *src = RamMapMetatileBuffer
                                       + CATASTROPHE_BOLT_PICTURES;

                            blit[0](canvas,
                                    ((bolt->variant / 2) & 3)
                                            * PICTURE_BYTES(LIGHTNING_BOLT)
                                        + src,
                                    bolt->x - LIGHTNING_BOLT_WIDTH / 2,
                                    0,
                                    LIGHTNING_BOLT_WIDTH,
                                    LIGHTNING_BOLT_HEIGHT);
                            bolt->variant++;
                        }
                    }
                    {
                        PARTICLE *piece = debris;

                        for (i = 0; i != CATASTROPHE_DEBRIS; i++, piece++)
                        {
                            if (piece->variant >= 0)
                            {
                                Sint32 size   = (piece->variant >> 2) + 2;

                                Sint32 height = size * 2;

                                blit[0](
                                    canvas,
                                    sprites
                                        + BattleEffectMotePictures[size - 1],
                                    FIXED_INTEGER_PART(piece->x) - size / 2,
                                    FIXED_INTEGER_PART(piece->y) - size,
                                    size,
                                    height);
                                btParticleAdvanceWithGravity2D(
                                    piece, 56, toFIXED(1) / 8);
                                piece->velocityX -=
                                    state->scrollStepX * (toFIXED(1) / 16);
                                piece->variant--;
                            }
                        }
                    }
                }
            }
            ProjectionWork.centerX -= state->scrollStepX;
            BgScrollWork[1].x      += state->scrollStepX;
            for (i = 0; i != CATASTROPHE_PAN_SPEED; i++)
            {
                if (tick == i + 62)
                {
                    state->scrollStepX++;
                }
            }
            btCameraApplyVerticalShake(8);
            btEffectCountDownBattlerTints();
            {
                Sint32 *pending = &state->transferPending;

                tick++;
                *pending = 1;
            }
            slSynch(1);
        } while (tick != CATASTROPHE_SWEEP_TICKS);
        background->busy = 0;
        EFFECT_FINISH_CANVAS_ONE_BLITTER();
    }
}
