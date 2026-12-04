// Vengeance and Life Shear, a geyser, swarms of stars and a column of bubbles,
// and the Coatlicue summon.

#include "../battle_effect_internal.h"

// The star swarm's modes (btEffectRunStarSwarm).
typedef enum STAR_SWARM_MODE
{
    STAR_SWARM_DJINN_STUN,
    STAR_SWARM_MYSTIC_CALL
} STAR_SWARM_MODE;

// The geyser's modes (btEffectRunGeyser), each named for the effect that plays
// it.
typedef enum GEYSER_MODE
{
    GEYSER_PURGATORY,
    GEYSER_DJINN_STORM,
    GEYSER_DJINN_BLAST
} GEYSER_MODE;

// Vengeance: the archer's flaming arrows.

#define VENGEANCE_TICKS            124
// Arrows shot, one every VENGEANCE_SHOT_INTERVAL ticks.
#define VENGEANCE_ARROWS           7
// The first arrow's turn.
#define VENGEANCE_FIRST_SHOT       22
// Ticks between one arrow's turn and the next.
#define VENGEANCE_SHOT_INTERVAL    12
// The ticks from an arrow's turn to its flight, while it rests on the drawn bow
// (the first rests there from the start); then the string is at rest until the
// next arrow's turn.
#define VENGEANCE_NOCK_TICKS       4
// The ticks a struck arrow stays in the target, its flame out.
#define VENGEANCE_STUCK_TICKS      4
// Vengeance's sprite sheet: the archer twice, her bow drawn and its string at
// rest after a shot, then the flame around an arrow's head, the arrow, and her
// shoulder, drawn again over a nocked arrow so that its end passes behind it.
#define VENGEANCE_ARCHER_WIDTH     88
#define VENGEANCE_ARCHER_HEIGHT    96
#define VENGEANCE_ARCHER_LOOSED    PICTURE_BYTES(VENGEANCE_ARCHER)
#define VENGEANCE_FLAME_TIP        (2 * PICTURE_BYTES(VENGEANCE_ARCHER))
#define VENGEANCE_FLAME_TIP_WIDTH  17
#define VENGEANCE_FLAME_TIP_HEIGHT 12
#define VENGEANCE_ARROW                                                        \
    (VENGEANCE_FLAME_TIP + PICTURE_BYTES(VENGEANCE_FLAME_TIP))
#define VENGEANCE_ARROW_WIDTH     51
#define VENGEANCE_ARROW_HEIGHT    12
#define VENGEANCE_SHOULDER        (VENGEANCE_ARROW + PICTURE_BYTES(VENGEANCE_ARROW))
#define VENGEANCE_SHOULDER_WIDTH  14
#define VENGEANCE_SHOULDER_HEIGHT 13
// Where the archer stands on the canvas on the enemies' side, and her shoulder
// over her picture; on the party's side both are mirrored.
#define VENGEANCE_ARCHER_X        32
#define VENGEANCE_SHOULDER_X      (VENGEANCE_ARCHER_X + 56)
#define VENGEANCE_SHOULDER_Y      29
// The screen line the archer's picture starts on: her windows cover her height
// from it.
#define VENGEANCE_TOP             40
// The arrows fly this far down the canvas, plus their own y, level with her
// bow. The canvas below her picture is a strip the far half of the map shows
// level with them, in its tile rows 3 to 6, and each arrow is drawn there
// again, to fly on across that half.
#define VENGEANCE_ARROW_Y         24
#define VENGEANCE_STRIP_Y         VENGEANCE_ARCHER_HEIGHT
// The camera turns this far a tick while she slides in.
#define VENGEANCE_CAMERA_TURN     (TRIG_TURN / 512)
// On the enemies' side, while she slides in, her windows open this far right of
// the background's place.
#define VENGEANCE_WINDOW_LEFT     120

// An archer slides in from the far side on a window of her own, her bow drawn,
// and from tick 26 looses a flaming arrow every twelve ticks; seven fly across,
// and those the level picks strike the target, the last one hardest. Everything
// is mirrored on the party's side.
//
// Abilities: Vengeance.
void btEffectRunVengeance(BATTLE_EFFECT_PARM *args)
{
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Sint32               tick;
    BATTLE_CAMERA       *camera;
    // The plain blitter and the flipped one.
    DRAW_RECTANGLE       draw[2];
    SCREEN_POINT         targetScreen;
    PARTICLE            *arrow;
    FIXED                backgroundX;
    Sint32               speed;
    Sint32               loosed;
    Sint32               row;
    Sint32               column;
    Sint32               i;
    Sint32               strikes;
    Sint32               ticks;

    state  = RamHeapSlots->battleEffect;
    canvas = RamHeapSlots->battleCanvas;
    btEffectStartTiledCanvas(0);
    REG_BG2PA    = Q_8_8(1);
    REG_BLDALPHA = BLEND_ALPHA(BLEND_WEIGHT_MAX, 4);

    // The map, 256 pixels wide, two tiles to an entry: the half on her side
    // shows the canvas's first twelve tile rows, where she is drawn; the far
    // half shows in its rows 3 to 6 the strip below her picture.
    i            = 0;
    for (row = 0; row != 16; row++)
    {
        for (column = 0; column != 16; column++, i += 2)
        {
            Sint32 tileX;
            Sint32 tileY;
            Sint32 tile;
            Sint16 entry;

            // The strip takes the left half on the enemies' side and the right
            // half on the party's.
            if (args->side == EFFECT_SIDE_ENEMIES && column <= 7)
            {
                if ((Uint32)(row - VENGEANCE_ARROW_Y / 8) > 3)
                {
                    tileX = 0;
                    tileY = 0;
                }
                else
                {
                    tileX = column;
                    tileY = row + (VENGEANCE_STRIP_Y - VENGEANCE_ARROW_Y) / 8;
                }
            }
            else if (args->side == EFFECT_SIDE_ENEMIES || column <= 7)
            {
                if (row >= VENGEANCE_STRIP_Y / 8)
                {
                    tileX = 0;
                    tileY = 0;
                }
                else
                {
                    tileX = column & 7;
                    tileY = row;
                }
            }
            else if ((Uint32)(row - VENGEANCE_ARROW_Y / 8) <= 3)
            {
                tileX = column & 7;
                tileY = row + (VENGEANCE_STRIP_Y - VENGEANCE_ARROW_Y) / 8;
            }
            else
            {
                tileX = 0;
                tileY = 0;
            }
            tile  = (tileY * 8 + tileX) * 2;
            entry = ((tile + 1) << 8) | tile;
            *(volatile Sint16 *)((Uint8 *)BG_CANVAS_MAP + i) = entry;
        }
    }
    REG_BG2Y  = -(VENGEANCE_TOP << 8);
    REG_WIN0H = WIN_RANGE(0, DISPLAY_WIDTH);
    REG_WIN0V =
        WIN_RANGE(VENGEANCE_TOP, VENGEANCE_TOP + VENGEANCE_ARCHER_HEIGHT);
    REG_WIN1H = WIN_RANGE(0, DISPLAY_WIDTH);
    REG_WIN1V =
        WIN_RANGE(VENGEANCE_TOP, VENGEANCE_TOP + VENGEANCE_ARCHER_HEIGHT);
    REG_WININ = EFFECT_WIN0_LAYERS | WININ_WIN1_BG0 | WININ_WIN1_BG1
              | WININ_WIN1_BG2 | WININ_WIN1_OBJ | WININ_WIN1_CLR;
    REG_WINOUT = WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_OBJ
               | WINOUT_WIN01_CLR | WINOUT_WINOBJ_CLR;
    btResourceLoadAndDecompress(RESOURCE_ARCHER_SHEET, state->sheet, 1, 1);
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_TRANSPARENT);
    draw[0] = RamHeapSlots->ramCode;
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                        EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                        BLITTER_TRANSPARENT);
    draw[1] = RamHeapSlots->ramCodePaired;
    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_CLEAR, 0);
    backgroundX = toFIXED(86);
    speed       = toFIXED(16);
    ticks       = VENGEANCE_TICKS;

    for (tick = 0; tick != ticks; tick++)
    {
        camera = RamHeapSlots->cameraState;
        btEffectPosProjectScaledBattler(args->targets[0], &targetScreen);
        if (tick <= 31)
        {
            if (args->side == EFFECT_SIDE_ENEMIES)
            {
                camera->yaw -= VENGEANCE_CAMERA_TURN;
            }
            else
            {
                camera->yaw += VENGEANCE_CAMERA_TURN;
            }
        }
        if (tick >= ticks - BLEND_WEIGHT_MAX)
        {
            REG_BLDALPHA = BLEND_ALPHA(ticks - tick - 1, BLEND_WEIGHT_MAX);
        }
        if (tick == 0)
        {
            if (args->side == EFFECT_SIDE_ENEMIES)
            {
                backgroundX = toFIXED(86);
                speed       = toFIXED(16);
            }
            else
            {
                backgroundX = -toFIXED(86);
                speed       = -toFIXED(16);
            }
            for (i = 0; i != VENGEANCE_ARROWS; i++)
            {
                arrow = &state->particles[i];
                if (args->side == EFFECT_SIDE_ENEMIES)
                {
                    arrow->x         = toFIXED(160);
                    arrow->velocityX = toFIXED(12);
                }
                else
                {
                    arrow->x         = toFIXED(32);
                    arrow->velocityX = -toFIXED(12);
                }
                arrow->y = toFIXED(12);
                strikes  = VengeanceArrowStrikes[args->variant][i];
                if (strikes != 0)
                {
                    strikes = 1;
                }
                // z: whether the arrow strikes the target or flies past it.
                arrow->z = strikes;
                arrow->velocityY =
                    (slRandom() & TRIG_ANGLE_MASK) - DEGtoANG(180);
                arrow->velocityZ = 0;
                arrow->variant   = 0;
            }
        }

        // The archer slides in, her window following.
        if (tick <= 24)
        {
            REG_BG2X = -(FIXEDtoINT(backgroundX)) << 8;
            if (args->side == EFFECT_SIDE_ENEMIES)
            {
                REG_WIN0H =
                    WIN_RANGE(FIXEDtoINT(backgroundX) + VENGEANCE_WINDOW_LEFT,
                              DISPLAY_WIDTH);
                REG_WIN1H =
                    WIN_RANGE(FIXEDtoINT(backgroundX) + VENGEANCE_WINDOW_LEFT,
                              DISPLAY_WIDTH);
            }
            else
            {
                REG_WIN0H = FIXEDtoINT(backgroundX) + DISPLAY_WIDTH;
                REG_WIN1H = FIXEDtoINT(backgroundX) + DISPLAY_WIDTH;
            }
        }
        else
        {
            REG_BG2X  = -(FIXEDtoINT(backgroundX)) << 8;
            REG_WIN0H = WIN_RANGE(0, DISPLAY_WIDTH);
            REG_WIN1H = WIN_RANGE(0, DISPLAY_WIDTH);
        }
        backgroundX -= speed;
        speed        = speed * 52 / DAMPING_SCALE;

        // The bow is drawn until the first shot and while each arrow is nocked.
        loosed       = 0;
        if (tick >= VENGEANCE_FIRST_SHOT
                        + VENGEANCE_ARROWS * VENGEANCE_SHOT_INTERVAL)
        {
            loosed = 1;
        }
        else if (tick >= VENGEANCE_FIRST_SHOT
                 && (tick - VENGEANCE_FIRST_SHOT) % VENGEANCE_SHOT_INTERVAL
                        >= VENGEANCE_NOCK_TICKS)
        {
            loosed = 1;
        }
        if (args->side == EFFECT_SIDE_ENEMIES)
        {
            if (loosed == 0)
            {
                draw[0](canvas,
                        state->sheet,
                        VENGEANCE_ARCHER_X,
                        0,
                        VENGEANCE_ARCHER_WIDTH,
                        VENGEANCE_ARCHER_HEIGHT);
            }
            else
            {
                draw[0](canvas,
                        state->sheet + VENGEANCE_ARCHER_LOOSED,
                        VENGEANCE_ARCHER_X,
                        0,
                        VENGEANCE_ARCHER_WIDTH,
                        VENGEANCE_ARCHER_HEIGHT);
            }
        }
        else if (loosed == 0)
        {
            draw[1](canvas,
                    state->sheet,
                    CANVAS_SIZE - VENGEANCE_ARCHER_X - VENGEANCE_ARCHER_WIDTH,
                    0,
                    VENGEANCE_ARCHER_WIDTH,
                    VENGEANCE_ARCHER_HEIGHT);
        }
        else
        {
            draw[1](canvas,
                    state->sheet + VENGEANCE_ARCHER_LOOSED,
                    CANVAS_SIZE - VENGEANCE_ARCHER_X - VENGEANCE_ARCHER_WIDTH,
                    0,
                    VENGEANCE_ARCHER_WIDTH,
                    VENGEANCE_ARCHER_HEIGHT);
        }

        // The arrows: each is nocked in its turn, flies once it has rested on
        // the bow, and a striking one stays in the target a few ticks.
        for (i = 0; i != VENGEANCE_ARROWS; i++)
        {
            arrow = &state->particles[i];
            if (tick < i * VENGEANCE_SHOT_INTERVAL + VENGEANCE_FIRST_SHOT
                && (tick >= VENGEANCE_FIRST_SHOT || i != 0))
            {
                continue;
            }
            if (tick >= i * VENGEANCE_SHOT_INTERVAL + VENGEANCE_FIRST_SHOT
                            + VENGEANCE_NOCK_TICKS
                && arrow->variant == 0)
            {
                arrow->x -= arrow->velocityX;
                arrow->y += arrow->velocityY;
            }
            if (arrow->variant > VENGEANCE_STUCK_TICKS)
            {
                continue;
            }
            if (arrow->variant > 0)
            {
                arrow->variant++;
            }
            if (arrow->z == 1 && arrow->variant == 0)
            {
                Sint32 hit = 0;

                if (args->side == EFFECT_SIDE_ENEMIES)
                {
                    if ((FIXEDtoINT(arrow->x)) < targetScreen.x / 2 + 16)
                    {
                        hit = 1;
                    }
                }
                else if ((FIXEDtoINT(arrow->x)) > targetScreen.x / 2 + 48)
                {
                    hit = 1;
                }
                if (hit == 1)
                {
                    state->shakeFrame = 4;
                    if (i == VENGEANCE_ARROWS - 1)
                    {
                        btMotionApplyKnockbackStub(args->targets[0],
                                                   KNOCKBACK_HURL);
                        EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
                    }
                    else
                    {
                        // Each arrow pushes the target further back: to 110
                        // percent of its place, ten more for each arrow before.
                        btEffectStartActorMotion(args->targets[0],
                                                 TRUE,
                                                 toFIXED(2),
                                                 toFIXED(8),
                                                 toFIXED(2),
                                                 i * 10 + 110);
                        slSoundPlayStub(SE_IMPACT);
                    }
                    btEffectTintBattler(args->targets[0],
                                        SPRITE_COLOR_WHITE,
                                        POSE_DAMAGE,
                                        0,
                                        4);
                    // A struck arrow keeps its place against the target, in
                    // pixels.
                    arrow->variant = 1;
                    if (args->side == EFFECT_SIDE_ENEMIES)
                    {
                        arrow->x =
                            targetScreen.x / 2 - FIXED_INTEGER_PART(arrow->x);
                    }
                    else
                    {
                        arrow->x = targetScreen.x / 2
                                 - FIXED_INTEGER_PART(arrow->x) + CANVAS_SIZE;
                    }
                }
            }
            // Each arrow is drawn in her half and again in the strip, a canvas
            // width along, with the flame around its head while it flies.
            if (args->side == EFFECT_SIDE_ENEMIES)
            {
                if (arrow->variant == 0)
                {
                    draw[0](canvas,
                            state->sheet + VENGEANCE_ARROW,
                            (FIXEDtoINT(arrow->x))
                                - (CANVAS_SIZE - VENGEANCE_FLAME_TIP_WIDTH),
                            FIXED_INTEGER_PART(arrow->y) + VENGEANCE_ARROW_Y,
                            VENGEANCE_ARROW_WIDTH,
                            VENGEANCE_ARROW_HEIGHT);
                    draw[0](canvas,
                            state->sheet + VENGEANCE_ARROW,
                            FIXED_INTEGER_PART(arrow->x)
                                + VENGEANCE_FLAME_TIP_WIDTH,
                            FIXED_INTEGER_PART(arrow->y) + VENGEANCE_STRIP_Y,
                            VENGEANCE_ARROW_WIDTH,
                            VENGEANCE_ARROW_HEIGHT);
                    draw[0](canvas,
                            state->sheet + VENGEANCE_FLAME_TIP,
                            FIXED_INTEGER_PART(arrow->x) - CANVAS_SIZE,
                            FIXED_INTEGER_PART(arrow->y) + VENGEANCE_ARROW_Y,
                            VENGEANCE_FLAME_TIP_WIDTH,
                            VENGEANCE_FLAME_TIP_HEIGHT);
                    draw[0](canvas,
                            state->sheet + VENGEANCE_FLAME_TIP,
                            FIXED_INTEGER_PART(arrow->x),
                            FIXED_INTEGER_PART(arrow->y) + VENGEANCE_STRIP_Y,
                            VENGEANCE_FLAME_TIP_WIDTH,
                            VENGEANCE_FLAME_TIP_HEIGHT);
                }
                else
                {
                    draw[0](canvas,
                            state->sheet + VENGEANCE_ARROW,
                            targetScreen.x / 2 + arrow->x
                                - (CANVAS_SIZE - VENGEANCE_FLAME_TIP_WIDTH),
                            FIXED_INTEGER_PART(arrow->y) + VENGEANCE_ARROW_Y,
                            VENGEANCE_ARROW_WIDTH,
                            VENGEANCE_ARROW_HEIGHT);
                    draw[0](canvas,
                            state->sheet + VENGEANCE_ARROW,
                            targetScreen.x / 2 + arrow->x
                                + VENGEANCE_FLAME_TIP_WIDTH,
                            FIXED_INTEGER_PART(arrow->y) + VENGEANCE_STRIP_Y,
                            VENGEANCE_ARROW_WIDTH,
                            VENGEANCE_ARROW_HEIGHT);
                }
            }
            else if (arrow->variant == 0)
            {
                draw[1](canvas,
                        state->sheet + VENGEANCE_ARROW,
                        FIXEDtoINT(arrow->x),
                        FIXED_INTEGER_PART(arrow->y) + VENGEANCE_ARROW_Y,
                        VENGEANCE_ARROW_WIDTH,
                        VENGEANCE_ARROW_HEIGHT);
                draw[1](canvas,
                        state->sheet + VENGEANCE_ARROW,
                        FIXED_INTEGER_PART(arrow->x) - CANVAS_SIZE,
                        FIXED_INTEGER_PART(arrow->y) + VENGEANCE_STRIP_Y,
                        VENGEANCE_ARROW_WIDTH,
                        VENGEANCE_ARROW_HEIGHT);
                draw[1](canvas,
                        state->sheet + VENGEANCE_FLAME_TIP,
                        FIXED_INTEGER_PART(arrow->x) + VENGEANCE_ARROW_WIDTH,
                        FIXED_INTEGER_PART(arrow->y) + VENGEANCE_ARROW_Y,
                        VENGEANCE_FLAME_TIP_WIDTH,
                        VENGEANCE_FLAME_TIP_HEIGHT);
                draw[1](canvas,
                        state->sheet + VENGEANCE_FLAME_TIP,
                        FIXED_INTEGER_PART(arrow->x)
                            - (CANVAS_SIZE - VENGEANCE_ARROW_WIDTH),
                        FIXED_INTEGER_PART(arrow->y) + VENGEANCE_STRIP_Y,
                        VENGEANCE_FLAME_TIP_WIDTH,
                        VENGEANCE_FLAME_TIP_HEIGHT);
            }
            else
            {
                draw[1](canvas,
                        state->sheet + VENGEANCE_ARROW,
                        targetScreen.x / 2 + arrow->x,
                        FIXED_INTEGER_PART(arrow->y) + VENGEANCE_ARROW_Y,
                        VENGEANCE_ARROW_WIDTH,
                        VENGEANCE_ARROW_HEIGHT);
                draw[1](canvas,
                        state->sheet + VENGEANCE_ARROW,
                        targetScreen.x / 2 + arrow->x - CANVAS_SIZE,
                        FIXED_INTEGER_PART(arrow->y) + VENGEANCE_STRIP_Y,
                        VENGEANCE_ARROW_WIDTH,
                        VENGEANCE_ARROW_HEIGHT);
            }
        }

        // Her shoulder over the nocked arrow, while the bow is drawn.
        if (loosed == 0)
        {
            if (args->side == EFFECT_SIDE_ENEMIES)
            {
                EFFECT_DRAW_PICTURE(draw[0],
                                    canvas,
                                    state->sheet,
                                    VENGEANCE_SHOULDER,
                                    VENGEANCE_SHOULDER_X,
                                    VENGEANCE_SHOULDER_Y);
            }
            else
            {
                EFFECT_DRAW_PICTURE(draw[1],
                                    canvas,
                                    state->sheet,
                                    VENGEANCE_SHOULDER,
                                    CANVAS_SIZE - VENGEANCE_SHOULDER_X
                                        - VENGEANCE_SHOULDER_WIDTH,
                                    VENGEANCE_SHOULDER_Y);
            }
        }
        btEffectCountDownBattlerTints();
        btCameraShake(1, 4);
        EFFECT_PRESENT_CANVAS(state);
    }
    REG_WIN0V = WIN_RANGE(BATTLE_VIEW_TOP, BATTLE_VIEW_BOTTOM);
    REG_WIN1V = WIN_RANGE(BATTLE_VIEW_TOP, BATTLE_VIEW_BOTTOM);
    EFFECT_FINISH_CANVAS();
}

// The shears, in the state's first particle: roll is its z, snip its velocityZ
// and timer its variant.
typedef struct SHEARS
{
    Sint32 x;
    Sint32 y;
    Sint32 roll;
    Sint32 velocityX;
    Sint32 velocityY;
    Sint32 snip; // steps of the blades closing, a 32nd of a turn each
    Sint32 timer;
} SHEARS;

#define LIFE_SHEAR_TICKS        90
#define LIFE_SHEAR_SNIP_TICK    50 // the shears snap shut through the target
// Life Shear's sprite sheet, decoded into the map cell buffer: a woman leaping
// and the same woman striking, then the shears' two blades, each with its pivot
// ring and handle loop (a pale one 128 by 64 and an orange one 128 by 32), and
// the flame the flash is made of, 32 by 32.
#define LIFE_SHEAR_WOMAN_WIDTH  55
#define LIFE_SHEAR_WOMAN_HEIGHT 88
#define LIFE_SHEAR_STRIKING                                                    \
    (RamMapMetatileBuffer + PICTURE_BYTES(LIFE_SHEAR_WOMAN))
#define LIFE_SHEAR_STRIKING_WIDTH  59
#define LIFE_SHEAR_STRIKING_HEIGHT 89
#define LIFE_SHEAR_PALE_BLADE                                                  \
    (LIFE_SHEAR_STRIKING + PICTURE_BYTES(LIFE_SHEAR_STRIKING))
#define LIFE_SHEAR_PALE_BLADE_WIDTH  128
#define LIFE_SHEAR_PALE_BLADE_HEIGHT 64
#define LIFE_SHEAR_ORANGE_BLADE                                                \
    (LIFE_SHEAR_PALE_BLADE + PICTURE_BYTES(LIFE_SHEAR_PALE_BLADE))
#define LIFE_SHEAR_ORANGE_BLADE_WIDTH  128
#define LIFE_SHEAR_ORANGE_BLADE_HEIGHT 32
#define LIFE_SHEAR_FLAME                                                       \
    (LIFE_SHEAR_ORANGE_BLADE + PICTURE_BYTES(LIFE_SHEAR_ORANGE_BLADE))
// Where her striking picture stands on the canvas on the enemies' side; on the
// party's side it is mirrored.
#define LIFE_SHEAR_STRIKE_X     64
// The shears' scale until they tumble away, and the flash's as it starts.
#define LIFE_SHEAR_SHEARS_SCALE 45536
#define LIFE_SHEAR_FLASH_SCALE  85536
// The shears' roll as they wait above the target, about 40 degrees.
#define LIFE_SHEAR_START_ROLL   (-7216)
// How far the flash's four flames are turned, beyond their quarter turns.
#define LIFE_SHEAR_FLASH_ANGLE  22096

// A woman (a tiled background picture) glides in from the far side and strikes
// from tick 24: a pair of shears (two blade models turning about their pivot)
// swings back and into the target at tick 32, opens, and snaps shut through it
// at tick 50 in a flash of four flames. From tick 62 she drifts off and the
// shears tumble away. Everything is mirrored on the party's side.
//
// Abilities: Life Shear.
void btEffectRunLifeShear(BATTLE_EFFECT_PARM *args)
{
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    DRAW_RECTANGLE       blit[2];
    SCREEN_POINT         target;
    MODEL_TEXTURE        texture;
    FIXED                womanX;
    FIXED                womanY;
    Sint32               speed;
    Sint32               tick;
    SHEARS              *shears;
    Sint32               i;

    state  = RamHeapSlots->battleEffect;
    canvas = RamHeapSlots->battleCanvas;
    if (args->side == EFFECT_SIDE_ENEMIES)
    {
        btEffectStartTiledCanvas(BGCNT_WRAP | BGCNT_PRIORITY(1));
    }
    else
    {
        btEffectStartTiledCanvasFilled(BGCNT_WRAP | BGCNT_PRIORITY(1));
    }
    REG_BG2PA    = Q_8_8(1);
    REG_BLDALPHA = BLEND_ALPHA(BLEND_WEIGHT_MAX, 6);
    btResourceLoadAndDecompress(
        RESOURCE_LIFE_SHEAR_SHEET, MapGridMetatileBuffer, 1, 1);
    if (args->side == EFFECT_SIDE_ENEMIES)
    {
        EFFECT_LOAD_BLITTER(
            HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_TRANSPARENT);
    }
    else
    {
        EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                            EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                            BLITTER_TRANSPARENT);
    }
    blit[0] = RamHeapSlots->ramCode;
    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_CLEAR, 0);
    womanX = 0;
    womanY = 0;
    speed  = 0;
    btEffectPosProjectScaledBattler(args->targets[0], &target);

    for (tick = 0; tick != LIFE_SHEAR_TICKS; tick++)
    {
        Sint32 x;
        Sint32 shift;
        Sint32 phase;
        Sint32 scale;
        Sint32 timer;
        Sint32 logWidth = 7;

        shift           = 0;
        if (tick == 0)
        {
            slSoundPlayStub(SE_CURSE_FALL);
            if (args->side == EFFECT_SIDE_ENEMIES)
            {
                state->particles[0].x = toFIXED(32);
                state->particles[0].y = -toFIXED(64);
                state->particles[0].z = LIFE_SHEAR_START_ROLL;
            }
            else
            {
                state->particles[0].x = -toFIXED(32);
                state->particles[0].y = -toFIXED(64);
                state->particles[0].z = LIFE_SHEAR_START_ROLL;
            }
            state->particles[0].velocityZ = 0;
            state->particles[0].variant   = 0;
            womanY                        = toFIXED(24);
            if (args->side == EFFECT_SIDE_ENEMIES)
            {
                womanX = INTtoFIXED(target.x + 176);
                speed  = toFIXED(15);
            }
            else
            {
                womanX = INTtoFIXED(target.x - 304);
                speed  = -toFIXED(15);
            }
        }
        if (tick > 61)
        {
            if (args->side == EFFECT_SIDE_ENEMIES)
            {
                womanX += toFIXED(2);
            }
            else
            {
                womanX -= toFIXED(2);
            }
            womanY -= toFIXED(14) / 3;
        }
        // She glides in, slowing; the background carries her up to 120 pixels
        // across, and the canvas the rest.
        womanX -= speed;
        speed   = speed * 60 / DAMPING_SCALE;
        x       = FIXEDtoINT(womanX);
        if (x > 120)
        {
            shift = x - 120;
            x     = 120;
        }
        else if (x < 0)
        {
            shift = x;
            x     = 0;
        }
        REG_BG2X = -x << 8;
        if ((Uint32)(tick - 24) <= 39)
        {
            x = args->side == EFFECT_SIDE_ENEMIES
                  ? LIFE_SHEAR_STRIKE_X
                  : CANVAS_SIZE - LIFE_SHEAR_STRIKE_X
                        - LIFE_SHEAR_STRIKING_WIDTH;
            blit[0](canvas,
                    LIFE_SHEAR_STRIKING,
                    x + shift,
                    FIXEDtoINT(womanY),
                    LIFE_SHEAR_STRIKING_WIDTH,
                    LIFE_SHEAR_STRIKING_HEIGHT);
        }
        else
        {
            if (args->side == EFFECT_SIDE_ENEMIES)
            {
                x = tick * 2 + 16;
                if (x > LIFE_SHEAR_STRIKE_X)
                {
                    x = LIFE_SHEAR_STRIKE_X;
                }
            }
            else
            {
                x = 57 - tick * 2;
                if (x <= 8)
                {
                    x = 9;
                }
            }
            blit[0](canvas,
                    MapGridMetatileBuffer,
                    x + shift,
                    FIXEDtoINT(womanY),
                    LIFE_SHEAR_WOMAN_WIDTH,
                    LIFE_SHEAR_WOMAN_HEIGHT);
        }

        // The shears' path, in a loop over their one pair: still, a backswing
        // from timer 24 and the strike at 33.
        for (i = 0; i != 1; i++)
        {
            shears = &((SHEARS *)state->particles)[i];
            if (++shears->timer <= 0)
            {
                continue;
            }
            if (shears->timer == 1)
            {
                shears->velocityX = 0;
                shears->velocityY = 0;
            }
            if (shears->timer == 24)
            {
                shears->velocityX = -toFIXED(4);
                shears->velocityY = toFIXED(8);
            }
            if (shears->timer == 33)
            {
                shears->velocityX = toFIXED(4);
                shears->velocityY = -toFIXED(8);
                state->shakeFrame = 4;
                speed             = 0;
                slSoundPlayStub(SE_IMPACT);
                btEffectTintBattler(
                    args->targets[0], SPRITE_COLOR_WHITE, POSE_DAMAGE, 0, 8);
            }
            if (shears->timer == 35)
            {
                shears->velocityX = 0;
                shears->velocityY = 0;
            }
            // From tick 64 they tumble away, turning faster each tick.
            if (tick > 63)
            {
                Sint32 tumble      = (tick - 64) * (TRIG_TURN / 512);

                shears->velocityY -= toFIXED(1) / 4;
                if (tumble > TRIG_TURN / 64)
                {
                    tumble = TRIG_TURN / 64;
                }
                shears->roll -= tumble;
            }
            if (shears->timer > 8)
            {
                if (args->side == EFFECT_SIDE_ENEMIES)
                {
                    shears->x += shears->velocityX;
                }
                else
                {
                    shears->x -= shears->velocityX;
                }
                shears->y += shears->velocityY;
            }
        }

        // The snip, the shears' two blades and the flash, drawn as models.
        {
            void         *vertices = slHeapAllocateEWRAM(32);
            RENDER_MODEL *model    = btRenderAllocateModelList(1);
            Sint32        shade    = 0;

            phase                  = tick - LIFE_SHEAR_SNIP_TICK;
            if (phase == -4)
            {
                slSoundPlayStub(SE_POWER_UP);
            }
            if (phase == 0)
            {
                EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
                state->shakeFrame = 12;
                btEffectTintBattler(
                    args->targets[0], SPRITE_COLOR_WHITE, POSE_DAMAGE, 0, 8);
                slWordsFillEntry(canvas,
                                 CANVAS_BYTES,
                                 CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
                btMotionApplyKnockbackStub(args->targets[0], KNOCKBACK_HURL);
            }
            // The blades close from tick 44, shut just after the snip, and part
            // a little again.
            timer = state->particles[0].variant;
            if ((Uint32)(tick - 44) <= 13)
            {
                state->particles[0].velocityZ++;
            }
            if (timer >= 0)
            {
                scale = LIFE_SHEAR_SHEARS_SCALE;
                if (tick > 63)
                {
                    scale = scale - (tick - 64) * (toFIXED(1) / 128);
                }
                if (scale > 0)
                {
                    model->shade    = shade;
                    model->kind     = MODEL_SHADED;
                    model->vertices = vertices;
                    model->texture  = &texture;
                    slInitMatrix();
                    slTranslate(state->particles[0].x + toFIXED(shift),
                                state->particles[0].y,
                                0);
                    if (args->side == EFFECT_SIDE_PARTY)
                    {
                        slRotY(DEGtoANG(180));
                    }
                    slRotZ(state->particles[0].z);
                    slMatrixScaleUniform(scale);
                    texture.logHeight = 5;
                    texture.pixels    = LIFE_SHEAR_ORANGE_BLADE;
                    texture.logWidth  = logWidth;
                    model->mesh       = LifeShearOrangeBladeMesh;
                    slPushMatrix();
                    slRotZ(
                        (slSin(state->particles[0].velocityZ * (TRIG_TURN / 32))
                         >> 3)
                        - DEGtoANG(45));
                    btRenderTransformVertices(
                        LifeShearBladeCorners, vertices, 4);
                    btRenderDrawModelList(model);
                    slPopMatrix();
                    model->mesh       = LifeShearPaleBladeMesh;
                    texture.logWidth  = logWidth;
                    texture.logHeight = 6;
                    texture.pixels    = LIFE_SHEAR_PALE_BLADE;
                    slRotZ(DEGtoANG(45)
                           - (slSin(state->particles[0].velocityZ
                                    * (TRIG_TURN / 32))
                              >> 3));
                    slScale(toFIXED(1), 90000, toFIXED(1));
                    btRenderTransformVertices(
                        LifeShearBladeCorners, vertices, 4);
                    btRenderDrawModelList(model);
                }

                // The flash: four flames, long and short in turn, shrinking
                // over eight ticks.
                if ((Uint32)phase <= 7)
                {
                    scale = LIFE_SHEAR_FLASH_SCALE
                          - (tick - LIFE_SHEAR_SNIP_TICK) * (toFIXED(1) / 8);
                    slInitMatrix();
                    if (args->side == EFFECT_SIDE_ENEMIES)
                    {
                        slTranslate(-toFIXED(16), 0, 0);
                    }
                    else
                    {
                        slTranslate(toFIXED(16), 0, 0);
                    }
                    slScale(scale, scale, scale);
                    if (args->side == EFFECT_SIDE_PARTY)
                    {
                        slRotY(DEGtoANG(180));
                    }
                    model->kind       = MODEL_SHADED_MAX;
                    model->mesh       = BattleEffectSmallSquareMeshReversed;
                    texture.logWidth  = 5;
                    texture.logHeight = 5;
                    texture.pixels    = LIFE_SHEAR_FLAME;
                    for (i = 0; i != 4; i++)
                    {
                        slPushMatrix();
                        slRotZ(i * (DEGtoANG(90)) + LIFE_SHEAR_FLASH_ANGLE);
                        slScale(toFIXED(1) / 4,
                                (i & 1) * (toFIXED(1) / 2) + toFIXED(3) / 4,
                                toFIXED(1) / 2);
                        slMatrixScaleUniform(toFIXED(1));
                        btRenderTransformVertices(
                            BattleEffectStandingSquareCorners, vertices, 4);
                        btRenderDrawModelList(model);
                        slPopMatrix();
                    }
                }
            }
            slHeapRelease(model);
            slHeapRelease(vertices);
        }
        btCameraShake(8, 8);
        EFFECT_END_TICK(state);
    }
    EFFECT_FINISH_CANVAS_ONE_BLITTER();
}

// Abilities: Purgatory.
void btEffectRunPurgatory(BATTLE_EFFECT_PARM *args)
{
    btEffectRunGeyser(args, GEYSER_PURGATORY);
}

// Abilities: Djinn Blast.
void btEffectRunDjinnBlast(BATTLE_EFFECT_PARM *args)
{
    btEffectRunGeyser(args, GEYSER_DJINN_BLAST);
}

// Abilities: Djinn Storm.
void btEffectRunDjinnStorm(BATTLE_EFFECT_PARM *args)
{
    btEffectRunGeyser(args, GEYSER_DJINN_STORM);
}

#define GEYSER_TICKS            54
// The column shows for GEYSER_DRAW_TICKS; at GEYSER_PEAK_TICK the target hops
// back and the battle shows the damage.
#define GEYSER_DRAW_TICKS       40
#define GEYSER_PEAK_TICK        20
// Drops in PARTICLES, used in a ring.
#define GEYSER_DROP_COUNT       512
// The drops that burst on the first tick, and Djinn Storm's that follow each
// tick to tick 23; Djinn Blast's are fewer.
#define GEYSER_BURST            200
#define GEYSER_STREAM           16
#define DJINN_BLAST_BURST       100
#define DJINN_BLAST_STREAM      2
// A drop's picture is a size for every eight ticks of its life past these, no
// smaller than its mode's smallest.
#define GEYSER_DROP_SHRUNK_LIFE 16
// How far the column leans back.
#define GEYSER_TILT             2000

// Copies a sheet's 64 colours into the background palette.
static inline void btGeyserCopyPalette(const void *palette)
{
    slWordsCopyEntry((void *)BG_PLTT, palette, SHEET_PALETTE_BYTES);
}

// A geyser between the targets. A textured column, its texture scrolling
// upward, stands on the floor at the targets' midpoint, and drops burst from
// its foot, fall back under gravity and bounce once on the floor. Purgatory's
// is the cross texture in orange; its column rises and falls on a sine and 200
// drops burst at once. Djinn Storm's column keeps widening and fades from tick
// 32, with 200 drops and 16 more each tick to tick 23; Djinn Blast's is thin,
// with 100 drops and 2 more each tick. Theirs also step the palette through the
// Mercury, Mars and Jupiter Djinn's. At tick 20 the target hops back and the
// battle shows the damage.
void btEffectRunGeyser(BATTLE_EFFECT_PARM *args, Sint32 mode)
{
    MODEL_TEXTURE        texture;
    DRAW_RECTANGLE       draw[2];
    SCREEN_POINT         midpoint;
    BATTLE_EFFECT_STATE *state         = RamHeapSlots->battleEffect;
    void                *canvas        = RamHeapSlots->battleCanvas;
    Uint8               *sparkPictures = RamHeapSlots->battleSheet;
    PARTICLE            *drop;
    RENDER_MODEL        *column;
    void                *vertices;
    Sint32               tick;
    Sint32               i;
    Sint32               count;
    Sint32               scale;
    Sint32               shade;

    btEffectStartCanvasLayer(BGCNT_PRIORITY(1));
    if (mode == GEYSER_PURGATORY)
        REG_BLDALPHA = BLEND_ALPHA(BLEND_WEIGHT_MAX, 12);
    else
        REG_BLDALPHA = EFFECT_BLEND_ADD;
    btEffectBuildCanvasBlitters(0, draw);
    {
        Sint32 spawned;
        EFFECT_SET_TRANSFER(
            state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
        slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);
        spawned = 0;
        btResourceLoadAndDecompress(
            RESOURCE_YELLOW_GLOW_SHEET, sparkPictures, 0, 0);
        if (mode == GEYSER_PURGATORY)
        {
            btResourceLoadAndDecompress(
                RESOURCE_CROSS_TEXTURE_SHEET, state->sheet, 1, 1);
            btGeyserCopyPalette(
                slResourceGetTableEntry(RESOURCE_ORANGE_PALETTE_B));
        }
        else
        {
            btResourceLoadAndDecompress(
                RESOURCE_EMBER_TEXTURE, state->sheet, 0, 0);
            btGeyserCopyPalette(slResourceGetTableEntry(RESOURCE_BLAST_SHEET));
        }

        for (tick = 0; tick != GEYSER_TICKS; tick++)
        {
            // The geyser follows the targets' midpoint while it rises.
            if (tick < GEYSER_PEAK_TICK)
                btEffectGetTargetsMidpoint(&midpoint);
            if (tick == 0)
                slSoundPlayStub(SE_CLATTER);
            if (tick == 0)
                state->shakeFrame = 16;
            if (tick == GEYSER_PEAK_TICK)
            {
                state->shakeFrame = 8;
                EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
                btMotionApplyKnockbackStub(args->targets[0], KNOCKBACK_HOP);
            }

            // The first tick clears every drop.
            if (tick == 0)
            {
                spawned = 0;
                // UB: the lives are cleared through one Sint32 pointer stepped
                // a whole drop at a time, past the drop's other members.
#if FIX_POINTER_OUTSIDE_OBJECT
                for (i = 0; i != GEYSER_DROP_COUNT; i++)
                    PARTICLES[i].variant = -1;
#else
                {
                    Sint32 *life;

                    i    = 0;
                    life = &PARTICLES->variant;
                    for (; i != GEYSER_DROP_COUNT; i++)
                    {
                        *life  = -1;
                        life  += sizeof(PARTICLE) / sizeof(*life);
                    }
                }
#endif
            }

            // Djinn Storm and Djinn Blast step the palette three times a tick
            // from tick 8: toward the Mercury Djinn's, from tick 20 the Mars
            // Djinn's and from tick 32 the Jupiter Djinn's.
            if (mode == GEYSER_DJINN_STORM || mode == GEYSER_DJINN_BLAST)
            {
                for (i = 0; i != 3; i++)
                {
                    if (tick >= 8)
                    {
                        if (tick < 20)
                            btEffectStepPaletteToResource(
                                RESOURCE_MERCURY_DJINN_SHEET);
                        else if (tick < 32)
                            btEffectStepPaletteToResource(
                                RESOURCE_MARS_DJINN_SHEET);
                        else
                            btEffectStepPaletteToResource(
                                RESOURCE_JUPITER_DJINN_SHEET);
                    }
                }
            }

            // How many drops burst this tick.
            count = 0;
            if (mode == GEYSER_DJINN_BLAST)
            {
                if (tick == 0)
                    count = DJINN_BLAST_BURST;
                if (tick >= 1 && tick < 24)
                    count = DJINN_BLAST_STREAM;
            }
            else
            {
                if (tick == 0)
                    count = GEYSER_BURST;
                if (mode == GEYSER_DJINN_STORM || mode == GEYSER_DJINN_BLAST)
                {
                    if (tick >= 1 && tick < 24)
                        count = GEYSER_STREAM;
                }
            }
            for (i = 0; i != count; i++, spawned++)
            {
                Sint32 speed;
                Sint32 angle;

                drop    = &PARTICLES[spawned & (GEYSER_DROP_COUNT - 1)];
                speed   = (slRandom() & 1023) + 32;
                angle   = (slRandom() & 0x7fff) - DEGtoANG(90);
                drop->x = toFIXED(midpoint.x / 2);
                drop->y = toFIXED(108);
                if (mode == GEYSER_DJINN_BLAST)
                    drop->velocityX = (slSin(angle) * speed) >> 8;
                else
                    drop->velocityX = (slSin(angle) * speed) >> 6;
                drop->velocityY = -(slCos(angle) * speed * 2) >> 7;
                drop->variant   = (slRandom() & 7) + 48;
            }

            // Each drop falls, bounces off the floor at y 120, and is drawn
            // while it is on the canvas, its picture shrinking as it burns
            // down.
            drop = PARTICLES;
            for (i = 0; i != GEYSER_DROP_COUNT; i++, drop++)
            {
                if (drop->variant > 0)
                {
                    Sint32 x;
                    Sint32 y;

                    drop->variant--;
                    btParticleAdvanceWithGravity2D(
                        drop, 60, GeyserDropGravity[mode]);
                    y = FIXEDtoINT(drop->y);
                    if (y > 120)
                    {
                        drop->velocityY = -drop->velocityY / 2;
                    }
                    else if (drop->x >= 0 && (x = FIXEDtoINT(drop->x)) <= 126
                             && drop->y >= 0)
                    {
                        Sint32 size =
                            (drop->variant - GEYSER_DROP_SHRUNK_LIFE) / 8;

                        if (size < GeyserDropMinSizes[mode])
                            size = GeyserDropMinSizes[mode];
                        draw[i & 1](canvas,
                                    sparkPictures
                                        + BattleEffectMotePictures[size - 1],
                                    x - size / 2,
                                    y - size,
                                    size,
                                    size * 2);
                    }
                }
            }

            // The column, for the first 40 ticks.
            if (tick < GEYSER_DRAW_TICKS)
            {
                vertices          = slHeapAllocateEWRAM(512);
                column            = btRenderAllocateModelList(1);
                texture.logWidth  = 5;
                texture.logHeight = 5;
                texture.pixels    = state->sheet;
                column->scrollU   = (tick << 2) & 31;
                column->scrollV   = (tick << 1) & 31;
                slInitMatrix();
                slTranslate(INTtoFIXED(midpoint.x / 2 - CANVAS_SIZE / 2),
                            -toFIXED(16),
                            0);
                slRotX(GEYSER_TILT);
                // At half brightness, the Djinn's fading from tick 32.
                if (mode == GEYSER_PURGATORY)
                {
                    // Up on a sine in 16 ticks, held, and down again from tick
                    // 24.
                    if (tick < 16)
                        scale = slSin(tick * (TRIG_TURN / 64));
                    else if (tick < 24)
                        scale = toFIXED(1);
                    else
                        scale = slSin(tick * (TRIG_TURN / 64) - DEGtoANG(45));
                    shade = MODEL_SHADE_INVISIBLE / 2;
                }
                else if (mode == GEYSER_DJINN_STORM)
                {
                    // Wider every tick.
                    scale = tick * (toFIXED(1) / 16);
                    shade = MODEL_SHADE_INVISIBLE / 2;
                    if (tick > 31)
                        shade = 224 - (tick << 3);
                }
                else
                {
                    scale = toFIXED(1) / 4;
                    shade = MODEL_SHADE_INVISIBLE / 2;
                    if (tick > 31)
                        shade = 224 - (tick << 3);
                }
                column->kind     = MODEL_SHADED_ADDITIVE;
                column->shade    = shade;
                column->mesh     = GeyserMesh;
                column->texture  = &texture;
                column->vertices = vertices;
                slScale(scale * 2, toFIXED(7), scale * 2);
                btRenderTransformVertices(
                    BattleEffectOctagonBandCorners, vertices, 16);
                btRenderDrawModelList(column);
                slHeapRelease(column);
                slHeapRelease(vertices);
            }

            btCameraShake(4, 16);
            EFFECT_END_TICK(state);
        }
    }
    EFFECT_RELEASE_BLITTERS();
    slCloseEvent(btEffectTransferCanvas);
    btEffectEndCanvasLayer();
}

// Abilities: Djinn Stun.
void btEffectRunDjinnStun(BATTLE_EFFECT_PARM *args)
{
    btEffectRunStarSwarm(args, STAR_SWARM_DJINN_STUN);
}

// Abilities: Mystic Call.
void btEffectRunMysticCall(BATTLE_EFFECT_PARM *args)
{
    btEffectRunStarSwarm(args, STAR_SWARM_MYSTIC_CALL);
}

// Each target's slice of PARTICLES.
#define STARS_PER_TARGET  64
// Six targets' slices.
#define STAR_TOTAL        (6 * STARS_PER_TARGET)
// The stars of each target's swarm.
#define DJINN_STUN_STARS  16
#define MYSTIC_CALL_STARS 48
// A star is drawn STAR_LARGEST pixels wide at STAR_NEAR_DEPTH or nearer, a
// pixel less for every STAR_DEPTH_STEP deeper, down to 3.
#define STAR_LARGEST      9
#define STAR_NEAR_DEPTH   250
#define STAR_DEPTH_STEP   64
#define STAR_FAR_DEPTH    (STAR_NEAR_DEPTH + 6 * STAR_DEPTH_STEP)
// A star's speed: STAR_SPEED_MIN and a random part, masked by
// STAR_SPEED_RANDOM.
#define STAR_SPEED_MIN    128
#define STAR_SPEED_RANDOM 255

// Swarms of stars over the targets. Each target gets a swarm, eight ticks after
// the one before: its stars burst from a point that rises out of it, each
// turning about the point on one of four axes and drawn smaller the deeper it
// is, and from tick 24 they are pulled back into the point, each one gone once
// it has arrived. The palette steps through the Mercury, Mars and Jupiter
// Djinn's. Djinn Stun: 16 stars a target, the target flashes as its swarm
// starts, and the effect lasts 38 ticks and eight more for each target. Mystic
// Call: 48 stars, a flash at the start and 55 ticks later, 72 ticks in all.
void btEffectRunStarSwarm(BATTLE_EFFECT_PARM *args, Sint32 mode)
{
    BATTLE_EFFECT_STATE *state  = RamHeapSlots->battleEffect;
    void                *canvas = RamHeapSlots->battleCanvas;
    DRAW_RECTANGLE       draw[2];
    Sint32               target;
    Uint8               *sparkPictures = RamHeapSlots->battleSheet;
    Sint32               ticks;
    BATTLE_CAMERA       *camera;
    Sint32               tick;
    Sint32               i;
    SCREEN_POINT         screen;

    btEffectStartCanvasLayer(0);
    REG_BLDALPHA     = EFFECT_BLEND_ADD;
    state->fadeFrame = BACKGROUND_DARKEN_TICKS;
    state->fadeStep  = 0;
    btResourceLoadAndDecompress(
        RESOURCE_YELLOW_GLOW_SHEET, sparkPictures, 0, 0);
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                        EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                        BLITTER_ADDITIVE);
    draw[0] = RamHeapSlots->ramCode;
    if (mode == STAR_SWARM_DJINN_STUN)
        ticks = args->targetCount * 8 + 38;
    else
        ticks = 72;
    EFFECT_SET_TRANSFER(
        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
    slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);

    for (tick = 0; tick != ticks; tick++)
    {
        camera = RamHeapSlots->cameraState;

        // The first tick sets each target's point on it, rising, and every star
        // at its point with a random push across the floor.
        if (tick == 0)
        {
            for (i = 0; i != args->targetCount; i++)
            {
                MOTION_OBJECT *object =
                    btObjectGetStub(args->targets[i])->object;

                state->particles[i].x = object->x;
                state->particles[i].y = 0;
                state->particles[i].z = object->z;
                if (mode == STAR_SWARM_MYSTIC_CALL)
                {
                    state->particles[i].velocityX = 0;
                    state->particles[i].velocityY = toFIXED(1) / 2;
                }
                else
                {
                    state->particles[i].velocityX = -object->x / 40;
                    state->particles[i].velocityY = toFIXED(3);
                }
                state->particles[i].velocityZ = 0;
            }
            for (i = 0; i != STAR_TOTAL; i++)
            {
                PARTICLE *star   = &PARTICLES[i];
                Sint32    angle  = slRandom() & TRIG_ANGLE_MASK;
                Sint32    speed  = STAR_SPEED_RANDOM;

                // Each star flies off at a random angle and a random speed.
                speed           &= slRandom();
                SET_POSITION(star, 0, INTtoFIXED((slRandom() & 31) + 20), 0);
                speed           += STAR_SPEED_MIN;
                star->velocityX  = (slSin(angle) * speed) >> 5;
                star->velocityY  = 0;
                star->velocityZ  = (slCos(angle) * speed) >> 5;
                star->variant    = 0;
            }
            slWordsCopyEntry((void *)BG_PLTT,
                             slResourceGetTableEntry(RESOURCE_BLAST_SHEET),
                             SHEET_PALETTE_BYTES);
        }

        // Two palette steps a tick from tick 8.
        for (i = 0; i != 2; i++)
        {
            if (tick >= 8)
            {
                if (tick < 20)
                    btEffectStepPaletteToResource(RESOURCE_MERCURY_DJINN_SHEET);
                else if (tick < 32)
                    btEffectStepPaletteToResource(RESOURCE_MARS_DJINN_SHEET);
                else
                    btEffectStepPaletteToResource(RESOURCE_JUPITER_DJINN_SHEET);
            }
        }

        for (target = 0; target != args->targetCount; target++)
        {
            PARTICLE *point     = &state->particles[target];
            Sint32    startTick = target;
            Sint32    starCount;

            startTick *= 8;
            starCount  = DJINN_STUN_STARS;
            if (mode != STAR_SWARM_DJINN_STUN)
                starCount = MYSTIC_CALL_STARS;
            if (tick == startTick)
            {
                if (mode == STAR_SWARM_DJINN_STUN)
                    btEffectTintBattler(args->targets[target],
                                        SPRITE_COLOR_WHITE,
                                        POSE_DAMAGE,
                                        target,
                                        16);
                else
                    btEffectTintBattler(args->targets[target],
                                        SPRITE_COLOR_WHITE,
                                        TINT_KEEP,
                                        target,
                                        16);
            }
            if (tick == startTick + 55 && mode != STAR_SWARM_DJINN_STUN)
                btEffectTintBattler(args->targets[target],
                                    SPRITE_COLOR_WHITE,
                                    TINT_KEEP,
                                    target,
                                    16);

            // The swarm turns about its point, which rises from tick 4.
            slInitMatrix();
            slLookAtLoad(camera->eye, camera->focus);
            if (tick >= startTick + 4 && startTick < 44)
                btParticleAdvanceWithGravity3D(point, PARTICLE_DAMPING_NONE, 0);
            slMatrixTranslateVector(&point->x);

            // Each star turns about the point on one of four axes, faster the
            // later it is in the swarm.
            for (i = 0; i != starCount; i++)
            {
                PARTICLE *star = &PARTICLES[target * STARS_PER_TARGET + i];

                if (tick >= i / 8 + startTick && star->variant == 0)
                {
                    Sint32 size;

                    slPushMatrix();
                    switch ((target + i) & 3)
                    {
                        case 0:
                            slRotY(tick * (i + 8) * (TRIG_TURN / 2048));
                            break;
                        case 1:
                            slRotX(-tick * (i + 8) * (TRIG_TURN / 2048));
                            break;
                        case 2:
                            slRotZ(-tick * (i + 8) * (TRIG_TURN / 2048));
                            break;
                        case 3:
                            slRotX(-tick * (i + 8) * (TRIG_TURN / 2048));
                            slRotZ(-tick * (i + 8) * (TRIG_TURN / 2048));
                            break;
                    }
                    btEffectPosProjectPoint(&star->x, &screen);
                    screen.x >>= 1;
                    slPopMatrix();
                    CLAMP(screen.depth, STAR_NEAR_DEPTH, STAR_FAR_DEPTH);
                    size = STAR_LARGEST
                         - (screen.depth - STAR_NEAR_DEPTH) / STAR_DEPTH_STEP;
                    draw[0](canvas,
                            sparkPictures + BattleEffectMotePictures[size - 1],
                            screen.x - size / 2,
                            screen.y - size,
                            size,
                            size * 2);
                    btParticleAdvanceWithGravity3D(star, 60, 0);

                    // The pull back into the point; a star within four pixels
                    // of it across the floor is gone.
                    if (tick >= i / 8 + 24)
                    {
                        Sint32 dx        = -star->x >> 7;
                        Sint32 dy        = -star->y >> 7;
                        Sint32 dz        = -star->z >> 7;

                        star->velocityX += dx;
                        star->velocityY += dy;
                        star->velocityZ += dz;
                        star->velocityX  = star->velocityX * 62 / DAMPING_SCALE;
                        star->velocityY  = star->velocityY * 62 / DAMPING_SCALE;
                        star->velocityZ  = star->velocityZ * 62 / DAMPING_SCALE;
                        if ((dx >= -2047 && dx <= 2047)
                            && (dz >= -2047 && dz <= 2047))
                            star->variant = -1;
                    }
                }
            }
        }

        btCameraShake(4, 16);
        EFFECT_END_TICK(state);
    }

    slCloseEvent(btEffectTransferCanvas);
    slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
    btEffectEndCanvasLayer();
}

// Unused: nothing calls it. Opens the canvas layer added over the battle,
// darkens the background behind it, and plays the column of bubbles.
UNUSED void btEffectStartBubbleColumn(BATTLE_EFFECT_PARM *args)
{
    BATTLE_EFFECT_STATE *state = RamHeapSlots->battleEffect;

    btEffectStartCanvasLayer(0);
    REG_BLDCNT       = BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
    REG_BLDALPHA     = EFFECT_BLEND_ADD;
    state->fadeFrame = BACKGROUND_DARKEN_TICKS;
    state->fadeStep  = 0;
    btEffectRunBubbleColumn(args);
}

#define BUBBLE_COLUMN_BUBBLES 256
#define BUBBLE_TICKS          60
// The bubbles, in the map cell buffer: each keeps its picture in z and its life
// in variant, -1 once it has left the top of the canvas.
#define BUBBLES               ((PARTICLE *)(RamMapMetatileBuffer + 20480))
// A bubble's variant while it floats: any value from 0 up.
#define BUBBLE_FLOATING       32

// Unused: only btEffectStartBubbleColumn plays it. A column of bubbles. On the
// first tick 256 glowing ovals of random size appear below the canvas; for 60
// ticks they float up and drift sideways, drawn with the max blitter in the
// blue beam's palette, and each one is gone once it has risen past the top.
// From tick 18 the targets flash one by one, eight ticks apart, each with the
// recovery sound.
void btEffectRunBubbleColumn(BATTLE_EFFECT_PARM *args)
{
    void                *canvas = RamHeapSlots->battleCanvas;
    BATTLE_EFFECT_STATE *state  = RamHeapSlots->battleEffect;
    // LEFTOVER(frame): draw[1], the idle half of the pair; as one
    // DRAW_RECTANGLE.
    DRAW_RECTANGLE       draw[2];
    Sint32               tick;
    Sint32               i;
    PARTICLE            *bubble;

    // Each tick the transfer event copies the canvas to the screen and fades it
    // by half.
    slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);
    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
    draw[0] = RamHeapSlots->ramCode;

    // The blue beam's palette colours the bubble pictures.
    slWordsCopyEntry((void *)BG_PLTT,
                     slResourceGetTableEntry(RESOURCE_BLUE_BEAM_SHEET),
                     SHEET_PALETTE_BYTES);
    btResourceLoadAndDecompress(
        RESOURCE_BUBBLE_ANIMATION_SHEET, state->sheet, 0, 0);

    for (tick = 0; tick != BUBBLE_TICKS; tick++)
    {
        // The first tick scatters every bubble below the bottom left.
        if (tick == 0)
        {
            PARTICLE *spawn = BUBBLES;

            for (i = 0; i != BUBBLE_COLUMN_BUBBLES; i++)
            {
                spawn->x         = toFIXED(slRandom() & 127);
                spawn->y         = INTtoFIXED((slRandom() & 127) + 120);
                spawn->velocityX = ((slRandom() & 31) - 16) << 13;
                spawn->velocityY = (8 - (slRandom() & 31)) << 12;
                spawn->z         = (slRandom() & 7) + 5;
                spawn->variant   = BUBBLE_FLOATING;
                spawn++;
            }
        }

        // Draw each bubble centred on its place, let it rise, and drop it once
        // it is wholly above the canvas.
        bubble = BUBBLES;
        for (i = 0; i != BUBBLE_COLUMN_BUBBLES; i++)
        {
            if (bubble->variant >= 0)
            {
                Sint32 picture = bubble->z;
                Uint8 *src     = state->sheet + BubbleColumnPictures[picture];
                Sint32 centerX = FIXED_INTEGER_PART(bubble->x);
                Uint8  width   = BubbleColumnPictureWidths[picture];
                Sint32 x       = centerX - (width >> 1);
                Sint32 centerY = FIXED_INTEGER_PART(bubble->y);
                Uint8  height  = BubbleColumnPictureHeights[picture];

                draw[0](canvas, src, x, centerY - (height >> 1), width, height);
                btParticleAdvanceWithGravity2D(bubble, 63, -toFIXED(1) / 4);
                if (bubble->y < -toFIXED(BubbleColumnPictureHeights[picture]))
                    bubble->variant = -1;
            }
            bubble++;
        }

        // The targets flash in turn from tick 18; the first hit lets the battle
        // show the damage.
        for (i = 0; i != args->targetCount; i++)
        {
            if (tick == i * 8 + 18)
            {
                if (i == 0)
                {
                    btEffectTintBattler(
                        args->targets[i], SPRITE_COLOR_WHITE, TINT_KEEP, i, 16);
                    EFFECT_SHOW_DAMAGE(SE_RECOVERY);
                    slSoundPlayStub(SE_RECOVERY);
                }
                else
                {
                    slSoundPlayStub(SE_RECOVERY);
                    btEffectTintBattler(
                        args->targets[i], SPRITE_COLOR_WHITE, TINT_KEEP, i, 16);
                }
            }
        }

        EFFECT_END_TICK(state);
    }

    slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
    slCloseEvent(btEffectTransferCanvas);
    btEffectEndCanvasLayer();
}

// Coatlicue's summon.

// The backdrop's colour on each screen line, which DMA writes in the HBlank
// before the line: from BATTLE_VIEW_TOP - 1 a gradient over the battle view,
// each channel a level darker every so many lines, blue and green starting
// above red, all lifted by `lift`; black below it.
#define GRADIENT_BLUE_LIFT  32
#define GRADIENT_GREEN_LIFT 16
#define FILL_GRADIENT(table, i, lift, c)                                       \
    do                                                                         \
    {                                                                          \
        for (; i != BATTLE_VIEW_BOTTOM - 1; i++)                               \
        {                                                                      \
            Sint32 t_ = i - (BATTLE_VIEW_TOP - 1);                             \
            Sint32 b_ =                                                        \
                (lift) - t_ / GRADIENT_BLUE_LINES + GRADIENT_BLUE_LIFT;        \
            Sint32 g_ =                                                        \
                (lift) - t_ / GRADIENT_GREEN_LINES + GRADIENT_GREEN_LIFT;      \
            Sint32 r_ = (lift) - t_ / GRADIENT_RED_LINES;                      \
            if (b_ < 0)                                                        \
                b_ = 0;                                                        \
            if (b_ > RGB_LEVEL_MAX)                                            \
                b_ = RGB_LEVEL_MAX;                                            \
            if (g_ < 0)                                                        \
                g_ = 0;                                                        \
            if (g_ > RGB_LEVEL_MAX)                                            \
                g_ = RGB_LEVEL_MAX;                                            \
            if (r_ < 0)                                                        \
                r_ = 0;                                                        \
            if (r_ > RGB_LEVEL_MAX)                                            \
                r_ = RGB_LEVEL_MAX;                                            \
            c        = RGB(r_, g_, b_);                                        \
            *table++ = c;                                                      \
        }                                                                      \
        for (; i != DISPLAY_HEIGHT; i++)                                       \
        {                                                                      \
            *table++ = 0;                                                      \
        }                                                                      \
    } while (0)

// Draws bubble picture n of the copy at `base`, centred on (x, y).
#define BLIT_BUBBLE(base, n, x, y)                                             \
    do                                                                         \
    {                                                                          \
        Uint8 *src_ = state->sheet + (base) + CoatlicuePictures[n];            \
        Uint8  w_   = CoatlicuePictureWidths[n];                               \
        Sint32 x_   = (x) - (w_ >> 1);                                         \
        Uint8  h_   = CoatlicuePictureHeights[n];                              \
        blit[0](canvas, src_, x_, (y) - (h_ >> 1), w_, h_);                    \
    } while (0)

// Draws a rising bubble, moves it on, and drops it once it has left the top of
// the canvas.
#define DRAW_BUBBLE(p)                                                         \
    do                                                                         \
    {                                                                          \
        Sint32 n_ = (p)->z;                                                    \
        {                                                                      \
            Uint8 *src_ = state->sheet + COATLICUE_BUBBLE_PICTURES             \
                        + CoatlicuePictures[n_];                               \
            Sint32 x0_ = FIXED_INTEGER_PART((p)->x);                           \
            Uint8  w_  = CoatlicuePictureWidths[n_];                           \
            Sint32 x_  = x0_ - (w_ >> 1);                                      \
            Sint32 y_  = FIXED_INTEGER_PART((p)->y);                           \
            Uint8  h_  = CoatlicuePictureHeights[n_];                          \
            blit[0](canvas, src_, x_, y_ - (h_ >> 1), w_, h_);                 \
        }                                                                      \
        btParticleAdvanceWithGravity2D(p, 63, -toFIXED(1) / 4);                \
        if ((p)->y < -toFIXED(CoatlicuePictureHeights[n_]))                    \
        {                                                                      \
            (p)->variant = -1;                                                 \
        }                                                                      \
    } while (0)

// Coatlicue's pictures in the effect's sprite sheet: CogTexture's quarter
// mirrored into a whole cog, 128 by 128; ScaleTexture, 128 by 16; then
// BubbleAnimationSheet's fifteen pictures and a copy of them at half
// brightness.
#define COATLICUE_COG             0
#define COATLICUE_SCALES          (128 * 128)
#define COATLICUE_BUBBLE_PICTURES (COATLICUE_SCALES + 128 * 16)
#define BUBBLE_SHEET_BYTES        3000
#define BUBBLE_PICTURE_COUNT      15
#define COATLICUE_DIM_BUBBLE_PICTURES                                          \
    (COATLICUE_BUBBLE_PICTURES + BUBBLE_SHEET_BYTES)
// The coils' band in the map cell buffer, past the fire ring's texture: its
// corners, two for each of its segments, and its mesh.
#define COATLICUE_COIL_CORNERS     (RamMapMetatileBuffer + 17408)
#define COATLICUE_COIL_MESH        (RamMapMetatileBuffer + 18432)
#define COATLICUE_COIL_SEGMENTS    32
// Coatlicue's figure, CoatlicueTiles: twelve 32x32 sprites, three across.
#define COATLICUE_SPRITES          12
#define COATLICUE_COLUMNS          3
#define COATLICUE_SPRITE_SIZE      32
#define COATLICUE_BUBBLE_COUNT     384
// The bubbles of the cloud scattered at COATLICUE_SCATTER_TICK, the only ones
// drawn once the cloud forms, and after them those of the stream from the cog's
// swell, one a tick.
#define COATLICUE_CLOUD_BUBBLES    80
#define COATLICUE_STREAM_BUBBLES   24
// A bubble of the cloud is drawn at its kind's own picture at this depth, six
// pictures smaller for every COATLICUE_CLOUD_DEPTH_STEP deeper.
#define COATLICUE_CLOUD_NEAR_DEPTH 228
#define COATLICUE_CLOUD_DEPTH_STEP 50
// The bursts, columns of bubbles rising from the floor, each tick in
// CoatlicueBurstTicks, in the state's particles.
#define COATLICUE_BURSTS           9
#define COATLICUE_BURST_BUBBLES    7
// Pressing A or B up to COATLICUE_LAST_SKIP_TICK whitens the canvas over
// COATLICUE_SKIP_TICKS and ends the summon.
#define COATLICUE_SKIP_TICKS       18
#define COATLICUE_LAST_SKIP_TICK   581
// The canvas's level as it flashes.
#define COATLICUE_FLASH_LEVEL      47
// Coatlicue comes in: a white flash the tick before the cog swells, her cyan
// silhouette from COATLICUE_SILHOUETTE_TICK and her figure placed from
// COATLICUE_FIGURE_TICK. From COATLICUE_FLARE_TICK the backdrop flares to
// COATLICUE_BACKDROP_FLARE, settling back from COATLICUE_SETTLE_TICK, while her
// colours go white, pale cyan from COATLICUE_PALE_TICK and her own from
// COATLICUE_OWN_COLORS_TICK. She drifts down for COATLICUE_DRIFT_TICKS from
// COATLICUE_DRIFT_TICK, and her colours brighten from COATLICUE_BRIGHTEN_TICK.
#define COATLICUE_SILHOUETTE_TICK  282
#define COATLICUE_FIGURE_TICK      292
#define COATLICUE_FLARE_TICK       300
#define COATLICUE_SCATTER_TICK     COATLICUE_COG_FADE_TICK
#define COATLICUE_SETTLE_TICK      312
#define COATLICUE_PALE_TICK        316
#define COATLICUE_OWN_COLORS_TICK  338
#define COATLICUE_DRIFT_TICK       396
#define COATLICUE_DRIFT_TICKS      112
#define COATLICUE_BRIGHTEN_TICK    520
#define COATLICUE_BACKDROP_FLARE   14
// How far the cog and the fire ring lean back, the cog at last
// COATLICUE_TILT_MIN; and how far the cog is rolled while it spins up.
#define COATLICUE_TILT             4000
#define COATLICUE_TILT_MIN         3000
#define COATLICUE_COG_ROLL         74752
// The cog of light appears at COATLICUE_COG_TICK, fading in over eight ticks
// and growing over 64 from a quarter of its size to COATLICUE_COG_SCALE; at
// COATLICUE_COG_SWELL_TICK it swells over 16 more to COATLICUE_COG_SCALE_MAX,
// leaning back to COATLICUE_TILT_MIN a 1024th of a turn a tick, and from
// COATLICUE_COG_FADE_TICK it fades away.
#define COATLICUE_COG_TICK         210
#define COATLICUE_COG_SWELL_TICK   274
#define COATLICUE_COG_FADE_TICK    310
#define COATLICUE_COG_SCALE        55536
#define COATLICUE_COG_SCALE_MAX    85536
#define COATLICUE_COG_GROWTH       ((COATLICUE_COG_SCALE - toFIXED(1) / 4) / 64)
#define COATLICUE_COG_SWELL                                                    \
    ((COATLICUE_COG_SCALE_MAX - COATLICUE_COG_SCALE) / 16)
// The cog's glows about her each grow to full size over 22 ticks.
#define COATLICUE_GLOW_GROWTH        (toFIXED(1) / 22)
// The cloud of bubbles is drawn squashed: about 0.85 of its size across, 0.69
// high and 0.42 deep. The bubbles gather into it at COATLICUE_CLOUD_TICK; it
// spins from COATLICUE_SPIN_TICK, narrows from COATLICUE_NARROW_TICK to nothing
// across at COATLICUE_FLIP_TICK, where it flips over as the fire ring flashes
// about her, and at COATLICUE_FLING_TICK she leaves and it is flung away,
// stretching across from a 16th of its width by COATLICUE_FLING_STRETCH a tick.
#define COATLICUE_CLOUD_WIDTH_SCALE  55536
#define COATLICUE_CLOUD_HEIGHT_SCALE 45536
#define COATLICUE_CLOUD_DEPTH_SCALE  27768
#define COATLICUE_CLOUD_TICK         360
#define COATLICUE_SPIN_TICK          454
#define COATLICUE_SWIRL_TICK         (COATLICUE_SPIN_TICK + 12)
#define COATLICUE_NARROW_TICK        486
#define COATLICUE_FLIP_TICK          518
#define COATLICUE_FLING_TICK         540
#define COATLICUE_FLING_STRETCH      1500
// The cloud hangs this many pixels below its place until it spins, and once
// flipped 16.
#define COATLICUE_CLOUD_DROP         80
#define COATLICUE_FLIPPED_DROP       16
// The fire ring's flashes at CoatlicueRingTicks, as it shines at
// CoatlicueFlashTicks (the ticks COATLICUE_FLASH_TICK, COATLICUE_FLASH_GAP
// apart, each with its sound), the cog's glows at CoatlicueGlowTicks, and the
// two coils of scaled water.
#define COATLICUE_FLASH_TICK         498
#define COATLICUE_FLASH_GAP          5
// Nothing of the fire ring or the glows comes before its first flash,
// CoatlicueRingTicks' first; each flash or shine lasts COATLICUE_RING_TICKS,
// each glow COATLICUE_GLOW_TICKS.
#define COATLICUE_FIRST_RING_TICK    81
#define COATLICUE_RING_TICKS         10
#define COATLICUE_GLOW_TICKS         100
#define COATLICUE_RINGS              4
#define COATLICUE_FLASHES            3
#define COATLICUE_GLOWS              3
// As it shines the fire ring brightens COATLICUE_FLASH_SHADE_STEP a tick from
// COATLICUE_FLASH_SHADE, to its full light from its fourth tick.
#define COATLICUE_FLASH_SHADE        (-56)
#define COATLICUE_FLASH_SHADE_STEP   16
#define COATLICUE_COILS              2
// Each coil leans forward by COATLICUE_COIL_TILT as it starts, the second at
// COATLICUE_SECOND_COIL_START, and leans back COATLICUE_COIL_TILT_SPEED a tick.
// The second sweeps in from 48 pixels left a pixel a tick from
// COATLICUE_COIL_SWEEP_TICK, to 16 pixels left.
#define COATLICUE_COIL_TILT          3000
#define COATLICUE_COIL_TILT_SPEED    22
#define COATLICUE_SECOND_COIL_START  82
#define COATLICUE_COIL_SWEEP_TICK    128
// From COATLICUE_COIL_SHRINK_TICK the coils shrink away a 16th a tick from
// COATLICUE_COIL_SHRINK_SCALE, the second from COATLICUE_SECOND_COIL_EXTRA
// more, each gone below a quarter.
#define COATLICUE_COIL_SHRINK_TICK   294
#define COATLICUE_COIL_SHRINK_SCALE  75536
#define COATLICUE_SECOND_COIL_EXTRA  26384
// The healing's ticks after the summon, and how far toward blue it lifts the
// battle background.
#define COATLICUE_WASH_TICKS         60
#define COATLICUE_WASH_COGS          3
#define COATLICUE_WASH_BLUE          11

#define COATLICUE_TICKS              602 // ticks of the summon after its opening

// Coatlicue: the battle gives way to deep blue, where two coils of scaled water
// turn and a ring of light flashes. From tick 210 a cog of light rises; a white
// flash at 273 brings Coatlicue in as a cyan silhouette among rising bubbles,
// and she takes her colours. The bubbles gather into a cloud that spins,
// flashes three times and is flung away as she leaves; then three cogs of blue
// light rise over the party, and each target flashes as it is healed. A or B
// skips the summon.
//
// Abilities: Coatlicue.
void btEffectRunCoatlicue(BATTLE_EFFECT_PARM *args)
{
    Uint8               *canvas;
    BATTLE_EFFECT_STATE *state;
    Uint8               *sprites;
    Uint8               *cellBuf = MapGridMetatileBuffer;
    // LEFTOVER(frame): blit[1], the idle half of the pair; as one
    // DRAW_RECTANGLE.
    DRAW_RECTANGLE       blit[2];
    VECTOR2              grid;
    Sint32               skip;
    Uint16              *table;
    Sint32               tick;
    Sint32               i;
    Sint32               k;
    Sint32               bandX;
    Sint32               lift;
    Sint32               color;
    Sint32               scale;
    Sint32               shade;
    Sint32               rise;
    Sint32               spin;
    // FAKEMATCH(temporary): zero, 0 held in a local; as 0 at its uses.
    Sint32               zero;
    Uint8               *coilMesh = COATLICUE_COIL_MESH;
    Sint16               units[UNIT_MAX];
    FIXED                placement[4];
    SCALE                figureScale;
    SCREEN_POINT         bubbleScreen;
    MODEL_TEXTURE        texture;
    MODEL_TEXTURE        washTexture;
    SPR                 *sprite;
    PARTICLE            *bubble;

    canvas  = RamHeapSlots->battleCanvas;
    state   = RamHeapSlots->battleEffect;
    sprites = RamHeapSlots->battleSheet;
    btEffectConfigureEffectDisplay();
    btEffectStartCanvasLayer(0);
    btEffectFillWhiteBand();
    state->transferMode = CANVAS_COPY;
    slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);
    // The white band sweeps in over the battle, four pixels a tick.
    bandX = -80;
    for (tick = 0; tick != 27; tick++)
    {
        bandX    += 4;
        REG_BG2X  = bandX << 8;
        EFFECT_PRESENT_CANVAS(state);
    }
    zero = 0;
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
    blit[0] = RamHeapSlots->ramCode;
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sprites, 0, 0);
    EFFECT_SET_TRANSFER(
        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
    table = state->backdropLines;
    lift  = -8;
    color = 0;
    for (i = 0; i != BATTLE_VIEW_TOP - 1; i++)
    {
        *table++ = color;
    }
    FILL_GRADIENT(table, i, lift, color);
    slSetEvent(btEffectArmPaletteHBlankDMA, EVENT_PASS_VBLANK + 126);
    skip = 0;
    btMeshBuildCylinderBand((MESH_VERTEX *)COATLICUE_COIL_CORNERS,
                            (MESH_TRIANGLE *)coilMesh,
                            COATLICUE_COIL_SEGMENTS);
    units[0] = BATTLE_UNIT_LIST_END;
    btActorSpawnObjectsForListStub(units, 0);
    {
        Uint8 *tiles = slResourceGetTableEntry(RESOURCE_COATLICUE_TILES);

        slWordsCopy((void *)OBJ_PLTT, tiles, OBJ_PLTT_SIZE);
        slDecompressTaggedLZ(tiles + OBJ_PLTT_SIZE, cellBuf);
        {
            Uint8 *cells;

            i     = 0;
            cells = MapGridMetatileBuffer;
            for (; i != COATLICUE_SPRITES; cells += OBJ_32X32_8BPP_BYTES, i++)
            {
                sprite = btEffectSpriteCreateWithTiles(
                    32, 32, OBJ_SIZE_32X32 | OBJ_256_COLORS, 0);
                sprite->image.priority = 2;
                state->sprites[i]      = sprite;
                slWordsCopy(
                    (void *)OBJ_TILES(sprite), cells, OBJ_32X32_8BPP_BYTES);
            }
        }
    }
    btGraphicsLoadGreyRamp();
    btResourceLoadAndDecompress(RESOURCE_COG_TEXTURE, cellBuf, 0, 0);
    btPictureMirrorIntoQuadrants(cellBuf, state->sheet + COATLICUE_COG, 64, 64);
    btResourceLoadAndDecompress(
        RESOURCE_SCALE_TEXTURE, state->sheet + COATLICUE_SCALES, 0, 0);
    {
        Uint8 *src = state->sheet + COATLICUE_BUBBLE_PICTURES;

        btResourceLoadAndDecompress(RESOURCE_BUBBLE_ANIMATION_SHEET, src, 0, 0);
        for (i = 0; i != BUBBLE_SHEET_BYTES; i++)
        {
            state->sheet[COATLICUE_DIM_BUBBLE_PICTURES + i] = src[i] >> 1;
        }
    }
    btResourceLoadAndDecompress(RESOURCE_FIRE_RING_TEXTURE, cellBuf, 0, 0);
    IO_WRITE_QUEUE_PUSH((Uint32)&REG_DISPCNT,
                        DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON
                            | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON
                            | DISPCNT_WIN1_ON,
                        IO_WRITE_HALFWORD);
    ProjectionWork.centerY = SUMMON_PROJECTION_CENTER_Y;
    REG_BG2PA              = Q_8_8(0.5);
    REG_BG2X               = 0;
    REG_BLDCNT   = BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    for (tick = 0; tick != COATLICUE_TICKS; tick++)
    {
        // A 128th of a turn a tick.
        spin = ((tick - 1) << 9) + TRIG_TURN / 128;
        if ((PerWork.repeat & (KEY_A | KEY_B))
            && tick <= COATLICUE_LAST_SKIP_TICK && skip == 0)
        {
            skip = 1;
        }
        // Once skipped, the canvas whitens four levels a tick.
        if (skip > 0)
        {
            Sint32 *value = &state->transferValue;
            Sint32  fill  = CANVAS_FILL_WORD(skip) << 2;

            *value        = fill;
            if (fill > CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST))
            {
                *value = CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST);
            }
            state->transferMode = CANVAS_COPY_AND_CLEAR;
            if (++skip == COATLICUE_SKIP_TICKS + 1)
            {
                break;
            }
        }
        if (tick == 0)
        {
            for (i = 0; i != COATLICUE_BUBBLE_COUNT; i++)
            {
                BUBBLES[i].variant = -1;
            }
            for (i = 0; i != ARRAY_COUNT(state->particles); i++)
            {
                state->particles[i].variant = -1;
            }
            grid.x = toFIXED(88);
            grid.y = toFIXED(36);
            EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
        }
        // The canvas flashes as the second coil comes in and as the cog of
        // light appears, and each step after has its sound: the cog swelling,
        // the cloud scattering, her colours paling, the cloud's spin, the fire
        // ring's three flashes about her, her colours brightening and her
        // leaving.
        if (tick == COATLICUE_SECOND_COIL_START)
        {
            slWordsFillEntry(
                canvas, CANVAS_BYTES, CANVAS_FILL_WORD(COATLICUE_FLASH_LEVEL));
            slSoundPlayStub(SE_PSYNERGY_START);
        }
        if (tick == COATLICUE_COG_TICK)
        {
            slWordsFillEntry(
                canvas, CANVAS_BYTES, CANVAS_FILL_WORD(COATLICUE_FLASH_LEVEL));
            slSoundPlayStub(SE_PSYNERGY_START);
        }
        if (tick == COATLICUE_COG_SWELL_TICK)
        {
            slSoundPlayStub(SE_DJINNI_SET);
        }
        if (tick == COATLICUE_SCATTER_TICK)
        {
            slSoundPlayStub(SE_CURSE_FALL);
        }
        if (tick == COATLICUE_PALE_TICK)
        {
            slSoundPlayStub(SE_CAST);
        }
        if (tick == COATLICUE_SWIRL_TICK)
        {
            slSoundPlayStub(SE_SWIRL);
        }
        if (tick == COATLICUE_FLASH_TICK)
        {
            slSoundPlayStub(SE_CAST);
        }
        if (tick == COATLICUE_FLASH_TICK + COATLICUE_FLASH_GAP)
        {
            slSoundPlayStub(SE_CAST);
        }
        if (tick == COATLICUE_FLASH_TICK + 2 * COATLICUE_FLASH_GAP)
        {
            slSoundPlayStub(SE_CAST);
        }
        if (tick == COATLICUE_BRIGHTEN_TICK)
        {
            slSoundPlayStub(SE_POWER_UP);
        }
        if (tick == COATLICUE_FLING_TICK)
        {
            slSoundPlayStub(SE_SOL_SANCTUM_LIGHT_UP);
        }
        // The backdrop brightens a level every 32 ticks until it is 8 up; it
        // flares from COATLICUE_FLARE_TICK, settles back from
        // COATLICUE_SETTLE_TICK, and brightens from the fling. DEAD: tick never
        // reaches 1999999, so the test always passes; the ROM keeps its load
        // and compare.
        if (tick <= 1999999)
        {
            Uint16 *row        = state->backdropLines;
            Sint32  brightness = tick / 32 - 8;

            if (brightness > 8)
            {
                brightness = 8;
            }
            color = 0;
            for (i = 0; i != BATTLE_VIEW_TOP - 1; i++)
            {
                *row++ = color;
            }
            if (tick >= COATLICUE_FLING_TICK)
            {
                brightness = (tick - COATLICUE_FLING_TICK) / 2 + 8;
            }
            else if (tick >= COATLICUE_SETTLE_TICK)
            {
                brightness = COATLICUE_BACKDROP_FLARE
                           - (tick - COATLICUE_SETTLE_TICK) / 4;
                if (brightness <= 7)
                {
                    brightness = 8;
                }
            }
            else if (tick >= COATLICUE_FLARE_TICK)
            {
                brightness += (tick - COATLICUE_FLARE_TICK) / 2;
                if (brightness > COATLICUE_BACKDROP_FLARE)
                {
                    brightness = COATLICUE_BACKDROP_FLARE;
                }
            }
            i = BATTLE_VIEW_TOP - 1;
            FILL_GRADIENT(row, i, brightness, color);
        }
        // From COATLICUE_SILHOUETTE_TICK to the flare every sprite colour is
        // one cyan, brightening: her silhouette. Green starts at level 14 and
        // rises a level every two ticks, blue at 29 and a level a tick.
        if ((Uint32)(tick - COATLICUE_SILHOUETTE_TICK)
            <= COATLICUE_FLARE_TICK - 1 - COATLICUE_SILHOUETTE_TICK)
        {
            Sint32  green = (tick - COATLICUE_SILHOUETTE_TICK) / 2 + 14;
            Uint16 *dest  = (Uint16 *)OBJ_PLTT;
            Sint32  blue  = tick - (COATLICUE_SILHOUETTE_TICK - 29);
            Uint32  color;

            if (green > RGB_LEVEL_MAX)
            {
                green = RGB_LEVEL_MAX;
            }
            if (blue > RGB_LEVEL_MAX)
            {
                blue = RGB_LEVEL_MAX;
            }
            i     = 0;
            color = RGB(0, green, blue);
            for (; i != OBJ_PLTT_SIZE / 2; i++)
            {
                *dest++ = color;
            }
        }
        // From the flare every sprite colour steps two levels a tick toward
        // Coatlicue's own, lifted by redLift, greenLift and blueLift: first to
        // white, from COATLICUE_PALE_TICK to a pale cyan, and from
        // COATLICUE_OWN_COLORS_TICK to her colours.
        if (tick >= COATLICUE_FLARE_TICK)
        {
            Uint16 *src     = slResourceGetTableEntry(RESOURCE_COATLICUE_TILES);
            Uint16 *dest    = (Uint16 *)OBJ_PLTT;
            Sint32  redLift = RGB_LEVEL_MAX;
            Sint32  greenLift = RGB_LEVEL_MAX;
            Sint32  blueLift  = 15;

            if (tick >= COATLICUE_PALE_TICK)
            {
                redLift   = 4;
                greenLift = 12;
                blueLift  = 16;
            }
            if (tick >= COATLICUE_OWN_COLORS_TICK)
            {
                redLift   = 0;
                greenLift = 0;
                blueLift  = 0;
            }
            for (i = 0; i != OBJ_PLTT_SIZE / 2; i++, src++, dest++)
            {
                Sint32 blue      = RGB_BLUE(*dest);
                Sint32 green     = RGB_GREEN(*dest);
                Sint32 red       = RGB_RED(*dest);
                Sint32 goalBlue  = RGB_BLUE(*src) + blueLift;
                Sint32 goalGreen = RGB_GREEN(*src) + greenLift;
                Sint32 goalRed   = RGB_RED(*src) + redLift;

                if (blue < goalBlue - 1)
                {
                    blue += 2;
                }
                else if (blue > goalBlue + 1)
                {
                    blue -= 2;
                }
                if (green < goalGreen - 1)
                {
                    green += 2;
                }
                else if (green > goalGreen + 1)
                {
                    green -= 2;
                }
                if (red < goalRed - 1)
                {
                    red += 2;
                }
                else if (red > goalRed + 1)
                {
                    red -= 2;
                }
                if (blue > RGB_LEVEL_MAX)
                {
                    blue = RGB_LEVEL_MAX;
                }
                if (green > RGB_LEVEL_MAX)
                {
                    green = RGB_LEVEL_MAX;
                }
                if (red > RGB_LEVEL_MAX)
                {
                    red = RGB_LEVEL_MAX;
                }
                if (blue < 0)
                {
                    blue = 0;
                }
                if (green < 0)
                {
                    green = 0;
                }
                if (red < 0)
                {
                    red = 0;
                }
                *dest = RGB(red, green, blue);
            }
        }
        // From COATLICUE_BRIGHTEN_TICK her colours brighten, red fastest and
        // blue slowest.
        if (tick >= COATLICUE_BRIGHTEN_TICK)
        {
            Sint32  lift = tick - COATLICUE_BRIGHTEN_TICK;
            Uint16 *src  = slResourceGetTableEntry(RESOURCE_COATLICUE_TILES);
            Uint16 *dest = (Uint16 *)OBJ_PLTT;
            Sint32  half;

            i    = 0;
            half = lift / 2;
            for (; i != OBJ_PLTT_SIZE / 2; i++, src++, dest++)
            {
                Sint32 blue;
                Sint32 green;
                Sint32 red;

                red   = RGB_RED(*src) + lift;
                green = RGB_GREEN(*src) + half;
                blue  = RGB_BLUE(*src) + lift / 4;

                if (red > RGB_LEVEL_MAX)
                {
                    red = RGB_LEVEL_MAX;
                }
                if (green > RGB_LEVEL_MAX)
                {
                    green = RGB_LEVEL_MAX;
                }
                if (blue > RGB_LEVEL_MAX)
                {
                    blue = RGB_LEVEL_MAX;
                }
                *dest = RGB(red, green, blue);
            }
        }
        // Her figure, twelve sprites, from COATLICUE_FIGURE_TICK: back in place
        // as the cloud forms, it drifts down a quarter pixel a tick for
        // COATLICUE_DRIFT_TICKS from COATLICUE_DRIFT_TICK and moves off 16
        // pixels a tick from the fling, drawn for five ticks more.
        if ((Uint32)(tick - COATLICUE_FIGURE_TICK)
            <= COATLICUE_FLING_TICK + 5 - COATLICUE_FIGURE_TICK)
        {
            figureScale  = CoatlicueUnitScale;
            placement[1] = toFIXED(255);
            placement[3] = zero;
            if (tick == COATLICUE_CLOUD_TICK)
            {
                grid.y = toFIXED(36);
            }
            if ((Uint32)(tick - COATLICUE_DRIFT_TICK)
                <= COATLICUE_DRIFT_TICKS - 1)
            {
                grid.y += toFIXED(1) / 4;
            }
            if (tick >= COATLICUE_FLING_TICK)
            {
                grid.y += toFIXED(16);
            }
            for (i = 0; i != COATLICUE_SPRITES; i++)
            {
                placement[0] =
                    toFIXED((i % COATLICUE_COLUMNS) * COATLICUE_SPRITE_SIZE)
                    + grid.x;
                placement[2] =
                    toFIXED((i / COATLICUE_COLUMNS) * COATLICUE_SPRITE_SIZE)
                    + grid.y;
                fdRenderApplyProjectedPlacementStub(
                    state->sprites[i], placement, (Sint32 *)&figureScale, 0);
            }
        }
        // The stream, from the cog's swell.
        {
            Sint32 age = tick - COATLICUE_COG_SWELL_TICK;
            if ((Uint32)age <= COATLICUE_STREAM_BUBBLES - 1)
            {
                PARTICLE *bubble = &(&BUBBLES[COATLICUE_CLOUD_BUBBLES])[age];
                {
                    Sint32 x  = INTtoFIXED((slRandom() & 15) + 52);

                    bubble->y = toFIXED(100);
                    bubble->x = x;
                }
                bubble->velocityX = ((slRandom() & 31) - 16) << 12;
                bubble->velocityY = -((slRandom() & 15) + 8) << 12;
                bubble->z         = (slRandom() & 7) + 5;
                bubble->variant   = BUBBLE_FLOATING;
            }
        }
        // The cloud, scattered as the cog fades.
        if (tick == COATLICUE_SCATTER_TICK)
        {
            PARTICLE *bubble = BUBBLES;

            for (i = 0; i != COATLICUE_CLOUD_BUBBLES; i++, bubble++)
            {
                bubble->x         = INTtoFIXED((slRandom() & 63) + 28);
                bubble->y         = INTtoFIXED(slRandom() % 80 + 56);
                bubble->velocityX = ((slRandom() & 31) - 16) << 12;
                bubble->velocityY = (8 - (slRandom() & 31)) << 12;
                bubble->z         = (slRandom() & 7) + 5;
                bubble->variant   = BUBBLE_FLOATING;
            }
        }
        for (k = 0; k != COATLICUE_BURSTS; k++)
        {
            if (tick == CoatlicueBurstTicks[k])
            {
                for (i = 0; i != COATLICUE_BURST_BUBBLES; i++)
                {
                    PARTICLE *bubble =
                        &state->particles[(k % COATLICUE_BURSTS)
                                              * COATLICUE_BURST_BUBBLES
                                          + i];

                    bubble->x = toFIXED(slRandom() % CoatlicueBurstSpreadX[k]
                                        + CoatlicueBurstX[k]);
                    bubble->y =
                        toFIXED((slRandom() & 3) + i * CoatlicueBurstSpacingY[k]
                                + CoatlicueBurstY[k]);
                    bubble->velocityX =
                        CoatlicueBurstVelocityX[k] * (toFIXED(1) / 16);
                    bubble->velocityY =
                        CoatlicueBurstVelocityY[k] * (toFIXED(1) / 16);
                    bubble->z = toFIXED((slRandom() & 3) + CoatlicueBurstZ[k]);
                    bubble->velocityZ =
                        CoatlicueBurstVelocityZ[k] * (toFIXED(1) / 64);
                    bubble->variant = zero;
                }
            }
        }
        // Until the cloud forms the bubbles rise on the canvas; then the cloud
        // turns as one body.
        if (tick < COATLICUE_CLOUD_TICK)
        {
            bubble = BUBBLES;

            for (i = 0; i != COATLICUE_BUBBLE_COUNT; i++, bubble++)
            {
                if (bubble->variant >= 0)
                {
                    DRAW_BUBBLE(bubble);
                }
            }
        }
        else
        {
            slInitMatrix();
            slTranslate(0, 0, toFIXED(256));
            if (tick >= COATLICUE_FLING_TICK)
            {
                slScale(tick * COATLICUE_FLING_STRETCH
                            - (COATLICUE_FLING_TICK * COATLICUE_FLING_STRETCH
                               - toFIXED(1) / 16),
                        toFIXED(1),
                        toFIXED(1));
            }
            else if (tick >= COATLICUE_FLIP_TICK)
            {
                slScale(0, 0, toFIXED(1));
            }
            else if (tick >= COATLICUE_NARROW_TICK)
            {
                Sint32 scale = COATLICUE_FLIP_TICK * (toFIXED(1) / 32)
                             - tick * (toFIXED(1) / 32);

                slScale(scale, scale, toFIXED(1));
            }
            if (tick >= COATLICUE_FLING_TICK)
            {
                slRotY(tick * (TRIG_TURN / 64));
            }
            else if (tick >= COATLICUE_FLIP_TICK)
            {
                slRotY(TRIG_TURN);
                slRotX(DEGtoANG(180));
            }
            else if (tick >= COATLICUE_SPIN_TICK)
            {
                // A 64th of a turn a tick, rocking as it turns.
                Sint32 turn = (tick - COATLICUE_SPIN_TICK) << 10;

                slRotY(turn);
                slRotX(slSin(turn) >> 3);
            }
            slScale(COATLICUE_CLOUD_WIDTH_SCALE,
                    COATLICUE_CLOUD_HEIGHT_SCALE,
                    COATLICUE_CLOUD_DEPTH_SCALE);
            if (tick == COATLICUE_CLOUD_TICK)
            {
                PARTICLE *bubble;

                if (skip == 0)
                {
                    EFFECT_SET_TRANSFER(state,
                                        CANVAS_COPY_AND_FADE,
                                        CANVAS_FADE_THREE_QUARTERS);
                }
                bubble = BUBBLES;
                for (i = 0; i != COATLICUE_BUBBLE_COUNT; i++, bubble++)
                {
                    bubble->variant = slRandom() & 3;
                    SET_POSITION(bubble,
                                 toFIXED(slRandom() % 160 - 80),
                                 INTtoFIXED(slRandom() % 160 + 48),
                                 toFIXED(slRandom() % 160 - 80));
                    bubble->velocityX = zero;
                    // Each rises half a pixel to a pixel and a half a tick, and
                    // a pixel more for the first kind, half as much for each
                    // after.
                    bubble->velocityY = (-((slRandom() & 63) + 32) << 10)
                                      - (1 << (16 - bubble->variant));
                    bubble->velocityZ = slRandom();
                }
            }
            if (tick == COATLICUE_FLING_TICK)
            {
                PARTICLE *bubble = BUBBLES;

                i                = 0;
                for (; i != COATLICUE_BUBBLE_COUNT; i++, bubble++)
                {
                    bubble->y         = zero;
                    bubble->velocityY = -((slRandom() & 63) + 32) << 15;
                }
            }
            {
                bubble = BUBBLES;

                for (i = 0; i != COATLICUE_CLOUD_BUBBLES; i++, bubble++)
                {
                    Sint32 picture;

                    if (bubble->variant < 0)
                    {
                        continue;
                    }
                    btEffectPosProjectPoint(bubble, &bubbleScreen);
                    bubbleScreen.depth =
                        FIXED_INTEGER_PART(
                            fdScreenPointCoordinates(&bubbleScreen)[2])
                        - COATLICUE_CLOUD_NEAR_DEPTH;
                    picture =
                        bubbleScreen.depth * 6 / COATLICUE_CLOUD_DEPTH_STEP
                        + CoatlicuePictureBias[bubble->variant];
                    if (picture < 0)
                    {
                        picture = 0;
                    }
                    if (picture > BUBBLE_PICTURE_COUNT - 1)
                    {
                        picture = BUBBLE_PICTURE_COUNT - 1;
                    }
                    {
                        Sint32 x = FIXED_INTEGER_PART(
                            fdScreenPointCoordinates(&bubbleScreen)[0]);

                        bubbleScreen.y = FIXED_INTEGER_PART(
                            fdScreenPointCoordinates(&bubbleScreen)[1]);
                        bubbleScreen.x = x + 60;
                    }
                    // The cloud hangs COATLICUE_CLOUD_DROP pixels low, rises a
                    // pixel a tick as it spins, and from the fling sweeps down
                    // the screen 16 pixels a tick.
                    if (tick >= COATLICUE_FLING_TICK)
                    {
                        bubbleScreen.y = bubbleScreen.y + (tick << 4)
                                       - (COATLICUE_FLING_TICK - 2) * 16;
                    }
                    else if (tick >= COATLICUE_FLIP_TICK)
                    {
                        bubbleScreen.y =
                            bubbleScreen.y + COATLICUE_FLIPPED_DROP;
                    }
                    else if (tick < COATLICUE_SPIN_TICK)
                    {
                        bubbleScreen.y = bubbleScreen.y + COATLICUE_CLOUD_DROP;
                    }
                    else
                    {
                        bubbleScreen.y =
                            bubbleScreen.y - tick
                            + (COATLICUE_SPIN_TICK + COATLICUE_CLOUD_DROP);
                    }
                    if (bubble->variant <= 1)
                    {
                        BLIT_BUBBLE(COATLICUE_BUBBLE_PICTURES,
                                    picture,
                                    bubbleScreen.x,
                                    bubbleScreen.y);
                    }
                    else
                    {
                        BLIT_BUBBLE(COATLICUE_DIM_BUBBLE_PICTURES,
                                    picture,
                                    bubbleScreen.x,
                                    bubbleScreen.y);
                    }
                    if (tick < COATLICUE_SPIN_TICK
                        || tick >= i / 16 + COATLICUE_FLING_TICK)
                    {
                        bubble->y += bubble->velocityY;
                    }
                }
            }
        }
        // Each burst rises as a column, its bubbles stacked from the lowest and
        // swaying, until its last has left the top.
        for (k = 0; k != COATLICUE_BURSTS; k++)
        {
            FIXED top = 0;

            for (i = 0; i != COATLICUE_BURST_BUBBLES; i++)
            {
                PARTICLE *rising =
                    &state->particles[k * COATLICUE_BURST_BUBBLES + i];

                if (state
                        ->particles[k * COATLICUE_BURST_BUBBLES
                                    + COATLICUE_BURST_BUBBLES - 1]
                        .variant
                    >= 0)
                {
                    Sint32 picture = BUBBLE_PICTURE_COUNT - 1
                                   - FIXED_INTEGER_PART(rising->z);
                    Sint32 x = FIXEDtoINT(
                        rising->x
                        + (slSin((tick - (i % COATLICUE_BURST_BUBBLES) * 8)
                                 * (TRIG_TURN / 64))
                           << 2));

                    if (i == 0)
                    {
                        top = rising->y;
                    }
                    if (picture < 0)
                    {
                        picture = 0;
                    }
                    {
                        Uint8 *src = state->sheet
                                   + COATLICUE_DIM_BUBBLE_PICTURES
                                   + CoatlicuePictures[picture];
                        Uint8  width  = CoatlicuePictureWidths[picture];
                        Sint32 left   = x - (width >> 1);
                        Sint32 topY   = FIXEDtoINT(top);
                        Uint8  height = CoatlicuePictureHeights[picture];

                        blit[0](canvas,
                                src,
                                left,
                                topY - (height >> 1),
                                width,
                                height);
                    }
                    btParticleAdvanceWithGravity3D(
                        rising, PARTICLE_DAMPING_NONE, 0);
                    if (rising->z < 0)
                    {
                        rising->z = zero;
                    }
                    if (i == COATLICUE_BURST_BUBBLES - 1
                        && rising->y
                               < -toFIXED(CoatlicuePictureHeights[picture]))
                    {
                        rising->variant = -1;
                    }
                    top = top + rising->z + toFIXED(8);
                }
            }
        }
        {
            void         *verts;
            Sint32        cogTick;
            RENDER_MODEL *model;

            verts             = slHeapAllocateEWRAM(512);
            model             = btRenderAllocateModelList(1);
            model->texture    = &texture;
            texture.logWidth  = 7;
            texture.logHeight = 7;
            model->mesh       = BattleEffectLargeSquareMesh;
            model->vertices   = verts;
            // The cog: it rises and grows as it fades in, spinning, then from
            // its swell rises and swells again, leaning back, and from
            // COATLICUE_COG_FADE_TICK fades away over eight ticks.
            cogTick           = tick - COATLICUE_COG_TICK;
            if ((Uint32)cogTick
                <= COATLICUE_COG_FADE_TICK + 7 - COATLICUE_COG_TICK)
            {
                Sint32 pitch;

                rise = tick * (toFIXED(3) / 8)
                     - COATLICUE_COG_TICK * (toFIXED(3) / 8);
                pitch = COATLICUE_TILT;
                if (rise > toFIXED(24))
                {
                    rise = toFIXED(24);
                }
                scale = (tick - COATLICUE_COG_TICK) * COATLICUE_COG_GROWTH
                      + toFIXED(1) / 4;
                if (scale > COATLICUE_COG_SCALE)
                {
                    scale = COATLICUE_COG_SCALE;
                }
                if (tick >= COATLICUE_COG_SWELL_TICK)
                {
                    rise = tick * (toFIXED(1) / 2)
                         - (COATLICUE_COG_SWELL_TICK * (toFIXED(1) / 2)
                            - toFIXED(24));
                    if (rise > toFIXED(32))
                    {
                        rise = toFIXED(32);
                    }
                    pitch = COATLICUE_TILT + COATLICUE_COG_SWELL_TICK * 64
                          - (tick << 6);
                    if (pitch < COATLICUE_TILT_MIN)
                    {
                        pitch = COATLICUE_TILT_MIN;
                    }
                    scale = scale
                          + (tick - COATLICUE_COG_SWELL_TICK)
                                * COATLICUE_COG_SWELL;
                    if (scale > COATLICUE_COG_SCALE_MAX)
                    {
                        scale = COATLICUE_COG_SCALE_MAX;
                    }
                }
                model->kind    = MODEL_SHADED_MAX;
                texture.pixels = state->sheet + COATLICUE_COG;
                shade          = (tick << 3) - (COATLICUE_COG_TICK + 8) * 8;
                if (shade > 0)
                {
                    shade = 0;
                }
                if (tick >= COATLICUE_COG_FADE_TICK)
                {
                    shade = (COATLICUE_COG_FADE_TICK - tick) << 3;
                }
                model->shade = shade;
                slInitMatrix();
                slTranslate(0, rise, 0);
                slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                slMatrixScaleUniform(scale);
                if (tick < COATLICUE_COG_SWELL_TICK)
                {
                    slRotZ(spin - COATLICUE_COG_ROLL);
                }
                slRotX(pitch);
                slRotY(spin);
                btRenderTransformVertices(
                    BattleEffectGroundSquareCorners, verts, 64);
                btRenderDrawModelList(model);
            }
            // A white flash the tick before the swell, four levels dimmer each
            // tick, brings her in.
            if ((Uint32)(tick - (COATLICUE_COG_SWELL_TICK - 1)) <= 7
                && skip == 0)
            {
                Sint32  age = tick - (COATLICUE_COG_SWELL_TICK - 1);
                Sint32 *value;

                state->transferMode = CANVAS_COPY_AND_CLEAR;
                value               = &state->transferValue;
                *value              = CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST)
                       - (CANVAS_FILL_WORD(age) << 2);
            }
            if (tick == COATLICUE_COG_SWELL_TICK + 7 && skip == 0)
            {
                EFFECT_SET_TRANSFER(
                    state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
            }
            // The fire ring, from the swell, growing from a quarter of its size
            // and spinning, fading over eight ticks as the coils shrink.
            if ((Uint32)(tick - COATLICUE_COG_SWELL_TICK)
                <= COATLICUE_COIL_SHRINK_TICK + 7 - COATLICUE_COG_SWELL_TICK)
            {
                scale =
                    (tick - (COATLICUE_COG_SWELL_TICK - 8)) * (toFIXED(1) / 32);
                texture.pixels = cellBuf;
                model->kind    = MODEL_SHADED_ADDITIVE;
                shade          = 0;
                if (tick >= COATLICUE_COIL_SHRINK_TICK)
                {
                    shade = (COATLICUE_COIL_SHRINK_TICK - tick) << 3;
                }
                model->shade = shade;
                slInitMatrix();
                slTranslate(0, toFIXED(28), 0);
                slMatrixScaleUniform(scale);
                slRotX(COATLICUE_TILT);
                slRotY(tick * (TRIG_TURN / 128));
                btRenderTransformVertices(
                    BattleEffectGroundSquareCorners, verts, 64);
                btRenderDrawModelList(model);
            }
            // The fire ring flashes outward for ten ticks from each of its
            // ticks, the last two about her.
            if (tick >= COATLICUE_FIRST_RING_TICK)
            {
                for (i = 0; i != COATLICUE_RINGS; i++)
                {
                    Sint32 startTick = CoatlicueRingTicks[i];

                    if (tick > startTick
                        && tick < startTick + COATLICUE_RING_TICKS)
                    {
                        Sint32 age;

                        texture.pixels = MapGridMetatileBuffer;
                        shade          = MODEL_SHADE_INVISIBLE / 4;
                        age            = tick - startTick;
                        model->kind    = MODEL_SHADED_MAX;
                        model->shade   = shade;
                        slInitMatrix();
                        scale = age * (toFIXED(1) / 8);
                        if (i > 1)
                        {
                            Sint32 rise = -toFIXED(44);

                            // From the fling they move off with her.
                            if (tick >= COATLICUE_FLING_TICK)
                            {
                                rise += INTtoFIXED(
                                    (tick - (COATLICUE_FLING_TICK - 1)) * 16);
                            }
                            slTranslate(-toFIXED(4), rise, 0);
                            slScale(scale, scale, scale);
                        }
                        else
                        {
                            slScale(scale, age * (toFIXED(1) / 4), scale);
                        }
                        slRotX(DEGtoANG(90));
                        slRotY(tick * (TRIG_TURN / 128));
                        btRenderTransformVertices(
                            BattleEffectGroundSquareCorners, verts, 64);
                        btRenderDrawModelList(model);
                    }
                }
            }
            // At each of its flash ticks the canvas flashes and the fire ring
            // shines about her, shrinking, turned a quarter more each time.
            if (tick >= COATLICUE_FIRST_RING_TICK)
            {
                for (i = 0; i != COATLICUE_FLASHES; i++)
                {
                    if (tick == CoatlicueFlashTicks[i])
                    {
                        slWordsFillEntry(
                            canvas,
                            CANVAS_BYTES,
                            CANVAS_FILL_WORD(COATLICUE_FLASH_LEVEL));
                    }
                    if (tick > CoatlicueFlashTicks[i]
                        && tick < CoatlicueFlashTicks[i] + COATLICUE_RING_TICKS)
                    {
                        Sint32 age = tick - CoatlicueFlashTicks[i];
                        scale      = toFIXED(5) / 4 - age * (toFIXED(1) / 8);
                        texture.pixels = cellBuf;
                        model->kind    = MODEL_SHADED_ADDITIVE;
                        shade          = age * COATLICUE_FLASH_SHADE_STEP
                              + COATLICUE_FLASH_SHADE;
                        if (shade > 0)
                        {
                            shade = 0;
                        }
                        model->shade = shade;
                        slInitMatrix();
                        slTranslate(-toFIXED(4), -toFIXED(44), 0);
                        slScale(scale, scale << 1, scale);
                        slRotZ(i * (DEGtoANG(90)) + DEGtoANG(45));
                        slRotX(-TRIG_TURN / 16);
                        slRotY(tick * (TRIG_TURN / 128));
                        btRenderTransformVertices(
                            BattleEffectGroundSquareCorners, verts, 64);
                        btRenderDrawModelList(model);
                    }
                }
            }
            // The cog glows about her from each of its glow ticks, growing.
            if (tick >= COATLICUE_FIRST_RING_TICK)
            {
                // UB: the loop reads three glow ticks from a table of one; the
                // two after it are the coils' bytes, read as ticks 20992 and
                // 4096, which never come.
#if FIX_COATLICUE_GLOW_OVERRUN
                for (i = 0; i != 1; i++)
                {
#else
                for (i = 0; i != COATLICUE_GLOWS; i++)
                {
#endif
                    Sint32 startTick = CoatlicueGlowTicks[i];

                    if (tick > startTick
                        && tick < startTick + COATLICUE_GLOW_TICKS)
                    {
                        rise  = -toFIXED(44);
                        scale = (tick - startTick) * COATLICUE_GLOW_GROWTH;
                        if (scale > toFIXED(1) - 1)
                        {
                            scale = toFIXED(1);
                        }
                        texture.pixels = state->sheet + COATLICUE_COG;
                        shade          = MODEL_SHADE_INVISIBLE / 4;
                        model->kind    = MODEL_SHADED_MAX;
                        model->shade   = shade;
                        slInitMatrix();
                        // From the fling it moves off with her.
                        if (tick >= COATLICUE_FLING_TICK)
                        {
                            rise = INTtoFIXED(
                                       (tick - (COATLICUE_FLING_TICK - 1)) * 16)
                                 - toFIXED(44);
                        }
                        slTranslate(-toFIXED(4), rise, 0);
                        slScale(scale, scale / 2, scale);
                        slRotX(DEGtoANG(90));
                        slRotY(tick * (TRIG_TURN / 32));
                        btRenderTransformVertices(
                            BattleEffectGroundSquareCorners, verts, 64);
                        btRenderDrawModelList(model);
                    }
                }
            }
            // The coils, bands of scaled water about her: each grows from its
            // start, the second sweeping in from the left and fading in; from
            // COATLICUE_COG_TICK they shrink with the cog's rise, from its
            // swell swell and fade, and from COATLICUE_COIL_SHRINK_TICK fade
            // back in as they shrink away.
            texture.logWidth  = 7;
            texture.logHeight = 4;
            texture.pixels    = state->sheet + COATLICUE_SCALES;
            model->kind       = MODEL_SHADED_ADDITIVE;
            model->mesh       = (const Uint16 *)coilMesh;
            model->vertices   = verts;
            model->scrollU    = zero;
            model->scrollV    = zero;
            for (i = 0; i != COATLICUE_COILS; i++)
            {
                if (tick < CoatlicueCoilStarts[i])
                {
                    continue;
                }
                if (tick < COATLICUE_COIL_SHRINK_TICK)
                {
                    scale = CoatlicueCoilScales[i]
                          + (tick - CoatlicueCoilStarts[i])
                                * CoatlicueCoilGrowth[i];
                    if (scale > CoatlicueCoilMaxScales[i])
                    {
                        scale = CoatlicueCoilMaxScales[i];
                    }
                    if (tick >= COATLICUE_COG_TICK)
                    {
                        scale -= cogTick * CoatlicueCoilGrowth[i];
                    }
                    slInitMatrix();
                    slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                    if (tick >= COATLICUE_COG_SWELL_TICK)
                    {
                        scale = scale
                              + (tick - COATLICUE_COG_SWELL_TICK)
                                    * (toFIXED(1) / 8);
                    }
                    slMatrixScaleUniform(scale);
                    if (i == 0)
                    {
                        if (tick >= COATLICUE_COG_TICK)
                        {
                            Sint32 distance = cogTick;

                            if (distance > 48)
                            {
                                distance = 48;
                            }
                            slTranslate(0, toFIXED(distance), 0);
                        }
                        slRotZ(CoatlicueCoilRolls[i] - (tick << 8));
                        shade = MODEL_SHADE_INVISIBLE / 4;
                    }
                    else
                    {
                        Sint32 x = -48;

                        if (tick >= COATLICUE_COIL_SWEEP_TICK)
                        {
                            x = tick - (COATLICUE_COIL_SWEEP_TICK + 48);
                        }
                        if (x > -16)
                        {
                            x = -16;
                        }
                        slTranslate(toFIXED(x), 0, 0);
                        slRotZ(CoatlicueCoilRolls[i] + (tick << 8));
                        if (tick >= COATLICUE_COG_TICK)
                        {
                            slRotZ((tick - COATLICUE_COG_TICK)
                                   * (TRIG_TURN / 256));
                        }
                        shade = ((tick - CoatlicueCoilStarts[i]) << 2)
                              + MODEL_SHADE_INVISIBLE;
                        if (shade > MODEL_SHADE_INVISIBLE / 4)
                        {
                            shade = MODEL_SHADE_INVISIBLE / 4;
                        }
                    }
                    if (tick >= COATLICUE_COG_SWELL_TICK)
                    {
                        shade = (COATLICUE_COG_SWELL_TICK * 4
                                 + MODEL_SHADE_INVISIBLE / 4)
                              - (tick << 2);
                        if (i == 0)
                        {
                            slRotZ((COATLICUE_COG_SWELL_TICK - tick)
                                   * (TRIG_TURN / 64));
                        }
                        else
                        {
                            slRotZ((tick - COATLICUE_COG_SWELL_TICK)
                                   * (TRIG_TURN / 128));
                        }
                    }
                }
                else
                {
                    shade = (tick << 2) - (i << 3)
                          - (COATLICUE_COIL_SHRINK_TICK * 4
                             - MODEL_SHADE_INVISIBLE);
                    if (shade > MODEL_SHADE_INVISIBLE / 4)
                    {
                        shade = MODEL_SHADE_INVISIBLE / 4;
                    }
                    scale = i * COATLICUE_SECOND_COIL_EXTRA
                          - tick * (toFIXED(1) / 16)
                          + (COATLICUE_COIL_SHRINK_TICK * (toFIXED(1) / 16)
                             + COATLICUE_COIL_SHRINK_SCALE);
                    if (scale < toFIXED(1) / 4)
                    {
                        continue;
                    }
                    slInitMatrix();
                    slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                    slTranslate(0, toFIXED(32), 0);
                    slMatrixScaleUniform(scale);
                }
                if (shade > MODEL_SHADE_INVISIBLE)
                {
                    model->shade = shade;
                    slRotX((tick - i * COATLICUE_SECOND_COIL_START)
                               * COATLICUE_COIL_TILT_SPEED
                           - COATLICUE_COIL_TILT);
                    slRotY(-tick * (TRIG_TURN / 64));
                    btRenderTransformVertices(COATLICUE_COIL_CORNERS,
                                              verts,
                                              2 * COATLICUE_COIL_SEGMENTS);
                    btRenderDrawModelList(model);
                }
            }
            slHeapRelease(model);
            slHeapRelease(verts);
        }
        while (state->framesSinceTransfer <= 1)
        {
        }
        EFFECT_PRESENT_CANVAS(state);
    }
    slWordsFill((void *)BG_CHAR_BLOCK(1),
                CANVAS_BYTES,
                CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
    IO_WRITE_QUEUE_PUSH(
        (Uint32)&REG_DISPCNT, EFFECT_DISPCNT, IO_WRITE_HALFWORD);
    for (i = 0; i != COATLICUE_SPRITES; i++)
    {
        fdSpriteDestroyStub(state->sprites[i]);
    }
    slPaletteLoadBasicSpriteColors();
    slDMAXCopy((const void *)OBJ_PLTT,
               (void *)&BG_PLTT_COLOR(BASIC_COLORS_PALETTE, 0),
               DMA_COPY_HALFWORDS(PALETTE_COLORS),
               REG_DMA3);
    BG_PLTT_COLOR(BASIC_COLORS_PALETTE, TEXT_BACKGROUND_COLOR) =
        BG_PLTT_COLOR(WINDOW_PALETTE, WINDOW_BACKGROUND_COLOR);
    btEffectShowLivingTargets(state->args);
    slSynch(1);
    slCloseEvent(btEffectArmPaletteHBlankDMA);
    ProjectionWork.centerY = BATTLE_PROJECTION_CENTER_Y;
    slSynch(1);
    slWordsCopyEntry((void *)BG_PLTT,
                     slResourceGetTableEntry(RESOURCE_BLUE_FLAME_SHEET),
                     SHEET_PALETTE_BYTES);
    slWordsFill(canvas, CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
    // The healing: the battle background lifted toward blue, bubbles rising,
    // the targets flashing in turn, and three cogs of light rising over them.
    btPaletteBrightenSavedBattleBg(0, 0, COATLICUE_WASH_BLUE);
    tick = 0;
    for (; tick != COATLICUE_WASH_TICKS; tick++)
    {
        Sint32        scale;
        Sint32        height;
        RENDER_MODEL *washModel;
        void         *washVertices;
        Sint32        cogTick;

        if (tick == 16)
        {
            EFFECT_SET_TRANSFER(
                state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
        }
        if (tick > 52)
        {
            btPaletteBrightenBgEntries(-4, -4, -4);
        }
        if (tick > 48)
        {
            Sint32 fade = tick - 48;

            btPaletteBrightenSavedBattleBg(
                -fade, -fade, COATLICUE_WASH_BLUE - fade * 2);
        }
        if (tick == 0)
        {
            EFFECT_SET_TRANSFER(
                state, CANVAS_COPY_AND_DARKEN, CANVAS_FILL_WORD(4));
            {
                PARTICLE *bubble = BUBBLES;

                for (i = 0; i != BUBBLE_COLUMN_BUBBLES; i++, bubble++)
                {
                    bubble->x         = toFIXED(slRandom() & 127);
                    bubble->y         = INTtoFIXED((slRandom() & 255) + 120);
                    bubble->velocityX = ((slRandom() & 31) - 16) << 13;
                    bubble->velocityY = (8 - (slRandom() & 31)) << 12;
                    bubble->z         = (slRandom() & 7) + 5;
                    bubble->variant   = BUBBLE_FLOATING;
                }
            }
        }
        for (i = 0; i != BUBBLE_COLUMN_BUBBLES; i++)
        {
            PARTICLE *bubble = &BUBBLES[i];

            if (bubble->variant >= 0)
            {
                DRAW_BUBBLE(bubble);
            }
        }
        for (i = 0; i != args->targetCount; i++)
        {
            if (tick == i * 8 + 18)
            {
                if (i == 0)
                {
                    btEffectTintBattler(
                        args->targets[0], SPRITE_COLOR_WHITE, TINT_KEEP, 0, 16);
                    EFFECT_SHOW_DAMAGE(SE_RECOVERY);
                    slSoundPlayStub(SE_RECOVERY);
                }
                else
                {
                    slSoundPlayStub(SE_RECOVERY);
                    btEffectTintBattler(
                        args->targets[i], SPRITE_COLOR_WHITE, TINT_KEEP, i, 16);
                }
            }
        }
        washVertices          = slHeapAllocateEWRAM(512);
        washModel             = btRenderAllocateModelList(1);
        washModel->texture    = &washTexture;
        washTexture.logWidth  = 7;
        washTexture.logHeight = 7;
        washModel->mesh       = BattleEffectLargeSquareMesh;
        washModel->vertices   = washVertices;
        washModel->kind       = MODEL_SHADED_MAX;
        washTexture.pixels    = state->sheet + COATLICUE_COG;
        // The cogs rise from tick 16, eight ticks apart, each growing as it
        // rises and fading after 16 ticks.
        i                     = 0;
        height                = tick * 8 - 128;
        scale                 = (tick - 16) * (toFIXED(1) / 8);
        cogTick               = tick - 16;
        for (; i != COATLICUE_WASH_COGS;
             height -= 64, scale -= toFIXED(1), i++, cogTick -= 8)
        {
            if (cogTick >= 0)
            {
                Sint32 washShade = 0;

                if (cogTick > 15)
                {
                    washShade = (16 - cogTick) << 3;
                }
                washModel->shade = washShade;
                if (washShade > MODEL_SHADE_INVISIBLE)
                {
                    slInitMatrix();
                    slTranslate(0, toFIXED(112 - height), 0);
                    slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                    slMatrixScaleUniform(scale);
                    slRotZ(i * (DEGtoANG(90)) + DEGtoANG(45));
                    slRotX(-TRIG_TURN / 16);
                    slRotY(tick * (TRIG_TURN / 64));
                    btRenderTransformVertices(
                        BattleEffectGroundSquareCorners, washVertices, 4);
                    btRenderDrawModelList(washModel);
                }
            }
        }
        slHeapRelease(washModel);
        slHeapRelease(washVertices);
        EFFECT_END_TICK(state);
    }
    slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
    slCloseEvent(btEffectTransferCanvas);
    btEffectEndCanvasLayer();
}

#undef VENGEANCE_TICKS
#undef VENGEANCE_ARROWS
#undef VENGEANCE_FIRST_SHOT
#undef VENGEANCE_SHOT_INTERVAL
#undef VENGEANCE_NOCK_TICKS
#undef VENGEANCE_STUCK_TICKS
#undef VENGEANCE_ARCHER_WIDTH
#undef VENGEANCE_ARCHER_HEIGHT
#undef VENGEANCE_ARCHER_LOOSED
#undef VENGEANCE_FLAME_TIP
#undef VENGEANCE_FLAME_TIP_WIDTH
#undef VENGEANCE_FLAME_TIP_HEIGHT
#undef VENGEANCE_ARROW
#undef VENGEANCE_ARROW_WIDTH
#undef VENGEANCE_ARROW_HEIGHT
#undef VENGEANCE_SHOULDER
#undef VENGEANCE_SHOULDER_WIDTH
#undef VENGEANCE_SHOULDER_HEIGHT
#undef VENGEANCE_ARCHER_X
#undef VENGEANCE_SHOULDER_X
#undef VENGEANCE_SHOULDER_Y
#undef VENGEANCE_TOP
#undef VENGEANCE_ARROW_Y
#undef VENGEANCE_STRIP_Y
#undef VENGEANCE_CAMERA_TURN
#undef VENGEANCE_WINDOW_LEFT
#undef LIFE_SHEAR_TICKS
#undef LIFE_SHEAR_SNIP_TICK
#undef LIFE_SHEAR_WOMAN_WIDTH
#undef LIFE_SHEAR_WOMAN_HEIGHT
#undef LIFE_SHEAR_STRIKING
#undef LIFE_SHEAR_STRIKING_WIDTH
#undef LIFE_SHEAR_STRIKING_HEIGHT
#undef LIFE_SHEAR_PALE_BLADE
#undef LIFE_SHEAR_PALE_BLADE_WIDTH
#undef LIFE_SHEAR_PALE_BLADE_HEIGHT
#undef LIFE_SHEAR_ORANGE_BLADE
#undef LIFE_SHEAR_ORANGE_BLADE_WIDTH
#undef LIFE_SHEAR_ORANGE_BLADE_HEIGHT
#undef LIFE_SHEAR_FLAME
#undef LIFE_SHEAR_STRIKE_X
#undef LIFE_SHEAR_SHEARS_SCALE
#undef LIFE_SHEAR_FLASH_SCALE
#undef LIFE_SHEAR_START_ROLL
#undef LIFE_SHEAR_FLASH_ANGLE
#undef GEYSER_TICKS
#undef GEYSER_DRAW_TICKS
#undef GEYSER_PEAK_TICK
#undef GEYSER_DROP_COUNT
#undef GEYSER_BURST
#undef GEYSER_STREAM
#undef DJINN_BLAST_BURST
#undef DJINN_BLAST_STREAM
#undef GEYSER_DROP_SHRUNK_LIFE
#undef GEYSER_TILT
#undef STARS_PER_TARGET
#undef STAR_TOTAL
#undef DJINN_STUN_STARS
#undef MYSTIC_CALL_STARS
#undef STAR_LARGEST
#undef STAR_NEAR_DEPTH
#undef STAR_DEPTH_STEP
#undef STAR_FAR_DEPTH
#undef STAR_SPEED_MIN
#undef STAR_SPEED_RANDOM
#undef BUBBLE_COLUMN_BUBBLES
#undef BUBBLE_TICKS
#undef BUBBLES
#undef BUBBLE_FLOATING
#undef GRADIENT_BLUE_LIFT
#undef GRADIENT_GREEN_LIFT
#undef FILL_GRADIENT
#undef BLIT_BUBBLE
#undef DRAW_BUBBLE
#undef COATLICUE_COG
#undef COATLICUE_SCALES
#undef COATLICUE_BUBBLE_PICTURES
#undef BUBBLE_SHEET_BYTES
#undef BUBBLE_PICTURE_COUNT
#undef COATLICUE_DIM_BUBBLE_PICTURES
#undef COATLICUE_COIL_CORNERS
#undef COATLICUE_COIL_MESH
#undef COATLICUE_COIL_SEGMENTS
#undef COATLICUE_SPRITES
#undef COATLICUE_COLUMNS
#undef COATLICUE_SPRITE_SIZE
#undef COATLICUE_BUBBLE_COUNT
#undef COATLICUE_CLOUD_BUBBLES
#undef COATLICUE_STREAM_BUBBLES
#undef COATLICUE_CLOUD_NEAR_DEPTH
#undef COATLICUE_CLOUD_DEPTH_STEP
#undef COATLICUE_BURSTS
#undef COATLICUE_BURST_BUBBLES
#undef COATLICUE_SKIP_TICKS
#undef COATLICUE_FLASH_LEVEL
#undef COATLICUE_BACKDROP_FLARE
#undef COATLICUE_TILT
#undef COATLICUE_TILT_MIN
#undef COATLICUE_COG_ROLL
#undef COATLICUE_COG_SCALE
#undef COATLICUE_COG_SCALE_MAX
#undef COATLICUE_COG_TICK
#undef COATLICUE_COG_SWELL_TICK
#undef COATLICUE_COG_FADE_TICK
#undef COATLICUE_COG_GROWTH
#undef COATLICUE_COG_SWELL
#undef COATLICUE_GLOW_GROWTH
#undef COATLICUE_CLOUD_WIDTH_SCALE
#undef COATLICUE_CLOUD_HEIGHT_SCALE
#undef COATLICUE_CLOUD_DEPTH_SCALE
#undef COATLICUE_FLING_TICK
#undef COATLICUE_FLING_STRETCH
#undef COATLICUE_COIL_SHRINK_TICK
#undef COATLICUE_COIL_SHRINK_SCALE
#undef COATLICUE_SECOND_COIL_EXTRA
#undef COATLICUE_RINGS
#undef COATLICUE_FLASHES
#undef COATLICUE_GLOWS
#undef COATLICUE_FLASH_SHADE
#undef COATLICUE_FLASH_SHADE_STEP
#undef COATLICUE_COILS
#undef COATLICUE_COIL_TILT
#undef COATLICUE_COIL_TILT_SPEED
#undef COATLICUE_SECOND_COIL_START
#undef COATLICUE_WASH_TICKS
#undef COATLICUE_WASH_COGS
#undef COATLICUE_WASH_BLUE
#undef COATLICUE_TICKS
#undef COATLICUE_LAST_SKIP_TICK
#undef COATLICUE_SILHOUETTE_TICK
#undef COATLICUE_FIGURE_TICK
#undef COATLICUE_FLARE_TICK
#undef COATLICUE_SCATTER_TICK
#undef COATLICUE_SETTLE_TICK
#undef COATLICUE_PALE_TICK
#undef COATLICUE_OWN_COLORS_TICK
#undef COATLICUE_DRIFT_TICK
#undef COATLICUE_DRIFT_TICKS
#undef COATLICUE_BRIGHTEN_TICK
#undef COATLICUE_CLOUD_TICK
#undef COATLICUE_SPIN_TICK
#undef COATLICUE_SWIRL_TICK
#undef COATLICUE_NARROW_TICK
#undef COATLICUE_FLIP_TICK
#undef COATLICUE_CLOUD_DROP
#undef COATLICUE_FLIPPED_DROP
#undef COATLICUE_FLASH_TICK
#undef COATLICUE_FLASH_GAP
#undef COATLICUE_FIRST_RING_TICK
#undef COATLICUE_RING_TICKS
#undef COATLICUE_GLOW_TICKS
#undef COATLICUE_COIL_SWEEP_TICK
