MauvilleCity_House1_MapScripts::
	.byte 0

MauvilleCity_House1_EventScript_RockSmashDude::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_ROCK_SMASH, MauvilleCity_House1_EventScript_ReceivedRockSmash
	msgbox MauvilleCity_House1_Text_ImRockSmashDudeTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_HM_ROCK_SMASH
	setflag FLAG_RECEIVED_HM_ROCK_SMASH
	setflag FLAG_HIDE_ROUTE_111_ROCK_SMASH_TIP_GUY
	msgbox MauvilleCity_House1_Text_ExplainRockSmash, MSGBOX_DEFAULT
	release
	end

MauvilleCity_House1_EventScript_ReceivedRockSmash::
	msgbox MauvilleCity_House1_Text_MonCanFlyOutOfSmashedRock, MSGBOX_DEFAULT
	release
	end

MauvilleCity_House1_Text_ImRockSmashDudeTakeThis:
	.string "ほっほう!\p僕のことを 岩砕きオヤジ\nなんて 呼ぶ人が いるらしいけど\l失礼 しちゃうね!\p僕は まだ オヤジ じゃないよ\nせめて 岩砕き兄さん と\l呼んでほしい ものだね!\pほっほう!\pそれはそれとして 君の ポケモン\nなかなか 強そうだな!\pよし 気に入った!\nこの ひでんマシンを あげよう!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_House1_Text_ExplainRockSmash:
	.string "それは ひでんマシン「いわくだき」!\p君の 行く手を 塞ぐ\n邪魔な 大岩が あっても\pその 秘伝を 使うことで\n砕いて しまえるのだ!\p頑張って 岩を 砕きたまえ!\nほっほう!\p"
	.string "{JPN}そうそう 岩を 砕くと カセキが\n出てくる ことも あるらしいよ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_House1_Text_MonCanFlyOutOfSmashedRock:
	.string "そうそう\n岩を 砕くと 隠れていた\lポケモンが 飛び出ることも あるからね!\pほっほう!"
	.string ""
	.string ""
	.string "$"
