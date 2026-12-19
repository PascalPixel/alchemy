// The File Screen overlay (SceneIdClear), the first thing the player sees after
// the title: the title logo, the file menu (new game, continue, copy, erase,
// the Battle Arena and Update) and what a new game asks. A new game may bring
// The Broken Seal's data over, by password or link cable (scClearEnterPassword,
// scClearReceiveByLink), applied to Isaac's party (scClearApplyImportedData),
// and two secret button codes on the screen (scClearCheckButtonCodes) name more
// of the party.

#include "fixes.h"
#if !FIX_FUNCTION_SIGNATURES
// The password screen declares mnPointingHandLoadIntoSlot and
// mnNameCaretLoadIntoSlot itself, below, so window.h leaves them out.
#    define OWN_mnPointingHandLoadIntoSlot
#    define OWN_mnNameCaretLoadIntoSlot
#endif

#include "game/game.h"
#include "menu/menu.h"
#include "field/script_inline.h"
#include "field/field_engine_script.h"
#include "field/map_grid.h"
#include "scene/title.h"
#include "window/screens.h"
#include "edition.h"
#include "field/call.h"
#include "macros.h"
#include "item_ids.h"
#include "field/field_engine.h"
#include "window/text_font.h"
#include "shop/shop.h"

// The two secret button codes, each ended by 0, and for each whether it is
// unlocked, how many of its keys have been pressed in order, and whether a key
// is still held.
static Uint16 ClearButtonCode[];
static Uint16 ClearExtraButtonCode[];
static Sint16 ClearCodeUnlocked;
static Sint16 ClearExtraCodeUnlocked;
static Sint16 ClearCodeProgress;
static Sint16 ClearExtraCodeProgress;
static Sint16 ClearCodeHeld;
static Sint16 ClearExtraCodeHeld;

// The step of the logo's fade in (scClearFadeInBlend).
static Uint16 ClearBlendTick[];

static Sint32 scClearReceiveByLink(void);
static Sint32 scClearEnterPassword(void);
static void   scClearApplyImportedData(Sint32 level, Uint8 *in);
// Decodes length symbols of an entered password (src) into dest, undoing The
// Broken Seal's scFileScreenEncodePassword: each symbol less its place, the
// checksum symbols skipped, six bits a symbol, then every byte but the last
// XORed with the last. Returns the bytes written.
static Sint32 scClearDecodePassword(Uint8 *src, Sint32 length, Uint8 *dest);

// The password screen's tables: the caret's bob, the rows of symbols as drawn,
// the symbol each key of the grid enters, a row at a time, 99 on a key with
// none, and the story flags a password brings in.
static Sint8  ClearCursorBob[];
#if (LANGUAGE != LANGUAGE_JAPANESE)
static Uint8 ClearFirstPasswordRow[];
static Uint8 ClearSecondPasswordRow[];
static Uint8 ClearThirdPasswordRow[];
#endif
static const Uint8 ClearPasswordGrid[];
static Uint16      ClearImportedFlags[];

struct WINDOW;

const SCENE_ENTRANCE *scGetEntrances(void)
{
    return SceneEntrances;
}

const SCENE_REGION *scGetExitRegions(void)
{
    return 0;
}

const Uint32 *scGetExits(void)
{
    return SceneExits;
}

const ACTOR_PLACE *scGetActorPlacements(void)
{
    return ActorPlacements;
}

const CUE *scGetCues(void)
{
    return SceneCues;
}

// Loads the title logo onto BG2 as scTitleLoadBackground (title.c) does, and
// stops the leader's motion.
static void scClearLoadBackground(void)
{
    Uint8     *resource;
    Sint32     resourceId;
    Uint16    *tilemap;
    Uint32     x;
    Uint32     y;
    Uint16     tile;
    BG_SCROLL *scroll;
    Sint32     blankTile;

    resourceId = RESOURCE_LOGO_ON_BLACK;
    slScreenFadeToBlack(0);
    REG_BG2CNT        = LOGO_BGCNT;
    BgScrollWork[2].y = 0;
    blankTile         = LOGO_BLANK_TILE;
    resource          = slResourceGetTableEntry(resourceId);
    slDMAXCopy(resource,
               (void *)BG_PLTT,
               DMA_COPY_WORDS(LOGO_PALETTE_COLORS / 2),
               REG_DMA3);
    resource += LOGO_PALETTE_COLORS * 2;
    scFieldDecompressTaggedLZ(resource, RamMapMetatileBuffer);
    // A screen's worth of 8-bit tiles.
    slDMAXCopy((void *)RamMapMetatileBuffer,
               LOGO_TILES,
               DMA_COPY_WORDS(DISPLAY_WIDTH * DISPLAY_HEIGHT / 4),
               REG_DMA3);

    tilemap = LOGO_MAP;
    tile    = LOGO_FIRST_TILE;
    for (y = 0; y < DISPLAY_TILE_HEIGHT; y++)
    {
        for (x = 0; x < DISPLAY_TILE_WIDTH; x++)
            *tilemap++ = tile++;
        *tilemap++ = blankTile;
        *tilemap++ = blankTile;
    }
    scroll = BgScrollWork;
    for (y = 0; y <= 3; y++)
    {
        scroll->y = 0;
        scroll->x = 0;
        scroll++;
    }
    slDMAXCopy(BgScrollWork, REG_BG0HOFS, DMA_COPY_WORDS(4), REG_DMA3);
    ((MAP_STATE *)RamHeapSlots->mapGrid)->dispcnt =
        DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
    fdActorGet(MainRoutineStateWork.leaderActorId)->motionFlags = 0;
}

// The event that fades BG0 and the sprites in over the logo, a step of the
// blend every second tick.
static void scClearFadeInBlend(void)
{
    Sint32 frame;
    Uint32 level;

    frame             = ClearBlendTick[0] + 1;
    ClearBlendTick[0] = frame;
    level             = (Uint16)frame >> 1;
    IO_WRITE_QUEUE_PUSH((Uint32)&REG_BLDCNT,
                        BLDCNT_TGT1_BG0 | BLDCNT_TGT1_OBJ | BLDCNT_EFFECT_BLEND
                            | BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2
                            | BLDCNT_TGT2_BG3 | BLDCNT_TGT2_BD,
                        IO_WRITE_HALFWORD);
    IO_WRITE_QUEUE_PUSH((Uint32)&REG_BLDALPHA,
                        (BLEND_WEIGHT_MAX - (Uint16)level) << 8 | (Uint16)level,
                        IO_WRITE_HALFWORD);
    if (level >= BLEND_WEIGHT_MAX)
        scFieldCloseEvent(scClearFadeInBlend);
}

// Follows the two secret button codes: each held key that matches the next key
// of a code advances it, a wrong key starts it again, and finishing a code
// unlocks it with a sound.
static void scClearCheckButtonCodes(void)
{
    if (ClearCodeUnlocked == 0)
    {
        if (ClearCodeHeld != 0)
        {
            if (PerWork.data == 0)
                ClearCodeHeld = 0;
        }
        else if (PerWork.data != 0)
        {
            if (PerWork.data == ClearButtonCode[ClearCodeProgress])
            {
                ClearCodeProgress++;
                ClearCodeHeld = 1;
                if (ClearButtonCode[ClearCodeProgress] == 0)
                {
                    ClearCodeUnlocked = 1;
                    fdScriptPlaySound(SE_CHIME);
                }
            }
            else
            {
                ClearCodeProgress = 0;
            }
        }
    }
    if (ClearExtraCodeUnlocked == 0)
    {
        if (ClearExtraCodeHeld != 0)
        {
            if (PerWork.data == 0)
                ClearExtraCodeHeld = 0;
        }
        else if (PerWork.data != 0)
        {
            if (PerWork.data == ClearExtraButtonCode[ClearExtraCodeProgress])
            {
                ClearExtraCodeProgress++;
                ClearExtraCodeHeld = 1;
                if (ClearExtraButtonCode[ClearExtraCodeProgress] == 0)
                {
                    ClearExtraCodeUnlocked = 1;
                    fdScriptPlaySound(SE_CHIME);
                }
            }
            else
            {
                ClearExtraCodeProgress = 0;
            }
        }
    }
}

// Whether a save cannot be sent back to its Sanctum: it was made where Retreat
// is blocked, outside a town and off the world map. Holding L and Start as a
// file loads, or recovering a corrupted one, restarts the party at the Sanctum
// unless this returns -1.
static Sint32 scClearIsRetreatBlocked(void)
{
    MAIN_ROUTINE_STATE *party;

    if (fdScriptGetFlag(FLAG_RETREAT_BLOCKED) == 0)
        return 0;
    party = &MainRoutineStateWork;

    if (party->sceneType == SCENE_TYPE_TOWN)
        return 0;
    if (party->next == SCENE_WORLD_MAP)
        return 0;
    return -1;
}

#include "text/msg_ids.h"

// The play time the save kept in the scene's own state, which an intact save's
// matches.
#define SAVED_PLAY_TIME  (*(Uint32 *)SceneLocalState)

// The game's state as a file holds it, from BupBuffer (system/definitions.h's
// save image): a save part's three sectors.
#define BUP_IMAGE_BYTES  (BUP_SECTORS_PER_PART * BUP_SECTOR_SIZE)
// Where the data a password or link screen brings in waits for
// gmDataTransferApply, as a save image: after the state set aside at the start
// of the map metatile buffer, free on this screen.
#define TRANSFERRED_SAVE (RamMapMetatileBuffer + BUP_IMAGE_BYTES)
// A save image from the game flags to the units' end: the flags, the main
// routine's state and the party's units.
#define BUP_IMAGE_STATE_BYTES                                                  \
    (BUP_IMAGE_UNITS + sizeof(CharacterUnits) - BUP_IMAGE_GAME_FLAGS)

// The width of the answers "Yeah!" and "Wait a sec" to "Play on EASY level?"
// and the two questions after it, as each language's words need.
#define YEAH_WIDTH                BY_LANGUAGE(6, 8, 8, 10, 8, 8)

// The password and link screens read The Broken Seal's data into the game's
// state: KEEP_SAVE_IMAGE sets the state aside in the map metatile buffer first,
// and RESTORE_SAVE_IMAGE copies what the screen left to TRANSFERRED_SAVE and
// puts the state back.
#define COPY_SAVE_IMAGE(to, from) slWordsCopy(to, from, BUP_IMAGE_BYTES)
#define KEEP_SAVE_IMAGE()                                                      \
    Uint8 *image = BupBuffer;                                                  \
    COPY_SAVE_IMAGE(RamMapMetatileBuffer, image)
#define RESTORE_SAVE_IMAGE()                                                   \
    {                                                                          \
        COPY_SAVE_IMAGE(TRANSFERRED_SAVE, image);                              \
        COPY_SAVE_IMAGE(image, RamMapMetatileBuffer);                          \
    }

// The Battle Arena lobby's entrance from the file menu.
#define LOBBY_FROM_FILE_MENU 1

// Goes back to the saved scene and entrance.
#define RETURN_TO_SAVED(party)                                                 \
    {                                                                          \
        (party)->next     = (party)->restartScene;                             \
        (party)->entrance = (party)->restartEntrance;                          \
        fdWorldMapSetReturnLeavingScene((party)->next, (party)->entrance);     \
        fdScriptClearFlag(FLAG_KEEP_PARTY_POSITION);                           \
    }

Sint32 scInit(void)
{
    Bool   started = FALSE;
    Uint32 mask;
    Sint32 result, i, limit, status, msg, recovery;

    scClearLoadBackground();
    slSetEvent(scClearCheckButtonCodes, EVENT_PASS_TICK);
    FieldStateWork->transition = 0;
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    // After the epilogue: the cleared game may be saved, then the title.
    if (MainRoutineStateWork.entrance == CLEAR_FROM_EPILOGUE)
    {
        do
        {
            msg = (Sint32)MsgSaveYourAdventure;
            // "Save your adventure?"
            mnFieldMessageShow(msg,
                               FIELD_MESSAGE_ZOOM | FIELD_MESSAGE_KEEP_OPEN);
            i = fdYesNoAsk(TRUE);
            mnMessageCloseFinishedWindows();
            if (i != YES)
            {
                break;
            }
            // "You cannot resume your adventure with this data."
            mnFieldMessageShow(msg + 1, FIELD_MESSAGE_ZOOM);
            // Marks the file cleared (BUP_SUMMARY's sendFlag).
            MainRoutineStateWork.sendFlag = 1;
            gmPartyAddMember(JENNA);
            gmPartyAddMember(SHEBA);
            gmPartyAddMember(PIERS);
            gmPartyAddMember(GARET);
            gmPartyAddMember(IVAN);
            gmPartyAddMember(MIA);
            i = mnSaveToChosenFile();
        } while (i == -1);
        fdScriptWait(60);
        fdScriptFinishScreenTransition();
        slSoundPlay(SOUND_FADE_OUT_BGM);
        fdScriptWait(300);
        fdScriptSetDestination(SCENE_TITLE, TITLE_START);
        return 0;
    }
    SleepDisabled = 0;
top:
    result = mnSaveScanFileSummaries();
    if (result < 0 && DebugMode)
    {
        MainRoutineStateWork.idleSleepEnabled = 1;
        IdleSleepEnabled                      = 1;
        // "Unable to detect backup memory."
        mnFieldMessageShowCentered(
            (Sint32)MsgNoBackupMemory, CENTERED_MESSAGE_WINDOW, 8);
    }
    if (result == 0 && !started)
    {
        slSynch(30);
        slSetEvent(scClearFadeInBlend, EVENT_PASS_TICK);
        slSynch(1);
        started = TRUE;
    }
    if (result > 0)
        result = mnFileListSelectAction();
    else
        result = 0;
    if (result == FILE_ACTION_NEW_GAME)
    {
        // Felix is named, and with either code Jenna, Sheba and Piers too.
        gmMainRoutineStateInitDefaults();
        mnWindowColorApply(MainRoutineStateWork.windowHue,
                           MainRoutineStateWork.windowBrightness);
        i     = FELIX;
        limit = FELIX + 1;
        for (;;)
        {
            slSynch(6);
            result = mnNameEntryEditMemberName(i);
            if (result == -1)
            {
                if (i == FELIX)
                {
                    goto top;
                }
                i--;
                continue;
            }
            if (ClearCodeUnlocked != 0 || ClearExtraCodeUnlocked != 0)
            {
                limit = PIERS + 1;
            }
            if (++i >= limit)
            {
                break;
            }
        }
    ask:
        // "Transfer data from Golden Sun?"
        mnFieldMessageShow((Sint32)MsgTransferDataFromGoldenSun,
                           QUESTION_MESSAGE);
        result = mnYesNoMenuRun(TRUE, 0, 0, 0);
        mnMessageCloseFinishedWindows();
        if (result == YES)
        {
            for (;;)
            {
                result =
                    mnIconMenuChooseSendOption(SEND_OPTION_TRANSFER_METHOD);
                if (result == -1)
                {
                    goto top;
                }
                if (result == TRANSFER_METHOD_CABLE)
                {
                    KEEP_SAVE_IMAGE();
                    status = scClearReceiveByLink();
                    if (status != -1)
                    {
                        mnStatusScreenRun();
                    }
                    RESTORE_SAVE_IMAGE();
                    if (status == -1)
                    {
                        continue;
                    }
                    // Applied by cable (0) or by password (1); the last
                    // argument, 1 from Update, is one gmDataTransferApply does
                    // not take.
                    Call3((void (*)())gmDataTransferApply,
                          (Sint32)TRANSFERRED_SAVE,
                          0,
                          0);
                }
                else if (result == TRANSFER_METHOD_PASSWORD)
                {
                    KEEP_SAVE_IMAGE();
                    gmMainRoutineStateInitDefaults();
#if !NEW_GAME_IGNORES_PASSWORD_CANCEL
                    status = scClearEnterPassword();
                    RESTORE_SAVE_IMAGE();
                    if (status == -1)
                    {
                        continue;
                    }
#else
                    scClearEnterPassword();
                    RESTORE_SAVE_IMAGE();
#endif
                    Call3((void (*)())gmDataTransferApply,
                          (Sint32)TRANSFERRED_SAVE,
                          1,
                          0);
                }
                break;
            }
        }
        else
        {
            gmDataTransferGiveDefaultDjinn();
        }
        // Isaac is named, and with the second code Garet, Ivan and Mia too.
        i     = ISAAC;
        limit = ISAAC + 1;
        for (;;)
        {
            slSynch(6);
            result = mnNameEntryEditMemberName(i);
            if (result == -1)
            {
                if (i == ISAAC)
                {
                    goto ask;
                }
                i--;
                continue;
            }
            if (ClearExtraCodeUnlocked != 0)
            {
                limit = MIA + 1;
            }
            if (++i >= limit)
            {
                break;
            }
        }
        if (AnyFileCleared != 0)
        {
        save:
            msg = (Sint32)MsgPlayOnEasyLevel;
            // "Play on EASY level? (Characters start at Lost Age Clear Data
            // levels)"
            mnFieldMessageShow(msg, QUESTION_MESSAGE);
            i = mnYesNoMenuRun(TRUE, (Sint32)MsgYeah, YEAH_WIDTH, 0);
            mnMessageCloseFinishedWindows();
            if (i == YES)
            {
                if (AnyFileCleared == 0)
                {
                    // "...Sorry, you have no Clear Data."
                    mnFieldMessageShow(msg + 1, FIELD_MESSAGE_ZOOM);
                }
                else
                {
                    KEEP_SAVE_IMAGE();
                    result = mnSaveChooseAndLoadFile(FILE_LIST_CLEARED);
                    if (result != 0)
                        goto save;
                    {
                        MAIN_ROUTINE_STATE *party = &MainRoutineStateWork;

                        mnWindowColorApply(party->windowHue,
                                           party->windowBrightness);
                        RESTORE_SAVE_IMAGE();
                        gmClearDataApply(TRANSFERRED_SAVE);
                        party->difficulty = DIFFICULTY_EASY;
                    }
                    goto leave;
                }
            }
            // "Play on HARD level? (Monsters are stronger)"
            mnFieldMessageShow((Sint32)MsgPlayOnHardLevel, QUESTION_MESSAGE);
            i = mnYesNoMenuRun(TRUE, (Sint32)MsgYeah, YEAH_WIDTH, 0);
            mnMessageCloseFinishedWindows();
            if (i == YES)
            {
                fdScriptSetFlag(FLAG_HARD_LEVEL);
                MainRoutineStateWork.difficulty = DIFFICULTY_HARD;
                goto leave;
            }
            // "Play on Normal level? (Default difficulty)"
            mnFieldMessageShow((Sint32)MsgPlayOnNormalLevel, QUESTION_MESSAGE);
            i = mnYesNoMenuRun(TRUE, (Sint32)MsgYeah, YEAH_WIDTH, 0);
            mnMessageCloseFinishedWindows();
            if (i != YES)
                goto save;
        }
    leave:
        fdScriptSetDestination(SCENE_TITLE, TITLE_STORY_CRAWL);
        goto finish;
    }
    if (result == FILE_ACTION_CONTINUE)
    {
        result = mnSaveChooseAndLoadFile(FILE_LIST_CONTINUE);
        if (result == -1)
            goto top;
        fdScriptSetFlag(FLAG_KEEP_PARTY_POSITION);
        {
            MAIN_ROUTINE_STATE *party = &MainRoutineStateWork;

            mnWindowColorApply(party->windowHue, party->windowBrightness);
            if (party->buildStamp != gmBuildStampGetTime())
            {
                RETURN_TO_SAVED(party);
            }
            else if (mask = KEY_L | KEY_START, (PerWork.data & mask) == mask)
            {
                if (scClearIsRetreatBlocked())
                {
                    // "Unfortunately, your data could not be recovered."
                    mnFieldMessageShow((Sint32)MsgDataCouldNotBeRecovered,
                                       FIELD_MESSAGE_ZOOM
                                           | FIELD_MESSAGE_LOWER);
                    goto top;
                }
                RETURN_TO_SAVED(party);
                fdScriptSetFlag(FLAG_SAVE_RESTARTED_AT_SANCTUM);
            }
            else if (party->playTime != SAVED_PLAY_TIME)
            {
                recovery = (Sint32)MsgSomeDataIsCorrupted;
                // "Some data is corrupted and cannot be recovered."
                mnFieldMessageShow(recovery,
                                   FIELD_MESSAGE_ZOOM | FIELD_MESSAGE_LOWER);
                // "Do you want to try to recover from a Sanctum?"
                mnFieldMessageShow(recovery + 1, QUESTION_MESSAGE);
                if (mnYesNoMenuRun(TRUE, 0, 0, 0) != YES)
                {
                    mnMessageCloseFinishedWindows();
                    goto top;
                }
                mnMessageCloseFinishedWindows();
                if (scClearIsRetreatBlocked())
                {
                    // "Unfortunately, your data could not be recovered."
                    mnFieldMessageShow(
                        recovery + 2, FIELD_MESSAGE_ZOOM | FIELD_MESSAGE_LOWER);
                    goto top;
                }
                RETURN_TO_SAVED(party);
                fdScriptSetFlag(FLAG_SAVE_RECOVERED_AT_SANCTUM);
            }
        }
        fdScriptClearFlag(FLAG_MENU_OPEN);
        goto finish;
    }
    if (result == FILE_ACTION_COPY)
    {
        mnSaveCopyFile();
        goto top;
    }
    if (result == FILE_ACTION_ERASE)
    {
        mnSaveEraseSelectedFile();
        goto top;
    }
    if (result == FILE_ACTION_BATTLE)
    {
        result = mnSaveChooseAndLoadFile(FILE_LIST_BATTLE);
        if (result == -1)
            goto top;
        {
            MAIN_ROUTINE_STATE *party = &MainRoutineStateWork;

            party->leaderActorId      = ACTOR_FELIX;
            if (fdScriptGetFlag(FLAG_TRIAL_ROAD_HOLDS_EQUIPMENT))
                gmInventorySnapshotRestore();
            mnWindowColorApply(party->windowHue, party->windowBrightness);
            fdScriptClearFlag(FLAG_KEEP_PARTY_POSITION);
            fdScriptClearFlag(FLAG_MENU_OPEN);
            party->ownerOverride = 0;
            SleepDisabled        = 1;
            fdScriptSetDestination(SCENE_LOBBY, LOBBY_FROM_FILE_MENU);
        }
        goto finish;
    }
    if (result != FILE_ACTION_UPDATE)
        goto top;
link:
    result = mnSaveChooseAndLoadFile(FILE_LIST_UPDATE);
    if (result == -1)
        goto top;
    mnWindowColorApply(MainRoutineStateWork.windowHue,
                       MainRoutineStateWork.windowBrightness);
    for (;;)
    {
        // The menu keeps only the lowest bit of what it is asked to offer, so 2
        // offers the transfer method as SEND_OPTION_TRANSFER_METHOD does.
        result = mnIconMenuChooseSendOption(2);
        if (result == -1)
        {
            goto link;
        }
        if (result == TRANSFER_METHOD_CABLE)
        {
            KEEP_SAVE_IMAGE();
            status = scClearReceiveByLink();
            if (status != -1)
            {
                mnStatusScreenRun();
            }
            RESTORE_SAVE_IMAGE();
            if (status == -1)
            {
                continue;
            }
            Call3((void (*)())gmDataTransferApply,
                  (Sint32)TRANSFERRED_SAVE,
                  0,
                  1);
        }
        else if (result == TRANSFER_METHOD_PASSWORD)
        {
            KEEP_SAVE_IMAGE();
            gmMainRoutineStateInitDefaults();
            status = scClearEnterPassword();
            RESTORE_SAVE_IMAGE();
            if (status == -1)
            {
                continue;
            }
            Call3((void (*)())gmDataTransferApply,
                  (Sint32)TRANSFERRED_SAVE,
                  1,
                  1);
        }
        break;
    }
    if (ClearCodeUnlocked != 0 || ClearExtraCodeUnlocked != 0)
    {
        i     = ISAAC;
        limit = ISAAC + 1;
        for (;;)
        {
            slSynch(6);
            result = mnNameEntryEditMemberName(i);
            if (result == -1)
            {
                if (i == ISAAC)
                {
                    goto link;
                }
                i--;
                continue;
            }
            if (ClearExtraCodeUnlocked != 0)
            {
                limit = MIA + 1;
            }
            if (++i >= limit)
            {
                break;
            }
        }
    }
#if UPDATE_KEEPS_PARTY_POSITION
    fdScriptSetFlag(FLAG_KEEP_PARTY_POSITION);
#endif
finish:
    FieldStateWork->exit = EXIT_KEEP_DESTINATION;
    fdScriptWait(30);
    slSoundPlay(SOUND_FADE_OUT_BGM);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    fdScriptWait(60);
    return 0;
}

Sint32 scPrepareMap(void)
{
    return 0;
}

// The symbols of each level's password: The Broken Seal packs 173, 39 or 9
// bytes (scFileScreenPackPasswordData), then two of its checksum, six bits a
// symbol and a tenth symbol after every nine.
#define PASSWORD_GOLD_LENGTH      260
#define PASSWORD_SILVER_LENGTH    61
#define PASSWORD_BRONZE_LENGTH    16
// The bytes each level decodes to, its checksum's two included.
#define PASSWORD_GOLD_BYTES       175
#define PASSWORD_SILVER_BYTES     41
#define PASSWORD_BRONZE_BYTES     11
// Five rows of ten.
#define PASSWORD_SYMBOLS_PER_PAGE 50
#define PASSWORD_SYMBOLS_PER_ROW  10
// Six bits: 64 symbols.
#define PASSWORD_SYMBOL_MASK      0x3f
// A place of the entered password that holds no symbol yet.
#define PASSWORD_SYMBOL_EMPTY     99
// The checksum's two bytes at the end of each level's
// (scClearCalculatePasswordCrc16).
#define PASSWORD_CRC_BYTES        2
#define PASSWORD_CRC_SEED         0xffff
#define PASSWORD_CRC_POLYNOMIAL   0x1021
// Top bit of its 16 bits.
#define PASSWORD_CRC_TOP_BIT      0x8000
// Where a password's parts start among its bytes: the four levels and the Djinn
// from the first, the story flags, then Silver's and Bronze's Psynergy items,
// which Gold has not; the stats rows after those, two party members to a row;
// and Gold's alone, the party's items, 15 a member in nine bits each, their
// quantities, five bits for each of the 23 items that stack
// (ClearImportedStackItems), and the coins, high byte first.
#define PASSWORD_FLAGS_BYTE       7
#define PASSWORD_KEY_ITEMS_BYTE   8
#define PASSWORD_STATS_ROW_BYTES  15
#define PASSWORD_ITEMS_BYTE       39
#define PASSWORD_QUANTITIES_BYTE  107
#define PASSWORD_COINS_BYTE       165
#define PASSWORD_STACK_ITEMS      23
// A stacking item's quantity in the password: its five bits.
#define PASSWORD_QUANTITY_MASK                                                 \
    (INVENTORY_QUANTITY_MASK >> INVENTORY_QUANTITY_SHIFT)
// A party member's base stats in the password, two words of fields: HP (11
// bits), PP (11) and Attack (10); then Defense (10), Agility (10) and Luck (8)
// over four bits of 0. This game reads Attack, Defense and Agility back in nine
// bits and Luck in seven.
#define PASSWORD_HP_SHIFT      21
#define PASSWORD_PP_SHIFT      10
#define PASSWORD_DEFENSE_SHIFT 22
#define PASSWORD_AGILITY_SHIFT 12
#define PASSWORD_LUCK_SHIFT    4
// Eleven bits.
#define PASSWORD_PP_MASK       0x7ff
// Nine bits: Attack, Defense and Agility.
#define PASSWORD_STAT_MASK     0x1ff
// Seven bits.
#define PASSWORD_LUCK_MASK     0x7f
// A level in the password's first bytes: seven bits each.
#define PASSWORD_LEVEL_MASK    0x7f
// A password glyph's sprite: four tiles, 16 pixels square.
#define GLYPH_SPRITE_BYTES     (4 * TILE_SIZE_4BPP)
// A unit's Djinn, djinnHeld to djinnSetCounts.
#define UNIT_DJINN_BYTES       40

// The password as entered, a symbol a byte: a Gold password is 260 symbols,
// which the Japanese buffer holds exactly, as in The Broken Seal. The other
// editions reserve 320 symbols for it, and the Japanese 60 bytes after the
// decoded password; nothing in this game writes or reads past 260 symbols or
// the decoded bytes, so the extra bytes are never used.
#define PASSWORD_BUFFER_SIZE                                                   \
    WHEN(LARGER_PASSWORD_BUFFER, 320, PASSWORD_GOLD_LENGTH)
// The password as the player enters it, a symbol a byte.
Uint8 ClearPasswordText[PASSWORD_BUFFER_SIZE] BSS_DATA;
// The entered password's bytes, decoded (scClearDecodePassword).
Uint8 ClearDecodedPassword[PASSWORD_GOLD_BYTES] BSS_DATA;
#if !LARGER_PASSWORD_BUFFER
// Unused: the Japanese edition's 60 bytes after the decoded password.
Uint8 ClearPasswordSpare[60] BSS_DATA;
#endif

// The password grid's glyph sprites, one for each place of a page.
typedef struct PASSWORD_STATE
{
    Sint32 unusedCharacters[PASSWORD_SYMBOLS_PER_PAGE]; // Never written: each
                                                        // is handed to
                                                        // mnGlyphAddBlankSprite
                                                        // as the character of a
                                                        // place's sprite, which
                                                        // that routine does not
                                                        // read, since the
                                                        // sprite starts blank.
    void  *tiles[PASSWORD_SYMBOLS_PER_PAGE];            // the tiles of each
                                                        // place's glyph sprite
    Uint8  shown[PASSWORD_SYMBOLS_PER_PAGE];            // the symbol each place
                                                        // shows
    Uint8  unused[26]; // cleared on entry, read
                       // by nothing
} PASSWORD_STATE;

// The password's symbols in the font: in the Japanese edition kana in their
// order (charmap_ja.tsv's codes), あ to そ, た to ん and を, then with
// the voiced mark が to ぞ, だ, で, ど and ば to ぼ; in the others
// capitals without I and O, the digits 2 to 9, small letters without l and o,
// then ! ? # & $ % + and =.
#if LANGUAGE == LANGUAGE_JAPANESE
#    define SYMBOL_TA    15
#    define SYMBOL_N     44
#    define SYMBOL_WO    45
#    define SYMBOL_GA    46
#    define SYMBOL_DA    56
#    define SYMBOL_BA    59

// The character codes of kana that start runs in the font's order, as The
// Broken Seal's window/text_font.h names them.
#    define KANA_WO      134 // を
#    define KANA_A       145 // あ, then い to そ
#    define KANA_KA      150 // か, then き to そ
#    define KANA_TA      224 // た, then ち to ん
#    define KANA_TE      227 // て
#    define KANA_TO      228 // と
#    define KANA_HA      234 // は, then ひ to ほ
#    define KANA_N       253 // ん

// A kana's code with the voiced mark, FontMarkGlyphCodes's second.
#    define VOICED(code) ((code) | 1 << TEXT_MARK_SHIFT)
#else
#    define SYMBOL_DIGITS        24
#    define SYMBOL_SMALL_LETTERS 32
#    define SYMBOL_SIGNS         56
#endif

// The character a password symbol stands for, in the font's codes, a kana's
// voiced mark in its top bits.
static void scClearGetPasswordCharacter(Sint32 symbol, Uint16 *text)
{
    text[1] = 0;
    text[2] = 0;
#if LANGUAGE != LANGUAGE_JAPANESE
    if (symbol <= 'H' - 'A')
        text[0] = symbol + 'A';
    else if (symbol <= 'N' - 'A' - 1)
        text[0] = symbol + 'A' + 1;
    else if (symbol <= 'Z' - 'A' - 2)
        text[0] = symbol + 'A' + 2;
    else if (symbol < SYMBOL_SMALL_LETTERS)
        text[0] = symbol - SYMBOL_DIGITS + '2';
    else if (symbol <= SYMBOL_SMALL_LETTERS + 'k' - 'a')
        text[0] = symbol - SYMBOL_SMALL_LETTERS + 'a';
    else if (symbol <= SYMBOL_SMALL_LETTERS + 'n' - 'a' - 1)
        text[0] = symbol - SYMBOL_SMALL_LETTERS + 'a' + 1;
    else if (symbol <= SYMBOL_SMALL_LETTERS + 'z' - 'a' - 2)
        text[0] = symbol - SYMBOL_SMALL_LETTERS + 'a' + 2;
    else if (symbol == SYMBOL_SIGNS)
        text[0] = '!';
    else if (symbol == SYMBOL_SIGNS + 1)
        text[0] = '?';
    else if (symbol == SYMBOL_SIGNS + 2)
        text[0] = '#';
    else if (symbol == SYMBOL_SIGNS + 3)
        text[0] = '&';
    else if (symbol == SYMBOL_SIGNS + 4)
        text[0] = '$';
    else if (symbol == SYMBOL_SIGNS + 5)
        text[0] = '%';
    else if (symbol == SYMBOL_SIGNS + 6)
        text[0] = '+';
    else
        text[0] = '=';
#else
    if (symbol < SYMBOL_TA)
        text[0] = symbol + KANA_A;
    else if (symbol < SYMBOL_N)
        text[0] = symbol - SYMBOL_TA + KANA_TA;
    else if (symbol == SYMBOL_WO)
        text[0] = KANA_WO;
    else if (symbol == SYMBOL_N)
        text[0] = KANA_N;
    else if (symbol < SYMBOL_DA)
        text[0] = VOICED(symbol - SYMBOL_GA + KANA_KA);
    else if (symbol == SYMBOL_DA)
        text[0] = VOICED(KANA_TA);
    else if (symbol == SYMBOL_DA + 1)
        text[0] = VOICED(KANA_TE);
    else if (symbol == SYMBOL_DA + 2)
        text[0] = VOICED(KANA_TO);
    else
        text[0] = VOICED(symbol - SYMBOL_BA + KANA_HA);
#endif
}

// The transferred data's game flags, and its main routine's state and what
// follows (system/definitions.h's save image).
#define TRANSFERRED_FLAGS (TRANSFERRED_SAVE + BUP_IMAGE_GAME_FLAGS)
#define TRANSFERRED_MAIN_ROUTINE_STATE                                         \
    (TRANSFERRED_SAVE + BUP_IMAGE_MAIN_ROUTINE_STATE)

// The first letter of the greeting this screen answers The Broken Seal with,
// before V, T and S: the one its FILE_SCREEN_LINK_LANGUAGE_TAG waits for.
#define LINK_LANGUAGE_TAG    BY_LANGUAGE('C', 'U', 'E', 'S', 'F', 'I')

// Receiving by cable stops waiting after this long, almost three hours, and
// ends with "Data transfer was interrupted" once The Broken Seal goes unheard
// this long, as its LINK_SEND_TICKS and LINK_SILENT_TICKS.
#define LINK_RECEIVE_TICKS   600000
#define LINK_SILENT_TICKS    10

// The windows are as wide as each language's text needs.
#define RECEIVE_WINDOW_X     BY_LANGUAGE(6, 6, 5, 5, 2, 6)
#define RECEIVE_WINDOW_WIDTH BY_LANGUAGE(18, 18, 20, 20, 26, 18)
#define STATUS_WINDOW_X      FRENCH_OR(2, 5)
#define STATUS_WINDOW_WIDTH  FRENCH_OR(26, 20)

// Receives The Broken Seal's data over the link cable: waits for that game to
// greet with "0000", answers with the greeting it waits for, receives its save
// image into TRANSFERRED_SAVE and reads the image's flags and units into the
// game's state. Returns 1, or -1 when B gives up or the link is lost.
static Sint32 scClearReceiveByLink(void)
{
    void   *window;
    Sint32  i, idle, ok, shown;
    Sint32  mask, linkMask;
    Sint32  msg;
    Uint8  *flags;
    Uint16 *request;

    window = mnWindowCreate(
        RECEIVE_WINDOW_X, 5, RECEIVE_WINDOW_WIDTH, 8, WINDOW_FLAG_INSTANT);
    // "Preparing to receive", "saved Clear Data" and "B Button: Quit".
    msg = (Sint32)MsgFieldPreparingToReceive;
    mnTextDrawMessage(msg, window, 0, 4);
    mnTextDrawMessage(msg + 1, window, 0, 16);
    mnTextDrawMessage(msg + 3, window, 0, 36);
    slSerialInit();
    slSynch(10);
restart:
    mask = LINK_STATUS_HEARD_BOTH;
    goto poll;
scan:
    if ((LinkStatusWork & mask) == mask)
    {
        Uint16 *signature = LinkPeerSignatures[SIO_ID_OF(REG_SIOCNT) ^ 1];

        // The Broken Seal sets its greeting to "0000" as it waits to send.
        if (signature[0] == '0' && signature[1] == '0' && signature[2] == '0'
            && signature[3] == '0')
        {
            request    = (Uint16 *)SerialTransfer.payload;
            request[0] = LINK_LANGUAGE_TAG;
            request[1] = 'V';
            request[2] = 'T';
            request[3] = 'S';
            goto receive;
        }
    }
    slSynch(1);
poll:
    if (!(PerWork.push & KEY_B))
        goto scan;
    fdScriptPlaySound(SE_MENU_CANCEL);
    goto close;
receive:
    slSynch(10);
    slSerialStartReceive(TRANSFERRED_SAVE);
    slSynch(10);
    linkMask = LINK_STATUS_HEARD_BOTH;
    idle     = 0;
    ok       = 1;
    shown    = 0;
    i        = 0;
transfer:
    if (!shown && SerialReceivedSize != 0)
    {
        shown = 1;
        mnWindowClose(window, 2);
        window = mnWindowCreate(
            STATUS_WINDOW_X, 10, STATUS_WINDOW_WIDTH, 4, WINDOW_FLAG_INSTANT);
        mnTextDrawMessage((Sint32)MsgFieldTransferringData, window, 0, 4);
    }
    if (i == 9 && SerialReceivedSize == 0)
    {
        request    = (Uint16 *)SerialTransfer.payload;
        request[0] = 0;
        request[1] = 0;
        request[2] = 0;
        request[3] = 0;
        slSerialRemoveIRQHandlers();
        slSynch(10);
        slSerialInit();
        slSynch(10);
        goto restart;
    }
    idle++;
    if ((LinkStatusWork & linkMask) == linkMask)
        idle = 0;
    if (idle == LINK_SILENT_TICKS)
    {
        ok = 0;
        goto done;
    }
    if (SerialReceiveDestination != 0)
    {
        slSynch(1);
        i++;
        if (i < LINK_RECEIVE_TICKS)
            goto transfer;
    }
done:
    if (!ok)
    {
        mnWindowSpritePrepareForRedraw(window);
        mnTextDrawMessage(
            (Sint32)MsgFieldDataTransferWasInterrupted, window, 0, 4);
        do
        {
            slSynch(1);
        } while (!(PerWork.push & KEY_A));
    close:
        mnWindowClose(window, 2);
        return -1;
    }
    slSynch(10);
    slSerialRemoveIRQHandlers();
    slSynch(10);
    mnWindowClose(window, 2);
    // The flags and the fields before the Djinn recovery list come over in
    // place, as both games keep them; then The Broken Seal's main routine's
    // state and units, moved on by as much as this game's list is longer, so
    // that its units land on this game's.
    flags = GameFlagBytes;
    slWordsCopy(flags,
                TRANSFERRED_FLAGS,
                BUP_IMAGE_MAIN_ROUTINE_STATE - BUP_IMAGE_GAME_FLAGS
                    + offsetof(MAIN_ROUTINE_STATE, djinnRecovery));
    slWordsCopy(flags + (BUP_IMAGE_MAIN_ROUTINE_STATE - BUP_IMAGE_GAME_FLAGS)
                    + (BUP_IMAGE_UNITS - BROKEN_SEAL_SAVE_IMAGE_UNITS),
                TRANSFERRED_MAIN_ROUTINE_STATE,
                BROKEN_SEAL_SAVE_IMAGE_UNITS + sizeof(CharacterUnits)
                    - BUP_IMAGE_MAIN_ROUTINE_STATE);
    gmUnitCalculate(0);
    gmUnitCalculate(1);
    gmUnitCalculate(2);
    gmUnitCalculate(3);
    slWordsCopy(TRANSFERRED_FLAGS, flags, BUP_IMAGE_STATE_BYTES);
    scFieldWindowColorApply(MainRoutineStateWork.windowHue,
                            MainRoutineStateWork.windowBrightness);
    return 1;
}

#include "../window/screens/set_text_tile_rect.c"

#if (LANGUAGE != LANGUAGE_JAPANESE)
static Uint8 ClearFourthPasswordRow[];
#endif

static Uint16 scClearCalculatePasswordCrc16(Uint32 length, Uint8 *p);
#if !FIX_FUNCTION_SIGNATURES
// The password screen calls these without the VRAM cache entry their
// definitions take (window/screens/name_entry.c).
void mnPointingHandLoadIntoSlot(void);
void mnNameCaretLoadIntoSlot(void);
#endif

// Gives a cursor its sprite.
static inline void scCursorAttach(MENU_CURSOR *cursor, WINDOW_SPR *sprite)
{
    cursor->anchor = sprite;
}

// Sets a cursor where it starts.
static inline void scCursorPlace(MENU_CURSOR *cursor, Sint32 x, Sint32 y)
{
    mnCursorSetPosImmediate(cursor, x, y);
}

// Moves a cursor and shows it.
static inline void scCursorShow(MENU_CURSOR *cursor, Sint32 x, Sint32 y)
{
    mnCursorSet(cursor, x, y, 1);
    mnCursorAdvance(cursor);
}

#if (LANGUAGE == LANGUAGE_JAPANESE)
// The Japanese grid has 20 columns of kana and its side column is 20.
#    define SIDE_COLUMN                   20
#    define SIDE_HIGHLIGHT_WIDTH          3
#    define CHECK_WINDOW_X                8
#    define CHECK_WINDOW_WIDTH            14
#    define CURSOR_ON_SIDE_COLUMN(column) ((column) == SIDE_COLUMN)
#else
#    define SIDE_COLUMN                   16
#    define SIDE_HIGHLIGHT_WIDTH          6
#    define CHECK_WINDOW_X                5
#    define CHECK_WINDOW_WIDTH            20
#    define CURSOR_ON_SIDE_COLUMN(column) ((column) > SIDE_COLUMN - 1)
#endif

#if (LANGUAGE == LANGUAGE_JAPANESE)
// Draws the kana to choose from and the side column's Space, Return and Finish
// into the lower window.
#    define DRAW_KEYS(window)                                                  \
        {                                                                      \
            msg = (Sint32)MsgFieldPasswordKana;                                \
            mnTextDrawMessageAsTiles(msg++, window, 0, 0);                     \
            mnTextDrawMessageAsTiles(msg++, window, 0, 8);                     \
            mnTextDrawMessageAsTiles(msg++, window, 0, 16);                    \
            mnTextDrawMessageAsTiles(msg++, window, 0, 24);                    \
            mnTextDrawMessageAsTiles(msg++, window, 48, 0);                    \
            mnTextDrawMessageAsTiles(msg++, window, 48, 8);                    \
            mnTextDrawMessageAsTiles(msg++, window, 48, 16);                   \
            mnTextDrawMessageAsTiles(msg++, window, 48, 24);                   \
            mnTextDrawMessageAsTiles(msg++, window, 96, 0);                    \
            mnTextDrawMessageAsTiles(msg++, window, 96, 8);                    \
            mnTextDrawMessageAsTiles(msg++, window, 96, 16);                   \
            mnTextDrawMessageAsTiles(msg++, window, 96, 24);                   \
            mnTextDrawMessageAsTiles(msg++, window, 144, 0);                   \
            mnTextDrawMessageAsTiles(msg++, window, 144, 8);                   \
            mnWindowDrawDividerLine(window, 24, 0, 24, 5);                     \
            mnTextDrawMessageAsTiles(msg++, window, 192, 0);                   \
            mnTextDrawMessageAsTiles(msg++, window, 192, 8);                   \
            mnTextDrawMessageAsTiles(msg, window, 192, 24);                    \
        }
#else
// Draws the symbols to choose from and the side column's Space, Return and
// Finish into the lower window.
#    define DRAW_KEYS(window)                                                  \
        {                                                                      \
            mnTextDrawStringInWindow(ClearFirstPasswordRow, window, 0, 0);     \
            mnTextDrawStringInWindow(ClearSecondPasswordRow, window, 0, 8);    \
            mnTextDrawStringInWindow(ClearThirdPasswordRow, window, 0, 16);    \
            mnTextDrawStringInWindow(ClearFourthPasswordRow, window, 0, 24);   \
            msg = (Sint32)MsgFieldSpace;                                       \
            mnWindowDrawDividerLine(window, 20, 0, 20, 5);                     \
            mnTextDrawMessageAsTiles(msg++, window, 160, 0);                   \
            mnTextDrawMessageAsTiles(msg++, window, 160, 8);                   \
            mnTextDrawMessageAsTiles(msg, window, 160, 24);                    \
        }
#endif

// The rows of symbols to choose from, and the side column's keys beside them:
// Space moves on a place as R does, Return back a place as L does, and Finish
// checks the password as Start does. The third row has no side key.
enum
{
    KEY_ROW_SPACE            = 0,
    KEY_ROW_RETURN           = 1,
    KEY_ROW_WITHOUT_SIDE_KEY = 2,
    KEY_ROW_FINISH           = 3,
    KEY_ROWS                 = 4
};

// What A chose this tick: a symbol of the grid or a side key.
typedef enum PASSWORD_ACTION
{
    PASSWORD_ACTION_NONE = -1,
    PASSWORD_ACTION_SYMBOL,
    PASSWORD_ACTION_SPACE,
    PASSWORD_ACTION_RETURN,
    PASSWORD_ACTION_FINISH
} PASSWORD_ACTION;

// The password screen's stages: entering symbols; the last place just filled,
// which is drawn for a tick before the password is checked; and checking.
typedef enum PASSWORD_STAGE
{
    PASSWORD_STAGE_ENTERING,
    PASSWORD_STAGE_CHECK,
    PASSWORD_STAGE_LAST_ENTERED
} PASSWORD_STAGE;

// The password screen: chooses the password's level, then lets the player enter
// it on the grid of symbols, checks it and applies it; returns -1 when
// cancelled.
static Sint32 scClearEnterPassword(void)
{
    MENU_CURSOR     handCursor;
    MENU_CURSOR     caretCursor;
    // A symbol's character as scClearGetPasswordCharacter writes it: its code
    // and two zero halfwords, of which only the code is drawn. The rest of the
    // twelve are never written.
    Uint16          symbolText[12];
    Sint32          level;
    Sint32          place;
    WINDOW         *grid;
    Sint32          column;
    Sint32          row;
    Sint32          length;
    Sint32          pages;
    PASSWORD_STATE *passwordState;
    Sint32          drawColumn;
    Sint32          drawRow;
    Sint32          highlightWidth;
    Sint32          cursorX;
    Sint32          cursorY;
    Sint32          stage;
    Sint32          advance;
    WINDOW         *window;
    Sint32          action;
    Sint32          count;
    Sint32          page;
    Sint32          i;
    Sint32          msg;
    Sint32          frame;
    Sint32          crcLength;
    Sint32          entry;
    WINDOW_SPR     *sprite;
    Uint16         *palette;
    Sint32          height;

    slWindowLoadGraphics();
    mnWindowColorApply(MainRoutineStateWork.windowHue,
                       MainRoutineStateWork.windowBrightness);
    // The highlight is the window palette with a grey background.
    palette = (Uint16 *)&BG_PLTT_COLOR(HIGHLIGHT_PALETTE, 0);
    slDMAXCopy((const void *)&BG_PLTT_COLOR(WINDOW_PALETTE, 0),
               palette,
               DMA_COPY_WORDS(8),
               REG_DMA3);
    palette[WINDOW_BACKGROUND_COLOR] = RGB(24, 24, 24);
    level = mnIconMenuChooseSendOption(SEND_OPTION_PASSWORD_LEVEL);
    if (level == -1)
        return -1;
    slSoundPlay(MUS_PASSWORD_ENTRY);
    place         = 0;
    column        = 0;
    row           = 0;
    passwordState = slHeapAllocateEWRAM(sizeof(PASSWORD_STATE));
    advance       = 0;
    mnGraphicsExpandVRAMTilesByColorTable(
        (Uint16 *)(BG_CHAR_BLOCK(0) + PAGE_DIGITS_TILE * TILE_SIZE_4BPP));
    if (level == PASSWORD_LEVEL_GOLD)
    {
        length = PASSWORD_GOLD_LENGTH;
    }
    else
    {
        length = PASSWORD_SILVER_LENGTH;
        if (level != PASSWORD_LEVEL_SILVER)
            length = PASSWORD_BRONZE_LENGTH;
    }
    pages  = length / PASSWORD_SYMBOLS_PER_PAGE + 1;
    window = mnWindowCreate(1, 13, 29, 6, WINDOW_FLAG_INSTANT);
    DRAW_KEYS(window);
    grid = mnWindowCreate(5, 1, 20, 12, WINDOW_FLAG_INSTANT);
    for (i = 0; i != ARRAY_COUNT(passwordState->unused); i++)
        passwordState->unused[i] = 0;
    for (i = 0; i != PASSWORD_GOLD_LENGTH; i++)
        ClearPasswordText[i] = PASSWORD_SYMBOL_EMPTY;
    for (i = 0; i != PASSWORD_SYMBOLS_PER_PAGE; i++)
    {
        Sint32 symbolColumn = i % PASSWORD_SYMBOLS_PER_ROW;
        Sint32 y;
        Sint32 x;

        // Ten places a row, 12 pixels apart, with a gap after the fifth.
        x = symbolColumn * 12 + 8;
        y = i / PASSWORD_SYMBOLS_PER_ROW * 16 + 2;
        if (symbolColumn > 4)
            x = symbolColumn * 12 + 18;
        passwordState->tiles[i] = mnGlyphAddBlankSprite(
            grid, passwordState->unusedCharacters[i], x, y);
        passwordState->shown[i] = PASSWORD_SYMBOL_EMPTY;
        slWordsClearEntry(passwordState->tiles[i], GLYPH_SPRITE_BYTES);
    }
    entry = slVRAMCacheFindFreeEntry();
    if (entry < VRAM_CACHE_ENTRY_COUNT)
    {
#if FIX_FUNCTION_SIGNATURES
        mnPointingHandLoadIntoSlot(entry);
#else
        mnPointingHandLoadIntoSlot();
#endif
        sprite = mnWindowSpriteCreate(
            entry, WINDOW_SPRITE_SIZE_16X16, (WINDOW *)window, 0, 0);
        scCursorAttach(&handCursor, sprite);
        scCursorPlace(&handCursor, window->x * 8 - 2, window->y * 8 + 12);
    }
    entry = slVRAMCacheFindFreeEntry();
    if (entry < VRAM_CACHE_ENTRY_COUNT)
    {
#if FIX_FUNCTION_SIGNATURES
        mnNameCaretLoadIntoSlot(entry);
#else
        mnNameCaretLoadIntoSlot();
#endif
        sprite = mnWindowSpriteCreate(
            entry, WINDOW_SPRITE_SIZE_16X16, (WINDOW *)window, 0, 0);
        scCursorAttach(&caretCursor, sprite);
        sprite->depth               = OAM_DEPTH_FRONT;
        sprite->sprite.oam.priority = 0;
        scCursorPlace(&caretCursor, grid->x * 8 - 4, grid->y * 8 + 12);
    }
    height         = 1;
    drawColumn     = 0;
    drawRow        = 0;
    highlightWidth = 1;
    cursorX        = window->x * 8 - 8;
    cursorY        = window->y * 8 + 11;
    stage          = PASSWORD_STAGE_ENTERING;
    for (;;)
    {
        action = PASSWORD_ACTION_NONE;
        if (stage == PASSWORD_STAGE_LAST_ENTERED)
            stage = PASSWORD_STAGE_CHECK;
        mnWindowSetTextTileRect(window,
                                drawColumn,
                                drawRow,
                                highlightWidth,
                                height,
                                WINDOW_PALETTE);
        if (stage == PASSWORD_STAGE_ENTERING)
        {
            if (PerWork.repeat & KEY_RIGHT)
            {
                slSoundPlay(SE_MENU_CURSOR_MOVE);
                {
                    Sint32 next = column + 1;

                    if (row == KEY_ROW_WITHOUT_SIDE_KEY)
                        column = next % SIDE_COLUMN;
                    else
                        column = next % (SIDE_COLUMN + 1);
                }
            }
            if (PerWork.repeat & KEY_LEFT)
            {
                slSoundPlay(SE_MENU_CURSOR_MOVE);
                if (row == KEY_ROW_WITHOUT_SIDE_KEY)
                    column = (column + SIDE_COLUMN - 1) % SIDE_COLUMN;
                else
                    column = (column + SIDE_COLUMN) % (SIDE_COLUMN + 1);
            }
            if (PerWork.repeat & KEY_DOWN)
            {
                slSoundPlay(SE_MENU_CURSOR_MOVE);
                row = (row + 1) % KEY_ROWS;
                if (column == SIDE_COLUMN && row == KEY_ROW_WITHOUT_SIDE_KEY)
                    row = KEY_ROW_FINISH;
            }
            if (PerWork.repeat & KEY_UP)
            {
                slSoundPlay(SE_MENU_CURSOR_MOVE);
                row = (row + KEY_ROWS - 1) % KEY_ROWS;
                if (column == SIDE_COLUMN && row == KEY_ROW_WITHOUT_SIDE_KEY)
                    row = KEY_ROW_RETURN;
            }
        }
        if (column == SIDE_COLUMN)
            highlightWidth = SIDE_HIGHLIGHT_WIDTH;
        else
            highlightWidth = 1;
        drawColumn = column;
        drawRow    = row;
        // The keys stand in groups of five, a blank tile between groups and
        // before the side column.
        if (column > 4)
            drawColumn++;
        if (column > 9)
            drawColumn++;
        if (column > 14)
            drawColumn++;
        if (column > SIDE_COLUMN - 1)
            drawColumn++;
        mnWindowSetTextTileRect(
            window, drawColumn, row, highlightWidth, height, HIGHLIGHT_PALETTE);
        {
            Sint32 x = (window->x + column) * 8 - 8;
            Sint32 y = (window->y + row) * 8 + 11;

            if (column > 4)
                x = (window->x + column) * 8;
            if (column > 9)
                x += 8;
            if (column > 14)
                x += 8;
            if (CURSOR_ON_SIDE_COLUMN(column))
                x += 8;
            cursorX += (x - cursorX) / 2;
            cursorY += (y - cursorY) / 2;
        }
        scCursorShow(&handCursor, cursorX, cursorY);
        {
            Sint32 placeOnPage = place % PASSWORD_SYMBOLS_PER_PAGE;
            Sint32 y =
                (placeOnPage / PASSWORD_SYMBOLS_PER_ROW * 2 + grid->y) * 8 - 2;
            Sint32 symbolColumn;
            Sint32 x;

            frame        = (FrameCount >> 1) & 7;
            symbolColumn = placeOnPage % PASSWORD_SYMBOLS_PER_ROW;
            x            = symbolColumn * 12 + grid->x * 8 + 16;

            if (symbolColumn > 4)
                x += 10;
            x += ClearCursorBob[frame];
            y += ClearCursorBob[(frame + 5) & 7];
            scCursorShow(&caretCursor, x, y);
        }
        if (advance > 0 && ++advance == 8)
        {
            advance = 0;
            place++;
        }
        if (advance == 0)
        {
            Uint16       raw;
            INPUT_STATE *input = &PerWork;

            // Space and Return repeat while A is held, as L and R do.
            if (column == SIDE_COLUMN && row == KEY_ROW_SPACE)
                raw = input->repeat;
            else if (column == SIDE_COLUMN && row == KEY_ROW_RETURN)
                raw = input->repeat;
            else
                raw = input->push;
            if ((raw & KEY_A) && stage == PASSWORD_STAGE_ENTERING)
            {
                action = PASSWORD_ACTION_SYMBOL;
                if (column == SIDE_COLUMN)
                {
                    if (row == KEY_ROW_SPACE)
                        action = PASSWORD_ACTION_SPACE;
                    else if (row == KEY_ROW_RETURN)
                        action = PASSWORD_ACTION_RETURN;
                    else if (row == KEY_ROW_FINISH)
                        action = PASSWORD_ACTION_FINISH;
                }
                else if (place < length)
                {
                    Sint32 code = ClearPasswordGrid[column + row * SIDE_COLUMN];

                    if (code <= PASSWORD_SYMBOL_MASK)
                    {
                        slSoundPlay(SE_MENU_CONFIRM);
                        ClearPasswordText[place] = code;
                        // DEAD: a remainder nothing reads; the ROM keeps the
                        // call.
                        __modsi3(place, PASSWORD_SYMBOLS_PER_ROW);
                        if (place < length - 1)
                        {
                            if (place % PASSWORD_SYMBOLS_PER_PAGE
                                == PASSWORD_SYMBOLS_PER_PAGE - 1)
                                advance = 1;
                            else
                                place++;
                        }
                        else
                        {
                            stage = PASSWORD_STAGE_LAST_ENTERED;
                        }
                    }
                }
            }
            if (action != PASSWORD_ACTION_SYMBOL
                || stage == PASSWORD_STAGE_CHECK)
            {
                if (PerWork.push & KEY_START || action == PASSWORD_ACTION_FINISH
                    || stage == PASSWORD_STAGE_CHECK)
                {
                    Uint16              check;
                    WINDOW             *box;
                    MAIN_ROUTINE_STATE *party;
                    Sint16              crc;
                    Sint32              decodedLength;

                    decodedLength = scClearDecodePassword(
                        ClearPasswordText, length, ClearDecodedPassword);
                    crcLength = decodedLength - PASSWORD_CRC_BYTES;
                    check     = scClearCalculatePasswordCrc16(crcLength,
                                                          ClearDecodedPassword);

                    stage     = PASSWORD_STAGE_ENTERING;
                    box       = mnWindowCreate(CHECK_WINDOW_X,
                                         12,
                                         CHECK_WINDOW_WIDTH,
                                         3,
                                         WINDOW_FLAG_INSTANT);
                    crc       = check;
                    if (ClearDecodedPassword[crcLength] == (Uint16)crc >> 8
                        && ClearDecodedPassword[decodedLength - 1]
                               == (Uint16)crc % 256)
                    {
                        mnTextDrawMessageAsTiles(
                            (Sint32)MsgFieldPasswordAccepted, box, 0, 0);
                        slSoundPlay(SE_MENU_CONFIRM);
                        do
                        {
                            slSynch(1);
                        } while (!(PerWork.push & KEY_A));
                        slSoundPlay(SE_MENU_CONFIRM);
                        gmMainRoutineStateInitDefaults();
                        party                = &MainRoutineStateWork;
                        party->leaderActorId = ACTOR_ISAAC;
                        gmPartyRemoveMember(FELIX);
                        gmPartyRemoveMember(JENNA);
                        gmPartyRemoveMember(SHEBA);
                        gmPartyRemoveMember(PIERS);
                        gmPartyAddMember(ISAAC);
                        gmPartyAddMember(GARET);
                        gmPartyAddMember(IVAN);
                        gmPartyAddMember(MIA);
                        scClearApplyImportedData(level, ClearDecodedPassword);
                        mnWindowClose(box, 2);
                        mnWindowClose(grid, 2);
                        mnWindowClose(window, 2);
                        mnWindowColorApply(party->windowHue,
                                           party->windowBrightness);
                        slSoundPlay(MUS_THE_ADVENTURE_RESUMES);
                        slSynch(6);
                        mnNameEntryEditMemberName(0);
                        mnStatusScreenRun();
                        // DEAD: the flags and party copied where
                        // RESTORE_SAVE_IMAGE copies the whole stage next; the
                        // ROM keeps the copy.
                        slWordsCopy(TRANSFERRED_FLAGS,
                                    GameFlagBytes,
                                    BUP_IMAGE_STATE_BYTES);
                        return 0;
                    }
                    slSoundPlay(SE_MENU_CANCEL);
                    mnTextDrawMessageAsTiles(
                        (Sint32)MsgFieldInvalidPassword, box, 0, 0);
                    do
                    {
                        slSynch(1);
                    } while (!(PerWork.push & KEY_A)
                             && !(PerWork.push & KEY_B));
                    mnWindowClose(box, 2);
                    mnWindowSpriteRedrawSavedRect(window);
                    DRAW_KEYS(window);
                }
                else if (PerWork.repeat & KEY_L
                         || action == PASSWORD_ACTION_RETURN)
                {
                    if (place > 0)
                    {
                        slSoundPlay(SE_MENU_CURSOR_MOVE);
                        place--;
                    }
                }
                else if (PerWork.repeat & KEY_R
                         || action == PASSWORD_ACTION_SPACE)
                {
                    if (place < length - 1)
                    {
                        slSoundPlay(SE_MENU_CURSOR_MOVE);
                        place++;
                    }
                }
                else if (PerWork.push & KEY_B)
                {
                    if (place > 0)
                    {
                        slSoundPlay(SE_MENU_CURSOR_MOVE);
                        place--;
                    }
                    else
                    {
                        slSoundPlay(SE_MENU_CANCEL);
                        mnWindowClose(grid, 2);
                        mnWindowClose(window, 2);
                        slSoundPlay(MUS_THE_ADVENTURE_RESUMES);
                        return -1;
                    }
                }
            }
        }
        page = place / PASSWORD_SYMBOLS_PER_PAGE;
        mnWindowSpriteRedrawSavedRect(grid);
        {
            Sint32 y;

            for (i = 0, y = 2; i != 4; i++, y += 2)
                mnWindowDrawDividerLine(grid, 0, y, 18, y);
        }
        for (i = 0; i != pages; i++)
        {
            Sint32 tile = i + PAGE_NUMBER_TILE;

            if (i == page)
                tile = i + PAGE_NUMBER_LIT_TILE;
            mnWindowSetTilemapEntry(grid, tile, i - pages + 18, 10, 0);
        }
        if (length < PASSWORD_SYMBOLS_PER_PAGE)
            count = length;
        else if (pages - 1 == page)
            count = length % PASSWORD_SYMBOLS_PER_PAGE;
        else
            count = PASSWORD_SYMBOLS_PER_PAGE;
        for (i = 0; i != count; i++)
        {
            Uint8 *entered = ClearPasswordText;
            Sint32 index   = i + page * PASSWORD_SYMBOLS_PER_PAGE;
            Sint32 raw     = entered[index];
            Uint8  code    = raw;

            if (code != passwordState->shown[i])
            {
                passwordState->shown[i] = raw;
                if (code == PASSWORD_SYMBOL_EMPTY)
                {
                    slWordsClearEntry(passwordState->tiles[i],
                                      GLYPH_SPRITE_BYTES);
                }
                else
                {
                    scClearGetPasswordCharacter(entered[index], symbolText);
                    mnGlyphDrawToTiles(symbolText[0], passwordState->tiles[i]);
                }
            }
        }
        for (; i != PASSWORD_SYMBOLS_PER_PAGE; i++)
        {
            if (passwordState->shown[i] != PASSWORD_SYMBOL_EMPTY)
            {
                passwordState->shown[i] = PASSWORD_SYMBOL_EMPTY;
                slWordsClearEntry(passwordState->tiles[i], GLYPH_SPRITE_BYTES);
            }
        }
        slSynch(1);
    }
}

// The block of a window's tilemap the two unused functions below fill: 16 by 8
// entries, and the second's tiles from TILE_GRID_FIRST_TILE on.
#define TILE_GRID_COLUMNS    16
#define TILE_GRID_ROWS       8
#define TILE_GRID_FIRST_TILE 32

// Unused: unpacks compressedTiles into a scratch buffer and fills the block at
// the window's top left corner, in VRAM and in the window state's copy, with
// the window's tiles row by row, a row the window's width apart. The unpacked
// tiles go nowhere.
UNUSED static void scClearFillTileGrid(WINDOW     *window,
                                       const void *compressedTiles)
{
    WIN_STATE *state = (WIN_STATE *)RamHeapSlots->windowState;
    Uint16    *shadow;
    Uint16    *vram;
    void      *decodedTiles;
    Sint32     row;
    Sint32     column;
    Sint32     corner;

    decodedTiles = slHeapAllocateEWRAM(768);
    slDecompressTaggedLZ(compressedTiles, decodedTiles);
    corner = window->y * BG_SCREEN_WIDTH + window->x;
    vram   = (Uint16 *)WINDOW_TILEMAP_VRAM + corner;
    shadow = &state->tilemap[0][corner];
    for (row = 0; row < TILE_GRID_ROWS; row++)
    {
        for (column = 0; column < TILE_GRID_COLUMNS; column++)
        {
            Sint16 tile = WINDOW_TILE(window->width * row + column);

            *vram++     = tile;
            *shadow++   = tile;
        }
        vram   += BG_SCREEN_WIDTH - TILE_GRID_COLUMNS;
        shadow += BG_SCREEN_WIDTH - TILE_GRID_COLUMNS;
    }
    slHeapRelease(decodedTiles);
}

// Unused: fills the block at the window's top left corner with the tiles from
// TILE_GRID_FIRST_TILE on, in order; the scratch buffer it takes goes unused.
UNUSED static void scClearFillTileGridInOrder(WINDOW *window)
{
    WIN_STATE *state = (WIN_STATE *)RamHeapSlots->windowState;
    Uint16    *shadow;
    Uint16    *vram;
    void      *buf;
    Sint32     row;
    Sint32     column;
    Sint32     corner;

    buf    = slHeapAllocateEWRAM(768);
    corner = window->y * BG_SCREEN_WIDTH + window->x;
    vram   = (Uint16 *)WINDOW_TILEMAP_VRAM + corner;
    shadow = &state->tilemap[0][corner];
    for (row = 0; row < TILE_GRID_ROWS; row++)
    {
        for (column = 0; column < TILE_GRID_COLUMNS; column++)
        {
            Sint16 tile = WINDOW_TILE(row * TILE_GRID_COLUMNS + column
                                      + TILE_GRID_FIRST_TILE);

            *vram++     = tile;
            *shadow++   = tile;
        }
        vram   += BG_SCREEN_WIDTH - TILE_GRID_COLUMNS;
        shadow += BG_SCREEN_WIDTH - TILE_GRID_COLUMNS;
    }
    slHeapRelease(buf);
}

static Sint32 ClearImportedMembers[];
static Uint16 ClearImportedKeyItems[];
static Uint16 ClearImportedStackItems[];

// Applies a decoded password of the given level (PASSWORD_LEVEL) to Isaac's
// party: the unpacking of The Broken Seal's scFileScreenPackPasswordData.
static void   scClearApplyImportedData(Sint32 level, Uint8 *in)
{
    Uint32 levelBits;
    Uint32 djinnBits;
    Uint8  flagBits;
    Uint8  keyItemBits;
    Uint32 packedStats[8];
    Sint32 i;
    Sint32 quantity;
    Sint32 n;
    Sint32 stackItem;
    Sint32 pos;
    Sint32 bit;

    // Bytes 0 to 6 hold the four levels, seven bits each, then the 28 Djinn, a
    // bit each, sharing byte 3.
    levelBits   = in[0] | in[1] << 8 | in[2] << 16 | (in[3] & 0xf0) << 20;
    djinnBits   = (in[3] & 0x0f) | in[4] << 4 | in[5] << 12 | in[6] << 20;
    flagBits    = in[PASSWORD_FLAGS_BYTE];
    keyItemBits = in[PASSWORD_KEY_ITEMS_BYTE];

    // Silver and Gold carry the stats rows. Each packs two party members in
    // PASSWORD_STATS_ROW_BYTES: each one's first word and the top 28 bits of
    // its second, whose low four bits are always 0.
    if (level != PASSWORD_LEVEL_BRONZE)
    {
        Sint32 statsOffset =
            PASSWORD_KEY_ITEMS_BYTE + (level != PASSWORD_LEVEL_GOLD);

        for (i = 0; i != 2; i++)
        {
            packedStats[i * 4] = in[statsOffset] << 24
                               | in[statsOffset + 1] << 16
                               | in[statsOffset + 2] << 8 | in[statsOffset + 3];
            packedStats[i * 4 + 1] =
                in[statsOffset + 4] << 24 | in[statsOffset + 5] << 16
                | in[statsOffset + 6] << 8 | in[statsOffset + 7];
            packedStats[i * 4 + 2] =
                in[statsOffset + 7] << 28 | in[statsOffset + 8] << 20
                | in[statsOffset + 9] << 12 | in[statsOffset + 10] << 4
                | in[statsOffset + 11] >> 4;
            packedStats[i * 4 + 3] =
                in[statsOffset + 11] << 28 | in[statsOffset + 12] << 20
                | in[statsOffset + 13] << 12 | in[statsOffset + 14] << 4;
            statsOffset += PASSWORD_STATS_ROW_BYTES;
        }
        for (i = 0; i != 4; i++)
        {
            BATTLE_BASE_STATS *stats =
                (BATTLE_BASE_STATS *)&gmUnitGet(ClearImportedMembers[i])
                    ->baseHp;
            Sint32 at = i * 8;

// The word of the packed stats at byte at.
#define WORD (*(Uint32 *)((Uint8 *)packedStats + at))
            stats->baseHp      = WORD >> PASSWORD_HP_SHIFT;
            stats->basePp      = WORD >> PASSWORD_PP_SHIFT & PASSWORD_PP_MASK;
            stats->baseAttack  = WORD & PASSWORD_STAT_MASK;
            at                += 4;
            stats->baseDefense =
                WORD >> PASSWORD_DEFENSE_SHIFT & PASSWORD_STAT_MASK;
            stats->baseAgility =
                WORD >> PASSWORD_AGILITY_SHIFT & PASSWORD_STAT_MASK;
            stats->baseLuck = WORD >> PASSWORD_LUCK_SHIFT & PASSWORD_LUCK_MASK;
#undef WORD
        }
    }

    for (i = 0; i != 6; i++)
    {
        if ((flagBits >> i) & 1)
            slGameFlagSet(ClearImportedFlags[i]);
        else
            slGameFlagClear(ClearImportedFlags[i]);
    }

    for (i = 0; i != 4; i++)
    {
        UNIT *unit             = gmUnitGet(ClearImportedMembers[i]);

        *(Uint8 *)&unit->level = levelBits >> (i * 7) & PASSWORD_LEVEL_MASK;
#if PASSWORD_LEVEL_SETS_EXPERIENCE
        unit->experience = gmUnitGetExperienceForLevel(i, unit->level);
#endif
    }

    gmDjinnGetRecoveryTable(0)->list.count = 0;
    for (i = 0; i != 4; i++)
    {
        UNIT *unit = gmUnitGet(ClearImportedMembers[i]);

        // DEAD: the three clears after the first; the ROM keeps the loop.
        for (n = 0; n != 4; n++)
            slWordsClearEntry(unit->djinnHeld, UNIT_DJINN_BYTES);
    }

    for (i = 0; i != ELEMENT_COUNT * TRANSFERRED_DJINN_PER_ELEMENT; i++)
    {
        Sint32 element = i / TRANSFERRED_DJINN_PER_ELEMENT;
        Sint32 number  = i % TRANSFERRED_DJINN_PER_ELEMENT;

        slGameFlagClear(FLAG_DJINNI(element * DJINN_PER_ELEMENT + number));
    }

    for (i = 0; i != ELEMENT_COUNT * TRANSFERRED_DJINN_PER_ELEMENT; i++)
    {
        if ((djinnBits >> i) & 1)
            gmDjinnGiveToParty(i / TRANSFERRED_DJINN_PER_ELEMENT,
                               i % TRANSFERRED_DJINN_PER_ELEMENT);
    }

    if (level != PASSWORD_LEVEL_GOLD)
    {
        gmUnitGet(ClearImportedMembers[0]);
        for (i = 0; i != 8; i++)
        {
            if ((keyItemBits >> i) & 1)
                gmPartyInventoryAdd(ClearImportedKeyItems[i]);
        }
    }

    if (level == PASSWORD_LEVEL_GOLD)
    {
        pos = PASSWORD_ITEMS_BYTE;
        bit = 0;
        for (i = 0; i != 4; i++)
        {
            UNIT *unit = gmUnitGet(ClearImportedMembers[i]);

            for (n = 0; n != INVENTORY_SLOTS; n++)
            {
                unit->inventory[n] =
                    (in[pos] << (bit + 1) | in[pos + 1] >> (7 - bit))
                    & INVENTORY_ITEM_ID_MASK;
                bit++;
                pos++;
                if (bit == 7)
                {
                    bit = 0;
                    pos++;
                }
            }
        }

        pos = PASSWORD_QUANTITIES_BYTE;
        bit = -1;
        for (i = 0; i != 4; i++)
        {
            UNIT *unit = gmUnitGet(ClearImportedMembers[i]);

            for (stackItem = 0; stackItem != PASSWORD_STACK_ITEMS; stackItem++)
            {
                quantity = 0;
                if (bit < 0)
                {
                    quantity = in[pos] << -bit & PASSWORD_QUANTITY_MASK;
                    pos++;
                    bit += 8;
                }
                quantity += in[pos] >> bit & PASSWORD_QUANTITY_MASK;
                bit      -= 5;
                if (bit == -5)
                {
                    pos++;
                    bit = 3;
                }
                quantity &= PASSWORD_QUANTITY_MASK;
                for (n = 0; n != INVENTORY_SLOTS; n++)
                {
                    if ((unit->inventory[n] & INVENTORY_ITEM_ID_MASK)
                        == ClearImportedStackItems[stackItem])
                        unit->inventory[n] |= quantity
                                           << INVENTORY_QUANTITY_SHIFT;
                }
            }
        }

        MainRoutineStateWork.coins = in[PASSWORD_COINS_BYTE] << 16
                                   | in[PASSWORD_COINS_BYTE + 1] << 8
                                   | in[PASSWORD_COINS_BYTE + 2];
    }

    for (i = 0; i != 4; i++)
    {
        gmUnitUpdateClass(ClearImportedMembers[i]);
        gmUnitCalculate(ClearImportedMembers[i]);
    }
}

static Uint16 ClearPasswordFlags[];
static Sint32 ClearPasswordMembers[];
static Uint16 ClearPasswordKeyItems[];
static Uint16 ClearPasswordStackItems[];

// Unused: packs Isaac's party for a password of the given level
// (PASSWORD_LEVEL) as The Broken Seal's scFileScreenPackPasswordData does, and
// returns the byte count.
UNUSED static Sint32
scClearPackPasswordData(Sint32 unused, Sint32 level, Uint8 *out)
{
    Sint32 length;
    Uint32 levelBits;
    Uint32 djinnBits;
    Uint8  keyItemBits;
    Uint8  flagBits;
    Uint32 packedStats[8];
    Sint32 i;
    Sint32 outputIndex;
    Sint32 bitOffset;
    Sint32 j;
    Sint32 k;
    Sint32 n;
    Sint32 m;

    length = PASSWORD_BRONZE_BYTES;
    switch (level)
    {
        case PASSWORD_LEVEL_GOLD:
            length = PASSWORD_GOLD_BYTES - PASSWORD_CRC_BYTES;
            break;
        case PASSWORD_LEVEL_SILVER:
            length = PASSWORD_SILVER_BYTES - PASSWORD_CRC_BYTES;
            break;
        case PASSWORD_LEVEL_BRONZE:
            length = PASSWORD_BRONZE_BYTES - PASSWORD_CRC_BYTES;
            break;
    }
    for (i = 0; i != length; i++)
        out[i] = 0;
    levelBits   = 0;
    djinnBits   = 0;
    keyItemBits = 0;
    flagBits    = 0;
    for (i = 0; i != 8; i++)
        packedStats[i] = 0;
    for (i = 0; i != 6; i++)
    {
        if (slGameFlagGet(ClearPasswordFlags[i]))
            flagBits |= 1 << i;
    }
    i           = 0;
    outputIndex = 4;
    for (; i != 4; i++)
    {
        UNIT              *unit = gmUnitGet(ClearPasswordMembers[i]);
        BATTLE_BASE_STATS *base = (BATTLE_BASE_STATS *)&unit->baseHp;
        Sint32             value;

        if (base->baseHp > UNIT_CHARACTER_HP_MAX)
            base->baseHp = UNIT_CHARACTER_HP_MAX;
        value = (Uint16)base->baseHp;
        if ((Sint16)value < 0)
            base->baseHp = 0;
        if (base->basePp > UNIT_CHARACTER_HP_MAX)
            base->basePp = UNIT_CHARACTER_HP_MAX;
        value = (Uint16)base->basePp;
        if ((Sint16)value < 0)
            base->basePp = 0;
        if (base->baseAttack > UNIT_STAT_MAX)
            base->baseAttack = UNIT_STAT_MAX;
        value = base->baseAttack;
        if (value < 0)
            value = 0;
        base->baseAttack = value;
        if (base->baseDefense > UNIT_STAT_MAX)
            base->baseDefense = UNIT_STAT_MAX;
        value = base->baseDefense;
        if (value < 0)
            value = 0;
        base->baseDefense = value;
        if (base->baseAgility > UNIT_STAT_MAX)
            base->baseAgility = UNIT_STAT_MAX;
        value = base->baseAgility;
        if (value < 0)
            value = 0;
        base->baseAgility = value;
        if (base->baseLuck > UNIT_LUCK_MAX)
            base->baseLuck = UNIT_LUCK_MAX;
        value = base->baseLuck;
        if (value < 0)
            value = 0;
        base->baseLuck     = value;
        packedStats[i * 2] = (Uint32)base->baseHp << PASSWORD_HP_SHIFT
                           | base->basePp << PASSWORD_PP_SHIFT
                           | base->baseAttack;
        *(Uint32 *)((Uint8 *)packedStats + outputIndex) =
            (Uint32)base->baseDefense << PASSWORD_DEFENSE_SHIFT
            | base->baseAgility << PASSWORD_AGILITY_SHIFT
            | base->baseLuck << PASSWORD_LUCK_SHIFT;
        if (unit->level > UNIT_LEVEL_MAX)
            unit->level = UNIT_LEVEL_MAX;
        value = unit->level;
        if (value == 0)
            unit->level = 1;
        levelBits |= unit->level << (i * 7);
        for (j = 0; j != 4; j++)
            djinnBits += unit->djinnHeld[j] << (j * 7);
        // Which of the eight Psynergy items (ClearPasswordKeyItems) any party
        // member carries.
        for (j = 0; j != INVENTORY_SLOTS; j++)
        {
            Sint32 item = unit->inventory[j] & INVENTORY_ITEM_ID_MASK;

            for (k = 0; k != 8; k++)
            {
                if (item == ClearPasswordKeyItems[k])
                    keyItemBits |= 1 << k;
            }
        }
        outputIndex += 8;
    }
    // The largest password also carries inventories, stack counts and coins.
    if (level == PASSWORD_LEVEL_GOLD)
    {
        outputIndex = PASSWORD_ITEMS_BYTE;
        bitOffset   = 0;
        for (i = 0; i != 4; i++)
        {
            UNIT *unit = gmUnitGet(ClearPasswordMembers[i]);

            for (n = 0; n != INVENTORY_SLOTS; n++)
            {
                Uint16 item       = unit->inventory[n] & INVENTORY_ITEM_ID_MASK;

                out[outputIndex] += item >> (bitOffset + 1);
                out[outputIndex + 1] += item << (7 - bitOffset);
                outputIndex++;
                bitOffset++;
                if (bitOffset == 7)
                {
                    bitOffset = 0;
                    outputIndex++;
                }
            }
        }
        outputIndex = PASSWORD_QUANTITIES_BYTE;
        bitOffset   = -1;
        for (i = 0; i != 4; i++)
        {
            UNIT *unit = gmUnitGet(ClearPasswordMembers[i]);

            for (m = 0; m != PASSWORD_STACK_ITEMS; m++)
            {
                Sint32 count = 0;
                Uint32 quantity;

                for (n = 0; n != INVENTORY_SLOTS; n++)
                {
                    if ((unit->inventory[n] & INVENTORY_ITEM_ID_MASK)
                        == ClearPasswordStackItems[m])
                        count = unit->inventory[n] >> INVENTORY_QUANTITY_SHIFT;
                }
                // DEAD: the five-bit count survives the round trip, but
                // the ROM keeps the shift into the high halfword before
                // the offset test and the shift back at each write.
                quantity = (Uint32)count << 16;
                if (bitOffset < 0)
                {
                    out[outputIndex] += (Sint32)(quantity >> 16) >> -bitOffset;
                    bitOffset        += 8;
                    outputIndex++;
                }
                out[outputIndex] += (quantity >> 16) << bitOffset;
                bitOffset        -= 5;
                if (bitOffset == -5)
                {
                    outputIndex++;
                    bitOffset = 3;
                }
            }
        }
        out[PASSWORD_COINS_BYTE]     = MainRoutineStateWork.coins >> 16;
        out[PASSWORD_COINS_BYTE + 1] = MainRoutineStateWork.coins >> 8;
        out[PASSWORD_COINS_BYTE + 2] = MainRoutineStateWork.coins;
    }
    // Silver and Gold carry the stats rows. Each packs two party members in
    // PASSWORD_STATS_ROW_BYTES: each one's first word and the top 28 bits of
    // its second, whose low four bits are always 0.
    if (level != PASSWORD_LEVEL_BRONZE)
    {
        Sint32 statsOffset =
            PASSWORD_KEY_ITEMS_BYTE + (level != PASSWORD_LEVEL_GOLD);

        for (i = 0; i != 2; i++)
        {
            out[statsOffset]       = packedStats[i * 4] >> 24;
            out[statsOffset + 1]   = packedStats[i * 4] >> 16;
            out[statsOffset + 2]   = packedStats[i * 4] >> 8;
            out[statsOffset + 3]   = packedStats[i * 4];
            out[statsOffset + 4]   = packedStats[i * 4 + 1] >> 24;
            out[statsOffset + 5]   = packedStats[i * 4 + 1] >> 16;
            out[statsOffset + 6]   = packedStats[i * 4 + 1] >> 8;
            out[statsOffset + 7]   = packedStats[i * 4 + 1];
            out[statsOffset + 7]  |= packedStats[i * 4 + 2] >> 28;
            out[statsOffset + 8]   = packedStats[i * 4 + 2] >> 20;
            out[statsOffset + 9]   = packedStats[i * 4 + 2] >> 12;
            out[statsOffset + 10]  = packedStats[i * 4 + 2] >> 4;
            out[statsOffset + 11]  = packedStats[i * 4 + 2] << 4;
            out[statsOffset + 11] |= packedStats[i * 4 + 3] >> 28;
            out[statsOffset + 12]  = packedStats[i * 4 + 3] >> 20;
            out[statsOffset + 13]  = packedStats[i * 4 + 3] >> 12;
            out[statsOffset + 14]  = packedStats[i * 4 + 3] >> 4;
            statsOffset           += PASSWORD_STATS_ROW_BYTES;
        }
    }
    out[0]                   = levelBits;
    out[1]                   = levelBits >> 8;
    out[2]                   = levelBits >> 16;
    out[3]                   = (levelBits >> 20 & 0xf0) | (djinnBits & 0x0f);
    out[4]                   = djinnBits >> 4;
    out[5]                   = djinnBits >> 12;
    out[6]                   = djinnBits >> 20;
    out[PASSWORD_FLAGS_BYTE] = flagBits;
    if (level != PASSWORD_LEVEL_GOLD)
        out[PASSWORD_KEY_ITEMS_BYTE] = keyItemBits;
    return length;
}

static Sint32 scClearDecodePassword(Uint8 *src, Sint32 length, Uint8 *dest)
{
    Uint8  saved[PASSWORD_GOLD_LENGTH];
    Sint32 i;
    Sint32 shift   = 2;
    Sint32 k       = 0;
    Sint32 written = 0;
    Sint32 size    = PASSWORD_BRONZE_BYTES;
    Uint8  last;
    Uint8  symbol;

    if (length != PASSWORD_BRONZE_LENGTH)
    {
        size = PASSWORD_SILVER_BYTES;
        if (length != PASSWORD_SILVER_LENGTH)
            size = PASSWORD_GOLD_BYTES;
    }
    for (i = 0; i != size; i++)
        dest[i] = 0;
    for (i = 0; i != length; i++)
    {
        saved[i] = src[i];
        src[i]   = (saved[i] - i) & PASSWORD_SYMBOL_MASK;
    }

    for (i = 0; i != length; i++, k++)
    {
        // Every tenth symbol is the checksum of the nine before it.
        if (i % PASSWORD_SYMBOLS_PER_ROW > 8)
            continue;
        symbol = src[k];
        if (shift < 0)
        {
            dest[written] += symbol >> -shift;
            written++;
            if (written == size)
                break;
            shift += 8;
        }
        dest[written] += symbol << shift;
        shift         -= 6;
        if (shift == -6)
        {
            shift = 2;
            written++;
            if (written == size)
                break;
        }
    }
    last = dest[written - 1];
    for (i = 0; i != written - 1; i++)
        dest[i] ^= last;
    for (i = 0; i != length; i++)
        src[i] = saved[i];
    return written;
}

// The password's checksum, as The Broken Seal's
// scFileScreenCalculatePasswordCrc16 makes it: over length bytes at p, shifted
// a bit at a time from PASSWORD_CRC_SEED, PASSWORD_CRC_POLYNOMIAL subtracted
// when the top bit falls out, and the result complemented. The password screen
// checks it against a decoded password's last PASSWORD_CRC_BYTES.
static Uint16 scClearCalculatePasswordCrc16(Uint32 length, Uint8 *p)
{
    Uint32 crc;
    Uint32 i;
    Uint32 j;

    crc = PASSWORD_CRC_SEED;
    i   = 0;
    if (length != 0)
    {
        do
        {
            crc ^= *p << 8;
            j    = 0;
            do
            {
                Uint32 high = crc & PASSWORD_CRC_TOP_BIT;
                Uint32 next = crc << 1;

                j++;
                crc = next - PASSWORD_CRC_POLYNOMIAL;
                if (high == 0)
                    crc = next;
            } while (j != 8);
            i++;
            p++;
        } while (i != length);
    }
    return ~crc;
}

// clang-format off
// The first secret code, as The Broken Seal's: Select three times. With it a new game names
// Jenna, Sheba and Piers as well as Felix (scInit).
static Uint16 ClearButtonCode[] = {
    KEY_SELECT, KEY_SELECT, KEY_SELECT, 0,
};

// The second, longer code. With it a new game also names Garet, Ivan and Mia.
static Uint16 ClearExtraButtonCode[] = {
    KEY_UP, KEY_DOWN, KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT, KEY_LEFT, KEY_RIGHT,
    KEY_UP, KEY_RIGHT, KEY_DOWN, KEY_LEFT, KEY_UP, KEY_SELECT, 0,
#if EXTRA_BUTTON_CODE_PADDING
    0,
#endif
};

// The caret's bob in pixels: scClearEnterPassword adds the step (FrameCount >> 1) & 7 to its x
// and the step five on to its y, so that it circles over the place being entered.
static Sint8 ClearCursorBob[] = {
    0, 1, 2, 3, 3, 2, 1, 0,
};

#if (LANGUAGE != LANGUAGE_JAPANESE)
// The password grid's four rows of symbols as DRAW_KEYS writes them, five to a group (the
// Japanese grid is kana, MsgFieldPasswordKana).
static Uint8 ClearFirstPasswordRow[] = "ABCDE FGHJK LMNPQ R";
static Uint8 ClearSecondPasswordRow[] = "STUVW XYZ23 45678 9";
static Uint8 ClearThirdPasswordRow[] = "abcde fghij kmnpq r";
static Uint8 ClearFourthPasswordRow[] = "stuvw xyz!? #&$%+ =";
#endif

// The six story flags of a password's PASSWORD_FLAGS_BYTE, by The Broken Seal's numbers, which
// gmDataTransferApply reads them by.
static Uint16 ClearImportedFlags[] = {
    FLAG_BROKEN_SEAL_DODONPA_LOCKED_UP,
    FLAG_BROKEN_SEAL_WON_COLOSSO,
    FLAG_BROKEN_SEAL_HSU_RESCUED_WITHOUT_PARTY,
    FLAG_BROKEN_SEAL_CROSSBONE_ISLE_DEADBEARD_DEFEATED,
    FLAG_BROKEN_SEAL_VISITED_SICK_DORA,
    FLAG_BROKEN_SEAL_VAULT_WARNED_OF_ESCAPED_THIEVES,
};
// clang-format on

#include "shared/scene_entrances_mapless.c"

Uint32 SceneExits[] = {
    SCENE_EXITS_END,
};

ACTOR_PLACE ActorPlacements[] = {
    {SCENE_TABLE_END},
};

CUE SceneCues[] = {
    {CUE_TABLE_END},
};

static Uint16 ClearBlendTick[] = {
    0,
};

static Sint16 ClearCodeUnlocked      = 0;

static Sint16 ClearExtraCodeUnlocked = 0;

static Sint16 ClearCodeProgress      = 0;

static Sint16 ClearExtraCodeProgress = 0;

static Sint16 ClearCodeHeld          = 0;

static Sint16 ClearExtraCodeHeld     = 0;

#undef YEAH_WIDTH
#undef COPY_SAVE_IMAGE
#undef BUP_IMAGE_BYTES
#undef KEEP_SAVE_IMAGE
#undef RESTORE_SAVE_IMAGE
#undef RETURN_TO_SAVED
#undef LOBBY_FROM_FILE_MENU
#undef TRANSFERRED_FLAGS
#undef TRANSFERRED_MAIN_ROUTINE_STATE
#undef TRANSFERRED_SAVE
#undef LINK_LANGUAGE_TAG
#undef RECEIVE_WINDOW_X
#undef RECEIVE_WINDOW_WIDTH
#undef STATUS_WINDOW_X
#undef STATUS_WINDOW_WIDTH
#undef SIDE_COLUMN
#undef SIDE_HIGHLIGHT_WIDTH
#undef CHECK_WINDOW_X
#undef CHECK_WINDOW_WIDTH
#undef CURSOR_ON_SIDE_COLUMN
#undef DRAW_KEYS
#undef TILE_GRID_COLUMNS
#undef TILE_GRID_ROWS
#undef TILE_GRID_FIRST_TILE
// The symbol each key of the password grid enters, a row of SIDE_COLUMN keys at
// a time, and 99 (PASSWORD_SYMBOL_EMPTY) on a key with none.
static const Uint8 ClearPasswordGrid[] = {
#if LANGUAGE == LANGUAGE_JAPANESE
    0,  1,  2,  3,  4,  20, 21, 22, 23, 24, 38, 39, 40, 41, 42, 56,
    99, 99, 57, 58, 5,  6,  7,  8,  9,  25, 26, 27, 28, 29, 43, 99,
    45, 99, 44, 59, 60, 61, 62, 63, 10, 11, 12, 13, 14, 30, 31, 32,
    33, 34, 46, 47, 48, 49, 50, 99, 99, 99, 99, 99, 15, 16, 17, 18,
    19, 35, 99, 36, 99, 37, 51, 52, 53, 54, 55, 99, 99, 99, 99, 99,
#else
    0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15,
    16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31,
    32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
    48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63,
#endif
};

// The four whose data a Broken Seal password brings in, in its order.
// clang-format off
static LATE_DATA Sint32 ClearImportedMembers[] = {
    ISAAC, GARET, IVAN, MIA,
};

// The key items a Broken Seal password gives Isaac's party, in its order.
static LATE_DATA Uint16 ClearImportedKeyItems[] = {
    ITEM_ORB_OF_FORCE, ITEM_DOUSE_DROP, ITEM_FROST_JEWEL, ITEM_LIFTING_GEM,
    ITEM_HALT_GEM, ITEM_CLOAK_BALL, ITEM_CARRY_STONE, ITEM_CATCH_BEADS,
};

// The items a Broken Seal password gives a count of, in its order.
static LATE_DATA Uint16 ClearImportedStackItems[] = {
    ITEM_HERB, ITEM_NUT, ITEM_VIAL, ITEM_POTION, ITEM_PSY_CRYSTAL,
    ITEM_ANTIDOTE, ITEM_ELIXIR, ITEM_WATER_OF_LIFE, ITEM_POWER_BREAD,
    ITEM_COOKIE, ITEM_APPLE, ITEM_HARD_NUT, ITEM_MINT, ITEM_LUCKY_PEPPER,
    ITEM_SMOKE_BOMB, ITEM_SLEEP_BOMB, ITEM_GAME_TICKET, ITEM_LUCKY_MEDAL,
    ITEM_SACRED_FEATHER, ITEM_OIL_DROP, ITEM_WEASELS_CLAW, ITEM_BRAMBLE_SEED,
    ITEM_CRYSTAL_POWDER, ITEM_NONE,
};

// The unused scClearPackPasswordData's copy of ClearImportedMembers.
static LATE_DATA Sint32 ClearPasswordMembers[] = {
    ISAAC, GARET, IVAN, MIA,
};

// Its copy of ClearImportedFlags.
static LATE_DATA Uint16 ClearPasswordFlags[] = {
    FLAG_BROKEN_SEAL_DODONPA_LOCKED_UP,
    FLAG_BROKEN_SEAL_WON_COLOSSO,
    FLAG_BROKEN_SEAL_HSU_RESCUED_WITHOUT_PARTY,
    FLAG_BROKEN_SEAL_CROSSBONE_ISLE_DEADBEARD_DEFEATED,
    FLAG_BROKEN_SEAL_VISITED_SICK_DORA,
    FLAG_BROKEN_SEAL_VAULT_WARNED_OF_ESCAPED_THIEVES,
};

// Its copy of ClearImportedKeyItems.
static LATE_DATA Uint16 ClearPasswordKeyItems[] = {
    ITEM_ORB_OF_FORCE, ITEM_DOUSE_DROP, ITEM_FROST_JEWEL, ITEM_LIFTING_GEM,
    ITEM_HALT_GEM, ITEM_CLOAK_BALL, ITEM_CARRY_STONE, ITEM_CATCH_BEADS,
};

// Its copy of ClearImportedStackItems, without the end mark.
static LATE_DATA Uint16 ClearPasswordStackItems[] = {
    ITEM_HERB, ITEM_NUT, ITEM_VIAL, ITEM_POTION, ITEM_PSY_CRYSTAL,
    ITEM_ANTIDOTE, ITEM_ELIXIR, ITEM_WATER_OF_LIFE, ITEM_POWER_BREAD,
    ITEM_COOKIE, ITEM_APPLE, ITEM_HARD_NUT, ITEM_MINT, ITEM_LUCKY_PEPPER,
    ITEM_SMOKE_BOMB, ITEM_SLEEP_BOMB, ITEM_GAME_TICKET, ITEM_LUCKY_MEDAL,
    ITEM_SACRED_FEATHER, ITEM_OIL_DROP, ITEM_WEASELS_CLAW, ITEM_BRAMBLE_SEED,
    ITEM_CRYSTAL_POWDER,
};
// clang-format on
