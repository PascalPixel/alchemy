// Cracks the tile under the leader, swapping in its cracked picture.
#include "field/field_engine.h"
#include "field/metatile_target.h"
#include "field/script_inline.h"
#include "sounds.h"

void scCrackedTileCrack(METATILE_TARGET *table, METATILE_TARGET_ENTRY *entry)
{
    ACTOR *leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    Sint32 x;
    Sint32 z;

    x = (FIELD_METATILE(leader->x.fixed)) | (Sint16)(table->x & 64);
    z = (FIELD_METATILE(leader->z.fixed)) | (Sint16)(table->z & 64);
    scLeaderCenterInMetatile();
    fdScriptPlaySound(SE_RATTLE);
    fdMapGridCopyMetatiles(table->x, table->z + 1, 1, 1, x, z);
    scFieldScriptWait(12);
}
