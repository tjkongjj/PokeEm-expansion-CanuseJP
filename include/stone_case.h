#ifndef GUARD_STONE_CASE_H
#define GUARD_STONE_CASE_H

#include "global.h"
#include "main.h"

enum StoneCaseKind
{
    STONE_CASE_MEGA,    // ストーンケース (Mega Stones)
    STONE_CASE_CRYSTAL, // クリスタルケース (Z-Crystals)
};

bool32 StoneCase_IsCaseItem(enum Item item, u8 *caseKindOut);
bool32 StoneCase_CaseOwned(u8 caseKind);
bool32 StoneCase_OwnsItem(enum Item item);
void StoneCase_SetOwned(enum Item item, bool32 owned);
bool32 StoneCase_TryDeposit(enum Item item);
void StoneCase_CollectFromInventories(void);
void UseStoneCase(u8 caseKind, MainCallback savedCallback);
void CB2_OpenStoneCase(void);
void CB2_OpenCrystalCase(void);

#endif // GUARD_STONE_CASE_H
