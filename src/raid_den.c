#include "global.h"
#include "raid_den.h"
#include "battle.h"
#include "battle_dynamax.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "random.h"
#include "script_pokemon_util.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"
#include "constants/species.h"

// Solo raid dens: daily star roll, boss generation, HP multiplier, rewards.
// Design: ~/workspace/projects/raid-solo-実装準備.md (§5 decided items).

struct RaidStarDef
{
    u16 hpMultiplier;      // uq4_12 raw: Unbound star multiplier / 1.5 (Dynamax base)
    u8 levelMin;
    u8 levelMax;
    u8 perfectIVs;
    u8 minBadges;
    u8 expireBadges;       // 0 = never expires
};

static const struct RaidStarDef sRaidStars[6] = {
    //  star: total HP x1.4 / x1.6 / x1.9 / x2.5 / x3.0 / x3.5 (after Dynamax x1.5)
    { 3823, 15,  20, 1, 1, 3 }, // 1 star: x0.93
    { 4369, 25,  30, 1, 2, 4 }, // 2 star: x1.07
    { 5188, 35,  40, 2, 3, 5 }, // 3 star: x1.27
    { 6827, 45,  50, 3, 4, 0 }, // 4 star: x1.67
    { 8192, 60,  90, 4, 7, 0 }, // 5 star: x2.00
    { 9557, 80, 100, 5, 8, 0 }, // 6 star: x2.33
};

struct RaidDenDef
{
    u8 mapGroup;
    u8 mapNum;
    u8 localId;
    u16 dailyFlag;
    const u16 *speciesByStar[6];
};

// TEST DATA: one den on Route 101, Treecko at every star.
static const u16 sDenSpecies_Treecko[] = { SPECIES_TREECKO, SPECIES_NONE };

static const struct RaidDenDef sRaidDens[] = {
    {
        MAP_GROUP(MAP_ROUTE101), MAP_NUM(MAP_ROUTE101), LOCALID_ROUTE101_RAID_DEN,
        FLAG_DAILY_RAID_DEN_00,
        { sDenSpecies_Treecko, sDenSpecies_Treecko, sDenSpecies_Treecko,
          sDenSpecies_Treecko, sDenSpecies_Treecko, sDenSpecies_Treecko },
    },
};

struct RaidRewardDef
{
    u16 item;
    u8 count;
    u8 rate; // percent
};

static const struct RaidRewardDef sRewards_Treecko[] = {
    { ITEM_ORAN_BERRY,     3, 100 },
    { ITEM_RARE_CANDY,     1,  50 },
    { ITEM_PP_UP,          1,  25 },
    { ITEM_ABILITY_CAPSULE, 1,   5 },
};

struct RaidRewardTableDef
{
    u16 species;
    const struct RaidRewardDef *rewards;
    u8 count;
};

static const struct RaidRewardTableDef sRewardTables[] = {
    { SPECIES_TREECKO, sRewards_Treecko, ARRAY_COUNT(sRewards_Treecko) },
};

// Current raid battle state (EWRAM only, not saved).
static u8 sRaidDenId;
static u8 sRaidStar;
static u16 sRaidSpecies;
static bool8 sRaidActive;
static enum RaidCaptureSkipReason sCaptureSkipReason;

// Last result, read by the result screen.
static u16 sResultSpecies;
static u8 sResultStar;
static bool8 sResultCaught;
static enum RaidCaptureSkipReason sResultCaptureSkipReason;
static u8 sRewardCount;
static struct RaidRewardEntry sRewards[MAX_RAID_REWARDS];

static u8 CountBadges(void)
{
    u8 count = 0;
    u32 flag;

    for (flag = FLAG_BADGE01_GET; flag < FLAG_BADGE01_GET + NUM_BADGES; flag++)
    {
        if (FlagGet(flag))
            count++;
    }
    return count;
}

static u8 BuildStarPool(u8 *pool)
{
    u8 badges = CountBadges();
    u8 i, n = 0;

    for (i = 0; i < 6; i++)
    {
        if (badges >= sRaidStars[i].minBadges
         && (sRaidStars[i].expireBadges == 0 || badges < sRaidStars[i].expireBadges))
            pool[n++] = i + 1;
    }
    if (n == 0)
    {
        // TEST fallback: with no badges no star is unlocked yet, but keep the
        // test den usable. Revisit when den placement is finalized.
        pool[0] = 1;
        n = 1;
    }
    return n;
}

// Deterministic per (day, den): seeds a local RNG from the daily seed.
// Draw order is fixed: star, then species, then level, so the field
// display, the intro screen and the battle always agree.
static rng_value_t SeedRaidDailyRng(u8 denId)
{
    const u32 hashPieces[] = { gSaveBlock1Ptr->dailySeed, denId };

    return LocalRandomSeed(Crc32B((const u8 *)hashPieces, sizeof(hashPieces)));
}

u8 GetRaidDenStarToday(u8 denId)
{
    u8 pool[6];
    u8 n;

    if (denId >= ARRAY_COUNT(sRaidDens))
        return 1;
    n = BuildStarPool(pool);
    {
        rng_value_t rng = SeedRaidDailyRng(denId);
        return pool[LocalRandom32(&rng) % n];
    }
}

bool8 GetRaidDenBossToday(u8 denId, u16 *species, u8 *level)
{
    u8 pool[6];
    u8 n, star;
    const u16 *list;
    u8 count = 0;
    const struct RaidStarDef *def;

    if (denId >= ARRAY_COUNT(sRaidDens))
        return FALSE;
    n = BuildStarPool(pool);
    {
        rng_value_t rng = SeedRaidDailyRng(denId);
        star = pool[LocalRandom32(&rng) % n];
        list = sRaidDens[denId].speciesByStar[star - 1];
        if (list == NULL)
            return FALSE;
        while (list[count] != SPECIES_NONE)
            count++;
        if (count == 0)
            return FALSE;
        *species = list[LocalRandom32(&rng) % count];
        def = &sRaidStars[star - 1];
        *level = def->levelMin + (LocalRandom32(&rng) % (def->levelMax - def->levelMin + 1));
        return TRUE;
    }
}

u8 GetRaidDenRecommendedLevel(u8 denId)
{
    u8 star = GetRaidDenStarToday(denId);
    return sRaidStars[star - 1].levelMax;
}

u8 GetRaidDenIdAtCurrentMap(u8 localId)
{
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sRaidDens); i++)
    {
        if (sRaidDens[i].mapGroup == gSaveBlock1Ptr->location.mapGroup
         && sRaidDens[i].mapNum == gSaveBlock1Ptr->location.mapNum
         && sRaidDens[i].localId == localId)
            return i;
    }
    return RAID_DEN_NONE;
}

bool8 IsRaidDenClosedToday(u8 denId)
{
    if (denId >= ARRAY_COUNT(sRaidDens))
        return TRUE;
    return FlagGet(sRaidDens[denId].dailyFlag);
}

u16 GetRaidDenStatePaletteTag(u8 denId)
{
    if (IsRaidDenClosedToday(denId))
        return OBJ_EVENT_PAL_TAG_RAID_DEN_BLACK;
    if (GetRaidDenStarToday(denId) == 6)
        return OBJ_EVENT_PAL_TAG_RAID_DEN_RED;
    return OBJ_EVENT_PAL_TAG_RAID_DEN_BLUE;
}

void PrepareRaidBattle(void)
{
    u8 denId = gSpecialVar_0x8004;
    u16 species;
    u8 level, star, i;
    struct Pokemon *mon;
    u8 stats[6];
    u8 perfect;

    ClearRaidBattleState();
    if (!GetRaidDenBossToday(denId, &species, &level))
        return;
    star = GetRaidDenStarToday(denId);

    CreateScriptedWildMon(species, level, ITEM_NONE);
    mon = &gParties[B_TRAINER_OPPONENT_A][0];

    // Guarantee the star's number of perfect IVs (random stats).
    perfect = sRaidStars[star - 1].perfectIVs;
    for (i = 0; i < 6; i++)
        stats[i] = i;
    for (i = 0; i < perfect; i++)
    {
        u8 j = i + (Random() % (6 - i));
        u8 tmp = stats[i];
        u32 iv = 31;

        stats[i] = stats[j];
        stats[j] = tmp;
        SetMonData(mon, MON_DATA_HP_IV + stats[i], &iv);
    }
    CalculateMonStats(mon);

    sRaidDenId = denId;
    sRaidStar = star;
    sRaidSpecies = species;
    sRaidActive = TRUE;
}

bool8 IsRaidBattlePrepared(void)
{
    return sRaidActive;
}

// Note: does not check BATTLE_TYPE_RAID itself, because
// BattleSetup_StartRaidBattle calls this before the flag is set.
// Battle-side callers must also check (gBattleTypeFlags & BATTLE_TYPE_RAID).
bool8 IsActiveRaidBoss(enum BattlerId battler)
{
    return sRaidActive && !IsOnPlayerSide(battler);
}

void ApplyRaidBossHPMultiplier(struct Pokemon *mon)
{
    uq4_12_t multiplier;
    u32 hp, maxHP;

    if (!sRaidActive)
        return;
    if (HasShedinjaHPHandling(GetMonData(mon, MON_DATA_SPECIES)))
        return;
    multiplier = sRaidStars[sRaidStar - 1].hpMultiplier;
    hp = UQ_4_12_TO_INT((GetMonData(mon, MON_DATA_HP) * multiplier) + UQ_4_12_ROUND);
    maxHP = UQ_4_12_TO_INT((GetMonData(mon, MON_DATA_MAX_HP) * multiplier) + UQ_4_12_ROUND);
    SetMonData(mon, MON_DATA_HP, &hp);
    SetMonData(mon, MON_DATA_MAX_HP, &maxHP);
}

void ClearRaidBattleState(void)
{
    sRaidActive = FALSE;
    sRaidDenId = 0;
    sRaidStar = 0;
    sRaidSpecies = SPECIES_NONE;
    sCaptureSkipReason = RAID_CAPTURE_NOT_SKIPPED;
}

void SetRaidCaptureSkipReason(enum RaidCaptureSkipReason reason)
{
    if (sRaidActive)
        sCaptureSkipReason = reason;
}

void PrepareRaidResult(void)
{
    u8 i, t;

    sResultSpecies = sRaidSpecies;
    sResultStar = sRaidStar;
    sResultCaught = (gSpecialVar_0x8004 != 0);
    sResultCaptureSkipReason = sResultCaught ? RAID_CAPTURE_NOT_SKIPPED : sCaptureSkipReason;
    sRewardCount = 0;

    if (sRaidActive)
    {
        for (t = 0; t < ARRAY_COUNT(sRewardTables); t++)
        {
            if (sRewardTables[t].species != sRaidSpecies)
                continue;
            for (i = 0; i < sRewardTables[t].count && sRewardCount < MAX_RAID_REWARDS; i++)
            {
                const struct RaidRewardDef *def = &sRewardTables[t].rewards[i];

                // Bag full (e.g. 999 of everything) must not silently
                // eat the reward: fall back to PC item storage.
                if ((Random() % 100) < def->rate
                 && (AddBagItem(def->item, def->count) || AddPCItem(def->item, def->count)))
                {
                    sRewards[sRewardCount].item = def->item;
                    sRewards[sRewardCount].count = def->count;
                    sRewardCount++;
                }
            }
            break;
        }
    }
    ClearRaidBattleState();
}

u16 GetRaidResultSpecies(void)
{
    return sResultSpecies;
}

u8 GetRaidResultStar(void)
{
    return sResultStar;
}

bool8 GetRaidResultCaught(void)
{
    return sResultCaught;
}

enum RaidCaptureSkipReason GetRaidResultCaptureSkipReason(void)
{
    return sResultCaptureSkipReason;
}

u8 GetRaidRewardCount(void)
{
    return sRewardCount;
}

const struct RaidRewardEntry *GetRaidReward(u8 index)
{
    if (index >= sRewardCount)
        return NULL;
    return &sRewards[index];
}
