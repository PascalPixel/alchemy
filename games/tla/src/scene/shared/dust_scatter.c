// Eight clouds of dust rise in a row across the leader, 2 pixels apart, and fly
// out from him in eight directions when `spread` is set.
static void scDustScatter(Sint32 spread)
{
    ACTOR        *leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    FIELD_EFFECT *effect;
    void         *frame = 0;
    Uint32        i;
    FIXED         y;

    for (i = 0; i <= 7; i++)
    {
        y      = leader->y.fixed - toFIXED(slRandomBelow(14));
        effect = (FIELD_EFFECT *)scFieldActorCreate(
            SPRITE_DUST_CLOUD,
            i * toFIXED(2) + leader->x.fixed - toFIXED(8),
            y - toFIXED(2),
            leader->z.fixed);
        if (effect != 0)
        {
            frame = fdSpriteShareVRAMCacheEntry(effect->sprite, frame);
            effect->motionFlags    = 0;
            effect->collisionFlags = 0;
            fdActorSetSpriteFlags(effect, 0);
            fdActorSelectAnimation(effect, 2);
            fdActorStartScript(effect, DustScatterScript);
            effect->scaleY = effect->scaleX = toFIXED(7) / 10;
            effect->sprite->image.priority  = 1;
            if (spread != 0)
            {
                effect->velocity.x =
                    slMulFX(slCos(i * DEGtoANG(45)), toFIXED(6) / 5);
                effect->velocity.z = slSin(i * DEGtoANG(45));
            }
            else
            {
                effect->velocity.x = spread;
                effect->velocity.z = spread;
            }
            effect->velocity.y = -(slRandomBelow(16384) + (toFIXED(3) / 8));
            effect->spin       = slRandomBelow(512) - (TRIG_TURN / 256);
            effect->scaleRateX = -toFIXED(1) / 32;
            effect->scaleRateY = -(toFIXED(3) / 128);
            effect->update     = scEffectAdvanceMotionAtLeaderPriority;
        }
    }
}
