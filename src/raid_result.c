#include "global.h"
#include "raid_den.h"
#include "bg.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "item.h"
#include "list_menu.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "scanline_effect.h"
#include "sound.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Solo raid result screen (screen B of the decided mock): shown after a win,
// whether the boss was caught or not. Left: boss name, star rating and the
// capture outcome. Right: the reward list (4 rows visible, scrollable).
// There is no result screen on a loss. Opened from the den script via the
// OpenRaidResultScreen special (waitstate) after PrepareRaidResult has
// rolled and granted the rewards. Backdrop graphics are shared with the
// quest menu for now.

enum
{
    WIN_HEADER,
    WIN_INFO,
    WIN_LIST,
    WIN_FOOTER,
};

struct RaidResultState
{
    u8 setupPhase;
    u8 star;
    bool8 caught;
    u8 rewardCount;
    u8 listMenuTaskId;
    enum Species species;
    struct RaidRewardEntry rewards[MAX_RAID_REWARDS];
    u8 rewardText[MAX_RAID_REWARDS][40];
    struct ListMenuItem *listItems;
    u8 *bg1TilemapBuffer;
};

static struct RaidResultState *sState = NULL;
static struct ListMenuTemplate sListMenuTemplate = {0};

static const u32 sBgTiles[] = INCBIN_U32("graphics/quest_menu/menu.4bpp.lz");
static const u32 sBgPals[] = INCBIN_U32("graphics/quest_menu/menu.gbapal");
static const u32 sBgTilemap[] = INCBIN_U32("graphics/quest_menu/menu.bin.lz");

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
        // Header
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 2,
        .paletteNum = 15,
        .baseBlock = 1
    },
    {
        // Boss / capture info, left
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 2,
        .width = 14,
        .height = 9,
        .paletteNum = 15,
        .baseBlock = 61
    },
    {
        // Reward list, right
        .bg = 0,
        .tilemapLeft = 15,
        .tilemapTop = 2,
        .width = 15,
        .height = 9,
        .paletteNum = 15,
        .baseBlock = 187
    },
    {
        // Footer: controls
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 15,
        .width = 30,
        .height = 5,
        .paletteNum = 15,
        .baseBlock = 322
    },
    DUMMY_WIN_TEMPLATE
};

static const u8 sTextColors[3] =
{
    TEXT_COLOR_TRANSPARENT,
    TEXT_COLOR_DARK_GRAY,
    TEXT_COLOR_TRANSPARENT
};

static const u8 sFooterColors[3] =
{
    TEXT_COLOR_TRANSPARENT,
    TEXT_COLOR_WHITE,
    TEXT_COLOR_TRANSPARENT
};

// The JP font has no star glyph, so the rating is shown as a number for now.
static const u8 sText_StarLine[] = _("{JPN}ほし {STR_VAR_1}");

static const u8 sText_Header[] = _("{JPN}レイドバトル クリア！");
static const u8 sText_Caught[] = _("{JPN}つかまえた！");
static const u8 sText_NotCaught[] = _("{JPN}つかまえなかった");
static const u8 sText_NoRewards[] = _("{JPN}ほうしゅうは なかった");
static const u8 sText_Times[] = _("{JPN} ×");
static const u8 sText_Footer[] = _("{JPN}A とじる　B とじる");

static void CB2_RaidResultSetup(void);
static void RaidResult_MainCB(void);
static void RaidResult_VBlankCB(void);
static void Task_RaidResultInput(u8 taskId);
static void Task_RaidResultExitWait(u8 taskId);
static void RaidResult_PrintStatic(void);
static void RaidResult_BuildList(void);
static void RaidResult_BailOut(void);

void OpenRaidResultScreen(void)
{
    u8 i;

    if (sState != NULL)
        return;
    sState = AllocZeroed(sizeof(struct RaidResultState));
    if (sState == NULL)
        return;
    sState->species = GetRaidResultSpecies();
    sState->star = GetRaidResultStar();
    sState->caught = GetRaidResultCaught();
    sState->rewardCount = GetRaidRewardCount();
    for (i = 0; i < sState->rewardCount; i++)
        sState->rewards[i] = *GetRaidReward(i);
    sState->listMenuTaskId = 0xFF;
    SetMainCallback2(CB2_RaidResultSetup);
}

static void RaidResult_BailOut(void)
{
    if (sState->bg1TilemapBuffer != NULL)
        Free(sState->bg1TilemapBuffer);
    if (sState->listItems != NULL)
        Free(sState->listItems);
    Free(sState);
    sState = NULL;
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

static void CB2_RaidResultSetup(void)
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
            RaidResult_BailOut();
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
        DecompressAndCopyTileDataToVram(1, sBgTiles, 0, 0, 0);
        sState->setupPhase++;
        break;
    case 3:
        if (FreeTempTileDataBuffersIfPossible() != TRUE)
        {
            DecompressDataWithHeaderWram(sBgTilemap, sState->bg1TilemapBuffer);
            sState->setupPhase++;
        }
        break;
    case 4:
        LoadPalette(sBgPals, BG_PLTT_ID(0), 0x20);
        sState->setupPhase++;
        break;
    case 5:
        InitWindows(sWindowTemplates);
        DeactivateAllTextPrinters();
        RaidResult_PrintStatic();
        RaidResult_BuildList();
        CreateTask(Task_RaidResultInput, 0);
        sState->setupPhase++;
        break;
    case 6:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        sState->setupPhase++;
        break;
    default:
        SetVBlankCallback(RaidResult_VBlankCB);
        SetMainCallback2(RaidResult_MainCB);
        break;
    }
}

static void RaidResult_MainCB(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void RaidResult_VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void RaidResult_PrintStatic(void)
{
    FillWindowPixelBuffer(WIN_HEADER, PIXEL_FILL(0));
    AddTextPrinterParameterized4(WIN_HEADER, FONT_NORMAL, 12, 2, 0, 0, sTextColors, TEXT_SKIP_DRAW, sText_Header);
    PutWindowTilemap(WIN_HEADER);
    CopyWindowToVram(WIN_HEADER, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_INFO, PIXEL_FILL(0));
    AddTextPrinterParameterized4(WIN_INFO, FONT_NORMAL, 4, 2, 0, 0, sTextColors, TEXT_SKIP_DRAW, GetSpeciesName(sState->species));
    ConvertIntToDecimalStringN(gStringVar1, sState->star, STR_CONV_MODE_LEFT_ALIGN, 1);
    StringExpandPlaceholders(gStringVar4, sText_StarLine);
    AddTextPrinterParameterized4(WIN_INFO, FONT_NORMAL, 4, 18, 0, 0, sTextColors, TEXT_SKIP_DRAW, gStringVar4);
    AddTextPrinterParameterized4(WIN_INFO, FONT_NORMAL, 4, 42, 0, 0, sTextColors, TEXT_SKIP_DRAW, sState->caught ? sText_Caught : sText_NotCaught);
    PutWindowTilemap(WIN_INFO);
    CopyWindowToVram(WIN_INFO, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_FOOTER, PIXEL_FILL(0));
    AddTextPrinterParameterized4(WIN_FOOTER, FONT_NORMAL, 8, 2, 0, 0, sFooterColors, TEXT_SKIP_DRAW, sText_Footer);
    PutWindowTilemap(WIN_FOOTER);
    CopyWindowToVram(WIN_FOOTER, COPYWIN_FULL);
}

static void RaidResult_BuildList(void)
{
    u8 i;
    u8 *ptr;

    if (sState->rewardCount == 0)
    {
        FillWindowPixelBuffer(WIN_LIST, PIXEL_FILL(0));
        AddTextPrinterParameterized4(WIN_LIST, FONT_NORMAL, 4, 2, 0, 0, sTextColors, TEXT_SKIP_DRAW, sText_NoRewards);
        PutWindowTilemap(WIN_LIST);
        CopyWindowToVram(WIN_LIST, COPYWIN_FULL);
        return;
    }

    sState->listItems = Alloc(sState->rewardCount * sizeof(struct ListMenuItem));
    if (sState->listItems == NULL)
        return;
    for (i = 0; i < sState->rewardCount; i++)
    {
        ptr = StringCopy(sState->rewardText[i], GetItemName(sState->rewards[i].item));
        ptr = StringCopy(ptr, sText_Times);
        ConvertIntToDecimalStringN(ptr, sState->rewards[i].count, STR_CONV_MODE_LEFT_ALIGN, 2);
        sState->listItems[i].name = sState->rewardText[i];
        sState->listItems[i].id = i;
    }

    sListMenuTemplate.items = sState->listItems;
    sListMenuTemplate.moveCursorFunc = NULL;
    sListMenuTemplate.itemPrintFunc = NULL;
    sListMenuTemplate.totalItems = sState->rewardCount;
    sListMenuTemplate.maxShowed = (sState->rewardCount < 4) ? sState->rewardCount : 4;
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
    sState->listMenuTaskId = ListMenuInit(&sListMenuTemplate, 0, 0);
    PutWindowTilemap(WIN_LIST);
}

static void Task_RaidResultInput(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    if (sState->listMenuTaskId != 0xFF)
    {
        // Scrolling only: A/B on a row also closes the screen.
        if (ListMenu_ProcessInput(sState->listMenuTaskId) != LIST_NOTHING_CHOSEN)
        {
            PlaySE(SE_SELECT);
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            gTasks[taskId].func = Task_RaidResultExitWait;
        }
    }
    else if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        PlaySE(SE_SELECT);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_RaidResultExitWait;
    }
}

static void Task_RaidResultExitWait(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (sState->listMenuTaskId != 0xFF)
            DestroyListMenuTask(sState->listMenuTaskId, NULL, NULL);
        FreeAllWindowBuffers();
        RaidResult_BailOut();
        DestroyTask(taskId);
    }
}
