MagmaHideout_2F_2R_MapScripts::
	.byte 0

MagmaHideout_2F_2R_EventScript_Grunt15::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_15, MagmaHideout_2F_2R_Text_Grunt15Intro, MagmaHideout_2F_2R_Text_Grunt15Defeat
	msgbox MagmaHideout_2F_2R_Text_Grunt15PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_2R_EventScript_Grunt6::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_6, MagmaHideout_2F_2R_Text_Grunt6Intro, MagmaHideout_2F_2R_Text_Grunt6Defeat
	msgbox MagmaHideout_2F_2R_Text_Grunt6PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_2R_EventScript_Grunt7::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_7, MagmaHideout_2F_2R_Text_Grunt7Intro, MagmaHideout_2F_2R_Text_Grunt7Defeat
	msgbox MagmaHideout_2F_2R_Text_Grunt7PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_2R_EventScript_Grunt8::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_8, MagmaHideout_2F_2R_Text_Grunt8Intro, MagmaHideout_2F_2R_Text_Grunt8Defeat
	msgbox MagmaHideout_2F_2R_Text_Grunt8PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_2R_Text_Grunt15Intro:
	.string "あなたに 恨みは ないけど\nこれも 命令 だからね!"
	.string "$"

MagmaHideout_2F_2R_Text_Grunt15Defeat:
	.string "わたしは 負けたけど……$"

MagmaHideout_2F_2R_Text_Grunt15PostBattle:
	.string "とんでもないものを 掘り出した!\nあいいろのたまも 手に入れた!\p後は リーダーが……\nふふふ…… ふはははは!"
	.string ""
	.string ""
	.string "$"

MagmaHideout_2F_2R_Text_Grunt6Intro:
	.string "オレって 暑がり なんだよ\nもしかして アクアだんに 入ったほうが\lよかったのかな?"
	.string "$"

MagmaHideout_2F_2R_Text_Grunt6Defeat:
	.string "やっぱり オレ\nマグマだんには 向いてないかも……"
	.string "$"

MagmaHideout_2F_2R_Text_Grunt6PostBattle:
	.string "こんなところに いると\n海が 恋しく なったり しないか?"
	.string "$"

MagmaHideout_2F_2R_Text_Grunt7Intro:
	.string "時々 地響きが 聞こえるんだよ\pそれって 火山の 振動 かな?\nそれとも グラ……\pおっとっと 何でもないよ!"
	.string ""
	.string ""
	.string ""
	.string "$"

MagmaHideout_2F_2R_Text_Grunt7Defeat:
	.string "うーむ\n火山のように 熱いな 君は!"
	.string "$"

MagmaHideout_2F_2R_Text_Grunt7PostBattle:
	.string "オレは たまたま おまえに 負けたが\nマグマだんの 目的は\lまもなく 達成 されるのさ!"
	.string ""
	.string ""
	.string "$"

MagmaHideout_2F_2R_Text_Grunt8Intro:
	.string "マグマのしるしを どこかに 落とした\nって 大騒ぎ してるやつが いたけど\p……あ! もしかして\nそれ 拾ったの おまえ?"
	.string ""
	.string ""
	.string "$"

MagmaHideout_2F_2R_Text_Grunt8Defeat:
	.string "うーん 何て やつだ……$"

MagmaHideout_2F_2R_Text_Grunt8PostBattle:
	.string "何か…… オレたちの 計画\n失敗 するような 気が してきたよ"
	.string "$"
