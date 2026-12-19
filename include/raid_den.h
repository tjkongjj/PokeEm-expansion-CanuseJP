#ifndef GUARD_RAID_DEN_H
#define GUARD_RAID_DEN_H

#include "global.h"
#include "battle.h"

// Animation indices in sAnimTable_RaidDen (src/data/object_events/object_event_anims.h)
#define RAID_DEN_ANIM_SPIN  0
#define RAID_DEN_ANIM_STILL 1

#define RAID_DEN_NONE 0xFF
#define MAX_RAID_REWARDS 8
#define RAID_TURN_LIMIT 10

// Raid boss sprite center Y in battle. The boss is drawn at 1.5x around
// this center (mock: center (176, 42.5), art bottom y~77), regardless of
// the species' frontPicYOffset, which would push small species too low
// and hide their lower half behind the healthbox.
#define RAID_BOSS_SPRITE_CENTER_Y 43

struct RaidRewardEntry
{
    u16 item;
    u16 count;
};

// Field side: den lookup and daily state (used by the den movement type).
u8 GetRaidDenIdAtCurrentMap(u8 localId);
bool8 IsRaidDenClosedToday(u8 denId);
bool8 CheckRaidDenClosedToday(void); // special: VAR_0x8004 = denId, returns closed
u8 GetRaidDenStarToday(u8 denId);
u16 GetRaidDenStatePaletteTag(u8 denId);
bool8 GetRaidDenBossToday(u8 denId, u16 *species, u8 *level);
u8 GetRaidDenRecommendedLevel(u8 denId);

// Why the post-win catch phase was skipped (result screen display).
enum RaidCaptureSkipReason
{
    RAID_CAPTURE_NOT_SKIPPED,
    RAID_CAPTURE_SKIPPED_NO_BALLS,
    RAID_CAPTURE_SKIPPED_NO_SPACE,
};

// Battle side.
void PrepareRaidBattle(void); // special: gSpecialVar_0x8004 = denId
bool8 IsRaidBattlePrepared(void);
bool8 IsActiveRaidBoss(enum BattlerId battler);
void ApplyRaidBossHPMultiplier(struct Pokemon *mon);
void ClearRaidBattleState(void);
void SetRaidCaptureSkipReason(enum RaidCaptureSkipReason reason);

// Result side.
void PrepareRaidResult(void); // special: gSpecialVar_0x8004 = caught (1) or not (0)
u16 GetRaidResultSpecies(void);
u8 GetRaidResultStar(void);
bool8 GetRaidResultCaught(void);
enum RaidCaptureSkipReason GetRaidResultCaptureSkipReason(void);
u8 GetRaidRewardCount(void);
const struct RaidRewardEntry *GetRaidReward(u8 index);

// Screens (specials with waitstate=1, see data/specials.inc).
void OpenRaidIntroScreen(void);
void OpenRaidResultScreen(void);

#endif // GUARD_RAID_DEN_H
