#ifndef ALCHEMY_MENU_DJINN_CHOICE_H
#define ALCHEMY_MENU_DJINN_CHOICE_H

// mnDjinnMenuSelectDjinn's two choosers.
typedef enum DJINN_SELECT_MODE
{
    DJINN_SELECT_DJINNI = 0, // a Djinni in any party member's column
    DJINN_SELECT_ACTION = 1  // what to do with the Djinni chosen
} DJINN_SELECT_MODE;

// What the Djinn menu's choosers return.
typedef enum DJINN_MENU_RESULT
{
    DJINN_RESULT_START       = -2, // Start: the Djinn menu closes.
    DJINN_RESULT_BACK        = -1,
    DJINN_RESULT_CHOSEN      = 1,  // A on a Djinni.
    // A on the preview's "Is this OK?"
    DJINN_RESULT_CONFIRMED   = 1,
    DJINN_RESULT_SET         = 1,
    DJINN_RESULT_STANDBY     = 2,
    DJINN_RESULT_GIVE        = 3,
    DJINN_RESULT_TRADE       = 4,
    DJINN_RESULT_SET_NOW     = 5, // The four commands applied without their
                                  // preview, which no chooser returns.
    DJINN_RESULT_STANDBY_NOW = 6,
    // L: the party member's status.
    DJINN_RESULT_STATUS      = 7,
    DJINN_RESULT_GIVE_NOW    = 8,
    DJINN_RESULT_TRADE_NOW   = 9,
    // Select: the help.
    DJINN_RESULT_HELP        = 10
} DJINN_MENU_RESULT;

// The Djinn change mnDjinnMenuDrawStatPreview previews, with the Djinn in the
// state's sides removePairSlot and addPairSlot.
typedef enum DJINN_PREVIEW_MODE
{
    DJINN_PREVIEW_ADD_AND_SET = 0, // the other's Djinni is added and set
    DJINN_PREVIEW_UNSET       = 1, // the chosen Djinni is unset
    DJINN_PREVIEW_TRADE       = 2, // trade: own Djinni unset if set; other's
                                   // added, set if it was
    DJINN_PREVIEW_NO_CHANGE   = 3, // nothing changes; maximum HP and PP shown
    DJINN_PREVIEW_ADD         = 4  // the other's Djinni is added, set if it was
} DJINN_PREVIEW_MODE;

// mnDjinnMenuRunPreview's pages for a give or trade, which R cycles; the first
// two also index its per-member page counts.
typedef enum DJINN_COMPARE_PAGE
{
    DJINN_COMPARE_PAGE_GIVER    = 0, // the giver's stats and Psynergy
    DJINN_COMPARE_PAGE_RECEIVER = 1, // the receiver's stats and Psynergy
    DJINN_COMPARE_PAGE_BOTH     = 2  // both party members' stats, shown first
} DJINN_COMPARE_PAGE;

// The preview loop's four operations, as its confirmation text describes them
// (mnDjinnMenuRunPreview's mode).
typedef enum DJINN_COMPARE_OPERATION
{
    DJINN_COMPARE_TRADE   = 0,
    DJINN_COMPARE_GIVE    = 1,
    DJINN_COMPARE_STANDBY = 2,
    DJINN_COMPARE_SET     = 3
} DJINN_COMPARE_OPERATION;

#endif
