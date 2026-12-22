MeteorFalls_B1F_2R_MapScripts::
	.byte 0

@ Mega Stone hidden placement (2026-12-22): post-Hall-of-Fame gate, so this
@ is a sign-type bg_event + script instead of a hidden_item.
MeteorFalls_B1F_2R_EventScript_Salamencite::
	goto_if_set FLAG_HIDDEN_ITEM_MEGA_SALAMENCITE, MeteorFalls_B1F_2R_EventScript_SalamenciteEnd
	goto_if_unset FLAG_SYS_GAME_CLEAR, MeteorFalls_B1F_2R_EventScript_SalamenciteEnd
	lock
	msgbox MeteorFalls_B1F_2R_Text_Salamencite, MSGBOX_DEFAULT
	giveitem ITEM_SALAMENCITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_HIDDEN_ITEM_MEGA_SALAMENCITE
	release
MeteorFalls_B1F_2R_EventScript_SalamenciteEnd::
	end

MeteorFalls_B1F_2R_Text_Salamencite:
	.string "{JPN}岩の かげに 何か\n光るものが ある!$"

MeteorFalls_B1F_2R_EventScript_DragoniumZ::
	trainerbattle_single TRAINER_Z_DRAGONIUM_TAMER, MeteorFalls_B1F_2R_Text_DragoniumZIntro, MeteorFalls_B1F_2R_Text_DragoniumZDefeat, MeteorFalls_B1F_2R_EventScript_DragoniumZGive
	goto_if_unset FLAG_RECEIVED_DRAGONIUM_Z, MeteorFalls_B1F_2R_EventScript_DragoniumZGiveTalk
	goto_if_unset FLAG_RECEIVED_KOMMONIUM_Z, MeteorFalls_B1F_2R_EventScript_KommoniumZCheckTalk
	msgbox MeteorFalls_B1F_2R_Text_DragoniumZPostBattle, MSGBOX_AUTOCLOSE
	end

MeteorFalls_B1F_2R_EventScript_DragoniumZGiveTalk::
	lock
	faceplayer
	goto MeteorFalls_B1F_2R_EventScript_DragoniumZGive

MeteorFalls_B1F_2R_EventScript_DragoniumZGive::
	msgbox MeteorFalls_B1F_2R_Text_DragoniumZGive, MSGBOX_DEFAULT
	giveitem ITEM_DRAGONIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_DRAGONIUM_Z
	goto_if_unset FLAG_RECEIVED_KOMMONIUM_Z, MeteorFalls_B1F_2R_EventScript_KommoniumZCheck
	release
	end

MeteorFalls_B1F_2R_EventScript_KommoniumZCheckTalk::
	lock
	faceplayer
	goto MeteorFalls_B1F_2R_EventScript_KommoniumZCheck

MeteorFalls_B1F_2R_EventScript_KommoniumZCheck::
	setvar VAR_0x8004, SPECIES_KOMMO_O
	special DoesPlayerPartyContainSpecies
	goto_if_eq VAR_RESULT, FALSE, MeteorFalls_B1F_2R_EventScript_DragoniumZPostTalk
	msgbox MeteorFalls_B1F_2R_Text_KommoniumZGive, MSGBOX_DEFAULT
	giveitem ITEM_KOMMONIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_KOMMONIUM_Z
	release
	end

MeteorFalls_B1F_2R_EventScript_DragoniumZPostTalk::
	msgbox MeteorFalls_B1F_2R_Text_DragoniumZPostBattle, MSGBOX_DEFAULT
	release
	end

MeteorFalls_B1F_2R_Text_DragoniumZIntro:
	.string "{JPN}流星の滝の 奥で\nドラゴンの 修行中だ\pオレの ドラゴンに 勝てたら\nドラゴンZを ゆずろう!$"

MeteorFalls_B1F_2R_Text_DragoniumZDefeat:
	.string "{JPN}竜の 意地が 折れた……$"

MeteorFalls_B1F_2R_Text_DragoniumZGive:
	.string "{JPN}約束の ドラゴンZだ\n受け取ってくれ$"

MeteorFalls_B1F_2R_Text_KommoniumZGive:
	.string "{JPN}おお ジャラランガを\n連れて いるのか\pならば キミに\nジャラランガZを 授けよう$"

MeteorFalls_B1F_2R_Text_DragoniumZPostBattle:
	.string "{JPN}ドラゴンの Zワザは\n誇りを かけて 撃つのだ$"
