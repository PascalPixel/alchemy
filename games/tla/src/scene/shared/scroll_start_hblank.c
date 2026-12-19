// The start of a split screen, shared by the two scenes that draw one: SW
// Atteka Islet's falls and the Apojii Islands' water. On each line
// scScrollHBlank scrolls and blends BG1 one way above the split and another
// below it, and each tick scLayerTrackScroll moves the split along with the
// map.

// Starts the split: scScrollHBlank on every line, and scLayerTrackScroll each
// tick.
static void scScrollStartHBlank(void)
{
    Sint32 priority;

    slIntFunction(IRQ_HBLANK, 0, scScrollHBlank);
    priority = EVENT_PASS_VBLANK;
    scFieldSetTickEvent(scLayerTrackScroll, priority);
}
