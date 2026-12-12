SeafloorCavern_Room1_MapScripts::
	.byte 0

SeafloorCavern_Room1_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_1, SeafloorCavern_Room1_Text_Grunt1Intro, SeafloorCavern_Room1_Text_Grunt1Defeat
	msgbox SeafloorCavern_Room1_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room1_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_2, SeafloorCavern_Room1_Text_Grunt2Intro, SeafloorCavern_Room1_Text_Grunt2Defeat
	msgbox SeafloorCavern_Room1_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room1_Text_Grunt1Intro:
	.string "子供に 用は ねーんだ\nほら さっさと 帰れよ!$"

SeafloorCavern_Room1_Text_Grunt1Defeat:
	.string "おれが 帰りたいよー!$"

SeafloorCavern_Room1_Text_Grunt1PostBattle:
	.string "早く 幹部に なって\n下っ端を しごいて やりたい……$"

SeafloorCavern_Room1_Text_Grunt2Intro:
	.string "潜水艇 小っちゃいからよー\n体の あちこちが 痛い じゃねーか!$"

SeafloorCavern_Room1_Text_Grunt2Defeat:
	.string "負けたら\n痛い じゃねーか!$"

SeafloorCavern_Room1_Text_Grunt2PostBattle:
	.string "奪った 潜水艇の 乗り心地\nありゃ 最悪 だな!\lとにかく 狭すぎ じゃねーか!$"
