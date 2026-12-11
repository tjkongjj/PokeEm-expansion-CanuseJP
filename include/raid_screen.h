#ifndef GUARD_RAID_SCREEN_H
#define GUARD_RAID_SCREEN_H

#include "global.h"

// Shared backdrop and star icons for the solo raid intro/result screens.
// Artwork: CFRU-expansion RaidBattleIntroBG / RaidBattleStar (see CREDITS.md).

#define RAID_STAR_COUNT 6
#define RAID_STAR_PITCH 9

const u32 *RaidScreen_BackdropTiles(void);
const u32 *RaidScreen_BackdropTilemap(bool8 resultScreen);
void RaidScreen_LoadPalettes(void);

// Creates RAID_STAR_COUNT star sprites (white = on, black = off) with the
// first star's center at (x, y). spriteIds must hold RAID_STAR_COUNT bytes.
void RaidScreen_CreateStars(u8 star, s16 x, s16 y, u8 *spriteIds);
void RaidScreen_DestroyStars(u8 *spriteIds);

#endif // GUARD_RAID_SCREEN_H
