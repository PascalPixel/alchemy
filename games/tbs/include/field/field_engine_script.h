#ifndef ALCHEMY_FIELD_ENGINE_SCRIPT_H
#define ALCHEMY_FIELD_ENGINE_SCRIPT_H

// The field engine's script functions (field_engine_items.c,
// script_commands_field_psynergy.c, script_commands_scripts.c and
// script_commands_messages.c).

#include "types.h"

struct CUE;

Sint32 fdRunPsynergyEndScripts(Sint32 packed);
Sint32
     fdRunPsynergyScript(const struct CUE *event, Sint32 param, Sint32 target);
void fdScriptUpdateDebugSkip(void);
void fdScriptNoOperationCallback(void);
#endif
