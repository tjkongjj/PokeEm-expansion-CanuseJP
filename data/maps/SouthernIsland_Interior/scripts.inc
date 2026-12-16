SouthernIsland_Interior_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, SouthernIsland_Interior_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, SouthernIsland_Interior_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SouthernIsland_Interior_OnFrame
	.byte 0

SouthernIsland_Interior_OnFrame:
	map_script_2 VAR_MEGA_TUTORIAL_STATE, 1, SouthernIsland_Interior_EventScript_MegaTutorial
	.2byte 0

SouthernIsland_Interior_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, SouthernIsland_Interior_EventScript_TryRemoveLati
	end

SouthernIsland_Interior_EventScript_TryRemoveLati::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_SOUTHERN_ISLAND_LATI
	return

SouthernIsland_Interior_OnTransition:
	call_if_unset FLAG_RECEIVED_MEGA_RING, SouthernIsland_Interior_EventScript_HideMegaTutorial
	call_if_eq VAR_ROAMER_POKEMON, 0, SouthernIsland_Interior_EventScript_SetUpLatios
	call_if_ne VAR_ROAMER_POKEMON, 0, SouthernIsland_Interior_EventScript_SetUpLatias
	call SouthernIsland_Interior_EventScript_SetUpPlayerGfx
	end

SouthernIsland_Interior_EventScript_HideMegaTutorial::
	goto_if_eq VAR_MEGA_TUTORIAL_STATE, 1, Common_EventScript_NopReturn
	goto_if_eq VAR_MEGA_TUTORIAL_STATE, 2, SouthernIsland_Interior_EventScript_ResetMegaTutorial
	setflag FLAG_HIDE_MEGA_TUTORIAL_SOUTHERN
	return

SouthernIsland_Interior_EventScript_ResetMegaTutorial::
	setvar VAR_MEGA_TUTORIAL_STATE, 1
	return

SouthernIsland_Interior_EventScript_SetUpLatios::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_LATIOS
	setvar VAR_TEMP_4, SPECIES_LATIOS
	return

SouthernIsland_Interior_EventScript_SetUpLatias::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_LATIAS
	setvar VAR_TEMP_4, SPECIES_LATIAS
	return

SouthernIsland_Interior_EventScript_SetUpPlayerGfx::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, SouthernIsland_Interior_EventScript_SetBrendanGfx
	goto_if_eq VAR_RESULT, FEMALE, SouthernIsland_Interior_EventScript_SetMayGfx
	end

SouthernIsland_Interior_EventScript_SetBrendanGfx::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
	return

SouthernIsland_Interior_EventScript_SetMayGfx::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
	return

SouthernIsland_Interior_EventScript_TryLatiEncounter::
	lockall
	setvar VAR_0x8008, 12  @ Player's Y coordinate. Not read
	goto SouthernIsland_Interior_EventScript_Lati
	end

SouthernIsland_Interior_EventScript_Lati::
	goto_if_set FLAG_TEMP_2, SouthernIsland_Interior_EventScript_Sign
	goto_if_set FLAG_DEFEATED_LATIAS_OR_LATIOS, SouthernIsland_Interior_EventScript_Sign
	goto_if_set FLAG_CAUGHT_LATIAS_OR_LATIOS, SouthernIsland_Interior_EventScript_Sign
	goto_if_unset FLAG_ENABLE_SHIP_SOUTHERN_ISLAND, SouthernIsland_Interior_EventScript_Sign
	setflag FLAG_ENCOUNTERED_LATIAS_OR_LATIOS
	setflag FLAG_TEMP_2
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SouthernIsland_Interior_Movement_CameraPanUp
	waitmovement 0
	delay 50
	waitse
	playmoncry VAR_TEMP_4, CRY_MODE_NORMAL
	delay 30
	waitmoncry
	addobject LOCALID_SOUTHERN_ISLAND_LATI
	delay 30
	applymovement LOCALID_CAMERA, SouthernIsland_Interior_Movement_CameraPanDown
	applymovement LOCALID_SOUTHERN_ISLAND_LATI, SouthernIsland_Interior_Movement_LatiApproach
	waitmovement 0
	delay 50
	special RemoveCameraObject
	setvar VAR_LAST_TALKED, LOCALID_SOUTHERN_ISLAND_LATI
	call_if_eq VAR_ROAMER_POKEMON, 0, SouthernIsland_Interior_EventScript_SetLatiosBattleVars
	call_if_ne VAR_ROAMER_POKEMON, 0, SouthernIsland_Interior_EventScript_SetLatiasBattleVars
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLatiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SouthernIsland_Interior_EventScript_LatiDefeated
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SouthernIsland_Interior_EventScript_RanFromLati
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SouthernIsland_Interior_EventScript_RanFromLati
	setflag FLAG_CAUGHT_LATIAS_OR_LATIOS
	releaseall
	end

SouthernIsland_Interior_EventScript_LatiDefeated::
	setflag FLAG_DEFEATED_LATIAS_OR_LATIOS
	copyvar VAR_0x8004, VAR_TEMP_4
	goto Common_EventScript_LegendaryFlewAway
	end

SouthernIsland_Interior_EventScript_RanFromLati::
	copyvar VAR_0x8004, VAR_TEMP_4
	goto Common_EventScript_LegendaryFlewAway
	end

SouthernIsland_Interior_EventScript_Sign::
	msgbox SouthernIsland_Interior_Text_Sign, MSGBOX_DEFAULT
	releaseall
	end

SouthernIsland_Interior_EventScript_SetLatiosBattleVars::
	seteventmon SPECIES_LATIOS, 50, ITEM_SOUL_DEW
	return

SouthernIsland_Interior_EventScript_SetLatiasBattleVars::
	seteventmon SPECIES_LATIAS, 50, ITEM_SOUL_DEW
	return

SouthernIsland_Interior_Movement_CameraPanUp:
	walk_up
	walk_up
	walk_up
	step_end

SouthernIsland_Interior_Movement_CameraPanDown:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_up
	step_end

SouthernIsland_Interior_Movement_LatiApproach:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	delay_16
	delay_16
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

SouthernIsland_Interior_EventScript_MegaTutorial::
	lockall
	setvar VAR_MEGA_TUTORIAL_STATE, 2
	setobjectxy LOCALID_PLAYER, 14, 18
	applymovement LOCALID_SOUTHERN_MEGA_STEVEN, SouthernIsland_Interior_Movement_MegaStevenEnter
	applymovement LOCALID_PLAYER, SouthernIsland_Interior_Movement_MegaPlayerEnter
	applymovement LOCALID_SOUTHERN_MEGA_JIRACHI, SouthernIsland_Interior_Movement_MegaJirachiEnter
	waitmovement 0
	msgbox SouthernIsland_Interior_Text_MegaStevenBeautiful, MSGBOX_DEFAULT
	msgbox SouthernIsland_Interior_Text_MegaStevenRealize, MSGBOX_DEFAULT
	msgbox SouthernIsland_Interior_Text_MegaKagariIntro, MSGBOX_DEFAULT
	msgbox SouthernIsland_Interior_Text_MegaUshioIntro, MSGBOX_DEFAULT
	msgbox SouthernIsland_Interior_Text_MegaGruntsIntro, MSGBOX_DEFAULT
	msgbox SouthernIsland_Interior_Text_MegaKagariDemand, MSGBOX_DEFAULT
	msgbox SouthernIsland_Interior_Text_MegaUshioDemand, MSGBOX_DEFAULT
	msgbox SouthernIsland_Interior_Text_MegaStevenCooperate, MSGBOX_DEFAULT
	closemessage
	message SouthernIsland_Interior_Text_MegaChooseLati
	waitmessage
	dynmultichoice 0, 0, TRUE, 2, 0, DYN_MULTICHOICE_CB_NONE, SouthernIsland_Interior_Text_MegaLatias, SouthernIsland_Interior_Text_MegaLatios
	copyvar VAR_0x8004, VAR_RESULT
	callnative SetupMegaTutorialRentalParty, requests_effects=1
	multi_fixed_2_vs_2 TRAINER_MATT, SouthernIsland_Interior_Text_MegaUshioDefeat, TRAINER_KAGARI, SouthernIsland_Interior_Text_MegaKagariDefeat, PARTNER_STEVEN
	switch VAR_RESULT
	case 1, SouthernIsland_Interior_EventScript_MegaTutorialWon
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	end

SouthernIsland_Interior_EventScript_MegaTutorialWon::
	applymovement LOCALID_SOUTHERN_MEGA_GRUNT_AQUA, SouthernIsland_Interior_Movement_MegaGruntAquaExit
	applymovement LOCALID_SOUTHERN_MEGA_USHIO, SouthernIsland_Interior_Movement_MegaUshioExit
	applymovement LOCALID_SOUTHERN_MEGA_KAGARI, SouthernIsland_Interior_Movement_MegaKagariExit
	applymovement LOCALID_SOUTHERN_MEGA_GRUNT_MAGMA, SouthernIsland_Interior_Movement_MegaGruntMagmaExit
	waitmovement 0
	removeobject LOCALID_SOUTHERN_MEGA_USHIO
	removeobject LOCALID_SOUTHERN_MEGA_KAGARI
	removeobject LOCALID_SOUTHERN_MEGA_GRUNT_AQUA
	removeobject LOCALID_SOUTHERN_MEGA_GRUNT_MAGMA
	applymovement LOCALID_SOUTHERN_MEGA_LATIAS, Common_Movement_FaceDown
	applymovement LOCALID_SOUTHERN_MEGA_LATIOS, Common_Movement_FaceDown
	applymovement LOCALID_SOUTHERN_MEGA_JIRACHI, SouthernIsland_Interior_Movement_MegaJirachiAfterBattle
	applymovement LOCALID_SOUTHERN_MEGA_STEVEN, Common_Movement_FaceRight
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox SouthernIsland_Interior_Text_MegaStevenAfterBattle, MSGBOX_DEFAULT
	msgbox SouthernIsland_Interior_Text_MegaStevenGrant, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_MEGA_RING
	setflag FLAG_RECEIVED_MEGA_RING
	giveitem ITEM_BERRY_POUCH
	setflag FLAG_RECEIVED_STONE_CASE
	msgbox SouthernIsland_Interior_Text_MegaStevenExplain, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HIDE_MEGA_TUTORIAL_SOUTHERN
	setflag FLAG_HIDE_MEGA_TUTORIAL_JIRACHI
	setvar VAR_MEGA_TUTORIAL_STATE, 3
	setvar VAR_ROUTE118_STATE, 1
	fadescreen FADE_TO_BLACK
	warp MAP_ROUTE118, 44, 11
	waitstate
	setobjectxy LOCALID_ROUTE118_STEVEN, 44, 10
	applymovement LOCALID_ROUTE118_STEVEN, Common_Movement_FaceDown
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	fadescreen FADE_FROM_BLACK
	msgbox Route118_Text_StevenFarewell, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Route118_Movement_PlayerWatchStevenExit
	applymovement LOCALID_ROUTE118_STEVEN, Route118_Movement_StevenExit1
	waitmovement 0
	removeobject LOCALID_ROUTE118_STEVEN
	setflag FLAG_HIDE_ROUTE_118_STEVEN
	releaseall
	end

SouthernIsland_Interior_Movement_MegaStevenEnter:
	walk_up
	walk_up
	walk_up
	walk_left
	walk_up
	step_end

SouthernIsland_Interior_Movement_MegaPlayerEnter:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SouthernIsland_Interior_Movement_MegaJirachiEnter:
	delay_16
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SouthernIsland_Interior_Movement_MegaGruntAquaExit:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	step_end

SouthernIsland_Interior_Movement_MegaUshioExit:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_down
	step_end

SouthernIsland_Interior_Movement_MegaKagariExit:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_down
	step_end

SouthernIsland_Interior_Movement_MegaGruntMagmaExit:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	step_end

SouthernIsland_Interior_Movement_MegaJirachiAfterBattle:
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

SouthernIsland_Interior_Text_MegaStevenBeautiful:
	.string "ダイゴ『…… 美しい\p…… ……\pはがねタイプに 勝るとも\n劣らない 素晴らしさ$"

SouthernIsland_Interior_Text_MegaStevenRealize:
	.string "ダイゴ『……ム?\p…… なるほど\pキミは この2人が\n来ることに 気づいて\pボクたちを\n呼んだわけだ$"

SouthernIsland_Interior_Text_MegaKagariIntro:
	.string "カガリ『オーッホッホ!\pわれわれ マグマ団の\n邪魔を しようと いうの!?$"

SouthernIsland_Interior_Text_MegaUshioIntro:
	.string "ウシオ『ウヒョ?\p誰だ? お前たちは?$"

SouthernIsland_Interior_Text_MegaGruntsIntro:
	.string "したっぱ『はっ!?\pそっちの ちっこいのは\pオレ達 アタシ達の\n邪魔を しやがると\pウワサの 子どもですよ!\pでもって そっちの\nスカした にいちゃんは\p…… ……\pえーっと どっかで\n見た 気がするんだけど\p……$"

SouthernIsland_Interior_Text_MegaKagariDemand:
	.string "カガリ『オーッホッホ!\pその ポケモンが 持ってる\nメガストーンが\pマグマ団の 求めるもの\p邪魔するなら\n覚悟しなさーい!$"

SouthernIsland_Interior_Text_MegaUshioDemand:
	.string "ウシオ『ウヒョヒョ!\pその ポケモンが 持っている\nメガストーンが\pアクア団の 野望を\n達成するには 必要なんだ!\p誰だか 知らないが\n邪魔を するなら\p容赦は しないぜ!$"

SouthernIsland_Interior_Text_MegaStevenCooperate:
	.string "ダイゴ『ボクも 協力する\p一緒に\nラティオスと ラティアスを\p守ろう!\pポケモンも メガストーンも\n彼らのような\p悪党の手に\n渡すわけには いかない!$"

SouthernIsland_Interior_Text_MegaChooseLati:
	.string "ラティアスか ラティオスと\n一緒に 戦おう!\pどちらと 一緒に\n戦いますか?$"

SouthernIsland_Interior_Text_MegaLatias:
	.string "ラティアス$"

SouthernIsland_Interior_Text_MegaLatios:
	.string "ラティオス$"

SouthernIsland_Interior_Text_MegaUshioDefeat:
	.string "ウシオ『ウヒョ……\nやられたぜ……$"

SouthernIsland_Interior_Text_MegaKagariDefeat:
	.string "カガリ『オーッホッホ……\n覚えてなさーい!$"

SouthernIsland_Interior_Text_MegaStevenAfterBattle:
	.string "ダイゴ『ふう……\pお疲れさま {PLAYER}{KUN}\p素晴らしい 活躍だったよ\pこのコの 持つ\nメガストーンも\p守り抜くことが できたのは\nきみの おかげだ$"

SouthernIsland_Interior_Text_MegaStevenGrant:
	.string "ダイゴ『キミに これを……$"

SouthernIsland_Interior_Text_MegaStevenExplain:
	.string "ダイゴ『今 渡した メガリングと\pポケモンの 持つ\nメガストーンが\p絆に よって 結ばれたとき\p通常の 進化とは\n異なる パワーアップ\pメガシンカが 起こる\pよし それじゃ 帰ろうか$"
