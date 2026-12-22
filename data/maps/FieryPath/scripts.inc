FieryPath_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FieryPath_OnTransition
	.byte 0

FieryPath_OnTransition:
	call_if_unset FLAG_LANDMARK_FIERY_PATH, FieryPath_EventScript_MoveScottToFallarbor
	setflag FLAG_LANDMARK_FIERY_PATH
	end

FieryPath_EventScript_MoveScottToFallarbor::
	setflag FLAG_HIDE_VERDANTURF_TOWN_SCOTT
	clearflag FLAG_HIDE_FALLARBOR_TOWN_BATTLE_TENT_SCOTT
	return


FieryPath_EventScript_FiriumZ::
	trainerbattle_single TRAINER_Z_FIRIUM_KINDLER, FieryPath_Text_FiriumZIntro, FieryPath_Text_FiriumZDefeat, FieryPath_EventScript_FiriumZGive
	goto_if_unset FLAG_RECEIVED_FIRIUM_Z, FieryPath_EventScript_FiriumZGiveTalk
	msgbox FieryPath_Text_FiriumZPostBattle, MSGBOX_AUTOCLOSE
	end

FieryPath_EventScript_FiriumZGiveTalk::
	lock
	faceplayer
	goto FieryPath_EventScript_FiriumZGive

FieryPath_EventScript_FiriumZGive::
	msgbox FieryPath_Text_FiriumZGive, MSGBOX_DEFAULT
	giveitem ITEM_FIRIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_FIRIUM_Z
	release
	end

FieryPath_Text_FiriumZIntro:
	.string "{JPN}ほのおの ぬけみちの 奥で\n修行して いたんだ\pわしの ほのおに 勝てたら\nホノオZを ゆずろう!$"

FieryPath_Text_FiriumZDefeat:
	.string "{JPN}燃え尽きた……\n約束の ものだ$"

FieryPath_Text_FiriumZGive:
	.string "{JPN}約束の ホノオZだ\n受け取ってくれ$"

FieryPath_Text_FiriumZPostBattle:
	.string "{JPN}ホノオの Zワザは\n熱い ハートで 撃つのだぞ$"
