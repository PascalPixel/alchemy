// Lobbed shells (Mad Spatter, Mud, Decompose, Bone Chiller, Sticky Goo, Poison
// Ink, Sticky Poison, Rotten Blood, Rising Venom, Formic Acid).

#include "../battle_effect_internal.h"

// The lobbed shells' styles (btEffectRunLobbedShells), each named for the
// effect that plays it, and its row of LobbedShellsStyles.
typedef enum LOBBED_SHELLS_MODE
{
    LOBBED_SHELLS_BONE_CHILLER,  // blue, bursting into smoke
    LOBBED_SHELLS_STICKY_GOO,    // the spider web's colours, smoke
    LOBBED_SHELLS_STICKY_POISON, // lime, smoke
    LOBBED_SHELLS_ROTTEN_BLOOD,  // green, shards
    LOBBED_SHELLS_MAD_SPATTER,   // gold, shards
    LOBBED_SHELLS_DECOMPOSE,     // green, smoke
    LOBBED_SHELLS_POISON_INK,    // Mars Djinn colours, smoke
    LOBBED_SHELLS_MUD,           // gold, four to a target, shards
    LOBBED_SHELLS_RISING_VENOM,  // lime and glowing, smoke
    LOBBED_SHELLS_FORMIC_ACID    // pink, smoke
} LOBBED_SHELLS_MODE;

// Gold shells arc from the user onto each target in turn and burst into shards.

// Abilities: Mad Spatter.
void btEffectRunMadSpatter(BATTLE_EFFECT_PARM *args)
{
    btEffectRunLobbedShells(args, LOBBED_SHELLS_MAD_SPATTER);
}

// A Venus Djinni appears, then four gold shells arc onto each target and burst
// into shards.
//
// Abilities: Mud.
void btEffectRunMud(BATTLE_EFFECT_PARM *args)
{
    btEffectRunLobbedShells(args, LOBBED_SHELLS_MUD);
}

// Green shells arc from the user onto each target in turn and burst into smoke,
// then Dull's effect plays.
//
// Abilities: Decompose.
void btEffectRunDecompose(BATTLE_EFFECT_PARM *args)
{
    btEffectRunLobbedShells(args, LOBBED_SHELLS_DECOMPOSE);
}

// Blue shells arc from the user onto each target in turn and burst into smoke.
//
// Abilities: Bone Chiller.
void btEffectRunBoneChiller(BATTLE_EFFECT_PARM *args)
{
    btEffectRunLobbedShells(args, LOBBED_SHELLS_BONE_CHILLER);
}

// Shells in the spider web's colours arc from the user onto each target in turn
// and burst into smoke.
//
// Abilities: Sticky Goo.
void btEffectRunStickyGoo(BATTLE_EFFECT_PARM *args)
{
    btEffectRunLobbedShells(args, LOBBED_SHELLS_STICKY_GOO);
}

// Shells in Mars Djinn colours arc from the user onto each target in turn and
// burst into smoke.
//
// Abilities: Poison Ink.
void btEffectRunPoisonInk(BATTLE_EFFECT_PARM *args)
{
    btEffectRunLobbedShells(args, LOBBED_SHELLS_POISON_INK);
}

// Lime shells arc from the user onto each target in turn and burst into smoke.
//
// Abilities: Sticky Poison.
void btEffectRunStickyPoison(BATTLE_EFFECT_PARM *args)
{
    btEffectRunLobbedShells(args, LOBBED_SHELLS_STICKY_POISON);
}

// Green shells arc from the user onto each target in turn and burst into
// shards, then Impair's effect plays.
//
// Abilities: Rotten Blood.
void btEffectRunRottenBlood(BATTLE_EFFECT_PARM *args)
{
    btEffectRunLobbedShells(args, LOBBED_SHELLS_ROTTEN_BLOOD);
}

// Glowing lime shells arc from the user onto each target in turn and burst into
// smoke.
//
// Abilities: Rising Venom.
void btEffectRunRisingVenom(BATTLE_EFFECT_PARM *args)
{
    btEffectRunLobbedShells(args, LOBBED_SHELLS_RISING_VENOM);
}

// Pink shells arc from the user onto each target in turn and burst into smoke.
//
// Abilities: Formic Acid.
void btEffectRunFormicAcid(BATTLE_EFFECT_PARM *args)
{
    btEffectRunLobbedShells(args, LOBBED_SHELLS_FORMIC_ACID);
}

// The bursts, after the shells in PARTICLES: LOBBED_SHELLS_PIECE_SLOTS for each
// shell, LOBBED_SHELLS_TARGET_SHELLS shells' worth for each target.
#define LOBBED_SHELLS_BURSTS        (PARTICLES + 256)
#define LOBBED_SHELLS_PIECE_SLOTS   8
// Mud's shells for each target.
#define LOBBED_SHELLS_TARGET_SHELLS 4
// Piece `n` of the burst of target `target`'s shell `shell`.
#define LOBBED_SHELLS_PIECE(target, shell, n)                                  \
    LOBBED_SHELLS_BURSTS[((target) * LOBBED_SHELLS_TARGET_SHELLS + (shell))    \
                             * LOBBED_SHELLS_PIECE_SLOTS                       \
                         + (n)]
// Particles reserved for each target.
#define LOBBED_SHELLS_SLOTS          16
// Burst particles after the shells.
#define LOBBED_SHELLS_BURST_SLOTS    256
// The smoke pictures in the sprite sheet.
#define LOBBED_SHELLS_SMOKE_PICTURES 16000
// GoldShellSheet's shell as it tumbles, upright and then turned on its side.
#define LOBBED_SHELL_WIDTH           24
#define LOBBED_SHELL_HEIGHT          32
// The shell's tumbling pictures, and the shards' pictures after them.
#define LOBBED_SHELL_PICTURES        10
#define LOBBED_SHELLS_SHARD_PICTURES                                           \
    (LOBBED_SHELL_PICTURES * PICTURE_BYTES(LOBBED_SHELL))
// The pieces a shell bursts into: puffs of smoke, or shards.
#define LOBBED_SHELLS_SMOKE_PUFFS         4
#define LOBBED_SHELLS_SHARDS              16
// The ticks a burst's piece is drawn for.
#define LOBBED_SHELLS_BURST_TICKS         45
// A shard tumbles through nine pictures, five ticks each: the large shard's, or
// for every second shard the small shard's, which follow them.
#define LOBBED_SHELLS_SMALL_SHARD         9

// A style's record in LobbedShellsStyles: nonzero when its shells burst into
// shards instead of smoke, the blitter its shells are drawn with (0 keeps the
// brighter level, 1 adds), its shells for each target, and the ticks the effect
// runs past the targets' share.
#define LOBBED_SHELLS_SHATTER(mode)       LobbedShellsStyles[(mode) * 4]
#define LOBBED_SHELLS_SHELL_BLITTER(mode) LobbedShellsStyles[(mode) * 4 + 1]
#define LOBBED_SHELLS_SHELLS(mode)        LobbedShellsStyles[(mode) * 4 + 2]
#define LOBBED_SHELLS_TICKS(mode)         LobbedShellsStyles[(mode) * 4 + 3]

// Lobs shells from the user at each target in turn, eight ticks apart, one each
// or Mud's four; they tumble as they fly, and when one lands the target flashes
// and the shell bursts into smoke that drifts up or shards that fly up and
// fall. Mud's Venus Djinni appears first; Rotten Blood and Decompose go on into
// Impair's and Dull's effects.
void btEffectRunLobbedShells(BATTLE_EFFECT_PARM *args, Sint32 mode)
{
    SCREEN_POINT         pos;
    Sint32               preludeSize[3];
    Sint32               preludeOrigin[3];
    DRAW_RECTANGLE       draw[2];
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Sint32               frame;
    Sint32               i;
    Sint32               k;
    Sint32               total;
    MOTION_OBJECT       *src;
    BATTLE_CAMERA       *camera;
    Uint8               *palette;
    FIXED                height;

    state  = RamHeapSlots->battleEffect;
    canvas = RamHeapSlots->battleCanvas;
    camera = RamHeapSlots->cameraState;

    if (mode == LOBBED_SHELLS_MUD)
    {
        btEffectStartCanvasLayer(0);
        btEffectRunDjinniEntrance(
            args,
            DJINNI_ENTRANCE(ELEMENT_VENUS + DJINNI_ENTRANCE_LONG,
                            args->side,
                            DJINNI_ANCHOR_OVER_USER),
            preludeOrigin,
            preludeSize);
        REG_BG2CNT = BGCNT_PRIORITY(1) | BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS
                   | BGCNT_SCREEN_BASE(7);
    }
    else
    {
        btEffectStartCanvasLayer(BGCNT_PRIORITY(1));
        REG_BLDALPHA = EFFECT_BLEND_ADD;
    }
    btResourceLoadAndDecompress(RESOURCE_GOLD_SHELL_SHEET, state->sheet, 1, 1);
    btResourceLoadAndDecompress(RESOURCE_SMOKE_SHEET,
                                state->sheet + LOBBED_SHELLS_SMOKE_PICTURES,
                                1,
                                1);
    if (mode == LOBBED_SHELLS_BONE_CHILLER)
        palette = slResourceGetTableEntry(RESOURCE_BLUE_PALETTE);
    else if (mode == LOBBED_SHELLS_STICKY_GOO)
        palette = slResourceGetTableEntry(RESOURCE_SPIDER_WEB_SHEET);
    else if (mode == LOBBED_SHELLS_STICKY_POISON)
        palette = slResourceGetTableEntry(RESOURCE_LIME_PALETTE);
    else if (mode == LOBBED_SHELLS_RISING_VENOM)
        palette = slResourceGetTableEntry(RESOURCE_LIME_PALETTE);
    else if (mode == LOBBED_SHELLS_ROTTEN_BLOOD)
        palette = slResourceGetTableEntry(RESOURCE_GREEN_PALETTE);
    else if (mode == LOBBED_SHELLS_MAD_SPATTER || mode == LOBBED_SHELLS_MUD)
        palette = slResourceGetTableEntry(RESOURCE_GOLD_SHELL_SHEET);
    else if (mode == LOBBED_SHELLS_POISON_INK)
        palette = slResourceGetTableEntry(RESOURCE_MARS_DJINN_SHEET);
    else if (mode == LOBBED_SHELLS_FORMIC_ACID)
        palette = slResourceGetTableEntry(RESOURCE_PINK_BURST_SHEET);
    else
        palette = slResourceGetTableEntry(RESOURCE_GREEN_PALETTE);
    slWordsCopyEntry((void *)BG_PLTT, palette, SHEET_PALETTE_BYTES);

    // The shells leave the user at the style's height, each aimed at its target
    // with a little spread in depth.
    EFFECT_FREE_PARTICLES(i, PARTICLES, PARTICLE_POOL_COUNT);
    src = btObjectGetStub(args->user)->object;
    if (mode == LOBBED_SHELLS_MUD)
        height = toFIXED(40);
    else if (mode == LOBBED_SHELLS_RISING_VENOM)
        height = toFIXED(20);
    else
        height = toFIXED(4);
    EFFECT_FOR_EACH_TARGET(k, args)
    {
        MOTION_OBJECT *target =
            btObjectGetStub(args->targets[k % args->targetCount])->object;

        for (i = 0; i != LOBBED_SHELLS_SLOTS; i++)
        {
            PARTICLE *shot = &PARTICLES[k * LOBBED_SHELLS_SLOTS + i];
            FIXED     aimZ;

            SET_POSITION(shot, src->x, height, src->z);
            aimZ = target->z + toFIXED(((slRandom() & 31) - 16) * 2);
            SET_VELOCITY(shot,
                         (target->x - src->x) >> 4,
                         toFIXED(4),
                         (aimZ - src->z) >> 4);
            shot->variant = 0;
        }
    }
    EFFECT_FREE_PARTICLES(i, LOBBED_SHELLS_BURSTS, LOBBED_SHELLS_BURST_SLOTS);

    btEffectBuildCanvasBlitters(args->side, draw);
    if (mode == LOBBED_SHELLS_MAD_SPATTER || mode == LOBBED_SHELLS_MUD)
    {
        EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_CLEAR, 0);
        REG_BLDCNT = 0;
    }
    else
    {
        EFFECT_SET_TRANSFER(
            state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
    }
    slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);
    total = LOBBED_SHELLS_TICKS(mode) + args->targetCount * 8;
    slSoundPlayStub(SE_CURSE);

    for (frame = 0; frame != total; frame++)
    {
        PARTICLE *burst;
        PARTICLE *piece;

        EFFECT_VIEW_FROM_CAMERA(camera);

        // The shells: each starts four ticks after the last, flies under
        // gravity and tumbles through its pictures; on the ground it bursts.
        EFFECT_FOR_EACH_TARGET(k, args)
        {
            for (i = 0; i != LOBBED_SHELLS_SHELLS(mode); i++)
            {
                Sint32 start = k * 8 + i * 4;

                if (frame >= start)
                {
                    PARTICLE *shot = &PARTICLES[k * LOBBED_SHELLS_SLOTS + i];

                    if (frame == start + 17)
                    {
                        btEffectTintBattler(
                            args->targets[k % args->targetCount],
                            SPRITE_COLOR_WHITE,
                            POSE_DAMAGE,
                            k,
                            16);
                        EFFECT_SHOW_DAMAGE(SE_IMPACT);
                    }
                    if (shot->variant >= 0)
                    {
                        Sint32 step = (frame - start) / 3;

                        if (step > LOBBED_SHELL_PICTURES - 1)
                            step = LOBBED_SHELL_PICTURES - 1;
                        btEffectPosProjectPoint(shot, &pos);
                        pos.x >>= 1;
                        pos.y  -= 8;
                        if (step > 4)
                            draw[LOBBED_SHELLS_SHELL_BLITTER(mode)](
                                canvas,
                                state->sheet
                                    + step * PICTURE_BYTES(LOBBED_SHELL),
                                pos.x - LOBBED_SHELL_HEIGHT / 2,
                                pos.y - LOBBED_SHELL_WIDTH / 2,
                                LOBBED_SHELL_HEIGHT,
                                LOBBED_SHELL_WIDTH);
                        else
                            draw[LOBBED_SHELLS_SHELL_BLITTER(mode)](
                                canvas,
                                state->sheet
                                    + step * PICTURE_BYTES(LOBBED_SHELL),
                                pos.x - LOBBED_SHELL_WIDTH / 2,
                                pos.y - LOBBED_SHELL_HEIGHT / 2,
                                LOBBED_SHELL_WIDTH,
                                LOBBED_SHELL_HEIGHT);
                        if (shot->variant == 0)
                            btParticleAdvanceWithGravity3D(
                                shot, 63, -toFIXED(1) / 2);
                        if (shot->y < 0)
                        {
                            Sint32 count;
                            Sint32 n;

                            shot->y       = 0;
                            shot->variant = 1;
                            if (LOBBED_SHELLS_SHATTER(mode) == 0)
                                count = LOBBED_SHELLS_SMOKE_PUFFS;
                            else
                                count = LOBBED_SHELLS_SHARDS;
                            // Mud's LOBBED_SHELLS_SHARDS share half their slots
                            // with the next shell's burst, and the later burst
                            // takes them.
                            for (n = 0; n != count; n++)
                            {
                                piece = &LOBBED_SHELLS_PIECE(k, i, n);
                                SET_POSITION(piece, shot->x, shot->y, shot->z);
                                if (LOBBED_SHELLS_SHATTER(mode) == 0)
                                {
                                    SET_VELOCITY(piece,
                                                 ((slRandom() & 63) - 32) << 11,
                                                 0,
                                                 ((slRandom() & 63) - 32)
                                                     << 11);
                                }
                                else
                                {
                                    SET_VELOCITY(piece,
                                                 ((slRandom() & 63) - 32) << 13,
                                                 ((slRandom() & 31) + 32) << 12,
                                                 ((slRandom() & 63) - 32)
                                                     << 13);
                                }
                                piece->variant = 0;
                            }
                        }
                    }
                }
            }
        }

        // The bursts: smoke rises slowly and spreads; shards fly up, fall and
        // tumble, facing the way they move.
        for (i = 0, burst = LOBBED_SHELLS_BURSTS;
             i != LOBBED_SHELLS_BURST_SLOTS;
             burst++, i++)
        {
            if (burst->variant >= 0
                && burst->variant < LOBBED_SHELLS_BURST_TICKS && burst->y >= 0)
            {
                btEffectPosProjectPoint(burst, &pos);
                pos.x >>= 1;
                if (LOBBED_SHELLS_SHATTER(mode) == 0)
                {
                    draw[1](canvas,
                            state->sheet
                                + burst->variant / 8 * PICTURE_BYTES(SMOKE_PUFF)
                                + LOBBED_SHELLS_SMOKE_PICTURES,
                            pos.x - SMOKE_PUFF_WIDTH / 2,
                            pos.y - SMOKE_PUFF_HEIGHT / 2,
                            SMOKE_PUFF_WIDTH,
                            SMOKE_PUFF_HEIGHT);
                }
                else
                {
                    Sint32 picture = burst->variant / 5;
                    Sint32 flip;

                    if (i & 1)
                        picture += LOBBED_SHELLS_SMALL_SHARD;
                    flip = args->side;
                    draw[burst->velocityX > 0 ? flip ^ 1 : flip](
                        canvas,
                        state->sheet + LobbedShellsShardPictures[picture]
                            + LOBBED_SHELLS_SHARD_PICTURES,
                        pos.x - LobbedShellsShardWidths[picture] / 2,
                        pos.y - LobbedShellsShardHeights[picture] / 2,
                        LobbedShellsShardWidths[picture],
                        LobbedShellsShardHeights[picture]);
                }
                if (LOBBED_SHELLS_SHATTER(mode) == 0)
                    btParticleAdvanceWithGravity3D(burst, 62, toFIXED(1) / 32);
                else
                    btParticleAdvanceWithGravity3D(burst, 62, -toFIXED(1) / 2);
                burst->variant++;
            }
        }
        btCameraShake(4, 4);
        EFFECT_END_TICK(state);
    }

    slCloseEvent(btEffectTransferCanvas);
    EFFECT_RELEASE_BLITTERS();

    if (mode == LOBBED_SHELLS_ROTTEN_BLOOD || mode == LOBBED_SHELLS_DECOMPOSE)
    {
        slWordsClear((void *)BG_CHAR_BLOCK(1), CANVAS_VIEW_BYTES);
        slWordsClear(canvas, CANVAS_VIEW_BYTES);
        slCloseEvent(btEffectDarkenBackgroundStep);
        if (mode == LOBBED_SHELLS_ROTTEN_BLOOD)
            btEffectRunImpair(args);
        else
            btEffectRunDull(args);
    }
    else
    {
        btEffectEndCanvasLayer();
    }
}

#undef LOBBED_SHELLS_BURSTS
#undef LOBBED_SHELLS_PIECE_SLOTS
#undef LOBBED_SHELLS_TARGET_SHELLS
#undef LOBBED_SHELLS_PIECE
#undef LOBBED_SHELLS_SLOTS
#undef LOBBED_SHELLS_BURST_SLOTS
#undef LOBBED_SHELLS_SMOKE_PICTURES
#undef LOBBED_SHELL_WIDTH
#undef LOBBED_SHELL_HEIGHT
#undef LOBBED_SHELL_PICTURES
#undef LOBBED_SHELLS_SHARD_PICTURES
#undef LOBBED_SHELLS_SMOKE_PUFFS
#undef LOBBED_SHELLS_SHARDS
#undef LOBBED_SHELLS_BURST_TICKS
#undef LOBBED_SHELLS_SMALL_SHARD
#undef LOBBED_SHELLS_SHATTER
#undef LOBBED_SHELLS_SHELL_BLITTER
#undef LOBBED_SHELLS_SHELLS
#undef LOBBED_SHELLS_TICKS
