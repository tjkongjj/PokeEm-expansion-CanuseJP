SlateportCity_ContestLobby_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SlateportCity_ContestLobby_OnTransition
	.byte 0

SlateportCity_ContestLobby_OnTransition:
	call LilycoveCity_ContestLobby_EventScript_TryShowContestReporter
	end

@ Super-rank receptionist. The shared reception script gives the Pokeblock
@ Case if needed; the super-rank flag fixes the rank without using the
@ small-stage movement branches. The town-side warp is a placeholder
@ until the building is made.
SlateportCity_ContestLobby_EventScript_Receptionist::
	special ClearLinkContestFlags
	clearflag FLAG_CONTEST_BEGINNER_ACTIVE
	clearflag FLAG_CONTEST_SMALL_STAGE_ACTIVE
	clearflag FLAG_CONTEST_HYPER_RANK_ACTIVE
	clearflag FLAG_CONTEST_MASTER_ACTIVE
	setflag FLAG_CONTEST_SUPER_RANK_ACTIVE
	call LilycoveCity_ContestLobby_EventScript_SpeakToContestReceptionist
	call SlateportCity_ContestLobby_EventScript_LeadToStage
	special SetContestTrainerGfxIds
	call LilycoveCity_ContestLobby_EventScript_SetPlayerGfx
	setvar VAR_CONTEST_TYPE, CONTEST_TYPE_NPC_SUPER
	setflag FLAG_ENTERED_CONTEST
	setwarp MAP_SLATEPORT_CITY_CONTEST_STAGE, 10, 10
	special DoContestHallWarp
	end

SlateportCity_ContestLobby_EventScript_LeadToStage::
	lockall
	applymovement LOCALID_SLATEPORT_CONTEST_RECEPTIONIST, SlateportCity_ContestLobby_Movement_ReceptionistApproachCounter
	waitmovement 0
	playse SE_BRIDGE_WALK
	setmetatile 4, 2, METATILE_Contest_WallShadow, TRUE
	setmetatile 4, 3, METATILE_Contest_FloorShadow, TRUE
	special DrawWholeMapView
	applymovement LOCALID_SLATEPORT_CONTEST_RECEPTIONIST, SlateportCity_ContestLobby_Movement_ReceptionistExitCounter
	waitmovement 0
	playse SE_BRIDGE_WALK
	setmetatile 4, 2, METATILE_Contest_CounterFlap_Top, TRUE
	setmetatile 4, 3, METATILE_Contest_CounterFlap_Bottom, TRUE
	special DrawWholeMapView
	delay 20
	applymovement LOCALID_SLATEPORT_CONTEST_RECEPTIONIST, SlateportCity_ContestLobby_Movement_ReceptionistFacePlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, SlateportCity_ContestLobby_Movement_PlayerFaceReceptionist
	waitmovement 0
	msgbox LilycoveCity_ContestLobby_Text_ComeThroughHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_CONTEST_RECEPTIONIST, SlateportCity_ContestLobby_Movement_ReceptionistWalkToStage
	applymovement LOCALID_PLAYER, SlateportCity_ContestLobby_Movement_PlayerWalkToStage
	waitmovement 0
	releaseall
	return

SlateportCity_ContestLobby_Movement_PlayerWalkToStage:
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

SlateportCity_ContestLobby_Movement_PlayerFaceReceptionist:
	walk_in_place_faster_left
	step_end

SlateportCity_ContestLobby_Movement_ReceptionistApproachCounter:
	walk_left
	walk_in_place_faster_down
	step_end

SlateportCity_ContestLobby_Movement_ReceptionistExitCounter:
	walk_down
	walk_down
	walk_in_place_faster_up
	step_end

SlateportCity_ContestLobby_Movement_ReceptionistWalkToStage:
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	delay_8
	set_invisible
	step_end

SlateportCity_ContestLobby_Movement_ReceptionistFacePlayer:
	walk_in_place_faster_right
	step_end

@ Two-person Berry Blender at the lower machine, as in the RS lobby.
SlateportCity_ContestLobby_EventScript_BerryBlender::
	lockall
	setvar NUM_OPPONENTS, 2
	applymovement LOCALID_SLATEPORT_CONTEST_BLENDER_PARTICIPANT, Common_Movement_FaceOriginalDirection
	applymovement LOCALID_SLATEPORT_CONTEST_BLENDER_LEADER, BerryBlender_Movement_BlendLeaderWalkInPlace
	waitmovement 0
	msgbox BerryBlender_Text_WantToBlendPokeblocksWithUs, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, BerryBlender_EventScript_TryUseBerryBlender2
	goto BerryBlender_EventScript_DeclineBlender2
	end

@ Solo Berry Blender at the upper machine, as in the RS lobby.
SlateportCity_ContestLobby_EventScript_BerryBlenderSolo::
	lockall
	setvar NUM_OPPONENTS, 0
	msgbox SlateportCity_ContestLobby_Text_UseBerryBlenderSolo, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SlateportCity_ContestLobby_EventScript_TryUseBerryBlenderSolo
	msgbox BerryBlender_Text_ThatsTooBad, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_ContestLobby_EventScript_TryUseBerryBlenderSolo::
	specialvar VAR_RESULT, PlayerHasBerries
	goto_if_eq VAR_RESULT, FALSE, BerryBlender_EventScript_Blender2NoBerries
	checkitem ITEM_POKEBLOCK_CASE
	goto_if_eq VAR_RESULT, FALSE, BerryBlender_EventScript_Blender2NoCase
	specialvar VAR_RESULT, GetFirstFreePokeblockSlot
	goto_if_eq VAR_RESULT, 65535, BerryBlender_EventScript_Blender2CaseFull
	msgbox BerryBlender_Text_LetsBerryBlender2, MSGBOX_DEFAULT
	goto BerryBlender_EventScript_DoBerryBlending
	end

SlateportCity_ContestLobby_EventScript_Man::
	msgbox SlateportCity_ContestLobby_Text_Man, MSGBOX_NPC
	end

SlateportCity_ContestLobby_EventScript_Girl::
	msgbox SlateportCity_ContestLobby_Text_Girl, MSGBOX_NPC
	end

SlateportCity_ContestLobby_EventScript_Boy::
	msgbox SlateportCity_ContestLobby_Text_Boy, MSGBOX_NPC
	end

SlateportCity_ContestLobby_EventScript_LittleGirl::
	msgbox SlateportCity_ContestLobby_Text_LittleGirl, MSGBOX_NPC
	end

SlateportCity_ContestLobby_EventScript_Woman::
	msgbox SlateportCity_ContestLobby_Text_Woman, MSGBOX_NPC
	end

SlateportCity_ContestLobby_Text_UseBerryBlenderSolo:
	.string "{JPN}きのみブレンダーを\n使いますか?$"

SlateportCity_ContestLobby_Text_Man:
	.string "{JPN}ここは スーパーランクの\n会場だ\pノーマルで 優勝した\nポケモンが 集まるんだよ!$"

SlateportCity_ContestLobby_Text_Girl:
	.string "{JPN}ポロックを あげると\nコンディションが 上がるよ!$"

SlateportCity_ContestLobby_Text_Boy:
	.string "{JPN}早く 混ぜようぜ!!$"

SlateportCity_ContestLobby_Text_LittleGirl:
	.string "{JPN}ポロックケースは\n受付で もらえるよ!$"

SlateportCity_ContestLobby_Text_Woman:
	.string "{JPN}壁には 優勝した ポケモンの\n絵が かざってあるのよ$"
