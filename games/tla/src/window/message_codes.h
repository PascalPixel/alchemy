#ifndef ALCHEMY_WINDOW_MESSAGE_CODES_H
#define ALCHEMY_WINDOW_MESSAGE_CODES_H

#include "types.h"

// Control codes in the message catalog, before expansion into decoded text.
enum
{
    MESSAGE_END                    = 0,  // Kept as TEXT_END: the window stays
                                         // open.
    MESSAGE_PAGE_BREAK             = 1,  // Kept as TEXT_PAGE.
    MESSAGE_END_WAIT               = 2,  // Kept as TEXT_WAIT_KEY: a button
                                         // closes the window.
    MESSAGE_LINE_BREAK             = 3,  // Kept as TEXT_NEWLINE.
    MESSAGE_TEXT_COLOR             = 8,  // Kept with its operand as TEXT_COLOR.
    MESSAGE_TEXT_EFFECT            = 9,  // Kept with its operand as
                                         // TEXT_OUTLINE.
    MESSAGE_LINE_SPACING           = 10, // Kept with its operand as
                                         // TEXT_LINE_SPACING.
    MESSAGE_UNUSED_11              = 11, // Kept with its operand as
                                         // TEXT_UNUSED_11.
    MESSAGE_UNUSED_12              = 12, // Kept with its operand as
                                         // TEXT_UNUSED_12.
    MESSAGE_LOCALIZED_WORD         = 13, // German: a counted noun; Italian: a
                                         // gender ending; Spanish and French:
                                         // the plural suffix
    MESSAGE_UNUSED_14              = 14, // Kept with its two operands as
                                         // TEXT_UNUSED_14.
    MESSAGE_WINDOW_EFFECT          = 15, // Kept with its operand as
                                         // TEXT_WINDOW_ANIMATION: the window
                                         // animation to run.
    MESSAGE_PROTAGONIST_NAME       = 16, // The name of the unit
                                         // MainRoutineStateWork.leaderActorId
                                         // names.
    MESSAGE_ACTOR_NAME             = 17, // The name of the unit its operand
                                         // names.
    // The argument codes write out the next message argument of their kind
    // (MESSAGE_ARGUMENT_).
    MESSAGE_ARGUMENT_ACTOR_NAME    = 18,
    MESSAGE_ARGUMENT_CLASS_NAME    = 19,
    MESSAGE_ARGUMENT_ITEM_NAME     = 20,
    MESSAGE_ARGUMENT_ABILITY_NAME  = 21,
    MESSAGE_ARGUMENT_SIGNED_NUMBER = 22,  // The number argument, with a minus
                                          // sign when negative; outside
                                          // Japanese any number but -1, 0 and 1
                                          // makes what follows plural.
    MESSAGE_ARGUMENT_LOCATION_NAME = 23,
    MESSAGE_PLURAL_SUFFIX          = 25,  // English: the plural suffix; German,
                                          // Spanish, French and Italian: the
                                          // item's possessive
    MESSAGE_BUTTON_ICON            = 26,  // A button drawn as two characters,
                                          // codes BUTTON_ICON_FIRST_CODE + 2 *
                                          // n and the next for operand value n.
    MESSAGE_POSSESSIVE_SUFFIX      = 27,  // English: an apostrophe, and an s
                                          // unless the name ended in s; German:
                                          // an apostrophe after s or z, else an
                                          // s; nothing in Spanish, French and
                                          // Italian.
    MESSAGE_ACTOR_NAME_START       = 28,  // The first letters of a unit's name,
                                          // a stammer: its operands are the
                                          // unit and how many letters (a kana
                                          // keeps its mark).
    MESSAGE_ARTICLE_CLASS          = 29,  // The article class of the name it
                                          // starts, in item and class names,
                                          // which mnMessageAppendArticleName
                                          // reads and drops.
    MESSAGE_END_NOW                = 30,  // Kept as TEXT_END_ALT, which the
                                          // message ends as it ends TEXT_END.
    MESSAGE_EM_DASH                = 176, // The em dash, stored as the
                                          // character ° rather than The Broken
                                          // Seal's code 24: TEXT_ARGUMENT_SPACE
                                          // and a hyphen, and outside English a
                                          // space after. The Japanese decoder
                                          // keeps it as it is.
};

// An operand is stored one more than its value, so that none is 0, the end
// code; adding this takes the one off in the halfword written.
#define OPERAND_UNBIAS ((Uint32)(Uint16)-1)

#endif
