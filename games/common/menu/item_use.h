#ifndef ALCHEMY_MENU_ITEM_USE_H
#define ALCHEMY_MENU_ITEM_USE_H

// The target id the Psynergy screen passes for an action whose range is
// ABILITY_RANGE_ALL.
#define MENU_TARGET_WHOLE_PARTY 9

// How the item menu can use an item (mnItemClassifyUseMode).
typedef enum ITEM_USE_MODE
{
    // No action, unusable equipment, a teaching item or a battle-only action.
    ITEM_USE_MODE_UNUSABLE   = -1,
    // Use it after the menu closes. This covers field effects and actions
    // marked for neither field nor battle.
    ITEM_USE_MODE_FROM_FIELD = 0,
    ITEM_USE_MODE_CHOOSE_MEMBER =
        1, // Choose a party member to use it on.
           // ABILITY_RANGE_ALL: the whole party at once.
    ITEM_USE_MODE_WHOLE_PARTY = 2
} ITEM_USE_MODE;

// The result of using an item or Psynergy from the menu: its message, counted
// from MsgItemUseResult (mnAbilityApplyToTargets).
typedef enum ITEM_USE_RESULT
{
    ITEM_USE_RESULT_HP_FULLY_RECOVERED = 0,  // "You recovered all HP!"
    ITEM_USE_RESULT_HP_RECOVERED       = 1,  // "You recovered HP!"
    ITEM_USE_RESULT_HP_NOT_RECOVERED   = 2,  // "You couldn't recover HP."
    ITEM_USE_RESULT_PARTY_HP_RECOVERED = 3,  // "Everyone recovered HP!"
    ITEM_USE_RESULT_HP_FULL            = 4,  // "Your HP is maxed out!"
    ITEM_USE_RESULT_PP_FULLY_RECOVERED = 5,  // "You recovered all PP!"
    ITEM_USE_RESULT_PP_RECOVERED       = 6,  // "You recovered some PP!"
    ITEM_USE_RESULT_PP_FULL            = 7,  // "Your PP is maxed out!"
    ITEM_USE_RESULT_PARTY_PP_RECOVERED = 8,  // "Everyone recovered PP!"
    ITEM_USE_RESULT_PP_FULL_UNUSED     = 9,  // a second "Your PP is maxed
                                             // out!", never chosen
    ITEM_USE_RESULT_POISON_PURGED      = 10, // "The poison was purged!"
    ITEM_USE_RESULT_NOT_POISONED       = 11, // "You're not poisoned."
    ITEM_USE_RESULT_REVIVED            = 12, // "You were revived!"
    ITEM_USE_RESULT_NOT_DOWN           = 13, // "You're not down."
    ITEM_USE_RESULT_CURSE_REMOVED      = 14, // "The curse was removed." (never
                                             // chosen)
    ITEM_USE_RESULT_NOT_CURSED         = 15, // "You are not cursed." (never
                                             // chosen)
    ITEM_USE_RESULT_MAX_HP_UP          = 16, // "Your maximum HP increased!"
    ITEM_USE_RESULT_MAX_PP_UP          = 17, // "Your maximum PP increased!"
    ITEM_USE_RESULT_AGILITY_UP         = 18, // "Your Agility increased!"
    ITEM_USE_RESULT_LUCK_UP            = 19, // "Your Luck increased!"
    ITEM_USE_RESULT_ATTACK_UP          = 20, // "Your Attack increased!"
    ITEM_USE_RESULT_DEFENSE_UP         = 21  // "Your Defense increased!"
} ITEM_USE_RESULT;

#endif
