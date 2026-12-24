VerdanturfTown_ContestLobby_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VerdanturfTown_ContestLobby_OnTransition
	.byte 0

@ Entering the Verdanturf venue unlocks the contest TIPS.
VerdanturfTown_ContestLobby_OnTransition:
	setflag FLAG_ENTERED_VERDANTURF_CONTEST_HALL
	end

@ Beginner contest receptionist. Rank is fixed, no Pokeblock Case here.
VerdanturfTown_ContestLobby_EventScript_Receptionist::
	special ClearLinkContestFlags
	clearflag FLAG_CONTEST_SUPER_RANK_ACTIVE
	clearflag FLAG_CONTEST_HYPER_RANK_ACTIVE
	clearflag FLAG_CONTEST_MASTER_ACTIVE
	setflag FLAG_CONTEST_BEGINNER_ACTIVE
	setflag FLAG_CONTEST_SMALL_STAGE_ACTIVE
	call LilycoveCity_ContestLobby_EventScript_SpeakToContestReceptionist
	call VerdanturfTown_ContestLobby_EventScript_LeadToStage
	special SetContestTrainerGfxIds
	call LilycoveCity_ContestLobby_EventScript_SetPlayerGfx
	setvar VAR_CONTEST_TYPE, CONTEST_TYPE_NPC_NORMAL
	setflag FLAG_ENTERED_CONTEST
	setwarp MAP_VERDANTURF_TOWN_CONTEST_STAGE, 6, 6
	special DoContestHallWarp
	end

VerdanturfTown_ContestLobby_EventScript_LeadToStage::
	lockall
	applymovement LOCALID_VERDANTURF_CONTEST_RECEPTIONIST, VerdanturfTown_ContestLobby_Movement_ReceptionistApproachCounter
	waitmovement 0
	playse SE_BRIDGE_WALK
	setmetatile 4, 2, METATILE_Contest_WallShadow, TRUE
	setmetatile 4, 3, METATILE_Contest_FloorShadow, TRUE
	special DrawWholeMapView
	applymovement LOCALID_VERDANTURF_CONTEST_RECEPTIONIST, VerdanturfTown_ContestLobby_Movement_ReceptionistExitCounter
	waitmovement 0
	playse SE_BRIDGE_WALK
	setmetatile 4, 2, METATILE_Contest_CounterFlap_Top, TRUE
	setmetatile 4, 3, METATILE_Contest_CounterFlap_Bottom, TRUE
	special DrawWholeMapView
	delay 20
	applymovement LOCALID_VERDANTURF_CONTEST_RECEPTIONIST, VerdanturfTown_ContestLobby_Movement_ReceptionistFacePlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, VerdanturfTown_ContestLobby_Movement_PlayerFaceReceptionist
	waitmovement 0
	msgbox LilycoveCity_ContestLobby_Text_ComeThroughHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_VERDANTURF_CONTEST_RECEPTIONIST, VerdanturfTown_ContestLobby_Movement_ReceptionistWalkToStage
	applymovement LOCALID_PLAYER, VerdanturfTown_ContestLobby_Movement_PlayerWalkToStage
	waitmovement 0
	releaseall
	return

VerdanturfTown_ContestLobby_Movement_PlayerWalkToStage:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	delay_8
	set_invisible
	step_end

VerdanturfTown_ContestLobby_Movement_PlayerFaceReceptionist:
	walk_in_place_faster_left
	step_end

VerdanturfTown_ContestLobby_Movement_ReceptionistApproachCounter:
	walk_left
	walk_in_place_faster_down
	step_end

VerdanturfTown_ContestLobby_Movement_ReceptionistExitCounter:
	walk_down
	walk_down
	walk_in_place_faster_up
	step_end

VerdanturfTown_ContestLobby_Movement_ReceptionistWalkToStage:
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	delay_8
	set_invisible
	step_end

VerdanturfTown_ContestLobby_Movement_ReceptionistFacePlayer:
	walk_in_place_faster_right
	step_end

VerdanturfTown_ContestLobby_EventScript_Girl::
	msgbox VerdanturfTown_ContestLobby_Text_Girl, MSGBOX_NPC
	end

VerdanturfTown_ContestLobby_EventScript_Boy::
	msgbox VerdanturfTown_ContestLobby_Text_Boy, MSGBOX_NPC
	end

VerdanturfTown_ContestLobby_Text_BeginnerWelcome:
	.string "{JPN}こんにちは!\pこちらは ビギナーランクの\nポケモンコンテスト 会場です!$"

VerdanturfTown_ContestLobby_Text_Girl:
	.string "{JPN}ここは 初めての 人でも\n気軽に 参加 出来る 会場なんだって!$"

VerdanturfTown_ContestLobby_Text_Boy:
	.string "{JPN}優勝すると きのみが\nもらえるらしいよ!$"
