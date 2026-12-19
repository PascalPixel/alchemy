#ifndef ALCHEMY_MENU_STATUS_H
#define ALCHEMY_MENU_STATUS_H

// The statuses the Status screens show, as mnStatusScreenListStatuses fills
// them: one byte each, nonzero while the party member has it.
typedef enum UNIT_STAT
{
    CHARACTER_DOWN,   // HP 0; listed only when the caller asks for it
    CHARACTER_POISON, // UNIT.poison 1
    CHARACTER_VENOM,  // UNIT.poison any other nonzero value
    CHARACTER_CURSE,  // UNIT.curse nonzero
    CHARACTER_HAUNT,  // UNIT.haunt nonzero
    CHARACTER_AILMENT_COUNT
} UNIT_STAT;

// STATUS_SCREEN_STATE.page: which screen the party member row belongs to.
typedef enum STAT_SCREEN_PAGE
{
    STATUS_SCREEN_PAGE_STATUS  = 0, // the Status menu (mnStatusScreenRun)
    STATUS_SCREEN_PAGE_CHOOSER = 3  // The party member chooser
                                    // (mnPartyMemberChooserOpen)
} STAT_SCREEN_PAGE;

// Which of the two arrows a menu loaded into its resourceSlots
// (mnLoadStatArrows, or mnLoadDjinnArrows in the Djinn menu) stands beside a
// stat that would change.
typedef enum STAT_ARROW
{
    STAT_ARROW_UP,
    STAT_ARROW_DOWN
} STAT_ARROW;

#endif
