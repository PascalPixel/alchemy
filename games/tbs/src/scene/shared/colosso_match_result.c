// The sites of the first two Colosso finals matches (Colosseum Final 1 and 2):
// the arena after the battle. It takes the arena's parameters that
// shared/colosso_arena.c takes.

// Back from the battle, Isaac and his opponent stand where they met in the
// arena, the winner with his arms raised and the loser crouched or fallen. The
// camera cuts to 64 pixels north of the arena's middle, and the result is
// shown.
static void scColossoRestoreMatchResult(Sint32 result)
{
    fdActorReleaseById(ACTOR_PRIZE_A);
    fdActorReleaseById(ACTOR_PRIZE_B);
    gmPartyRestoreHpPp(1);
    fdScriptStart();
    fdActorSetPos(ACTOR_OPPONENT,
                  COLOSSO_ARENA_X + 16 * COLOSSO_OPPONENT_SIDE,
                  COLOSSO_ARENA_Z);
    fdActorSetPos(ACTOR_PARTY_LEADER,
                  COLOSSO_ARENA_X - 16 * COLOSSO_OPPONENT_SIDE,
                  COLOSSO_ARENA_Z);
    // BUG: FACING_SOUTH is passed where fdActorFaceActor takes an actor id;
    // fdActorLookup has no actor past 191, so neither turns.
#if FIX_FACING_PASSED_AS_ACTOR_ID
    fdActorFaceDirection(ACTOR_OPPONENT, FACING_SOUTH, 0);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_SOUTH, 0);
#else
    fdActorFaceActor(ACTOR_OPPONENT, FACING_SOUTH, 0);
    fdActorFaceActor(ACTOR_PARTY_LEADER, FACING_SOUTH, 0);
#endif
    if (result < 0)
    {
        fdActorSetAnimation(ACTOR_OPPONENT, WARRIOR_ANIMATION_ARMS_RAISED);
        fdActorSetAnimation(ACTOR_PARTY_LEADER, ANIM_LEADER_CROUCH);
    }
    else
    {
        fdActorSetAnimation(ACTOR_OPPONENT, WARRIOR_ANIMATION_DEFEATED);
        fdActorSetAnimation(ACTOR_PARTY_LEADER, ANIM_LEADER_ARMS_RAISED);
    }
    sySynch(1);
    fdCameraMoveTo(COLOSSO_ARENA_X, 0, COLOSSO_ARENA_Z - 64, 0);
    scColossoShowMatchResult(result);
    fdScriptEnd();
}
