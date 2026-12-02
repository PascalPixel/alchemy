// Cyclone and the whirlwinds: Cyclone's 96 leaves, the leader carried or lifted
// to a Cyclone metatile, Cyclone itself, an actor arriving in a whirlwind,
// spinning down from above (fdActorDescendInWhirlwind) or appearing in it
// (fdActorAppearInWhirlwind), then Blaze's jet of flame and the smoke it
// leaves. Part of field_psynergy.c.

// SPRITE_WHIRLWIND's animations (whirlwind.tsv): its five pictures spinning,
// and its last four pictures as it blows away, then nothing.
#define WHIRLWIND_ANIMATION_SPIN   2
#define WHIRLWIND_ANIMATION_VANISH 6

// Each tick of Cyclone's 96 leaves (fdParticleBurstStart): once its delay has
// run out a leaf shows for 64 ticks, 48 pixels out along its heading, whirling
// round ever faster as it rises. The burst flashes on tick 30 and ends on tick
// 112.
void fdParticleBurstUpdate(void)
{
    PARTICLE_BURST_STATE *state;
    BURST_PARTICLE       *particle;
    EFFECT_SPR           *sprite;
    Sint32                pos[3];
    Sint32                i;

    state    = (PARTICLE_BURST_STATE *)RamHeapSlots->battleEffect;
    particle = state->particles;

    for (i = 0; i < PARTICLE_BURST_COUNT; i++, particle++)
    {
        sprite = &state->sprites[i];
        if ((Uint32)particle->delay < 64)
        {
            sprite->oam.index = state->tile + (particle->delay >> 3) % 6 * 2;
            pos[0]            = particle->x;
            pos[1]            = particle->y;
            pos[2]            = particle->z;
            syVectorAddPolarOffset(toFIXED(48), particle->heading, pos);
            fdCameraWorldToScreen(pos);
            sprite->x = pos[0];
            sprite->y = pos[2];
            fdEffectSpriteDraw(sprite);
            particle->heading += particle->spin;
            particle->y       += particle->speed;
            particle->spin =
                particle->spin >= 0 ? particle->spin + 8 : particle->spin - 8;
        }
        particle->delay++;
    }
    state->flash = 0;
    if (state->frame == 30)
        state->flash = 1;
    if (state->frame == 112)
        state->active = 0;
    state->frame++;
}

// Ends the particle burst (fdParticleBurstStart): stops its event and frees its
// tiles.
void fdParticleBurstEnd(void)
{
    PARTICLE_BURST_STATE *state = RamHeapSlots->battleEffect;

    syCloseEvent((Uint32)fdParticleBurstUpdate);
    syVRAMCacheFreeEntry(state->cacheEntry);
}

// The stages of the leader's ride on Cyclone's whirlwind (CYCLONE_STATE.state).
enum
{
    CYCLONE_RIDE_CARRIED = 0, // carried round and along to the metatile
    CYCLONE_RIDE_ARRIVED = 1, // a lifted leader settles on the metatile
    CYCLONE_RIDE_RISES   = 2  // then is swept up out of sight
};

// The ticks the whirlwind takes to carry or lift the leader.
#define CYCLONE_CARRY_TICKS     128

// How far the whirlwind turns the leader round each tick of the ride.
#define CYCLONE_CARRY_TURN_STEP (TRIG_TURN * 5 / 256)

// Each tick of Cyclone's ride: the whirlwind carries the leader over 128 ticks
// from where it stood to the nearby CYCLONE_METATILE_CARRY metatile (a Cyclone
// teleporter), circling and arcing up and down on the way, its follower with
// it.
void fdCycloneCarryLeader(void)
{
    FIELD_EFFECT_STATE *effect = RamHeapSlots->fieldEffectState;
    CYCLONE_STATE      *state  = RamHeapSlots->battleEffect;
    ACTOR              *caster = effect->caster;
    Sint32              timer  = state->timer;
    Sint32              pos[3];

    switch (state->state)
    {
        case CYCLONE_RIDE_CARRIED:
            state->radius = sySin(timer * (TRIG_TURN / 2 / CYCLONE_CARRY_TICKS))
                         << 5;
            state->angle += CYCLONE_CARRY_TURN_STEP;
            pos[0] =
                state->from[0]
                + (state->to[0] - state->from[0]) * timer / CYCLONE_CARRY_TICKS;
            pos[1] =
                state->from[1]
                + (state->to[1] - state->from[1]) * timer / CYCLONE_CARRY_TICKS
                + (sySin(timer * (TRIG_TURN / 2 / CYCLONE_CARRY_TICKS)) << 6);
            pos[2] =
                state->from[2]
                + (state->to[2] - state->from[2]) * timer / CYCLONE_CARRY_TICKS;
            syVectorAddPolarOffset(state->radius, state->angle, pos);
            SET_ACTOR_POSITION(caster, pos[0], pos[1], pos[2]);
            if (timer >= CYCLONE_CARRY_TICKS)
            {
                state->state++;
                state->timer = -1;
            }
            break;
        case CYCLONE_RIDE_ARRIVED:
            state->state = FIELD_PSYNERGY_FINISHED;
            break;
    }
    state->timer++;
    state->follower->x.fixed = caster->x.fixed;
    state->follower->y.fixed = caster->y.fixed;
    state->follower->z.fixed = caster->z.fixed;
}

// fdCycloneCarryLeader for a CYCLONE_METATILE_LIFT metatile: the leader is
// carried there 32 pixels up, circling, without the arc, settles for 40 ticks,
// and unless the scene asks to keep the leader there (sceneVariant 1) is swept
// 152 pixels up over 40 more.
void fdCycloneLiftLeader(void)
{
    FIELD_EFFECT_STATE *effect = RamHeapSlots->fieldEffectState;
    CYCLONE_STATE      *state  = RamHeapSlots->battleEffect;
    ACTOR              *caster = effect->caster;
    Sint32              timer  = state->timer;
    Sint32              pos[3];

    switch (state->state)
    {
        case CYCLONE_RIDE_CARRIED:
            state->radius = sySin(timer * (TRIG_TURN / 2 / CYCLONE_CARRY_TICKS))
                         << 5;
            state->angle += CYCLONE_CARRY_TURN_STEP;
            pos[0] =
                state->from[0]
                + (state->to[0] - state->from[0]) * timer / CYCLONE_CARRY_TICKS;
            pos[1] =
                state->from[1]
                + (state->to[1] - state->from[1]) * timer / CYCLONE_CARRY_TICKS;
            pos[2] =
                state->from[2]
                + (state->to[2] - state->from[2]) * timer / CYCLONE_CARRY_TICKS;
            syVectorAddPolarOffset(state->radius, state->angle, pos);
            SET_ACTOR_POSITION(caster, pos[0], pos[1], pos[2]);
            if (timer >= CYCLONE_CARRY_TICKS)
            {
                state->state++;
                state->timer = -1;
            }
            break;
        case CYCLONE_RIDE_ARRIVED:
            caster->y.fixed -= toFIXED(2) / 5;
            if (effect->sceneVariant == 1)
            {
                if (timer == 40)
                    state->state = FIELD_PSYNERGY_FINISHED;
            }
            else if (timer == 40)
            {
                state->state++;
                state->timer = -1;
            }
            break;
        case CYCLONE_RIDE_RISES:
            caster->y.fixed += toFIXED(19) / 5;
            if (timer == 40)
                state->state = FIELD_PSYNERGY_FINISHED;
            break;
    }
    state->timer++;
    state->follower->x.fixed = caster->x.fixed;
    state->follower->y.fixed = caster->y.fixed;
    state->follower->z.fixed = caster->z.fixed;
}

// An actor's update while it is in a whirlwind: it spins on the spot, a
// sixteenth of a turn a tick.
void fdActorUpdateSpin(MOTION_OBJECT *actor)
{
    actor->angle += TRIG_TURN / 16;
}

// Cyclone cast on a target: runs fdPsynergyCyclone.
void fdPsynergyCycloneOnTarget(void)
{
    fdPsynergyCyclone();
}

// The ticks the Cyclone's whirlwind takes to rise to full height, the ticks its
// whirl of wind spreads round the caster, and the ticks it whirls on before the
// Cyclone acts.
#define CYCLONE_WHIRLWIND_RISE_TICKS 20
#define CYCLONE_WHIRL_TICKS          60
#define CYCLONE_SPIN_TICKS           16
// The tick of the Cyclone's ending on which the scripts of the metatiles it
// touched run.
#define CYCLONE_TOUCH_TICK           30
// A whirlwind widens or narrows by WHIRLWIND_RESIZE_STEP of its width a tick,
// and an actor by the same of its size: the ticks for the whole whirlwind and
// for half an actor.
#define WHIRLWIND_RESIZE_STEP        (toFIXED(1) / 32)
#define WHIRLWIND_RESIZE_TICKS       32
#define ACTOR_RESIZE_TICKS           16
// The whirl's arcs spread by a step that keeps CYCLONE_SPREAD_KEPT of every
// CYCLONE_SPREAD_SCALE parts of itself each tick.
#define CYCLONE_SPREAD_KEPT          123
#define CYCLONE_SPREAD_SCALE         128

// Cyclone ("Conjure wind to scatter weeds."): the caster spins in a whirlwind
// of blue and white drawn on the canvas sprite, and the weeds on the metatiles
// round it (fdPsynergyGatherNearbyMetatiles) are scattered.
void fdPsynergyCyclone(void)
{
    CYCLONE_STATE *state =
        syHeapSlotAllocate(HEAP_SLOT_BATTLE_EFFECT, sizeof(CYCLONE_STATE));
    FIELD_STATE        *field  = RamHeapSlots->fieldState;
    FIELD_EFFECT_STATE *effect = RamHeapSlots->fieldEffectState;
    ACTOR              *caster = effect->caster;
    Sint16             *points = &field->psynergyMetatiles[0];
    FIXED               spread = toFIXED(4);
    Sint32              step   = toFIXED(7) / 8;
    CANVAS_SPR_STATE   *canvas;
    ACTOR              *whirlwind;
    Uint16             *offsets;
    Uint8              *pixels;
    Uint16             *palette;
    FIXED               pos[3];
    Sint32              mode;
    Sint32              tick;
    Sint32              i, j;
    Sint32              blue, shade;
    Sint32              point;

    fdPsynergyFadeToCastColor();
    fdPsynergyGatherNearbyMetatiles();
    fdBattleEffectSetObjectUpdateMode(effect->caster, CASTER_LOOK_NORMAL);
    caster->update      = fdActorUpdateSpin;
    caster->savedFacing = caster->facing;
    // The whirl's colours: blue full, red and green rising from half to full.
    palette             = (Uint16 *)&OBJ_PLTT_COLOR(CANVAS_PALETTE, 0);
    blue                = RGB(0, 0, RGB_LEVEL_MAX);
    for (j = 0; j < PALETTE_COLORS; j++)
    {
        shade = j + (RGB_LEVEL_MAX + 1) / 2;
        IO_WRITE16(RGB(0, shade, 0) | blue | shade, palette);
        palette++;
    }
    fdBattleEffectStartCanvasSprite();
    canvas = RamHeapSlots->canvasSprite;
    pos[0] = effect->caster->x.fixed;
    pos[1] = effect->caster->y.fixed;
    pos[2] = effect->caster->z.fixed;
    fdCameraWorldToScreen(pos);
    canvas->x        = (Sint16)FIXEDtoINT(pos[0]);
    canvas->y        = (Sint16)FIXEDtoINT(pos[2]);
    canvas->priority = 1;
    canvas->depth    = OAM_DEPTH_WINDOW;
    canvas->mode     = CANVAS_SPRITE_KEPT;
    canvas->scaleX   = toFIXED(3) / 2;
    canvas->scaleY   = toFIXED(3) / 2;
    fdEffectSpriteInit(&canvas->sprite, 32, 32, OBJ_SIZE_64X64, canvas->tile);
    canvas->sprite.oam.fullColor = 1;
    canvas->sprite.oam.palette   = 0;
    offsets                      = RamHeapSlots->canvasMap;
    pixels                       = RamHeapSlots->battleCanvas;
    whirlwind                    = fdActorSpawn(SPRITE_WHIRLWIND,
                                                caster->x.fixed,
                                                caster->y.fixed - toFIXED(6),
                                                caster->z.fixed);
    fdActorSelectAnimationStub(whirlwind, WHIRLWIND_ANIMATION_SPIN);
    whirlwind->scaleX = toFIXED(3) / 2;
    whirlwind->scaleY = 0;
    sySynch(1);
    sySoundPlayStub(SE_RUSH);
    for (i = 0; i < CYCLONE_WHIRLWIND_RISE_TICKS; i++)
    {
        whirlwind->scaleY = toFIXED(1) * i / CYCLONE_WHIRLWIND_RISE_TICKS;
        sySynch(1);
    }
    for (i = 0; i < CYCLONE_WHIRL_TICKS; i++)
    {
        for (j = 0; j < 4; j++)
            fdCyclonePlotArc(
                FIXEDtoINT((Sint32)(spread + syRandom() * 4 - toFIXED(j))),
                syRandom(),
                offsets,
                pixels);
        spread += step;
        if (spread > toFIXED(28))
            spread = toFIXED(28);
        step             = step * CYCLONE_SPREAD_KEPT / CYCLONE_SPREAD_SCALE;
        canvas->angle   += TRIG_TURN / 64;
        canvas->command  = CANVAS_UPLOAD_AND_DARKEN_ONE_LEVEL;
        sySynch(1);
    }
    fdPsynergyFadeFromCastColor();
    state->follower = whirlwind;
    state->from[0]  = caster->x.fixed;
    state->from[1]  = caster->y.fixed;
    state->from[2]  = caster->z.fixed;
    state->to[0]    = caster->x.fixed;
    state->to[1]    = caster->y.fixed;
    state->to[2]    = caster->z.fixed;
    state->angle    = 0;
    state->state    = CYCLONE_RIDE_CARRIED;
    state->timer    = 0;
    // DEAD: the stage is already set; the ROM keeps both stores.
    state->state    = CYCLONE_RIDE_CARRIED;
    if (field->cycloneLiftX != -1)
        mode = CYCLONE_METATILE_LIFT;
    else if (field->cycloneCarryX != -1)
        mode = CYCLONE_METATILE_CARRY;
    else
    {
        // CYCLONE_METATILE_BURST when it reached a metatile to blow away, else
        // none.
        point = points[0];
        mode  = point != -1;
    }

    if (mode == CYCLONE_METATILE_LIFT)
    {
        if (state->kind)
            fdParticleBurstStart();
        for (i = 0; i < CYCLONE_SPIN_TICKS; i++)
        {
            canvas->angle   += TRIG_TURN / 64;
            canvas->command  = CANVAS_UPLOAD_AND_DARKEN_ONE_LEVEL;
            sySynch(1);
        }
        fdCameraMoveWithinMapBounds(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
        fdActorSetPosAndResetMotionStub(
            caster, caster->x.fixed, caster->y.fixed, caster->z.fixed);
        fdActorSetSpriteFlagsStub(caster, 0);
        fdActorSetSpritePriority(effect->casterId, 1);
        caster->motionFlags = 0;
        tick                = 0;
        sySynch(1);
        state->to[0] = toFIXED(field->cycloneLiftX);
        state->to[1] = caster->y.fixed + toFIXED(32);
        state->to[2] = toFIXED(field->cycloneLiftZ);
        sySetEvent(fdCycloneLiftLeader, EVENT_PASS_TICK);
        while (state->state != FIELD_PSYNERGY_FINISHED)
        {
            if (tick == CYCLONE_TOUCH_TICK)
                fdPsynergyRunTouchedScripts();
            tick++;
            sySynch(1);
        }
        syCloseEvent(fdCycloneLiftLeader);
        if (effect->sceneVariant == 0)
            caster->scaleX = 0;
        whirlwind->scaleX = 0;
        if (state->kind)
            fdParticleBurstEnd();
    }
    else if (mode == CYCLONE_METATILE_CARRY)
    {
        if (state->kind)
            fdParticleBurstStart();
        for (i = 0; i < CYCLONE_SPIN_TICKS; i++)
        {
            canvas->angle   += TRIG_TURN / 64;
            canvas->command  = CANVAS_UPLOAD_AND_DARKEN_ONE_LEVEL;
            sySynch(1);
        }
        fdCameraMoveWithinMapBounds(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
        fdActorSetPosAndResetMotionStub(
            caster, caster->x.fixed, caster->y.fixed, caster->z.fixed);
        fdActorSetSpriteFlagsStub(caster, 0);
        caster->motionFlags = 0;
        sySynch(1);
        state->to[0] = toFIXED(field->cycloneCarryX);
        state->to[1] = caster->y.fixed;
        state->to[2] = toFIXED(field->cycloneCarryZ);
        sySetEvent(fdCycloneCarryLeader, EVENT_PASS_TICK);
        tick = 0;
        while (state->state != FIELD_PSYNERGY_FINISHED)
        {
            if (tick == CYCLONE_TOUCH_TICK)
                fdPsynergyRunTouchedScripts();
            tick++;
            sySynch(1);
        }
        syCloseEvent(fdCycloneCarryLeader);
        for (i = 0; i < ACTOR_RESIZE_TICKS; i++)
        {
            caster->scaleX += -WHIRLWIND_RESIZE_STEP;
            caster->scaleY  = caster->scaleX;
            sySynch(1);
        }
        caster->scaleX = 0;
        for (i = 0; i < WHIRLWIND_RESIZE_TICKS; i++)
        {
            whirlwind->scaleX += -WHIRLWIND_RESIZE_STEP;
            whirlwind->scaleY += -(toFIXED(1) / 128);
            sySynch(1);
        }
        whirlwind->scaleX = 0;
        if (state->kind)
            fdParticleBurstEnd();
    }
    else if (mode == CYCLONE_METATILE_BURST)
    {
        sySoundPlayStub(SE_WHOOSH);
        fdActorSelectAnimationStub(whirlwind, WHIRLWIND_ANIMATION_VANISH);
        if (state->kind)
            fdParticleBurstStart();
        for (i = 0; i < CYCLONE_SPIN_TICKS; i++)
        {
            canvas->angle   += TRIG_TURN / 64;
            canvas->command  = CANVAS_UPLOAD_AND_DARKEN_ONE_LEVEL;
            sySynch(1);
        }
        caster->update = NULL;
        caster->facing = caster->savedFacing;
        tick           = 0;
        while (state->count != 0)
        {
            if (tick == CYCLONE_TOUCH_TICK)
                fdPsynergyRunTouchedScripts();
            sySynch(1);
            tick++;
        }
        if (state->kind)
            fdParticleBurstEnd();
    }
    else
    {
        sySoundPlayStub(SE_WHOOSH);
        fdActorSelectAnimationStub(whirlwind, WHIRLWIND_ANIMATION_VANISH);
        for (i = 0; i < CYCLONE_SPIN_TICKS; i++)
        {
            caster->facing  += FACING_STEP;
            canvas->angle   += TRIG_TURN / 64;
            canvas->command  = CANVAS_UPLOAD_AND_DARKEN_ONE_LEVEL;
            sySynch(1);
        }
    }
    sySoundPlayStub(SE_WHOOSH);
    fdActorReleaseStub(whirlwind);
    caster->update = NULL;
    caster->facing = caster->savedFacing;
    fdBattleEffectEndCanvasSprite();
    syHeapSlotRelease(HEAP_SLOT_BATTLE_EFFECT);
}

// The ticks fdActorDescendInWhirlwind's actor spins down in its whirlwind, and
// how high above where it lands and how far out it starts, in pixels.
#define DESCEND_TICKS  128
#define DESCEND_HEIGHT 96
#define DESCEND_RADIUS 32

// The actor arrives in a whirlwind (SPRITE_WHIRLWIND) that spins down from
// above, as the leader does at a teleporter's end in Jupiter Lighthouse and
// Mars Lighthouse: as the screen transition starts it circles inside it for
// DESCEND_TICKS, from DESCEND_HEIGHT up and DESCEND_RADIUS out down to where it
// stands, then the whirlwind vanishes with a whoosh and the camera follows the
// actor again.
void fdActorDescendInWhirlwind(Sint32 actorId)
{
    ACTOR *actor       = fdActorGetById(actorId);
    Sint32 angle       = actor->facing;
    Uint8  motionFlags = actor->motionFlags;
    ACTOR *whirlwind;
    FIXED  x, y, z;
    Sint32 spin;
    FIXED  position[3];
    Sint32 i;

    fdCameraMoveWithinMapBounds(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    actor->motionFlags = 0;
    actor->update      = fdActorUpdateSpin;
    whirlwind          = fdActorSpawn(
        SPRITE_WHIRLWIND, actor->x.fixed, actor->y.fixed, actor->z.fixed);
    fdActorSelectAnimationStub(whirlwind, WHIRLWIND_ANIMATION_SPIN);
    whirlwind->scaleX = toFIXED(3) / 2;
    whirlwind->scaleY = toFIXED(1);
    x                 = actor->x.fixed;
    y                 = actor->y.fixed;
    z                 = actor->z.fixed;
    spin              = 0;
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdScriptStartScreenTransition();
    for (i = 0; i < DESCEND_TICKS; i++)
    {
        position[0] = x;
        position[1] =
            y + syCos(i * (TRIG_TURN / 4 / DESCEND_TICKS)) * DESCEND_HEIGHT;
        position[2] = z;
        syVectorAddPolarOffset(syCos(i * (TRIG_TURN / 4 / DESCEND_TICKS))
                                   * DESCEND_RADIUS,
                               spin,
                               position);
        SET_ACTOR_POSITION(actor, position[0], position[1], position[2]);
        spin += TRIG_TURN / 64;
        SET_ACTOR_POSITION(whirlwind,
                           actor->x.fixed,
                           actor->y.fixed - toFIXED(6),
                           actor->z.fixed);
        sySynch(1);
    }
    fdActorSetPosAndResetMotionStub(actor, x, y, z);
    sySoundPlayStub(SE_WHOOSH);
    fdActorSelectAnimationStub(whirlwind, WHIRLWIND_ANIMATION_VANISH);
    fdScriptWait(15);
    fdActorReleaseStub(whirlwind);
    actor->update      = NULL;
    actor->facing      = angle;
    actor->motionFlags = motionFlags;
    sySynch(1);
    fdCameraFollowActor(actorId, 1);
}

// The actor appears in a whirlwind, as the leader does at a teleporter's end in
// Jupiter Lighthouse: once the screen transition is done, a whirlwind
// (SPRITE_WHIRLWIND) widens on the unseen, spinning actor for
// WHIRLWIND_RESIZE_TICKS, then vanishes with a whoosh as the actor grows back
// from half its size and shows again.
void fdActorAppearInWhirlwind(Sint32 actorId)
{
    ACTOR *actor = fdActorGetById(actorId);
    Sint32 angle = actor->facing;
    ACTOR *whirlwind;
    Sint32 i;

    actor->update = fdActorUpdateSpin;
    actor->scaleX = 0;
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorSetSpriteFlagsStub(fdActorGetById(actorId), 0);
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    whirlwind = fdActorSpawn(
        SPRITE_WHIRLWIND, actor->x.fixed, actor->y.fixed, actor->z.fixed);
    fdActorSelectAnimationStub(whirlwind, WHIRLWIND_ANIMATION_SPIN);
    whirlwind->scaleX = toFIXED(1) / 2;
    whirlwind->scaleY = toFIXED(3) / 4;
    for (i = 0; i < WHIRLWIND_RESIZE_TICKS; i++)
    {
        whirlwind->scaleX += WHIRLWIND_RESIZE_STEP;
        whirlwind->scaleY += toFIXED(1) / 128;
        sySynch(1);
    }
    whirlwind->scaleX = toFIXED(3) / 2;
    whirlwind->scaleY = toFIXED(1);
    sySoundPlayStub(SE_WHOOSH);
    fdActorSelectAnimationStub(whirlwind, WHIRLWIND_ANIMATION_VANISH);
    actor->scaleY = actor->scaleX = toFIXED(1) / 2;
    for (i = 0; i < ACTOR_RESIZE_TICKS; i++)
    {
        actor->scaleY = actor->scaleX = actor->scaleX + WHIRLWIND_RESIZE_STEP;
        sySynch(1);
    }
    fdActorSetSpriteFlagsStub(fdActorGetById(actorId), SPRITE_FLAG_SHADOW);
    fdScriptWait(10);
    fdActorReleaseStub(whirlwind);
    actor->update = NULL;
    actor->facing = angle;
}

// What Blaze does (BLAZE_STATE.mode).
typedef enum BLAZE_MODE
{
    BLAZE_FLICKER     = 0, // cast at nothing with no torch in reach: a flicker
    BLAZE_LIGHT_TORCH = 1, // cast at nothing: lights the nearest torch in reach
    BLAZE_SPRAY       = 2, // cast at a target: the jet of flame
    BLAZE_LONG_SPRAY  = 3  // the jet, faster and longer
                           // (FIELD_STATE.blazeLongSpray)
} BLAZE_MODE;

// The flames of Blaze's jet, and the smoke puffs they leave.
#define BLAZE_FLAMES           16
// The ticks a flame of the jet lives, in BLAZE_LONG_SPRAY and otherwise.
#define BLAZE_LONG_FLAME_TICKS 33
#define BLAZE_FLAME_TICKS      25

// Blaze's state (heap slot HEAP_SLOT_BATTLE_EFFECT): the flame tiles, 16 flames
// and 16 smoke puffs with their motion, where the jet starts and where it
// points, and the actor it has reached.
typedef struct BLAZE_STATE
{
    // No code names it.
    Uint8                   unused[4096];
    EFFECT_SPR              flames[BLAZE_FLAMES];
    FIELD_PSYNERGY_PARTICLE flameMotion[BLAZE_FLAMES];
    EFFECT_SPR              puffs[BLAZE_FLAMES];
    FIELD_PSYNERGY_PARTICLE puffMotion[BLAZE_FLAMES];
    Sint32                  origin[3];
    Uint16                  flameTile;
    Uint16                  puffTile;
    Uint16                  angle;
    Uint16                  targetAngle;
    Sint16                  hitObject;
    Sint8                   hit;
    Sint8                   emitting;
    Sint32                  speed;
    Sint32                  lifetime;
    Sint32                  gravity;
    Sint8                   mode; // BLAZE_MODE.
} BLAZE_STATE;

// Each tick of Blaze's jet of flame (fdPsynergyBlaze): while it flows a flame
// leaves the caster every fourth tick, growing and falling as it flies, and
// burns out at the end of its life or on meeting a wall or a solid actor, every
// other flame leaving a puff of smoke that rises for 32 ticks. The jet swings
// toward its aim (targetAngle) by at most 1/64 turn a tick.
void fdBlazeUpdateSpray(void)
{
    BLAZE_STATE             *state = (BLAZE_STATE *)RamHeapSlots->battleEffect;
    FIELD_EFFECT_STATE      *scene = RamHeapSlots->fieldEffectState;
    FIELD_STATE             *field = RamHeapSlots->fieldState;
    EFFECT_SPR              *sprite;
    FIELD_PSYNERGY_PARTICLE *particle;
    FIELD_PSYNERGY_PARTICLE *puff;
    Sint32                   pos[3];
    Sint32                   i;
    Sint32                   j;
    Uint16                   target;
    Sint32                   turn;

    if (state->emitting != 0 && (TickCount & 3) == 0)
    {
        particle = state->flameMotion;
        for (i = 0; i < BLAZE_FLAMES; i++, particle++)
        {
            if (particle->timer == -1)
            {
                sprite = &state->flames[i];
                if (scene->target != NULL)
                    sprite->depth = fdActorGetSpriteDepth(scene->target);
                else
                    sprite->depth = fdActorGetSpriteDepth(scene->caster);
                if (state->mode == BLAZE_LONG_SPRAY)
                {
                    state->speed    = toFIXED(12) / 5;
                    state->lifetime = BLAZE_LONG_FLAME_TICKS;
                    state->gravity  = toFIXED(3) / 32;
                }
                else
                {
                    state->speed    = toFIXED(9) / 5;
                    state->lifetime = BLAZE_FLAME_TICKS;
                    state->gravity  = toFIXED(1) / 8;
                }
                SET_POSITION(particle,
                             state->origin[0],
                             state->origin[1],
                             state->origin[2]);
                particle->velocityX = 0;
                particle->velocityY = -(toFIXED(6) / 5);
                particle->velocityZ = 0;
                syVectorAddPolarOffset(
                    state->speed, state->angle, &particle->velocityX);
                particle->timer = 0;
                break;
            }
        }
    }

    state->hit = 0;
    particle   = state->flameMotion;
    for (i = 0; i < BLAZE_FLAMES; i++, particle++)
    {
        if (particle->timer == -1)
            continue;
        sprite         = &state->flames[i];
        sprite->scaleY = sprite->scaleX =
            particle->timer * (toFIXED(1) / 25) + toFIXED(1) / 2;
        sprite->oam.index =
            state->flameTile + (((particle->timer >> 1) + i) & 3) * 32;
        if (state->angle > DEGtoANG(180))
            sprite->depth--;
        else
            sprite->depth++;
        fdEffectSpriteDrawAtWorldPos(sprite, particle);
        if (++particle->timer == state->lifetime)
            particle->timer = -1;
        for (j = 0; j < FIELD_ACTOR_COUNT; j++)
        {
            ACTOR *other = field->actors[j];
            if (other != NULL && other->script != NULL
                && (other->collisionFlags & ACTOR_SOLID)
                && other != scene->caster && other != scene->target
                && fdPsynergyCheckOverlap(
                       &particle->x, 2, &other->x.fixed, other->radius - 2)
                       >= 0)
            {
                state->hit       = 1;
                state->hitObject = j;
                particle->timer  = -1;
                break;
            }
        }
        if (FIELD_METATILE(particle->x) != FIELD_METATILE(state->origin[0])
            || FIELD_METATILE(particle->z) != FIELD_METATILE(state->origin[2]))
        {
            pos[0] = particle->x;
            pos[1] = particle->y;
            pos[2] = particle->z;
            if (fdMapGridCheckCollisionStub(scene->caster, pos) > 0)
                particle->timer = -1;
        }
        if (particle->timer == -1 && (i & 1))
        {
            pos[0] = particle->x;
            pos[1] = particle->y - (syRandom() << 2);
            pos[2] = particle->z;
            syVectorAddPolarOffset(
                toFIXED(10), state->angle + DEGtoANG(180), pos);
            syVectorAddPolarOffset(toFIXED(12), syRandom(), pos);
            puff = &state->puffMotion[i];
            SET_POSITION(puff, pos[0], pos[1], pos[2]);
            puff->timer = 0;
        }
        if (state->hit != 0)
            break;
        fdAdvanceWithGravity3D(&particle->x, DAMPING_SCALE, state->gravity);
    }

    particle = state->puffMotion;
    for (i = 0; i < BLAZE_FLAMES; i++, particle++)
    {
        if (particle->timer >= 0)
        {
            sprite = &state->puffs[i];
            sprite->oam.index =
                state->puffTile + ((particle->timer >> 2) & 7) * 8;
            pos[0] = particle->x;
            pos[1] = particle->y;
            pos[2] = particle->z;
            fdCameraWorldToScreen(pos);
            sprite->x = pos[0];
            sprite->y = pos[2];
            fdEffectSpriteDraw(sprite);
            particle->y += toFIXED(4) / 5;
            if (++particle->timer == 32)
                particle->timer = -1;
        }
    }

    target = scene->angle8 - DEGtoANG(90);
    turn   = (Sint16)(state->targetAngle - state->angle);
    if ((Uint16)(state->targetAngle - target) - (Uint16)(state->angle - target)
        == TRIG_TURN / 2)
    {
        state->angle = state->angle + TRIG_TURN / 64;
    }
    else
    {
        if (turn > TRIG_TURN / 64)
            turn = TRIG_TURN / 64;
        if (turn < -(TRIG_TURN / 64))
            turn = -(TRIG_TURN / 64);
        state->angle = state->angle + turn;
    }
}

#undef CYCLONE_WHIRLWIND_RISE_TICKS
#undef CYCLONE_WHIRL_TICKS
#undef CYCLONE_SPIN_TICKS
#undef CYCLONE_TOUCH_TICK
#undef WHIRLWIND_RESIZE_STEP
#undef WHIRLWIND_RESIZE_TICKS
#undef ACTOR_RESIZE_TICKS
#undef DESCEND_TICKS
#undef DESCEND_HEIGHT
#undef DESCEND_RADIUS
#undef WHIRLWIND_ANIMATION_SPIN
#undef WHIRLWIND_ANIMATION_VANISH
#undef CYCLONE_SPREAD_KEPT
#undef CYCLONE_SPREAD_SCALE
#undef BLAZE_LONG_FLAME_TICKS
#undef BLAZE_FLAME_TICKS

// Blaze cast on a target: runs fdPsynergyBlaze.
void fdPsynergyBlazeOnTarget(void)
{
    fdPsynergyBlaze();
}
