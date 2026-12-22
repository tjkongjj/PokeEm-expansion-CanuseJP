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
    bool8 requiresGameClear;
};

static const struct RaidStarDef sRaidStars[6] = {
    //  star: total HP x1.4 / x1.6 / x1.9 / x2.5 / x3.0 / x3.5 (after Dynamax x1.5)
    //  Boss level = badge cap -5 .. cap; star 6 is post-Hall-of-Fame.
    { 3823, 35,  40, 1, 4, 6, FALSE }, // 1 star: x0.93, badges 4-5
    { 4369, 45,  50, 1, 5, 7, FALSE }, // 2 star: x1.07, badges 5-6
    { 5188, 55,  60, 2, 6, 0, FALSE }, // 3 star: x1.27, badge 6+
    { 6827, 65,  70, 3, 7, 0, FALSE }, // 4 star: x1.67, badge 7+
    { 8192, 75,  80, 4, 8, 0, FALSE }, // 5 star: x2.00, badge 8+
    { 9557, 85, 100, 5, 8, 0, TRUE  }, // 6 star: x2.33, post-Hall-of-Fame
};

struct RaidDenDef
{
    u8 mapGroup;
    u8 mapNum;
    u8 localId;
    u16 dailyFlag;
    u16 speciesByStar[6];
};

// 14 dens (2026-12-18): Gigantamax species by star; empty slots in the
// placement table are filled by re-listing the den's most recent species
// (or its first species for stars before its debut), so every star pool
// draw has a boss. Dens stay hidden until the Flannery badge.
#define NUM_RAID_DENS 14
// Den indices whose star 4 Kubfu carries a one-time scroll reward
// (see GrantKubfuScrollReward): Rapid Strike's den gives the Scroll
// of Waters, Single Strike's den the Scroll of Darkness.
#define RAID_DEN_ROUTE104   2
#define RAID_DEN_ROUTE117   6
#define RAID_DEN_ROUTE113   8
#define RAID_DEN_JAGGED_PASS 12
static const struct RaidDenDef sRaidDens[NUM_RAID_DENS] = {
    { 0, 20, 7, FLAG_DAILY_RAID_DEN_00, { SPECIES_EEVEE, SPECIES_EEVEE, SPECIES_EEVEE, SPECIES_SNORLAX, SPECIES_VENUSAUR, SPECIES_VENUSAUR } }, // 0: Route101
    { 0, 22, 21, FLAG_DAILY_RAID_DEN_01, { SPECIES_KINGLER, SPECIES_KINGLER, SPECIES_KINGLER, SPECIES_KINGLER, SPECIES_INTELEON, SPECIES_INTELEON } }, // 1: Route103
    { 0, 23, 35, FLAG_DAILY_RAID_DEN_02, { SPECIES_MEOWTH, SPECIES_MEOWTH, SPECIES_MACHAMP, SPECIES_KUBFU, SPECIES_MACHAMP, SPECIES_URSHIFU_RAPID_STRIKE } }, // 2: Route104
    { 3, 13, 14, FLAG_DAILY_RAID_DEN_03, { SPECIES_BUTTERFREE, SPECIES_BUTTERFREE, SPECIES_BUTTERFREE, SPECIES_BUTTERFREE, SPECIES_RILLABOOM, SPECIES_RILLABOOM } }, // 3: PetalburgWoods
    { 3, 9, 3, FLAG_DAILY_RAID_DEN_04, { SPECIES_COPPERAJAH, SPECIES_COPPERAJAH, SPECIES_COPPERAJAH, SPECIES_MELTAN, SPECIES_COPPERAJAH, SPECIES_MELMETAL } }, // 4: GraniteCave_1F
    { 0, 29, 37, FLAG_DAILY_RAID_DEN_05, { SPECIES_GARBODOR, SPECIES_TOXTRICITY, SPECIES_TOXTRICITY, SPECIES_TOXTRICITY, SPECIES_TOXTRICITY, SPECIES_TOXTRICITY } }, // 5: Route110
    { 0, 36, 27, FLAG_DAILY_RAID_DEN_06, { SPECIES_FLAPPLE, SPECIES_APPLETUN, SPECIES_ALCREMIE, SPECIES_HATTERENE, SPECIES_HATTERENE, SPECIES_FLOETTE_ETERNAL } }, // 6: Route117
    { 0, 31, 15, FLAG_DAILY_RAID_DEN_07, { SPECIES_CENTISKORCH, SPECIES_CENTISKORCH, SPECIES_CENTISKORCH, SPECIES_CENTISKORCH, SPECIES_CINDERACE, SPECIES_CINDERACE } }, // 7: Route112
    { 0, 32, 17, FLAG_DAILY_RAID_DEN_08, { SPECIES_PIKACHU, SPECIES_CORVIKNIGHT, SPECIES_CORVIKNIGHT, SPECIES_CORVIKNIGHT, SPECIES_CORVIKNIGHT, SPECIES_PIKACHU_PARTNER } }, // 8: Route113
    { 0, 33, 28, FLAG_DAILY_RAID_DEN_09, { SPECIES_GENGAR, SPECIES_GENGAR, SPECIES_GENGAR, SPECIES_LAPRAS, SPECIES_BLASTOISE, SPECIES_BLASTOISE } }, // 9: Route114
    { 0, 34, 24, FLAG_DAILY_RAID_DEN_10, { SPECIES_DREDNAW, SPECIES_DREDNAW, SPECIES_DREDNAW, SPECIES_DREDNAW, SPECIES_DREDNAW, SPECIES_DREDNAW } }, // 10: Route115
    { 3, 2, 11, FLAG_DAILY_RAID_DEN_11, { SPECIES_ORBEETLE, SPECIES_ORBEETLE, SPECIES_ORBEETLE, SPECIES_DURALUDON, SPECIES_DURALUDON, SPECIES_DURALUDON } }, // 11: MeteorFalls_1F_1R
    { 3, 15, 8, FLAG_DAILY_RAID_DEN_12, { SPECIES_COALOSSAL, SPECIES_COALOSSAL, SPECIES_COALOSSAL, SPECIES_KUBFU, SPECIES_CHARIZARD, SPECIES_URSHIFU_SINGLE_STRIKE } }, // 12: JaggedPass
    { 0, 30, 47, FLAG_DAILY_RAID_DEN_13, { SPECIES_SANDACONDA, SPECIES_SANDACONDA, SPECIES_GRIMMSNARL, SPECIES_GRIMMSNARL, SPECIES_GRIMMSNARL, SPECIES_GRIMMSNARL } }, // 13: Route111
};

struct RaidRewardDef
{
    u16 item;
    u8 count;
    u8 rate; // percent
};

// Star-common reward tables (2026-12-19, 案A): the same table for every
// den, plus one flavor slot (the boss's primary-type gem x2 at 50%,
// added in PrepareRaidResult). No money slot (Gigantamax Meowth's
// G-Max Gold Rush covers money-making), and no bottle caps / mints /
// ability patches, so raising and IV/nature hunting keep their effort.
// Max Mushrooms / Max Honey are the future cafeteria fee currency, so
// they drop from every star. At most 7 rows here + 1 gem = 8, which is
// exactly MAX_RAID_REWARDS (result screen scrolls past 4 rows).
static const struct RaidRewardDef sRewardsStar1[] = {
    { ITEM_DYNAMAX_CANDY, 1, 100 },
    { ITEM_EXP_CANDY_S,   2, 100 },
    { ITEM_MAX_MUSHROOMS, 1,  50 },
    { ITEM_MAX_HONEY,     1,  25 },
    { ITEM_PP_UP,         1,  10 },
};
static const struct RaidRewardDef sRewardsStar2[] = {
    { ITEM_DYNAMAX_CANDY, 2, 100 },
    { ITEM_EXP_CANDY_M,   2, 100 },
    { ITEM_MAX_MUSHROOMS, 1,  75 },
    { ITEM_MAX_HONEY,     1,  50 },
    { ITEM_PP_UP,         1,  15 },
};
static const struct RaidRewardDef sRewardsStar3[] = {
    { ITEM_DYNAMAX_CANDY, 3, 100 },
    { ITEM_EXP_CANDY_L,   1, 100 },
    { ITEM_MAX_MUSHROOMS, 1, 100 },
    { ITEM_MAX_HONEY,     1,  75 },
    { ITEM_PP_UP,         1,  20 },
    { ITEM_RARE_CANDY,    1,  10 },
    { ITEM_ABILITY_CAPSULE, 1,  5 },
};
static const struct RaidRewardDef sRewardsStar4[] = {
    { ITEM_DYNAMAX_CANDY,  4, 100 },
    { ITEM_EXP_CANDY_L,    2, 100 },
    { ITEM_MAX_MUSHROOMS,  2, 100 },
    { ITEM_MAX_HONEY,      1, 100 },
    { ITEM_PP_UP,          1,  25 },
    { ITEM_RARE_CANDY,     1,  20 },
    { ITEM_ABILITY_CAPSULE, 1, 10 },
};
static const struct RaidRewardDef sRewardsStar5[] = {
    { ITEM_DYNAMAX_CANDY,  5, 100 },
    { ITEM_EXP_CANDY_XL,   2, 100 },
    { ITEM_MAX_MUSHROOMS,  2, 100 },
    { ITEM_MAX_HONEY,      2, 100 },
    { ITEM_PP_MAX,         1,  10 },
    { ITEM_RARE_CANDY,     1,  30 },
    { ITEM_ABILITY_CAPSULE, 1, 15 },
};
static const struct RaidRewardDef sRewardsStar6[] = {
    { ITEM_DYNAMAX_CANDY,  8, 100 },
    { ITEM_EXP_CANDY_XL,   3, 100 },
    { ITEM_MAX_MUSHROOMS,  3, 100 },
    { ITEM_MAX_HONEY,      2, 100 },
    { ITEM_PP_MAX,         1,  20 },
    { ITEM_RARE_CANDY,     2,  50 },
    { ITEM_ABILITY_CAPSULE, 1, 20 },
};

struct RaidRewardTableDef
{
    const struct RaidRewardDef *rewards;
    u8 count;
};

#define RAID_REWARD_TABLE(table) { table, ARRAY_COUNT(table) }
static const struct RaidRewardTableDef sRewardTablesByStar[6] = {
    RAID_REWARD_TABLE(sRewardsStar1),
    RAID_REWARD_TABLE(sRewardsStar2),
    RAID_REWARD_TABLE(sRewardsStar3),
    RAID_REWARD_TABLE(sRewardsStar4),
    RAID_REWARD_TABLE(sRewardsStar5),
    RAID_REWARD_TABLE(sRewardsStar6),
};

// Primary type -> type gem (flavor slot). Indexed by enum Type;
// TYPE_NONE / TYPE_MYSTERY / TYPE_STELLAR have no gem.
static const u16 sTypeGems[NUMBER_OF_MON_TYPES] = {
    [TYPE_NORMAL]   = ITEM_NORMAL_GEM,
    [TYPE_FIGHTING] = ITEM_FIGHTING_GEM,
    [TYPE_FLYING]   = ITEM_FLYING_GEM,
    [TYPE_POISON]   = ITEM_POISON_GEM,
    [TYPE_GROUND]   = ITEM_GROUND_GEM,
    [TYPE_ROCK]     = ITEM_ROCK_GEM,
    [TYPE_BUG]      = ITEM_BUG_GEM,
    [TYPE_GHOST]    = ITEM_GHOST_GEM,
    [TYPE_STEEL]    = ITEM_STEEL_GEM,
    [TYPE_FIRE]     = ITEM_FIRE_GEM,
    [TYPE_WATER]    = ITEM_WATER_GEM,
    [TYPE_GRASS]    = ITEM_GRASS_GEM,
    [TYPE_ELECTRIC] = ITEM_ELECTRIC_GEM,
    [TYPE_PSYCHIC]  = ITEM_PSYCHIC_GEM,
    [TYPE_ICE]      = ITEM_ICE_GEM,
    [TYPE_DRAGON]   = ITEM_DRAGON_GEM,
    [TYPE_DARK]     = ITEM_DARK_GEM,
    [TYPE_FAIRY]    = ITEM_FAIRY_GEM,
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
         && (sRaidStars[i].expireBadges == 0 || badges < sRaidStars[i].expireBadges)
         && (!sRaidStars[i].requiresGameClear || FlagGet(FLAG_SYS_GAME_CLEAR)))
            pool[n++] = i + 1;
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

    if (denId >= NUM_RAID_DENS)
        return 1;
    n = BuildStarPool(pool);
    if (n == 0)
        return 1;
    {
        rng_value_t rng = SeedRaidDailyRng(denId);
        return pool[LocalRandom32(&rng) % n];
    }
}

bool8 GetRaidDenBossToday(u8 denId, u16 *species, u8 *level)
{
    u8 pool[6];
    u8 n, star;
    const struct RaidStarDef *def;

    if (denId >= NUM_RAID_DENS)
        return FALSE;
    n = BuildStarPool(pool);
    if (n == 0)
        return FALSE;
    {
        rng_value_t rng = SeedRaidDailyRng(denId);
        star = pool[LocalRandom32(&rng) % n];
        *species = sRaidDens[denId].speciesByStar[star - 1];
        if (*species == SPECIES_NONE)
            return FALSE;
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

    for (i = 0; i < NUM_RAID_DENS; i++)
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
    if (denId >= NUM_RAID_DENS)
        return TRUE;
    return FlagGet(sRaidDens[denId].dailyFlag);
}

// Special: gSpecialVar_0x8004 = denId, returns closed today.
// Must return the value: the script reads it with specialvar, which
// overwrites VAR_RESULT with the special's return value (SpecialFunc
// is u16 (*)(void)), so setting gSpecialVar_Result alone is lost.
bool8 CheckRaidDenClosedToday(void)
{
    return IsRaidDenClosedToday(gSpecialVar_0x8004);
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

    // Den species with a Gigantamax form carry the Gigantamax factor
    // (kept on capture). Meltan/Kubfu (star 4 slots) have no such form,
    // so it must not get the factor: BS_JumpIfCanGigantamax only checks
    // the factor plus a non-NONE target, and GetGMaxTargetSpecies
    // returns the species itself when there is no form, which would
    // make plain Dynamax announce itself as Gigantamax.
    if (GetGMaxTargetSpecies(species) != species)
    {
        u32 gmaxFactor = TRUE;
        SetMonData(mon, MON_DATA_GIGANTAMAX_FACTOR, &gmaxFactor);
    }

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

    // One attempt per den per day: close the den as the battle starts.
    FlagSet(sRaidDens[denId].dailyFlag);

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

static bool8 RollRaidReward(u16 item, u8 count, u8 rate)
{
    if (item == ITEM_NONE || sRewardCount >= MAX_RAID_REWARDS)
        return FALSE;
    // Bag full (e.g. 999 of everything) must not silently eat the
    // reward: fall back to PC item storage. AddBagItem is
    // all-or-nothing, so a failed add never partially consumes.
    if ((Random() % 100) < rate
     && (AddBagItem(item, count) || AddPCItem(item, count)))
    {
        sRewards[sRewardCount].item = item;
        sRewards[sRewardCount].count = count;
        sRewardCount++;
        return TRUE;
    }
    return FALSE;
}

// One-time scroll reward on catching the star 4 Kubfu: the scrolls
// are key items and are not consumed on evolution use
// (ItemUseCB_EvolutionStone skips removal for POCKET_KEY_ITEMS), so
// one copy per style is enough to evolve any Kubfu afterwards.
// Granted before the star table rolls so the guaranteed scroll is
// never crowded out by MAX_RAID_REWARDS (star 4's table + gem can
// fill all 8 rows); the last table/gem roll gives up its row
// instead. If both bag and PC are full the grant fails silently
// and is retried on the next Kubfu capture, since ownership is
// what gates it.
static void GrantKubfuScrollReward(void)
{
    u16 item;

    if (!sResultCaught || sRaidSpecies != SPECIES_KUBFU)
        return;
    if (sRaidDenId == RAID_DEN_ROUTE104)
        item = ITEM_SCROLL_OF_WATERS;
    else if (sRaidDenId == RAID_DEN_JAGGED_PASS)
        item = ITEM_SCROLL_OF_DARKNESS;
    else
        return;
    if (CheckBagHasItem(item, 1) || CheckPCHasItem(item, 1))
        return;
    RollRaidReward(item, 1, 100);
}

// One-time first-capture rewards for the star 6 bosses swapped in at
// Route 113 (partner Pikachu -> Pikashunium Z) and Route 117 (Eternal
// Flower Floette -> Floettite). Unlike the Kubfu scrolls these items
// can be held by a Pokemon, so ownership cannot gate the grant; a
// dedicated flag does, and it is set only after a successful grant so
// a full bag and PC retry on the next capture. Granted before the
// star table rolls, like the scrolls, so it is never crowded out.
static void GrantFirstCaptureReward(void)
{
    u16 item;
    u16 flag;

    if (!sResultCaught)
        return;
    if (sRaidDenId == RAID_DEN_ROUTE113 && sRaidSpecies == SPECIES_PIKACHU_PARTNER)
    {
        item = ITEM_PIKASHUNIUM_Z;
        flag = FLAG_RAID_FIRST_PIKASHUNIUM_Z;
    }
    else if (sRaidDenId == RAID_DEN_ROUTE117 && sRaidSpecies == SPECIES_FLOETTE_ETERNAL)
    {
        item = ITEM_FLOETTITE;
        flag = FLAG_RAID_FIRST_FLOETTITE;
    }
    else
        return;
    if (FlagGet(flag))
        return;
    if (RollRaidReward(item, 1, 100))
        FlagSet(flag);
}

void PrepareRaidResult(void)
{
    u8 i;

    sResultSpecies = sRaidSpecies;
    sResultStar = sRaidStar;
    sResultCaught = (gSpecialVar_0x8004 != 0);
    sResultCaptureSkipReason = sResultCaught ? RAID_CAPTURE_NOT_SKIPPED : sCaptureSkipReason;
    sRewardCount = 0;

    if (sRaidActive && sRaidStar >= 1 && sRaidStar <= 6)
    {
        const struct RaidRewardTableDef *table = &sRewardTablesByStar[sRaidStar - 1];

        GrantKubfuScrollReward();
        GrantFirstCaptureReward();
        for (i = 0; i < table->count; i++)
            RollRaidReward(table->rewards[i].item, table->rewards[i].count, table->rewards[i].rate);

        // Flavor slot: boss's primary-type gem x2 at 50%.
        RollRaidReward(sTypeGems[GetSpeciesType(sRaidSpecies, 0)], 2, 50);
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
