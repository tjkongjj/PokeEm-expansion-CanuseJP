MagmaHideout_2F_1R_MapScripts::
	.byte 0

MagmaHideout_2F_1R_EventScript_Grunt14::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_14, MagmaHideout_2F_1R_Text_Grunt14Intro, MagmaHideout_2F_1R_Text_Grunt14Defeat
	msgbox MagmaHideout_2F_1R_Text_Grunt14PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_1R_EventScript_Grunt3::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_3, MagmaHideout_2F_1R_Text_Grunt3Intro, MagmaHideout_2F_1R_Text_Grunt3Defeat
	msgbox MagmaHideout_2F_1R_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_1R_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_4, MagmaHideout_2F_1R_Text_Grunt4Intro, MagmaHideout_2F_1R_Text_Grunt4Defeat
	msgbox MagmaHideout_2F_1R_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_1R_EventScript_Grunt5::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_5, MagmaHideout_2F_1R_Text_Grunt5Intro, MagmaHideout_2F_1R_Text_Grunt5Defeat
	msgbox MagmaHideout_2F_1R_Text_Grunt5PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_1R_Text_Grunt14Intro:
	.string "むむむ!\pここに 入って これるのは\nマグマだんの メンバー だけのはず!\pなのに あなたは\nマグマだんの 服を 着ていない……\pえーい 怪しい やつめ!\nわたしと 勝負 しなさい!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MagmaHideout_2F_1R_Text_Grunt14Defeat:
	.string "あわわわ……\nマグマだんの プライドが……"
	.string "$"

MagmaHideout_2F_1R_Text_Grunt14PostBattle:
	.string "寒がりの 人は\nマグマだんに 入ると いいわよ"
	.string "$"

MagmaHideout_2F_1R_Text_Grunt3Intro:
	.string "こらこら!\pオレの 目の前を 黙って\n素通り させる わけには いかねーぞ!"
	.string ""
	.string "$"

MagmaHideout_2F_1R_Text_Grunt3Defeat:
	.string "うはっ! 負けましたっ!"
	.string "$"

MagmaHideout_2F_1R_Text_Grunt3PostBattle:
	.string "こんなことなら 素通り していって\nもらうほうが よかったかも……"
	.string "$"

MagmaHideout_2F_1R_Text_Grunt4Intro:
	.string "やや! 怪しい やつめ!"
	.string "$"

MagmaHideout_2F_1R_Text_Grunt4Defeat:
	.string "ぬおお……$"

MagmaHideout_2F_1R_Text_Grunt4PostBattle:
	.string "勝負に 負けたのに\nまだ ここを ぐるぐる 回る\l必要が あるんだろうか?"
	.string ""
	.string "$"

MagmaHideout_2F_1R_Text_Grunt5Intro:
	.string "むむ! 怪しい やつめ!"
	.string "$"

MagmaHideout_2F_1R_Text_Grunt5Defeat:
	.string "うぬぬ……$"

MagmaHideout_2F_1R_Text_Grunt5PostBattle:
	.string "オレ 本当は ポケモン勝負\nあんまり 得意じゃ ないんだよね$"
