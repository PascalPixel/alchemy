#ifndef ALCHEMY_EFFECT_PICTURES_H
#define ALCHEMY_EFFECT_PICTURES_H

// Shared sprite sheet dimensions, picture offsets and drawing helpers.

#include "battle_effect_internal.h"

// The bytes of a sprite sheet picture, one byte a pixel, from its name's _WIDTH
// and _HEIGHT.
#define PICTURE_BYTES(name) (name##_WIDTH * name##_HEIGHT)

// Draws picture `name` of `sheet` at its own size, its top left at (x, y).
#define EFFECT_DRAW_PICTURE(draw, canvas, sheet, name, x, y)                   \
    (draw)(canvas, (sheet) + (name), x, y, name##_WIDTH, name##_HEIGHT)

// A bite's half pictures (BlueDropletSheet's closing fangs, each drawn beside
// its mirror): the canvas row they start at, and their size.
#define TARGET_STRIKE_BITE_Y      56
#define TARGET_STRIKE_BITE_WIDTH  18
#define TARGET_STRIKE_BITE_HEIGHT 48

// The sprite sheets' pictures, as The Broken Seal names them: this game draws
// the same sprite sheets at the same sizes.

// The bytes of the six glint pictures that open the tornado sprite sheet.
#define GLINT_SET_BYTES                                                        \
    (19 * 31 + 23 * 31 + 23 * 31 + 19 * 21 + 16 * 21 + 17 * 24)

// Draws flare picture `size`, a square, centred on (x, y).
#define EFFECT_DRAW_FLARE(draw, canvas, sheet, x, y, size)                     \
    (draw)(canvas,                                                             \
           (sheet) + BattleEffectFlarePictures[(size) - 1],                    \
           (x) - (size),                                                       \
           (y) - (size),                                                       \
           (size) * 2,                                                         \
           (size) * 2)

// The reaper in CounterRevealSheet, which Condemn and Mortal Danger decode: the
// reaper with its scythe raised, then swung, then the red crescent the swing
// leaves.
#define REAPER_SHEET_RAISED_WIDTH    57
#define REAPER_SHEET_RAISED_HEIGHT   98
#define REAPER_SHEET_SWUNG_WIDTH     99
#define REAPER_SHEET_SWUNG_HEIGHT    69
#define REAPER_SHEET_CRESCENT_WIDTH  128
#define REAPER_SHEET_CRESCENT_HEIGHT 91

// Where each picture starts in ReaperSheet, in bytes.
typedef enum REAPER_SHEET_PICTURE
{
    REAPER_SHEET_RAISED = 0,
    REAPER_SHEET_SWUNG =
        REAPER_SHEET_RAISED + PICTURE_BYTES(REAPER_SHEET_RAISED),
    REAPER_SHEET_CRESCENT =
        REAPER_SHEET_SWUNG + PICTURE_BYTES(REAPER_SHEET_SWUNG)
} REAPER_SHEET_PICTURE;

// RedCrescentSheetA: the swing's crescent fading in four pictures.
#define RED_CRESCENT_FADE_A_WIDTH  128
#define RED_CRESCENT_FADE_A_HEIGHT 91
#define RED_CRESCENT_FADE_B_WIDTH  128
#define RED_CRESCENT_FADE_B_HEIGHT 59
#define RED_CRESCENT_FADE_C_WIDTH  122
#define RED_CRESCENT_FADE_C_HEIGHT 29
#define RED_CRESCENT_FADE_D_WIDTH  76
#define RED_CRESCENT_FADE_D_HEIGHT 25

// Where each picture starts in RedCrescentSheetA, in bytes.
typedef enum RED_CRESCENT_PICTURE
{
    RED_CRESCENT_FADE_A = 0,
    RED_CRESCENT_FADE_B =
        RED_CRESCENT_FADE_A + PICTURE_BYTES(RED_CRESCENT_FADE_A),
    RED_CRESCENT_FADE_C =
        RED_CRESCENT_FADE_B + PICTURE_BYTES(RED_CRESCENT_FADE_B),
    RED_CRESCENT_FADE_D =
        RED_CRESCENT_FADE_C + PICTURE_BYTES(RED_CRESCENT_FADE_C)
} RED_CRESCENT_PICTURE;

// The slash pictures as wide and tall as the canvas's view: StarBurstSheet's,
// CrescentSheet's and the reveal masks.
#define SLASH_PICTURE_SIZE            120

// Closing bolts and lightning columns use the same 24x120 pictures.
#define LIGHTNING_BOLT_WIDTH          24
#define LIGHTNING_BOLT_HEIGHT         120
#define LIGHTNING_BOLT_PICTURE_BYTES  PICTURE_BYTES(LIGHTNING_BOLT)

// BlueFlameSheet: the column of flame, then the flame that splashes from it,
// twice its width.
#define BLUE_FLAME_COLUMN_WIDTH       17
#define BLUE_FLAME_COLUMN_HEIGHT      104
#define BLUE_FLAME_SPLASH_WIDTH       34
#define BLUE_FLAME_SPLASH_HEIGHT      65
// WaveSheet's six pictures, BlueArcSheetA and B's six, and YellowOrbSheet's.
#define WAVE_WIDTH                    48
#define WAVE_HEIGHT                   16
#define BLUE_ARC_WIDTH                48
#define BLUE_ARC_HEIGHT               72
#define YELLOW_ORB_WIDTH              40
#define YELLOW_ORB_HEIGHT             48
// The yellow orb as btEffectPackYellowOrbs packs it, every second byte.
#define YELLOW_ORB_PACKED_WIDTH       (YELLOW_ORB_WIDTH / 2)
#define YELLOW_ORB_PACKED_HEIGHT      YELLOW_ORB_HEIGHT
#define YELLOW_ORB_PICTURES           6

// FireStreakSheet's six pictures.
#define FIRE_STREAK_WIDTH             48
#define FIRE_STREAK_HEIGHT            72

// The small Mercury Djinni is shorter than SMALL_DJINNI_HEIGHT.
#define MERCURY_SMALL_DJINNI_HEIGHT   34

#define CRYSTAL_WIDTH                 32
#define CRYSTAL_HEIGHT                64
// CrystalSheet's shard pictures, after its crystal, and the shards of
// PrismShardStarts a crystal breaks into.
#define CRYSTAL_SHARD_PICTURES        PICTURE_BYTES(CRYSTAL)
#define SHARDS_PER_CRYSTAL            16
// BoulderSheet's boulder, its first picture, and its shard pictures after it.
#define BOULDER_WIDTH                 34
#define BOULDER_HEIGHT                62
#define BOULDER_SHARD_PICTURES        (BOULDER_WIDTH * BOULDER_HEIGHT)
// A shard turns through its three pictures, one each SHARD_TURN of its variant.
#define SHARD_TURN                    96
// PaletteRampImage's shard pictures (drawn through StatChangeShardPictures),
// where the stat reduction and the Sword Card decode them in the sprite sheet,
// followed by DIMMED_COPIES - 1 copies of them, each darker than the one
// before.
#define STAT_REDUCTION_SHARD_PICTURES 9600
#define STAT_REDUCTION_SHARD_BYTES    696 // bytes in each copy

// LightningPillarSheet's pillar, in two pictures.
#define LIGHTNING_PILLAR_WIDTH        48
#define LIGHTNING_PILLAR_HEIGHT       112
// FirePillarSheetA's pillar, before the two flames.
#define FIRE_PILLAR_WIDTH             34
#define FIRE_PILLAR_HEIGHT            104

// A card's picture, as the Sleep, Baffle, Death and Sword Cards and the
// Bramble, Frost, Flame and Thunder Cards draw it.
#define CARD_WIDTH                    32
#define CARD_HEIGHT                   64
// SheepCardSheet's sheep, four pictures of it tumbling after its card.
#define SHEEP_WIDTH                   32
#define SHEEP_HEIGHT                  32

// FlameballSheet and FireballSheet's pictures.
#define FLAMEBALL_WIDTH               40
#define FLAMEBALL_HEIGHT              64

// Each half of RuneSheet's rune, the second drawn mirrored.
#define RUNE_HALF_WIDTH               24
#define RUNE_HALF_HEIGHT              48
// The 64x64 texture Flash Force and Void Beam build: the rune's two halves side
// by side, the second mirrored, eight pixels in from the top left.
#define RUNE_TEXTURE_SIZE             64
#define RUNE_TEXTURE_RUNE             (8 * RUNE_TEXTURE_SIZE + 8)

// A Djinni's picture: each frame of the full Djinn sprite sheets
// (VenusDjinnSheet and its kind), and the one picture of the small sprite
// sheets.
#define DJINNI_WIDTH                  40
#define DJINNI_HEIGHT                 40
#define SMALL_DJINNI_WIDTH            20
#define SMALL_DJINNI_HEIGHT           40

// The pictures of the sprite sheets several effects share, each sprite sheet's
// pictures all one size: SmokeSheet's puffs, FlashBurstSheet's bursts,
// SkullSheet's skulls and the tornado strips after TornadoSheet's glints.
#define SMOKE_PUFF_WIDTH              24
#define SMOKE_PUFF_HEIGHT             48
// A puff of SmokeSheet's lives through its six pictures, four ticks each.
#define SMOKE_PUFF_TICKS              (6 * 4)
#define FLASH_BURST_WIDTH             32
#define FLASH_BURST_HEIGHT            64
// FlashBurstSheet's six pictures: a white flash turning to a fireball that
// burns out to embers.
#define FLASH_BURST_PICTURE_COUNT     6
// BlueBeamSheet: a blue bubble, a small splash of blue light the bubble's size,
// then a large splash.
#define BLUE_BUBBLE_WIDTH             24
#define BLUE_BUBBLE_HEIGHT            24
#define BLUE_LARGE_SPLASH_WIDTH       42
#define BLUE_LARGE_SPLASH_HEIGHT      42
// BlueCloudPuffSheet: four 32x32 puffs of cloud.
#define CLOUD_PUFF_WIDTH              32
#define CLOUD_PUFF_HEIGHT             32
#define SKULL_WIDTH                   24
#define SKULL_HEIGHT                  24
#define TORNADO_STRIP_WIDTH           40
#define TORNADO_STRIP_HEIGHT          32

#define DAGGER_WIDTH                  24
#define DAGGER_HEIGHT                 40

#define GLOW_ORB_WIDTH                40
#define GLOW_ORB_HEIGHT               40

#define WISP_WIDTH                    64
#define WISP_HEIGHT                   32

#define HEART_WIDTH                   22
#define HEART_HEIGHT                  42
// WaterSpraySheet's wave, before the splash pictures.
#define WATER_WAVE_WIDTH              32
#define WATER_WAVE_HEIGHT             32

// The bytes of one set of the ten mote pictures: 2 * (1 + 4 + ... + 100).
#define MOTE_SET_BYTES                770

// The bytes of BlueGlowSheet's ten flare pictures, 2 to 20 pixels square: 4 *
// (1 + 4 + ... + 100).
#define FLARE_SET_BYTES               1540
// The battle sheet (HEAP_SLOT_BATTLE_SHEET) the casting impacts, the plain
// attacks and Cruel Ruin decode their glows into: room for BlueGlowSheet's
// flares, the largest of them, with ten bytes to spare.
#define BATTLE_SHEET_BYTES            (FLARE_SET_BYTES + 10)
#define MOTE_PICTURES                 10

// The largest of the ten mote pictures.
#define MOTE_SIZE_MAX                 10
// Draws mote picture `size` (1 to MOTE_SIZE_MAX: size pixels wide, twice that
// tall), centred across x and standing on y.
#define EFFECT_DRAW_MOTE(draw, canvas, sheet, x, y, size)                      \
    (draw)(canvas,                                                             \
           (sheet) + BattleEffectMotePictures[(size) - 1],                     \
           (x) - (size) / 2,                                                   \
           (y) - (size),                                                       \
           size,                                                               \
           (size) * 2)

// Shard pictures after the crystal (shared by prism.c and undead_sword.c).
#define PRISM_SHARD_PICTURES PICTURE_BYTES(CRYSTAL)

// JaggedStreakSheet's three streaks (shared by catastrophe.c and trident.c).
#define JAGGED_STREAK_WIDTH  32
#define JAGGED_STREAK_HEIGHT 128

void                    btEffectPackYellowOrbs(Uint8 *src,
                                               Uint8 *dest,
                                               Sint32 stride,
                                               Sint32 height);

// Where each size of mote and of flare starts in its sprite sheet, in bytes.
extern ROM_TABLE Uint16 BattleEffectMotePictures[];
extern ROM_TABLE Uint16 BattleEffectFlarePictures[];
// The pictures several effects share: the sparkles, the ember puff that rises
// in six pictures, and the six glints, with their sizes and offsets.
extern const Uint16     BattleEffectSparklePictures[];
extern const Uint8      BattleEffectSparkleSizes[];
extern const Uint8      BattleEffectEmberStreakPictureWidths[];
extern ROM_TABLE Uint8  BattleEffectEmberStreakPictureHeights[];
extern ROM_TABLE Uint8  BattleEffectEmberStreakPictureBiasY[];
extern ROM_TABLE Uint16 BattleEffectEmberStreakPictures[];
extern const Uint16     BattleEffectGlintPictures[];
extern ROM_TABLE Uint8  BattleEffectGlintPictureWidths[];
extern ROM_TABLE Uint8  BattleEffectGlintPictureHeights[];
// Spire's shard pictures.
extern const Uint8      SpireShardWidths[];
extern const Uint8      SpireShardHeights[];
extern ROM_TABLE Uint16 SpireShardPictures[];
// The stat change's shard pictures.
extern const Uint16     StatChangeShardPictures[];
extern const Uint8      StatChangeShardWidths[];
extern ROM_TABLE Uint8  StatChangeShardHeights[];
// Where the Death Card's Reaper draws its seven panels, seven x for each side.
extern const Uint8      ReaperPictureX[];
extern ROM_TABLE Uint8  ReaperPictureY[];
// Prism's crystal and the shards it breaks into: their places and pictures.
extern const Uint8      PrismShardStarts[];
extern const Uint8      PrismShardWidths[];
extern ROM_TABLE Uint8  PrismShardHeights[];
extern const Sint32     PrismShardPictures[];

#endif
