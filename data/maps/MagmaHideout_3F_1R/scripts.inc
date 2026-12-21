MagmaHideout_3F_1R_MapScripts::
	.byte 0

MagmaHideout_3F_1R_EventScript_Grunt9::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_9, MagmaHideout_3F_1R_Text_Grunt9Intro, MagmaHideout_3F_1R_Text_Grunt9Defeat
	msgbox MagmaHideout_3F_1R_Text_Grunt9PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_3F_1R_EventScript_Grunt16::
	trainerbattle_single TRAINER_HOMURA_MAGMA_HIDEOUT, MagmaHideout_3F_1R_Text_Grunt16Intro, MagmaHideout_3F_1R_Text_Grunt16Defeat
	msgbox MagmaHideout_3F_1R_Text_Grunt16PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_3F_1R_Text_Grunt9Intro:
	.string "何で オレは こんなところの\n担当 なんだよ!\p左の耳 が 熱い じゃねーか!"
	.string ""
	.string "$"

MagmaHideout_3F_1R_Text_Grunt9Defeat:
	.string "熱くて ヘロヘロ……$"

MagmaHideout_3F_1R_Text_Grunt9PostBattle:
	.string "こんな マグマだらけの 火山の 中で\nフードを かぶってる オレたち 変?"
	.string "$"

MagmaHideout_3F_1R_Text_Grunt16Intro:
	.string "ウヒョヒョ! オレたちは リーダーが\n目指している 素晴らしい 目的を\l実現 するために 集まったんだ!\pアクアだん だろうが\n通りすがりの お子さま だろうが\l邪魔を するなら 許さねえ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MagmaHideout_3F_1R_Text_Grunt16Defeat:
	.string "ウヒョ…… 侮れない 人だぜ!"
	.string "$"

MagmaHideout_3F_1R_Text_Grunt16PostBattle:
	.string "ウヒョヒョ! 正しいのは マグマだんだ!\nアクアだんの 言うことなんか\l嘘 ばっかりだから 信じちゃ ダメだぜ!"
	.string ""
	.string ""
	.string "$"
