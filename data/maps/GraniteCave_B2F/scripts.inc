GraniteCave_B2F_MapScripts::
	.byte 0


GraniteCave_B2F_EventScript_RockiumZ::
	trainerbattle_single TRAINER_Z_ROCKIUM_HIKER, GraniteCave_B2F_Text_RockiumZIntro, GraniteCave_B2F_Text_RockiumZDefeat, GraniteCave_B2F_EventScript_RockiumZGive
	goto_if_unset FLAG_RECEIVED_ROCKIUM_Z, GraniteCave_B2F_EventScript_RockiumZGiveTalk
	msgbox GraniteCave_B2F_Text_RockiumZPostBattle, MSGBOX_AUTOCLOSE
	end

GraniteCave_B2F_EventScript_RockiumZGiveTalk::
	lock
	faceplayer
	goto GraniteCave_B2F_EventScript_RockiumZGive

GraniteCave_B2F_EventScript_RockiumZGive::
	msgbox GraniteCave_B2F_Text_RockiumZGive, MSGBOX_DEFAULT
	giveitem ITEM_ROCKIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_ROCKIUM_Z
	release
	end

GraniteCave_B2F_Text_RockiumZIntro:
	.string "{JPN}いしのどうくつの 奥で\n岩と 向き合って いたんだ\pわしの いわに 勝てたら\nイワZを ゆずろう!$"

GraniteCave_B2F_Text_RockiumZDefeat:
	.string "{JPN}岩が くだけて しまった……$"

GraniteCave_B2F_Text_RockiumZGive:
	.string "{JPN}約束の イワZだ\n受け取ってくれ$"

GraniteCave_B2F_Text_RockiumZPostBattle:
	.string "{JPN}イワの Zワザは\nどっしり 構えて 撃つのだ$"
