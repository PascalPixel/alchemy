#ifndef ALCHEMY_MENU_LIST_LAYOUT_H
#define ALCHEMY_MENU_LIST_LAYOUT_H

// The icons the menus keep for their entries: items, Psynergy and Djinn.
#define MENU_ENTRY_ICONS       32

// Inventory icons occupy five columns in the fifteen-slot list.
#define MENU_ITEM_GRID_COLUMNS 5

// The tile of the Item and Psynergy list windows' top border where the page
// numbers end, with their right arrow (mnPagedListDrawPageNumbers).
#define PAGE_NUMBERS_RIGHT     15

// Which Psynergy mnPsynergyMenuCollectActions lists.
typedef enum PSYNERGY_LIST_MODE
{
    PSYNERGY_LIST_ALL       = 0, // field effect or usable in the field first,
                                 // then the rest
    PSYNERGY_LIST_SHORTCUTS = 1, // only those that work on the field
    PSYNERGY_LIST_FIELD     = 2  // those with a field effect or usable in the
                                 // field
} PSYNERGY_LIST_MODE;

#endif
