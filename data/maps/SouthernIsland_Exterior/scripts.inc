SouthernIsland_Exterior_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SouthernIsland_Exterior_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SouthernIsland_Exterior_OnFrame
	.byte 0

SouthernIsland_Exterior_OnFrame:
	map_script_2 VAR_MEGA_TUTORIAL_STATE, 1, SouthernIsland_Exterior_EventScript_MegaArrival
	.2byte 0

SouthernIsland_Exterior_OnTransition:
	call SouthernIsland_Exterior_EventScript_UpdateLandmark
	call_if_unset FLAG_RECEIVED_MEGA_RING, SouthernIsland_Exterior_EventScript_HideMegaTutorial
	end

@ The Mega tutorial warp visit must not register the island on the
@ region/fly map; only a later legitimate arrival (ship) does.
SouthernIsland_Exterior_EventScript_UpdateLandmark::
	goto_if_eq VAR_MEGA_TUTORIAL_STATE, 1, SouthernIsland_Exterior_EventScript_ClearLandmark
	goto_if_eq VAR_MEGA_TUTORIAL_STATE, 2, SouthernIsland_Exterior_EventScript_ClearLandmark
	goto_if_eq VAR_MEGA_TUTORIAL_STATE, 4, SouthernIsland_Exterior_EventScript_ClearLandmark
	setflag FLAG_LANDMARK_SOUTHERN_ISLAND
	return

SouthernIsland_Exterior_EventScript_ClearLandmark::
	clearflag FLAG_LANDMARK_SOUTHERN_ISLAND
	return

SouthernIsland_Exterior_EventScript_HideMegaTutorial::
	goto_if_eq VAR_MEGA_TUTORIAL_STATE, 1, Common_EventScript_NopReturn
	goto_if_eq VAR_MEGA_TUTORIAL_STATE, 4, Common_EventScript_NopReturn
	goto_if_eq VAR_MEGA_TUTORIAL_STATE, 2, SouthernIsland_Exterior_EventScript_ResetMegaTutorial
	setflag FLAG_HIDE_MEGA_TUTORIAL_SOUTHERN
	return

SouthernIsland_Exterior_EventScript_ResetMegaTutorial::
	setvar VAR_MEGA_TUTORIAL_STATE, 4
	return

@ Runs from SouthernIsland_Exterior_OnFrame right after the warp from
@ Route 118. Scripts do not continue past a warp, so the arrival
@ dialogue cannot live in Route118_EventScript_StevenTrigger.
SouthernIsland_Exterior_EventScript_MegaArrival::
	lockall
	setvar VAR_MEGA_TUTORIAL_STATE, 4
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox SouthernIsland_Exterior_Text_MegaStevenArrival, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SouthernIsland_Exterior_EventScript_Sailor::
	lock
	faceplayer
	msgbox EventTicket_Text_SouthernIslandSailBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SouthernIsland_Exterior_EventScript_AsYouLike
	msgbox EventTicket_Text_SailHome, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 30
	hideobjectat LOCALID_SOUTHERN_ISLAND_SAILOR, MAP_SOUTHERN_ISLAND_EXTERIOR
	setvar VAR_0x8004, LOCALID_SOUTHERN_ISLAND_SS_TIDAL
	call Common_EventScript_FerryDepartIsland
	warp MAP_LILYCOVE_CITY_HARBOR, 8, 11
	waitstate
	release
	end

SouthernIsland_Exterior_EventScript_AsYouLike::
	msgbox EventTicket_Text_AsYouLike, MSGBOX_DEFAULT
	release
	end

Ferry_EventScript_DepartIslandSouth::
	applymovement LOCALID_PLAYER, Ferry_Movement_DepartIslandBoardSouth
	waitmovement 0
	return

Ferry_EventScript_DepartIslandWest::
	applymovement LOCALID_PLAYER, Ferry_Movement_DepartIslandBoardWest
	waitmovement 0
	return

Ferry_Movement_DepartIslandBoardSouth:
	walk_down
	step_end

Ferry_Movement_DepartIslandBoardWest:
	walk_left
	walk_in_place_faster_down
	step_end

SouthernIsland_Exterior_EventScript_Sign::
	msgbox SouthernIsland_Exterior_Text_Sign, MSGBOX_SIGN
	end


SouthernIsland_Exterior_EventScript_MegaStevenTalk::
	lock
	faceplayer
	goto SouthernIsland_Exterior_EventScript_MegaStevenPrompt
	end

SouthernIsland_Exterior_EventScript_MegaStevenTrigger::
	lockall
	goto SouthernIsland_Exterior_EventScript_MegaStevenPrompt
	end

SouthernIsland_Exterior_EventScript_MegaStevenPrompt::
	msgbox SouthernIsland_Exterior_Text_MegaStevenReturn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SouthernIsland_Exterior_EventScript_MegaStevenProceed
	msgbox SouthernIsland_Exterior_Text_MegaStevenStay, MSGBOX_DEFAULT
	goto SouthernIsland_Exterior_EventScript_MegaStevenPrompt
	end

SouthernIsland_Exterior_EventScript_MegaStevenProceed::
	msgbox SouthernIsland_Exterior_Text_MegaStevenProceed, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SOUTHERN_EXTERIOR_MEGA_STEVEN, Common_Movement_FaceRight
	waitmovement 0
	releaseall
	end

SouthernIsland_Exterior_Text_MegaStevenArrival:
	.string "ダイゴ『着いたね ここで いいのかい?\n…… …… …… なんだろうか\p…… 不安や 恐怖とは 違うけれど\nなんだか …… 不安定な\p…… 夢や 幻の 中に いるような\n奇妙な 感覚だ …… ……\p聞いたことが ある この 島に住む\n2匹の ポケモンが 大いなる 進化の\p可能性の ひとつ メガシンカの\n秘密を 護っていると ……\p何者かが その秘密を ねらっていると\nいうのか……? ……奥に 進んでみよう$"

SouthernIsland_Exterior_Text_MegaStevenReturn:
	.string "ダイゴ『……どうする? 一度\n118番道路へ 戻るかい?$"

SouthernIsland_Exterior_Text_MegaStevenStay:
	.string "ダイゴ『…… そんなこと\n言わないでくれ$"

SouthernIsland_Exterior_Text_MegaStevenProceed:
	.string "ダイゴ『そうだね この 島の 奥に\nなにがあるのか それを 確かめに\pいこうか$"
