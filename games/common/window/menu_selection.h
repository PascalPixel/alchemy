#ifndef ALCHEMY_WINDOW_MENU_SELECTION_H
#define ALCHEMY_WINDOW_MENU_SELECTION_H

// Cancelling the first party member prompt closes the Item or Psynergy menu.
// Both clear the choice before returning -1. The Japanese Item menu in The
// Broken Seal keeps the stores to all three choices, including the target.
#define MENU_CANCEL_SELECTION(choice, result, done)                            \
    ((choice) = 0, (result) = -1, (done) = 1)

#endif
