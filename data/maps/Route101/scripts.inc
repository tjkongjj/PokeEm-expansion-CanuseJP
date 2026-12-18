Route101_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route101_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route101_OnFrame
	.byte 0

Route101_OnTransition:
	call ProfBirch_EventScript_UpdateLocation
	end

Route101_OnFrame:
	map_script_2 VAR_ROUTE101_STATE, 0, Route101_EventScript_HideMapNamePopup
	.2byte 0

Route101_EventScript_HideMapNamePopup::
	setflag FLAG_HIDE_MAP_NAME_POPUP
	setvar VAR_ROUTE101_STATE, 1
	end

Route101_EventScript_StartBirchRescue::
	lockall
	playbgm MUS_HELP, TRUE
	msgbox Route101_Text_HelpMe, MSGBOX_DEFAULT
	closemessage
	setobjectxy LOCALID_ROUTE101_BIRCH, 0, 15
	setobjectxy LOCALID_ROUTE101_ZIGZAGOON, 0, 16
	applymovement LOCALID_PLAYER, Route101_Movement_EnterScene
	applymovement LOCALID_ROUTE101_BIRCH, Route101_Movement_BirchRunAway1
	applymovement LOCALID_ROUTE101_ZIGZAGOON, Route101_Movement_ZigzagoonChase1
	waitmovement 0
	applymovement LOCALID_ROUTE101_ZIGZAGOON, Route101_Movement_ZigzagoonChaseInCircles
	applymovement LOCALID_ROUTE101_BIRCH, Route101_Movement_BirchRunInCircles
	waitmovement 0
	applymovement LOCALID_ROUTE101_BIRCH, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	applymovement LOCALID_ROUTE101_ZIGZAGOON, Route101_Movement_ZigzagoonFaceBirch
	applymovement LOCALID_ROUTE101_BIRCH, Route101_Movement_BirchFaceZigzagoon
	waitmovement 0
	msgbox Route101_Text_PleaseHelp, MSGBOX_DEFAULT
	closemessage
	setvar VAR_ROUTE101_STATE, 2
	releaseall
	end

Route101_EventScript_PreventExitSouth::
	lockall
	msgbox Route101_Text_DontLeaveMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Route101_Movement_PreventExitSouth
	waitmovement 0
	releaseall
	end

Route101_EventScript_PreventExitWest::
	lockall
	msgbox Route101_Text_DontLeaveMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Route101_Movement_PreventExitWest
	waitmovement 0
	releaseall
	end

Route101_EventScript_PreventExitNorth::
	lockall
	msgbox Route101_Text_DontLeaveMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Route101_Movement_PreventExitNorth
	waitmovement 0
	releaseall
	end

Route101_Movement_PreventExitSouth:
	walk_up
	step_end

Route101_Movement_PreventExitWest:
	walk_right
	step_end

Route101_Movement_PreventExitNorth:
	walk_down
	step_end

Route101_Movement_ZigzagoonChaseInCircles:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	step_end

Route101_Movement_ZigzagoonChase1:
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	step_end

@ Leftover data? This command is unused.
	step_end

Route101_Movement_ZigzagoonFaceBirch:
	walk_in_place_fast_left
	walk_in_place_fast_left
	walk_in_place_fast_left
	walk_in_place_fast_left
	step_end

Route101_Movement_EnterScene:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_in_place_faster_left
	step_end

Route101_Movement_BirchRunInCircles:
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

Route101_Movement_BirchRunAway1:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	step_end

@ Leftover data? This command is unused.
	step_end

Route101_Movement_BirchFaceZigzagoon:
	walk_in_place_fast_right
	walk_in_place_fast_right
	walk_in_place_fast_right
	walk_in_place_fast_right
	step_end

Route101_Movement_Unused1:
	walk_up
	walk_up
	step_end

Route101_Movement_Unused2:
	walk_up
	walk_left
	walk_up
	step_end

Route101_EventScript_Youngster::
	msgbox Route101_Text_TakeTiredPokemonToPokeCenter, MSGBOX_NPC
	end

Route101_EventScript_Boy::
	msgbox Route101_Text_WildPokemonInTallGrass, MSGBOX_NPC
	end

Route101_EventScript_RouteSign::
	msgbox Route101_Text_RouteSign, MSGBOX_SIGN
	end

Route101_EventScript_BirchsBag::
	lock
	faceplayer
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_ROUTE101_ZIGZAGOON
	setobjectxy LOCALID_PLAYER, 6, 13
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	special ChooseStarter
	applymovement LOCALID_ROUTE101_BIRCH, Route101_Movement_BirchApproachPlayer
	waitmovement 0
	msgbox Route101_Text_YouSavedMe, MSGBOX_DEFAULT
	special HealPlayerParty
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	setvar VAR_BIRCH_LAB_STATE, 2
	setvar VAR_ROUTE101_STATE, 3
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	checkplayergender
	call_if_eq VAR_RESULT, MALE, Route101_EventScript_HideMayInBedroom
	call_if_eq VAR_RESULT, FEMALE, Route101_EventScript_HideBrendanInBedroom
	warp MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 5
	waitstate
	release
	end

Route101_EventScript_HideMayInBedroom::
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_BEDROOM
	return

Route101_EventScript_HideBrendanInBedroom::
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM
	return

Route101_Movement_BirchApproachPlayer:
	walk_right
	step_end

Route101_Text_HelpMe:
	.string "たっ 助けて くれーっ!!$"

Route101_Text_PleaseHelp:
	.string "おーい! そこの 君!\n"
	.string "{JPN}助けて おくれーっ!!\p"
	.string "{JPN}そこに ある カバンに\n"
	.string "{JPN}モンスターボールが 入ってる!$"

Route101_Text_DontLeaveMe:
	.string "どっ どこへ 行くんだ!?\n"
	.string "{JPN}私を 見捨てないで おくれーっ!$"

Route101_Text_YouSavedMe:
	.string "オダマキ『はあ はあ……\p"
	.string "{JPN}野生の ポケモンを 調査 しようと\n"
	.string "{JPN}草むらに 入ったら\l"
	.string "{JPN}突然 ポケモンに 襲われて……\p"
	.string "{JPN}とにかく 助かったよ ありがとう!\p"
	.string "{JPN}……おや?\p"
	.string "{JPN}君は {PLAYER}{KUN} じゃないか!\p"
	.string "{JPN}こんな 所では なんだから\n"
	.string "{JPN}ちょっと 研究所 まで 来ておくれ$"

Route101_Text_TakeTiredPokemonToPokeCenter:
	.string "ポケモンが 弱ってきたら\n"
	.string "{JPN}ポケモンセンターに 行くと いいよ!\p"
	.string "{JPN}ポケモンセンターなら すぐ 近く\n"
	.string "{JPN}コトキタウンに あるからね$"

Route101_Text_WildPokemonInTallGrass:
	.string "野生の ポケモンは\n"
	.string "{JPN}草むらから とびだしてくる からな!\p"
	.string "{JPN}こうして 草むらの 中に 入って\n"
	.string "{JPN}つかまえたい ポケモンを さがすんだよ!$"

Route101_Text_RouteSign:
	.string "ここは 101番道路\n"
	.string "{JPN}{UP_ARROW} コトキタウン$"


@ TEST ONLY: temporary solo minigame entry, remove after device check
Route101_EventScript_TestSoloMinigame::
	lock
	faceplayer
	msgbox Route101_Text_TestSoloMinigame, MSGBOX_DEFAULT
	dynmultichoice 0, 0, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, Route101_Text_TestSoloJump, Route101_Text_TestSoloDodrio, Route101_Text_TestSoloCancel
	switch VAR_RESULT
	case 0, Route101_EventScript_TestSoloJump
	case 1, Route101_EventScript_TestSoloDodrio
	closemessage
	release
	end

Route101_EventScript_TestSoloJump::
	setvar VAR_0x8005, 0
	special IsPokemonJumpSpeciesInParty
	goto_if_eq VAR_RESULT, FALSE, Route101_EventScript_TestSoloJumpNoMon
	msgbox Route101_Text_TestSoloEnterWhich, MSGBOX_DEFAULT
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8005, 0
	special ChooseMonForWirelessMinigame
	goto_if_ge VAR_0x8004, PARTY_SIZE, Route101_EventScript_TestSoloAbort
	special Special_StartSoloPokemonJump
	release
	end

Route101_EventScript_TestSoloJumpNoMon::
	msgbox Route101_Text_TestSoloJumpNoMon, MSGBOX_DEFAULT
	release
	end

Route101_EventScript_TestSoloDodrio::
	setvar VAR_0x8005, 1
	special IsDodrioInParty
	goto_if_eq VAR_RESULT, FALSE, Route101_EventScript_TestSoloDodrioNoMon
	msgbox Route101_Text_TestSoloEnterWhich, MSGBOX_DEFAULT
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8005, 1
	special ChooseMonForWirelessMinigame
	goto_if_ge VAR_0x8004, PARTY_SIZE, Route101_EventScript_TestSoloAbort
	special Special_StartSoloDodrioBerryPicking
	release
	end

Route101_EventScript_TestSoloDodrioNoMon::
	msgbox Route101_Text_TestSoloDodrioNoMon, MSGBOX_DEFAULT
	release
	end

Route101_EventScript_TestSoloAbort::
	closemessage
	release
	end

Route101_Text_TestSoloMinigame:
	.string "{JPN}テスト用 ミニゲーム入口だよ\n"
	.string "{JPN}どれを 遊ぶ？$"

Route101_Text_TestSoloJump:
	.string "{JPN}なわとび$"

Route101_Text_TestSoloDodrio:
	.string "{JPN}ドードリオの きのみとり$"

Route101_Text_TestSoloCancel:
	.string "{JPN}やめる$"

Route101_Text_TestSoloEnterWhich:
	.string "{JPN}どの ポケモンを\n"
	.string "{JPN}参加 させる？$"

Route101_Text_TestSoloJumpNoMon:
	.string "{JPN}参加できる ポケモンが\n"
	.string "{JPN}手持ちに いないよ$"

Route101_Text_TestSoloDodrioNoMon:
	.string "{JPN}手持ちに ドードリオが\n"
	.string "{JPN}いないよ\p"
	.string "{JPN}ドードリオを 連れてきてね$"
