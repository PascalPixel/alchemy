// Enemy formations: choosing, levelling and building a formation's enemies and
// assigning their name suffixes.

#include "battle_internal.h"
#include "edition_values.h"
#include "enemy_ids.h"
#include "macros.h"
#include "battle/formations.h"
#include "battle/range_falloff.h"
#include "game/game.h"
#include "game/stubs.h"

// The formation a battle falls back on when its own is out of range or has no
// sure member: the unused Echo alone, the first of the Djinni battles.
#define FORMATION_FALLBACK       1
// The random swaps that shuffle a FORMATION_LAYOUT_SHUFFLED formation.
#define FORMATION_SHUFFLE_SWAPS  10

// btFormationAverageLevel's reasons a formation may not be chosen: no member
// always appears, an enemy in it is one the party has not defeated, or no
// member has a definition.
#define FORMATION_NO_SURE_MEMBER -1
#define FORMATION_UNMET_ENEMY    -2
#define FORMATION_NO_ENEMY       -3

// Returns a formation's average enemy level for the monster battles, or a
// negative reason it may not be chosen. Every enemy in it must have been
// defeated (ENEMY_DEFEATED_FLAG), unless FLAG_MONSTER_BATTLE_ANY_ENEMY opens
// them all.
Sint32 btFormationAverageLevel(Sint32 formationId)
{
    FORMATION              *formation;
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
    for (memberIndex = 0; memberIndex < FORMATION_MEMBERS; memberIndex++)
    {
        if (formation->maxCounts[memberIndex] == 0)
            continue;
        enemyId = formation->memberIds[memberIndex];
        enemy   = gmEnemyGetDefinitionStub(enemyId + ENEMY_ID_FIRST);
        if (enemy == NULL)
            continue;
        if (!slGameFlagGet(FLAG_MONSTER_BATTLE_ANY_ENEMY)
            && !slGameFlagGet(ENEMY_DEFEATED_FLAG(enemyId + ENEMY_ID_FIRST)))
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
    Sint32 score : 16;  // its average level (btFormationAverageLevel); -1 empty
} FORMATION_CANDIDATE;

// The most formations a monster battle chooses among.
#define FORMATION_POOL_SIZE       32
// How far above the party's level a monster battle's formation may be.
#define FORMATION_LEVEL_MARGIN    3
// Above any formation's average level: where the search for the pool's lowest
// entry starts.
#define FORMATION_SCORE_ABOVE_ALL 999

// Chooses a monster battle's formation for the party's level plus its winning
// streak, at random among those at most FORMATION_LEVEL_MARGIN above it, and
// returns it with the levels its enemies must gain in outMargin.
Sint32 btFormationSelectLevelMatchedCandidate(Sint32 *outMargin)
{
    Sint32               matchCount = 0;
    FORMATION_CANDIDATE *pool =
        slHeapAllocateEWRAM(FORMATION_POOL_SIZE * sizeof *pool);
    Uint16 party[8];
    Sint32 targetLevel = 0;
    Sint32 unitCount   = btPartyPrepareMembers(party);
    Sint32 i;
    Sint32 poolIndex;
    Sint32 result;

    if (unitCount > 0)
    {
        Uint16 *unitCursor = party;

        i                  = unitCount;
        do
        {
            Uint8 level = gmUnitGet(*unitCursor)->level;

            i--;
            unitCursor++;
            targetLevel += level;
        } while (i != 0);
    }

    // The flag byte is -1 once a series has ended, which takes a level off.
    targetLevel  = targetLevel / unitCount;
    targetLevel += (Sint8)slGameFlagGetByte(FLAG_MONSTER_BATTLE_WINS);
    if (targetLevel <= 0)
        targetLevel = 1;
    if (targetLevel > UNIT_LEVEL_MAX)
        targetLevel = UNIT_LEVEL_MAX;

    for (i = 0; i < FORMATION_POOL_SIZE; i++)
        pool[i].score = FORMATION_NO_SURE_MEMBER;

    // A boss beaten in another of its forms marks one form beaten: the
    // Serpent's four-beam one, the Knight's second, Moapa's third, and the Doom
    // Dragon's first only once its last has fallen.
    if (slGameFlagGet(ENEMY_DEFEATED_FLAG(ENEMY_SERPENT)))
        slGameFlagSet(ENEMY_DEFEATED_FLAG(ENEMY_SERPENT_FOUR_BEAMS));
    if (slGameFlagGet(ENEMY_DEFEATED_FLAG(ENEMY_SERPENT_ONE_BEAM)))
        slGameFlagSet(ENEMY_DEFEATED_FLAG(ENEMY_SERPENT_FOUR_BEAMS));
    if (slGameFlagGet(ENEMY_DEFEATED_FLAG(ENEMY_SERPENT_TWO_BEAMS)))
        slGameFlagSet(ENEMY_DEFEATED_FLAG(ENEMY_SERPENT_FOUR_BEAMS));
    if (slGameFlagGet(ENEMY_DEFEATED_FLAG(ENEMY_SERPENT_THREE_BEAMS)))
        slGameFlagSet(ENEMY_DEFEATED_FLAG(ENEMY_SERPENT_FOUR_BEAMS));
    if (slGameFlagGet(ENEMY_DEFEATED_FLAG(ENEMY_KNIGHT)))
        slGameFlagSet(ENEMY_DEFEATED_FLAG(ENEMY_KNIGHT_B));
    if (slGameFlagGet(ENEMY_DEFEATED_FLAG(ENEMY_MOAPA)))
        slGameFlagSet(ENEMY_DEFEATED_FLAG(ENEMY_MOAPA_C));
    if (slGameFlagGet(ENEMY_DEFEATED_FLAG(ENEMY_MOAPA_B)))
        slGameFlagSet(ENEMY_DEFEATED_FLAG(ENEMY_MOAPA_C));
    slGameFlagClear(ENEMY_DEFEATED_FLAG(ENEMY_DOOM_DRAGON_A));
    if (slGameFlagGet(ENEMY_DEFEATED_FLAG(ENEMY_DOOM_DRAGON_H)))
        slGameFlagSet(ENEMY_DEFEATED_FLAG(ENEMY_DOOM_DRAGON_A));

    // Forget the defeated enemies the monster battles exclude.
    for (i = 0; i < ARRAY_COUNT(BattleFormationExcludedEnemies); i++)
        slGameFlagClear(ENEMY_DEFEATED_FLAG(BattleFormationExcludedEnemies[i]));
    // BUG: the three enemies formations 241 to 248 are made of are set by their
    // enemy ids, not their defeated flags, so they stay unavailable unless
    // beaten, and FLAG_DJINNI(DJINNI_SPRITZ), FLAG_DJINNI(DJINNI_ETHER) and
    // flag 0xe6 are set instead.
#if FIX_MONSTER_BATTLE_DEFEATED_FLAGS
    slGameFlagSet(ENEMY_DEFEATED_FLAG(ENEMY_PUNCH_ANT));
    slGameFlagSet(ENEMY_DEFEATED_FLAG(ENEMY_GIANT_BAT));
    slGameFlagSet(ENEMY_DEFEATED_FLAG(ENEMY_WILD_WOLF));
#else
    slGameFlagSet(ENEMY_PUNCH_ANT);
    slGameFlagSet(ENEMY_GIANT_BAT);
    slGameFlagSet(ENEMY_WILD_WOLF);
#endif

    // Each qualifying formation replaces the pool's lowest entry; empty entries
    // score below any level, so the pool fills first.
    for (i = 0; (Uint32)i < FORMATION_COUNT; i++)
    {
        Sint32 score = btFormationAverageLevel(i);

        if (score >= 0 && score <= targetLevel + FORMATION_LEVEL_MARGIN)
        {
            Sint32 lowestIndex = -1;
            Sint32 lowestLevel;

            for (lowestLevel = FORMATION_SCORE_ABOVE_ALL, poolIndex = 0;
                 poolIndex < FORMATION_POOL_SIZE;
                 poolIndex++)
            {
                if (pool[poolIndex].score < lowestLevel)
                {
                    lowestLevel = pool[poolIndex].score;
                    lowestIndex = poolIndex;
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
        FORMATION_CANDIDATE *chosen = &pool[(matchCount * slRandom()) >> 16];

        result                      = chosen->formationId;
        *outMargin                  = targetLevel - chosen->score;
    }
    else
    {
        *outMargin = matchCount;
        result     = FORMATION_FALLBACK;
    }

    slHeapRelease(pool);
    return result;
}

// What an enemy gains a level (btEnemyAdjustLevel), each stat in tenths of a
// point: 9.7 HP, 1.5 PP, 12.3 Attack, 3.3 Defense and 5.1 Agility; and its
// element power in whole points.
#define HP_GAIN_TENTHS      97
#define PP_GAIN_TENTHS      15
#define ATTACK_GAIN_TENTHS  123
#define DEFENSE_GAIN_TENTHS 33
#define AGILITY_GAIN_TENTHS 51
#define ELEMENT_POWER_GAIN  15

// Raises an enemy by levels, or lowers it for a negative count, each stat by a
// fixed amount a level and no lower than 70 percent of what it was.
UNREAD_RESULT btEnemyAdjustLevel(Sint32 unitId, Sint32 levels)
{
    BATTLE_BASE_STATS *base = slHeapAllocateEWRAM(sizeof *base);
    UNIT              *unit = gmUnitGet(unitId);
    Sint32             value;
    Sint32             element;

    slWordsCopyEntry(base, &unit->baseHp, sizeof *base);

    value = unit->baseHp + levels * HP_GAIN_TENTHS / 10;
    CLAMP(value, base->baseHp * 7 / 10, UNIT_ENEMY_HP_MAX);
    unit->baseHp = value;

    value        = unit->basePp + levels * PP_GAIN_TENTHS / 10;
    CLAMP(value, base->basePp * 7 / 10, UNIT_ENEMY_PP_MAX);
    unit->basePp = value;

    value        = unit->baseAttack + levels * ATTACK_GAIN_TENTHS / 10;
    CLAMP(value, base->baseAttack * 7 / 10, UNIT_STAT_MAX);
    unit->baseAttack = value;

    value            = unit->baseDefense + levels * DEFENSE_GAIN_TENTHS / 10;
    CLAMP(value, base->baseDefense * 7 / 10, UNIT_STAT_MAX);
    unit->baseDefense = value;

    value             = unit->baseAgility + levels * AGILITY_GAIN_TENTHS / 10;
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
    slHeapRelease(base);
}

// Raises a unit's base HP by half and base Attack and Defense by a quarter, at
// least 70 percent of the old values and at most UNIT_ENEMY_HP_MAX and
// UNIT_STAT_MAX: an enemy on the HARD level (FLAG_HARD_LEVEL).
void btUnitStrengthen(Sint32 unitId)
{
    BATTLE_BASE_STATS *saved = slHeapAllocateEWRAM(sizeof *saved);
    UNIT              *unit  = gmUnitGet(unitId);
    Sint32             value;

    slWordsCopyEntry(saved, &unit->baseHp, sizeof *saved);
    value = unit->baseHp * 3 / 2;
    CLAMP(value, saved->baseHp * 7 / 10, UNIT_ENEMY_HP_MAX);
    unit->baseHp = value;
    value        = unit->baseAttack * 5 / 4;
    CLAMP(value, saved->baseAttack * 7 / 10, UNIT_STAT_MAX);
    unit->baseAttack = value;
    value            = unit->baseDefense * 5 / 4;
    CLAMP(value, saved->baseDefense * 7 / 10, UNIT_STAT_MAX);
    unit->baseDefense = value;
    gmUnitCalculateStub(unitId);
    slHeapRelease(saved);
}

// The suffixes a kind's mask holds, one bit each.
#define NAME_SUFFIX_MASK_BITS 32

// Gives an enemy its name suffix, which tells it from others of its kind:
// digits abroad and the alphabet in Japanese. The first of a kind goes without
// one (NAME_SUFFIX_COUNT) until a second arrives. Returns -1 when five kinds
// are already listed.
Sint32 btEnemyClaimNameLetter(Sint32 enemyId, Sint32 unused)
{
    BATTLE_STATE *battle;
    Sint32        kindCount;
    Sint32        kindIndex;
    Sint32        attempt;

    battle    = RamHeapSlots->battleState;
    kindCount = battle->enemyKindCount;
    for (kindIndex = 0; kindIndex < kindCount; kindIndex++)
    {
        if (battle->enemyKinds[kindIndex] == enemyId)
            break;
    }
    if (kindIndex != kindCount)
    {
        attempt = 0;
        // The second of its kind: suffixes 0 and 1 both taken.
        if (battle->lastNameLetter[kindIndex] < 0)
        {
            battle->lastNameLetter[kindIndex]  = 1;
            battle->nameLetterMasks[kindIndex] = 3;
            return ENEMY_LETTER_FIRST_TOO | 1;
        }
        // The next suffix after the last given that is free; after 32 tries the
        // last one tried is reused.
        for (; attempt < NAME_SUFFIX_MASK_BITS; attempt++)
        {
            battle->lastNameLetter[kindIndex] =
                (battle->lastNameLetter[kindIndex] + 1) % NAME_SUFFIX_COUNT;
            if ((battle->nameLetterMasks[kindIndex]
                 & (1 << battle->lastNameLetter[kindIndex]))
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
        return NAME_SUFFIX_COUNT;
    }
    return -1;
}

// Frees a departing enemy's name suffix for the next of its kind.
UNREAD_RESULT btEnemyReleaseNameLetter(Sint32 unitId)
{
    BATTLE_STATE *battle = RamHeapSlots->battleState;
    UNIT         *unit;
    Sint32        count = battle->enemyKindCount;
    Sint32        index;
    Sint32        nameLength;
    Sint32        suffix;
    Sint32        enemyId;

    unit = gmUnitGet(unitId);
    if (unit->classId != CLASS_NONE)
        return;

    enemyId = unit->enemyId;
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

    // UB: an empty name shifts by NAME_SUFFIX_MASK_BITS, which the ARM turns
    // into 0, so no suffix is freed. A name with no suffix instead uses its
    // last character as one.
    suffix = NAME_SUFFIX_MASK_BITS;
#if FIX_UNDEFINED_SHIFT
    if (nameLength == 0)
        return;
#endif
    if (nameLength > 0)
        suffix = unit->name[nameLength - 1] - ENEMY_NAME_LETTER_FIRST;
    battle->nameLetterMasks[index] &= ~(1 << suffix);
}

// Gives the first enemy of the kind on the field the first suffix (0), appended
// to its name, once a second of its kind arrives.
void btEnemyLetterFirstOfKind(Sint32 enemyId)
{
    UNIT  *unit;
    Sint32 enemyIndex;
    Sint32 nameIndex;
    Sint32 terminatorIndex;
    Uint8  nameByte;

    for (enemyIndex = 0; enemyIndex < ENEMY_BATTLE_SIZE; enemyIndex++)
    {
        unit     = gmUnitGet(enemyIndex + FIRST_ENEMY_UNIT);
        nameByte = unit->side;
        if (nameByte != BATTLE_SIDE_ENEMY)
            continue;
        if (unit->enemyId != enemyId)
            continue;
        // nameByte still holds BATTLE_SIDE_ENEMY here, used as the index after
        // the suffix; nameIndex holds the terminator, 0.
        nameIndex = 0;
        if (unit->name[0] == 0)
        {
            unit->name[0]        = ENEMY_NAME_LETTER_FIRST;
            unit->name[nameByte] = nameIndex;
            return;
        }
        // The name's end, then the suffix and a new terminator after it.
    scan_slots:
        nameIndex++;
        if (nameIndex > UNIT_NAME_SIZE - 2)
            return;
        nameByte = unit->name[nameIndex];
        if (nameByte != 0)
            goto scan_slots;
        terminatorIndex             = nameIndex + 1;
        unit->name[nameIndex]       = ENEMY_NAME_LETTER_FIRST;
        unit->name[terminatorIndex] = nameByte;
        return;
    }
}

// Returns the enemy id of a random member of the formation that may appear.
Sint32 btFormationGetRandomMember(Sint32 formationId)
{
    Sint32    *choicesBase;
    Sint32     choices[FORMATION_MEMBERS];
    FORMATION *formation;
    Sint32    *choiceCursor;
    Uint8     *maximumCount;
    Uint16    *memberId;
    Sint32     memberIndex;
    Uint32     count;

    count = 0;
    if ((Uint32)formationId >= FORMATION_COUNT)
        formationId = FORMATION_FALLBACK;

    formation    = &Formations[formationId];
    choicesBase  = choices;
    memberId     = formation->memberIds;
    maximumCount = formation->maxCounts;
    choiceCursor = choicesBase;
    for (memberIndex = 0; memberIndex < FORMATION_MEMBERS; memberIndex++)
    {
        if (*maximumCount++ != 0)
        {
            Sint32 id = *memberId;

            count++;
            *choiceCursor++ = id + ENEMY_ID_FIRST;
        }
        memberId++;
    }

    return choices[(slRandom() * count) >> 16];
}

// The enemy sprite slots an enemy takes: one for a small enemy, two for any
// other.
#define ENEMY_SLOTS_TAKEN(enemyId) (2 - (btSpriteIsSmall(enemyId) != 0))

// Builds the battle's enemies from a formation and returns how many there are:
// each member its fewest times and at random up to its most while the sprite
// slots hold them, laid out as the formation says. A monster battle chooses the
// formation for the party's level instead.
Sint32 btFormationBuildEnemyList(Sint32 formationId)
{
    Uint16       *enemyIds;
    BATTLE_STATE *battle;
    FORMATION    *formation;
    Sint32        freeSpriteSlots;
    Sint32        enemyCount;
    Sint32        levelAdjustment;
    Uint16        listBuf[UNIT_MAX];
    Sint32        extraCounts[FORMATION_MEMBERS];
    Sint32        memberCounts[FORMATION_MEMBERS];
    Sint32        memberOrder[FORMATION_MEMBERS];
    Bool          changed;
    Sint32        additionalRoom;
    Sint32        spriteSlots;
    Sint32        fittingCount;
    Sint32        memberEnemyId;
    Sint32        remainingKinds;
    Sint32        copies;
    Uint32        i;
    Sint32        memberIndex;

    battle                 = (BATTLE_STATE *)RamHeapSlots->battleState;
    levelAdjustment        = 0;
    battle->enemyKindCount = 0;
    enemyIds               = listBuf;
    if (slGameFlagGet(FLAG_MONSTER_BATTLE))
        formationId = btFormationSelectLevelMatchedCandidate(&levelAdjustment);
    if ((Uint32)formationId >= FORMATION_COUNT)
        formationId = FORMATION_FALLBACK;
    formation = &Formations[formationId];
    for (memberIndex = 0; memberIndex < FORMATION_MEMBERS
                          && formation->minCounts[memberIndex] == 0;
         memberIndex++)
        ;
    if (memberIndex == FORMATION_MEMBERS)
        formation = &Formations[FORMATION_FALLBACK];

    freeSpriteSlots = ENEMY_SPRITE_SLOTS;
    enemyCount      = 0;
    for (i = 0; i < FORMATION_MEMBERS; i++)
    {
        if (formation->minCounts[i] != 0)
        {
            Sint32 requiredSlots =
                ENEMY_SLOTS_TAKEN(formation->memberIds[i] + ENEMY_ID_FIRST);

            freeSpriteSlots -= requiredSlots * formation->minCounts[i];
        }
    }

    for (i = 0; i < FORMATION_MEMBERS; i++)
    {
        Sint32 minimum;
        Sint32 maximum;

        memberCounts[i] = minimum = formation->minCounts[i];
        maximum                   = formation->maxCounts[i];
        additionalRoom            = maximum - minimum;
        if (additionalRoom > 0)
        {
            Sint32 memberSlots =
                ENEMY_SLOTS_TAKEN(formation->memberIds[i] + ENEMY_ID_FIRST);

            fittingCount = freeSpriteSlots / memberSlots;
            if (fittingCount < additionalRoom)
                additionalRoom = fittingCount;
            extraCounts[i] = ((additionalRoom + 1) * slRandom()) >> 16;
        }
        else
        {
            extraCounts[i] = 0;
        }
    }

    do
    {
        changed = FALSE;
        for (i = 0; i < FORMATION_MEMBERS; i++)
        {
            memberEnemyId = formation->memberIds[i] + ENEMY_ID_FIRST;
            if (extraCounts[i] != 0)
            {
                spriteSlots = ENEMY_SLOTS_TAKEN(memberEnemyId);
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

    battle->layout = formation->layout;
    switch (battle->layout)
    {
        case FORMATION_LAYOUT_SHUFFLED:
            for (i = 0; i < FORMATION_MEMBERS; i++)
                memberOrder[i] = i;
            for (i = 0; i < FORMATION_SHUFFLE_SWAPS; i++)
            {
                Sint32 first        = slRandomBelow(FORMATION_MEMBERS);
                Sint32 second       = slRandomBelow(FORMATION_MEMBERS);
                Sint32 swap         = memberOrder[first];

                memberOrder[first]  = memberOrder[second];
                memberOrder[second] = swap;
            }
            for (i = 0; i < FORMATION_MEMBERS; i++)
            {
                Sint32 copyIndex;
                Sint32 slot = memberOrder[i];

                for (copyIndex = 0; copyIndex < memberCounts[slot]; copyIndex++)
                    enemyIds[enemyCount++] =
                        formation->memberIds[slot] + ENEMY_ID_FIRST;
            }
            break;
        case FORMATION_LAYOUT_INTERLEAVED:
            for (;;)
            {
                Sint32 member;

                remainingKinds = 0;
                for (i = 0; i < FORMATION_MEMBERS; i++)
                {
                    if (memberCounts[i] != 0)
                        memberOrder[remainingKinds++] = i;
                }
                if (remainingKinds == 0)
                    break;
                // One of the members still owed a copy, at random.
                member = memberOrder[(slRandom() * remainingKinds) >> 16];
                enemyIds[enemyCount++] =
                    formation->memberIds[member] + ENEMY_ID_FIRST;
                memberCounts[member]--;
            }
            break;
        default:
            for (i = 0; i < FORMATION_MEMBERS; i++)
            {
                for (copies = 0; copies < memberCounts[i]; copies++)
                    enemyIds[enemyCount++] =
                        formation->memberIds[i] + ENEMY_ID_FIRST;
            }
            break;
    }
    enemyIds[enemyCount]  = 0;
    battle->firstDefeated = ENEMY_BATTLE_SIZE;
    battle->defeatState   = DEFEAT_ONE;
    for (i = FIRST_ENEMY_UNIT; i < (FIRST_ENEMY_UNIT + ENEMY_BATTLE_SIZE); i++)
        slWordsClearEntry(gmUnitGet(i), BATTLE_UNIT_SIZE);

    i = 0;
    if (enemyIds[0] != 0)
    {
        for (;;)
        {
            // Enemies of one kind get distinct suffixes within this encounter.
            Sint32 suffix = btEnemyClaimNameLetter(enemyIds[i], 1);
            UNIT  *unit;
            Sint32 enemyId;

            if (suffix & ENEMY_LETTER_FIRST_TOO)
                btEnemyLetterFirstOfKind(enemyIds[i]);
            gmBattleUnitSetStub(
                i + FIRST_ENEMY_UNIT, enemyIds[i], suffix & ENEMY_LETTER_MASK);
            unit = gmUnitGet(i + FIRST_ENEMY_UNIT);
            if (levelAdjustment != 0)
                btEnemyAdjustLevel(i + FIRST_ENEMY_UNIT, levelAdjustment);
            else if (!slGameFlagGet(FLAG_MONSTER_BATTLE)
                     && slGameFlagGet(FLAG_HARD_LEVEL))
                btUnitStrengthen(i + FIRST_ENEMY_UNIT);
            // Poseidon fights behind his force field, but not in the monster
            // battles.
            battle->forceField = 0;
            enemyId            = unit->enemyId;
            switch (enemyId)
            {
                case ENEMY_POSEIDON:
                case ENEMY_POSEIDON_SECOND_ACTION:
                case ENEMY_POSEIDON_3:
                    if (!slGameFlagGet(FLAG_MONSTER_BATTLE))
                        battle->forceField = 1;
                    break;
            }
            i++;
            if (i >= ENEMY_BATTLE_SIZE || enemyIds[i] == 0)
                break;
        }
    }
    return i;
}
