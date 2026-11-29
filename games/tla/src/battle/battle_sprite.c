// Each enemy class's battle sprite, palette, size, attack effect, hop, impact, defeat sound and
// effect height getters. Part of battle.c.

// Returns the class's defeat-sound kind, 0 to 4, or -1 for none; a fallen enemy's sound is
// SE_ENEMY_CRY plus it. Reads any index unchecked.
Uint32 btSpriteGetDefeatSound(Sint32 index)
{
    Uint32 kind = BattleSprites[index].defeatSound;

    if ((Sint32)kind > 4)
        kind = -1U;
    return kind;
}

// The last enemy with a row in BattleSprites (battle_sprites.c).
#define ENEMY_CLASS_LAST 386

// Returns the class's battle sprite, row 0's for a class out of range.
Sint32 btSpriteGetSprite(Sint32 index)
{
    if ((Uint32)index > ENEMY_CLASS_LAST)
        return BattleSprites[0].animation;
    return BattleSprites[index].animation;
}

// Returns the class's sprite palette. For a class out of range it returns row 0's sprite, not a
// palette.
Sint32 btSpriteGetPalette(Sint32 index)
{
    if ((Uint32)index > ENEMY_CLASS_LAST)
        return BattleSprites[0].animation;
    return BattleSprites[index].palette;
}

// Returns 1 for a small class, which takes one enemy sprite slot instead of two and stands closer
// to its neighbours; 0 out of range.
Sint32 btSpriteIsSmall(Sint32 index)
{

    Bool   result;
    Uint32 flags;

    if ((Uint32)index > ENEMY_CLASS_LAST)
        return 0;
    result = FALSE;
    flags  = BattleSprites[index].isSmall;
    if (flags)
        result = TRUE;
    return result;
}

// Returns the battle effect a class's plain attack shows, 1 for none or out of range.
Uint32 btSpriteGetAttackEffect(Uint32 index)
{
    Uint16 value;

    if (index > ENEMY_CLASS_LAST)
        return 1;
    value = BattleSprites[index].attackEffect;
    return value ? value : 1;
}

// Returns how high a class hops as it runs up to attack, in pixels; 0 out of range.
Uint32 btSpriteGetAttackHop(Uint32 index)
{
    Uint16 value;

    if (index > ENEMY_CLASS_LAST)
        return 0;
    value = BattleSprites[index].attackHop;
    return value ? value : 0;
}

// Returns 1 for a class whose blow lands with a heavier impact; 0 out of range.
Sint32 btSpriteHasHeavyImpact(Sint32 index)
{
    if ((Uint32)index > ENEMY_CLASS_LAST)
        return 0;
    return BattleSprites[index].heavyImpact;
}

// Returns the height an animation is drawn at over a class, in pixels, or 0 for its size's default;
// 0 out of range.
Uint32 btSpriteGetEffectHeight(Uint32 index)
{
    if (index > ENEMY_CLASS_LAST)
        return 0;
    return BattleSprites[index].effectHeight;
}
