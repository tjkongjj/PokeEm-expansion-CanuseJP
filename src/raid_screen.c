#include "global.h"
#include "raid_screen.h"
#include "battle_anim.h"
#include "menu.h"
#include "palette.h"
#include "sprite.h"

// Backdrop tiles are shared; the intro and result screens differ only in
// the tilemap (the result map stamps the reward box border into the white
// area). The two gray ruling lines of the original CFRU artwork were
// removed when the tiles were generated.
static const u32 sBackdropTiles[] = INCBIN_U32("graphics/raid/intro_bg.4bpp.lz");
static const u32 sBackdropPal[] = INCBIN_U32("graphics/raid/intro_bg.gbapal");
static const u32 sIntroTilemap[] = INCBIN_U32("graphics/raid/intro_bg.bin.lz");
static const u32 sResultTilemap[] = INCBIN_U32("graphics/raid/result_bg.bin.lz");

enum
{
    TAG_RAID_STAR_GFX = 0x5241,
    TAG_RAID_STAR_PAL,
    TAG_RAID_STAR_OFF_PAL,
};

static const u32 sStarGfx[] = INCBIN_U32("graphics/raid/star.4bpp");
static const u16 sStarPal[] = INCBIN_U16("graphics/raid/star.gbapal");
static const u16 sStarOffPal[] = INCBIN_U16("graphics/raid/star_off.gbapal");

static const struct SpriteSheet sStarSheet =
{
    .data = sStarGfx,
    .size = sizeof(sStarGfx),
    .tag = TAG_RAID_STAR_GFX,
};

static const struct SpritePalette sStarPalettes[] =
{
    { sStarPal, TAG_RAID_STAR_PAL },
    { sStarOffPal, TAG_RAID_STAR_OFF_PAL },
    { NULL, 0 },
};

static const union AnimCmd sAnim_Star[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_Star[] =
{
    sAnim_Star,
};

static const struct SpriteTemplate sStarTemplateOn =
{
    .tileTag = TAG_RAID_STAR_GFX,
    .paletteTag = TAG_RAID_STAR_PAL,
    .oam = &gOamData_AffineOff_ObjNormal_8x8,
    .anims = sAnims_Star,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sStarTemplateOff =
{
    .tileTag = TAG_RAID_STAR_GFX,
    .paletteTag = TAG_RAID_STAR_OFF_PAL,
    .oam = &gOamData_AffineOff_ObjNormal_8x8,
    .anims = sAnims_Star,
    .callback = SpriteCallbackDummy,
};

const u32 *RaidScreen_BackdropTiles(void)
{
    return sBackdropTiles;
}

const u32 *RaidScreen_BackdropTilemap(bool8 resultScreen)
{
    return resultScreen ? sResultTilemap : sIntroTilemap;
}

void RaidScreen_LoadPalettes(void)
{
    LoadPalette(sBackdropPal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    LoadPalette(gStandardMenuPalette, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
}

void RaidScreen_CreateStars(u8 star, s16 x, s16 y, u8 *spriteIds)
{
    u8 i;

    LoadSpriteSheet(&sStarSheet);
    LoadSpritePalettes(sStarPalettes);
    for (i = 0; i < RAID_STAR_COUNT; i++)
    {
        const struct SpriteTemplate *template = (i < star) ? &sStarTemplateOn : &sStarTemplateOff;

        spriteIds[i] = CreateSprite(template, x + i * RAID_STAR_PITCH, y, 0);
        if (spriteIds[i] != MAX_SPRITES)
            gSprites[spriteIds[i]].oam.priority = 0;
    }
}

void RaidScreen_DestroyStars(u8 *spriteIds)
{
    u8 i;

    for (i = 0; i < RAID_STAR_COUNT; i++)
    {
        if (spriteIds[i] != MAX_SPRITES)
            DestroySprite(&gSprites[spriteIds[i]]);
        spriteIds[i] = MAX_SPRITES;
    }
    FreeSpriteTilesByTag(TAG_RAID_STAR_GFX);
    FreeSpritePaletteByTag(TAG_RAID_STAR_PAL);
    FreeSpritePaletteByTag(TAG_RAID_STAR_OFF_PAL);
}
