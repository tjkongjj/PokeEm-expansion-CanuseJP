// Quest Menu (quest tracker screen and quest state management)
//
// Ported from Pokémon Dreamstone Mysteries by dsmyst
//   https://github.com/dsmyst/dreamstone-mysteries
// Quest system design by Skeli (Pokémon Unbound); decomp implementation
// by pkmnsnfrm. The Dreamstone README invites free use of the repo.
// Changes in this port: UI text translated to Japanese, entry point
// moved from the start menu to the PokéNav (closing the menu returns
// to the PokéNav), script commands replaced with callnative natives,
// and the quest content replaced with a single placeholder quest.

#include "global.h"
#include "strings.h"
#include "bg.h"
#include "data.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "item.h"
#include "item_icon.h"
#include "item_menu.h"
#include "item_menu_icons.h"
#include "list_menu.h"
#include "item_use.h"
#include "main.h"
#include "malloc.h"
#include "money.h"
#include "menu.h"
#include "menu_helpers.h"
#include "palette.h"
#include "party_menu.h"
#include "scanline_effect.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text_window.h"
#include "quests.h"
#include "overworld.h"
#include "pokedex.h"
#include "constants/game_stat.h"
#include "pokenav.h"
#include "script.h"
#include "event_data.h"
#include "constants/items.h"
#include "constants/battle_frontier.h"
#include "constants/field_weather.h"
#include "constants/songs.h"
#include "constants/rgb.h"
#include "constants/event_objects.h"
#include "event_object_movement.h"
#include "pokemon_icon.h"

#include "random.h"

#define tPageItems      data[4]
#define tItemPcParam    data[6]

struct QuestMenuResources
{
	MainCallback savedCallback;
	u8 moveModeOrigPos;
	u8 spriteIconSlot;
	u16 oldPaletteTag;
	u8 maxShowed;
	u8 nItems;
	u8 scrollIndicatorArrowPairId;
	s16 data[3];
	u8 filterMode;
	u8 parentQuest;
	bool8 restoreCursor;
	u8 sortedList[QUEST_COUNT];
};

struct QuestMenuStaticResources
{
	MainCallback savedCallback;
	u16 scroll;
	u16 row;
	u8 initialized;
	u16 storedScrollOffset;
	u16 storedRowPosition;
};

// RAM
EWRAM_DATA static struct QuestMenuResources *sStateDataPtr = NULL;
EWRAM_DATA static u8 *sBg1TilemapBuffer = NULL;
EWRAM_DATA static struct ListMenuItem *sListMenuItems = NULL;
EWRAM_DATA static struct QuestMenuStaticResources sListMenuState = {0};
EWRAM_DATA static u8 sItemMenuIconSpriteIds[12] = {0};        // from pokefirered src/item_menu_icons.c
EWRAM_DATA static void *questNamePointer = NULL;
EWRAM_DATA static u8 **questNameArray = NULL;

// This File's Functions
void CB2_InitQuestMenu(void);
void QuestMenu_Init(u8 a0, MainCallback callback);
static void QuestMenu_EnsureSaveDataInitialized(void);
static void MainCB(void);
static void VBlankCB(void);
static void RunSetup(void);

static bool8 SetupGraphics(void);
static bool8 LoadGraphics(void);
static void QuestMenu_InitWindows(void);
static bool8 InitBackgrounds(void);
static void InitItems(void);
static bool8 AllocateResourcesForListMenu(void);
static void AllocateMemoryForArray();
static void PlaceTopMenuScrollIndicatorArrows(void);
static void SetInitializedFlag(u8 a0);

static u8 GetCursorPosition(void);
static void SetCursorPosition(void);
static void SetScrollPosition(void);
static bool8 IfScrollIsOutOfBounds(void);
static bool8 IfRowIsOutOfBounds(void);
static void SaveScrollAndRow(s16 *data);

static void ClearModeOnStartup(void);
static u8 ManageMode(u8 action);
static u8 ToggleAlphaMode(u8 mode);
static u8 ToggleSubquestMode(u8 mode);
static u8 IncrementMode(u8 mode);
static bool8 IsSubquestMode(void);
static bool8 IsNotFilteredMode(void);
static bool8 IsAlphaMode(void);

static void BuildMenuTemplate(void);
static u8 GetModeAndGenerateList();
static u8 CountNumberListRows();
static u8 *DefineQuestOrder();
static u8 GenerateSubquestList();
static u8 GenerateList(bool8 isFiltered);
static void AssignCancelNameAndId(u8 numRow);

static u8 CountUnlockedQuests(void);
static u8 CountInactiveQuests(void);
static u8 CountActiveQuests(void);
static u8 CountRewardQuests(void);
static u8 CountCompletedQuests(void);
static u8 CountFavoriteQuests(void);

static void PopulateEmptyRow(u8 countQuest);
static void PrependQuestNumber(u8 countQuest);
static void SetFavoriteQuest(u8 countQuest);
static void PopulateQuestName(u8 countQuest);
static void PopulateSubquestName(u8 parentQuest, u8 countQuest);
static void PopulateListRowNameAndId(u8 row, u8 countQuest);
static bool8 DoesQuestHaveChildrenAndNotInactive(u16 itemId);
static void AddSubQuestButton(u8 countQuest);

static void QuestMenu_AddTextPrinterParameterized(u8 windowId, u8 fontId,
            const u8 *str, u8 x, u8 y, u8 letterSpacing, u8 lineSpacing, u8 speed,
            u8 colorIdx);

static void MoveCursorFunc(s32 itemIndex, bool8 onInit,
                           struct ListMenu *list);
static void PlayCursorSound(bool8 firstRun);
static void PrintDetailsForCancel();
static void GenerateAndPrintQuestDetails(s32 questId);
static void GenerateQuestLocation(s32 questId);
static void PrintQuestLocation(s32 questId);
static void GenerateQuestFlavorText(s32 questId);
static void UpdateQuestFlavorText(s32 questId);
static void BuildRewardClaimText(u8 questId);
static void PrintQuestFlavorText(s32 questId);

static bool8 IsQuestUnlocked(s32 questId);
static bool8 IsQuestActiveState(s32 questId);
static bool8 IsQuestInactiveState(s32 questId);
static bool8 IsQuestRewardState(s32 questId);
static bool8 IsQuestCompletedState(s32 questId);
static bool8 IsSubquestCompletedState(s32 questId);

static void DetermineSpriteType(s32 questId);
static void QuestMenu_CreateSprite(u16 itemId, u8 idx, u8 spriteType);
static void ResetSpriteState(void);
static void QuestMenu_DestroySprite(u8 idx);

static void GenerateStateAndPrint(u8 windowId, u32 itemId, u8 y);
static u8 GenerateSubquestState(u8 questId);
static u8 GenerateQuestState(u8 questId);
static void PrintQuestState(u8 windowId, u8 y, u8 colorIndex);

static void GenerateAndPrintHeader(void);
static void GenerateDenominatorNumQuests(void);
static void GenerateNumeratorNumQuests(void);
static void GenerateMenuContext(void);
static void PrintNumQuests(void);
static void PrintMenuContext(void);
static void PrintTypeFilterButton(void);

static void Task_Main(u8 taskId);
static void ManageFavorites(u8 index);
static void Task_QuestMenuCleanUp(u8 taskId);
static void RestoreSavedScrollAndRow(s16 *data);
static void ResetCursorToTop(s16 *data);
static void QuestMenu_RemoveScrollIndicatorArrowPair(void);
static void EnterSubquestModeAndCleanUp(u8 taskId, s16 *data, s32 input);
static void ChangeModeAndCleanUp(u8 taskId);
static void ToggleAlphaModeAndCleanUp(u8 taskId);
static void ToggleFavoriteAndCleanUp(u8 taskId, u8 selectedQuestId);
static void ClaimQuestRewardAndCleanUp(u8 taskId, s16 *data, u8 questId);
static bool8 CheckSelectedIsCancel(u8 selectedQuestId);
static void ReturnFromSubquestAndCleanUp(u8 taskId);

static void SetGpuRegBaseForFade(void);
static void InitFadeVariables(u8 taskId, u8 blendWeight, u8 frameDelay,
                              u8 frameTimerBase, u8 delta);
static void PrepareFadeOut(u8 taskId);
static bool8 HandleFadeOut(u8 taskId);
static void PrepareFadeIn(u8 taskId);
static bool8 HandleFadeIn(u8 taskId);
static void Task_FadeOut(u8 taskId);
static void Task_FadeIn(u8 taskId);

static void Task_QuestMenuWaitFadeAndBail(u8 taskId);
static void FadeAndBail(void);
static void FreeResources(void);
static void TurnOffQuestMenu(u8 taskId);
static void Task_QuestMenuTurnOff1(u8 taskId);
static void Task_QuestMenuTurnOff2(u8 taskId);

// Tiles, palettes and tilemaps for the Quest Menu
static const u32 sQuestMenuTiles[] =
        INCBIN_U32("graphics/quest_menu/menu.4bpp.lz");
static const u32 sQuestMenuBgPals[] =
        INCBIN_U32("graphics/quest_menu/menu.gbapal");
static const u32 sQuestMenuTilemap[] =
        INCBIN_U32("graphics/quest_menu/menu.bin.lz");

//Strings used for the Quest Menu (translated to Japanese for this port)
static const u8 sText_Empty[] = _("");
static const u8 sText_AllHeader[] = _("{JPN}全てのクエスト");
static const u8 sText_InactiveHeader[] = _("{JPN}未達成のクエスト");
static const u8 sText_ActiveHeader[] = _("{JPN}進行中のクエスト");
static const u8 sText_RewardHeader[] = _("{JPN}達成したクエスト");
static const u8 sText_CompletedHeader[] =
      _("{JPN}完了したクエスト");
static const u8 sText_QuestNumberDisplay[] =
      _("{STR_VAR_1}/{STR_VAR_2}");
static const u8 sText_Unk[] = _("??????");
static const u8 sText_Active[] = _("{JPN}進行中");
static const u8 sText_Reward[] = _("{JPN}達成した");
static const u8 sText_Complete[] = _("{JPN}完了");
static const u8 sText_ShowLocation[] =
      _("{JPN}場所: {STR_VAR_2}");
static const u8 sText_StartForMore[] =
      _("{JPN}STARTで 詳しく");
// Shown for achieved (REWARD) quests; pressing A claims the reward.
// The reward itself is only named in the message shown after claiming.
static const u8 sText_ReturnRecieveReward[] =
      _("{JPN}達成した!\n"
        "{JPN}Aボタンで ほうびを もらう");
// Claim message: {STR_VAR_2} is the composed reward text (item names,
// BP and/or money) built by BuildRewardClaimText.
static const u8 sText_RewardClaim[] =
      _("{JPN}{STR_VAR_2}を\n"
        "{JPN}もらった!");
static const u8 sText_RewardBagFull[] =
      _("{JPN}バッグが いっぱいで\n"
        "{JPN}もらえなかった!");
static const u8 sText_RewardTimes[] = _("×");
static const u8 sText_RewardAnd[] = _("{JPN}と ");
// Connector used between two reward components: the line break keeps
// the claim message inside the flavor window's width.
static const u8 sText_RewardAndNewline[] = _("{JPN}と\n");
static const u8 sText_RewardYen[] = _("{JPN}円");
static const u8 sText_RewardBP[] = _("{JPN}BP");
static const u8 sText_SubQuestButton[] = _(" {A_BUTTON}");
static const u8 sText_Type[] = _("{R_BUTTON}絞り込み");
static const u8 sText_Caught[] = _("{JPN}捕まえた");
static const u8 sText_Found[] = _("{JPN}見つけた");
static const u8 sText_Read[] = _("{JPN}読んだ");
static const u8 sText_Back[] = _("{JPN}戻る");
static const u8 sText_DotSpace[] = _(". ");
static const u8 sText_Close[] = _("{JPN}閉じる");
static const u8 sText_ColorGreen[] = _("{COLOR}{GREEN}");
static const u8 sText_AZ[] = _(" 50音順");

///////////////////////////////////////////////////////////////////////////////
//////////////////////BEGIN ACHIEVEMENT DATA////////////////////////////////

// Achievement-style quest content. All entries are visible and active
// from the start of the game; the checks in sQuestChecks below advance
// them to the achieved (REWARD) state when the quest menu is opened,
// and the rewards in sQuestRewards are claimed there with the A button.
// Edit quest texts here, and the ids in include/constants/quests.h.

static const u8 sText_AchievementDoneDesc[] = _("{JPN}達成した!");

static const u8 sText_MapKanazumi[] = _("{JPN}カナズミシティ");
static const u8 sText_MapMuro[] = _("{JPN}ムロタウン");
static const u8 sText_MapKinsetsu[] = _("{JPN}キンセツシティ");
static const u8 sText_MapFuen[] = _("{JPN}フエンタウン");
static const u8 sText_MapTouka[] = _("{JPN}トウカシティ");
static const u8 sText_MapHiwamaki[] = _("{JPN}ヒワマキシティ");
static const u8 sText_MapTokusane[] = _("{JPN}トクサネシティ");
static const u8 sText_MapRune[] = _("{JPN}ルネシティ");
static const u8 sText_MapFrontier[] = _("{JPN}バトルフロンティア");
static const u8 sText_MapHoenn[] = _("{JPN}ホウエン地方");
static const u8 sText_MapLeague[] = _("{JPN}ポケモンリーグ");

// Badge quests
static const u8 sText_Badge1Name[] = _("{JPN}ストーンバッジ");
static const u8 sText_Badge1Desc[] =
      _("{JPN}カナズミジムの\n"
        "ツツジに 勝利して\n"
        "バッジを 手に入れる");
static const u8 sText_Badge2Name[] = _("{JPN}ナックルバッジ");
static const u8 sText_Badge2Desc[] =
      _("{JPN}ムロジムの\n"
        "トウキに 勝利して\n"
        "バッジを 手に入れる");
static const u8 sText_Badge3Name[] = _("{JPN}ダイナモバッジ");
static const u8 sText_Badge3Desc[] =
      _("{JPN}キンセツジムの\n"
        "テッセンに 勝利して\n"
        "バッジを 手に入れる");
static const u8 sText_Badge4Name[] = _("{JPN}ヒートバッジ");
static const u8 sText_Badge4Desc[] =
      _("{JPN}フエンジムの\n"
        "アスナに 勝利して\n"
        "バッジを 手に入れる");
static const u8 sText_Badge5Name[] = _("{JPN}バランスバッジ");
static const u8 sText_Badge5Desc[] =
      _("{JPN}トウカジムの\n"
        "センリに 勝利して\n"
        "バッジを 手に入れる");
static const u8 sText_Badge6Name[] = _("{JPN}フェザーバッジ");
static const u8 sText_Badge6Desc[] =
      _("{JPN}ヒワマキジムの\n"
        "ナギに 勝利して\n"
        "バッジを 手に入れる");
static const u8 sText_Badge7Name[] = _("{JPN}マインドバッジ");
static const u8 sText_Badge7Desc[] =
      _("{JPN}トクサネジムの\n"
        "フウとランに 勝利して\n"
        "バッジを 手に入れる");
static const u8 sText_Badge8Name[] = _("{JPN}レインバッジ");
static const u8 sText_Badge8Desc[] =
      _("{JPN}ルネジムの\n"
        "アダンに 勝利して\n"
        "バッジを 手に入れる");

// Frontier symbol quests
static const u8 sText_SymbolTowerSilverName[] = _("{JPN}タワーのシルバーシンボル");
static const u8 sText_SymbolTowerGoldName[] = _("{JPN}タワーのゴールドシンボル");
static const u8 sText_SymbolTowerDesc[] =
      _("{JPN}バトルタワーで\n"
        "リラに しょうりして\n"
        "シンボルを てにいれる");
static const u8 sText_SymbolDomeSilverName[] = _("{JPN}ドームのシルバーシンボル");
static const u8 sText_SymbolDomeGoldName[] = _("{JPN}ドームのゴールドシンボル");
static const u8 sText_SymbolDomeDesc[] =
      _("{JPN}バトルドームで\n"
        "ヒースに しょうりして\n"
        "シンボルを てにいれる");
static const u8 sText_SymbolPalaceSilverName[] = _("{JPN}パレスのシルバーシンボル");
static const u8 sText_SymbolPalaceGoldName[] = _("{JPN}パレスのゴールドシンボル");
static const u8 sText_SymbolPalaceDesc[] =
      _("{JPN}バトルパレスで\n"
        "ウコンに しょうりして\n"
        "シンボルを てにいれる");
static const u8 sText_SymbolArenaSilverName[] = _("{JPN}アリーナのシルバーシンボル");
static const u8 sText_SymbolArenaGoldName[] = _("{JPN}アリーナのゴールドシンボル");
static const u8 sText_SymbolArenaDesc[] =
      _("{JPN}バトルアリーナで\n"
        "コゴミに しょうりして\n"
        "シンボルを てにいれる");
static const u8 sText_SymbolFactorySilverName[] = _("{JPN}ファクトリーのシルバーシンボル");
static const u8 sText_SymbolFactoryGoldName[] = _("{JPN}ファクトリーのゴールドシンボル");
static const u8 sText_SymbolFactoryDesc[] =
      _("{JPN}バトルファクトリーで\n"
        "ダツラに しょうりして\n"
        "シンボルを てにいれる");
static const u8 sText_SymbolPikeSilverName[] = _("{JPN}チューブのシルバーシンボル");
static const u8 sText_SymbolPikeGoldName[] = _("{JPN}チューブのゴールドシンボル");
static const u8 sText_SymbolPikeDesc[] =
      _("{JPN}バトルチューブで\n"
        "アザミに しょうりして\n"
        "シンボルを てにいれる");
static const u8 sText_SymbolPyramidSilverName[] = _("{JPN}ピラミッドのシルバーシンボル");
static const u8 sText_SymbolPyramidGoldName[] = _("{JPN}ピラミッドのゴールドシンボル");
static const u8 sText_SymbolPyramidDesc[] =
      _("{JPN}バトルピラミッドで\n"
        "ジンダイに しょうりして\n"
        "シンボルを てにいれる");
static const u8 sText_SymbolAllSilverName[] = _("{JPN}シルバーシンボル全制覇");
static const u8 sText_SymbolAllSilverDesc[] =
      _("{JPN}すべての しせつの\n"
        "シルバーシンボルを あつめる");
static const u8 sText_SymbolAllGoldName[] = _("{JPN}ゴールドシンボル全制覇");
static const u8 sText_SymbolAllGoldDesc[] =
      _("{JPN}すべての しせつの\n"
        "ゴールドシンボルを あつめる");

// Pokedex milestone quests. {STR_VAR_2} is replaced with the current
// number of caught species when the text is generated.
static const u8 sText_Dex30Name[] = _("{JPN}図鑑 30種類");
static const u8 sText_Dex30Desc[] =
      _("{JPN}ポケモンを 30種類\n"
        "捕まえる\n"
        "{STR_VAR_2}/30");
static const u8 sText_Dex50Name[] = _("{JPN}図鑑 50種類");
static const u8 sText_Dex50Desc[] =
      _("{JPN}ポケモンを 50種類\n"
        "捕まえる\n"
        "{STR_VAR_2}/50");
static const u8 sText_Dex100Name[] = _("{JPN}図鑑 100種類");
static const u8 sText_Dex100Desc[] =
      _("{JPN}ポケモンを 100種類\n"
        "捕まえる\n"
        "{STR_VAR_2}/100");
static const u8 sText_Dex200Name[] = _("{JPN}図鑑 200種類");
static const u8 sText_Dex200Desc[] =
      _("{JPN}ポケモンを 200種類\n"
        "捕まえる\n"
        "{STR_VAR_2}/200");
static const u8 sText_Dex300Name[] = _("{JPN}図鑑 300種類");
static const u8 sText_Dex300Desc[] =
      _("{JPN}ポケモンを 300種類\n"
        "捕まえる\n"
        "{STR_VAR_2}/300");
static const u8 sText_Dex500Name[] = _("{JPN}図鑑 500種類");
static const u8 sText_Dex500Desc[] =
      _("{JPN}ポケモンを 500種類\n"
        "捕まえる\n"
        "{STR_VAR_2}/500");
static const u8 sText_Dex750Name[] = _("{JPN}図鑑 750種類");
static const u8 sText_Dex750Desc[] =
      _("{JPN}ポケモンを 750種類\n"
        "捕まえる\n"
        "{STR_VAR_2}/750");
static const u8 sText_Dex1025Name[] = _("{JPN}図鑑 完成");
static const u8 sText_Dex1025Desc[] =
      _("{JPN}ポケモンを 1025種類\n"
        "捕まえる\n"
        "{STR_VAR_2}/1025");

// Hall of Fame quests. {STR_VAR_2} is the number of Hall of Fame entries.
static const u8 sText_Hof1Name[] = _("{JPN}殿堂入り");
static const u8 sText_Hof1Desc[] =
      _("{JPN}ポケモンリーグで\n"
        "優勝する\n"
        "{STR_VAR_2}/1");
static const u8 sText_Hof5Name[] = _("{JPN}殿堂入り 5回");
static const u8 sText_Hof5Desc[] =
      _("{JPN}ポケモンリーグで\n"
        "5回 優勝する\n"
        "{STR_VAR_2}/5");
static const u8 sText_Hof20Name[] = _("{JPN}殿堂入り 20回");
static const u8 sText_Hof20Desc[] =
      _("{JPN}ポケモンリーグで\n"
        "20回 優勝する\n"
        "{STR_VAR_2}/20");

//Declaration of subquest structures. Achievements have no subquests;
// this dummy table only keeps the subquest pointers valid.
#define sub_quest(i, n, d, m, s, st, t) {.id = i, .name = n, .desc = d, .map = m, .sprite = s, .spritetype = st, .type = t}
static const struct SubQuest sSubQuestsDummy[SUB_QUEST_COUNT] =
{
	sub_quest(
	      SUB_QUEST_DUMMY,
	      sText_Empty,
	      sText_Empty,
	      sText_Empty,
	      OBJ_EVENT_GFX_WALLY,
	      OBJECT,
	      sText_Empty
	),
};

////////////////////////END SUBQUEST CUSTOMIZATION/////////////////////////////
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
////////////////////////BEGIN QUEST CUSTOMIZATION//////////////////////////////

//Declaration of side quest structures. Edits to quests are made here.
#define side_quest(n, d, dd, m, s, st, sq, ns) {.name = n, .desc = d, .donedesc = dd, .map = m, .sprite = s, .spritetype = st, .subquests = sq, .numSubquests = ns}
static const struct SideQuest sSideQuests[QUEST_COUNT] =
{
	side_quest(sText_Badge1Name, sText_Badge1Desc, sText_AchievementDoneDesc, sText_MapKanazumi, SPECIES_NOSEPASS, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Badge2Name, sText_Badge2Desc, sText_AchievementDoneDesc, sText_MapMuro, SPECIES_MAKUHITA, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Badge3Name, sText_Badge3Desc, sText_AchievementDoneDesc, sText_MapKinsetsu, SPECIES_MANECTRIC, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Badge4Name, sText_Badge4Desc, sText_AchievementDoneDesc, sText_MapFuen, SPECIES_TORKOAL, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Badge5Name, sText_Badge5Desc, sText_AchievementDoneDesc, sText_MapTouka, SPECIES_SLAKING, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Badge6Name, sText_Badge6Desc, sText_AchievementDoneDesc, sText_MapHiwamaki, SPECIES_ALTARIA, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Badge7Name, sText_Badge7Desc, sText_AchievementDoneDesc, sText_MapTokusane, SPECIES_SOLROCK, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Badge8Name, sText_Badge8Desc, sText_AchievementDoneDesc, sText_MapRune, SPECIES_MILOTIC, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_SymbolTowerSilverName, sText_SymbolTowerDesc, sText_AchievementDoneDesc, sText_MapFrontier, SPECIES_ENTEI, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_SymbolTowerGoldName, sText_SymbolTowerDesc, sText_AchievementDoneDesc, sText_MapFrontier, SPECIES_ENTEI, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_SymbolDomeSilverName, sText_SymbolDomeDesc, sText_AchievementDoneDesc, sText_MapFrontier, SPECIES_SALAMENCE, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_SymbolDomeGoldName, sText_SymbolDomeDesc, sText_AchievementDoneDesc, sText_MapFrontier, SPECIES_SALAMENCE, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_SymbolPalaceSilverName, sText_SymbolPalaceDesc, sText_AchievementDoneDesc, sText_MapFrontier, SPECIES_SUICUNE, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_SymbolPalaceGoldName, sText_SymbolPalaceDesc, sText_AchievementDoneDesc, sText_MapFrontier, SPECIES_SUICUNE, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_SymbolArenaSilverName, sText_SymbolArenaDesc, sText_AchievementDoneDesc, sText_MapFrontier, SPECIES_HERACROSS, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_SymbolArenaGoldName, sText_SymbolArenaDesc, sText_AchievementDoneDesc, sText_MapFrontier, SPECIES_HERACROSS, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_SymbolFactorySilverName, sText_SymbolFactoryDesc, sText_AchievementDoneDesc, sText_MapFrontier, SPECIES_PORYGON, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_SymbolFactoryGoldName, sText_SymbolFactoryDesc, sText_AchievementDoneDesc, sText_MapFrontier, SPECIES_PORYGON, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_SymbolPikeSilverName, sText_SymbolPikeDesc, sText_AchievementDoneDesc, sText_MapFrontier, SPECIES_SEVIPER, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_SymbolPikeGoldName, sText_SymbolPikeDesc, sText_AchievementDoneDesc, sText_MapFrontier, SPECIES_SEVIPER, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_SymbolPyramidSilverName, sText_SymbolPyramidDesc, sText_AchievementDoneDesc, sText_MapFrontier, SPECIES_REGIROCK, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_SymbolPyramidGoldName, sText_SymbolPyramidDesc, sText_AchievementDoneDesc, sText_MapFrontier, SPECIES_REGIROCK, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_SymbolAllSilverName, sText_SymbolAllSilverDesc, sText_AchievementDoneDesc, sText_MapFrontier, SPECIES_REGISTEEL, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_SymbolAllGoldName, sText_SymbolAllGoldDesc, sText_AchievementDoneDesc, sText_MapFrontier, SPECIES_HO_OH, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Dex30Name, sText_Dex30Desc, sText_AchievementDoneDesc, sText_MapHoenn, SPECIES_PIKACHU, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Dex50Name, sText_Dex50Desc, sText_AchievementDoneDesc, sText_MapHoenn, SPECIES_EEVEE, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Dex100Name, sText_Dex100Desc, sText_AchievementDoneDesc, sText_MapHoenn, SPECIES_SNORLAX, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Dex200Name, sText_Dex200Desc, sText_AchievementDoneDesc, sText_MapHoenn, SPECIES_LAPRAS, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Dex300Name, sText_Dex300Desc, sText_AchievementDoneDesc, sText_MapHoenn, SPECIES_DITTO, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Dex500Name, sText_Dex500Desc, sText_AchievementDoneDesc, sText_MapHoenn, SPECIES_PORYGON2, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Dex750Name, sText_Dex750Desc, sText_AchievementDoneDesc, sText_MapHoenn, SPECIES_MEWTWO, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Dex1025Name, sText_Dex1025Desc, sText_AchievementDoneDesc, sText_MapHoenn, SPECIES_MEW, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Hof1Name, sText_Hof1Desc, sText_AchievementDoneDesc, sText_MapLeague, SPECIES_METAGROSS, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Hof5Name, sText_Hof5Desc, sText_AchievementDoneDesc, sText_MapLeague, SPECIES_METAGROSS, PKMN, sSubQuestsDummy, 0),
	side_quest(sText_Hof20Name, sText_Hof20Desc, sText_AchievementDoneDesc, sText_MapLeague, SPECIES_METAGROSS, PKMN, sSubQuestsDummy, 0),
};
////////////////////////END QUEST CUSTOMIZATION////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

// Achievement checks, parallel to sSideQuests. When the quest menu
// opens, QuestMenu_CheckAchievements advances every active quest whose
// progress has reached its goal to the achieved (REWARD) state.
#define QUEST_CHECK_NONE       0
#define QUEST_CHECK_FLAG       1 // target = flag id, goal is ignored (1)
#define QUEST_CHECK_GAME_STAT  2 // target = GAME_STAT_* id
#define QUEST_CHECK_DEX_CAUGHT 3 // target is ignored, goal = species count

struct QuestCheck
{
	u8 type;
	u16 target;
	u32 goal;
};

static const struct QuestCheck sQuestChecks[QUEST_COUNT] =
{
	[QUEST_BADGE_1] = {QUEST_CHECK_FLAG, FLAG_BADGE01_GET, 1},
	[QUEST_BADGE_2] = {QUEST_CHECK_FLAG, FLAG_BADGE02_GET, 1},
	[QUEST_BADGE_3] = {QUEST_CHECK_FLAG, FLAG_BADGE03_GET, 1},
	[QUEST_BADGE_4] = {QUEST_CHECK_FLAG, FLAG_BADGE04_GET, 1},
	[QUEST_BADGE_5] = {QUEST_CHECK_FLAG, FLAG_BADGE05_GET, 1},
	[QUEST_BADGE_6] = {QUEST_CHECK_FLAG, FLAG_BADGE06_GET, 1},
	[QUEST_BADGE_7] = {QUEST_CHECK_FLAG, FLAG_BADGE07_GET, 1},
	[QUEST_BADGE_8] = {QUEST_CHECK_FLAG, FLAG_BADGE08_GET, 1},
	[QUEST_SYMBOL_TOWER_SILVER] = {QUEST_CHECK_FLAG, FLAG_SYS_TOWER_SILVER, 1},
	[QUEST_SYMBOL_TOWER_GOLD] = {QUEST_CHECK_FLAG, FLAG_SYS_TOWER_GOLD, 1},
	[QUEST_SYMBOL_DOME_SILVER] = {QUEST_CHECK_FLAG, FLAG_SYS_DOME_SILVER, 1},
	[QUEST_SYMBOL_DOME_GOLD] = {QUEST_CHECK_FLAG, FLAG_SYS_DOME_GOLD, 1},
	[QUEST_SYMBOL_PALACE_SILVER] = {QUEST_CHECK_FLAG, FLAG_SYS_PALACE_SILVER, 1},
	[QUEST_SYMBOL_PALACE_GOLD] = {QUEST_CHECK_FLAG, FLAG_SYS_PALACE_GOLD, 1},
	[QUEST_SYMBOL_ARENA_SILVER] = {QUEST_CHECK_FLAG, FLAG_SYS_ARENA_SILVER, 1},
	[QUEST_SYMBOL_ARENA_GOLD] = {QUEST_CHECK_FLAG, FLAG_SYS_ARENA_GOLD, 1},
	[QUEST_SYMBOL_FACTORY_SILVER] = {QUEST_CHECK_FLAG, FLAG_SYS_FACTORY_SILVER, 1},
	[QUEST_SYMBOL_FACTORY_GOLD] = {QUEST_CHECK_FLAG, FLAG_SYS_FACTORY_GOLD, 1},
	[QUEST_SYMBOL_PIKE_SILVER] = {QUEST_CHECK_FLAG, FLAG_SYS_PIKE_SILVER, 1},
	[QUEST_SYMBOL_PIKE_GOLD] = {QUEST_CHECK_FLAG, FLAG_SYS_PIKE_GOLD, 1},
	[QUEST_SYMBOL_PYRAMID_SILVER] = {QUEST_CHECK_FLAG, FLAG_SYS_PYRAMID_SILVER, 1},
	[QUEST_SYMBOL_PYRAMID_GOLD] = {QUEST_CHECK_FLAG, FLAG_SYS_PYRAMID_GOLD, 1},
	[QUEST_SYMBOL_ALL_SILVER] = {QUEST_CHECK_FLAG, FLAG_COLLECTED_ALL_SILVER_SYMBOLS, 1},
	[QUEST_SYMBOL_ALL_GOLD] = {QUEST_CHECK_FLAG, FLAG_COLLECTED_ALL_GOLD_SYMBOLS, 1},
	[QUEST_DEX_30] = {QUEST_CHECK_DEX_CAUGHT, 0, 30},
	[QUEST_DEX_50] = {QUEST_CHECK_DEX_CAUGHT, 0, 50},
	[QUEST_DEX_100] = {QUEST_CHECK_DEX_CAUGHT, 0, 100},
	[QUEST_DEX_200] = {QUEST_CHECK_DEX_CAUGHT, 0, 200},
	[QUEST_DEX_300] = {QUEST_CHECK_DEX_CAUGHT, 0, 300},
	[QUEST_DEX_500] = {QUEST_CHECK_DEX_CAUGHT, 0, 500},
	[QUEST_DEX_750] = {QUEST_CHECK_DEX_CAUGHT, 0, 750},
	[QUEST_DEX_1025] = {QUEST_CHECK_DEX_CAUGHT, 0, 1025},
	[QUEST_HOF_1] = {QUEST_CHECK_GAME_STAT, GAME_STAT_ENTERED_HOF, 1},
	[QUEST_HOF_5] = {QUEST_CHECK_GAME_STAT, GAME_STAT_ENTERED_HOF, 5},
	[QUEST_HOF_20] = {QUEST_CHECK_GAME_STAT, GAME_STAT_ENTERED_HOF, 20},
};

// Rewards for the achievement quests, claimed in the quest menu once a
// quest reaches the REWARD state. item2 is ITEM_NONE when the reward
// has a single item (or none); money and bp are 0 when absent.
struct QuestReward
{
	u16 item1;
	u8 count1;
	u16 item2;
	u8 count2;
	u32 money;
	u16 bp;
};

static const struct QuestReward sQuestRewards[QUEST_COUNT] =
{
	[QUEST_BADGE_1] = {ITEM_POKE_BALL, 10, ITEM_NONE, 0, 0},
	[QUEST_BADGE_2] = {ITEM_GREAT_BALL, 10, ITEM_NONE, 0, 0},
	[QUEST_BADGE_3] = {ITEM_ULTRA_BALL, 5, ITEM_NONE, 0, 0},
	[QUEST_BADGE_4] = {ITEM_REVIVE, 3, ITEM_NONE, 0, 0},
	[QUEST_BADGE_5] = {ITEM_NONE, 0, ITEM_NONE, 0, 5000},
	[QUEST_BADGE_6] = {ITEM_HYPER_POTION, 5, ITEM_NONE, 0, 0},
	[QUEST_BADGE_7] = {ITEM_PP_UP, 1, ITEM_NONE, 0, 0},
	[QUEST_BADGE_8] = {ITEM_RARE_CANDY, 2, ITEM_NONE, 0, 0},
	[QUEST_SYMBOL_TOWER_SILVER] = {ITEM_NONE, 0, ITEM_NONE, 0, 0, 64},
	[QUEST_SYMBOL_TOWER_GOLD] = {ITEM_RARE_CANDY, 3, ITEM_NONE, 0, 0, 128},
	[QUEST_SYMBOL_DOME_SILVER] = {ITEM_NONE, 0, ITEM_NONE, 0, 0, 64},
	[QUEST_SYMBOL_DOME_GOLD] = {ITEM_RARE_CANDY, 3, ITEM_NONE, 0, 0, 128},
	[QUEST_SYMBOL_PALACE_SILVER] = {ITEM_NONE, 0, ITEM_NONE, 0, 0, 64},
	[QUEST_SYMBOL_PALACE_GOLD] = {ITEM_RARE_CANDY, 3, ITEM_NONE, 0, 0, 128},
	[QUEST_SYMBOL_ARENA_SILVER] = {ITEM_NONE, 0, ITEM_NONE, 0, 0, 64},
	[QUEST_SYMBOL_ARENA_GOLD] = {ITEM_RARE_CANDY, 3, ITEM_NONE, 0, 0, 128},
	[QUEST_SYMBOL_FACTORY_SILVER] = {ITEM_NONE, 0, ITEM_NONE, 0, 0, 64},
	[QUEST_SYMBOL_FACTORY_GOLD] = {ITEM_RARE_CANDY, 3, ITEM_NONE, 0, 0, 128},
	[QUEST_SYMBOL_PIKE_SILVER] = {ITEM_NONE, 0, ITEM_NONE, 0, 0, 64},
	[QUEST_SYMBOL_PIKE_GOLD] = {ITEM_RARE_CANDY, 3, ITEM_NONE, 0, 0, 128},
	[QUEST_SYMBOL_PYRAMID_SILVER] = {ITEM_NONE, 0, ITEM_NONE, 0, 0, 64},
	[QUEST_SYMBOL_PYRAMID_GOLD] = {ITEM_RARE_CANDY, 3, ITEM_NONE, 0, 0, 128},
	[QUEST_SYMBOL_ALL_SILVER] = {ITEM_RARE_CANDY, 5, ITEM_NONE, 0, 0, 200},
	[QUEST_SYMBOL_ALL_GOLD] = {ITEM_LUCKY_EGG, 1, ITEM_RARE_CANDY, 10, 0, 400},
	[QUEST_DEX_30] = {ITEM_POKE_BALL, 20, ITEM_CATCHING_CHARM, 1, 0},
	[QUEST_DEX_50] = {ITEM_GREAT_BALL, 20, ITEM_NONE, 0, 0},
	[QUEST_DEX_100] = {ITEM_ULTRA_BALL, 20, ITEM_EXP_CHARM, 1, 0},
	[QUEST_DEX_200] = {ITEM_MASTER_BALL, 1, ITEM_NONE, 0, 30000},
	[QUEST_DEX_300] = {ITEM_BEAST_BALL, 20, ITEM_OVAL_CHARM, 1, 0},
	[QUEST_DEX_500] = {ITEM_PREMIER_BALL, 20, ITEM_NONE, 0, 0},
	[QUEST_DEX_750] = {ITEM_LUXURY_BALL, 20, ITEM_SHINY_CHARM, 1, 0},
	[QUEST_DEX_1025] = {ITEM_MASTER_BALL, 10, ITEM_NONE, 0, 90000},
	[QUEST_HOF_1] = {ITEM_NONE, 0, ITEM_NONE, 0, 10000},
	[QUEST_HOF_5] = {ITEM_RARE_CANDY, 5, ITEM_NONE, 0, 0},
	[QUEST_HOF_20] = {ITEM_NUGGET, 3, ITEM_PP_MAX, 1, 0},
};

// While sRewardMessageQuestId matches the selected quest, the flavor
// text area shows the result of the last claim attempt (the obtained
// reward, or a bag-full notice) instead of the usual state text.
static s16 sRewardMessageQuestId;
static bool8 sRewardMessageActive;
static bool8 sRewardMessageBagFull;

static u32 QuestMenu_GetQuestProgress(u8 quest)
{
	switch (sQuestChecks[quest].type)
	{
		case QUEST_CHECK_FLAG:
			return FlagGet(sQuestChecks[quest].target) ? 1 : 0;
		case QUEST_CHECK_GAME_STAT:
			return GetGameStat(sQuestChecks[quest].target);
		case QUEST_CHECK_DEX_CAUGHT:
			return GetNationalPokedexCount(FLAG_GET_CAUGHT);
	}
	return 0;
}

static void QuestMenu_CheckAchievements(void)
{
	u8 i;

	for (i = 0; i < QUEST_COUNT; i++)
	{
		if (sQuestChecks[i].type == QUEST_CHECK_NONE)
			continue;
		if (!QuestMenu_GetSetQuestState(i, FLAG_GET_ACTIVE))
			continue;
		if (QuestMenu_GetQuestProgress(i) >= sQuestChecks[i].goal)
		{
			QuestMenu_GetSetQuestState(i, FLAG_SET_REWARD);
			QuestMenu_GetSetQuestState(i, FLAG_REMOVE_ACTIVE);
		}
	}
}
///////////////////////////////////////////////////////////////////////////////

//BG layer defintions
static const struct BgTemplate sQuestMenuBgTemplates[2] =
{
	{
		//All text and content is loaded to this window
		.bg = 0,
		.charBaseIndex = 0,
		.mapBaseIndex = 31,
		.priority = 1
	},
	{
		///Backgrounds and UI elements are loaded to this window
		.bg = 1,
		.charBaseIndex = 3,
		.mapBaseIndex = 30,
		.priority = 2
	}
};

//Window definitions
static const struct WindowTemplate sQuestMenuHeaderWindowTemplates[] =
{
	{
		//0: Content window
		.bg = 0,
		.tilemapLeft = 0,
		.tilemapTop = 2,
		.width = 30,
		.height = 8,
		.paletteNum = 15,
		.baseBlock = 1
	},
	{
		//1: Footer window
		.bg = 0,
		.tilemapLeft = 0,
		.tilemapTop = 12,
		.width = 30,
		.height = 12,
		.paletteNum = 15,
		.baseBlock = 361
	},
	{
		// 2: Header window
		.bg = 0,
		.tilemapLeft = 0,
		.tilemapTop = 0,
		.width = 30,
		.height = 2,
		.paletteNum = 15,
		.baseBlock = 721
	},
	DUMMY_WIN_TEMPLATE
};

//Font color combinations for printed text
static const u8 sQuestMenuWindowFontColors[][4] =
{
	{
		//Header of Quest Menu
		TEXT_COLOR_TRANSPARENT,
		TEXT_COLOR_DARK_GRAY,
		TEXT_COLOR_TRANSPARENT
	},
	{
		//Reward state progress indicator
		TEXT_COLOR_TRANSPARENT,
		TEXT_COLOR_RED,
		TEXT_COLOR_TRANSPARENT
	},
	{
		//Done state progress indicator
		TEXT_COLOR_TRANSPARENT,
		TEXT_COLOR_GREEN,
		TEXT_COLOR_TRANSPARENT
	},
	{
		//Active state progress indicator
		TEXT_COLOR_TRANSPARENT,
		TEXT_COLOR_BLUE,
		TEXT_COLOR_TRANSPARENT
	},
	{
		//Footer flavor text
		TEXT_COLOR_TRANSPARENT,
		TEXT_COLOR_WHITE,
		TEXT_COLOR_TRANSPARENT
	},
};

//Functions begin here

//ported from firered by ghoulslash
void QuestMenu_Init(u8 a0, MainCallback callback)
{
	u8 i;

	QuestMenu_EnsureSaveDataInitialized();
	QuestMenu_CheckAchievements();

	if (a0 >= 2)
	{
		SetMainCallback2(callback);
		return;
	}

	if ((sStateDataPtr = Alloc(sizeof(struct QuestMenuResources))) == NULL)
	{
		SetMainCallback2(callback);
		return;
	}

	if (a0 != 1)
	{
		sListMenuState.savedCallback = callback;
		sListMenuState.scroll = sListMenuState.row = 0;
	}

	sStateDataPtr->moveModeOrigPos = 0xFF;
	sStateDataPtr->spriteIconSlot = 0;
	sStateDataPtr->scrollIndicatorArrowPairId = 0xFF;
	sStateDataPtr->savedCallback = 0;
	for (i = 0; i < 3; i++)
	{
		sStateDataPtr->data[i] = 0;
	}

	SetMainCallback2(RunSetup);
}

static void MainCB(void)
{
	RunTasks();
	AnimateSprites();
	BuildOamBuffer();
	DoScheduledBgTilemapCopiesToVram();
	UpdatePaletteFade();
}

static void VBlankCB(void)
{
	LoadOam();
	ProcessSpriteCopyRequests();
	TransferPlttBuffer();
}

static void RunSetup(void)
{
	while (1)
	{
		if (SetupGraphics() == TRUE)
		{
			break;
		}
	}
}

static bool8 SetupGraphics(void)
{
	u8 taskId;
	switch (gMain.state)
	{
		case 0:
			SetVBlankHBlankCallbacksToNull();
			ClearScheduledBgCopiesToVram();
			gMain.state++;
			break;
		case 1:
			ScanlineEffect_Stop();
			gMain.state++;
			break;
		case 2:
			FreeAllSpritePalettes();
			gMain.state++;
			break;
		case 3:
			ResetPaletteFade();
			gMain.state++;
			break;
		case 4:
			ResetSpriteData();
			gMain.state++;
			break;
		case 5:
			ResetSpriteState();
			gMain.state++;
			break;
		case 6:
			ResetTasks();
			gMain.state++;
			break;
		case 7:
			if (InitBackgrounds())
			{
				sStateDataPtr->data[0] = 0;
				gMain.state++;
			}
			else
			{
				FadeAndBail();
				return TRUE;
			}
			break;
		case 8:
			if (LoadGraphics() == TRUE)
			{
				gMain.state++;
			}
			break;
		case 9:
			QuestMenu_InitWindows();
			gMain.state++;
			break;
		case 10:
			ClearModeOnStartup();
			InitItems();
			SetCursorPosition();
			SetScrollPosition();
			gMain.state++;
			break;
		case 11:
			if (AllocateResourcesForListMenu())
			{
				gMain.state++;
			}
			else
			{
				FadeAndBail();
				return TRUE;
			}
			break;
		case 12:
			AllocateMemoryForArray();
			BuildMenuTemplate();
			gMain.state++;
			break;
		case 13:
			GenerateAndPrintHeader();
			gMain.state++;
			break;
		case 14:
			gMain.state++;
			break;
		case 15:
			taskId = CreateTask(Task_Main, 0);
			gTasks[taskId].data[0] = ListMenuInit(&gMultiuseListMenuTemplate,
			                                      sListMenuState.scroll,
			                                      sListMenuState.row);
			gMain.state++;
			break;
		case 16:
			PlaceTopMenuScrollIndicatorArrows();
			gMain.state++;
			break;
		case 17:
			gMain.state++;
			break;
		case 18:
			if (sListMenuState.initialized == 1)
			{
				BlendPalettes(0xFFFFFFFF, 16, RGB_BLACK);
			}
			gMain.state++;
			break;
		case 19:
			if (sListMenuState.initialized == 1)
			{
				BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB_BLACK);
			}
			else
			{

				BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB_BLACK);
				SetInitializedFlag(1);
			}
			gMain.state++;
			break;
		default:
			SetVBlankCallback(VBlankCB);
			SetMainCallback2(MainCB);
			return TRUE;
	}
	return FALSE;
}

static bool8 LoadGraphics(void)
{
	switch (sStateDataPtr->data[0])
	{
		case 0:
			ResetTempTileDataBuffers();
			DecompressAndCopyTileDataToVram(1, sQuestMenuTiles, 0, 0, 0);
			sStateDataPtr->data[0]++;
			break;
		case 1:
			if (FreeTempTileDataBuffersIfPossible() != TRUE)
			{
				DecompressDataWithHeaderWram(sQuestMenuTilemap, sBg1TilemapBuffer);
				sStateDataPtr->data[0]++;
			}
			break;
		case 2:
			LoadPalette((const u16 *)sQuestMenuBgPals, BG_PLTT_ID(0), 0x20);
			sStateDataPtr->data[0]++;
			break;
		case 3:
			sStateDataPtr->data[0]++;
			break;
		default:
			sStateDataPtr->data[0] = 0;
			return TRUE;
	}
	return FALSE;
}

static void QuestMenu_InitWindows(void)
{
	u8 i;

	InitWindows(sQuestMenuHeaderWindowTemplates);
	DeactivateAllTextPrinters();

	for (i = 0; i < 3; i++)
	{
		FillWindowPixelBuffer(i, 0x00);
		PutWindowTilemap(i);
	}

	ScheduleBgCopyTilemapToVram(0);
}

static bool8 InitBackgrounds(void)
{
	sBg1TilemapBuffer = Alloc(0x800);
	if (sBg1TilemapBuffer == NULL)
	{
		return FALSE;
	}

	memset(sBg1TilemapBuffer, 0, 0x800);
	ResetBgsAndClearDma3BusyFlags(0);
	InitBgsFromTemplates(0, sQuestMenuBgTemplates,
	                     NELEMS(sQuestMenuBgTemplates));
	SetBgTilemapBuffer(1, sBg1TilemapBuffer);
	ScheduleBgCopyTilemapToVram(1);
	SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
	SetGpuReg(REG_OFFSET_BLDCNT, 0);
	ShowBg(0);
	ShowBg(1);
	return TRUE;
}

static void InitItems(void)
{
	sStateDataPtr->nItems = (CountNumberListRows()) - 1;

	sStateDataPtr->maxShowed = sStateDataPtr->nItems + 1 <= 4 ?
	                           sStateDataPtr->nItems + 1 : 4;
}

#define try_alloc(ptr__, size) ({ \
		void ** ptr = (void **)&(ptr__);             \
		*ptr = Alloc(size);                 \
		if (*ptr == NULL)                   \
		{                                   \
			FreeResources();                  \
			FadeAndBail();                  \
			return FALSE;                   \
		}                                   \
	})

static bool8 AllocateResourcesForListMenu(void)
{
	try_alloc(sListMenuItems,
	          sizeof(struct ListMenuItem) * CountNumberListRows() + 1);
	return TRUE;
}

void AllocateMemoryForArray(void)
{
	u8 i;
	u8 allocateRows = QUEST_ARRAY_COUNT + 1;

	questNameArray = Alloc(sizeof(void *) * allocateRows);

	for (i = 0; i < allocateRows; i++)
	{
		questNameArray[i] = Alloc(sizeof(u8) * 32);
	}
}

static void PlaceTopMenuScrollIndicatorArrows(void)
{
	u8 listSize = CountNumberListRows();

	if (listSize < sStateDataPtr->maxShowed)
	{
		listSize = sStateDataPtr->maxShowed;
	}

	sStateDataPtr->scrollIndicatorArrowPairId =
	      AddScrollIndicatorArrowPairParameterized(2, 94, 8, 90,
	                  (listSize - sStateDataPtr->maxShowed), 110, 110, &sListMenuState.scroll);
}

static void SetInitializedFlag(u8 a0)
{
	sListMenuState.initialized = a0;
}

static u8 GetCursorPosition(void)
{
	return sListMenuState.scroll + sListMenuState.row;
}

static void SetCursorPosition(void)
{
	if (IfScrollIsOutOfBounds())
	{
		sListMenuState.scroll = (sStateDataPtr->nItems + 1) -
		                        sStateDataPtr->maxShowed;
	}

	if (IfRowIsOutOfBounds())
	{
		if (sStateDataPtr->nItems + 1 < 2)
		{
			sListMenuState.row = 0;
		}
		else
		{
			sListMenuState.row = sStateDataPtr->nItems;
		}
	}
}


static void SetScrollPosition(void)
{
	u8 i;

	if (sListMenuState.row > 3)
	{
		for (i = 0; i <= sListMenuState.row - 3;
		            sListMenuState.row--, sListMenuState.scroll++, i++)
		{
			if (sListMenuState.scroll + sStateDataPtr->maxShowed ==
			            sStateDataPtr->nItems + 1)
			{
				break;
			}
		}
	}
}

bool8 IfScrollIsOutOfBounds(void)
{
	if (sListMenuState.scroll != 0
	            && sListMenuState.scroll + sStateDataPtr->maxShowed >
	            sStateDataPtr->nItems + 1)
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

bool8 IfRowIsOutOfBounds(void)
{
	if (sListMenuState.scroll + sListMenuState.row >= sStateDataPtr->nItems +
	            1)
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

static void SaveScrollAndRow(s16 *data)
{
	ListMenuGetScrollAndRow(data[0], &sListMenuState.storedScrollOffset,
	                        &sListMenuState.storedRowPosition);
}


void ClearModeOnStartup(void)
{
	sStateDataPtr->filterMode = 0;
}

static u8 ManageMode(u8 action)
{
	u8 mode = sStateDataPtr->filterMode;

	switch (action)
	{
		case SUB:
			mode = ToggleSubquestMode(mode);
			break;

		case ALPHA:
			mode = ToggleAlphaMode(mode);
			sStateDataPtr->restoreCursor = FALSE;
			break;

		default:
			mode = IncrementMode(mode);
			sStateDataPtr->restoreCursor = FALSE;
			break;
	}
	return mode;
}

u8 ToggleSubquestMode(u8 mode)
{
	if (IsSubquestMode())
	{
		mode -= SORT_SUBQUEST;
		sStateDataPtr->restoreCursor = TRUE;
	}
	else
	{
		mode += SORT_SUBQUEST;
		sStateDataPtr->restoreCursor = FALSE;
	}

	return mode;
}

u8 ToggleAlphaMode(u8 mode)
{
	if (IsAlphaMode())
	{
		mode -= SORT_DEFAULT_AZ;
	}
	else
	{
		mode += SORT_DEFAULT_AZ;
	}

	return mode;
}

u8 IncrementMode(u8 mode)
{
	if (mode % 10 == SORT_DONE)
	{
		mode -= SORT_DONE;
	}
	else
	{
		mode++;
	}

	return mode;
}

static bool8 IsSubquestMode(void)
{
	if (sStateDataPtr->filterMode > SORT_DONE_AZ)
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

static bool8 IsNotFilteredMode(void)
{
	u8 mode = sStateDataPtr->filterMode % 10;

	if (mode == FLAG_GET_UNLOCKED)
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

static bool8 IsAlphaMode(void)
{
	if (sStateDataPtr->filterMode < SORT_SUBQUEST
	            && sStateDataPtr->filterMode > SORT_DONE)
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

static void BuildMenuTemplate(void)
{
	u8 lastRow = GetModeAndGenerateList();

	AssignCancelNameAndId(lastRow);

	gMultiuseListMenuTemplate.totalItems = CountNumberListRows();
	gMultiuseListMenuTemplate.items = sListMenuItems;
	gMultiuseListMenuTemplate.windowId = 0;
	gMultiuseListMenuTemplate.header_X = 0;
	gMultiuseListMenuTemplate.cursor_X = 15;
	gMultiuseListMenuTemplate.item_X = 23;
	gMultiuseListMenuTemplate.lettersSpacing = 1;
	gMultiuseListMenuTemplate.itemVerticalPadding = 2;
	gMultiuseListMenuTemplate.upText_Y = 2;
	gMultiuseListMenuTemplate.maxShowed = sStateDataPtr->maxShowed;
	gMultiuseListMenuTemplate.fontId = 2;
	gMultiuseListMenuTemplate.cursorPal = 2;
	gMultiuseListMenuTemplate.fillValue = 0;
	gMultiuseListMenuTemplate.cursorShadowPal = 0;
	gMultiuseListMenuTemplate.moveCursorFunc = MoveCursorFunc;
	gMultiuseListMenuTemplate.itemPrintFunc = GenerateStateAndPrint;
	gMultiuseListMenuTemplate.scrollMultiple = LIST_MULTIPLE_SCROLL_DPAD;
	gMultiuseListMenuTemplate.cursorKind = 0;
}

u8 GetModeAndGenerateList()
{
	if (IsSubquestMode())
	{
		return GenerateSubquestList();
	}
	else
	{
		return GenerateList(!IsNotFilteredMode());
	}
}

static u8 CountNumberListRows()
{
	u8 mode = sStateDataPtr->filterMode % 10;

	if (IsSubquestMode())
	{
		return sSideQuests[sStateDataPtr->parentQuest].numSubquests + 1;
	}

	switch (mode)
	{
		case SORT_DEFAULT:
			return QUEST_COUNT + 1;
		case SORT_INACTIVE:
			return CountInactiveQuests() + 1;
		case SORT_ACTIVE:
			return CountActiveQuests() + 1;
		case SORT_REWARD:
			return CountRewardQuests() + 1;
		case SORT_DONE:
			return CountCompletedQuests() + 1;
	}
	
	return 1;
}

u8 *DefineQuestOrder()
{
	// Kept in the heap-allocated resources instead of a static array
	// so EWRAM use does not grow with QUEST_COUNT.
	u8 *sortedList = sStateDataPtr->sortedList;
	u8 a, c, d;
	u8 placeholderVariable;

	for (a = 0; a < QUEST_COUNT; a++)
	{
		sortedList[a] = a;
	}

	if (IsAlphaMode())
	{
		for (c = 0; c < QUEST_COUNT; c++)
		{
			for (d = c + 1; d < QUEST_COUNT; d++)
			{
				if (StringCompare(sSideQuests[sortedList[c]].name,
				                  sSideQuests[sortedList[d]].name) > 0)
				{
					placeholderVariable = sortedList[c];
					sortedList[c] = sortedList[d];
					sortedList[d] = placeholderVariable;
				}
			}
		}
	}

	return sortedList;
}

u8 GenerateSubquestList()
{
	u8 parentQuest = sStateDataPtr->parentQuest;
	u8 lastRow = 0, numRow = 0, countQuest = 0;

	for (numRow = 0; numRow < sSideQuests[parentQuest].numSubquests; numRow++)
	{
		PrependQuestNumber(countQuest);
		PopulateSubquestName(parentQuest, countQuest);
		PopulateListRowNameAndId(numRow, countQuest);

		countQuest++;
		lastRow = numRow + 1;
	}
	return lastRow;
}

u8 GenerateList(bool8 isFiltered)
{
	u8 mode = sStateDataPtr-> filterMode % 10;
	u8 numRow = 0, offset = 0, newRow = 0, countQuest = 0,
	   selectedQuestId = 0;
	u8 *sortedQuestList;

	sortedQuestList = DefineQuestOrder();

	for (countQuest = 0; countQuest < QUEST_COUNT; countQuest++)
	{
		selectedQuestId = *(sortedQuestList + countQuest);

		if (isFiltered && !QuestMenu_GetSetQuestState(selectedQuestId, mode))
		{
			continue;
		}

		PopulateEmptyRow(selectedQuestId);

		if (QuestMenu_GetSetQuestState(selectedQuestId, FLAG_GET_FAVORITE))
		{
			SetFavoriteQuest(selectedQuestId);
			newRow = numRow;
			numRow++;
		}
		else
		{
			newRow = CountFavoriteQuests() + offset;
			offset++;
		}

		PopulateQuestName(selectedQuestId);
		PopulateListRowNameAndId(newRow, selectedQuestId);
	}
	return numRow + offset;
}

static void AssignCancelNameAndId(u8 numRow)
{
	if (IsSubquestMode())
	{
		sListMenuItems[numRow].name = sText_Back;
	}
	else
	{
		sListMenuItems[numRow].name = sText_Close;
	}

	sListMenuItems[numRow].id = LIST_CANCEL;
}

// The quest save fields were appended to SaveBlock2 for this port, so a
// save written by an older build holds garbage in them. The marker byte
// detects that case: if it is not set, clear the fields once and set it.
// Bumped from 0x5155 when the placeholder quest was replaced with the
// achievement set, so saves from the placeholder build re-initialize
// once and get the achievements activated.
#define QUEST_SAVE_DATA_MARKER 0x5156 // "QV"

static void QuestMenu_ActivateAllQuests(void)
{
	u8 i;

	for (i = 0; i < QUEST_COUNT; i++)
	{
		QuestMenu_GetSetQuestState(i, FLAG_SET_UNLOCKED);
		QuestMenu_GetSetQuestState(i, FLAG_SET_ACTIVE);
	}
}

static void QuestMenu_EnsureSaveDataInitialized(void)
{
	if (gSaveBlock2Ptr->questDataInitMarker != QUEST_SAVE_DATA_MARKER)
	{
		memset(&gSaveBlock2Ptr->questData, 0,
		       sizeof(gSaveBlock2Ptr->questData));
		memset(&gSaveBlock2Ptr->subQuests, 0,
		       sizeof(gSaveBlock2Ptr->subQuests));
		gSaveBlock2Ptr->questDataInitMarker = QUEST_SAVE_DATA_MARKER;
		QuestMenu_ActivateAllQuests();
	}
}

u8 QuestMenu_GetSetSubquestState(u8 quest, u8 caseId, u8 childQuest)
{

	u8 uniqueId = sSideQuests[quest].subquests[childQuest].id;
	u8  index = uniqueId / 8; //8 bits per byte
	u8	bit = uniqueId % 8;
	u8	mask = 1 << bit;

	QuestMenu_EnsureSaveDataInitialized();

	switch (caseId)
	{
		case FLAG_GET_COMPLETED:
			return gSaveBlock2Ptr->subQuests[index] & mask;
		case FLAG_SET_COMPLETED:
			gSaveBlock2Ptr->subQuests[index] |= mask;
			return 1;
	}

	return -1;
}

u8 QuestMenu_GetSetQuestState(u8 quest, u8 caseId)
{
	u8 index = quest * 5 / 8;
	u8 bit = quest * 5 % 8;
	u8 mask = 0, index2 = 0, bit2 = 0, index3 = 0, bit3 = 0, mask2 = 0,
	   mask3 = 0;

	QuestMenu_EnsureSaveDataInitialized();

	// 0 : locked
	// 1 : actived
	// 2 : rewarded
	// 3 : completed
	// 4 : favorited

	switch (caseId)
	{
		case FLAG_GET_UNLOCKED:
		case FLAG_SET_UNLOCKED:
			break;
		case FLAG_GET_INACTIVE:
		case FLAG_GET_ACTIVE:
		case FLAG_SET_ACTIVE:
		case FLAG_REMOVE_ACTIVE:
			bit += 1;
			break;
		case FLAG_GET_REWARD:
		case FLAG_SET_REWARD:
		case FLAG_REMOVE_REWARD:
			bit += 2;
			break;
		case FLAG_GET_COMPLETED:
		case FLAG_SET_COMPLETED:
			bit += 3;
			break;
		case FLAG_GET_FAVORITE:
		case FLAG_SET_FAVORITE:
		case FLAG_REMOVE_FAVORITE:
			bit += 4;
			break;
	}
	if (bit >= 8)
	{
		index += 1;
		bit %= 8;
	}
	mask = 1 << bit;

	switch (caseId)
	{
		case FLAG_GET_UNLOCKED:
			return gSaveBlock2Ptr->questData[index] & mask;
		case FLAG_SET_UNLOCKED:
			gSaveBlock2Ptr->questData[index] |= mask;
			return 1;
		case FLAG_GET_INACTIVE:
			bit2 = bit + 1;
			bit3 = bit + 2;
			index2 = index;
			index3 = index;

			if (bit2 >= 8)
			{
				index2 += 1;
				bit2 %= 8;
			}
			if (bit3 >= 8)
			{
				index3 += 1;
				bit3 %= 8;
			}

			mask2 = 1 << bit2;
			mask3 = 1 << bit3;
			return !(gSaveBlock2Ptr->questData[index] & mask) && \
			       !(gSaveBlock2Ptr->questData[index2] & mask2) && \
			       !(gSaveBlock2Ptr->questData[index3] & mask3);
		case FLAG_GET_ACTIVE:
			return gSaveBlock2Ptr->questData[index] & mask;
		case FLAG_SET_ACTIVE:
			gSaveBlock2Ptr->questData[index] |= mask;
			return 1;
		case FLAG_REMOVE_ACTIVE:
			gSaveBlock2Ptr->questData[index] &= ~mask;
			return 1;
		case FLAG_GET_REWARD:
			return gSaveBlock2Ptr->questData[index] & mask;
		case FLAG_SET_REWARD:
			gSaveBlock2Ptr->questData[index] |= mask;
			return 1;
		case FLAG_REMOVE_REWARD:
			gSaveBlock2Ptr->questData[index] &= ~mask;
			return 1;
		case FLAG_GET_COMPLETED:
			return gSaveBlock2Ptr->questData[index] & mask;
		case FLAG_SET_COMPLETED:
			gSaveBlock2Ptr->questData[index] |= mask;
			return 1;
		case FLAG_GET_FAVORITE:
			return gSaveBlock2Ptr->questData[index] & mask;
		case FLAG_SET_FAVORITE:
			gSaveBlock2Ptr->questData[index] |= mask;
			return 1;
		case FLAG_REMOVE_FAVORITE:
			gSaveBlock2Ptr->questData[index] &= ~mask;
			return 1;
	}
	return -1;  //failure
}

u8 CountUnlockedQuests(void)
{
	u8 q = 0, i = 0;

	for (i = 0; i < QUEST_COUNT; i++)
	{
		if (QuestMenu_GetSetQuestState(i, FLAG_GET_UNLOCKED))
		{
			q++;
		}
	}
	return q;
}

u8 CountInactiveQuests(void)
{
	u8 q = 0, i = 0;

	for (i = 0; i < QUEST_COUNT; i++)
	{
		if (QuestMenu_GetSetQuestState(i, FLAG_GET_INACTIVE))
		{
			q++;
		}
	}
	return q;
}

u8 CountActiveQuests(void)
{
	u8 q = 0, i = 0;

	for (i = 0; i < QUEST_COUNT; i++)
	{
		if (QuestMenu_GetSetQuestState(i, FLAG_GET_ACTIVE))
		{
			q++;
		}
	}
	return q;
}

u8 CountRewardQuests(void)
{
	u8 q = 0, i = 0;

	for (i = 0; i < QUEST_COUNT; i++)
	{
		if (QuestMenu_GetSetQuestState(i, FLAG_GET_REWARD))
		{
			q++;
		}
	}
	return q;
}

u8 CountCompletedQuests(void)
{
	u8 q = 0, i = 0;

	u8 parentQuest = sStateDataPtr->parentQuest;

	if (IsSubquestMode())
	{
		for (i = 0; i < sSideQuests[parentQuest].numSubquests; i++)
		{
			if (QuestMenu_GetSetSubquestState(parentQuest, FLAG_GET_COMPLETED, i))
			{
				q++;
			}
		}
	}
	else
	{
		for (i = 0; i < QUEST_COUNT; i++)
		{
			if (QuestMenu_GetSetQuestState(i, FLAG_GET_COMPLETED))
			{
				q++;
			}
		}
	}

	return q;
}

u8 CountFavoriteQuests(void)
{
	u8 q = 0, i = 0, x = 0;
	u8 mode = sStateDataPtr->filterMode % 10;

	for (i = 0; i < QUEST_COUNT; i++)
	{
		if (QuestMenu_GetSetQuestState(i, FLAG_GET_FAVORITE))
		{
			if (QuestMenu_GetSetQuestState(i, mode))
			{
				x++;
			}
			q++;
		}
	}

	if (IsNotFilteredMode())
	{
		return q;
	}
	else
	{
		return x;
	}

}

void PopulateEmptyRow(u8 countQuest)
{
	questNamePointer = StringCopy(questNameArray[countQuest], sText_Empty);
}
void PrependQuestNumber(u8 countQuest)
{
	questNamePointer = ConvertIntToDecimalStringN(questNameArray[countQuest],
	                   countQuest + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
	questNamePointer = StringAppend(questNamePointer,
	                                sText_DotSpace);
}

void SetFavoriteQuest(u8 countQuest)
{
	questNamePointer = StringAppend(questNameArray[countQuest],
	                                sText_ColorGreen);
}

void PopulateQuestName(u8 countQuest)
{
	if (QuestMenu_GetSetQuestState(countQuest, FLAG_GET_UNLOCKED))
	{
		questNamePointer = StringAppend(questNameArray[countQuest],
		                                sSideQuests[countQuest].name);
		AddSubQuestButton(countQuest);
	}
	else
	{
		StringAppend(questNameArray[countQuest], sText_Unk);
	}
}

void PopulateSubquestName(u8 parentQuest, u8 countQuest)
{
	if (IsSubquestCompletedState(countQuest))
	{
		questNamePointer = StringAppend(questNamePointer,
		                                sSideQuests[parentQuest].subquests[countQuest].name);
	}
	else
	{
		questNamePointer = StringAppend(questNamePointer, sText_Unk);
	}
}

void PopulateListRowNameAndId(u8 row, u8 countQuest)
{
	sListMenuItems[row].name = questNameArray[countQuest];
	sListMenuItems[row].id = countQuest;
}

static bool8 DoesQuestHaveChildrenAndNotInactive(u16 itemId)
{
	if (sSideQuests[itemId].numSubquests != 0
	            && QuestMenu_GetSetQuestState(itemId, FLAG_GET_UNLOCKED)
	            && !QuestMenu_GetSetQuestState(itemId, FLAG_GET_INACTIVE))
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

void AddSubQuestButton(u8 countQuest)
{
	if (DoesQuestHaveChildrenAndNotInactive(countQuest))
	{
		questNamePointer = StringAppend(questNameArray[countQuest],
		                                sText_SubQuestButton);
	}

}
static void QuestMenu_AddTextPrinterParameterized(u8 windowId, u8 fontId,
            const u8 *str, u8 x, u8 y,
            u8 letterSpacing, u8 lineSpacing, u8 speed, u8 colorIdx)
{
	AddTextPrinterParameterized4(windowId, fontId, x, y, letterSpacing,
	                             lineSpacing,
	                             sQuestMenuWindowFontColors[colorIdx], speed, str);
}

static void MoveCursorFunc(s32 questId, bool8 onInit,
                           struct ListMenu *list)
{
	PlayCursorSound(onInit);

	// The claim result message only stays up while its quest is selected
	if (!sRewardMessageActive || questId != sRewardMessageQuestId)
		sRewardMessageActive = FALSE;

	if (sStateDataPtr->moveModeOrigPos == 0xFF)
	{
		QuestMenu_DestroySprite(sStateDataPtr->spriteIconSlot ^ 1);
		sStateDataPtr->spriteIconSlot ^= 1;

		if (questId == LIST_CANCEL)
		{
			PrintDetailsForCancel();
		}
		else
		{
			GenerateAndPrintQuestDetails(questId);
			DetermineSpriteType(questId);
		}
	}
}

static void PlayCursorSound(bool8 firstRun)
{
	if (firstRun == FALSE)
	{
		PlaySE(SE_RG_BAG_CURSOR);
	}
}

static void PrintDetailsForCancel()
{
	FillWindowPixelBuffer(1, 0);

	QuestMenu_AddTextPrinterParameterized(1, 2, sText_Empty, 2, 3, 2, 0, 0,
	                                      0);
	QuestMenu_AddTextPrinterParameterized(1, 2, sText_Empty, 40, 19, 5, 0, 0,
	                                      0);

	QuestMenu_CreateSprite(-1, sStateDataPtr->spriteIconSlot, ITEM);
}

void GenerateAndPrintQuestDetails(s32 questId)
{
	GenerateQuestLocation(questId);
	PrintQuestLocation(questId);
	GenerateQuestFlavorText(questId);
	PrintQuestFlavorText(questId);
}
void GenerateQuestLocation(s32 questId)
{
	if (!IsSubquestMode())
	{
		StringCopy(gStringVar2, sSideQuests[questId].map);
	}
	else
	{
		StringCopy(gStringVar2,
		           sSideQuests[sStateDataPtr->parentQuest].subquests[questId].map);
	}

	StringExpandPlaceholders(gStringVar4, sText_ShowLocation);
}
void PrintQuestLocation(s32 questId)
{	
	FillWindowPixelBuffer(1, 0);
	//I've removed this line to remove the location text
	// QuestMenu_AddTextPrinterParameterized(1, 2, gStringVar4, 2, 3, 2, 0, 0,
	//                                       4);
}
void GenerateQuestFlavorText(s32 questId)
{
	if (IsSubquestMode() == FALSE)
	{
		if (IsQuestInactiveState(questId) == TRUE)
		{
			StringCopy(gStringVar1, sText_StartForMore);
		}
		if (IsQuestActiveState(questId) == TRUE)
		{
			UpdateQuestFlavorText(questId);
		}
		if (IsQuestRewardState(questId) == TRUE)
		{
			StringCopy(gStringVar1, sText_ReturnRecieveReward);
		}
		if (IsQuestCompletedState(questId) == TRUE)
		{
			StringCopy(gStringVar1, sSideQuests[questId].donedesc);
		}
		if (sRewardMessageActive && sRewardMessageQuestId == questId)
		{
			// A claim was just attempted on this quest; show its
			// result instead of the state text set above.
			if (sRewardMessageBagFull)
				StringCopy(gStringVar1, sText_RewardBagFull);
			else
				BuildRewardClaimText(questId);
		}
	}
	else
	{
		if (IsSubquestCompletedState(questId) == TRUE)
		{
			StringCopy(gStringVar1,
			           sSideQuests[sStateDataPtr->parentQuest].subquests[questId].desc);
		}
		else
		{
			StringCopy(gStringVar1, sText_Empty);
		}
	}

	StringExpandPlaceholders(gStringVar3, gStringVar1);
}
void UpdateQuestFlavorText(s32 questId)
{
	StringCopy(gStringVar1, sSideQuests[questId].desc);
	// Counter-based achievements show their current progress through
	// {STR_VAR_2} in the description text.
	if (sQuestChecks[questId].type == QUEST_CHECK_GAME_STAT
	 || sQuestChecks[questId].type == QUEST_CHECK_DEX_CAUGHT)
	{
		ConvertIntToDecimalStringN(gStringVar2,
		                           QuestMenu_GetQuestProgress(questId),
		                           STR_CONV_MODE_LEFT_ALIGN, 6);
	}
}
// Composes the reward description into gStringVar2 (e.g. item name and
// count, a second item, and/or money) and sets gStringVar1 to the claim
// message template that displays it.
static void BuildRewardClaimText(u8 questId)
{
	const struct QuestReward *reward = &sQuestRewards[questId];
	u8 *dst = gStringVar2;
	bool8 wroteSomething = FALSE;
	// With two or more components (items and/or money), the connector
	// breaks the line so the composed message fits the flavor window.
	const u8 *connector = sText_RewardAnd;
	u8 numComponents = (reward->item1 != ITEM_NONE)
	                 + (reward->item2 != ITEM_NONE)
	                 + (reward->money != 0)
	                 + (reward->bp != 0);
	if (numComponents >= 2)
		connector = sText_RewardAndNewline;

	if (reward->item1 != ITEM_NONE)
	{
		dst = CopyItemName(reward->item1, dst);
		if (reward->count1 > 1)
		{
			dst = StringAppend(dst, sText_RewardTimes);
			dst = ConvertIntToDecimalStringN(dst, reward->count1,
			                                 STR_CONV_MODE_LEFT_ALIGN, 2);
		}
		wroteSomething = TRUE;
	}
	if (reward->item2 != ITEM_NONE)
	{
		if (wroteSomething)
			dst = StringAppend(dst, connector);
		dst = CopyItemName(reward->item2, dst);
		if (reward->count2 > 1)
		{
			dst = StringAppend(dst, sText_RewardTimes);
			dst = ConvertIntToDecimalStringN(dst, reward->count2,
			                                 STR_CONV_MODE_LEFT_ALIGN, 2);
		}
		wroteSomething = TRUE;
	}
	if (reward->money != 0)
	{
		if (wroteSomething)
			dst = StringAppend(dst, connector);
		dst = ConvertIntToDecimalStringN(dst, reward->money,
		                                 STR_CONV_MODE_LEFT_ALIGN, 6);
		dst = StringAppend(dst, sText_RewardYen);
		wroteSomething = TRUE;
	}
	if (reward->bp != 0)
	{
		if (wroteSomething)
			dst = StringAppend(dst, connector);
		dst = ConvertIntToDecimalStringN(dst, reward->bp,
		                                 STR_CONV_MODE_LEFT_ALIGN, 3);
		dst = StringAppend(dst, sText_RewardBP);
	}
	*dst = EOS;

	StringCopy(gStringVar1, sText_RewardClaim);
}
void PrintQuestFlavorText(s32 questId)
{
	QuestMenu_AddTextPrinterParameterized(1, 2, gStringVar3, 7, 5, 6, 0, 0,
	                                      4);	//I CHANGED xloc from 40 to 5 (3rd arg) and y-loc from 19 to 5 (5th arg)
}

bool8 IsSubquestCompletedState(s32 questId)
{
	if (QuestMenu_GetSetSubquestState(sStateDataPtr->parentQuest,
	                                  FLAG_GET_COMPLETED,
	                                  questId))
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}
bool8 IsQuestRewardState(s32 questId)
{
	if (QuestMenu_GetSetQuestState(questId, FLAG_GET_REWARD))
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

bool8 IsQuestInactiveState(s32 questId)
{
	if (!QuestMenu_GetSetQuestState(questId, FLAG_GET_ACTIVE))
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

bool8 IsQuestActiveState(s32 questId)
{
	if (QuestMenu_GetSetQuestState(questId, FLAG_GET_ACTIVE))
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

bool8 IsQuestCompletedState(s32 questId)
{
	if (QuestMenu_GetSetQuestState(questId, FLAG_GET_COMPLETED))
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

bool8 UNUSED IsQuestUnlocked(s32 questId)
{
	if (QuestMenu_GetSetQuestState(questId, FLAG_GET_UNLOCKED))
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

void DetermineSpriteType(s32 questId)
{
	u16 spriteId;
	u8 spriteType;

	if (IsSubquestMode() == FALSE)
	{
		spriteId = sSideQuests[questId].sprite;
		spriteType = sSideQuests[questId].spritetype;

		QuestMenu_CreateSprite(spriteId, sStateDataPtr->spriteIconSlot,
		                       spriteType);
	}
	else if (IsSubquestCompletedState(questId) == TRUE)
	{
		spriteId =
		      sSideQuests[sStateDataPtr->parentQuest].subquests[questId].sprite;
		spriteType =
		      sSideQuests[sStateDataPtr->parentQuest].subquests[questId].spritetype;
		QuestMenu_CreateSprite(spriteId, sStateDataPtr->spriteIconSlot,
		                       spriteType);
	}
	else
	{
		QuestMenu_CreateSprite(ITEM_NONE, sStateDataPtr->spriteIconSlot, ITEM);
	}
	QuestMenu_DestroySprite(sStateDataPtr->spriteIconSlot ^ 1);
	sStateDataPtr->spriteIconSlot ^= 1;
}
static void QuestMenu_CreateSprite(u16 itemId, u8 idx, u8 spriteType)
{
	//I CHANGED COMMENTED ALL THIS OUT TO REMOVE THE SPRITE
	// u8 *ptr = &sItemMenuIconSpriteIds[10];
	// u8 spriteId = 0xFF;

	// if (ptr[idx] == 0xFF)
	// {
	// 	FreeSpriteTilesByTag(102 + idx);
	// 	FreeSpritePaletteByTag(102 + idx);
		

	// 	switch (spriteType)
	// 	{
	// 		case OBJECT:
	// 			spriteId = CreateObjectGraphicsSprite(itemId, SpriteCallbackDummy, 20,
	// 			                                      132, 0);
	// 			break;
	// 		case ITEM:
	// 			spriteId = AddItemIconSprite(102 + idx, 102 + idx, itemId);
	// 			break;
	// 		case PKMN:
	// 			LoadMonIconPalettes();
	// 			spriteId = CreateMonIcon(itemId, SpriteCallbackDummy, 20, 132, 0, 1);
	// 			break;
	// 		default:
	// 			break;
	// 	}

	// 	gSprites[0].oam.objMode = ST_OAM_OBJ_BLEND;

	// 	if (spriteId != MAX_SPRITES)
	// 	{
	// 		ptr[idx] = spriteId;

	// 		if (spriteType == ITEM)
	// 		{
	// 			gSprites[spriteId].x2 = 24;
	// 			gSprites[spriteId].y2 = 140;
	// 		}
	// 	}
	// }
}

void ResetSpriteState(void)
{
	u16 i;

	for (i = 0; i < NELEMS(sItemMenuIconSpriteIds); i++)
	{
		sItemMenuIconSpriteIds[i] = 0xFF;
	}
}

static void QuestMenu_DestroySprite(u8 idx)
{
	u8 *ptr = &sItemMenuIconSpriteIds[10];

	if (ptr[idx] != 0xFF)
	{
		u16 palTag = GetSpritePaletteTagByPaletteNum(
		                   gSprites[ptr[idx]].oam.paletteNum);
		DestroySprite(&gSprites[ptr[idx]]);
		ptr[idx] = 0xFF;

		if (sStateDataPtr->oldPaletteTag != palTag)
		{
			if (sStateDataPtr->oldPaletteTag != 0)
			{
				FreeSpriteTilesByTag(sStateDataPtr->oldPaletteTag);
				sStateDataPtr->oldPaletteTag = palTag;
			}
		}
	}
}
static void GenerateStateAndPrint(u8 windowId, u32 questId,
                                  u8 y)
{
	u8 colorIndex;

	if (questId != LIST_CANCEL)
	{
		if (IsSubquestMode())
		{
			colorIndex = GenerateSubquestState(questId);
		}
		else
		{
			colorIndex = GenerateQuestState(questId);
		}

		PrintQuestState(windowId, y, colorIndex);
	}
}

u8 GenerateSubquestState(u8 questId)
{
	u8 parentQuest = sStateDataPtr->parentQuest;

	if (QuestMenu_GetSetSubquestState(parentQuest, FLAG_GET_COMPLETED,
	                                  questId))
	{
		StringCopy(gStringVar4, sSideQuests[parentQuest].subquests[questId].type);
	}
	else
	{
		StringCopy(gStringVar4, sText_Empty);
	}

	return 2;
}

u8 GenerateQuestState(u8 questId)
{
	if (QuestMenu_GetSetQuestState(questId, FLAG_GET_COMPLETED))
	{
		StringCopy(gStringVar4, sText_Complete);
		return 2;
	}
	else if (QuestMenu_GetSetQuestState(questId, FLAG_GET_REWARD))
	{
		StringCopy(gStringVar4, sText_Reward);
		return 1;
	}
	else if (QuestMenu_GetSetQuestState(questId, FLAG_GET_ACTIVE))
	{
		StringCopy(gStringVar4, sText_Active);
		return 3;
	}
	else
	{
		StringCopy(gStringVar4, sText_Empty);
	}

	return 0;
}

void PrintQuestState(u8 windowId, u8 y, u8 colorIndex)
{
	QuestMenu_AddTextPrinterParameterized(windowId, 0, gStringVar4, 200, y, 0,
	                                      0, 0xFF, colorIndex);
}

static void GenerateAndPrintHeader(void)
{
	GenerateDenominatorNumQuests();
	GenerateNumeratorNumQuests();
	GenerateMenuContext();

	PrintNumQuests();
	PrintMenuContext();

	if (!IsSubquestMode())
	{
		PrintTypeFilterButton();
	}
}
static void GenerateDenominatorNumQuests(void)
{
	ConvertIntToDecimalStringN(gStringVar2, QUEST_COUNT,
	                           STR_CONV_MODE_LEFT_ALIGN, 6);
}

static void GenerateNumeratorNumQuests(void)
{
	u8 mode = sStateDataPtr->filterMode % 10;
	u8 parentQuest = sStateDataPtr->parentQuest;

	switch (mode)
	{
		case SORT_DEFAULT:
			ConvertIntToDecimalStringN(gStringVar1, CountUnlockedQuests(),
			                           STR_CONV_MODE_LEFT_ALIGN,
			                           6);
			break;
		case SORT_INACTIVE:
			ConvertIntToDecimalStringN(gStringVar1, CountInactiveQuests(),
			                           STR_CONV_MODE_LEFT_ALIGN,
			                           6);
			break;
		case SORT_ACTIVE:
			ConvertIntToDecimalStringN(gStringVar1, CountActiveQuests(),
			                           STR_CONV_MODE_LEFT_ALIGN, 6);
			break;
		case SORT_REWARD:
			ConvertIntToDecimalStringN(gStringVar1, CountRewardQuests(),
			                           STR_CONV_MODE_LEFT_ALIGN, 6);
			break;
		case SORT_DONE:
			ConvertIntToDecimalStringN(gStringVar1, CountCompletedQuests(),
			                           STR_CONV_MODE_LEFT_ALIGN,
			                           6);
			break;
	}

	if (IsSubquestMode())
	{
		ConvertIntToDecimalStringN(gStringVar2,
		                           sSideQuests[parentQuest].numSubquests,
		                           STR_CONV_MODE_LEFT_ALIGN, 6);
		ConvertIntToDecimalStringN(gStringVar1, CountCompletedQuests(),
		                           STR_CONV_MODE_LEFT_ALIGN,
		                           6);
	}
}

static void GenerateMenuContext(void)
{
	u8 mode = sStateDataPtr->filterMode % 10;
	u8 parentQuest = sStateDataPtr->parentQuest;

	switch (mode)
	{
		case SORT_DEFAULT:
			questNamePointer = StringCopy(questNameArray[QUEST_ARRAY_COUNT],
			                              sText_AllHeader);
			break;
		case SORT_INACTIVE:
			questNamePointer = StringCopy(questNameArray[QUEST_ARRAY_COUNT],
			                              sText_InactiveHeader);
			break;
		case SORT_ACTIVE:
			questNamePointer = StringCopy(questNameArray[QUEST_ARRAY_COUNT],
			                              sText_ActiveHeader);
			break;
		case SORT_REWARD:
			questNamePointer = StringCopy(questNameArray[QUEST_ARRAY_COUNT],
			                              sText_RewardHeader);
			break;
		case SORT_DONE:
			questNamePointer = StringCopy(questNameArray[QUEST_ARRAY_COUNT],
			                              sText_CompletedHeader);
			break;
	}

	if (IsAlphaMode())
	{
		questNamePointer = StringAppend(questNameArray[QUEST_ARRAY_COUNT],
		                                sText_AZ);
	}
	if (IsSubquestMode())
	{
		questNamePointer = StringCopy(questNameArray[QUEST_ARRAY_COUNT],
		                              sSideQuests[parentQuest].name);

	}
}

static void PrintNumQuests(void)
{
	StringExpandPlaceholders(gStringVar4, sText_QuestNumberDisplay);
	QuestMenu_AddTextPrinterParameterized(2, 0, gStringVar4, 156, 1, 0, 1, 0,
	                                      0);
}
static void PrintMenuContext(void)
{
	QuestMenu_AddTextPrinterParameterized(2, 0,
	                                      questNameArray[QUEST_ARRAY_COUNT], 10, 1, 0, 1, 0, 0);
}
static void PrintTypeFilterButton(void)
{
	QuestMenu_AddTextPrinterParameterized(2, 0, sText_Type, 187, 1,
	                                      0, 1, 0, 0);

}

static void Task_Main(u8 taskId)
{
	s16 *data = gTasks[taskId].data;
	s32 input = ListMenu_ProcessInput(data[0]);

	u8 selectedQuestId = sListMenuItems[GetCursorPosition()].id;

	if (!gPaletteFade.active)
	{
		ListMenuGetScrollAndRow(data[0], &sListMenuState.scroll,
		                        &sListMenuState.row);

		switch (input)
		{
			case LIST_NOTHING_CHOSEN:
				if (JOY_NEW(R_BUTTON))
				{
					ChangeModeAndCleanUp(taskId);
				}
				if (JOY_NEW(START_BUTTON))
				{
					ToggleAlphaModeAndCleanUp(taskId);
				}
				if (JOY_NEW(SELECT_BUTTON))
				{
					ToggleFavoriteAndCleanUp(taskId, selectedQuestId);
				}
				break;

			case LIST_CANCEL:
				if (IsSubquestMode())
				{
					ReturnFromSubquestAndCleanUp(taskId);
				}
				else
				{
					TurnOffQuestMenu(taskId);
				}
				break;

			default:
				if (!IsSubquestMode())
				{
					// Achievements have no subquests; pressing A on
					// an achieved quest claims its reward.
					if (sSideQuests[input].numSubquests == 0)
					{
						if (IsQuestRewardState(input))
							ClaimQuestRewardAndCleanUp(taskId, data, input);
						else
							PlaySE(SE_FAILURE);
					}
					else
						EnterSubquestModeAndCleanUp(taskId, data, input);
				}
				break;
		}
	}
}

void ManageFavorites(u8 selectedQuestId)
{
	if (QuestMenu_GetSetQuestState(selectedQuestId, FLAG_GET_FAVORITE))
	{
		QuestMenu_GetSetQuestState(selectedQuestId, FLAG_REMOVE_FAVORITE);
	}
	else
	{
		QuestMenu_GetSetQuestState(selectedQuestId, FLAG_SET_FAVORITE);
	}
}

static void Task_QuestMenuCleanUp(u8 taskId)
{
	s16 *data = gTasks[taskId].data;

	QuestMenu_RemoveScrollIndicatorArrowPair();
	DestroyListMenuTask(data[0], &sListMenuState.scroll, &sListMenuState.row);
	ClearStdWindowAndFrameToTransparent(2, FALSE);

	InitItems();
	GenerateAndPrintHeader();
	AllocateResourcesForListMenu();
	BuildMenuTemplate();
	PlaceTopMenuScrollIndicatorArrows();

	if (sStateDataPtr->restoreCursor == TRUE)
	{
		RestoreSavedScrollAndRow(data);
	}
	else
	{
		ResetCursorToTop(data);
	}

}

static void RestoreSavedScrollAndRow(s16 *data)
{
	data[0] = ListMenuInit(&gMultiuseListMenuTemplate,
	                       sListMenuState.storedScrollOffset,
	                       sListMenuState.storedRowPosition);
}
static void ResetCursorToTop(s16 *data)
{
	sListMenuState.row = 0;
	sListMenuState.scroll = 0;
	data[0] = ListMenuInit(&gMultiuseListMenuTemplate, sListMenuState.scroll,
	                       sListMenuState.row);
}

static void QuestMenu_RemoveScrollIndicatorArrowPair(void)
{
	if (sStateDataPtr->scrollIndicatorArrowPairId != 0xFF)
	{
		RemoveScrollIndicatorArrowPair(sStateDataPtr->scrollIndicatorArrowPairId);
		sStateDataPtr->scrollIndicatorArrowPairId = 0xFF;
	}
}


void EnterSubquestModeAndCleanUp(u8 taskId, s16 *data,
                                 s32 input)
{
	if (DoesQuestHaveChildrenAndNotInactive(input))
	{
		PrepareFadeOut(taskId);

		PlaySE(SE_SELECT);
		sStateDataPtr->parentQuest = input;
		sStateDataPtr->filterMode = ManageMode(SUB);
		SaveScrollAndRow(data);
		gTasks[taskId].func = Task_FadeOut;
	}
}
void ChangeModeAndCleanUp(u8 taskId)
{
	if (!IsSubquestMode())
	{
		PlaySE(SE_SELECT);
		sStateDataPtr->filterMode = ManageMode(INCREMENT);
		Task_QuestMenuCleanUp(taskId);
	}
}
void ToggleAlphaModeAndCleanUp(u8 taskId)
{
	if (!IsSubquestMode())
	{
		PlaySE(SE_SELECT);
		sStateDataPtr->filterMode = ManageMode(ALPHA);
		Task_QuestMenuCleanUp(taskId);
	}
}
void ToggleFavoriteAndCleanUp(u8 taskId, u8 selectedQuestId)
{
	if (!IsSubquestMode()
	            && !CheckSelectedIsCancel(selectedQuestId))
	{
		PlaySE(SE_SELECT);
		ManageFavorites(selectedQuestId);
		sStateDataPtr->restoreCursor = FALSE;
		Task_QuestMenuCleanUp(taskId);
	}
}
static void ClaimQuestRewardAndCleanUp(u8 taskId, s16 *data, u8 questId)
{
	const struct QuestReward *reward = &sQuestRewards[questId];

	// The whole reward must fit in the bag before any of it is given,
	// so a full bag leaves the quest in the REWARD state to claim later
	if ((reward->item1 != ITEM_NONE
	     && !CheckBagHasSpace(reward->item1, reward->count1))
	 || (reward->item2 != ITEM_NONE
	     && !CheckBagHasSpace(reward->item2, reward->count2)))
	{
		PlaySE(SE_FAILURE);
		sRewardMessageQuestId = questId;
		sRewardMessageActive = TRUE;
		sRewardMessageBagFull = TRUE;
		GenerateAndPrintQuestDetails(questId);
		return;
	}

	if (reward->item1 != ITEM_NONE)
		AddBagItem(reward->item1, reward->count1);
	if (reward->item2 != ITEM_NONE)
		AddBagItem(reward->item2, reward->count2);
	if (reward->money != 0)
		AddMoney(&gSaveBlock1Ptr->money, reward->money);
	if (reward->bp != 0)
	{
		u32 battlePoints = gSaveBlock2Ptr->frontier.battlePoints + reward->bp;
		if (battlePoints > MAX_BATTLE_FRONTIER_POINTS)
			battlePoints = MAX_BATTLE_FRONTIER_POINTS;
		gSaveBlock2Ptr->frontier.battlePoints = battlePoints;
	}

	QuestMenu_GetSetQuestState(questId, FLAG_SET_COMPLETED);
	QuestMenu_GetSetQuestState(questId, FLAG_REMOVE_REWARD);

	PlaySE(SE_SUCCESS);
	sRewardMessageQuestId = questId;
	sRewardMessageActive = TRUE;
	sRewardMessageBagFull = FALSE;
	SaveScrollAndRow(data);
	sStateDataPtr->restoreCursor = TRUE;
	Task_QuestMenuCleanUp(taskId);
}
bool8 CheckSelectedIsCancel(u8 selectedQuestId)
{
	if (selectedQuestId == (0xFF - 1))
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}
void ReturnFromSubquestAndCleanUp(u8 taskId)
{
	PrepareFadeOut(taskId);

	PlaySE(SE_SELECT);
	sStateDataPtr->filterMode = ManageMode(SUB);
	gTasks[taskId].func = Task_FadeOut;
}

static void SetGpuRegBaseForFade()
{
	//Sets the GPU registers to prepare for a hardware fade
	SetGpuReg(REG_OFFSET_BLDCNT,
	          BLDCNT_TGT1_OBJ | BLDCNT_TGT1_BG0 | BLDCNT_TGT2_BG1 |
	          BLDCNT_EFFECT_BLEND);      //Blend Sprites and BG0 into BG1
	SetGpuReg(REG_OFFSET_BLDY, 0);
}

#define MAX_FADE_INTENSITY 16
#define MIN_FADE_INTENSITY 0

void InitFadeVariables(u8 taskId, u8 blendWeight, u8 frameDelay,
                       u8 frameTimerBase, u8 delta)
{
	gTasks[taskId].data[1] = blendWeight;
	gTasks[taskId].data[2] = frameDelay;
	gTasks[taskId].data[3] = gTasks[taskId].data[frameTimerBase];
	gTasks[taskId].data[4] = delta;
}


static void PrepareFadeOut(u8 taskId)
{
	SetGpuRegBaseForFade();
	SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(MAX_FADE_INTENSITY, 0));
	InitFadeVariables(taskId, MAX_FADE_INTENSITY, 0, 2, 2);
}

static bool8 HandleFadeOut(u8 taskId)
{
	if (gTasks[taskId].data[3]-- != 0)
	{
		return FALSE;
	}

	//Set the timer, decrease the fade weight by the delta, increase the delta by the timer
	gTasks[taskId].data[3] = gTasks[taskId].data[2];
	gTasks[taskId].data[1] -= gTasks[taskId].data[4];
	gTasks[taskId].data[2] += gTasks[taskId].data[3];

	//When blend weight runs out, set final blend and quit
	if (gTasks[taskId].data[1] <= 0)
	{
		SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(0, gTasks[taskId].data[1]));
		return TRUE;
	}
	//Set intermediate blend state
	SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(gTasks[taskId].data[1],
	            MAX_FADE_INTENSITY - gTasks[taskId].data[1]));
	return FALSE;
}

static void PrepareFadeIn(u8 taskId)
{
	SetGpuRegBaseForFade();
	SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(0,
	            MAX_FADE_INTENSITY));
	InitFadeVariables(taskId, MIN_FADE_INTENSITY, 0, 1, 2);
}

static bool8 HandleFadeIn(u8 taskId)
{
	//Set the timer, ncrease the fade weight by the delta,
	gTasks[taskId].data[3] = gTasks[taskId].data[2];
	gTasks[taskId].data[1] += gTasks[taskId].data[4];

	//When blend weight reaches max, set final blend and quit
	if (gTasks[taskId].data[1] >= MAX_FADE_INTENSITY)
	{
		SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(MAX_FADE_INTENSITY,
		            MIN_FADE_INTENSITY));
		return TRUE;
	}
	//Set intermediate blend state
	SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(gTasks[taskId].data[1],
	            MAX_FADE_INTENSITY - gTasks[taskId].data[1]));
	return FALSE;
}

static void Task_FadeOut(u8 taskId)
{
	if (HandleFadeOut(taskId))
	{
		PrepareFadeIn(taskId);
		Task_QuestMenuCleanUp(taskId);
		gTasks[taskId].func = Task_FadeIn;
	}
}

static void Task_FadeIn(u8 taskId)
{
	if (HandleFadeIn(taskId))
	{
		gTasks[taskId].func = Task_Main;
	}
}

static void Task_QuestMenuWaitFadeAndBail(u8 taskId)
{
	if (!gPaletteFade.active)
	{
		SetMainCallback2(sListMenuState.savedCallback);
		FreeResources();
		DestroyTask(taskId);
	}
}

static void FadeAndBail(void)
{
	BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB_BLACK);
	CreateTask(Task_QuestMenuWaitFadeAndBail, 0);
	SetVBlankCallback(VBlankCB);
	SetMainCallback2(MainCB);
}


#define try_free(ptr) ({        \
		void ** ptr__ = (void **)&(ptr);   \
		if (*ptr__ != NULL)                \
			Free(*ptr__);                  \
	})

static void FreeResources(void)
{
	int i;

	try_free(sStateDataPtr);
	try_free(sBg1TilemapBuffer);
	try_free(sListMenuItems);

	for (i = QUEST_ARRAY_COUNT; i > -1; i--)
	{
		try_free(questNameArray[i]);
	}

	try_free(questNameArray);
	FreeAllWindowBuffers();
}

void TurnOffQuestMenu(u8 taskId)
{
	SetInitializedFlag(0);
	gTasks[taskId].func = Task_QuestMenuTurnOff1;
}
static void Task_QuestMenuTurnOff1(u8 taskId)
{
	BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB_BLACK);
	gTasks[taskId].func = Task_QuestMenuTurnOff2;
}

static void Task_QuestMenuTurnOff2(u8 taskId)
{
	s16 *data = gTasks[taskId].data;

	if (!gPaletteFade.active)
	{
		DestroyListMenuTask(data[0], &sListMenuState.scroll, &sListMenuState.row);
		if (sStateDataPtr->savedCallback != NULL)
		{
			SetMainCallback2(sStateDataPtr->savedCallback);
		}
		else
		{
			SetMainCallback2(sListMenuState.savedCallback);
		}

		QuestMenu_RemoveScrollIndicatorArrowPair();
		FreeResources();
		DestroyTask(taskId);
	}
}

void Task_QuestMenu_OpenFromStartMenu(u8 taskId)
{
	s16 *data = gTasks[taskId].data;
	if (!gPaletteFade.active)
	{
		CleanupOverworldWindowsAndTilemaps();
		QuestMenu_Init(tItemPcParam, CB2_ReturnToFieldWithOpenMenu);
		DestroyTask(taskId);
	}
}

void CB2_InitQuestMenu(void)
{
	CleanupOverworldWindowsAndTilemaps();
	QuestMenu_Init(0, CB2_ReturnToFieldWithOpenMenu);
}

// Entry point used by the PokéNav: closing the quest menu reopens the
// PokéNav instead of returning to the field.
void CB2_InitQuestMenuFromPokenav(void)
{
	CleanupOverworldWindowsAndTilemaps();
	QuestMenu_Init(0, CB2_InitPokeNav);
}

void QuestMenu_CopyQuestName(u8 *dst, u8 questId)
{
	StringCopy(dst, sSideQuests[questId].name);
}

void QuestMenu_CopySubquestName(u8 *dst, u8 parentId, u8 childId)
{
	StringCopy(dst, sSideQuests[parentId].subquests[childId].name);
}

void QuestMenu_ResetMenuSaveData(void)
{
	memset(&gSaveBlock2Ptr->questData, 0,
	       sizeof(gSaveBlock2Ptr->questData));
	memset(&gSaveBlock2Ptr->subQuests, 0,
	       sizeof(gSaveBlock2Ptr->subQuests));
	gSaveBlock2Ptr->questDataInitMarker = QUEST_SAVE_DATA_MARKER;
	QuestMenu_ActivateAllQuests();
}

// Script natives for the questmenu / subquestmenu / returnqueststate
// macros in asm/macros/event.inc (invoked via callnative, so they read
// their arguments from the script bytecode like a script command would).
// Ported from ScrCmd_questmenu / ScrCmd_subquestmenu /
// ScrCmd_returnqueststate in Dreamstone Mysteries' src/scrcmd.c.
void Script_QuestMenu(struct ScriptContext *ctx)
{
	u8 caseId = ScriptReadByte(ctx);
	u8 questId = VarGet(ScriptReadByte(ctx));

	switch (caseId)
	{
	case QUEST_MENU_OPEN:
	default:
		BeginNormalPaletteFade(0xFFFFFFFF, 2, 16, 0, 0);
		QuestMenu_Init(0, CB2_ReturnToFieldContinueScriptPlayMapMusic);
		ScriptContext_Stop();
		break;
	case QUEST_MENU_UNLOCK_QUEST:
		QuestMenu_GetSetQuestState(questId, FLAG_SET_UNLOCKED);
		break;
	case QUEST_MENU_SET_ACTIVE:
		QuestMenu_GetSetQuestState(questId, FLAG_SET_UNLOCKED);
		QuestMenu_GetSetQuestState(questId, FLAG_SET_ACTIVE);
		break;
	case QUEST_MENU_SET_REWARD:
		QuestMenu_GetSetQuestState(questId, FLAG_SET_UNLOCKED);
		QuestMenu_GetSetQuestState(questId, FLAG_SET_REWARD);
		QuestMenu_GetSetQuestState(questId, FLAG_REMOVE_ACTIVE);
		break;
	case QUEST_MENU_COMPLETE_QUEST:
		QuestMenu_GetSetQuestState(questId, FLAG_SET_UNLOCKED);
		QuestMenu_GetSetQuestState(questId, FLAG_SET_COMPLETED);
		QuestMenu_GetSetQuestState(questId, FLAG_REMOVE_ACTIVE);
		QuestMenu_GetSetQuestState(questId, FLAG_REMOVE_REWARD);
		break;
	case QUEST_MENU_CHECK_UNLOCKED:
		if (QuestMenu_GetSetQuestState(questId, FLAG_GET_UNLOCKED))
			gSpecialVar_Result = TRUE;
		else
			gSpecialVar_Result = FALSE;
		break;
	case QUEST_MENU_CHECK_INACTIVE:
		if (QuestMenu_GetSetQuestState(questId, FLAG_GET_INACTIVE))
			gSpecialVar_Result = TRUE;
		else
			gSpecialVar_Result = FALSE;
		break;
	case QUEST_MENU_CHECK_ACTIVE:
		if (QuestMenu_GetSetQuestState(questId, FLAG_GET_ACTIVE))
			gSpecialVar_Result = TRUE;
		else
			gSpecialVar_Result = FALSE;
		break;
	case QUEST_MENU_CHECK_REWARD:
		if (QuestMenu_GetSetQuestState(questId, FLAG_GET_REWARD))
			gSpecialVar_Result = TRUE;
		else
			gSpecialVar_Result = FALSE;
		break;
	case QUEST_MENU_CHECK_COMPLETE:
		if (QuestMenu_GetSetQuestState(questId, FLAG_GET_COMPLETED))
			gSpecialVar_Result = TRUE;
		else
			gSpecialVar_Result = FALSE;
		break;
	case QUEST_MENU_BUFFER_QUEST_NAME:
		QuestMenu_CopyQuestName(gStringVar1, questId);
		break;
	}
}

void Script_SubQuestMenu(struct ScriptContext *ctx)
{
	u8 caseId = ScriptReadByte(ctx);
	u8 parentId = VarGet(ScriptReadHalfword(ctx));
	u8 childId = VarGet(ScriptReadHalfword(ctx));

	switch (caseId)
	{
	case QUEST_MENU_COMPLETE_QUEST:
		QuestMenu_GetSetSubquestState(parentId, FLAG_SET_COMPLETED, childId);
		break;
	case QUEST_MENU_CHECK_COMPLETE:
		if (QuestMenu_GetSetSubquestState(parentId, FLAG_GET_COMPLETED, childId))
			gSpecialVar_Result = TRUE;
		else
			gSpecialVar_Result = FALSE;
		break;
	case QUEST_MENU_BUFFER_QUEST_NAME:
		QuestMenu_CopySubquestName(gStringVar1, parentId, childId);
		break;
	}
}

void Script_ReturnQuestState(struct ScriptContext *ctx)
{
	u8 questId = VarGet(ScriptReadByte(ctx));

	if (QuestMenu_GetSetQuestState(questId, FLAG_GET_INACTIVE))
		gSpecialVar_Result = FLAG_GET_INACTIVE;
	else if (QuestMenu_GetSetQuestState(questId, FLAG_GET_ACTIVE))
		gSpecialVar_Result = FLAG_GET_ACTIVE;
	else if (QuestMenu_GetSetQuestState(questId, FLAG_GET_REWARD))
		gSpecialVar_Result = FLAG_GET_REWARD;
	else if (QuestMenu_GetSetQuestState(questId, FLAG_GET_COMPLETED))
		gSpecialVar_Result = FLAG_GET_COMPLETED;
}
