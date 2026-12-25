#include "global.h"
#include "stone_case.h"
#include "bg.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "item.h"
#include "item_menu.h"
#include "list_menu.h"
#include "mail.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "palette.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "scanline_effect.h"
#include "sound.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/battle.h"
#include "constants/party_menu.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Item tables in bit order, generated from src/data/items.h by
// generate_stone_case_tables.py (kept with the implementation prep notes).
#include "stone_case_tables.inc.h"

// ---------------------------------------------------------------------------
// Ownership bits (stored at the end of SaveBlock2)
// ---------------------------------------------------------------------------

static const enum Item *StoneCase_GetTable(u8 caseKind, u16 *countOut)
{
    if (caseKind == STONE_CASE_MEGA)
    {
        *countOut = ARRAY_COUNT(sStoneCaseMegaStones);
        return sStoneCaseMegaStones;
    }
    *countOut = ARRAY_COUNT(sStoneCaseZCrystals);
    return sStoneCaseZCrystals;
}

static u8 *StoneCase_GetFlags(u8 caseKind)
{
    if (caseKind == STONE_CASE_MEGA)
        return gSaveBlock2Ptr->stoneCaseFlags;
    return gSaveBlock2Ptr->crystalCaseFlags;
}

// "Found" bits: set the first time a kind is obtained and never cleared, so
// the found count on the case screen does not drop when a stone is taken
// out of the case and given to a Pokemon.
static u8 *StoneCase_GetFoundFlags(u8 caseKind)
{
    if (caseKind == STONE_CASE_MEGA)
        return gSaveBlock2Ptr->stoneCaseFoundFlags;
    return gSaveBlock2Ptr->crystalCaseFoundFlags;
}

static void StoneCase_SetFound(enum Item item);
static bool32 StoneCase_HasFoundItem(u8 caseKind, s32 index);
static u16 StoneCase_GetFoundCount(u8 caseKind);

static s32 StoneCase_FindIndex(u8 caseKind, enum Item item)
{
    u16 count, i;
    const enum Item *table = StoneCase_GetTable(caseKind, &count);

    for (i = 0; i < count; i++)
    {
        if (table[i] == item)
            return i;
    }
    return -1;
}

bool32 StoneCase_IsCaseItem(enum Item item, u8 *caseKindOut)
{
    switch (gItemsInfo[item].sortType)
    {
    case ITEM_TYPE_MEGA_STONE:
        *caseKindOut = STONE_CASE_MEGA;
        return TRUE;
    case ITEM_TYPE_Z_CRYSTAL:
        *caseKindOut = STONE_CASE_CRYSTAL;
        return TRUE;
    default:
        return FALSE;
    }
}

bool32 StoneCase_CaseOwned(u8 caseKind)
{
    enum Item caseItem = (caseKind == STONE_CASE_MEGA) ? ITEM_BERRY_POUCH : ITEM_TM_CASE;
    return CheckBagHasItem(caseItem, 1);
}

bool32 StoneCase_OwnsItem(enum Item item)
{
    u8 caseKind;
    s32 index;

    if (!StoneCase_IsCaseItem(item, &caseKind))
        return FALSE;
    index = StoneCase_FindIndex(caseKind, item);
    if (index < 0)
        return FALSE;
    return (StoneCase_GetFlags(caseKind)[index / 8] >> (index % 8)) & 1;
}

void StoneCase_SetOwned(enum Item item, bool32 owned)
{
    u8 caseKind;
    s32 index;
    u8 *flags;

    if (!StoneCase_IsCaseItem(item, &caseKind))
        return;
    index = StoneCase_FindIndex(caseKind, item);
    if (index < 0)
        return;
    flags = StoneCase_GetFlags(caseKind);
    if (owned)
    {
        flags[index / 8] |= (1 << (index % 8));
        StoneCase_SetFound(item);
    }
    else
        flags[index / 8] &= ~(1 << (index % 8));
}

static void StoneCase_SetFound(enum Item item)
{
    u8 caseKind;
    s32 index;

    if (!StoneCase_IsCaseItem(item, &caseKind))
        return;
    index = StoneCase_FindIndex(caseKind, item);
    if (index < 0)
        return;
    StoneCase_GetFoundFlags(caseKind)[index / 8] |= (1 << (index % 8));
}

static bool32 StoneCase_HasFoundItem(u8 caseKind, s32 index)
{
    return (StoneCase_GetFoundFlags(caseKind)[index / 8] >> (index % 8)) & 1;
}

static u16 StoneCase_GetFoundCount(u8 caseKind)
{
    u16 count, i, found = 0;

    StoneCase_GetTable(caseKind, &count);
    for (i = 0; i < count; i++)
    {
        if (StoneCase_HasFoundItem(caseKind, i))
            found++;
    }
    return found;
}

// Self-heal for saves from before the found bits existed: mark every kind
// that currently exists anywhere (in its case, the bag, PC item storage, or
// held by a party / boxed Pokemon) as found.
static void StoneCase_RefreshFoundFlags(void)
{
    u8 caseKind, slot, box, pos;
    u16 count, i;
    const enum Item *table;

    for (slot = 0; slot < PARTY_SIZE; slot++)
        StoneCase_SetFound((enum Item)GetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_HELD_ITEM));
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
        {
            struct BoxPokemon *boxMon = &gPokemonStoragePtr->boxes[box][pos];

            if (GetBoxMonData(boxMon, MON_DATA_SPECIES) != SPECIES_NONE)
                StoneCase_SetFound((enum Item)GetBoxMonData(boxMon, MON_DATA_HELD_ITEM));
        }
    }
    for (caseKind = 0; caseKind < 2; caseKind++)
    {
        table = StoneCase_GetTable(caseKind, &count);
        for (i = 0; i < count; i++)
        {
            if (StoneCase_OwnsItem(table[i])
                || CheckBagHasItem(table[i], 1)
                || CheckPCHasItem(table[i], 1))
                StoneCase_SetFound(table[i]);
        }
    }
}

// Called from AddBagItem: if the matching case is owned and this kind is not
// in the case yet, store one copy in the case instead of the bag.
bool32 StoneCase_TryDeposit(enum Item item)
{
    u8 caseKind;

    if (!StoneCase_IsCaseItem(item, &caseKind))
        return FALSE;
    if (!StoneCase_CaseOwned(caseKind))
        return FALSE;
    if (StoneCase_OwnsItem(item))
        return FALSE;
    StoneCase_SetOwned(item, TRUE);
    return TRUE;
}

// Moves one copy of every not-yet-collected stone from the bag / PC item
// storage into its case. Only kinds whose case the player owns are collected.
void StoneCase_CollectFromInventories(void)
{
    u8 caseKind;

    StoneCase_RefreshFoundFlags();

    for (caseKind = 0; caseKind < 2; caseKind++)
    {
        u16 count, i;
        const enum Item *table;

        if (!StoneCase_CaseOwned(caseKind))
            continue;
        table = StoneCase_GetTable(caseKind, &count);
        for (i = 0; i < count; i++)
        {
            enum Item item = table[i];

            if (StoneCase_OwnsItem(item))
                continue;
            if (CheckBagHasItem(item, 1))
            {
                StoneCase_SetOwned(item, TRUE);
                RemoveBagItem(item, 1);
            }
            else if (CheckPCHasItem(item, 1))
            {
                u16 slot;

                StoneCase_SetOwned(item, TRUE);
                for (slot = 0; slot < PC_ITEMS_COUNT; slot++)
                {
                    if (gSaveBlock1Ptr->pcItems[slot].itemId == item)
                    {
                        RemovePCItem(slot, 1);
                        break;
                    }
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------
// Case screen
// ---------------------------------------------------------------------------

enum
{
    WIN_HEADER,
    WIN_MSG,
    WIN_LIST,
};

enum
{
    SC_MSG_NONE,
    SC_MSG_GAVE,
    SC_MSG_SWAPPED,
    SC_MSG_CANT_FULL,
    SC_MSG_CANT_MAIL,
};

struct StoneCaseState
{
    MainCallback savedCallback;
    u8 caseKind;
    u8 setupPhase;
    u8 listMenuTaskId;
    u8 pendingMsg;
    bool8 needSwapConfirm;
    u16 scroll;
    u16 row;
    u16 ownedCount;
    enum Item chosenItem;
    enum Item heldItem;
    u8 chosenSlot;
    struct ListMenuItem *listItems;
    u8 *bg1TilemapBuffer;
};

static struct StoneCaseState *sState = NULL;
static struct ListMenuTemplate sListMenuTemplate = {0};

// Background graphics are shared with the quest menu (same menu backdrop).
static const u32 sCaseBgTiles[] = INCBIN_U32("graphics/quest_menu/menu.4bpp.lz");
static const u32 sCaseBgPals[] = INCBIN_U32("graphics/quest_menu/menu.gbapal");
static const u32 sCaseBgTilemap[] = INCBIN_U32("graphics/quest_menu/menu.bin.lz");

static const struct BgTemplate sBgTemplates[2] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .priority = 1
    },
    {
        .bg = 1,
        .charBaseIndex = 3,
        .mapBaseIndex = 30,
        .priority = 2
    }
};

static const struct WindowTemplate sWindowTemplates[] =
{
    {
        // Header: case name
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 2,
        .paletteNum = 15,
        .baseBlock = 1
    },
    {
        // Message line(s) at the bottom
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 15,
        .width = 30,
        .height = 5,
        .paletteNum = 15,
        .baseBlock = 61
    },
    {
        // Item list
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 2,
        .width = 30,
        .height = 13,
        .paletteNum = 15,
        .baseBlock = 580
    },
    DUMMY_WIN_TEMPLATE
};

static const u8 sHeaderColors[3] =
{
    TEXT_COLOR_TRANSPARENT,
    TEXT_COLOR_DARK_GRAY,
    TEXT_COLOR_TRANSPARENT
};

static const u8 sMsgColors[3] =
{
    TEXT_COLOR_TRANSPARENT,
    TEXT_COLOR_WHITE,
    TEXT_COLOR_TRANSPARENT
};

static const u8 sText_Cancel[] = _("{JPN}やめる");
static const u8 sText_Empty[] = _("{JPN}何も 入っていない");
static const u8 sText_Gave[] = _("{JPN}{STR_VAR_1}に {STR_VAR_2}を\n持たせた");
static const u8 sText_Swapped[] = _("{JPN}{STR_VAR_1}に {STR_VAR_2}を 持たせて\n{STR_VAR_3}を 受け取った");
static const u8 sText_SwapPrompt[] = _("{JPN}{STR_VAR_1}は {STR_VAR_2}を\n持っている 交換しますか?");
static const u8 sText_CantFull[] = _("{JPN}バッグも パソコンも いっぱいで\n交換できない");
static const u8 sText_CantMail[] = _("{JPN}メールは 交換できない");

static void CB2_StoneCaseSetup(void);
static void StoneCase_MainCB(void);
static void StoneCase_VBlankCB(void);
static void Task_StoneCaseListInput(u8 taskId);
static void Task_StoneCaseConfirmInput(u8 taskId);
static void Task_StoneCasePartyWait(u8 taskId);
static void Task_StoneCaseReopenWait(u8 taskId);
static void Task_StoneCaseExitWait(u8 taskId);
static void StoneCase_ReturnFromPartyMenu(void);
static void StoneCase_PrintHeader(void);
static void StoneCase_PrintMsgText(const u8 *text);
static void StoneCase_PrintPendingMsg(void);
static void StoneCase_PrintSwapPrompt(void);
static void StoneCase_BuildListAndMenu(void);
static void StoneCase_DoGive(void);
static bool32 StoneCase_RouteHeldItem(void);

static enum Item StoneCase_GetCaseItem(u8 caseKind)
{
    return (caseKind == STONE_CASE_MEGA) ? ITEM_BERRY_POUCH : ITEM_TM_CASE;
}

static void StoneCase_BufferMonNickname(u8 slot)
{
    u8 nickname[16];

    GetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_NICKNAME, nickname);
    StringCopy(gStringVar1, nickname);
}

void UseStoneCase(u8 caseKind, MainCallback savedCallback)
{
    sState = AllocZeroed(sizeof(struct StoneCaseState));
    if (sState == NULL)
    {
        SetMainCallback2(savedCallback);
        return;
    }
    sState->savedCallback = savedCallback;
    sState->caseKind = caseKind;
    sState->listMenuTaskId = 0xFF;
    StoneCase_CollectFromInventories();
    SetMainCallback2(CB2_StoneCaseSetup);
}

void CB2_OpenStoneCase(void)
{
    UseStoneCase(STONE_CASE_MEGA, CB2_ReturnToBagMenuPocket);
}

void CB2_OpenCrystalCase(void)
{
    UseStoneCase(STONE_CASE_CRYSTAL, CB2_ReturnToBagMenuPocket);
}

static void StoneCase_BailOut(void)
{
    MainCallback savedCallback = sState->savedCallback;

    if (sState->bg1TilemapBuffer != NULL)
        Free(sState->bg1TilemapBuffer);
    if (sState->listItems != NULL)
        Free(sState->listItems);
    Free(sState);
    sState = NULL;
    SetMainCallback2(savedCallback);
}

static void CB2_StoneCaseSetup(void)
{
    switch (sState->setupPhase)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        ClearScheduledBgCopiesToVram();
        ScanlineEffect_Stop();
        FreeAllSpritePalettes();
        ResetPaletteFade();
        ResetSpriteData();
        ResetTasks();
        sState->setupPhase++;
        break;
    case 1:
        sState->bg1TilemapBuffer = Alloc(BG_SCREEN_SIZE);
        if (sState->bg1TilemapBuffer == NULL)
        {
            StoneCase_BailOut();
            return;
        }
        memset(sState->bg1TilemapBuffer, 0, BG_SCREEN_SIZE);
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, NELEMS(sBgTemplates));
        SetGpuReg(REG_OFFSET_BG0HOFS, 0);
        SetGpuReg(REG_OFFSET_BG0VOFS, 0);
        SetGpuReg(REG_OFFSET_BG1HOFS, 0);
        SetGpuReg(REG_OFFSET_BG1VOFS, 0);
        SetBgTilemapBuffer(1, sState->bg1TilemapBuffer);
        ScheduleBgCopyTilemapToVram(1);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        ShowBg(0);
        ShowBg(1);
        sState->setupPhase++;
        break;
    case 2:
        ResetTempTileDataBuffers();
        DecompressAndCopyTileDataToVram(1, sCaseBgTiles, 0, 0, 0);
        sState->setupPhase++;
        break;
    case 3:
        if (FreeTempTileDataBuffersIfPossible() != TRUE)
        {
            DecompressDataWithHeaderWram(sCaseBgTilemap, sState->bg1TilemapBuffer);
            sState->setupPhase++;
        }
        break;
    case 4:
        LoadPalette(sCaseBgPals, BG_PLTT_ID(0), 0x20);
        sState->setupPhase++;
        break;
    case 5:
        InitWindows(sWindowTemplates);
        DeactivateAllTextPrinters();
        StoneCase_PrintHeader();
        StoneCase_BuildListAndMenu();
        if (sState->needSwapConfirm)
        {
            StoneCase_PrintSwapPrompt();
            LoadMessageBoxAndBorderGfx();
            DisplayYesNoMenuWithDefault(0);
            CreateTask(Task_StoneCaseConfirmInput, 0);
        }
        else
        {
            if (sState->pendingMsg != SC_MSG_NONE)
                StoneCase_PrintPendingMsg();
            else if (sState->ownedCount == 0)
                StoneCase_PrintMsgText(sText_Empty);
            CreateTask(Task_StoneCaseListInput, 0);
        }
        sState->setupPhase++;
        break;
    case 6:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        sState->setupPhase++;
        break;
    default:
        SetVBlankCallback(StoneCase_VBlankCB);
        SetMainCallback2(StoneCase_MainCB);
        break;
    }
}

static void StoneCase_MainCB(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void StoneCase_VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static const u8 sText_FoundCount[] = _("{JPN}{STR_VAR_1}/{STR_VAR_2}");

static void StoneCase_PrintHeader(void)
{
    u16 total;
    s32 countX;

    FillWindowPixelBuffer(WIN_HEADER, PIXEL_FILL(0));
    AddTextPrinterParameterized4(WIN_HEADER, FONT_NORMAL, 12, 2, 0, 0, sHeaderColors, TEXT_SKIP_DRAW, GetItemName(StoneCase_GetCaseItem(sState->caseKind)));
    StoneCase_GetTable(sState->caseKind, &total);
    ConvertIntToDecimalStringN(gStringVar1, StoneCase_GetFoundCount(sState->caseKind), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, total, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringExpandPlaceholders(gStringVar4, sText_FoundCount);
    countX = 228 - GetStringWidth(FONT_NORMAL, gStringVar4, 0);
    AddTextPrinterParameterized4(WIN_HEADER, FONT_NORMAL, countX, 2, 0, 0, sHeaderColors, TEXT_SKIP_DRAW, gStringVar4);
    PutWindowTilemap(WIN_HEADER);
    CopyWindowToVram(WIN_HEADER, COPYWIN_FULL);
}

static void StoneCase_PrintMsgText(const u8 *text)
{
    FillWindowPixelBuffer(WIN_MSG, PIXEL_FILL(0));
    AddTextPrinterParameterized4(WIN_MSG, FONT_NORMAL, 8, 2, 0, 0, sMsgColors, TEXT_SKIP_DRAW, text);
    PutWindowTilemap(WIN_MSG);
    CopyWindowToVram(WIN_MSG, COPYWIN_FULL);
}

static void StoneCase_PrintPendingMsg(void)
{
    switch (sState->pendingMsg)
    {
    case SC_MSG_GAVE:
        StoneCase_BufferMonNickname(sState->chosenSlot);
        StringCopy(gStringVar2, GetItemName(sState->chosenItem));
        StringExpandPlaceholders(gStringVar4, sText_Gave);
        StoneCase_PrintMsgText(gStringVar4);
        break;
    case SC_MSG_SWAPPED:
        StoneCase_BufferMonNickname(sState->chosenSlot);
        StringCopy(gStringVar2, GetItemName(sState->chosenItem));
        StringCopy(gStringVar3, GetItemName(sState->heldItem));
        StringExpandPlaceholders(gStringVar4, sText_Swapped);
        StoneCase_PrintMsgText(gStringVar4);
        break;
    case SC_MSG_CANT_FULL:
        StoneCase_PrintMsgText(sText_CantFull);
        break;
    case SC_MSG_CANT_MAIL:
        StoneCase_PrintMsgText(sText_CantMail);
        break;
    }
}

static void StoneCase_PrintSwapPrompt(void)
{
    StoneCase_BufferMonNickname(sState->chosenSlot);
    StringCopy(gStringVar2, GetItemName(sState->heldItem));
    StringExpandPlaceholders(gStringVar4, sText_SwapPrompt);
    StoneCase_PrintMsgText(gStringVar4);
}

static void StoneCase_BuildListAndMenu(void)
{
    u16 count, i, n;
    const enum Item *table = StoneCase_GetTable(sState->caseKind, &count);

    if (sState->listItems != NULL)
    {
        Free(sState->listItems);
        sState->listItems = NULL;
    }
    sState->listItems = Alloc((count + 1) * sizeof(struct ListMenuItem));
    n = 0;
    for (i = 0; i < count; i++)
    {
        if (StoneCase_OwnsItem(table[i]))
        {
            sState->listItems[n].name = GetItemName(table[i]);
            sState->listItems[n].id = table[i];
            n++;
        }
    }
    sState->listItems[n].name = sText_Cancel;
    sState->listItems[n].id = LIST_CANCEL;
    sState->ownedCount = n;

    sListMenuTemplate.items = sState->listItems;
    sListMenuTemplate.moveCursorFunc = NULL;
    sListMenuTemplate.itemPrintFunc = NULL;
    sListMenuTemplate.totalItems = n + 1;
    sListMenuTemplate.maxShowed = (n + 1 < 4) ? n + 1 : 4;
    sListMenuTemplate.windowId = WIN_LIST;
    sListMenuTemplate.header_X = 0;
    sListMenuTemplate.item_X = 23;
    sListMenuTemplate.cursor_X = 15;
    sListMenuTemplate.upText_Y = 2;
    sListMenuTemplate.cursorPal = 2;
    sListMenuTemplate.fillValue = 0;
    sListMenuTemplate.cursorShadowPal = 3;
    sListMenuTemplate.lettersSpacing = 0;
    sListMenuTemplate.itemVerticalPadding = 0;
    sListMenuTemplate.scrollMultiple = LIST_MULTIPLE_SCROLL_DPAD;
    sListMenuTemplate.fontId = FONT_NORMAL;
    sListMenuTemplate.cursorKind = 0;
    sState->listMenuTaskId = ListMenuInit(&sListMenuTemplate, sState->scroll, sState->row);
    PutWindowTilemap(WIN_LIST);
    CopyWindowToVram(WIN_LIST, COPYWIN_FULL);
}

static void Task_StoneCaseListInput(u8 taskId)
{
    s32 input;

    if (gPaletteFade.active)
        return;

    if (sState->pendingMsg != SC_MSG_NONE)
    {
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            FillWindowPixelBuffer(WIN_MSG, PIXEL_FILL(0));
            PutWindowTilemap(WIN_MSG);
            CopyWindowToVram(WIN_MSG, COPYWIN_FULL);
            sState->pendingMsg = SC_MSG_NONE;
        }
        return;
    }

    input = ListMenu_ProcessInput(sState->listMenuTaskId);
    if (input == LIST_NOTHING_CHOSEN)
        return;

    ListMenuGetScrollAndRow(sState->listMenuTaskId, &sState->scroll, &sState->row);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    if (input == LIST_CANCEL)
    {
        gTasks[taskId].func = Task_StoneCaseExitWait;
    }
    else
    {
        sState->chosenItem = (enum Item)input;
        gTasks[taskId].func = Task_StoneCasePartyWait;
    }
}

static void Task_StoneCasePartyWait(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyListMenuTask(sState->listMenuTaskId, NULL, NULL);
        sState->listMenuTaskId = 0xFF;
        FreeAllWindowBuffers();
        ChooseMonToGiveItemFromCase(StoneCase_ReturnFromPartyMenu);
        DestroyTask(taskId);
    }
}

static void StoneCase_ReturnFromPartyMenu(void)
{
    u8 slot = GetCursorSelectionMonId();

    sState->needSwapConfirm = FALSE;
    if (slot < PARTY_SIZE)
    {
        enum Item held = GetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_HELD_ITEM);

        sState->chosenSlot = slot;
        if (held == ITEM_NONE)
        {
            StoneCase_DoGive();
            sState->pendingMsg = SC_MSG_GAVE;
            sState->scroll = 0;
            sState->row = 0;
        }
        else if (ItemIsMail(held))
        {
            sState->pendingMsg = SC_MSG_CANT_MAIL;
        }
        else
        {
            sState->heldItem = held;
            sState->needSwapConfirm = TRUE;
        }
    }
    sState->setupPhase = 0;
    SetMainCallback2(CB2_StoneCaseSetup);
}

static void Task_StoneCaseConfirmInput(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0: // Yes, swap items
        EraseYesNoWindow();
        if (StoneCase_RouteHeldItem())
        {
            StoneCase_DoGive();
            sState->pendingMsg = SC_MSG_SWAPPED;
            sState->scroll = 0;
            sState->row = 0;
        }
        else
        {
            sState->pendingMsg = SC_MSG_CANT_FULL;
        }
        sState->needSwapConfirm = FALSE;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_StoneCaseReopenWait;
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        [[fallthrough]];
    case 1: // No
        EraseYesNoWindow();
        sState->needSwapConfirm = FALSE;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_StoneCaseReopenWait;
        break;
    }
}

static void Task_StoneCaseReopenWait(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (sState->listMenuTaskId != 0xFF)
        {
            DestroyListMenuTask(sState->listMenuTaskId, NULL, NULL);
            sState->listMenuTaskId = 0xFF;
        }
        FreeAllWindowBuffers();
        if (sState->bg1TilemapBuffer != NULL)
        {
            Free(sState->bg1TilemapBuffer);
            sState->bg1TilemapBuffer = NULL;
        }
        sState->setupPhase = 0;
        SetMainCallback2(CB2_StoneCaseSetup);
        DestroyTask(taskId);
    }
}

static void Task_StoneCaseExitWait(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyListMenuTask(sState->listMenuTaskId, NULL, NULL);
        FreeAllWindowBuffers();
        StoneCase_BailOut();
        DestroyTask(taskId);
    }
}

static void StoneCase_DoGive(void)
{
    u8 itemBytes[2];

    itemBytes[0] = sState->chosenItem;
    itemBytes[1] = sState->chosenItem >> 8;
    SetMonData(&gParties[B_TRAINER_PLAYER][sState->chosenSlot], MON_DATA_HELD_ITEM, itemBytes);
    StoneCase_SetOwned(sState->chosenItem, FALSE);
}

// Sends the item the chosen Pokemon was holding to its storage: its case if
// it is a case item with room, otherwise the bag, otherwise the PC.
static bool32 StoneCase_RouteHeldItem(void)
{
    enum Item item = sState->heldItem;
    u8 caseKind;

    if (StoneCase_IsCaseItem(item, &caseKind)
        && StoneCase_CaseOwned(caseKind)
        && !StoneCase_OwnsItem(item))
    {
        StoneCase_SetOwned(item, TRUE);
        return TRUE;
    }
    if (AddBagItem(item, 1))
        return TRUE;
    if (AddPCItem(item, 1))
        return TRUE;
    return FALSE;
}
