// Vault's inn, before and after the thieves are caught (log_rooms_a.c and
// log_rooms_b.c): whether the leader stands beside the Bone lying on the barrel
// next to the girl at the inn.

// Set while the leader stands beside the Bone. The girl's talk row is off then,
// so the A button picks the Bone up instead of talking to her.
#define FLAG_VAULT_LEADER_BESIDE_BONE FLAG_SCENE_TEMP(0x50)

// An event: sets FLAG_VAULT_LEADER_BESIDE_BONE while the leader stands in
// metatiles (34, 41) to (35, 42), beside the barrel, and clears it anywhere
// else.
static void scVaultUpdateLeaderBesideBoneFlag(void)
{
    ACTOR *leader = fdActorGetById(ACTOR_PARTY_LEADER);
    FIXED  fixedX = leader->x.fixed;
    Sint32 column;
    Sint32 row;

    row     = fdActorGetById(ACTOR_PARTY_LEADER)->z.fixed;
    column  = FIELD_METATILE(fixedX);
    column -= 34;
    row     = FIELD_METATILE(row);

    if (column >= 0 && column <= 1 && row > 40 && row <= 42)
    {
        gmFlagSet(FLAG_VAULT_LEADER_BESIDE_BONE);
    }
    else
    {
        gmFlagClear(FLAG_VAULT_LEADER_BESIDE_BONE);
    }
}
