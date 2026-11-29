// A unit's part in the battle stagings: a beast called up, an attack, an item's use and a cast, the
// flash when a unit is hit, and a downed unit's removal from the battle and its graphics. Part of
// battle.c.

void btObjectReset(BATTLE_OBJECT *battleObject, Sint32 keep);

// The sprite slot a called beast borrows, after the six enemy slots.
#define BEAST_SPRITE_SLOT     7

// The ticks a called beast takes to drop in, and to rise away.
#define BEAST_ARRIVAL_TICKS   30
#define BEAST_DEPARTURE_TICKS 16

// A critical hit's zoom on the attacker and its target, in percent: from CRITICAL_ZOOM_START,
// CRITICAL_ZOOM_GAIN more by the end of the run up.
#define CRITICAL_ZOOM_START   100
#define CRITICAL_ZOOM_GAIN    30

// The ticks the battle background darkens through before an item's effect, a BACKGROUND_LEVEL_STEP
// each: to two thirds of its brightness.
#define ITEM_DARKEN_TICKS     20

// The beasts called up in battle (ABILITY_WILD_WOLF to ABILITY_CALL_DULLAHAN): for a call that
// lands, saves the battle object it borrows and brings in the beast's enemy (ENEMY_WILD_WOLF for
// Wild Wolf and so on) to play the attack; returns the save, or NULL for any other ability.
// btMotionDismissBeast undoes it.
SAVED_BATTLE_OBJECT *btMotionCallBeast(BATTLE_PLAN *plan, BATTLE_PRESENTATION_STATE *state)
{
    Sint32               single;
    BATTLE_OBJECT       *battleObject;
    SAVED_BATTLE_OBJECT *saved;
    Uint16               ids[UNIT_MAX];
    MOTION_OBJECT       *object;
    MOTION_OBJECT       *actor;
    Sint32               enemyId;
    Sint32               count;
    Sint32               i;

    if ((Uint32)(plan->staging - STAGING_BEAST_ATTACK)
            > STAGING_BEAST_PSYNERGY - STAGING_BEAST_ATTACK
        || plan->failure != 0)
        return NULL;
    {
        Uint8 sides = (plan->unitId ^ plan->targetIds[0]) & UNIT_ID_ENEMY_BIT;
        single      = sides != 0;
    }
    saved             = syHeapAllocateEWRAM(sizeof(SAVED_BATTLE_OBJECT));
    saved->single     = single;
    saved->reactivate = 0;
    switch (plan->abilityId)
    {
        case ABILITY_WILD_WOLF    : enemyId = ENEMY_WILD_WOLF; break;
        case ABILITY_EMU          : enemyId = ENEMY_EMU; break;
        case ABILITY_ROC          : enemyId = ENEMY_ROC; break;
        case ABILITY_SALAMANDER   : enemyId = ENEMY_SALAMANDER; break;
        case ABILITY_ORC          : enemyId = ENEMY_ORC; break;
        case ABILITY_HARPY        : enemyId = ENEMY_HARPY; break;
        case ABILITY_GRAND_GOLEM  : enemyId = ENEMY_GRAND_GOLEM; break;
        case ABILITY_CERBERUS     : enemyId = ENEMY_DREAD_HOUND; break;
        case ABILITY_WYVERN       : enemyId = ENEMY_WYVERN; break;
        case ABILITY_PIXIE        : enemyId = ENEMY_PIXIE; break;
        case ABILITY_DINOX        : enemyId = ENEMY_DINOX; break;
        case ABILITY_GRYPHON      : enemyId = ENEMY_GRYPHON; break;
        case ABILITY_LIVING_ARMOR : enemyId = ENEMY_LIVING_ARMOR; break;
        case ABILITY_CHIMERA      : enemyId = ENEMY_CHIMERA; break;
        case ABILITY_BLUE_DRAGON  : enemyId = ENEMY_BLUE_DRAGON; break;
        case ABILITY_FAERY        : enemyId = ENEMY_FAERY; break;
        case ABILITY_ELDER_WOOD   : enemyId = ENEMY_ELDER_WOOD; break;
        case ABILITY_LICH         : enemyId = ENEMY_DOOMSAYER; break;
        case ABILITY_TROLL        : enemyId = ENEMY_TROLL; break;
        case ABILITY_MINOTAUR     : enemyId = ENEMY_MINOTAURUS; break;
        case ABILITY_GHOST_SOLDIER: enemyId = ENEMY_GHOST_ARMY; break;
        case ABILITY_MACETAIL     : enemyId = ENEMY_MACETAIL; break;
        case ABILITY_FIRE_DRAGON  : enemyId = ENEMY_FIRE_DRAGON; break;
        case ABILITY_WEIRD_NYMPH  : enemyId = ENEMY_WEIRD_NYPMH; break;
        case ABILITY_SUCCUBUS     : enemyId = ENEMY_SIREN; break;
        case ABILITY_ESTRE_WOOD   : enemyId = ENEMY_ESTRE_WOOD; break;
        case ABILITY_MANTICORE    : enemyId = ENEMY_MANTICORE; break;
        case ABILITY_PHOENIX      : enemyId = ENEMY_PHOENIX; break;
        case ABILITY_CALL_ZOMBIE  : enemyId = ENEMY_ZOMBIE; break;
        case ABILITY_CALL_DEMON   : enemyId = ENEMY_RED_DEMON; break;
        case ABILITY_CALL_DULLAHAN: enemyId = ENEMY_DULLAHAN; break;
        default:
            // No beast of its own: the first enemy row after ENEMY_NONE.
            enemyId = ENEMY_VENUS_DJINNI_UNUSED_QUARTZ;
            break;
    }
    saved->classId = enemyId;
    if (!single)
    {
        saved->unitId = (plan->unitId ^ UNIT_ID_ENEMY_BIT) & UNIT_ID_ENEMY_BIT;
        if (btObjectGet(saved->unitId)->object == NULL)
        {
            saved->reactivate = 1;
#if FIX_FUNCTION_SIGNATURES
            btObjectReset(btObjectGet(saved->unitId), FALSE);
#else
            // UB: called without keep, so the function reads an argument it was never given.
            ((void (*)())btObjectReset)(btObjectGet(saved->unitId));
#endif
            btObjectGet(saved->unitId)->scale = toFIXED(6) / 5;
        }
    }
    else
    {
        saved->unitId = plan->unitId;
    }
    state->actor = saved->unitId;
    actor        = btObjectGet(plan->unitId)->object;
    fdActorSelectAnimationStub(actor, POSE_CAST);
    fdActorSetAnimationSpeedStub((ACTOR *)actor, ANIM_STEP_NORMAL);
    syIOWriteQueueStore16((Uint32)&REG_BLDCNT, BLDCNT_TGT2_ALL | BLDCNT_EFFECT_BLEND);
    sySoundPlayStub(SE_CAST);
    sySynch(10);
    if (single)
    {
        btHighlightSetSpriteMode(saved->unitId, SPRITE_SEMI_TRANSPARENT);
    }
    else
    {
        count = btUnitListIds((saved->unitId != 0) + 1, ids);
        for (i = 0; i < count; i++)
            btHighlightSetSpriteMode(ids[i], SPRITE_SEMI_TRANSPARENT);
    }
    for (i = 0; i != BLEND_WEIGHT_MAX; i++)
    {
        REG_BLDALPHA = (i << 8) | (BLEND_WEIGHT_MAX - i);
        sySynch(1);
    }

    battleObject = btObjectGet(saved->unitId);
    object       = battleObject->object;
    if (single)
    {
        btObjectDestroySprites(saved->unitId);
    }
    else
    {
        count = btUnitListIds((saved->unitId != 0) + 1, ids);
        for (i = 0; i < count; i++)
        {
            btObjectDestroySprites(ids[i]);
            btObjectReleaseSpriteSlots(ids[i]);
        }
    }
    syWordsCopyEntry(saved, btObjectGet(saved->unitId), sizeof(BATTLE_OBJECT));
    btObjectReset(btObjectGet(saved->unitId), single);
    btObjectGet(saved->unitId)->scale = toFIXED(6) / 5;
    if (single)
        saved->buf = syHeapAllocateEWRAM(32768);
    else
        saved->buf = ActorSpriteSlots;
    i = fdSpritePictureCacheLoadStub(BEAST_SPRITE_SLOT,
                                     saved->buf,
                                     btSpriteGetSprite(saved->classId),
                                     btSpriteGetPalette(saved->classId));
    if (i != 0)
    {
        battleObject->resource =
            btSpriteGetSprite(saved->classId) + (BEAST_SPRITE_SLOT << RESOURCE_SLOT_SHIFT);
        if (!single)
            saved->buf = NULL;
    }
    else
    {
        battleObject->resource = btSpriteGetSprite(saved->classId);
        if (single)
            syHeapRelease(saved->buf);
        saved->buf = (Uint32 *)i;
    }
    ids[0] = saved->unitId;
    ids[1] = BATTLE_UNIT_LIST_END;
    btObjectSpawnObjectsForList((Sint16 *)ids, 1, 0);
    object->y     = toFIXED(40);
    object->angle = plan->targetIds[0] <= ALLY_MAX ? 0 : DEGtoANG(180);
    btHighlightSetSpriteMode(saved->unitId, SPRITE_SEMI_TRANSPARENT);
    for (i = 0; i < BEAST_ARRIVAL_TICKS; i++)
    {
        object->y          = toFIXED((BEAST_ARRIVAL_TICKS - 1 - i) * 3);
        object->velocityY  = 0;
        // Four turns as it drops.
        object->angle     += TRIG_TURN * 4 / BEAST_ARRIVAL_TICKS;
        if (i < BLEND_WEIGHT_MAX)
            REG_BLDALPHA = ((BLEND_WEIGHT_MAX - i) << 8) | i;
        sySynch(1);
    }
    btHighlightSetSpriteMode(saved->unitId, SPRITE_OPAQUE);
    return saved;
}

// Frees the borrowed buffer and releases the motion graphics slot.
void btMotionReleaseBuffer(SAVED_BATTLE_OBJECT *saved)
{
    MOTION_OBJECT *object = btObjectGet(saved->unitId)->object;

    if (saved->buf != NULL)
    {
        fdSpriteSkipToStopStub(btActorGetSprite(object, 0));
        sySynch(1);
        syHeapRelease(saved->buf);
        saved->buf = NULL;
        {
            SPR *record   = btActorGetSprite(object, 0);

            record->flags = SPRITE_FLAG_KEEP_PICTURE | record->flags;
        }
        fdSpriteRemoveAnimationAtStub(btActorGetSprite(object, 0), 0);
    }
}

// Sends the called beast away and puts back the battle object btMotionCallBeast saved, then frees
// the save.
void btMotionDismissBeast(SAVED_BATTLE_OBJECT *saved)
{
    Uint16         ids[UNIT_MAX];
    MOTION_OBJECT *object;
    Sint32         unitId;
    Sint32         count;
    Sint32         i;

    unitId = saved->unitId;
    object = btObjectGet(unitId)->object;
    syIOWriteQueueStore16((Uint32)&REG_BLDCNT, BLDCNT_TGT2_ALL | BLDCNT_EFFECT_BLEND);
    btHighlightSetSpriteMode(unitId, SPRITE_SEMI_TRANSPARENT);
    for (i = 0; i != BEAST_DEPARTURE_TICKS; i++)
    {
        Sint32 fade;

        // Two turns as it rises, fading out over the second half.
        object->y      = toFIXED(i * 4);
        object->angle += DEGtoANG(45);
        fade           = i * 2 - BEAST_DEPARTURE_TICKS;
        if (fade < 0)
            fade = 0;
        if (fade < BLEND_WEIGHT_MAX)
            REG_BLDALPHA = (fade << 8) | (BLEND_WEIGHT_MAX - fade);
        sySynch(1);
    }
    btObjectDestroySprites(unitId);
    syWordsCopyEntry(btObjectGet(saved->unitId), saved, sizeof(BATTLE_OBJECT));
    if (saved->reactivate)
    {
        btObjectMarkForRelease(unitId);
        btMotionDestroyAllSlotObjects();
    }
    fdSpritePictureCacheLoadStub(BEAST_SPRITE_SLOT, 0, 0, 0);
    if (saved->single)
    {
        ids[0] = unitId;
        ids[1] = BATTLE_UNIT_LIST_END;
        btObjectSpawnObjectsForList((Sint16 *)ids, 1, 0);
        btHighlightSetSpriteMode(unitId, SPRITE_SEMI_TRANSPARENT);
    }
    else
    {
        count = btUnitListIds((saved->unitId != 0) + 1, ids);
        for (i = 0; i < count; i++)
        {
            Sint32 resource = btEnemySpriteLoadIntoSlots(ids[i]);

            if (resource)
                btObjectGet(ids[i])->resource = resource;
        }
        btObjectSpawnObjectsForList((Sint16 *)ids, 1, 0);
        for (i = 0; i < count; i++)
            btHighlightSetSpriteMode(ids[i], SPRITE_SEMI_TRANSPARENT);
    }
    btMotionReturnToSpot(unitId);
    SET_POSITION(object, object->targetX, object->targetY, object->targetZ);
    for (i = 0; i < BLEND_WEIGHT_MAX; i++)
    {
        object->y    = 0;
        REG_BLDALPHA = ((BLEND_WEIGHT_MAX - i) << 8) | i;
        sySynch(1);
    }
    if (saved->single)
    {
        btHighlightSetSpriteMode(unitId, SPRITE_OPAQUE);
    }
    else
    {
        Sint32 total = btUnitListIds((saved->unitId != 0) + 1, ids);

        for (i = 0; i < total; i++)
            btHighlightSetSpriteMode(ids[i], SPRITE_OPAQUE);
    }
}

// Plays an attack: the attacker runs up to its first target and the blow lands. A miss makes the
// target hop back ("nimbly dodges the blow"); a critical hit zooms in on the pair with only the two
// of them shown.
Sint32 btStagingRunAttack(BATTLE_PLAN *plan, Sint32 mode)
{
    BATTLE_PRESENTATION_STATE state;
    void                     *object;
    SPR                      *animation;
    UNIT                     *unit;
    Sint16                    criticalPair[3];
    Sint32                    critical;
    BATTLE_BACKGROUND_STATE  *background;
    void                     *saved;
    Sint32                    angle;
    Sint32                    adjusted;
    Sint32                    facingAngle;
    Sint32                    ticks;
    Sint32                    missed;
    Sint32                    index;
    Bool                      zoomOnCritical;
    Uint32                    actorId;
    BATTLE_OBJECT            *battleObject;

    background   = RamHeapSlots->battleBg;
    actorId      = plan->unitId;
    battleObject = btObjectGet(actorId);
    // The camera swings round to watch the run up from the side: it takes the attacker's bearing
    // from the battlefield's centre, an eighth of a turn back for a party member and three eighths
    // on for an enemy, within half a turn, and turns halfway there from the party's action view.
    {
        Sint32 x = battleObject->anchorX;
        FIXED  z;

        battleObject->object->x = x;
        z                       = battleObject->anchorZ;
        battleObject->object->z = z;
        angle                   = (Uint16)syAtan(x, z);
        adjusted                = angle - DEGtoANG(45);
        if (actorId > ALLY_MAX)
            adjusted = angle + TRIG_TURN * 3 / 8;
    }
    adjusted    &= DEGtoANG(180) - 1;
    facingAngle  = (adjusted - YAW_PARTY_ACTION) / 2 + YAW_PARTY_ACTION;
    if (background->targetYaw == facingAngle)
    {
        background->targetYaw = facingAngle;
        sySynch(1);
    }
    else
    {
        background->targetYaw = facingAngle;
        sySynch(1);
    }

    btHighlightSetModes(0, HIGHLIGHT_OFF);
    btStagingBuildTargetList(plan, &state);
    if (state.kind == EFFECT_ID_SEVERE_BLOW)
        mnPartyStatusDrawStub(RamHeapSlots->battleState->partyStatus & ~PARTY_STATUS_SHOW_PP);
    saved = btMotionCallBeast(plan, &state);
    unit  = syUnitGet(state.actor);
    // DEAD: syUnitGet's result is not used; the ROM keeps the call.
    syUnitGet(state.actors[0]);
    critical  = plan->targetCritical[0];
    missed    = plan->targetMultiplier[0] == 0;

    object    = btObjectGet(plan->unitId)->object;
    animation = btActorGetSprite(object, 0);
    ticks     = fdSpriteAnimationSumCommandLengthsStub(animation->entries[0]->animationId, 2, 1);
    // An enemy whose attack is the burst leaps where it stands.
    if (state.kind == ATTACK_EFFECT_BURST)
        fdActorSelectAnimationStub(object, POSE_LEAP);
    else
        btMotionApproachTarget(
            state.actor, state.actors[0], ticks, toFIXED(btSpriteGetAttackHop(unit->enemyId)));
    if ((mode & ATTACK_WITH_PARTNER) && plan->unitId != plan->partnerId
        && plan->partnerId != (state.actors[0] & UNIT_ID_ENEMY_BIT))
    {
        object    = btObjectGet(plan->partnerId);

        animation = btActorGetSprite(((BATTLE_OBJECT *)object)->object, 0);
        ticks = fdSpriteAnimationSumCommandLengthsStub(animation->entries[0]->animationId, 2, 1);
        btMotionApproachTarget(plan->partnerId,
                               state.actors[0],
                               ticks,
                               toFIXED(btSpriteGetAttackHop(syUnitGet(plan->partnerId)->enemyId)));
        fdActorSetAnimationSpeedStub((ACTOR *)((BATTLE_OBJECT *)object)->object, ANIM_STEP_NORMAL);
    }
    fdActorSetAnimationSpeedStub((ACTOR *)btObjectGet(state.actor)->object, ANIM_STEP_NORMAL);

    if ((Uint16)state.actors[0] <= ALLY_MAX)
        state.side = EFFECT_SIDE_PARTY;
    else
        state.side = EFFECT_SIDE_ENEMIES;

    // Both windows cover the battle view, lines 16 to 135, between the top window and the party
    // status.
    REG_WIN0H = WIN_RANGE(0, DISPLAY_WIDTH);
    REG_WIN0V = WIN_RANGE(16, 136);
    REG_WIN1H = WIN_RANGE(0, DISPLAY_WIDTH);
    REG_WIN1V = WIN_RANGE(16, 136);
    REG_WININ = WININ_WIN0_BG0 | WININ_WIN0_BG1 | WININ_WIN0_BG2 | WININ_WIN0_OBJ | WININ_WIN0_CLR
              | WININ_WIN1_BG0 | WININ_WIN1_BG2 | WININ_WIN1_OBJ | WININ_WIN1_CLR;
    REG_WINOUT   = WINOUT_WIN01_BG0 | WINOUT_WIN01_CLR | WINOUT_WINOBJ_ALL;
    REG_DISPCNT |= DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;

    if (missed != 0)
    {
        sySynch(10);
        btMotionHopBack(state.actors[0]);
        sySynch(2);
        sySynch(4);
        sySynch(10);
        btPlaybackPush(PLAYBACK_UNIT_NAME, plan->targetIds[0]);
        btPlaybackPush(PLAYBACK_MESSAGE, (Uint32)&MsgNimblyDodgesBlow);
        btPlaybackRunAll();
        btMotionReturnToSpot(state.actors[0]);
    }
    else
    {
        zoomOnCritical = FALSE;
        state.prelude  = 0;
        if (plan->battleEffect != 0)
            state.prelude = 1;
        if (critical != 0)
            state.kind += EFFECT_ID_CRITICAL_OFFSET;
        if (state.kind != EFFECT_ID_CRITICAL_OFFSET + ATTACK_EFFECT_BURST && critical != 0)
        {
            zoomOnCritical        = TRUE;
            background->keepRange = 1;
            criticalPair[0]       = state.actor;
            criticalPair[1]       = state.firstTarget;
            criticalPair[2]       = BATTLE_UNIT_LIST_END;
            btActorSpawnObjectsForList(criticalPair, 0);
        }
        // The battle effect starts 8 ticks before the run up ends, at least one tick after it
        // began; a critical hit zooms in on the pair meanwhile.
        ticks -= 8;
        if (ticks <= 0)
            ticks = 1;
        {
            Sint32 first;
            Sint32 second;

            for (index = 0; index != ticks; index++)
            {
                if (zoomOnCritical != 0)
                {
                    first  = state.actor;
                    second = state.firstTarget;
                    btCameraSetViewAtPairMidpoint(
                        first, second, index * CRITICAL_ZOOM_GAIN / ticks + CRITICAL_ZOOM_START);
                }
                sySynch(1);
            }
        }
        sySetEvent(btPlaybackRun, EVENT_PASS_TICK);
        if (state.kind != 0)
        {
            if (saved)
                btMotionReleaseBuffer(saved);
            BATTLE_EFFECT_RUN(&state, plan->battleEffect);
        }
        if (saved)
        {
            btMotionDismissBeast(saved);
            syHeapRelease(saved);
        }
        btPlaybackWaitForReady();
        if (critical != 0)
        {
            background->keepRange = 0;
            btObjectPutKeepingPoses();
            btCameraSetView(0, 0, 0, BATTLE_ZOOM_NORMAL);
        }
        btMotionReturnToSpot(state.actors[0]);
    }
    if (!saved)
        btMotionReturnToSpot(state.actor);
    return 0;
}

// Marks the item in `slot` broken; returns -1 for an empty slot.
Sint32 gmInventoryBreakStub(Sint32 owner, Sint32 slot);

// Plays an item's use: the camera turns to the user's side, the user raises the item and, for an
// item with a battle effect, the battle background dims to two thirds while the effect plays with
// its messages. Then the item is spent as its use type says: used up, broken one time in eight, or
// the Hermes' Water left an Empty Bottle. When a used-up item empties its slot, the user's later
// item commands this turn (`selection` is this one) follow their items to their new slots, or lose
// theirs (-1).
Sint32 btStagingRunItem(BATTLE_PLAN *plan, Sint32 unused, BATTLE_ACTION_RECORD *selection)
{
    BATTLE_PRESENTATION_STATE state;
    MOTION_OBJECT            *object;
    Sint32                    i;
    Sint32                    inventoryEntry;
    UNIT                     *unit;
    ITEM_DEFINITION          *item;
    BATTLE_BACKGROUND_STATE  *background = RamHeapSlots->battleBg;
    Sint32                    targetYaw;

    if (plan->unitId > FELIX)
        targetYaw = YAW_ENEMY_ACTION;
    else
        targetYaw = YAW_PARTY_ACTION;
    if (background->targetYaw != targetYaw)
        background->targetYaw = targetYaw;
    btStagingBuildTargetList(plan, &state);
    btHighlightSetModes(0, HIGHLIGHT_OFF);
    {
        BATTLE_OBJECT *slot = btObjectGet(state.actor);
        BATTLE_STATE  *battle;
        Uint8         *mode;

        battle = RamHeapSlots->battleState;
        mode   = &battle->actingAnimation;
        object = slot->object;
        fdActorSelectAnimationStub(object, *mode);
    }
    fdActorSetAnimationSpeedStub((ACTOR *)object, ANIM_STEP_NORMAL);
    if (plan->targetIds[0] <= ALLY_MAX)
        state.side = EFFECT_SIDE_PARTY;
    else
        state.side = EFFECT_SIDE_ENEMIES;

    for (i = 0; i != state.count; i++)
    {
        SPR   *animation = btActorGetSprite(btObjectGet(state.actors[i])->object, 0);
        Sint32 entryIndex;

        for (entryIndex = 0; entryIndex != animation->count - 1; entryIndex++)
            state.params[i][entryIndex] = animation->entries[entryIndex]->colorMode;
    }

    sySetEvent(btPlaybackRun, EVENT_PASS_TICK);
    if (state.kind != 0)
    {
        FIXED       fade;
        HEAP_SLOTS *heap;

        i    = 0;
        heap = RamHeapSlots;
        fade = 0;
        do
        {
            BATTLE_STATE *battle = heap->battleState;

            if (i < ITEM_DARKEN_TICKS)
            {
                Uint16 *palette    = battle->palette;
                FIXED   value      = toFIXED(1) - fade;

                battle->brightness = value;
                btColorBufferScale(
                    palette, (Uint32)BATTLE_BG_PALETTE, value, BATTLE_BACKGROUND_COLORS);
            }
            sySynch(1);
            i++;
            fade += BACKGROUND_LEVEL_STEP;
        } while (i < ITEM_DARKEN_TICKS);
        BATTLE_EFFECT_RUN(&state, plan->battleEffect);
    }
    else
    {
        sySynch(60);
    }
    btPlaybackWaitForReady();
    fdActorSelectAnimationStub(object, POSE_STANDING);
    for (i = 0; i != state.count; i++)
        btMotionReturnToSpot(state.actors[i]);

    unit           = syUnitGet(selection->unitId);
    inventoryEntry = unit->inventory[selection->param];
    item           = gmItemGetDirectStub(inventoryEntry);
    if (item->useType == ITEM_USE_CONSUMED)
    {
        Sint32 result = gmInventoryRemoveStub(selection->unitId, selection->param);
        Sint32 index  = selection->param;
        if (result == INVENTORY_REMOVE_LAST)
        {
            BATTLE_STATE *battle = RamHeapSlots->battleState;
            Uint32        row;

            for (row = 0; row < BATTLE_ACTION_CAPACITY; row++)
            {
                if (battle->actions[row].command == COMMAND_ITEM
                    && battle->actions[row].unitId == selection->unitId)
                {
                    if (battle->actions[row].param == index)
                        battle->actions[row].param = -1;
                    else if (battle->actions[row].param > index)
                        battle->actions[row].param--;
                }
            }
        }
    }
    else if (item->useType == ITEM_USE_MAY_BREAK)
    {
        if ((gmBattleRandomStub() & 7) == 0)
        {
            btPlaybackPush(PLAYBACK_ITEM_NAME, unit->inventory[selection->param]);
            btPlaybackPush(PLAYBACK_MESSAGE, (Uint32)&MsgItemBroke);
            gmInventoryBreakStub(selection->unitId, selection->param);
            btPlaybackRunAll();
        }
    }
    else if (item->useType == ITEM_USE_EMPTIES)
    {
        if ((inventoryEntry & INVENTORY_ITEM_ID_MASK) == ITEM_HERMES_WATER)
            inventoryEntry = ITEM_EMPTY_BOTTLE;
        unit->inventory[selection->param] = inventoryEntry;
    }
    return 0;
}

// Draws a unit's body in colour mode value on each of its sprites (SPRITE_COLOR_WHITE for a hit's
// flash, its own palette to end it), and its other layers in their plain colours.
void btObjectSetColorMode(MOTION_OBJECT *object, Sint32 value)
{
    Sint32          index = 0;
    Sint32          childIndex;
    Sint32          count;
    SPR            *record;
    SPR_ANIMATION  *child;
    SPR_ANIMATION **children;
    Uint8           mask = SPRITE_PICTURE_NONE;
    Uint8           frame;

    for (; (record = btActorGetSprite(object, index)) != NULL; index++)
    {
        children         = &record->entries[1];
        child            = record->entries[0];
        frame            = child->picture;
        count            = record->count;
        child->colorMode = value;
        // DEAD: each picture is read and ORed with SPRITE_PICTURE_NONE, which stores
        // SPRITE_PICTURE_NONE whatever it was; the ROM keeps the loads and the ORs.
        child->picture   = frame | mask;
        for (childIndex = 1; childIndex < count; childIndex++)
        {
            child             = *children++;
            child->colorMode  = SPRITE_COLOR_NORMAL;
            child->picture   |= SPRITE_PICTURE_NONE;
        }
    }
}

// Plays Psynergy, a Djinni or an enemy's cast. The camera turns toward the targets from the
// caster's side, the caster raises its hand and glows in its element (no glow for a Djinni); then
// the cast fails ("blocked" or too little PP) or its battle effect plays with its playback, and the
// targets return to their spots. The party status window is drawn without its PP row meanwhile.
// `mode` is a BATTLE_CAST_KIND: STAGING_CAST plays CAST_PSYNERGY, STAGING_DJINNI CAST_DJINNI and
// STAGING_ENEMY_CAST CAST_ENEMY.
Sint32 btStagingRunPsynergyCast(BATTLE_PLAN *plan, Sint32 mode)
{
    BATTLE_PRESENTATION_STATE state;
    BATTLE_BACKGROUND_STATE  *background = RamHeapSlots->battleBg;
    MOTION_OBJECT            *object;
    HEAP_SLOTS               *heap;
    void                     *saved;
    Sint32                    isDjinni;
    Sint32                    targetIndex;

    if (plan->battleEffect & EFFECT_VIEW_ACROSS)
    {
        if (plan->unitId <= ALLY_MAX)
            background->targetYaw = YAW_ENEMY_ACTION;
        else
            background->targetYaw = YAW_BEHIND_ENEMIES;
        background->ticks = 60;
    }
    else
    {
        MOTION_OBJECT *actor   = btObjectGet(plan->unitId)->object;
        Uint32         target  = plan->targetIds[0];
        Uint32         actorId = plan->unitId;
        Sint32         angle   = (Uint16)syAtan(actor->x, actor->z);
        Sint32         targetYaw;

        if (actorId <= ALLY_MAX)
            targetYaw = angle - TRIG_TURN * 3 / 32;
        else
            targetYaw = angle + TRIG_TURN * 3 / 32;
        targetYaw = (Sint16)targetYaw;
        targetYaw +=
            ((actorId <= ALLY_MAX ? YAW_PARTY_ACTION : YAW_ENEMY_ACTION) - targetYaw) * 3 / 4;
        if (!((actorId <= ALLY_MAX) ^ (target <= ALLY_MAX)))
            targetYaw = actorId <= ALLY_MAX ? TRIG_TURN * 9 / 64 : -(TRIG_TURN * 9 / 64);
        if (background->targetYaw != targetYaw)
            background->targetYaw = targetYaw;
    }
    if (plan->battleEffect & EFFECT_VIEW_REVERSED)
    {
        if (plan->unitId <= ALLY_MAX)
            background->targetYaw = YAW_ENEMY_ACTION;
        else
            background->targetYaw = YAW_PARTY_ACTION;
        background->ticks = 60;
    }

    btStagingBuildTargetList(plan, &state);
    isDjinni = mode & CAST_DJINNI;
    if (isDjinni)
        state.prelude = 1;
    btHighlightSetModes(0, HIGHLIGHT_OFF);
    heap = RamHeapSlots;
    mnPartyStatusDrawStub(heap->battleState->partyStatus & ~PARTY_STATUS_SHOW_PP);
    saved  = btMotionCallBeast(plan, &state);
    object = btObjectGet(state.actor)->object;
    fdActorSelectAnimationStub(object, heap->battleState->actingAnimation);
    fdActorSetAnimationSpeedStub((ACTOR *)object, ANIM_STEP_NORMAL);
    sySoundPlayStub(SE_CAST);
    if (mode & CAST_ENEMY)
        btElementGlowPlay(state.actor, plan->element, GLOW_STREAKS, 0);
    else if (!isDjinni)
        btElementGlowPlay(state.actor, plan->element, GLOW_STAR_FIELD, 0);
    if (plan->targetIds[0] <= ALLY_MAX)
        state.side = EFFECT_SIDE_PARTY;
    else
        state.side = EFFECT_SIDE_ENEMIES;

    for (targetIndex = 0; targetIndex != state.count; targetIndex++)
    {
        SPR   *animation = btActorGetSprite(btObjectGet(state.actors[targetIndex])->object, 0);
        Sint32 entryIndex;

        for (entryIndex = 0; entryIndex != animation->count - 1; entryIndex++)
            state.params[targetIndex][entryIndex] = animation->entries[entryIndex]->colorMode;
    }
    if (plan->failure != ACTION_FAILURE_NONE)
    {
        if (plan->failure == ACTION_FAILURE_SEALED)
        {
            btPlaybackPush(PLAYBACK_UNIT_NAME, plan->unitId);
            btPlaybackPush(PLAYBACK_MESSAGE, (Uint32)&MsgPsynergyBlocked);
        }
        else
        {
            btPlaybackPush(PLAYBACK_MESSAGE, (Uint32)&MsgCastLacksPp);
        }
        btPlaybackRunAll();
        btBackgroundRestorePalette();
    }
    else
    {
        // The word after the plan in BATTLE_STATE is skipPlayback.
        if (*(Sint32 *)(plan + 1) == 0)
            sySetEvent(btPlaybackRun, EVENT_PASS_TICK);
        if (state.kind)
        {
            if (saved)
                btMotionReleaseBuffer(saved);
            BATTLE_EFFECT_RUN(&state, plan->battleEffect);
        }
        else
        {
            btBackgroundRestorePalette();
        }
        if (saved)
        {
            btMotionDismissBeast(saved);
            syHeapRelease(saved);
        }
        if (*(Sint32 *)(plan + 1) == 0)
            btPlaybackWaitForReady();
        fdActorSelectAnimationStub(object, POSE_STANDING);
        for (targetIndex = 0; targetIndex != state.count; targetIndex++)
            btMotionReturnToSpot(state.actors[targetIndex]);
    }
    return 0;
}

// Flashes a unit as it is hit, white and back twice in its damage pose.
void btMotionFlashHit(Sint32 id, Sint32 unusedA, Sint32 unusedB)
{
    Uint16 selection[2];
    Sint32 target;
    Sint32 flash;

    // DEAD: syUnitGet's result is not used; the ROM keeps the call.
    syUnitGet(id);
    fdActorSelectAnimationStub(btObjectGet(id)->object, POSE_DAMAGE);
    for (flash = 0; flash < 2; flash++)
    {
        target       = BATTLE_UNIT_LIST_END;
        selection[1] = target;
        selection[0] = id;
        mnPartyStatusHighlightMembersStub(selection);
        btObjectSetColorMode(btObjectGet(id)->object, SPRITE_COLOR_WHITE);
        sySynch(2);

        selection[0] = id;
        mnPartyStatusHighlightMembersStub(selection);
        btObjectSetColorMode(btObjectGet(id)->object, btMotionGetSlotPalette(id));
        sySynch(2);
    }

    mnPartyStatusDrawStub(RamHeapSlots->battleState->partyStatus);
}

// Takes unit id out of the battle: off the party's or the enemies' list, its name suffix freed and
// its actions this turn struck off. Returns -1 when it is on neither list.
Sint32 btObjectRemoveFromLists(Sint32 id)
{
    BATTLE_STATE *battle;
    Sint32        i;
    Uint32        j;
    Sint32        unit;

    battle              = RamHeapSlots->battleState;
    syUnitGet(id)->side = BATTLE_SIDE_NONE;
    for (i = 0;; i++)
    {
        unit = battle->partyUnits[i];
        if (unit == id)
        {
            battle->partyUnits[i] = BATTLE_UNIT_REMOVED;
            goto removed;
        }
        if (unit == BATTLE_UNIT_LIST_END)
            break;
    }

    for (j = 0;; j++)
    {
        unit = battle->enemyIds[j];
        if (unit == id)
        {
            battle->enemyIds[j] = BATTLE_UNIT_REMOVED;
            goto removed;
        }
        if (unit == BATTLE_UNIT_LIST_END)
            break;
    }
    return -1;

removed:
    btEnemyReleaseNameLetter(id);
    for (j = 0; j < BATTLE_ACTION_CAPACITY; j++)
    {
        if (battle->actions[j].unitId == id)
            battle->actions[j].unitId = BATTLE_UNIT_LIST_END;
    }
    return 0;
}

// Shows unit id downed: a party member takes POSE_PARTY_HELD; an enemy takes POSE_ENEMY_DOWN, turns
// grey, and four ticks later leaves the battle and dissolves pixel by pixel.
void btMotionShowDowned(Sint32 id)
{
    void          *sprites[4];
    UNIT          *unit;
    SPR           *sprite;
    SPR_ANIMATION *entry;
    Sint32         count;

    unit = syUnitGet(id);
    for (count = 0; (sprite = btActorGetSprite(btObjectGet(id)->object, count)) != 0; count++)
    {
        if (unit->side != BATTLE_SIDE_ENEMY)
            fdSpriteStartAnimationStub(sprite, POSE_PARTY_HELD);
        else
            fdSpriteStartAnimationStub(sprite, POSE_ENEMY_DOWN);
    }

    if (unit->side == BATTLE_SIDE_ENEMY)
    {
        for (count = 0; (sprite = btActorGetSprite(btObjectGet(id)->object, count)) != 0; count++)
        {
            entry            = sprite->entries[0];
            sprites[count]   = sprite;
            entry->colorMode = SPRITE_COLOR_GREY;
            entry->picture   = SPRITE_PICTURE_NONE;
        }
        sySynch(4);
        btObjectRemoveFromLists(id);
        fdSpriteDissolveRunManyStub(sprites, count);
        btObjectMarkForRelease(id);
    }
}
