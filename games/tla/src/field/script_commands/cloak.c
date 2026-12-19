// Cloak, Douse, falling particles and steering a lifted target.

#include "../script_commands_internal.h"
#include "../psynergy_effects.h"
#include "field/field_engine.h"
#include "field/field_psynergy_state.h"
#include "field/field_state.h"
#include "field/sprite.h"

// The Psynergy request that ends Cloak, without paying PP: what the ground
// check (fdEffectCheckCloakTile) makes when the caster does not stand on a tile
// it can hide on.
#define CLOAK_END    (ABILITY_CLOAK | ACT_PACKED)
// The times the caster blinks as Cloak hides it.
#define CLOAK_BLINKS 10

// An event of Cloak: when the controlled character does not stand on a tile
// Cloak can hide on, requests CLOAK_END (Cloak, packed).
void fdEffectCheckCloakTile(void)
{
    FIELD_STATE *event  = RamHeapSlots->fieldState;
    ACTOR       *leader = fdActorLookup(fdPartyGetLeaderActor());

    if (fdMapGridIsCloakMetatile(
            leader->x.fixed, leader->z.fixed, leader->layer)
        == 0)
        event->psynergy = ABILITY_CLOAK | ACT_PACKED;
}

// Show the Cloaked caster again: stop checking the ground under it, then
// flicker it back into view over twenty ticks and clear the cloak
// (fdPsynergyRunEnd).
void fdPsynergyEndCloak(void)
{
    ACTOR *caster =
        ((FIELD_EFFECT_STATE *)RamHeapSlots->fieldEffectState)->caster;
    SPR           *sprite = caster->sprite;
    SPR_ANIMATION *entry  = sprite->entries[0];
    Uint32         i;

    slSoundPlayStub(SE_CAST);
    slCloseEvent(fdEffectCheckCloakTile);
    fdActorSelectAnimationStub(caster, ANIM_STILL);
    caster->update = 0;

    // Blink between the flicker palette half transparent and solid...
    for (i = 0; i < 5; ++i)
    {
        entry->colorMode = SPRITE_COLOR_WHITE;
        sprite->flags    = SPRITE_FLAG_OUTLINED;
        sprite->dirty    = 1;
        slSynch(2);
        sprite->dirty = 1;
        sprite->flags = 0;
        slSynch(2);
    }

    // ...then between the flicker palette and the caster's own.
    for (i = 0; i < 5; ++i)
    {
        entry->colorMode = SPRITE_COLOR_WHITE;
        sprite->flags    = 0;
        sprite->dirty    = 1;
        slSynch(2);
        entry->colorMode = SPRITE_COLOR_NORMAL;
        sprite->dirty    = 1;
        slSynch(2);
    }

    sprite->flags                = SPRITE_FLAG_SHADOW;
    MainRoutineStateWork.cloaked = 0;
}

// Starts the Cloak metatile check if the leader is hidden. fdEngineRun calls it
// as a scene loads, since MainRoutineStateWork.cloaked outlives the scene.
void fdPsynergyResumeCloakCheck(void)
{
    if (MainRoutineStateWork.cloaked != 0)
        slSetEvent(fdEffectCheckCloakTile, EVENT_PASS_TICK);
}

// Cloak the caster: flicker it CLOAK_BLINKS times, leave it half transparent,
// then check the ground under it every tick. When it cannot hide where it
// stands, show it again at once.
void fdPsynergyStartCloak(void)
{
    FIELD_STATE *event = RamHeapSlots->fieldState;
    ACTOR       *caster =
        ((FIELD_EFFECT_STATE *)RamHeapSlots->fieldEffectState)->caster;
    SPR           *sprite = caster->sprite;
    SPR_ANIMATION *entry  = sprite->entries[0];
    Uint32         n;
    void           (*check)(void);
    Sint32         order;

    slSoundPlayStub(SE_PSYNERGY_START);
    fdActorSelectAnimationStub(caster, ANIM_STILL);
    caster->update = 0;

    for (n = 0; n < CLOAK_BLINKS; n++)
    {
        entry->colorMode = SPRITE_COLOR_WHITE;
        sprite->dirty    = 1;
        sprite->flags    = SPRITE_FLAG_OUTLINED;
        slSynch(2);
        sprite->dirty = 1;
        sprite->flags = 0;
        slSynch(2);
    }

    order            = EVENT_PASS_TICK;
    sprite->flags    = SPRITE_FLAG_OUTLINED;
    entry->colorMode = SPRITE_COLOR_NORMAL;
    sprite->dirty    = 1;
    check            = fdEffectCheckCloakTile;
    slSetEvent(check, order);
    MainRoutineStateWork.cloaked = 1;
    check();
    if (event->psynergy == CLOAK_END)
    {
        fdPsynergyEndCloak();
        event->psynergy = 0;
    }
}
