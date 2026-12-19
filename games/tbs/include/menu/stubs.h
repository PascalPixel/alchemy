#ifndef ALCHEMY_MENU_STUBS_H
#define ALCHEMY_MENU_STUBS_H

// The menu, title and credits modules' stub calls: the Item, Psynergy, Djinn
// and Status screens, the party member chooser, the title, the logos and the
// staff credits.

#include "types.h"

struct WINDOW;
struct WINDOW_SPR;
Sint32 mnItemMenuRunStub(void);
Sint32 mnPsynergyMenuRunStub(void);
Sint32 mnStatusScreenRunStub(void);
Sint32 mnPartyMemberChooserOpenStub(void);
void   mnCreatePartyFiguresStub(struct WINDOW *src,
                                Sint32         originX,
                                Sint32         originY,
                                Sint32         spacing,
                                Sint32         unused);
void   mnReleasePartyFiguresStub(void);
void   mnIconShowStub(struct WINDOW_SPR *object);
Sint32 mnDjinnMenuRunStub(void);
void   mnItemMenuDrawItemDetailsStub(struct WINDOW *window,
                                     Sint32         inventoryEntry);
Sint32 mnCreditsRunStub(void);
Sint32 mnTitleShowTitleScreenStub(Sint32 prompt);
Sint32 mnTitleShowPublisherLogoStub(Sint32 mode);
Sint32 mnTitleShowCamelotLogoStub(void);

#endif
