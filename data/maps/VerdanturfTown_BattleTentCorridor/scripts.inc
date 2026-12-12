VerdanturfTown_BattleTentCorridor_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, VerdanturfTown_BattleTentCorridor_OnFrame
	.byte 0

VerdanturfTown_BattleTentCorridor_OnFrame:
	map_script_2 VAR_TEMP_0, 0, VerdanturfTown_BattleTentCorridor_EventScript_EnterCorridor
	.2byte 0

VerdanturfTown_BattleTentCorridor_EventScript_EnterCorridor::
	lockall
	setvar VAR_TEMP_0, 1
	applymovement LOCALID_VERDANTURF_TENT_CORRIDOR_ATTENDANT, VerdanturfTown_BattleTentCorridor_Movement_WalkToDoor
	applymovement LOCALID_PLAYER, VerdanturfTown_BattleTentCorridor_Movement_WalkToDoor
	waitmovement 0
	opendoor 2, 1
	waitdooranim
	applymovement LOCALID_VERDANTURF_TENT_CORRIDOR_ATTENDANT, VerdanturfTown_BattleTentCorridor_Movement_AttendantEnterDoor
	applymovement LOCALID_PLAYER, VerdanturfTown_BattleTentCorridor_Movement_PlayerEnterDoor
	waitmovement 0
	closedoor 2, 1
	waitdooranim
	setvar VAR_0x8006, 0
	warp MAP_VERDANTURF_TOWN_BATTLE_TENT_BATTLE_ROOM, 6, 5
	waitstate
	releaseall
	end

VerdanturfTown_BattleTentCorridor_Movement_WalkToDoor:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

VerdanturfTown_BattleTentCorridor_Movement_PlayerEnterDoor:
	walk_up
VerdanturfTown_BattleTentCorridor_Movement_AttendantEnterDoor:
	walk_up
	set_invisible
	step_end


@ Leftover text from when this was a Contest Hall in R/S
@ Unused
VerdanturfTown_ContestHall_Text_WhichContestYouEntering:
	.string "{JPN}君 何コンテストに 出るの?\nひとつ アドバイス してあげるよ!\p例えば かわいさコンテスト でも\n1次審査で かわいさ だけが\l見られてる わけじゃ ないみたいなんだ\p育て方を 工夫 したほうが いいよ!$"

@ Unused
VerdanturfTown_ContestHall_Text_RaisedMonToBeCute:
	.string "{JPN}ポケモンが かわいく なるように\n育てて いたんだけど\pコンテストって かわいらしさも\n競う ことが できるのね!\p大事に 育てて よかった……$"

@ Unused
VerdanturfTown_ContestHall_Text_MyMonRules:
	.string "{JPN}俺の ポケモン……\pそりゃあ もう かっこよくて\n逞しくて 美しくて\lかわいくて 賢いんだけど さ\pこうなったら 全部の コンテストで\n片っ端 から 優勝 狙うか!$"

@ Unused
VerdanturfTown_ContestHall_Text_NormalRankStage:
	.string "{JPN}ポケモン コンテスト\nノーマルランク ステージ!$"

