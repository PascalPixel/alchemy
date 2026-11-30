// The HP each party member loses when a flame or a rolling fireball knocks the leader down.
#define FALL_DAMAGE 10

// A flame or a rolling fireball has knocked the leader down: each party member loses FALL_DAMAGE HP
// and the leader shows the hit; each member it brings down is listed, loses their poison and raises
// FIELD_RAISED_CUE_PARTY_FELL, as a hazard's damage does.
void gmPartyTakeFallDamage(void)
{
    FIELD_STATE *state  = RamHeapSlots->fieldState;
    Sint32       leader = scFieldPartyGetLeaderActor();
    Sint32       count;
    Sint32       i;
    Sint16       hp[8];

    // DEAD: the leader's actor, looked up and not used (a hazard's damage makes him flinch with
    // it); the ROM keeps the call.
    (void)fdActorGet(leader);
    count = gmPartyCountMembers();
    for (i = 0; i < count; i++)
        hp[i] = gmUnitGet(MainRoutineStateWork.party[i])->hp;
    fdPartyAddHp(-FALL_DAMAGE, 0);
    state->fallenCount   = 0;
    state->survivorCount = 0;
    fdActorSetAttachedEffect(leader, ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    for (i = 0; i < count; i++)
    {
        MAIN_ROUTINE_STATE *routine = &MainRoutineStateWork;
        UNIT               *unit    = gmUnitGet(routine->party[i]);

        if (unit->hp > 0)
        {
            state->survivorCount++;
        }
        else if (hp[i] != 0)
        {
            state->fallenOwners[(Sint16)state->fallenCount++] = routine->party[i];
            state->raisedCue                                  = FIELD_RAISED_CUE_PARTY_FELL;
            unit->poison                                      = 0;
        }
    }
}
