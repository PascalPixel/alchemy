#ifndef ALCHEMY_MENU_CREDITS_INTERNAL_H
#define ALCHEMY_MENU_CREDITS_INTERNAL_H

// Credits-private OAM entry layout and EWRAM aliases shared with the flash
// work area (ld_script.ld).

#include "fixes.h"
#include "static_assert.h"
#include "types.h"

// One eight-byte OAM entry in the credits' private sprite buffer.
typedef struct CREDITS_OAM_ENTRY
{
    Uint32 attr01; // Attribute 0 in the low half, attribute 1 in the high half.
    Uint32 attr2;  // Attribute 2 in the low half; the unused high half stays
                   // zero.
} CREDITS_OAM_ENTRY;

STATIC_ASSERT(sizeof(CREDITS_OAM_ENTRY) == 8);

// Credits scroll position in pixels, in the low half of WaitForFlashWriteWork.
extern Uint16 CreditsScrollPosition;

#if FIX_TYPE_PUNNING
// The sprite buffer, in FlashNumRemainingBytes.
extern CREDITS_OAM_ENTRY *CreditsScrollObjects;
// The last line drawn, as a pixel position, in the low half of FlashWork.
extern Sint16             CreditsLastLinePosition;
// 0 until the text ends, then -1, in the low half of ProgramFlashSectorWork.
extern Sint16             CreditsEndOfText;
#endif

#endif
