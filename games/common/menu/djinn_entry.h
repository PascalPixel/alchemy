#ifndef ALCHEMY_MENU_DJINN_ENTRY_H
#define ALCHEMY_MENU_DJINN_ENTRY_H

// The list reserves eight columns in both games.
#define DJINN_ELEMENTS            4 // Venus, Mercury, Mars and Jupiter (ELEMENT)
#define DJINN_LIST_MEMBERS        8  // columns, one per party member
#define DJINN_LIST_ROWS           10 // entries per column

// A Djinni's list entry stores the set flag in bit 15, the party member
// in bits 11..8, the element in bits 7..5 and the index in bits 4..0.

#define DJINN_ENTRY_INDEX         31     // its number within its element
#define DJINN_ENTRY_ELEMENT       0xe0   // its element (ELEMENT)
#define DJINN_ENTRY_MEMBER        0xf00  // the party member holding it
#define DJINN_ENTRY_IS_SET        0x8000 // set; a standby one is TEXT_COLOR_RED
#define DJINN_ENTRY_ELEMENT_SHIFT 5
#define DJINN_ENTRY_MEMBER_SHIFT  8

// A Djinn list entry's party member, element and index, shifted down.
#define DJINN_MEMBER(entry)                                                    \
    (((entry) & DJINN_ENTRY_MEMBER) >> DJINN_ENTRY_MEMBER_SHIFT)
#define DJINN_ENTRY_ELEMENT_OF(entry)                                          \
    (((entry) & DJINN_ENTRY_ELEMENT) >> DJINN_ENTRY_ELEMENT_SHIFT)
#define DJINN_NUMBER(entry) ((entry) & DJINN_ENTRY_INDEX)

#endif
