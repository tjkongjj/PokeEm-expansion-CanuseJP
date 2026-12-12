MossdeepCity_GameCorner_1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MossdeepCity_GameCorner_1F_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, MossdeepCity_GameCorner_1F_OnWarp
	map_script MAP_SCRIPT_ON_LOAD, CableClub_OnLoad
	.byte 0

MossdeepCity_GameCorner_1F_OnWarp:
	map_script_2 VAR_CABLE_CLUB_STATE, USING_MINIGAME, CableClub_EventScript_CheckTurnAttendant
	.2byte 0

MossdeepCity_GameCorner_1F_OnFrame:
	map_script_2 VAR_CABLE_CLUB_STATE, USING_MINIGAME, CableClub_EventScript_ExitMinigameRoom
	.2byte 0

@ Script is redundant, the label in the goto also does lock and faceplayer
MossdeepCity_GameCorner_1F_EventScript_InfoMan::
	lock
	faceplayer
	goto MossdeepCity_GameCorner_1F_EventScript_InfoMan2
	release
	end

@ Script is redundant, the label in the goto also does lock and faceplayer
MossdeepCity_GameCorner_1F_EventScript_OldMan::
	lock
	faceplayer
	goto MossdeepCity_GameCorner_1F_EventScript_OldMan2
	release
	end


@ Everything below is leftover from RS
@ The house that was here in RS was moved to Sootopolis and replaced by the Game Corner
@ The text below is unused and duplicated in its replacement in Sootopolis City
@ And the BG Door event was moved inaccessibly into a wall

RS_MysteryEventsHouse_EventScript_Door::
	msgbox RS_MysteryEventsHouse_Text_DoorIsLocked, MSGBOX_SIGN
	end

RS_MysteryEventsHouse_Text_OldManGreeting:
	.string "{JPN}わしも 若い頃は\nポケモン トレーナーとして\l世界中を 旅 していたのじゃ\pジジイとなった 今では\n若い トレーナーの 勝負を 見るのが\l唯一の 楽しみ じゃ$"

RS_MysteryEventsHouse_Text_DoorIsLocked:
	.string "扉には 鍵が かかって いるようだ!$"

RS_MysteryEventsHouse_Text_ChallengeVisitingTrainer:
	.string "{JPN}今は {STR_VAR_1} という トレーナーが\nわしの 家に 来ておる!\p{STR_VAR_1}と 勝負 してみたいのじゃな?$"

RS_MysteryEventsHouse_Text_YouWontBattle:
	.string "{JPN}勝負 せんのか……\n勝負を 見られなくて ガッカリ……$"

RS_MysteryEventsHouse_Text_KeepItToA3On3:
	.string "{JPN}おお そうか そうか!\pじゃが この 家は\nあんまり 頑丈 じゃないから\pせめて 3対3の\n勝負に して くれんかのう?$"

RS_MysteryEventsHouse_Text_SaveYourProgress:
	.string "{JPN}じゃあ 勝負の 前に\nレポートを 書いて おいたほうが よいぞ$"

RS_MysteryEventsHouse_Text_HopeToSeeAGoodMatch:
	.string "{JPN}よい 勝負を 期待 しておるぞ!$"

RS_MysteryEventsHouse_Text_BattleTie:
	.string "{JPN}引き分け じゃったか!\pお互い 一歩も 譲らぬ\n素晴らしい 勝負 じゃったぞ!$"

RS_MysteryEventsHouse_Text_BattleWon:
	.string "{JPN}見事 じゃったぞ!\pまるで わしの 若い 頃を\n見ている ようじゃわい!$"

RS_MysteryEventsHouse_Text_BattleLost:
	.string "{JPN}残念 じゃったのう\nじゃが よい 勝負 じゃったぞ!\l次こそは 勝てると よいのう$"
