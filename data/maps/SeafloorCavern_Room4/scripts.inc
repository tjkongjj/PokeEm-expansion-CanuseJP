SeafloorCavern_Room4_MapScripts::
	.byte 0

SeafloorCavern_Room4_EventScript_Grunt3::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_3, SeafloorCavern_Room4_Text_Grunt3Intro, SeafloorCavern_Room4_Text_Grunt3Defeat
	msgbox SeafloorCavern_Room4_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room4_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_4, SeafloorCavern_Room4_Text_Grunt4Intro, SeafloorCavern_Room4_Text_Grunt4Defeat
	msgbox SeafloorCavern_Room4_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room4_Text_Grunt3Intro:
	.string "誰だ おまえ?\nどこから 入ってきた?$"

SeafloorCavern_Room4_Text_Grunt3Defeat:
	.string "負けた……!$"

SeafloorCavern_Room4_Text_Grunt3PostBattle:
	.string "出口が 分かんねーんだよ\p怖がってる わけじゃ ねーぞ\n勘違い すんなよ!$"

SeafloorCavern_Room4_Text_Grunt4Intro:
	.string "あなた 誰?\nどこへ 行こうってのよ!?$"

SeafloorCavern_Room4_Text_Grunt4Defeat:
	.string "勝てなかった……!$"

SeafloorCavern_Room4_Text_Grunt4PostBattle:
	.string "この人ったら 潜水艇に\n地図を 忘れて 来ちゃったの!\pまったく 頼りに なんないんだから!$"
