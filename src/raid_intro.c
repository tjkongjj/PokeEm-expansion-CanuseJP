#include "global.h"
#include "raid_den.h"
#include "bg.h"
#include "battle_main.h"
#include "data.h"
#include "decompress.h"
#include "event_data.h"
#include "gpu_regs.h"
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
#include "trainer_pokemon_sprites.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Solo raid intro screen (screen A of the decided mock): boss name, types,
// star rating and recommended level on the left, the boss sprite at 1.5x on
// the right, the three lose rules as plain lines, and A = challenge /
// B = cancel in the footer. The backdrop graphics are shared with the quest
// menu for now; the CFRU raid-intro artwork can replace them later.
// Opened from the den script via the OpenRaidIntroScreen special
// (waitstate); the choice is returned in VAR_RESULT (1 = challenge).

enum
{
    WIN_INFO,
    WIN_FOOTER,
};

struct RaidIntroState
{
    u8 setupPhase;
    u8 denId;
    u8 star;
    u8 level;
    u8 recLevel;
    u16 spriteId;
    enum Species species;
    u8 *bg1TilemapBuffer;
};

static struct RaidIntroState *sState = NULL;

static const u32 sBgTiles[] = INCBIN_U32("graphics/quest_menu/menu.4bpp.lz");
static const u32 sBgPals[] = INCBIN_U32("graphics/quest_menu/menu.gbapal");
// Plain backdrop built from the quest-menu tileset: tile 16 is a solid
// paper tile, tile 38 is a solid dark tile (bottom band for the footer).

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
        // Boss info, left side
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 19,
        .height = 15,
        .paletteNum = 15,
        .baseBlock = 1
    },
    {
        // Footer: controls
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 15,
        .width = 30,
        .height = 5,
        .paletteNum = 15,
        .baseBlock = 286
    },
    DUMMY_WIN_TEMPLATE
};

static const u8 sInfoColors[3] =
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

// The JP font has no star glyph, so the rating is shown as a number for now;
// star icons can replace this line together with the CFRU intro artwork.
static const u8 sText_StarLine[] = _("{JPN}ほし {STR_VAR_1}");

static const u8 sText_TypePrefix[] = _("{JPN}タイプ ");
static const u8 sText_TypeSep[] = _("{JPN}・");
static const u8 sText_RecLevel[] = _("{JPN}おすすめレベル Lv{STR_VAR_1}");
static const u8 sText_Rule1[] = _("{JPN}全員ひんしで負け");
static const u8 sText_Rule2[] = _("{JPN}10ターン経過でも負け");
static const u8 sText_Rule3[] = _("{JPN}負けたら今日はおしまい");
static const u8 sText_Footer[] = _("{JPN}A ちょうせんする　B やめる");

static void CB2_RaidIntroSetup(void);
static void RaidIntro_MainCB(void);
static void RaidIntro_VBlankCB(void);
static void Task_RaidIntroInput(u8 taskId);
static void Task_RaidIntroExitWait(u8 taskId);
static void RaidIntro_PrintAll(void);
static void RaidIntro_CreateBossSprite(void);
static void RaidIntro_BailOut(void);

void OpenRaidIntroScreen(void)
{
    u16 species;
    u8 level;

    if (sState != NULL)
        return;
    if (!GetRaidDenBossToday(gSpecialVar_0x8004, &species, &level))
    {
        gSpecialVar_Result = 0;
        return;
    }
    sState = AllocZeroed(sizeof(struct RaidIntroState));
    if (sState == NULL)
    {
        gSpecialVar_Result = 0;
        return;
    }
    sState->denId = gSpecialVar_0x8004;
    sState->species = species;
    sState->level = level;
    sState->star = GetRaidDenStarToday(sState->denId);
    sState->recLevel = GetRaidDenRecommendedLevel(sState->denId);
    sState->spriteId = 0xFFFF;
    SetMainCallback2(CB2_RaidIntroSetup);
}

static void RaidIntro_BailOut(void)
{
    if (sState->bg1TilemapBuffer != NULL)
        Free(sState->bg1TilemapBuffer);
    Free(sState);
    sState = NULL;
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

static void CB2_RaidIntroSetup(void)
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
            RaidIntro_BailOut();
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
            u16 *tilemap = (u16 *)sState->bg1TilemapBuffer;
            u16 i;

            for (i = 0; i < 1024; i++)
                tilemap[i] = (i / 32 < 15) ? 16 : 38;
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
        RaidIntro_PrintAll();
        RaidIntro_CreateBossSprite();
        CreateTask(Task_RaidIntroInput, 0);
        sState->setupPhase++;
        break;
    case 6:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        sState->setupPhase++;
        break;
    default:
        SetVBlankCallback(RaidIntro_VBlankCB);
        SetMainCallback2(RaidIntro_MainCB);
        break;
    }
}

static void RaidIntro_MainCB(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void RaidIntro_VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void RaidIntro_PrintAll(void)
{
    u8 *ptr;
    u8 type1 = gSpeciesInfo[sState->species].types[0];
    u8 type2 = gSpeciesInfo[sState->species].types[1];

    FillWindowPixelBuffer(WIN_INFO, PIXEL_FILL(0));
    AddTextPrinterParameterized4(WIN_INFO, FONT_NORMAL, 8, 4, 0, 0, sInfoColors, TEXT_SKIP_DRAW, GetSpeciesName(sState->species));

    ptr = StringCopy(gStringVar4, sText_TypePrefix);
    ptr = StringCopy(ptr, gTypesInfo[type1].name);
    if (type2 != type1)
    {
        ptr = StringCopy(ptr, sText_TypeSep);
        StringCopy(ptr, gTypesInfo[type2].name);
    }
    AddTextPrinterParameterized4(WIN_INFO, FONT_NORMAL, 8, 20, 0, 0, sInfoColors, TEXT_SKIP_DRAW, gStringVar4);

    ConvertIntToDecimalStringN(gStringVar1, sState->star, STR_CONV_MODE_LEFT_ALIGN, 1);
    StringExpandPlaceholders(gStringVar4, sText_StarLine);
    AddTextPrinterParameterized4(WIN_INFO, FONT_NORMAL, 8, 36, 0, 0, sInfoColors, TEXT_SKIP_DRAW, gStringVar4);

    ConvertIntToDecimalStringN(gStringVar1, sState->recLevel, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringExpandPlaceholders(gStringVar4, sText_RecLevel);
    AddTextPrinterParameterized4(WIN_INFO, FONT_NORMAL, 8, 52, 0, 0, sInfoColors, TEXT_SKIP_DRAW, gStringVar4);

    AddTextPrinterParameterized4(WIN_INFO, FONT_NORMAL, 8, 72, 0, 0, sInfoColors, TEXT_SKIP_DRAW, sText_Rule1);
    AddTextPrinterParameterized4(WIN_INFO, FONT_NORMAL, 8, 88, 0, 0, sInfoColors, TEXT_SKIP_DRAW, sText_Rule2);
    AddTextPrinterParameterized4(WIN_INFO, FONT_NORMAL, 8, 104, 0, 0, sInfoColors, TEXT_SKIP_DRAW, sText_Rule3);
    PutWindowTilemap(WIN_INFO);
    CopyWindowToVram(WIN_INFO, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_FOOTER, PIXEL_FILL(0));
    AddTextPrinterParameterized4(WIN_FOOTER, FONT_NORMAL, 8, 2, 0, 0, sFooterColors, TEXT_SKIP_DRAW, sText_Footer);
    PutWindowTilemap(WIN_FOOTER);
    CopyWindowToVram(WIN_FOOTER, COPYWIN_FULL);
}

static void RaidIntro_CreateBossSprite(void)
{
    struct Sprite *sprite;

    sState->spriteId = CreateMonPicSprite_Affine(sState->species, FALSE, 0, MON_PIC_AFFINE_FRONT, 188, 60, 14, TAG_NONE);
    if (sState->spriteId == 0xFFFF)
        return;
    sprite = &gSprites[sState->spriteId];
    sprite->oam.priority = 0;
    // Same 1.5x hold used for the boss in battle.
    sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
    CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, sprite->oam.affineMode);
    StartSpriteAffineAnim(sprite, BATTLER_AFFINE_RAID_BOSS);
    PlayCry_Normal(sState->species, 0);
}

static void Task_RaidIntroInput(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        gSpecialVar_Result = 1;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        gSpecialVar_Result = 0;
    }
    else
    {
        return;
    }
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_RaidIntroExitWait;
}

static void Task_RaidIntroExitWait(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (sState->spriteId != 0xFFFF)
            FreeAndDestroyMonPicSprite(sState->spriteId);
        FreeAllWindowBuffers();
        RaidIntro_BailOut();
        DestroyTask(taskId);
    }
}
