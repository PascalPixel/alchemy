// Sets the screen to open with the window transition, and the area's name not
// to show (FLAG_SHOW_AREA_NAME).
static void scFadeInAndClearFlag(void)
{
    FIELD_STATE *state = RamHeapSlots->fieldState;

    state->transition  = SCENE_TRANSITION(TRANSITION_WINDOW, 9);
    slGameFlagClear(FLAG_SHOW_AREA_NAME);
}
