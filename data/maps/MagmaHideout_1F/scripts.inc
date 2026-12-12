MagmaHideout_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MagmaHideout_1F_OnTransition
	.byte 0

MagmaHideout_1F_OnTransition:
	setvar VAR_JAGGED_PASS_ASH_WEATHER, 0
	end

MagmaHideout_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_1, MagmaHideout_1F_Text_Grunt1Intro, MagmaHideout_1F_Text_Grunt1Defeat
	msgbox MagmaHideout_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_1F_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_2, MagmaHideout_1F_Text_Grunt2Intro, MagmaHideout_1F_Text_Grunt2Defeat
	msgbox MagmaHideout_1F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_1F_Text_Grunt1Intro:
	.string "マグマだんは 号令が かかったとき\n早く 整列した 順番で\l重要な 場所の\l警備を 任せて もらえるんだぜ!\pオレが こんな 隅っこに いるのは\n遅刻 ばっかり してるからさ!"
	.string ""
	.string ""
	.string ""
	.string "$"

MagmaHideout_1F_Text_Grunt1Defeat:
	.string "トレーニングにも 遅刻する オレだ!\n我ながら 弱いぜ……"
	.string ""
	.string "$"

MagmaHideout_1F_Text_Grunt1PostBattle:
	.string "分かったよ 今度から もう少し\n頑張って みるよ……"
	.string "$"

MagmaHideout_1F_Text_Grunt2Intro:
	.string "リーダーに 言われた とおり\nえんとつやまを どんどん 掘っていたら\lとんでもねえモンが 出ちまった!\p何が 出たかって?\pふははは!\nオレを 倒せたら 教えて やるよ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MagmaHideout_1F_Text_Grunt2Defeat:
	.string "むぐぅ…… 倒されちまった!"
	.string "$"

MagmaHideout_1F_Text_Grunt2PostBattle:
	.string "やっぱり 教えるの やーめた!\nどうせ 奥まで 行けば 分かることさ!\pおまえも 後に お楽しみを\n残して おいたほうが いいだろ?"
	.string ""
	.string ""
	.string "$"
