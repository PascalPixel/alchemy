// The mirrored wall of Spasm, Berserk, Recovery and Sack.

#include "../battle_effect_internal.h"
#include "../effect_canvas.h"
#include "../effect_models.h"

// The mirrored wall's modes (btEffectRunMirroredWall), each named for the
// effect that plays it.
typedef enum MIRRORED_WALL_MODE
{
    MIRRORED_WALL_SPASM,    // actual size, a gentle shake for 32 ticks
    MIRRORED_WALL_BERSERK,  // A ninth wider than Spasm's, a hard shake for 8
                            // ticks
    MIRRORED_WALL_RECOVERY, // A ninth wider than Spasm's, no shake, in the
                            // Fireball colours
    MIRRORED_WALL_SACK
} MIRRORED_WALL_MODE;

void btEffectRunMirroredWall(BATTLE_EFFECT_PARM *effect, Sint32 mode);

// The mirrored wall: its scale by mode and its bursts' shades.
extern const Sint32 MirroredWallScales[];
extern const Sint32 MirroredWallShades[];

// Abilities: Spasm.
void                btEffectRunSpasm(BATTLE_EFFECT_PARM *args)
{
    btEffectRunMirroredWall(args, MIRRORED_WALL_SPASM);
}

// Abilities: Berserk.
void btEffectRunBerserk(BATTLE_EFFECT_PARM *args)
{
    btEffectRunMirroredWall(args, MIRRORED_WALL_BERSERK);
}

// Abilities: Recovery.
void btEffectRunRecovery(BATTLE_EFFECT_PARM *args)
{
    btEffectRunMirroredWall(args, MIRRORED_WALL_RECOVERY);
}

// Abilities: Sack.
void btEffectRunSack(BATTLE_EFFECT_PARM *args)
{
    btEffectRunMirroredWall(args, MIRRORED_WALL_SACK);
}

#define MIRRORED_WALL_TICKS      48 // ticks of the wall
#define MIRRORED_WALL_DRAW_TICKS 28 // ticks the wall's pictures are drawn

// The wall's three 64x64 pictures, each a half wall and its mirror image, built
// at the start of the sprite sheet; EarthWallSheet decodes behind them, at
// PICTURE_OFFSET.
#define PICTURE_SLOT_SIZE        4096
#define PICTURE_OFFSET           16384

// EarthWallSheet's three half walls of flame, each taller than the last
// (earth_wall_11.png, earth_wall_12.png and earth_wall_13.png): where each
// begins in the decoded sprite sheet, and its size. The Broken Seal's mirrored
// wall draws the same three pictures.
#define EARTH_WALL_LOW           2702
#define EARTH_WALL_LOW_WIDTH     17
#define EARTH_WALL_LOW_HEIGHT    49
#define EARTH_WALL_MIDDLE        3535
#define EARTH_WALL_MIDDLE_WIDTH  19
#define EARTH_WALL_MIDDLE_HEIGHT 55
#define EARTH_WALL_HIGH          4580
#define EARTH_WALL_HIGH_WIDTH    20
#define EARTH_WALL_HIGH_HEIGHT   64

// Copies half wall `half` into the bottom middle of a 64x64 picture, once as it
// is and once mirrored, so the picture is a whole wall.
#define MIRROR_HALF(picture, half)                                             \
    for (y = 0; y != half##_HEIGHT; y++)                                       \
    {                                                                          \
        for (x = 0; x != half##_WIDTH; x++)                                    \
        {                                                                      \
            state->sheet[(picture) * PICTURE_SLOT_SIZE                         \
                         + (y + 64 - half##_HEIGHT) * 64 + 32 - half##_WIDTH   \
                         + x] =                                                \
                state->sheet[PICTURE_OFFSET + half + y * half##_WIDTH + x];    \
            state->sheet[(picture) * PICTURE_SLOT_SIZE                         \
                         + (y + 64 - half##_HEIGHT) * 64 + 31 + half##_WIDTH   \
                         - x] =                                                \
                state->sheet[PICTURE_OFFSET + half + y * half##_WIDTH + x];    \
        }                                                                      \
    }

// Raises a mirrored wall at the first target's feet while the target glows.
void btEffectRunMirroredWall(BATTLE_EFFECT_PARM *args, Sint32 mode)
{
    BATTLE_EFFECT_STATE *state = RamHeapSlots->battleEffect;
    MODEL_TEXTURE        texture;
    SCREEN_POINT         target;
    RENDER_MODEL        *quad;
    void                *vertices;
    Sint32               tick;
    Sint32               picture;
    Sint32               y;
    Sint32               x;

    // Build the three pictures from their halves.
    btEffectStartCanvasLayer(0);
    btResourceLoadAndDecompress(
        RESOURCE_EARTH_WALL_SHEET, state->sheet + PICTURE_OFFSET, 1, 1);
    slWordsClear(state->sheet, PICTURE_OFFSET);
    MIRROR_HALF(0, EARTH_WALL_LOW);
    MIRROR_HALF(1, EARTH_WALL_MIDDLE);
    MIRROR_HALF(2, EARTH_WALL_HIGH);
    if (mode == MIRRORED_WALL_SACK)
        slWordsCopy((void *)BG_PLTT,
                    slResourceGetTableEntry(RESOURCE_ORANGE_PALETTE_B),
                    SHEET_PALETTE_BYTES);
    else if (mode == MIRRORED_WALL_RECOVERY)
        slWordsCopy((void *)BG_PLTT,
                    slResourceGetTableEntry(RESOURCE_FIREBALL_SHEET),
                    SHEET_PALETTE_BYTES);
    else
        slWordsCopy((void *)BG_PLTT,
                    slResourceGetTableEntry(RESOURCE_MARS_DJINN_SHEET),
                    SHEET_PALETTE_BYTES);

    // Centre the canvas on the target.
    btEffectPosProjectBattler(args->targets[0], &target);
    REG_BG2PA = Q_8_8(1);
    REG_BG2X  = (CANVAS_SIZE / 2 - target.x) << 8;
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);
    if (mode == MIRRORED_WALL_RECOVERY)
    {
        state->shakeFrame = 0;
        slSoundPlayStub(SE_POWER_UP);
    }
    else if (mode == MIRRORED_WALL_BERSERK || mode == MIRRORED_WALL_SACK)
    {
        state->shakeFrame = 8;
        slSoundPlayStub(SE_POWER_UP);
    }
    else
    {
        state->shakeFrame = 32;
    }

    for (tick = 0; tick != MIRRORED_WALL_TICKS; tick++)
    {
        if (tick == 0)
        {
            if (mode == MIRRORED_WALL_RECOVERY)
                btEffectTintBattler(
                    args->targets[0], SPRITE_COLOR_WHITE, TINT_KEEP, 0, 32);
            else
                btEffectTintBattler(
                    args->targets[0], SPRITE_COLOR_RED_TINT, TINT_KEEP, 0, 32);
        }
        if (tick == 24)
            EFFECT_SHOW_DAMAGE(0);
        if (tick == 8 && mode == MIRRORED_WALL_SPASM)
            slSoundPlayStub(SE_RECOVERY);

        // Pictures 0, 1 and 2 four ticks each, then 1 and 2 by turns.
        if (tick < 32)
        {
            picture = tick / 4;
            if (picture > 2)
                picture = (picture & 1) + 1;
            if (tick < MIRRORED_WALL_DRAW_TICKS)
            {
                vertices          = slHeapAllocateEWRAM(32);
                quad              = btRenderAllocateModelList(1);
                texture.logWidth  = 6;
                texture.logHeight = 6;
                texture.pixels    = state->sheet + picture * PICTURE_SLOT_SIZE;
                quad->kind        = MODEL_SHADED_MAX;
                quad->mesh        = BattleEffectSquareMesh;
                quad->texture     = &texture;
                quad->shade       = MirroredWallShades[mode];
                quad->vertices    = vertices;
                slInitMatrix();
                slTranslate(0, INTtoFIXED(target.y - 58), 0);
                slMatrixScaleUniform(MirroredWallScales[mode] << 1);
                btRenderTransformVertices(
                    BattleEffectStandingSquareCorners, vertices, 4);
                btRenderDrawModelList(quad);
                slHeapRelease(quad);
                slHeapRelease(vertices);
            }
        }

        if (mode == MIRRORED_WALL_SPASM)
            btCameraShake(4, 4);
        else
            btCameraShake(16, 16);
        EFFECT_END_TICK(state);
    }

    slCloseEvent(btEffectTransferCanvas);
    slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
    btEffectEndCanvasLayer();
}
