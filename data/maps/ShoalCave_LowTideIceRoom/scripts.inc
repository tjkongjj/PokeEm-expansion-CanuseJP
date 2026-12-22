ShoalCave_LowTideIceRoom_MapScripts::
	.byte 0


ShoalCave_LowTideIceRoom_EventScript_IciumZ::
	trainerbattle_single TRAINER_Z_ICIUM_BEAUTY, ShoalCave_LowTideIceRoom_Text_IciumZIntro, ShoalCave_LowTideIceRoom_Text_IciumZDefeat, ShoalCave_LowTideIceRoom_EventScript_IciumZGive
	goto_if_unset FLAG_RECEIVED_ICIUM_Z, ShoalCave_LowTideIceRoom_EventScript_IciumZGiveTalk
	msgbox ShoalCave_LowTideIceRoom_Text_IciumZPostBattle, MSGBOX_AUTOCLOSE
	end

ShoalCave_LowTideIceRoom_EventScript_IciumZGiveTalk::
	lock
	faceplayer
	goto ShoalCave_LowTideIceRoom_EventScript_IciumZGive

ShoalCave_LowTideIceRoom_EventScript_IciumZGive::
	msgbox ShoalCave_LowTideIceRoom_Text_IciumZGive, MSGBOX_DEFAULT
	giveitem ITEM_ICIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_ICIUM_Z
	release
	end

ShoalCave_LowTideIceRoom_Text_IciumZIntro:
	.string "{JPN}干潮の 氷の部屋まで\nよく 来たわね\pわたしの こおりに 勝てたら\nコオリZを あげるわ$"

ShoalCave_LowTideIceRoom_Text_IciumZDefeat:
	.string "{JPN}氷が とけて しまったわ……$"

ShoalCave_LowTideIceRoom_Text_IciumZGive:
	.string "{JPN}約束の コオリZよ\n受け取って ちょうだい$"

ShoalCave_LowTideIceRoom_Text_IciumZPostBattle:
	.string "{JPN}コオリの Zワザは\n静かに 冷たく 決めるのよ$"
