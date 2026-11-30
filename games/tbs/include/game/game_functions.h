#ifndef ALCHEMY_GAME_FUNCTIONS_H
#define ALCHEMY_GAME_FUNCTIONS_H

// The game module's functions, declared once each in the order of its stub table
// (src/game/stubs.s). game.h includes it for everyone else.

#include "types.h"

struct ABILITY_DEFINITION;
struct DJINN_RECOVERY_TABLE;
struct ENEMY_DEFINITION;
struct ITEM_DEFINITION;
struct LEVEL_UP_RESULT;
struct SUMMON_DEFINITION;
struct UNIT;

// The game module's functions in the order of its stub table (src/game/stubs.s).
struct DJINN_RECOVERY_TABLE  *gmDjinnGetRecoveryTable(Sint32 enemySide);
struct UNIT                  *gmUnitGet(Uint32 unitId);
void                          gmUnitCalculate(Sint32 unitId);
const struct ITEM_DEFINITION *gmItemGetDirect(Sint32 item);
Sint32                        gmInventoryGetQuantity(Sint32 unitId, Sint32 slot);
Sint32                        gmInventoryAddItem(Sint32 unitId, Sint32 itemId);
Sint32                        gmPartyInventoryAdd(Sint32 itemId);
Sint32                        gmInventoryFind(Sint32 unitId, Sint32 itemId);
Sint32                        gmPartyInventoryFindMember(Sint32 itemId);
Sint32                        gmPartyInventoryRemove(Sint32 itemId);
Sint32                        gmInventoryEquip(Sint32 unitId, Sint32 slot);
Sint32                        gmInventoryRemove(Sint32 unitId, Sint32 slot);
Sint32                        gmInventoryBreak(Sint32 unitId, Sint32 slot);
Sint32                        gmInventoryRepair(Sint32 unitId, Sint32 slot);
Uint8                         gmItemGetTargetMode(Sint32 itemId);
Sint32                        gmInventoryGetEquippedItem(struct UNIT *unit, Sint32 type);
struct ABILITY_DEFINITION    *gmAbilityGetDirect(Sint32 abilityId);
Sint32                        gmUnitLearnPsynergy(Sint32 unitId, Sint32 abilityId);
Bool                          gmUnitKnowsPsynergy(Sint32 unitId, Sint32 abilityId);
void                          gmMainRoutineStateInitDefaults(void);
struct LEVEL_UP_RESULT       *gmUnitCheckLevelUp(Sint32 unitId, struct LEVEL_UP_RESULT *gains);
void                          gmPartyInitCharacters(void);
void                          gmUnitLevelNoOperation(void);
struct LEVEL_UP_RESULT       *gmUnitTryLevelUp(Sint32 unitId, struct LEVEL_UP_RESULT *gains);
Bool                          gmFlagGet(Sint32 flag);
Sint32                        gmFlagSet(Sint32 flag);
void                          gmFlagClear(Sint32 flag);
Uint32                        gmFlagToggle(Sint32 flag);
Sint32                        gmFlagGetByte(Sint32 flag);
void                          gmFlagSetByte(Sint32 flag, Sint32 value);
Uint8                         gmFlagIncrementByte(Sint32 flag);
Uint8                         gmFlagDecrementByte(Sint32 flag);
Sint32                        gmFlagGetNibble(Uint32 flag);
void                          gmFlagSetNibble(Sint32 flag, Sint32 value);
void                          gmRestartQuest(void);

// Adds delta to unit unitId's HP, kept from 0 to its maximum, and returns the new HP.
Sint32                        gmUnitAddHp(Sint32 unitId, Sint32 delta);

// Adds delta to unit unitId's PP, kept from 0 to its maximum, and returns the new PP.
Sint16                        gmUnitAddPp(Sint32 unitId, Sint32 delta);
void                          gmUnitRecalculateGauges(Sint32 unitId);
void                          gmUnitSetHp(struct UNIT *unit, Sint32 value);
void                          gmUnitSetPp(struct UNIT *unit, Sint32 value);
Bool                          gmBattleUnitSet(Sint32 unitId, Sint32 enemyId, Sint32 suffix);
Sint32                        gmPartyCountMembers(void);
Sint32                        gmPartyAddMember(Sint32 unitId);
Sint32                        gmPartyListMembers(Sint16 *unitIds);
Sint32                        gmEquipmentRollUnleash(struct UNIT *unit);
Sint32                        gmPartyRemoveMember(Sint32 unitId);
Sint32                        gmUnitGetAttackElement(Sint32 unitId);
Sint32                        gmBattleRollEffectSuccess(Sint32 caster,
                                                        Sint32 target,
                                                        Sint32 element,
                                                        Sint32 effectId,
                                                        Sint32 successScale);
Sint32 gmBattleCalculateAttackDamage(Sint32 attack,
                                     Sint32 defense,
                                     Sint32 addedPower,
                                     Sint32 elementDifference);
Sint32
gmBattleCalculatePsynergyPower(Sint32 power, Sint32 elementDifference, Sint32 powerMultiplier);
Sint32 gmBattleCalculateRecovery(Sint32 power, Sint32 elementPower, Sint32 powerMultiplier);
const struct ENEMY_DEFINITION *gmEnemyGetDefinition(Sint32 enemyId);
Sint32                         gmBattleRandom(void);
Sint32                         gmDjinnGive(Sint32 unitId, Sint32 element, Sint32 djinnIndex);
Sint32                         gmDjinnSet(Sint32 unitId, Sint32 element, Sint32 djinnIndex);
Uint32  gmDjinnPutOnStandby(Sint32 unitId, Sint32 element, Sint32 djinnIndex);
Sint32  gmDjinnRecoveryRemove(Sint32 unitId, Sint32 element, Sint32 djinnIndex);
Uint32 *gmDjinnRecoveryAddStandby(Uint32 unitId, Uint32 element, Uint32 djinnIndex);
Sint32  gmDjinnTransfer(Sint32 src, Sint32 element, Sint32 djinnIndex, Sint32 target);
Sint32  gmSummonListLearned(Uint8 *output);
const struct SUMMON_DEFINITION *gmSummonDefinitionGetNear(Uint32 summonId);
Sint32                          gmDjinnGetAbilityId(Uint32 element, Uint32 djinni);
void                            gmUnitLevelUpTo(Sint32 unitId, Sint32 targetLevel);
Sint32                          gmUnitGetElementLevel(Sint32 unitId, Sint32 element);
Sint32                          gmDjinnRecoveryCountStandby(Uint8 *counts);
Uint32                          gmDjinnIsSet(Sint32 unitId, Sint32 element, Sint32 djinnIndex);
Bool                            gmDjinnCanSet(Sint32 unitId, Sint32 element, Sint32 djinnIndex);
Sint32                          gmItemCanUnitEquipDirect(Sint32 unitId, Sint32 itemId);
Sint32                          gmItemIsCompatibleWithUnit(Sint32 unitId, Sint32 itemId);
Sint32                          gmInventoryFindEquipped(Sint32 unitId, Sint32 type);
Sint32                          gmPartyAdjustCoins(Sint32 amount);
Sint32                          gmItemGetEquipmentGroup(Sint32 itemId);
Sint32                          gmItemAdjustRareItemStock(Sint32 itemId, Sint32 delta);
Sint32                          gmInventoryCount(Sint32 unitId);
Bool                            gmPartyInventoryHasSpace(void);
Uint32                          gmUnitGetExperienceForLevel(Sint32 unitId, Sint32 level);
void                            gmPartyRestoreHpPp(Sint32 cureConditions);
void                            gmPartyRestorePpInLighthouse(void);
void                            gmPartyStartChildhood(void);
void                            gmPartyEndChildhood(void);
void                            gmUnitGaugeNoOperation(void);
Sint32                          gmDjinnGiveToParty(Sint32 element, Sint32 djinn);
Sint32                          gmPartySumDjinnCounts(Sint32 element);
Sint32                          gmPartyAdjustShopCredit(Sint32 amount);
Sint32                          gmPartyAdjustShopGifts(Sint32 amount);
Sint32                          gmInventoryCheckDiscard(Sint32 unitId, Sint32 slot);
Sint32                          gmInventoryDiscard(Sint32 unitId, Sint32 slot);
Bool                            gmBattleIsReviveEffect(Sint32 effectId);
Sint32                          gmUnitRefreshPsynergy(Sint32 unitId);
Uint32                          gmPartyGetAverageLevel(void);
void                            gmUnitUpdateClass(Sint32 unitId);
Sint32                          gmInventoryCountItem(Sint32 unitId, Sint32 itemId);
Sint32                          gmPartyInventoryCountItem(Sint32 itemId);
Sint32                          gmPartyInventoryDiscard(Sint32 itemId);
void                            gmFlagRefreshLureCap(void);
Sint32                          gmEquipmentGetUnleashRateBonus(struct UNIT *unit);
Uint32                          gmBuildStampGetTime(void);
Sint32                          gmPartyInventoryCountFreeSlots(void);
void                            gmInventorySnapshotSave(void);
void                            gmInventorySnapshotRestore(void);
#endif
