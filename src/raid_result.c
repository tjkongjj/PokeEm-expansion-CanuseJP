#include "global.h"
#include "raid_den.h"
#include "raid_screen.h"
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
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Solo raid result screen (screen B of the decided mock): shown after a win,
// whether the boss was caught or not. Left, centered in the red panel:
// clear text, boss name, star icons and the capture outcome. Right: the
// reward box (4 rows visible, scrollable with up/down). There is no result
// screen on a loss. Opened from the den script via the OpenRaidResultScreen
// special (waitstate) after PrepareRaidResult has rolled and granted the
// rewards. Backdrop and star artwork are from CFRU-expansion.

enum
{
    WIN_INFO,
    WIN_LIST,
    WIN_FOOTER,
};

#define LEFT_COLUMN_WIDTH 104
#define REWARDS_SHOWN 4

enum
{
    TAG_RAID_SCROLL_GFX = 0x5244,
    TAG_RAID_SCROLL_PAL,
};

struct RaidResultState
{
    u8 setupPhase;
    u8 star;
    bool8 caught;
    enum RaidCaptureSkipReason captureSkipReason;
    u8 rewardCount;
    u16 scrollOffset;
    u8 scrollArrowTaskId;
    u8 starSpriteIds[RAID_STAR_COUNT];
    enum Species species;
    struct RaidRewardEntry rewards[MAX_RAID_REWARDS];
    u8 rewardText[MAX_RAID_REWARDS][40];
    u8 *bg1TilemapBuffer;
};

static struct RaidResultState *sState = NULL;

static const u32 sScrollIndicatorGfx[] = INCBIN_U32("graphics/interface/scroll_indicator.4bpp.smol");
static const u16 sScrollIndicatorPal[] = INCBIN_U16("graphics/interface/red.gbapal");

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
        // Clear / boss / capture info, left (transparent over the backdrop)
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 15,
        .height = 13,
        .paletteNum = 15,
        .baseBlock = 1
    },
    {
        // Reward list, inside the box on the right
        .bg = 0,
        .tilemapLeft = 15,
        .tilemapTop = 2,
        .width = 15,
        .height = 15,
        .paletteNum = 15,
        .baseBlock = 196
    },
    {
        // Footer: controls
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 18,
        .width = 30,
        .height = 2,
        .paletteNum = 15,
        .baseBlock = 421
    },
    DUMMY_WIN_TEMPLATE
};

// Shadow colors must not be transparent: Japanese glyph bodies are
// 1px strokes and the shadow pixels form the rest of the glyph, so a
// transparent shadow erodes every character (left/top edges look cut).
static const u8 sWhiteColors[3] =
{
    TEXT_COLOR_TRANSPARENT,
    TEXT_COLOR_WHITE,
    TEXT_COLOR_DARK_GRAY
};

static const u8 sDarkColors[3] =
{
    TEXT_COLOR_TRANSPARENT,
    TEXT_COLOR_DARK_GRAY,
    TEXT_COLOR_LIGHT_GRAY
};

static const u8 sText_Clear[] = _("{JPN}クリア！");
static const u8 sText_Caught[] = _("{JPN}つかまえた！");
static const u8 sText_NotCaught[] = _("{JPN}つかまえなかった");
static const u8 sText_NoBalls[] = _("{JPN}ボールが なかった");
static const u8 sText_NoSpace[] = _("{JPN}あきが なかった");
static const u8 sText_RewardsHeader[] = _("{JPN}ほうしゅう");
static const u8 sText_NoRewards[] = _("{JPN}ほうしゅうは なかった");
static const u8 sText_Times[] = _("{JPN} ×");
static const u8 sText_Footer[] = _("{JPN}A とじる");

static void CB2_RaidResultSetup(void);
static void RaidResult_MainCB(void);
static void RaidResult_VBlankCB(void);
static void Task_RaidResultInput(u8 taskId);
static void Task_RaidResultExitWait(u8 taskId);
static void RaidResult_PrintStatic(void);
static void RaidResult_PrintRewards(void);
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
    sState->captureSkipReason = GetRaidResultCaptureSkipReason();
    sState->rewardCount = GetRaidRewardCount();
    for (i = 0; i < sState->rewardCount; i++)
        sState->rewards[i] = *GetRaidReward(i);
    sState->scrollArrowTaskId = TASK_NONE;
    for (i = 0; i < RAID_STAR_COUNT; i++)
        sState->starSpriteIds[i] = MAX_SPRITES;
    SetMainCallback2(CB2_RaidResultSetup);
}

static void RaidResult_BailOut(void)
{
    if (sState->bg1TilemapBuffer != NULL)
        Free(sState->bg1TilemapBuffer);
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
        DecompressAndCopyTileDataToVram(1, RaidScreen_BackdropTiles(), 0, 0, 0);
        sState->setupPhase++;
        break;
    case 3:
        if (FreeTempTileDataBuffersIfPossible() != TRUE)
        {
            DecompressDataWithHeaderWram(RaidScreen_BackdropTilemap(TRUE), sState->bg1TilemapBuffer);
            ScheduleBgCopyTilemapToVram(1);
            sState->setupPhase++;
        }
        break;
    case 4:
        RaidScreen_LoadPalettes();
        sState->setupPhase++;
        break;
    case 5:
        InitWindows(sWindowTemplates);
        DeactivateAllTextPrinters();
        RaidResult_PrintStatic();
        RaidResult_PrintRewards();
        RaidScreen_CreateStars(sState->star,
                               (LEFT_COLUMN_WIDTH - (RAID_STAR_COUNT - 1) * RAID_STAR_PITCH) / 2,
                               69, sState->starSpriteIds);
        if (sState->rewardCount > REWARDS_SHOWN)
        {
            struct SpriteSheet sheet = { sScrollIndicatorGfx, sizeof(sScrollIndicatorGfx), TAG_RAID_SCROLL_GFX };
            struct SpritePalette palette = { sScrollIndicatorPal, TAG_RAID_SCROLL_PAL };

            LoadSpriteSheet(&sheet);
            LoadSpritePalette(&palette);
            sState->scrollArrowTaskId = AddScrollIndicatorArrowPairParameterized(
                SCROLL_ARROW_DOWN, 178, 28, 130,
                sState->rewardCount - REWARDS_SHOWN,
                TAG_RAID_SCROLL_GFX, TAG_RAID_SCROLL_PAL, &sState->scrollOffset);
        }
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

static void RaidResult_PrintCentered(const u8 *str, u8 y)
{
    s32 width = GetStringWidth(FONT_NORMAL, str, 0);
    s32 x = (LEFT_COLUMN_WIDTH - width) / 2;

    if (x < 0)
        x = 0;
    AddTextPrinterParameterized4(WIN_INFO, FONT_NORMAL, x, y, 0, 0, sWhiteColors, TEXT_SKIP_DRAW, str);
}

static void RaidResult_PrintStatic(void)
{
    FillWindowPixelBuffer(WIN_INFO, PIXEL_FILL(0));
    RaidResult_PrintCentered(sText_Clear, 26);
    RaidResult_PrintCentered(GetSpeciesName(sState->species), 50);
    if (sState->caught)
        RaidResult_PrintCentered(sText_Caught, 84);
    else if (sState->captureSkipReason == RAID_CAPTURE_SKIPPED_NO_BALLS)
        RaidResult_PrintCentered(sText_NoBalls, 84);
    else if (sState->captureSkipReason == RAID_CAPTURE_SKIPPED_NO_SPACE)
        RaidResult_PrintCentered(sText_NoSpace, 84);
    else
        RaidResult_PrintCentered(sText_NotCaught, 84);
    PutWindowTilemap(WIN_INFO);
    CopyWindowToVram(WIN_INFO, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_FOOTER, PIXEL_FILL(0));
    AddTextPrinterParameterized4(WIN_FOOTER, FONT_SMALL, 10, 2, 0, 0, sWhiteColors, TEXT_SKIP_DRAW, sText_Footer);
    PutWindowTilemap(WIN_FOOTER);
    CopyWindowToVram(WIN_FOOTER, COPYWIN_FULL);
}

static void RaidResult_PrintRewards(void)
{
    u8 i;
    u8 *ptr;
    u8 shown = sState->rewardCount - sState->scrollOffset;

    if (shown > REWARDS_SHOWN)
        shown = REWARDS_SHOWN;

    FillWindowPixelBuffer(WIN_LIST, PIXEL_FILL(0));
    AddTextPrinterParameterized4(WIN_LIST, FONT_NORMAL, 10, 9, 0, 0, sDarkColors, TEXT_SKIP_DRAW, sText_RewardsHeader);
    if (sState->rewardCount == 0)
    {
        AddTextPrinterParameterized4(WIN_LIST, FONT_NORMAL, 10, 30, 0, 0, sDarkColors, TEXT_SKIP_DRAW, sText_NoRewards);
    }
    else
    {
        for (i = 0; i < shown; i++)
        {
            u8 index = sState->scrollOffset + i;
            s32 countWidth;

            ptr = StringCopy(sState->rewardText[index], GetItemName(sState->rewards[index].item));
            AddTextPrinterParameterized4(WIN_LIST, FONT_NORMAL, 10, 30 + i * 21, 0, 0, sDarkColors, TEXT_SKIP_DRAW, sState->rewardText[index]);

            ptr = StringCopy(gStringVar4, sText_Times);
            ConvertIntToDecimalStringN(ptr, sState->rewards[index].count, STR_CONV_MODE_LEFT_ALIGN, 2);
            countWidth = GetStringWidth(FONT_NORMAL, gStringVar4, 0);
            AddTextPrinterParameterized4(WIN_LIST, FONT_NORMAL, 106 - countWidth, 30 + i * 21, 0, 0, sDarkColors, TEXT_SKIP_DRAW, gStringVar4);
        }
    }
    PutWindowTilemap(WIN_LIST);
    CopyWindowToVram(WIN_LIST, COPYWIN_FULL);
}

static void Task_RaidResultInput(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    if (JOY_NEW(DPAD_DOWN) && sState->scrollOffset + REWARDS_SHOWN < sState->rewardCount)
    {
        PlaySE(SE_SELECT);
        sState->scrollOffset++;
        RaidResult_PrintRewards();
    }
    else if (JOY_NEW(DPAD_UP) && sState->scrollOffset > 0)
    {
        PlaySE(SE_SELECT);
        sState->scrollOffset--;
        RaidResult_PrintRewards();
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
        if (sState->scrollArrowTaskId != TASK_NONE)
            RemoveScrollIndicatorArrowPair(sState->scrollArrowTaskId);
        RaidScreen_DestroyStars(sState->starSpriteIds);
        FreeAllWindowBuffers();
        RaidResult_BailOut();
        DestroyTask(taskId);
    }
}
