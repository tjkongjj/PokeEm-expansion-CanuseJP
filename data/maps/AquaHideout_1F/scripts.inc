AquaHideout_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AquaHideout_1F_OnTransition
	.byte 0

AquaHideout_1F_OnTransition:
	checktrainerflag TRAINER_SHELLY_WEATHER_INSTITUTE
	goto_if FALSE, AquaHideout_1F_OnTransitionEnd
	goto_if_set FLAG_RECEIVED_SHARPEDONITE, AquaHideout_1F_OnTransitionMaybeHideGrunt
	clearflag FLAG_HIDE_AQUA_HIDEOUT_1F_GRUNT_1_BLOCKING_ENTRANCE
	end

AquaHideout_1F_OnTransitionMaybeHideGrunt:
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, AquaHideout_1F_OnTransitionHideGrunt
	end

AquaHideout_1F_OnTransitionHideGrunt:
	setflag FLAG_HIDE_AQUA_HIDEOUT_1F_GRUNT_1_BLOCKING_ENTRANCE
	end

AquaHideout_1F_OnTransitionEnd:
	end

@ The below two entrance guards give hints about what to do to progress the story
AquaHideout_1F_EventScript_HideoutEntranceGrunt1::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_SHARPEDONITE, AquaHideout_1F_EventScript_HideoutEntranceGrunt1Normal
	checktrainerflag TRAINER_SHELLY_WEATHER_INSTITUTE
	goto_if FALSE, AquaHideout_1F_EventScript_HideoutEntranceGrunt1Normal
	msgbox AquaHideout_1F_Text_GiveSharpedonite, MSGBOX_DEFAULT
	giveitem ITEM_SHARPEDONITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_SHARPEDONITE
	release
	end

AquaHideout_1F_EventScript_HideoutEntranceGrunt1Normal::
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, AquaHideout_1F_EventScript_SlateportHint1
	goto_if_set FLAG_RECEIVED_RED_OR_BLUE_ORB, AquaHideout_1F_EventScript_MagmaHideoutHint1
	msgbox AquaHideout_1F_Text_OurBossIsSnatchingSomething, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_MagmaHideoutHint1::
	msgbox AquaHideout_1F_Text_WhereMightMagmaHideoutBe, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_SlateportHint1::
	msgbox AquaHideout_1F_Text_BossWentToJackASubmarine, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_HideoutEntranceGrunt2::
	lock
	faceplayer
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, AquaHideout_1F_EventScript_SlateportHint2
	goto_if_set FLAG_RECEIVED_RED_OR_BLUE_ORB, AquaHideout_1F_EventScript_MagmaHideoutHint2
	msgbox AquaHideout_1F_Text_BossIsOnRoute122, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_MagmaHideoutHint2::
	msgbox AquaHideout_1F_Text_TeamMagmaAtMtChimney, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_SlateportHint2::
	msgbox AquaHideout_1F_Text_BossIsInSlateportCity, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_1, AquaHideout_1F_Text_Grunt1Intro, AquaHideout_1F_Text_Grunt1Defeat, AquaHideout_1F_EventScript_Grunt1Defeated
	msgbox AquaHideout_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_1F_EventScript_Grunt1Defeated::
	msgbox AquaHideout_1F_Text_Grunt1PostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_Text_OurBossIsSnatchingSomething:
	.string "何だ 何だ!\nおれたち アクアだんに 何の 用だ!\pリーダーだったら 今 大事な ものを\nぶんどりに 出かけていて 留守だぞ!\p……どこに 行ったのか だって?\pわはははっ! そんな 大事な ことを\n教えられる わけ ないだろうが!$"

AquaHideout_1F_Text_WhereMightMagmaHideoutBe:
	.string "何だ 何だ!\nおまえは マグマだんの 下っ端か!?\pマグマだんめ アジトで すごいポケモンを\n目覚めさせる つもり らしいな!\pえーい! アジトは\n一体 どこに あるって いうんだ!$"

AquaHideout_1F_Text_BossWentToJackASubmarine:
	.string "何だ 何だ!\nおれたち アクアだんに 何の 用だ!\pリーダーだったら 今 潜水艇を\nぶんどりに 出かけていて 留守だぞ!\p……どこに 行ったのか だって?\pわはははっ! そんな 大事な ことを\n教えられる わけ ないだろうが!$"

AquaHideout_1F_Text_BossIsOnRoute122:
	.string "何だ 何だ!\nおれたち アクアだんに 何の 用だ!\pリーダーは 今 122番 水道の\nおくりびやまに 向かっていて 留守だぞ!\p……何しに 行ったのか だって?\pわはははっ! そんな 大事な ことを\n教えられる わけ ないだろうが!$"

AquaHideout_1F_Text_TeamMagmaAtMtChimney:
	.string "何だ 何だ!\nおまえは マグマだんの 下っ端か!?\pえんとつやまには マグマだんが 狙う\nすごい ポケモンが いるらしいな!\pえーい! そいつは\n一体 どんな ポケモン なんだ!$"

AquaHideout_1F_Text_BossIsInSlateportCity:
	.string "何だ 何だ!\nおれたち アクアだんに 何の 用だ!\pリーダーは 今 カイナシティに\n向かっていて 留守だぞ!\p……何しに 行ったのか だって?\pわはははっ! そんな 大事な ことを\n教えられる わけ ないだろうが!$"

AquaHideout_1F_Text_Grunt1Intro:
	.string "ややや!\n怪しい 人物を 発見ーん!$"

AquaHideout_1F_Text_Grunt1Defeat:
	.string "うーむ 負けちまったかー!$"

AquaHideout_1F_Text_Grunt1PostBattle:
	.string "勝負には 負けたが\nおれは 役目を 果たしたのだ……$"

AquaHideout_1F_Text_GiveSharpedonite:
	.string "{JPN}イズミさまに 勝つとは……\nこいつは 参ったぜ\pサメハダナイトを やるから\n見逃して くれよ$"
