// Enemy formations: the enemies chosen, levelled and lettered. Part of
// battle.c.

#include "battle_internal.h"

// How many name letters tell the enemies of one kind apart: 26 in Japanese, 9
// in the localizations.
#define ENEMY_NAME_SUFFIX_COUNT   JAPANESE_OR(26, 9)
// The letters a kind's mask holds, one bit each.
#define NAME_LETTER_MASK_BITS     32
// The formation a battle falls back on when its own is out of range or has no
// sure member: a lone Vermin.
#define FORMATION_FALLBACK        1
// The random swaps that shuffle a FORMATION_LAYOUT_SHUFFLED formation.
#define FORMATION_SHUFFLE_SWAPS   10

// btFormationAverageLevel's reasons a formation may not be chosen: no member
// always appears, an enemy above MONSTER_BATTLE_OPEN_LEVEL is one the party has
// not defeated, or no member has a definition.
#define FORMATION_NO_SURE_MEMBER  -1
#define FORMATION_UNMET_ENEMY     -2
#define FORMATION_NO_ENEMY        -3
// The monster battles offer an enemy up to this level whether or not the party
// has defeated it.
#define MONSTER_BATTLE_OPEN_LEVEL 3

// Returns a formation's average enemy level for the monster battles, or a
// negative reason it may not be chosen.
Sint32 btFormationAverageLevel(Sint32 formationId)
{
    const FORMATION        *formation;
    const ENEMY_DEFINITION *enemy;
    Uint32                  memberIndex;
    Sint32                  enemyId;
    Sint32                  levelTotal;
    Sint32                  enemyCount;
    // LEFTOVER(frame): an unused local the ROM's frame reserves and never
    // touches.
    UNUSED Sint32           levels[7];

    enemyCount = 0;
    levelTotal = 0;
    formation  = &Formations[formationId];
    for (memberIndex = 0; memberIndex < FORMATION_MEMBERS; memberIndex++)
    {
        if (formation->minCounts[memberIndex] != 0)
            break;
    }
    if (memberIndex == FORMATION_MEMBERS)
        return FORMATION_NO_SURE_MEMBER;
    // The average counts each member that may appear once, whatever its
    // numbers.
    for (memberIndex = 0; memberIndex < FORMATION_MEMBERS; memberIndex++)
    {
        if (formation->maxCounts[memberIndex] == 0)
            continue;
        enemyId = formation->memberIds[memberIndex];
        enemy   = gmEnemyGetDefinitionStub(enemyId + ENEMY_ID_FIRST);
        if (enemy == 0)
            continue;
        if (enemy->level > MONSTER_BATTLE_OPEN_LEVEL
            && !gmFlagGetStub(FLAG_MONSTER_BATTLE_ANY_ENEMY)
            && !gmFlagGetStub(ENEMY_DEFEATED_FLAG(enemyId + ENEMY_ID_FIRST)))
            return FORMATION_UNMET_ENEMY;
        levelTotal += enemy->level;
        enemyCount++;
    }
    if (enemyCount == 0)
        return FORMATION_NO_ENEMY;
    return levelTotal / enemyCount;
}

// A formation that may be chosen for the party's level, with its enemies'
// average level.
typedef struct FORMATION_CANDIDATE
{
    Sint16 formationId; // the formation's row
    Sint16 score;       // its average level (btFormationAverageLevel); -1 empty
} FORMATION_CANDIDATE;

// The sprite slots one of member's enemies takes: two for a large enemy.
#define FORMATION_MEMBER_SLOTS(formation, member)                              \
    (2                                                                         \
     - (btSpriteIsSmall((formation)->memberIds[member] + ENEMY_ID_FIRST)       \
        != 0))

// The most formations a monster battle chooses among.
#define FORMATION_POOL_SIZE       32
// How far above the party's level a monster battle's formation may be.
#define FORMATION_LEVEL_MARGIN    3
// Above any formation's average level: where the search for the pool's lowest
// entry starts.
#define FORMATION_SCORE_ABOVE_ALL 999

// A unit's base stats as they were before its level changed.
typedef struct BATTLE_BASE_STATS
{
    Sint16 baseHp;
    Sint16 basePp;
    // Copied, not read.
    Sint16 hpGauge;
    Sint16 ppGauge;
    Uint16 baseAttack;
    Uint16 baseDefense;
    Uint16 baseAgility;
    // Copied, not read.
    Uint8  baseLuck;
    Uint8  actionCount;
    Uint8  hpRegen;
    Uint8  ppRegen;
    Uint8  unused[2];    // Unit's baseUnused.
    BATTLE_ELEMENT_STATS // Only the base power is read.
        element[ELEMENT_COUNT];
} BATTLE_BASE_STATS;

// Chooses a monster battle's formation for the party's level plus its winning
// streak, at random among those at most 3 above it, and returns it with the
// levels its enemies must gain in outMargin.
Sint32 btFormationSelectLevelMatchedCandidate(Sint32 *outMargin)
{
    Sint32               matchCount = 0;
    FORMATION_CANDIDATE *pool =
        syHeapAllocateEWRAM(FORMATION_POOL_SIZE * sizeof *pool);
    Uint16 party[8];
    Sint32 levelTotal = 0;
    Sint32 partySize  = btPartyPrepareMembers(party);
    Sint32 i;
    Sint32 entry;
    Sint32 targetLevel;
    Sint32 result;

    if (partySize > 0)
    {
        const Uint16 *member = party;

        i                    = partySize;
        do
        {
            levelTotal += gmUnitGetStub(*member++)->level;
        } while (--i != 0);
    }

    // The flag byte is -1 once a series has ended, which takes a level off.
    targetLevel  = levelTotal / partySize;
    targetLevel += (Sint8)gmFlagGetByteStub(FLAG_MONSTER_BATTLE_WINS);
    if (targetLevel <= 0)
        targetLevel = 1;
    if (targetLevel > UNIT_LEVEL_MAX)
        targetLevel = UNIT_LEVEL_MAX;

    for (i = 0; i < FORMATION_POOL_SIZE; i++)
        pool[i].score = -1;

    // Forget the defeated enemies the monster battles exclude.
    for (i = 0; i < ARRAY_COUNT(BattleFormationExcludedEnemies); i++)
    {
        gmEnemyGetDefinitionStub(BattleFormationExcludedEnemies[i]);
        gmFlagClearStub(ENEMY_DEFEATED_FLAG(BattleFormationExcludedEnemies[i]));
    }

    // Each qualifying formation replaces the pool's lowest entry; empty entries
    // score -1, so the pool fills first.
    for (i = 0; i < ARRAY_COUNT(Formations); i++)
    {
        Sint32 score = btFormationAverageLevel(i);

        if (score >= 0 && score <= targetLevel + FORMATION_LEVEL_MARGIN)
        {
            Sint32 lowestIndex = -1;
            Sint32 lowestLevel = FORMATION_SCORE_ABOVE_ALL;

            for (entry = 0; entry < FORMATION_POOL_SIZE; entry++)
            {
                if (pool[entry].score < lowestLevel)
                {
                    lowestLevel = pool[entry].score;
                    lowestIndex = entry;
                }
            }
            if (lowestIndex >= 0)
            {
                pool[lowestIndex].score       = score;
                pool[lowestIndex].formationId = i;
                matchCount++;
            }
        }
    }

    // matchCount includes formations evicted from the pool.
    if (matchCount > FORMATION_POOL_SIZE)
        matchCount = FORMATION_POOL_SIZE;

    if (matchCount != 0)
    {
        FORMATION_CANDIDATE *chosen = &pool[syRandom16Below(matchCount)];

        result                      = chosen->formationId;
        *outMargin                  = targetLevel - chosen->score;
    }
    else
    {
        *outMargin = 0;
        result     = FORMATION_FALLBACK;
    }

    syHeapRelease(pool);
    return result;
}

// The element power an enemy gains a level (btEnemyAdjustLevel). Its other
// stats gain tenths of a point: 9.7 HP, 1.5 PP, 12.3 Attack, 3.3 Defense and
// 5.1 Agility a level.
#define ELEMENT_POWER_GAIN 15

// Raises an enemy by levels, or lowers it for a negative count, each stat by a
// fixed amount a level and no lower than 70 percent of what it was.
UNREAD_RESULT btEnemyAdjustLevel(Sint32 unitId, Sint32 levels)
{
    BATTLE_BASE_STATS *base = syHeapAllocateEWRAM(sizeof *base);
    UNIT              *unit = gmUnitGetStub(unitId);
    Sint32             value;
    Sint32             element;

    syWordsCopy(base, &unit->baseHp, sizeof *base);

    value = unit->baseHp + levels * 97 / 10;
    CLAMP(value, base->baseHp * 7 / 10, UNIT_HP_MAX);
    unit->baseHp = value;

    value        = unit->basePp + levels * 15 / 10;
    CLAMP(value, base->basePp * 7 / 10, UNIT_HP_MAX);
    unit->basePp = value;

    value        = unit->baseAttack + levels * 123 / 10;
    CLAMP(value, base->baseAttack * 7 / 10, UNIT_STAT_MAX);
    unit->baseAttack = value;

    value            = unit->baseDefense + levels * 33 / 10;
    CLAMP(value, base->baseDefense * 7 / 10, UNIT_STAT_MAX);
    unit->baseDefense = value;

    value             = unit->baseAgility + levels * 51 / 10;
    CLAMP(value, base->baseAgility * 7 / 10, UNIT_STAT_MAX);
    unit->baseAgility = value;

    for (element = 0; element < ELEMENT_COUNT; element++)
    {
        value = unit->baseElement[element].power + levels * ELEMENT_POWER_GAIN;
        CLAMP(value, base->element[element].power * 7 / 10, UNIT_ELEMENT_MAX);
        unit->baseElement[element].power = value;
    }

    unit->level += levels;
    gmUnitCalculateStub(unitId);
    syHeapRelease(base);
}

// Gives an enemy its name letter, which tells it from others of its kind:
// digits abroad and the alphabet in Japanese. Returns -1 when five kinds are
// already listed.
Sint32 btEnemyClaimNameLetter(Sint32 enemyId, Sint32 unused)
{
    BATTLE_STATE *battle;
    Sint32        kindCount;
    Sint32        kindIndex;
    Sint32        attempt;
    Sint32        suffix;

    battle    = BattleStateWork;
    kindCount = battle->enemyKindCount;
    for (kindIndex = 0; kindIndex < kindCount; kindIndex++)
    {
        if (battle->enemyKinds[kindIndex] == enemyId)
            break;
    }
    if (kindIndex != kindCount)
    {
        attempt = 0;
        // The second of its kind: letters 0 and 1 both taken.
        if (battle->lastNameLetter[kindIndex] < 0)
        {
            battle->lastNameLetter[kindIndex]  = 1;
            battle->nameLetterMasks[kindIndex] = 3;
            return ENEMY_LETTER_FIRST_TOO | 1;
        }
        // The next letter after the last given that is free; after
        // NAME_LETTER_MASK_BITS tries the last one tried is reused.
        for (; attempt < NAME_LETTER_MASK_BITS; attempt++)
        {
            suffix = (battle->lastNameLetter[kindIndex] + 1)
                   % ENEMY_NAME_SUFFIX_COUNT;
            battle->lastNameLetter[kindIndex] = suffix;
            if ((battle->nameLetterMasks[kindIndex] & (1 << (Sint8)suffix))
                == 0)
                break;
        }
        battle->nameLetterMasks[kindIndex] |= 1
                                           << battle->lastNameLetter[kindIndex];
        return battle->lastNameLetter[kindIndex];
    }
    if (kindCount <= 4)
    {
        battle->lastNameLetter[kindCount]  = -1;
        battle->enemyKinds[kindCount]      = enemyId;
        battle->nameLetterMasks[kindCount] = 0;
        battle->enemyKindCount             = kindCount + 1;
        return ENEMY_NAME_SUFFIX_COUNT;
    }
    return -1;
}

// Frees a departing enemy's name letter for the next of its kind.
UNREAD_RESULT btEnemyReleaseNameLetter(Sint32 unitId)
{
    BATTLE_STATE *battle = BattleStateWork;
    UNIT         *unit;
    Sint32        count = battle->enemyKindCount;
    Sint32        index;
    Sint32        nameLength;
    Sint32        suffixIndex;
    Sint32        enemyId;

    unit = gmUnitGetStub(unitId);
    if (unit->classId != CLASS_NONE)
        return;

    enemyId = unit->id;
    for (index = 0; index < count; index++)
    {
        if (battle->enemyKinds[index] == enemyId)
            break;
    }
    if (index == count || battle->nameLetterMasks[index] == 0)
        return;

    for (nameLength = 0; nameLength < UNIT_NAME_SIZE - 1; nameLength++)
    {
        if (unit->name[nameLength] == 0)
            break;
    }

    // The name's last character is taken as its letter, even in a name with
    // none, and that letter is freed. UB: an empty name shifts 1 by
    // NAME_LETTER_MASK_BITS, past the mask, which the hardware gives as 0, so
    // no letter is freed; UBFIX skips the clear.
    suffixIndex = NAME_LETTER_MASK_BITS;
    if (nameLength > 0)
        suffixIndex = unit->name[nameLength - 1] - ENEMY_NAME_LETTER_FIRST;
#if FIX_UNDEFINED_SHIFT
    if (suffixIndex < NAME_LETTER_MASK_BITS)
#endif
        battle->nameLetterMasks[index] &= ~(1 << suffixIndex);
}

// Gives the first enemy of the kind on the field the first letter (0), appended
// to its name, once a second of its kind arrives.
UNREAD_RESULT btEnemyLetterFirstOfKind(Sint32 enemyId)
{
    UNIT  *unit;
    Sint32 enemyIndex;
    Sint32 nameIndex;

    for (enemyIndex = 0; enemyIndex <= ENEMY_BATTLE_SIZE - 1; enemyIndex++)
    {
        unit = gmUnitGetStub(enemyIndex + FIRST_ENEMY_UNIT);
        if (unit->side != BATTLE_SIDE_ENEMY)
            continue;
        if (unit->id != enemyId)
            continue;
        // The name's end, then the letter and a new terminator after it.
        for (nameIndex = 0; nameIndex <= UNIT_NAME_SIZE - 2; nameIndex++)
        {
            if (unit->name[nameIndex] == 0)
            {
                unit->name[nameIndex]     = ENEMY_NAME_LETTER_FIRST;
                unit->name[nameIndex + 1] = 0;
                break;
            }
        }
        return;
    }
}

// Returns the enemy id of a random member of the formation that may appear.
Sint32 btFormationGetRandomMember(Sint32 formationId)
{
    Sint32           choices[FORMATION_MEMBERS];
    const FORMATION *formation;
    Uint32           choiceCount = 0;
    Sint32           member;

    if (formationId < 0 || formationId >= FORMATION_COUNT)
        formationId = FORMATION_FALLBACK;
    formation = &Formations[formationId];
    for (member = 0; member < FORMATION_MEMBERS; member++)
    {
        if (formation->maxCounts[member] != 0)
            choices[choiceCount++] =
                formation->memberIds[member] + ENEMY_ID_FIRST;
    }
    return choices[syRandom16Below(choiceCount)];
}

// Builds the battle's enemies from a formation and returns how many there are:
// each member its fewest times and at random up to its most while the sprite
// slots hold them, laid out as the formation says. A monster battle chooses the
// formation for the party's level instead.
Sint32 btFormationBuildEnemyList(Sint32 formationId)
{
    Uint16       *enemyKinds;
    BATTLE_STATE *battle;
    FORMATION    *formation;
    Sint32        enemyCount;
    Sint32        levelAdjustment;
    Uint16        listBuf[UNIT_MAX];
    Sint32        extraCounts[FORMATION_MEMBERS];
    Sint32        memberCounts[FORMATION_MEMBERS];
    Sint32        memberOrder[FORMATION_MEMBERS];
    Sint32        freeSpriteSlots;
    Bool          changed;
    Sint32        additionalRoom;
    Sint32        spriteSlots;
    Sint32        fittingCount;
    Sint32        enemyId;
    Sint32        j;
    Sint32        remainingKinds;
    Sint32        copies;
    Uint32        i;
    Sint32        memberIndex;

    battle                 = BattleStateWork;
    levelAdjustment        = 0;
    battle->enemyKindCount = 0;
    enemyKinds             = listBuf;
    if (gmFlagGetStub(FLAG_MONSTER_BATTLE))
        formationId = btFormationSelectLevelMatchedCandidate(&levelAdjustment);
    if (formationId < 0 || formationId >= FORMATION_COUNT)
        formationId = FORMATION_FALLBACK;
    formation = &Formations[formationId];
    for (memberIndex = 0; memberIndex < FORMATION_MEMBERS
                          && formation->minCounts[memberIndex] == 0;
         memberIndex++)
        ;
    if (memberIndex == FORMATION_MEMBERS)
        formation = &Formations[FORMATION_FALLBACK];

    // The enemy sprite slots left once every member's minimum is placed; a
    // large enemy takes two.
    freeSpriteSlots = ENEMY_SPRITE_SLOTS;
    enemyCount      = 0;
    for (i = 0; i < FORMATION_MEMBERS; i++)
    {
        if (formation->minCounts[i] != 0)
        {
            Sint32 requiredSlots  = FORMATION_MEMBER_SLOTS(formation, i);

            freeSpriteSlots      -= requiredSlots * formation->minCounts[i];
        }
    }

    // Each member's extra enemies: a random number from 0 to as many more as
    // its maximum allows and the free slots would hold on their own.
    for (i = 0; i < FORMATION_MEMBERS; i++)
    {
        Sint32 minimum;
        Sint32 maximum;

        memberCounts[i] = minimum = formation->minCounts[i];
        maximum                   = formation->maxCounts[i];
        additionalRoom            = maximum - minimum;
        if (additionalRoom > 0)
        {
            Sint32 memberSlots = FORMATION_MEMBER_SLOTS(formation, i);

            fittingCount       = freeSpriteSlots / memberSlots;
            if (fittingCount < additionalRoom)
                additionalRoom = fittingCount;
            extraCounts[i] = ((additionalRoom + 1) * syRandom()) >> 16;
        }
        else
        {
            extraCounts[i] = 0;
        }
    }

    // The extras then take the shared slots one per member a pass, in member
    // order, until none fits.
    do
    {
        changed = FALSE;
        for (i = 0; i < FORMATION_MEMBERS; i++)
        {
            enemyId = formation->memberIds[i] + ENEMY_ID_FIRST;
            if (extraCounts[i] != 0)
            {
                spriteSlots = 2 - (btSpriteIsSmall(enemyId) != 0);
                if (spriteSlots > freeSpriteSlots)
                {
                    extraCounts[i] = 0;
                }
                else
                {
                    memberCounts[i]++;
                    extraCounts[i]--;
                    freeSpriteSlots -= spriteSlots;
                    changed          = TRUE;
                }
            }
        }
    } while (changed);

    // The list of enemy ids, in the order the battle type gives, ended by 0.
    battle->layout = formation->layout;
    switch (battle->layout)
    {
        case FORMATION_LAYOUT_SHUFFLED:
            // The members' order shuffled by ten random swaps.
            for (i = 0; i < FORMATION_MEMBERS; i++)
                memberOrder[i] = i;
            for (i = 0; i < FORMATION_SHUFFLE_SWAPS; i++)
            {
                Sint32 first        = syRandom16Below(FORMATION_MEMBERS);
                Sint32 second       = syRandom16Below(FORMATION_MEMBERS);
                Sint32 swap         = memberOrder[first];

                memberOrder[first]  = memberOrder[second];
                memberOrder[second] = swap;
            }
            for (i = 0; i < FORMATION_MEMBERS; i++)
            {
                Sint32 copyIndex;
                Sint32 slot = memberOrder[i];

                for (copyIndex = 0; copyIndex < memberCounts[slot]; copyIndex++)
                    enemyKinds[enemyCount++] =
                        formation->memberIds[slot] + ENEMY_ID_FIRST;
            }
            break;
        case FORMATION_LAYOUT_INTERLEAVED:
            // Each enemy drawn from a random member with any left.
            for (;;)
            {
                remainingKinds = 0;
                for (i = 0; i < FORMATION_MEMBERS; i++)
                {
                    if (memberCounts[i] != 0)
                        memberOrder[remainingKinds++] = i;
                }
                if (remainingKinds == 0)
                    break;
                j = memberOrder[syRandom16Below(remainingKinds)];
                enemyKinds[enemyCount++] =
                    formation->memberIds[j] + ENEMY_ID_FIRST;
                memberCounts[j]--;
            }
            break;
        default:
            for (i = 0; i < FORMATION_MEMBERS; i++)
            {
                copies = memberCounts[i];
                for (j = 0; j < copies; j++)
                    enemyKinds[enemyCount++] =
                        formation->memberIds[i] + ENEMY_ID_FIRST;
            }
            break;
    }
    // No kind has fallen yet (a slot past the last), and the enemy units start
    // cleared.
    enemyKinds[enemyCount] = 0;
    battle->firstDefeated  = ENEMY_BATTLE_SIZE;
    battle->defeatState    = DEFEAT_ONE;
    for (i = FIRST_ENEMY_UNIT; i < FIRST_ENEMY_UNIT + ENEMY_BATTLE_SIZE; i++)
        syWordsClear(gmUnitGetStub(i), BATTLE_UNIT_SIZE);

    i = 0;
    // Each enemy unit, with its name letter (btEnemyClaimNameLetter) and, in a
    // monster battle, the level margin.
    if (enemyKinds[0] != 0)
    {
        for (;;)
        {
            Sint32 suffixCode = btEnemyClaimNameLetter(enemyKinds[i], 1);

            if (suffixCode & ENEMY_LETTER_FIRST_TOO)
                btEnemyLetterFirstOfKind(enemyKinds[i]);
            gmBattleUnitSetStub(i + FIRST_ENEMY_UNIT,
                                enemyKinds[i],
                                suffixCode & ENEMY_LETTER_MASK);
            // DEAD: the unit is fetched and not used; the ROM keeps the call.
            gmUnitGetStub(i + FIRST_ENEMY_UNIT);
            if (levelAdjustment != 0)
                btEnemyAdjustLevel(i + FIRST_ENEMY_UNIT, levelAdjustment);
            i++;
            if (i >= ENEMY_BATTLE_SIZE || enemyKinds[i] == 0)
                break;
        }
    }
    return i;
}

#undef NAME_LETTER_MASK_BITS
#undef FORMATION_FALLBACK
#undef FORMATION_SHUFFLE_SWAPS
#undef ELEMENT_POWER_GAIN
#undef FORMATION_SCORE_ABOVE_ALL
#undef FORMATION_NO_SURE_MEMBER
#undef FORMATION_UNMET_ENEMY
#undef FORMATION_NO_ENEMY
#undef MONSTER_BATTLE_OPEN_LEVEL
