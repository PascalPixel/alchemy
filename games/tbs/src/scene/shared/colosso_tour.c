// The sites of the three Colosso finals matches (Colosseum Final 1, 2 and 3):
// how the guide's tour begins and ends.

// The party arrives for the tour in front of the guide, who stands at (guideX,
// guideZ) in pixels: the guide 80 pixels north of there, Isaac 48, Garet and
// Ivan 40 (16 to either side) and Mia 32, with Isaac facing north. The screen
// then fades in on them.
static inline void
scColossoGatherPartyForTour(Sint32 guide, Sint32 guideX, Sint32 guideZ)
{
    fdActorSetSpeed(guide, 1);
    fdActorSetSpeed(ACTOR_PARTY_LEADER, 1);
    fdActorSetSpeed(ACTOR_GARET, 1);
    fdActorSetSpeed(ACTOR_IVAN, 1);
    fdActorSetSpeed(ACTOR_MIA, 1);
    fdActorSetPosFX(
        ACTOR_PARTY_LEADER, toFIXED(guideX), toFIXED(guideZ) - toFIXED(48));
    fdActorSetPosFX(ACTOR_GARET,
                    toFIXED(guideX) - toFIXED(16),
                    toFIXED(guideZ) - toFIXED(40));
    fdActorSetPosFX(ACTOR_IVAN,
                    toFIXED(guideX) + toFIXED(16),
                    toFIXED(guideZ) - toFIXED(40));
    fdActorSetPosFX(ACTOR_MIA, toFIXED(guideX), toFIXED(guideZ) - toFIXED(32));
    fdActorSetPosFX(guide, toFIXED(guideX), toFIXED(guideZ) - toFIXED(80));
    fdActorGet(ACTOR_PARTY_LEADER)->facing = FACING_NORTH;
    fdCameraFollowActor(ACTOR_PARTY_LEADER, 0);
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
}

// At the end of the tour Garet, Ivan and Mia walk into Isaac and are gone, and
// the guide walks round him back to his place at (guideX, guideZ), where he
// faces north again.
static inline void scColossoEndTour(Sint32 guide, Sint32 guideX, Sint32 guideZ)
{
    ACTOR *leader;

    fdActorSetAnimation(ACTOR_GARET, ANIM_WALK);
    leader = fdActorGet(ACTOR_PARTY_LEADER);
    if (leader != NULL)
    {
        fdActorSetDestination(
            ACTOR_GARET, leader->x.part[0].integer, leader->z.part[0].integer);
    }
    fdActorSetAnimation(ACTOR_IVAN, ANIM_WALK);
    leader = fdActorGet(ACTOR_PARTY_LEADER);
    if (leader != NULL)
    {
        fdActorSetDestination(
            ACTOR_IVAN, leader->x.part[0].integer, leader->z.part[0].integer);
    }
    fdActorSetAnimation(ACTOR_MIA, ANIM_WALK);
    leader = fdActorGet(ACTOR_PARTY_LEADER);
    if (leader != NULL)
    {
        fdActorSetDestination(
            ACTOR_MIA, leader->x.part[0].integer, leader->z.part[0].integer);
    }
    fdActorWalkToAndWait(guide, guideX - 16, guideZ - 64);
    fdActorSetPos(ACTOR_GARET, 0, 0);
    fdActorSetPos(ACTOR_IVAN, 0, 0);
    fdActorSetPos(ACTOR_MIA, 0, 0);
    fdActorWalkToAndWait(guide, guideX - 16, guideZ - 16);
    fdActorWalkToAndWait(guide, guideX, guideZ);
    fdActorFaceDirection(guide, FACING_NORTH, 10);
}
