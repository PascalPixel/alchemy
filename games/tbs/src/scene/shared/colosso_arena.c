// The sites of the three Colosso finals matches (Colosseum Final 1, 2 and 3):
// the end of the race, where Isaac and his opponent meet in the arena and
// fight. The scene defines, before including it, the two prizes
// (COLOSSO_BETTER_PRIZE and COLOSSO_OTHER_PRIZE), the middle of the arena where
// the two meet (COLOSSO_ARENA_X and COLOSSO_ARENA_Z, in pixels), the side the
// opponent stands on (COLOSSO_OPPONENT_SIDE: 1 east of Isaac, -1 west) and
// where the battle returns to (COLOSSO_SCENE, with its entrances
// COLOSSO_AFTER_MATCH_WON and COLOSSO_AFTER_MATCH_LOST).

// Reaching the arena, Isaac takes the better prize if he is first and the other
// if not, and waits for his opponent to hold up his own. The two walk to 16
// pixels either side of the arena's middle, face each other and nod, step 8
// pixels closer, and fight.
static void scColossoReachArena(void)
{
    Sint32 opponentFirst;
    Sint32 i;
    // ENCOUNTER_ZONE_COLOSSO's group for this match's opponent with the better
    // prize; the next is the same opponent without it. Each match has its two
    // groups.
    Sint32 firstGroup = (FINALS_MATCH - 1) * 2;
    scColossoNoOperation();
    fdScriptStart();
    opponentFirst =
        scColossoTakePrize(COLOSSO_BETTER_PRIZE, COLOSSO_OTHER_PRIZE);
    scColossoWaitForOpponentToFinish();
    // Up to ten waits of 300 ticks while the opponent holds up his prize.
    for (i = 0; i < 10; i++)
    {
        fdActorWaitForScriptEndById(ACTOR_OPPONENT);
    }
    fdActorSetSpeed(ACTOR_OPPONENT, 1);
    fdActorWalkTo(ACTOR_OPPONENT,
                  COLOSSO_ARENA_X + 16 * COLOSSO_OPPONENT_SIDE,
                  COLOSSO_ARENA_Z);
    fdActorSetSpeed(ACTOR_PARTY_LEADER, 1);
    fdActorWalkToAndWait(ACTOR_PARTY_LEADER,
                         COLOSSO_ARENA_X - 16 * COLOSSO_OPPONENT_SIDE,
                         COLOSSO_ARENA_Z);
    fdActorSetAnimation(ACTOR_OPPONENT, ANIM_STAND);
    fdActorFaceEachOther(ACTOR_PARTY_LEADER, ACTOR_OPPONENT, 0);
    fdScriptWait(10);
    fdActorSetAnimation(ACTOR_OPPONENT, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_PARTY_LEADER, ANIM_NOD);
    fdScriptWait(20);
    fdActorSetSpeed(ACTOR_PARTY_LEADER, 2);
    fdActorSetSpeed(ACTOR_OPPONENT, 2);
    fdActorWalkTo(ACTOR_PARTY_LEADER,
                  COLOSSO_ARENA_X - 8 * COLOSSO_OPPONENT_SIDE,
                  COLOSSO_ARENA_Z);
    fdActorWalkToAndWait(ACTOR_OPPONENT,
                         COLOSSO_ARENA_X + 8 * COLOSSO_OPPONENT_SIDE,
                         COLOSSO_ARENA_Z);
    fdActorSetAnimation(ACTOR_PARTY_LEADER, ANIM_LEADER_STRIDE);
    fdActorSetAnimation(ACTOR_OPPONENT, WARRIOR_ANIMATION_FIGHTING_STANCE);
    fdScriptWait(10);
    fdRequestBattleFromEncounterTable(ENCOUNTER_ZONE_COLOSSO,
                                      firstGroup - opponentFirst + 1);
    SET_BATTLE_TYPE(BATTLE_TYPE_SCRIPTED);
    fdScriptSetAfterBattleDestination(COLOSSO_SCENE, COLOSSO_AFTER_MATCH_WON);
    fdScriptSetDefeatDestination(COLOSSO_SCENE, COLOSSO_AFTER_MATCH_LOST);
    gmFlagSet(FLAG_KEEP_MUSIC_ONCE);
}
