// The body that sixteen abilities' effects share, named for Gasp, the first of
// them.

#include "../battle_effect_internal.h"
#include "../effect_canvas.h"
#include "../effect_models.h"
#include "../effect_modes.h"
#include "../effect_pictures.h"
#include "battle/battle_actor.h"
#include "field/actor.h"

// The Gasp family: the streak's steps and mesh, and the counts by variant.
extern const Sint8  GaspFamilyStreakSteps[];
extern const Uint16 GaspFamilyStreakMesh[];
extern const Uint8  GaspFamilyCounts[];

// Where the small Djinni sprite sheet is decoded in the effect's pictures, as
// The Broken Seal places it.
#define GASP_DJINNI_PICTURE 26048
// The small Djinni's picture, SMALL_DJINNI_WIDTH by SMALL_DJINNI_HEIGHT, drawn
// onto the canvas.
#define SMALL_DJINNI(state) ((state)->sheet + GASP_DJINNI_PICTURE)
// Sets the transform for one of Beat Dance's and Clarion Cry's spinning notes:
// at its position, half as wide (the canvas holds every other column), turned
// by z.
#define PLACE_PARTICLE(p)                                                      \
    do                                                                         \
    {                                                                          \
        slInitMatrix();                                                        \
        slTranslate((p)->x - toFIXED(64), (p)->y - toFIXED(64), 0);            \
        slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1));                       \
        slRotZ((p)->z);                                                        \
    } while (0)

// The last three particles: the point a mode centres on (Shine's Djinni in
// flight, Emu's target), Shine's fall towards the target, and where its flash
// strikes.
#define GASP_CENTRE              63
#define GASP_FALL                62
#define GASP_FLASH               61
// The motes of Djinn Counter's blow and of Reflux's and Counter-rush's swirl:
// every particle but the last.
#define GASP_MOTES               63
// Mold's 40x40 Djinni is copied to the middle of a 64x64 picture.
#define GASP_DJINNI_SLOT         64
#define GASP_DJINNI_SLOT_MARGIN  ((GASP_DJINNI_SLOT - DJINNI_WIDTH) / 2)
// Call Dullahan's four bolts, LightningBoltSheet's pictures, each copied into a
// 32x128 picture GASP_BOLT_PICTURE_INSET pixels in from its left.
#define GASP_BOLT_PICTURE_COUNT  4
#define GASP_BOLT_PICTURE_WIDTH  32
#define GASP_BOLT_PICTURE_HEIGHT 128
#define GASP_BOLT_PICTURE_INSET                                                \
    ((GASP_BOLT_PICTURE_WIDTH - LIGHTNING_BOLT_WIDTH) / 2)
#define GASP_BOLT_PICTURE_BYTES                                                \
    (GASP_BOLT_PICTURE_WIDTH * GASP_BOLT_PICTURE_HEIGHT)

// Where VenusDjinnSheet, CornerGlowSheet and FireRingTexture are decoded in the
// effect's pictures.
#define GASP_FAMILY_VENUS_DJINN_PICTURES 4096
#define GASP_FAMILY_CORNER_GLOW_PICTURES 16384
#define GASP_FIRE_RING                   12416

// The textures the model layer turns, 32 by 32: Gasp's two burning skulls, and
// the three music notes of Lull, Beat Dance and Clarion Cry.
#define GASP_TEXTURE_BYTES               (32 * 32)
// The particles Gasp and Shine set up at their start, more than either draws:
// Gasp's GASP_SKULLS and Shine's GASP_SHINE_RAYS.
#define GASP_SEEDS                       16

// Each mode's length in ticks.
#define GASP_TICKS                       84
#define GASP_UNUSED_TICKS                48
#define GASP_MOLD_TICKS                  42
#define GASP_LULL_TICKS                  80
#define GASP_BEAT_DANCE_TICKS            64
#define GASP_CLARION_CRY_TICKS           64
#define GASP_CAGE_TICKS                  40
#define GASP_ELEMENT_SWAP_TICKS          48
#define GASP_PSY_BOOST_TICKS             48
#define GASP_SHINE_TICKS                 82
#define GASP_DULLAHAN_TICKS              60
#define GASP_COUNTER_RUSH_TICKS          76
#define GASP_DEMON_EYE_TICKS             16
#define GASP_EMU_TICKS                   41
#define GASP_REFLUX_TICKS                76
#define GASP_DJINN_COUNTER_TICKS         70

// Gasp and Lull: the small Djinni sways GASP_DJINNI_SWAY pixels either side and
// bobs, a 32nd of a turn a tick. Gasp's burning skulls rise one every 8 ticks,
// each for GASP_SKULL_TICKS before it fades.
#define GASP_DJINNI_SWAY                 20
#define GASP_SKULLS                      6
#define GASP_SKULL_TICKS                 32
#define GASP_SKULL_SCALE                 (toFIXED(1875) / 4096)
// Gasp: the beast's cry at GASP_CRY_TICK; at GASP_RISE_TICK the battle shows
// the damage and the Djinni rises away, two pixels a tick. Lull's Djinni rises
// from GASP_LULL_RISE_TICK.
#define GASP_CRY_TICK                    4
#define GASP_RISE_TICK                   48
#define GASP_LULL_RISE_TICK              44

// Reflux: the Djinni circles wider until GASP_REFLUX_RADIUS. Reflux and
// Counter-rush: of GASP_MOTES set up, GASP_SWIRL_MOTES close in on the swirl,
// each for GASP_SWIRL_MOTE_TICKS, as the swirl grows to GASP_SWIRL_SCALE.
#define GASP_REFLUX_RADIUS               12
#define GASP_SWIRL_MOTES                 48
#define GASP_SWIRL_MOTE_TICKS            32
#define GASP_SWIRL_SCALE                 (toFIXED(375) / 512)
// The swirl grows to its full scale over its first 32 ticks, and shrinks away
// twice as fast.
#define GASP_SWIRL_GROWTH                (GASP_SWIRL_SCALE / GASP_SWIRL_GROW_TICKS)
#define GASP_SWIRL_SHRINK                (GASP_SWIRL_SCALE / 16)
#define GASP_SWIRL_GROW_TICKS            32
// The swirl shrinks from GASP_SWIRL_SHRINK_TICK for Reflux and Counter-rush,
// and from GASP_COUNTER_SHRINK_TICK for Djinn Counter. Reflux's Djinni circles
// until GASP_REFLUX_SET_TICK, when it goes and the Djinni's sound plays.
#define GASP_SWIRL_SHRINK_TICK           60
#define GASP_COUNTER_SHRINK_TICK         40
#define GASP_REFLUX_SET_TICK             62
// Djinn Counter: from GASP_COUNTER_STREAK_TICK the Djinni streaks to the
// target, a step of GaspFamilyStreakSteps a tick up to the last of its
// GASP_COUNTER_STREAK_STAGES, and the blow lands at GASP_COUNTER_BLOW_TICK.
#define GASP_COUNTER_STREAK_TICK         32
#define GASP_COUNTER_STREAK_STAGES       8
#define GASP_COUNTER_BLOW_TICK           38

// Shine: the Djinni glides a GASP_SHINE_GLIDE-th of the way to over the user a
// tick, then falls onto the target a GASP_SHINE_FALL-th of the way more each
// tick, turning rays of light about it. Each ray's texture scrolls two texels a
// tick, seven behind the last ray's, within the 32 texels its mesh spans.
#define GASP_SHINE_GLIDE                 40
#define GASP_SHINE_FALL                  32
#define GASP_SHINE_RAYS                  8
#define GASP_SHINE_RAY_TICKS             32
#define GASP_SHINE_RAY_SCROLL_MASK       0x1f
// Shine's fall starts at GASP_SHINE_FALL_TICK and it strikes at
// GASP_SHINE_STRIKE_TICK, where three rings flare, each GASP_SHINE_RING_STEP
// ticks after the last.
#define GASP_SHINE_FALL_TICK             48
#define GASP_SHINE_STRIKE_TICK           55
#define GASP_SHINE_RING_STEP             4

// Lull: a ring of music notes, leaning back GASP_LULL_TILT (about 100 degrees)
// and righting itself a 1024th of a turn a tick, turning about 2 degrees a
// tick, fades after GASP_LULL_RING_TICKS.
#define GASP_LULL_NOTES                  12
#define GASP_LULL_RING_TICKS             64
#define GASP_LULL_TILT                   18288

// Mold: the Djinni's sprite shrinks GASP_MOLD_SHRINK a tick (about 7 percent of
// its size); for its first GASP_MOLD_SLOW_FADE_TICKS the canvas keeps three
// quarters of each pixel, then half.
#define GASP_MOLD_SHRINK                 4592
#define GASP_MOLD_SLOW_FADE_TICKS        24
// Mold's sprite shrinks from GASP_MOLD_SHRINK_TICK; the sound plays at
// GASP_MOLD_SOUND_TICK and the target flashes white at GASP_MOLD_TINT_TICK.
#define GASP_MOLD_SHRINK_TICK            16
#define GASP_MOLD_SHRINK_TICKS           64
#define GASP_MOLD_SOUND_TICK             14
#define GASP_MOLD_TINT_TICK              24

// Emu: puffs of dust trail the bird, one each two ticks for its first ten; the
// blow scatters motes, each at least GASP_EMU_MOTE_SPEED_MIN fast.
#define GASP_EMU_PUFFS                   32
#define GASP_EMU_MOTES                   256
#define GASP_EMU_MOTE_SPEED_MIN          64
// The user reaches the target and strikes at GASP_EMU_BLOW_TICK; the ring of
// fire fades from GASP_EMU_FADE_TICK.
#define GASP_EMU_BLOW_TICK               10
#define GASP_EMU_FADE_TICK               16

// Beat Dance and Clarion Cry: the notes that fly from their unit, one every two
// ticks, each for GASP_NOTE_TICKS before it fades, at least GASP_NOTE_SPEED_MIN
// fast.
#define GASP_NOTE_SEEDS                  32
#define GASP_NOTES                       12
#define GASP_NOTE_TICKS                  24
#define GASP_NOTE_SPEED_MIN              128

// Call Dullahan: the sparks his bolt scatters, each at least
// GASP_DULLAHAN_SPARK_SPEED_MIN fast, and the first of them drawn; each bolt
// flies out GASP_DULLAHAN_REACH steps, turning GASP_DULLAHAN_SWING (about 265
// degrees) as it goes.
#define GASP_DULLAHAN_SPARKS             128
#define GASP_DULLAHAN_SPARKS_DRAWN       64
#define GASP_DULLAHAN_SPARK_SPEED_MIN    32
#define GASP_DULLAHAN_REACH              80
#define GASP_DULLAHAN_SWING              48152
// The user's leap is held until GASP_DULLAHAN_LEAP_TICK. A bolt grows at the
// user over the first GASP_DULLAHAN_GROW_TICKS; from GASP_DULLAHAN_SWING_TICK,
// with a second sound, the four swing out, each a little behind the last; the
// target is struck at GASP_DULLAHAN_STRIKE_TICK and the sparks burst at
// GASP_DULLAHAN_SPARKS_TICK; from GASP_DULLAHAN_SHRINK_TICK the bolts narrow
// away.
#define GASP_DULLAHAN_LEAP_TICK          14
#define GASP_DULLAHAN_GROW_TICKS         24
#define GASP_DULLAHAN_SWING_TICK         22
#define GASP_DULLAHAN_STRIKE_TICK        26
#define GASP_DULLAHAN_SPARKS_TICK        28
#define GASP_DULLAHAN_SHRINK_TICK        32

// Cage: its GASP_CAGE_RINGS rings lean, the first GASP_CAGE_TILT (about 22
// degrees) and each next a further eighth of a turn, and close on the target
// from GASP_CAGE_CLOSE_TICK, each two ticks after the last; the battle shows
// the damage at GASP_CAGE_DAMAGE_TICK.
#define GASP_CAGE_RINGS                  8
#define GASP_CAGE_TILT                   4000
#define GASP_CAGE_CLOSE_TICK             16
#define GASP_CAGE_DAMAGE_TICK            26

// Element Swap: a mote's distance from the user is kept in sixteenths of a
// pixel, GASP_SWAP_MOTE_SHIFT bits of fraction.
#define GASP_SWAP_MOTE_SHIFT             4

// Psy Boost: each of its two rings shrinks onto the user over
// GASP_PSY_BOOST_RING_TICKS.
#define GASP_PSY_BOOST_RING_TICKS        16

// Element Swap and Psy Boost: a ring shrinks onto the user over
// GASP_SWAP_RING_TICKS (Element Swap's motes close in over the same), a glow
// turns there from GASP_GLOW_START for GASP_GLOW_TICKS, the target flashes
// white at GASP_GLOW_TINT_TICK, and the battle shows the effect at
// GASP_GLOW_DAMAGE_TICK. Element Swap's colours step towards each Djinni's for
// GASP_SWAP_COLOR_TICKS from GASP_SWAP_COLORS_START.
#define GASP_SWAP_RING_TICKS             16
#define GASP_GLOW_START                  12
#define GASP_GLOW_TICKS                  32
#define GASP_GLOW_TINT_TICK              16
#define GASP_GLOW_DAMAGE_TICK            28
#define GASP_SWAP_COLORS_START           8
#define GASP_SWAP_COLOR_TICKS            8

// The unused mode: the colours brighten from GASP_UNUSED_BRIGHTEN_TICK, twice
// as fast from GASP_UNUSED_FAST_TICK.
#define GASP_UNUSED_BRIGHTEN_TICK        32
#define GASP_UNUSED_FAST_TICK            41

// Demon Eye: the targets flash at GASP_DEMON_EYE_FLASH_TICK.
#define GASP_DEMON_EYE_FLASH_TICK        8

// The shared body of sixteen abilities' effects, named for the first; the
// wrappers in effects/rime.c pick a GASP_MODE: Gasp, Reflux, Djinn
// Counter, Mold and Meld, Shine, Lull, Counter-rush, Demon Eye, Emu and its
// kind's four other abilities, Call Dullahan and Formina Sage, Beat Dance,
// Element Swap, Cage, Clarion Cry and Psy Boost. GASP_MODE_UNUSED has no
// caller.
//
// Structure:
//   Setup    - decode per-mode sheets, set canvas blend, and pick tick length
//   Canvas   - per-tick 2D canvas wave/mote/Djinni overlays
//   Models   - per-tick 3D mesh/model rendering per GASP_MODE
//   Teardown - release blitter/events and restore backdrop blend
void btEffectRunGaspFamily(BATTLE_EFFECT_PARM *args, Sint32 mode)
{
    BATTLE_EFFECT_STATE *state  = RamHeapSlots->battleEffect;
    Uint8               *canvas = RamHeapSlots->battleCanvas;
    // LEFTOVER(frame): draw[1], the pair's idle second blitter, which the ROM's
    // frame reserves and never touches; as one DRAW_RECTANGLE.
    DRAW_RECTANGLE       draw[2];
    Sint32               ticks;
    Uint8               *sprites = RamHeapSlots->battleSheet;
    BATTLE_CAMERA       *camera  = RamHeapSlots->cameraState;
    Uint8               *cells   = RamMapMetatileBuffer;
    RENDER_MODEL        *model;
    void                *vertices;
    MODEL_TEXTURE        texture;
    Sint32               djinniScreen[3];
    Sint32               djinniWorld[3];
    Sint32               tick;
    Sint32               i;

    btEffectStartCanvasLayer(0);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    if (mode == GASP_MODE_GASP)
    {
        btEffectRunDjinniEntrance(args,
                                  DJINNI_ENTRANCE(ELEMENT_JUPITER,
                                                  args->side ^ 1,
                                                  DJINNI_ANCHOR_TARGET_X),
                                  djinniScreen,
                                  djinniWorld);
        btResourceLoadAndDecompress(
            RESOURCE_JUPITER_DJINN_SMALL_SHEET, SMALL_DJINNI(state), 1, 1);
        btResourceLoadAndDecompress(
            RESOURCE_BURNING_SKULL_SHEET, state->sheet, 0, 0);
        REG_BG2CNT = BGCNT_PRIORITY(1) | BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS
                   | BGCNT_SCREEN_BASE(7);
        ticks = GASP_TICKS;
    }
    else if (mode == GASP_MODE_UNUSED)
    {
        btEffectRunDjinniEntrance(args,
                                  DJINNI_ENTRANCE(ELEMENT_MERCURY,
                                                  args->side ^ 1,
                                                  DJINNI_ANCHOR_TARGET_X),
                                  djinniScreen,
                                  djinniWorld);
        btResourceLoadAndDecompress(
            RESOURCE_LIGHT_BURST_SHEET, state->sheet, 1, 0);
        btResourceLoadAndDecompress(
            RESOURCE_MERCURY_DJINN_SMALL_SHEET, SMALL_DJINNI(state), 1, 1);
        LOAD_BG_PALETTE(RESOURCE_ORANGE_PALETTE_B);
        ticks = GASP_UNUSED_TICKS;
    }
    else if (mode == GASP_MODE_MOLD)
    {
        Sint32 j;
        Sint32 k;

        btEffectRunDjinniEntrance(args,
                                  DJINNI_ENTRANCE(ELEMENT_VENUS,
                                                  args->side ^ 1,
                                                  DJINNI_ANCHOR_HIGH_TARGET_X),
                                  djinniScreen,
                                  djinniWorld);
        btResourceLoadAndDecompress(
            RESOURCE_VENUS_DJINN_SMALL_SHEET, SMALL_DJINNI(state), 1, 0);
        btResourceLoadAndDecompress(RESOURCE_VENUS_DJINN_SHEET,
                                    state->sheet
                                        + GASP_FAMILY_VENUS_DJINN_PICTURES,
                                    1,
                                    0);
        slWordsClear(state->sheet, GASP_DJINNI_SLOT * GASP_DJINNI_SLOT);
        for (k = 0; k != DJINNI_HEIGHT; k++)
            for (j = 0; j != DJINNI_WIDTH; j++)
                state->sheet[(k + GASP_DJINNI_SLOT_MARGIN) * GASP_DJINNI_SLOT
                             + GASP_DJINNI_SLOT_MARGIN + j] =
                    state->sheet[GASP_FAMILY_VENUS_DJINN_PICTURES
                                 + k * DJINNI_WIDTH + j];
        ticks = GASP_MOLD_TICKS;
    }
    else if (mode == GASP_MODE_LULL)
    {
        btEffectRunDjinniEntrance(args,
                                  DJINNI_ENTRANCE(ELEMENT_JUPITER,
                                                  args->side ^ 1,
                                                  DJINNI_ANCHOR_CENTRE),
                                  djinniScreen,
                                  djinniWorld);
        btResourceLoadAndDecompress(
            RESOURCE_JUPITER_DJINN_SMALL_SHEET, SMALL_DJINNI(state), 1, 1);
        btResourceLoadAndDecompress(
            RESOURCE_MUSIC_NOTE_SHEET, state->sheet, 0, 0);
        ticks = GASP_LULL_TICKS;
        slSoundPlayStub(MUS_POISON_CURED);
    }
    else if (mode == GASP_MODE_BEAT_DANCE)
    {
        btResourceLoadAndDecompress(
            RESOURCE_MUSIC_NOTE_SHEET, state->sheet, 0, 0);
        LOAD_BG_PALETTE(RESOURCE_MARS_DJINN_SMALL_SHEET);
        ticks = GASP_BEAT_DANCE_TICKS;
    }
    else if (mode == GASP_MODE_CLARION_CRY)
    {
        btResourceLoadAndDecompress(
            RESOURCE_MUSIC_NOTE_SHEET, state->sheet, 0, 0);
        LOAD_BG_PALETTE(RESOURCE_MERCURY_DJINN_SMALL_SHEET);
        state->fadeFrame = BACKGROUND_DARKEN_TICKS;
        state->fadeStep  = 0;
        ticks            = GASP_CLARION_CRY_TICKS;
    }
    else if (mode == GASP_MODE_CAGE)
    {
        btResourceLoadAndDecompress(
            RESOURCE_SMOKE_BAND_SHEET, state->sheet, 1, 1);
        ticks = GASP_CAGE_TICKS;
    }
    else if (mode == GASP_MODE_ELEMENT_SWAP)
    {
        btResourceLoadAndDecompress(RESOURCE_FIRE_RING_TEXTURE, cells, 0, 0);
        btResourceLoadAndDecompress(RESOURCE_CORNER_GLOW_SHEET,
                                    state->sheet
                                        + GASP_FAMILY_CORNER_GLOW_PICTURES,
                                    1,
                                    1);
        btPictureMirrorIntoQuadrants(state->sheet
                                         + GASP_FAMILY_CORNER_GLOW_PICTURES,
                                     state->sheet,
                                     64,
                                     64);
        state->fadeFrame = BACKGROUND_DARKEN_TICKS;
        state->fadeStep  = 0;
        ticks            = GASP_ELEMENT_SWAP_TICKS;
    }
    else if (mode == GASP_MODE_PSY_BOOST)
    {
        btResourceLoadAndDecompress(RESOURCE_FIRE_RING_TEXTURE, cells, 0, 0);
        btResourceLoadAndDecompress(RESOURCE_CORNER_GLOW_SHEET,
                                    state->sheet
                                        + GASP_FAMILY_CORNER_GLOW_PICTURES,
                                    1,
                                    1);
        btPictureMirrorIntoQuadrants(state->sheet
                                         + GASP_FAMILY_CORNER_GLOW_PICTURES,
                                     state->sheet,
                                     64,
                                     64);
        state->fadeFrame = BACKGROUND_DARKEN_TICKS;
        state->fadeStep  = 0;
        ticks            = GASP_PSY_BOOST_TICKS;
    }
    else if (mode == GASP_MODE_SHINE)
    {
        btEffectRunDjinniEntrance(
            args,
            DJINNI_ENTRANCE(ELEMENT_MARS, args->side, DJINNI_ANCHOR_LOW_CENTRE),
            djinniScreen,
            djinniWorld);
        REG_BG2CNT = BGCNT_PRIORITY(1) | BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS
                   | BGCNT_SCREEN_BASE(7);
        btResourceLoadAndDecompress(
            RESOURCE_MARS_DJINN_SMALL_SHEET, SMALL_DJINNI(state), 1, 0);
        btResourceLoadAndDecompress(
            RESOURCE_FLAME_BAND_TEXTURE, state->sheet, 0, 0);
        btResourceLoadAndDecompress(RESOURCE_GLOW_BAND_TEXTURE_A,
                                    state->sheet
                                        + GASP_FAMILY_CORNER_GLOW_PICTURES,
                                    0,
                                    0);
        btResourceLoadAndDecompress(RESOURCE_FIRE_RING_TEXTURE, cells, 0, 0);
        LOAD_BG_PALETTE(RESOURCE_ORANGE_PALETTE_B);
        ticks = GASP_SHINE_TICKS;
    }
    else if (mode == GASP_MODE_CALL_DULLAHAN)
    {
        Sint32 j;
        Sint32 k;

        btResourceLoadAndDecompress(RESOURCE_LIGHTNING_BOLT_SHEET, cells, 1, 1);
        slWordsClearEntry(state->sheet,
                          GASP_BOLT_PICTURE_COUNT * GASP_BOLT_PICTURE_BYTES);
        for (i = 0; i != GASP_BOLT_PICTURE_COUNT; i++)
            for (k = 0; k != LIGHTNING_BOLT_HEIGHT; k++)
                for (j = 0; j != LIGHTNING_BOLT_WIDTH; j++)
                    state->sheet[GASP_BOLT_PICTURE_INSET
                                 + i * GASP_BOLT_PICTURE_BYTES
                                 + k * GASP_BOLT_PICTURE_WIDTH + j] =
                        cells[i * LIGHTNING_BOLT_PICTURE_BYTES
                              + k * LIGHTNING_BOLT_WIDTH + j];
        LOAD_BG_PALETTE(RESOURCE_VIOLET_PALETTE_F);
        ticks = GASP_DULLAHAN_TICKS;
    }
    else if (mode == GASP_MODE_COUNTER_RUSH)
    {
        btResourceLoadAndDecompress(RESOURCE_SWIRL_TEXTURE, state->sheet, 0, 0);
        LOAD_BG_PALETTE(RESOURCE_MERCURY_DJINN_SMALL_SHEET);
        ticks = GASP_COUNTER_RUSH_TICKS;
    }
    else if (mode == GASP_MODE_DEMON_EYE)
    {
        btResourceLoadAndDecompress(RESOURCE_CORNER_GLOW_SHEET,
                                    state->sheet
                                        + GASP_FAMILY_CORNER_GLOW_PICTURES,
                                    1,
                                    1);
        btPictureMirrorIntoQuadrants(state->sheet
                                         + GASP_FAMILY_CORNER_GLOW_PICTURES,
                                     state->sheet,
                                     64,
                                     64);
        REG_BG2CNT = BGCNT_PRIORITY(1) | BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS
                   | BGCNT_SCREEN_BASE(7);
        ticks = GASP_DEMON_EYE_TICKS;
    }
    else if (mode == GASP_MODE_EMU)
    {
        Uint8 *pixel;

        REG_BG2CNT = BGCNT_PRIORITY(1) | BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS
                   | BGCNT_SCREEN_BASE(7);
        btResourceLoadAndDecompress(
            RESOURCE_FIRE_RING_TEXTURE, state->sheet + GASP_FIRE_RING, 0, 0);
        btResourceLoadAndDecompress(RESOURCE_SMOKE_SHEET, state->sheet, 1, 0);
        // The dust: SmokeSheet's six puffs at twice their brightness.
        for (i = 0, pixel = state->sheet; i != 6 * PICTURE_BYTES(SMOKE_PUFF);
             i++, pixel++)
        {
            *pixel <<= 1;
            if (*pixel > CANVAS_LEVEL_BRIGHTEST)
                *pixel = CANVAS_LEVEL_BRIGHTEST;
        }
        if (args->variant == EFFECT_VARIANT_STRONGEST)
        {
            LOAD_BG_PALETTE(RESOURCE_ORANGE_PALETTE_B);
        }
        else
        {
            LOAD_BG_PALETTE(RESOURCE_BLAST_SHEET);
        }
        btEffectSetApproachMotion(
            args->user, args->targets[0], GASP_EMU_BLOW_TICK, 80);
        ticks = GASP_EMU_TICKS;
    }
    else
    {
        if (mode == GASP_MODE_REFLUX)
        {
            btEffectRunDjinniEntrance(
                args,
                DJINNI_ENTRANCE(
                    ELEMENT_MARS, args->side ^ 1, DJINNI_ANCHOR_OVER_TARGET),
                djinniScreen,
                djinniWorld);
            ticks = GASP_REFLUX_TICKS;
        }
        else
        {
            state->fadeFrame = BACKGROUND_DARKEN_TICKS;
            state->fadeStep  = 0;
            ticks            = GASP_DJINN_COUNTER_TICKS;
        }
        btResourceLoadAndDecompress(RESOURCE_SWIRL_TEXTURE, state->sheet, 0, 0);
        btResourceLoadAndDecompress(
            RESOURCE_MARS_DJINN_SMALL_SHEET, SMALL_DJINNI(state), 1, 1);
        LOAD_BG_PALETTE(RESOURCE_ORANGE_PALETTE_B);
    }
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sprites, 0, 0);
    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    if (mode == GASP_MODE_GASP || mode == GASP_MODE_LULL)
        slSetEvent(btEffectArmBg2AffineHBlankDMA, EVENT_PASS_VBLANK);
    slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);
    if (mode == GASP_MODE_REFLUX || mode == GASP_MODE_COUNTER_RUSH
        || mode == GASP_MODE_MOLD)
    {
        if (args->side == EFFECT_SIDE_ENEMIES)
            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                                EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                                BLITTER_ADDITIVE);
        else
            EFFECT_LOAD_BLITTER(
                HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_ADDITIVE);
    }
    else if (mode == GASP_MODE_DJINN_COUNTER || mode == GASP_MODE_SHINE)
    {
        if (args->side == EFFECT_SIDE_PARTY)
            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                                EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                                BLITTER_ADDITIVE);
        else
            EFFECT_LOAD_BLITTER(
                HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_ADDITIVE);
    }
    else
    {
        if (args->side == EFFECT_SIDE_ENEMIES)
            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                                EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                                BLITTER_MAX);
        else
            EFFECT_LOAD_BLITTER(
                HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
    }
    draw[0] = RamHeapSlots->ramCode;

    // --- Main tick loop: canvas layer, then 3D model layer ---
    for (tick = 0; tick != ticks; tick++)
    {
        Sint32 angle;
        Sint32 twice;
        Sint32 x;
        Sint32 y;

        // --- Canvas layer ---
        // The canvas layer.
        if (mode == GASP_MODE_GASP)
        {
            Sint32 *lines = state->bg2xLines;

            for (i = 0; i != ARRAY_COUNT(state->bg2xLines); i++)
                *lines++ = (slRandom() & 31) << 4;
        }
        else if (mode == GASP_MODE_LULL)
        {
            Sint32 *lines = state->bg2xLines;

            for (i = 0; i != ARRAY_COUNT(state->bg2xLines); i++)
                *lines++ = CANVAS_WAVE_BG2X(
                    toFIXED(6)
                    - slSin(tick * (TRIG_TURN / 32) + i * (TRIG_TURN / 32))
                          * 6);
        }
        else if (mode == GASP_MODE_UNUSED && tick >= GASP_UNUSED_BRIGHTEN_TICK)
        {
            Uint16 *palette = (Uint16 *)&BG_PLTT_COLOR(0, 1);

            for (i = 0; i != SHEET_PALETTE_COLORS - 1; i++, palette++)
            {
                Sint32 r = RGB_RED(*palette);
                Sint32 g = RGB_GREEN(*palette);
                Sint32 b = RGB_BLUE(*palette);

                if (tick >= GASP_UNUSED_FAST_TICK)
                {
                    r += 4;
                    g += 4;
                    b += 4;
                }
                else
                {
                    r += 2;
                    g += 2;
                    b += 2;
                }
                if (r > RGB_LEVEL_MAX)
                    r = RGB_LEVEL_MAX;
                if (g > RGB_LEVEL_MAX)
                    g = RGB_LEVEL_MAX;
                if (b > RGB_LEVEL_MAX)
                    b = RGB_LEVEL_MAX;
                *palette = RGB(r, g, b);
            }
            slWordsFillEntry(canvas, CANVAS_BYTES, CANVAS_FILL_WORD(1));
        }

        // Djinn Counter: the Djinni streaks from the user to the target in four
        // images, and the blow bursts into motes.
        if (mode == GASP_MODE_DJINN_COUNTER)
        {
            SCREEN_POINT to;
            SCREEN_POINT from;

            btEffectPosProjectScaledBattler(args->user, &from);
            btEffectPosProjectScaledBattler(args->targets[0], &to);
            from.x /= 2;
            to.x   /= 2;
            if ((Uint32)(tick - GASP_COUNTER_STREAK_TICK)
                <= GASP_COUNTER_STREAK_STAGES)
            {
                Sint32 stage = tick - (GASP_COUNTER_STREAK_TICK - 1);
                Sint32 dx;
                Sint32 head;
                Sint32 tail;
                Sint32 step;
                Sint32 accumulator;

                if (stage > GASP_COUNTER_STREAK_STAGES)
                    stage = GASP_COUNTER_STREAK_STAGES;
                dx   = to.x - from.x;
                head = from.x + GaspFamilyStreakSteps[stage] * dx / 16;
                tail = from.x + GaspFamilyStreakSteps[stage - 1] * dx / 16;
                for (i = 0, step = head - tail, accumulator = 0; i != 4;
                     i++, accumulator += step)
                    draw[0](canvas,
                            SMALL_DJINNI(state),
                            tail + accumulator / 3 - SMALL_DJINNI_WIDTH / 2,
                            from.y - SMALL_DJINNI_HEIGHT / 2,
                            SMALL_DJINNI_WIDTH,
                            SMALL_DJINNI_HEIGHT);
            }
            if (tick >= GASP_COUNTER_BLOW_TICK)
            {
                if (tick == GASP_COUNTER_BLOW_TICK)
                {
                    for (i = 0; i != GASP_MOTES; i++)
                    {
                        PARTICLE *mote = &state->particles[i];
                        Sint32    speed;

                        mote->x         = toFIXED(to.x);
                        mote->y         = toFIXED(to.y);
                        angle           = slRandom();
                        speed           = (slRandom() & 511) + 256;
                        mote->velocityX = slSin(angle) * speed >> 8;
                        mote->velocityY = slCos(angle) * speed >> 7;
                        mote->variant   = (slRandom() & 15) + 16;
                    }
                    EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
                    btMotionApplyKnockbackStub(args->targets[0],
                                               KNOCKBACK_HURL);
                    state->shakeFrame = 8;
                    btEffectTintBattler(args->targets[0],
                                        SPRITE_COLOR_WHITE,
                                        POSE_DAMAGE,
                                        0,
                                        8);
                }
                for (i = 0; i != GASP_MOTES; i++)
                {
                    PARTICLE *mote = &state->particles[i];

                    if (mote->variant >= 0)
                    {
                        Sint32 size = (mote->variant >> 3) + 2;

                        EFFECT_DRAW_MOTE(draw[0],
                                         canvas,
                                         sprites,
                                         FIXED_INTEGER_PART(mote->x),
                                         FIXED_INTEGER_PART(mote->y),
                                         size);
                        btParticleAdvanceWithGravity2D(
                            mote, 60, toFIXED(1) / 64);
                        mote->variant--;
                    }
                }
            }
        }
        else if (mode == GASP_MODE_LULL)
        {
            // The small Djinni sways over the targets and rises after
            // GASP_LULL_RISE_TICK.
            Sint32 sway = tick * (TRIG_TURN / 32);
            Sint32 x;
            Sint32 y;

            x = (FIXEDtoINT(slSin(sway) * GASP_DJINNI_SWAY))
              + djinniScreen[0] / 2 - SMALL_DJINNI_WIDTH / 2;
            y = (FIXEDtoINT(slCos(sway) * 4)) + djinniScreen[1] - 24;
            if (tick > GASP_LULL_RISE_TICK)
            {
                twice = tick * 2;
                y     = y - twice + GASP_LULL_RISE_TICK * 2;
            }
            draw[0](canvas,
                    SMALL_DJINNI(state),
                    x,
                    y,
                    SMALL_DJINNI_WIDTH,
                    SMALL_DJINNI_HEIGHT);
            btEffectUpdatePhasePalette(
                tick, TRIG_TURN - DEGtoANG(120), DEGtoANG(120), 0);
        }
        else if (mode == GASP_MODE_REFLUX || mode == GASP_MODE_COUNTER_RUSH)
        {
            // Reflux's Djinni circles over the target; motes swirl in on it.
            SCREEN_POINT target;

            if (mode == GASP_MODE_REFLUX)
            {
                Sint32 radius = tick;

                x             = djinniScreen[0] / 2 - SMALL_DJINNI_WIDTH / 2;
                y             = djinniScreen[1] - SMALL_DJINNI_HEIGHT / 2;
                if (radius > GASP_REFLUX_RADIUS)
                    radius = GASP_REFLUX_RADIUS;
                angle  = tick * (TRIG_TURN / 128);
                x     -= FIXEDtoINT(slSin(angle) * radius * 2);
                y     -= (FIXEDtoINT(slCos(angle) * radius)) - radius;
                if (tick < GASP_REFLUX_SET_TICK)
                    draw[0](canvas,
                            SMALL_DJINNI(state),
                            x,
                            y,
                            SMALL_DJINNI_WIDTH,
                            SMALL_DJINNI_HEIGHT);
            }
            if (tick == 0)
                slSoundPlayStub(SE_SWIRL);
            if (tick == GASP_REFLUX_SET_TICK)
                slSoundPlayStub(SE_DJINNI_SET);
            if (tick == 0)
            {
                for (i = 0; i != GASP_MOTES; i++)
                {
                    PARTICLE *mote  = &state->particles[i];

                    mote->z         = slRandom();
                    mote->velocityZ = (slRandom() & 63) + 64;
                    slRandom();
                    mote->variant = i + GASP_SWIRL_MOTE_TICKS;
                }
            }
            btEffectPosProjectScaledBattler(args->targets[0], &target);
            for (i = 0; i != GASP_SWIRL_MOTES; i++)
            {
                PARTICLE *mote = &state->particles[i];

                if ((Uint32)mote->variant < GASP_SWIRL_MOTE_TICKS)
                {
                    Sint32 size = mote->variant / 8 + 2;
                    Sint32 x =
                        (FIXEDtoINT(slSin(mote->z) * mote->velocityZ / 2))
                        + target.x / 2;
                    Sint32 y = (FIXEDtoINT(slCos(mote->z) * mote->velocityZ))
                             + target.y;

                    mote->z         += 512;
                    mote->velocityZ -= 4;
                    if (mote->velocityZ > 0)
                        EFFECT_DRAW_MOTE(draw[0], canvas, sprites, x, y, size);
                }
                mote->variant--;
            }
        }
        else if (mode == GASP_MODE_SHINE)
        {
            // The Djinni glides up over the user, then falls on the target and
            // strikes; its place in the battle is in the velocity.
            PARTICLE    *ball = &state->particles[GASP_CENTRE];
            SCREEN_POINT pos;
            Sint32       x;
            Sint32       y;

            if (tick == 0)
            {
                ball->velocityX = djinniWorld[0];
                ball->velocityY = djinniWorld[1];
                ball->velocityZ = djinniWorld[2];
            }
            if (tick < GASP_SHINE_FALL_TICK)
            {
                MOTION_OBJECT *user = btObjectGetStub(args->user)->object;

                ball->velocityX +=
                    (user->x - djinniWorld[0]) / GASP_SHINE_GLIDE;
                ball->velocityY +=
                    (toFIXED(60) - djinniWorld[1]) / GASP_SHINE_GLIDE;
                ball->velocityZ +=
                    (user->z - djinniWorld[2]) / GASP_SHINE_GLIDE;
            }
            else
            {
                MOTION_OBJECT *target =
                    btObjectGetStub(args->targets[0])->object;
                PARTICLE *fall = &state->particles[GASP_FALL];

                if (tick == GASP_SHINE_FALL_TICK)
                {
                    SET_POSITION(fall, 0, 0, 0);
                    fall->velocityX =
                        (target->x - ball->velocityX) / GASP_SHINE_FALL;
                    fall->velocityY = -ball->velocityY / GASP_SHINE_FALL;
                    fall->velocityZ =
                        (target->z - ball->velocityZ) / GASP_SHINE_FALL;
                }
                ball->velocityX += fall->x;
                ball->velocityY += fall->y;
                ball->velocityZ += fall->z;
                fall->x         += fall->velocityX;
                fall->y         += fall->velocityY;
                fall->z         += fall->velocityZ;
            }
            slInitMatrix();
            slLookAtLoad(camera->eye, camera->focus);
            btEffectPosProjectPoint(&ball->velocityX, &pos);
            x       = pos.x >> 1;
            pos.x   = x;
            ball->x = x;
            y       = pos.y;
            ball->y = y;
            draw[0](canvas,
                    SMALL_DJINNI(state),
                    x - SMALL_DJINNI_WIDTH / 2,
                    y - SMALL_DJINNI_HEIGHT / 2,
                    SMALL_DJINNI_WIDTH,
                    SMALL_DJINNI_HEIGHT);
            if (tick == 0)
                slSoundPlayStub(SE_SPIN);
            if (tick == GASP_SHINE_STRIKE_TICK)
            {
                PARTICLE *flash = &state->particles[GASP_FLASH];

                flash->x        = pos.x;
                flash->y        = pos.y;
                EFFECT_SHOW_DAMAGE(SE_CRASH);
                btMotionApplyKnockbackStub(args->targets[0], KNOCKBACK_HURL);
                btEffectTintBattler(
                    args->targets[0], SPRITE_COLOR_WHITE, POSE_DAMAGE, 0, 24);
                state->shakeFrame = 16;
            }
            btCameraShake(8, 8);
        }
        else if (mode == GASP_MODE_GASP)
        {
            // The small Djinni sways over the targets and rises after
            // GASP_RISE_TICK.
            Sint32 sway = tick * (TRIG_TURN / 32);
            Sint32 x;
            Sint32 y;

            x = (FIXEDtoINT(slSin(sway) * GASP_DJINNI_SWAY))
              + djinniScreen[0] / 2 - SMALL_DJINNI_WIDTH / 2;
            y = (FIXEDtoINT(slCos(sway) * 4)) + djinniScreen[1] - 24;
            if (tick > GASP_RISE_TICK)
            {
                twice = tick * 2;
                y     = y - twice + GASP_RISE_TICK * 2;
            }
            if (y > -SMALL_DJINNI_HEIGHT)
                draw[0](canvas,
                        SMALL_DJINNI(state),
                        x,
                        y,
                        SMALL_DJINNI_WIDTH,
                        SMALL_DJINNI_HEIGHT);
        }

        // --- 3D model layer ---
        // The model layer.
        slInitMatrix();
        ProjectionWork.centerY = 104;
        vertices               = slHeapAllocateEWRAM(1024);
        model                  = btRenderAllocateModelList(1);
        model->texture         = &texture;
        model->vertices        = vertices;
        if (mode == GASP_MODE_GASP)
        {
            // Burning skulls rise from the ground, swaying, one every 8 ticks.
            if (tick == 0)
            {
                for (i = 0; i != GASP_SEEDS; i++)
                {
                    PARTICLE *skull  = &state->particles[i];

                    skull->x         = i * DEGtoANG(180);
                    skull->y         = toFIXED(56);
                    skull->velocityX = (slRandom() & 511) + 512;
                    skull->velocityY = -((slRandom() & 127) + 612) << 7;
                    skull->variant   = -i * 8;
                }
            }
            if (tick == GASP_CRY_TICK)
                slSoundPlayStub(SE_BEAST_CRY);
            if (tick == GASP_RISE_TICK)
                EFFECT_SHOW_DAMAGE(HIT_SOUND_NONE);
            texture.logWidth  = 5;
            texture.logHeight = 5;
            model->kind       = MODEL_SHADED_ADDITIVE;
            model->mesh       = BattleEffectSmallSquareMeshReversed;
            for (i = 0; i != GASP_SKULLS; i++)
            {
                PARTICLE *skull = &state->particles[i];

                if (skull->variant >= 0)
                {
                    FIXED  size  = GASP_SKULL_SCALE;
                    Sint32 shade = -16;

                    if (skull->variant <= 6)
                        shade = skull->variant * 8 + MODEL_SHADE_INVISIBLE;
                    if (skull->variant >= GASP_SKULL_TICKS)
                    {
                        shade = (GASP_SKULL_TICKS - skull->variant) * 4;
                        if (shade < MODEL_SHADE_INVISIBLE)
                            continue;
                    }
                    model->shade   = shade;
                    texture.pixels = state->sheet + i % 2 * GASP_TEXTURE_BYTES;
                    slInitMatrix();
                    skull->y += skull->velocityY;
                    skull->x += skull->velocityX;
                    slTranslate(slSin(skull->x) * 16
                                    + INTtoFIXED(btEffectCenteredCanvasX(
                                        djinniScreen[0])),
                                skull->y,
                                0);
                    slScale(size >> 1, size, size >> 1);
                    slRotX(-DEGtoANG(90));
                    btRenderTransformVertices(
                        BattleEffectGroundSquareCorners, vertices, 4);
                    btRenderDrawModelList(model);
                }
                skull->variant++;
            }
        }
        else if (mode == GASP_MODE_LULL)
        {
            // A ring of music notes turns and spreads.
            Sint32 k;

            texture.logWidth  = 5;
            texture.logHeight = 5;
            model->kind       = MODEL_SHADED_MAX;
            model->texture    = &texture;
            model->mesh       = BattleEffectSmallSquareMeshReversed;
            model->vertices   = vertices;
            // One ring: the loop that could start another every 32 ticks runs
            // once.
            for (k = 0; k != 1; k++)
            {
                if (tick >= k * 32)
                {
                    Sint32 age   = tick - k * 32;
                    Sint32 scale = age * (toFIXED(1) / 64) + toFIXED(1) / 16;
                    Sint32 shade = 0;

                    if (age >= GASP_LULL_RING_TICKS)
                    {
                        shade = (GASP_LULL_RING_TICKS - age) * 4;
                        if (shade < MODEL_SHADE_INVISIBLE)
                            continue;
                    }
                    model->shade = shade;
                    slInitMatrix();
                    slScale(scale >> 1, scale, scale);
                    slRotZ(tick * (TRIG_TURN / 256) + TRIG_TURN * 3 / 4);
                    slRotX(tick * (TRIG_TURN / 1024) - GASP_LULL_TILT);
                    for (i = 0; i != GASP_LULL_NOTES; i++)
                    {
                        texture.pixels =
                            state->sheet + i % 3 * GASP_TEXTURE_BYTES;
                        slPushMatrix();
                        slRotZ(tick * 356 + i * (TRIG_TURN / GASP_LULL_NOTES));
                        slTranslate(0, toFIXED(116), 0);
                        slScale(scale >> 1, scale >> 1, scale >> 1);
                        btRenderTransformVertices(
                            BattleEffectGroundSquareCorners, vertices, 4);
                        slPopMatrix();
                        btRenderDrawModelList(model);
                    }
                }
            }
        }
        else if (mode == GASP_MODE_UNUSED)
        {
            // A burst of light swells at each target.
            model->shade      = 0;
            texture.logWidth  = 6;
            texture.logHeight = 6;
            model->mesh       = BattleEffectSquareMesh;
            model->kind       = MODEL_SHADED_MAX;
            texture.pixels    = state->sheet;
            for (i = 0; i != args->targetCount; i++)
            {
                SCREEN_POINT pos;

                btEffectPosProjectScaledBattler(args->targets[i], &pos);
                slInitMatrix();
                slTranslate(
                    INTtoFIXED(pos.x / 2 - 64), INTtoFIXED(pos.y - 48), 0);
                slRotX(DEGtoANG(90));
                slRotY((tick << 9) - TRIG_TURN / 16);
                slScale(tick * 2596 >> 1, tick * 2596 >> 1, tick * 2596 >> 1);
                btRenderTransformVertices(
                    BattleEffectGroundSquareCorners, vertices, 4);
                btRenderDrawModelList(model);
            }
        }
        else if (mode == GASP_MODE_SHINE)
        {
            // Rays of light turn about the Djinni as it glides; three rings
            // flare at the target as it strikes.
            if (tick < GASP_SHINE_FALL_TICK)
            {
                PARTICLE *ball;
                Sint32    twist;

                model->shade      = -16;
                texture.logWidth  = 5;
                texture.logHeight = 2;
                texture.pixels =
                    state->sheet + GASP_FAMILY_CORNER_GLOW_PICTURES;
                model->texture  = &texture;
                model->kind     = MODEL_SHADED_ADDITIVE;
                model->mesh     = GaspFamilyStreakMesh;
                model->vertices = vertices;
                if (tick == 0)
                {
                    for (i = 0; i != GASP_SEEDS; i++)
                    {
                        PARTICLE *ray = &state->particles[i];

                        ray->x        = slRandom() & TRIG_ANGLE_MASK;
                        ray->y        = (slRandom() & 255) + 128;
                        if (slRandom() & 1)
                            ray->y = -ray->y;
                        ray->variant = -i * 2;
                    }
                }
                for (i    = 0,
                    ball  = &state->particles[GASP_CENTRE],
                    twist = tick * 2;
                     i != GASP_SHINE_RAYS;
                     i++)
                {
                    PARTICLE *ray = &state->particles[i];

                    ray->variant++;
                    ray->x += ray->y * 2;
                    model->scrollV =
                        (twist + i * 7) & GASP_SHINE_RAY_SCROLL_MASK;
                    if ((Uint32)ray->variant < GASP_SHINE_RAY_TICKS)
                    {
                        slInitMatrix();
                        slTranslate(toFIXED(ball->x) - toFIXED(64),
                                    toFIXED(ball->y) - toFIXED(64),
                                    0);
                        slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1));
                        slRotZ(ray->x);
                        slScale(slSin(ray->variant * (TRIG_TURN / 96)) * 3
                                    + toFIXED(3) / 4,
                                toFIXED(2),
                                toFIXED(1));
                        btRenderTransformVertices(
                            BattleEffectTaperedBeamCorners, vertices, 4);
                        btRenderDrawModelList(model);
                    }
                }
            }
            {
                SCREEN_POINT pos;

                btEffectPosProjectBattler(args->targets[0], &pos);
                texture.logWidth  = 7;
                texture.logHeight = 7;
                texture.pixels    = cells;
                model->kind       = MODEL_SHADED_ADDITIVE;
                model->texture    = &texture;
                model->mesh       = BattleEffectLargeSquareMesh;
                model->vertices   = vertices;
                for (i = 0; i != 3; i++)
                {
                    Sint32 age = tick - i * GASP_SHINE_RING_STEP
                               - GASP_SHINE_STRIKE_TICK;

                    if (age >= 0)
                    {
                        Sint32 scale =
                            age * 3 * (toFIXED(1) / 16) + toFIXED(1) / 4;
                        Sint32 shade = 0;

                        if (age > 7)
                            shade = (8 - age) * 8;
                        model->shade = shade;
                        if (shade > MODEL_SHADE_INVISIBLE)
                        {
                            slInitMatrix();
                            slTranslate(INTtoFIXED(pos.x / 2 - 64),
                                        INTtoFIXED(pos.y - 64),
                                        0);
                            slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                            slRotZ(i * (DEGtoANG(90)) + DEGtoANG(45));
                            slRotX(-TRIG_TURN / 16);
                            slMatrixScaleUniform(scale);
                            btRenderTransformVertices(
                                BattleEffectGroundSquareCorners, vertices, 4);
                            btRenderDrawModelList(model);
                        }
                    }
                }
            }
        }
        else if (mode == GASP_MODE_MOLD)
        {
            // The Djinni's sprite, twice, shrinks onto the target.
            if ((Uint32)(tick - GASP_MOLD_SHRINK_TICK)
                <= GASP_MOLD_SHRINK_TICKS)
            {
                Sint32       age = tick - GASP_MOLD_SHRINK_TICK;
                Sint32       scale;
                SCREEN_POINT pos;

                if (age < GASP_MOLD_SLOW_FADE_TICKS)
                    state->transferValue = CANVAS_FADE_THREE_QUARTERS;
                else
                    state->transferValue = CANVAS_FADE_HALF;
                texture.logWidth  = 6;
                texture.logHeight = 6;
                model->mesh       = BattleEffectSquareMesh;
                model->kind       = MODEL_SHADED_ADDITIVE;
                texture.pixels    = state->sheet;
                btEffectPosProjectScaledBattler(args->targets[0], &pos);
                for (i = 0, scale = age * -GASP_MOLD_SHRINK + toFIXED(1);
                     i != 2;
                     scale += toFIXED(1) / 4, i++)
                {
                    if (scale > 0)
                    {
                        Sint32 shade = i * (MODEL_SHADE_INVISIBLE / 4);

                        if (shade > 0)
                            shade = 0;
                        model->shade = shade;
                        slInitMatrix();
                        slTranslate(INTtoFIXED(pos.x / 2 - 64),
                                    INTtoFIXED(pos.y - 48),
                                    0);
                        slRotX(TRIG_TURN * 3 / 4);
                        slScale(scale, scale, scale);
                        btRenderTransformVertices(
                            BattleEffectGroundSquareCorners, vertices, 4);
                        btRenderDrawModelList(model);
                    }
                }
            }
            if (tick == GASP_MOLD_SOUND_TICK)
            {
                slSoundPlayStub(SE_POWER_UP);
            }
            if (tick == GASP_MOLD_TINT_TICK)
            {
                btEffectTintBattler(
                    args->targets[0], SPRITE_COLOR_WHITE, TINT_KEEP, 0, 12);
            }
        }
        else if (mode == GASP_MODE_EMU)
        {
            // The user dashes in a trail of dust; at the blow motes burst and a
            // ring of fire swells at the target, larger for the stronger
            // variants.
            SCREEN_POINT from;
            PARTICLE    *puff;
            PARTICLE    *puffs = state->particles;

            btEffectPosProjectBattler(args->user, &from);
            if (tick == 0)
            {
                SCREEN_POINT to;
                PARTICLE    *ball = &state->particles[GASP_CENTRE];
                PARTICLE    *mote;

                btEffectPosProjectScaledBattler(args->targets[0], &to);
                ball->x = to.x;
                ball->y = to.y;
                EFFECT_FREE_PARTICLES(i, puffs, GASP_EMU_PUFFS);
                for (i = 0, mote = EXTRA_PARTICLES; i != GASP_EMU_MOTES;
                     i++, mote++)
                {
                    Sint32 speed = 511;
                    Sint32 angle;

                    speed           &= slRandom();
                    angle            = slRandom();
                    speed           += GASP_EMU_MOTE_SPEED_MIN;
                    mote->velocityX  = slSin(angle) * speed >> 6;
                    mote->velocityY  = slCos(angle) * speed >> 4;
                    if (args->variant == EFFECT_VARIANT_BASIC)
                    {
                        mote->velocityX /= 4;
                        mote->velocityY /= 4;
                    }
                    else if (args->variant == EFFECT_VARIANT_STRONGER)
                    {
                        mote->velocityX /= 2;
                        mote->velocityY /= 2;
                    }
                    mote->x       = toFIXED(to.x / 2);
                    mote->y       = INTtoFIXED(to.y + 16);
                    mote->variant = (slRandom() & 15) + 8;
                }
            }
            if (tick < GASP_EMU_BLOW_TICK)
            {
                Sint32 speed;
                Sint32 mask            = 255;

                i                      = 0;
                twice                  = tick * 2;
                puffs[twice].x         = toFIXED(from.x / 2);
                puffs[twice].y         = INTtoFIXED(from.y + 8);
                speed                  = ((slRandom() & mask) + 256) << 8;
                puffs[twice].velocityX = speed;
                if (args->side == EFFECT_SIDE_PARTY)
                    puffs[twice].velocityX = -speed;
                puffs[twice].velocityY = -((slRandom() & mask) + 256) << 4;
                puffs[twice].variant   = i;
            }
            for (i = 0; i != GASP_EMU_PUFFS; i++)
            {
                puff = &puffs[i];

                if ((Uint32)puff->variant < SMOKE_PUFF_TICKS)
                {
                    draw[0](canvas,
                            state->sheet
                                + puff->variant / 4 * PICTURE_BYTES(SMOKE_PUFF),
                            FIXED_INTEGER_PART(puff->x) - SMOKE_PUFF_WIDTH / 2,
                            FIXED_INTEGER_PART(puff->y) - SMOKE_PUFF_HEIGHT / 2,
                            SMOKE_PUFF_WIDTH,
                            SMOKE_PUFF_HEIGHT);
                    btParticleAdvanceWithGravity2D(puff, 60, -toFIXED(1) / 16);
                    puff->variant++;
                }
            }
            if (tick >= GASP_EMU_BLOW_TICK)
            {
                for (i = 0; i != GaspFamilyCounts[args->variant]; i++)
                {
                    PARTICLE *mote = &EXTRA_PARTICLES[i];

                    if (mote->variant >= 0)
                    {
                        Sint32 size = mote->variant / 4 + 3;

                        EFFECT_DRAW_MOTE(draw[0],
                                         canvas,
                                         sprites,
                                         FIXED_INTEGER_PART(mote->x),
                                         FIXED_INTEGER_PART(mote->y),
                                         size);
                        btParticleAdvanceWithGravity2D(mote, 62, 0);
                        mote->variant--;
                    }
                }
            }
            if (tick >= GASP_EMU_BLOW_TICK)
            {
                PARTICLE *ball  = &state->particles[GASP_CENTRE];
                Sint32    age   = tick - GASP_EMU_BLOW_TICK;
                Sint32    scale = age * (toFIXED(1) / 2) + toFIXED(1) / 4;
                Sint32    shade = 0;

                if (args->variant == EFFECT_VARIANT_BASIC)
                    scale /= 4;
                else if (args->variant == EFFECT_VARIANT_STRONGER)
                    scale /= 2;
                if (tick >= GASP_EMU_FADE_TICK)
                    shade = (GASP_EMU_FADE_TICK - tick) * 8;
                if (shade > MODEL_SHADE_INVISIBLE)
                {
                    model->shade      = shade;
                    texture.logWidth  = 7;
                    texture.logHeight = 7;
                    model->mesh       = BattleEffectLargeSquareMesh;
                    model->kind       = MODEL_SHADED_ADDITIVE;
                    texture.pixels    = state->sheet + GASP_FIRE_RING;
                    slInitMatrix();
                    slTranslate(INTtoFIXED(ball->x / 2 - 64),
                                INTtoFIXED(ball->y - 48),
                                0);
                    slScale(scale / 4, scale, scale / 2);
                    btRenderTransformVertices(
                        BattleEffectSquareCorners, vertices, 4);
                    btRenderDrawModelList(model);
                }
            }
            if (tick == GASP_EMU_BLOW_TICK)
            {
                EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
                state->shakeFrame = args->variant * 2 + 8;
                btMotionApplyKnockbackStub(args->targets[0], KNOCKBACK_NUDGE);
                btEffectTintBattler(
                    args->targets[0], SPRITE_COLOR_WHITE, POSE_DAMAGE, 0, 12);
            }
            btCameraShake(args->variant * 2 + 8, args->variant * 2 + 8);
        }
        else if (mode == GASP_MODE_BEAT_DANCE)
        {
            // Music notes fly up from the target as it flushes red.
            if (tick == 0)
            {
                SCREEN_POINT pos;

                btEffectPosProjectBattler(args->targets[0], &pos);
                for (i = 0; i != GASP_NOTE_SEEDS; i++)
                {
                    PARTICLE *note  = &state->particles[i];
                    Sint32    speed = 255;
                    Sint32    angle;

                    speed &= slRandom();
                    angle  = (slRandom() & (DEGtoANG(180) - 1)) + DEGtoANG(90);
                    speed += GASP_NOTE_SPEED_MIN;
                    note->velocityX = slSin(angle) * speed >> 7;
                    note->velocityY = slCos(angle) * speed >> 6;
                    note->velocityZ = toFIXED(1) / 64;
                    SET_POSITION(note,
                                 toFIXED(pos.x / 2),
                                 INTtoFIXED(pos.y - (slRandom() & 31) + 16),
                                 slRandom());
                }
                slSoundPlayStub(SE_POWER_UP);
                state->shakeFrame = 16;
                btEffectTintBattler(
                    args->targets[0], SPRITE_COLOR_RED_TINT, TINT_KEEP, 0, 32);
            }
            texture.logWidth  = 5;
            texture.logHeight = 5;
            model->kind       = MODEL_SHADED_MAX;
            model->texture    = &texture;
            model->mesh       = BattleEffectSmallSquareMeshReversed;
            model->vertices   = vertices;
            for (i = 0; i != GASP_NOTES; i++)
            {
                PARTICLE *note = &state->particles[i];

                if (tick >= i * 2)
                {
                    Sint32 age   = tick - i * 2;
                    Sint32 shade = 0;

                    if (age >= GASP_NOTE_TICKS)
                    {
                        shade = (GASP_NOTE_TICKS - age) * 4;
                        if (shade < MODEL_SHADE_INVISIBLE)
                            continue;
                    }
                    model->shade   = shade;
                    texture.pixels = state->sheet + i % 3 * GASP_TEXTURE_BYTES;
                    PLACE_PARTICLE(note);
                    slMatrixScaleUniform(toFIXED(1) / 2);
                    btRenderTransformVertices(
                        BattleEffectSquareCorners, vertices, 4);
                    btRenderDrawModelList(model);
                    btParticleAdvanceWithGravity3D(note, 60, 0);
                }
            }
            btCameraShake(8, 8);
        }
        else if (mode == GASP_MODE_CLARION_CRY)
        {
            // Music notes fly up from the user.
            if (tick == 0)
            {
                SCREEN_POINT pos;

                btEffectPosProjectBattler(args->user, &pos);
                for (i = 0; i != GASP_NOTE_SEEDS; i++)
                {
                    PARTICLE *note  = &state->particles[i];
                    Sint32    speed = 255;
                    Sint32    angle;

                    speed &= slRandom();
                    angle  = (slRandom() & (DEGtoANG(180) - 1)) + DEGtoANG(90);
                    speed += GASP_NOTE_SPEED_MIN;
                    note->velocityX = slSin(angle) * speed >> 6;
                    note->velocityY = slCos(angle) * speed >> 6;
                    note->velocityZ = toFIXED(1) / 64;
                    SET_POSITION(note,
                                 toFIXED(pos.x / 2),
                                 toFIXED(pos.y - (slRandom() & 31) - 16),
                                 slRandom());
                }
                slSoundPlayStub(SE_BIRD_CALL);
            }
            texture.logWidth  = 5;
            texture.logHeight = 5;
            model->kind       = MODEL_SHADED_MAX;
            model->texture    = &texture;
            model->mesh       = BattleEffectSmallSquareMeshReversed;
            model->vertices   = vertices;
            for (i = 0; i != GASP_NOTES; i++)
            {
                PARTICLE *note = &state->particles[i];

                if (tick >= i * 2)
                {
                    Sint32 age   = tick - i * 2;
                    Sint32 shade = 0;

                    if (age >= GASP_NOTE_TICKS)
                    {
                        shade = (GASP_NOTE_TICKS - age) * 4;
                        if (shade < MODEL_SHADE_INVISIBLE)
                            continue;
                    }
                    model->shade   = shade;
                    texture.pixels = state->sheet + i % 3 * GASP_TEXTURE_BYTES;
                    PLACE_PARTICLE(note);
                    slMatrixScaleUniform(toFIXED(1) / 2);
                    btRenderTransformVertices(
                        BattleEffectSquareCorners, vertices, 4);
                    btRenderDrawModelList(model);
                    btParticleAdvanceWithGravity3D(note, 60, 0);
                }
            }
        }
        else if (mode == GASP_MODE_CALL_DULLAHAN)
        {
            // The user raises its arm, four bolts swing out from it onto the
            // target, and sparks burst and bounce there.
            SCREEN_POINT pos;

            if (tick == 0)
            {
                void *user = btObjectGetStub(args->user)->object;

                // Another pose first, so that the leap starts over, held on its
                // first picture until GASP_DULLAHAN_LEAP_TICK.
                fdActorSelectAnimationStub(user, POSE_STILL);
                fdActorSelectAnimationStub(user, POSE_LEAP);
                fdActorSetAnimationSpeedStub(user, 0);
                slSoundPlayStub(SE_POWER_UP);
            }
            if (tick == GASP_DULLAHAN_LEAP_TICK)
                fdActorSetAnimationSpeedStub(
                    btObjectGetStub(args->user)->object, ANIM_STEP_NORMAL);
            if (tick == GASP_DULLAHAN_SWING_TICK)
                slSoundPlayStub(SE_POWER_UP);
            if (tick == GASP_DULLAHAN_STRIKE_TICK)
            {
                EFFECT_SHOW_DAMAGE(SE_CLATTER);
                state->shakeFrame = 8;
                EFFECT_STRIKE_TARGET(args, 0, 12, KNOCKBACK_HURL);
                slWordsFillEntry(canvas,
                                 CANVAS_BYTES,
                                 CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
            }
            if (tick >= GASP_DULLAHAN_SPARKS_TICK)
            {
                PARTICLE *newSpark;
                PARTICLE *spark;

                if (tick == GASP_DULLAHAN_SPARKS_TICK)
                {
                    btEffectPosProjectScaledBattler(args->targets[0], &pos);
                    for (newSpark = EXTRA_PARTICLES, i = 0;
                         i != GASP_DULLAHAN_SPARKS;
                         i++, newSpark++)
                    {
                        Sint32 speed = 511;
                        Sint32 angle;

                        speed               &= slRandom();
                        angle                = slRandom();
                        speed               += GASP_DULLAHAN_SPARK_SPEED_MIN;
                        newSpark->velocityX  = slSin(angle) * speed >> 7;
                        newSpark->velocityY  = slCos(angle) * speed >> 6;
                        newSpark->x =
                            INTtoFIXED(pos.x / 2) + newSpark->velocityX * 2;
                        newSpark->y =
                            INTtoFIXED(pos.y + 16) + newSpark->velocityY * 2;
                        newSpark->variant = (slRandom() & 15) + 16;
                    }
                }
                for (spark = EXTRA_PARTICLES, i = 0;
                     i != GASP_DULLAHAN_SPARKS_DRAWN;
                     i++, spark++)
                {
                    if (spark->variant >= 0)
                    {
                        Sint32 j;

                        // Each spark moves four steps a tick, drawn at each
                        // step.
                        for (j = 0; j != 4; j++)
                        {
                            Sint32 size = spark->variant / 8 + 1;

                            EFFECT_DRAW_MOTE(draw[0],
                                             canvas,
                                             sprites,
                                             FIXED_INTEGER_PART(spark->x),
                                             FIXED_INTEGER_PART(spark->y),
                                             size);
                            btParticleAdvanceWithGravity2D(
                                spark, 63, toFIXED(1) / 32);
                            if (spark->y > toFIXED(104))
                            {
                                spark->y         = toFIXED(104);
                                spark->velocityY = -spark->velocityY / 2;
                            }
                        }
                        spark->variant--;
                    }
                }
            }
            btEffectPosProjectScaledBattler(args->user, &pos);
            texture.logWidth  = 5;
            texture.logHeight = 7;
            model->kind       = MODEL_SHADED_ADDITIVE;
            model->texture    = &texture;
            model->mesh       = BattleEffectColumnMesh;
            model->vertices   = vertices;
            slInitMatrix();
            slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1));
            if (args->side == EFFECT_SIDE_ENEMIES)
                slTranslate(INTtoFIXED(pos.x - 136), INTtoFIXED(pos.y - 48), 0);
            else
                slTranslate(INTtoFIXED(pos.x - 108), INTtoFIXED(pos.y - 56), 0);
            for (i = 0; i != 4; i++)
            {
                Sint32 scale;

                slPushMatrix();
                texture.pixels =
                    state->sheet + (slRandom() & 3) * GASP_BOLT_PICTURE_BYTES;
                texture.logWidth  = 5;
                texture.logHeight = 7;
                if (tick >= GASP_DULLAHAN_GROW_TICKS)
                {
                    Sint32 reach =
                        tick * 16 - i * 2 - GASP_DULLAHAN_SWING_TICK * 16;
                    Sint32 angle;

                    if (reach < 0)
                        continue;
                    if (reach > GASP_DULLAHAN_REACH)
                        reach = GASP_DULLAHAN_REACH;
                    if (args->side == EFFECT_SIDE_ENEMIES)
                        slTranslate(reach * 3 * (toFIXED(1) / 8),
                                    reach * 7 * (toFIXED(1) / 32),
                                    0);
                    else
                        slTranslate(-(reach * 3 * (toFIXED(1) / 8)),
                                    reach * 7 * (toFIXED(1) / 32),
                                    0);
                    angle = reach * GASP_DULLAHAN_SWING / GASP_DULLAHAN_REACH
                          + TRIG_TURN * 3 / 8;
                    if (args->side == EFFECT_SIDE_ENEMIES)
                        angle = -angle;
                    slRotZ(angle);
                }
                else
                {
                    if (i != 0)
                        continue;
                    slRotZ(args->side == EFFECT_SIDE_ENEMIES
                               ? -TRIG_TURN * 3 / 8
                               : TRIG_TURN * 3 / 8);
                }
                model->shade = -i * 8;
                if (tick < GASP_DULLAHAN_GROW_TICKS)
                    scale = tick * (toFIXED(1) / GASP_DULLAHAN_GROW_TICKS);
                else if (tick >= GASP_DULLAHAN_SHRINK_TICK)
                    scale = toFIXED(4) - tick * 3 * (toFIXED(1) / 32);
                else
                    scale = toFIXED(1);
                if (scale > 0)
                {
                    slScale(scale * 6, scale * 2, toFIXED(1));
                    btRenderTransformVertices(
                        BattleEffectLongBeamCorners, vertices, 4);
                    btRenderDrawModelList(model);
                    slPopMatrix();
                }
            }
            btCameraShake(8, 8);
        }
        else if (mode == GASP_MODE_DEMON_EYE)
        {
            // Two eyes of light open and close at the user, and the targets
            // flash.
            SCREEN_POINT pos;

            state->transferValue = CANVAS_FADE_HALF;
            texture.logWidth     = 7;
            texture.logHeight    = 7;
            model->mesh          = BattleEffectLargeSquareMesh;
            model->kind          = MODEL_SHADED_MAX;
            EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_CLEAR, 0);
            texture.pixels = state->sheet;
            btEffectPosProjectScaledBattler(args->user, &pos);
            if (tick < GASP_DEMON_EYE_TICKS)
            {
                for (i = 0; i != 2; i++)
                {
                    Sint32 scale = slSin(tick * (TRIG_TURN / 32)) * 5;

                    if (scale > 0)
                    {
                        model->shade = 0;
                        slInitMatrix();
                        slTranslate(INTtoFIXED(pos.x / 2 + i * 16 - 72),
                                    INTtoFIXED(pos.y - 64),
                                    0);
                        slScale(scale / 2, scale, scale / 2);
                        slRotZ(DEGtoANG(45));
                        btRenderTransformVertices(
                            BattleEffectSquareCorners, vertices, 4);
                        btRenderDrawModelList(model);
                    }
                }
            }
            if (tick == GASP_DEMON_EYE_FLASH_TICK)
            {
                slSoundPlayStub(SE_POWER_UP);
                state->shakeFrame = 8;
                slWordsFillEntry(canvas,
                                 CANVAS_BYTES,
                                 CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
                for (i = 0; i != args->targetCount; i++)
                    btEffectTintBattler(args->targets[i],
                                        SPRITE_COLOR_WHITE,
                                        POSE_DAMAGE,
                                        i,
                                        7);
            }
            btCameraShake(8, 8);
        }
        else if (mode == GASP_MODE_CAGE)
        {
            // Eight turning rings make a cage around the target, then close on
            // it.
            SCREEN_POINT pos;
            Sint32       shade;

            if (tick == 0)
                slSoundPlayStub(SE_LAUNCH);
            btEffectPosProjectBattler(args->targets[0], &pos);
            shade = tick * 4 + MODEL_SHADE_INVISIBLE;
            if (shade >= -16)
                shade = -16;
            model->shade      = shade;
            model->texture    = &texture;
            model->vertices   = vertices;
            model->kind       = MODEL_SHADED_MAX;
            model->mesh       = BattleEffectCylinderMesh;
            texture.pixels    = state->sheet;
            texture.logWidth  = 7;
            texture.logHeight = 4;
            if (tick == GASP_CAGE_DAMAGE_TICK)
            {
                state->shakeFrame = 8;
                EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
            }
            for (i = 0; i != GASP_CAGE_RINGS; i++)
            {
                Sint32 scale = toFIXED(2);
                Sint32 start = i * 2 + GASP_CAGE_CLOSE_TICK;

                if (tick >= start)
                    scale = toFIXED(2) - (tick - start) * (toFIXED(1) / 8);
                if (scale > toFIXED(1) / 2)
                {
                    model->scrollU = ((tick + i * 5) & 7) << 4;
                    slInitMatrix();
                    slTranslate(INTtoFIXED(btEffectCenteredViewX(pos.x)),
                                toFIXED(8),
                                0);
                    slScale(scale >> 1, scale, toFIXED(1));
                    slRotX(i * DEGtoANG(45) + GASP_CAGE_TILT);
                    slRotY(tick * (TRIG_TURN / 128));
                    slRotZ((tick + i * 16) * (TRIG_TURN / 128));
                    slScale(toFIXED(1), toFIXED(1) / 2, toFIXED(1));
                    btRenderTransformVertices(
                        BattleEffectCylinderCorners, vertices, 32);
                    btRenderDrawModelList(model);
                }
            }
        }
        else if (mode == GASP_MODE_ELEMENT_SWAP)
        {
            // A ring shrinks onto the user and a glow turns there while motes
            // close in, and the colours step through Mercury's, Mars's and
            // Jupiter's.
            SCREEN_POINT pos;
            Sint32       j;

            texture.logWidth  = 7;
            texture.logHeight = 7;
            texture.pixels    = cells;
            model->mesh       = BattleEffectLargeSquareMesh;
            model->kind       = MODEL_SHADED_MAX;
            btEffectPosProjectScaledBattler(args->user, &pos);
            slInitMatrix();
            slTranslate(INTtoFIXED(pos.x / 2 - 64), INTtoFIXED(pos.y - 48), 0);
            if (tick < GASP_SWAP_RING_TICKS)
            {
                Sint32 scale =
                    toFIXED(3) - tick * 3 * (toFIXED(1) / GASP_SWAP_RING_TICKS);

                model->shade = 0;
                slScale(scale >> 1, scale, scale >> 1);
                btRenderTransformVertices(
                    BattleEffectSquareCorners, vertices, 4);
                btRenderDrawModelList(model);
            }
            slInitMatrix();
            slTranslate(INTtoFIXED(pos.x / 2 - 64), INTtoFIXED(pos.y - 48), 0);
            if ((Uint32)(tick - GASP_GLOW_START) < GASP_GLOW_TICKS)
            {
                Sint32 scale =
                    slSin(tick * (TRIG_TURN / 64) - TRIG_TURN * 3 / 16) * 3;

                texture.pixels = state->sheet;
                slScale(scale / 2, scale, scale / 2);
                slRotZ((tick << 9) + DEGtoANG(45));
                btRenderTransformVertices(
                    BattleEffectSquareCorners, vertices, 4);
                btRenderDrawModelList(model);
            }
            // A mote's x is its distance from the user in sixteenths of a
            // pixel, 48 to 142 pixels at first, closing in over 48 steps, three
            // a tick; its y is its angle.
            if (tick == 0)
            {
                for (i = 0; i != ARRAY_COUNT(state->particles); i++)
                {
                    PARTICLE *mote = &state->particles[i];

                    slRandom();
                    mote->x         = 768 + i * 24;
                    mote->velocityX = -mote->x / 48;
                    mote->y         = slRandom();
                }
                LOAD_BG_PALETTE(RESOURCE_BLAST_SHEET);
            }
            if (tick < GASP_SWAP_RING_TICKS)
            {
                for (i = 0; i != ARRAY_COUNT(state->particles); i++)
                {
                    PARTICLE *mote = &state->particles[i];

                    for (j = 0; j != 3; j++)
                    {
                        Sint32 x = (FIXEDtoINT(slSin(mote->y) * mote->x)
                                    >> (GASP_SWAP_MOTE_SHIFT + 1))
                                 + pos.x / 2;
                        Sint32 y = (FIXEDtoINT(mote->x * slCos(mote->y))
                                    >> GASP_SWAP_MOTE_SHIFT)
                                 + 60;
                        Sint32 size = 4;

                        EFFECT_DRAW_MOTE(draw[0], canvas, sprites, x, y, size);
                        mote->x += mote->velocityX;
                    }
                }
            }
            // Three steps a tick towards each Djinni's colours in turn.
            for (i = 0; i != 3; i++)
            {
                if (tick >= GASP_SWAP_COLORS_START)
                {
                    if (tick < GASP_SWAP_COLORS_START + GASP_SWAP_COLOR_TICKS)
                        btEffectStepPaletteToResource(
                            RESOURCE_MERCURY_DJINN_SHEET);
                    else if (tick < GASP_SWAP_COLORS_START
                                        + GASP_SWAP_COLOR_TICKS * 2)
                        btEffectStepPaletteToResource(
                            RESOURCE_MARS_DJINN_SHEET);
                    else
                        btEffectStepPaletteToResource(
                            RESOURCE_JUPITER_DJINN_SHEET);
                }
            }
            if (tick == GASP_GLOW_TINT_TICK)
            {
                slSoundPlayStub(SE_POWER_UP);
                btEffectTintBattler(
                    args->targets[0], SPRITE_COLOR_WHITE, TINT_KEEP, 0, 30);
            }
            if (tick == GASP_GLOW_DAMAGE_TICK)
                EFFECT_SHOW_DAMAGE(HIT_SOUND_NONE);
        }
        else if (mode == GASP_MODE_PSY_BOOST)
        {
            // Two rings shrink onto the user and a glow turns there, in grey.
            SCREEN_POINT pos;

            texture.logWidth  = 7;
            texture.logHeight = 7;
            texture.pixels    = cells;
            model->mesh       = BattleEffectLargeSquareMesh;
            model->kind       = MODEL_SHADED_MAX;
            btEffectPosProjectScaledBattler(args->user, &pos);
            for (i = 0; i != 2; i++)
            {
                Sint32 age = tick - i * 8;

                slInitMatrix();
                slTranslate(
                    INTtoFIXED(pos.x / 2 - 64), INTtoFIXED(pos.y - 48), 0);
                if ((Uint32)age < GASP_PSY_BOOST_RING_TICKS)
                {
                    Sint32 scale = toFIXED(4) - age * (toFIXED(1) / 4);
                    Sint32 shade = 0;

                    if (age <= 7)
                        shade = age * 8 + MODEL_SHADE_INVISIBLE;
                    model->shade = shade;
                    slScale(scale / 2, scale, scale / 2);
                    slRotZ(i * (DEGtoANG(90)) + DEGtoANG(45));
                    slRotX(-TRIG_TURN / 16);
                    btRenderTransformVertices(
                        BattleEffectGroundSquareCorners, vertices, 4);
                    btRenderDrawModelList(model);
                }
            }
            slInitMatrix();
            slTranslate(INTtoFIXED(pos.x / 2 - 64), INTtoFIXED(pos.y - 48), 0);
            if ((Uint32)(tick - GASP_GLOW_START) < GASP_GLOW_TICKS)
            {
                Sint32 scale =
                    slSin(tick * (TRIG_TURN / 64) - TRIG_TURN * 3 / 16) * 2;

                texture.pixels = state->sheet;
                slScale(scale / 2, scale, scale / 2);
                slRotZ((tick << 9) + DEGtoANG(45));
                btRenderTransformVertices(
                    BattleEffectSquareCorners, vertices, 4);
                btRenderDrawModelList(model);
            }
            if (tick == 0)
                btGraphicsLoadGreyRamp();
            if (tick == GASP_GLOW_TINT_TICK)
            {
                slSoundPlayStub(SE_POWER_UP);
                btEffectTintBattler(
                    args->targets[0], SPRITE_COLOR_WHITE, TINT_KEEP, 0, 30);
            }
            if (tick == GASP_GLOW_DAMAGE_TICK)
                EFFECT_SHOW_DAMAGE(HIT_SOUND_NONE);
        }
        else
        {
            // Reflux, Counter-rush and Djinn Counter: a swirl grows and turns,
            // at the target or at the user.
            Sint32 scale;

            model->shade      = 0;
            texture.logWidth  = 6;
            texture.logHeight = 6;
            model->mesh       = BattleEffectSquareMesh;
            model->kind       = MODEL_SHADED_ADDITIVE;
            texture.pixels    = state->sheet;
            if (mode == GASP_MODE_REFLUX || mode == GASP_MODE_COUNTER_RUSH)
            {
                if (tick < GASP_SWIRL_GROW_TICKS)
                    scale = tick * GASP_SWIRL_GROWTH;
                else if (tick >= GASP_SWIRL_SHRINK_TICK)
                    scale = GASP_SWIRL_SCALE
                          + GASP_SWIRL_SHRINK_TICK * GASP_SWIRL_SHRINK
                          - tick * GASP_SWIRL_SHRINK;
                else
                    scale = GASP_SWIRL_SCALE;
            }
            else
            {
                if (tick < GASP_SWIRL_GROW_TICKS)
                    scale = tick * GASP_SWIRL_GROWTH;
                else if (tick >= GASP_COUNTER_SHRINK_TICK)
                    scale = GASP_SWIRL_SCALE
                          + GASP_COUNTER_SHRINK_TICK * GASP_SWIRL_SHRINK
                          - tick * GASP_SWIRL_SHRINK;
                else
                    scale = GASP_SWIRL_SCALE;
            }
            if (scale > 0)
            {
                SCREEN_POINT pos;

                if (mode == GASP_MODE_REFLUX || mode == GASP_MODE_COUNTER_RUSH)
                    btEffectPosProjectScaledBattler(args->targets[0], &pos);
                else
                    btEffectPosProjectScaledBattler(args->user, &pos);
                slInitMatrix();
                slTranslate(
                    INTtoFIXED(pos.x / 2 - 64), INTtoFIXED(pos.y - 48), 0);
                slRotX(DEGtoANG(90));
                slScale(scale / 3, scale, scale);
                if (mode == GASP_MODE_REFLUX)
                    slRotY(-tick * (TRIG_TURN / 64));
                else
                    slRotY(tick * (TRIG_TURN / 64));
                btRenderTransformVertices(
                    BattleEffectGroundSquareCorners, vertices, 4);
                btRenderDrawModelList(model);
            }
        }
        slHeapRelease(model);
        slHeapRelease(vertices);
        ProjectionWork.centerX = BATTLE_PROJECTION_CENTER_X;
        ProjectionWork.centerY = BATTLE_PROJECTION_CENTER_Y;
        btEffectCountDownBattlerTints();
        if (mode == GASP_MODE_UNUSED)
            WAIT_TRANSFER(state)
            {
            }
        EFFECT_PRESENT_CANVAS(state);
    }
    slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
    if (mode == GASP_MODE_GASP || mode == GASP_MODE_LULL)
        slCloseEvent(btEffectArmBg2AffineHBlankDMA);
    slCloseEvent(btEffectTransferCanvas);
    btEffectEndCanvasLayer();
}
