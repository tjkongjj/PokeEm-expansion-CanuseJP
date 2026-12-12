MagmaHideout_3F_2R_MapScripts::
	.byte 0

MagmaHideout_3F_2R_EventScript_Grunt10::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_10, MagmaHideout_3F_2R_Text_Grunt10Intro, MagmaHideout_3F_2R_Text_Grunt10Defeat
	msgbox MagmaHideout_3F_2R_Text_Grunt10PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_3F_2R_Text_Grunt10Intro:
	.string "あのな リーダーの 言うことは\nオレにも よく 分かるんだけど な\p超古代ポケモンを 掘り出したり\n人の 隕石を 横取りしたり\l何か それって ちょっと やり過ぎ\lのような 気がするんだよ な\pおまえ どう 思う?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MagmaHideout_3F_2R_Text_Grunt10Defeat:
	.string "やっぱり 何か 間違ってる よなあ?"
	.string "$"

MagmaHideout_3F_2R_Text_Grunt10PostBattle:
	.string "勝負に 負けて スッキリしたよ!\pオレも 今度 リーダーに 会ったら\n実際 どうなのか 聞いて みるよ!"
	.string ""
	.string "$"
