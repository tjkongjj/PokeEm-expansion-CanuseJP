Route114_FossilManiacsHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route114_FossilManiacsHouse_OnTransition
	.byte 0

Route114_FossilManiacsHouse_OnTransition:
	setflag FLAG_LANDMARK_FOSSIL_MANIACS_HOUSE
	end

Route114_FossilManiacsHouse_EventScript_FossilManiacsBrother::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_DIG, Route114_FossilManiacsHouse_EventScript_ReceivedDig
	msgbox Route114_FossilManiacsHouse_Text_HaveThisToDigLikeMyBrother, MSGBOX_DEFAULT
	giveitem ITEM_TM_DIG
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_DIG
	release
	end

Route114_FossilManiacsHouse_EventScript_ReceivedDig::
	msgbox Route114_FossilManiacsHouse_Text_DigReturnsYouToEntrance, MSGBOX_DEFAULT
	release
	end

Route114_FossilManiacsHouse_EventScript_RockDisplay::
	msgbox Route114_FossilManiacsHouse_Text_RocksFillDisplayCase, MSGBOX_SIGN
	end

Route114_FossilManiacsHouse_EventScript_Bookshelf::
	msgbox Route114_FossilManiacsHouse_Text_CrammedWithBooks, MSGBOX_SIGN
	end

Route114_FossilManiacsHouse_Text_HaveThisToDigLikeMyBrother:
	.string "ぼくの にいちゃん かせきマニア……\n化石 大好き ナイスガイ さ……\pちなみに あなを ほるのも 大好きで……\nこの あなも 自分で ほったんだ……\pこれを あげるから……\nきみも にいちゃん みたいに\lあなを ほってみなよ……$"

Route114_FossilManiacsHouse_Text_DigReturnsYouToEntrance:
	.string "ちなみに ポケモンが あなをほると\nどうくつの 入り口 まで\lいっしゅんで もどれるんだ……$"

Route114_FossilManiacsHouse_Text_RocksFillDisplayCase:
	.string "ケースの中に 変わった 形の 石が\nいくつも 飾ってある……$"

Route114_FossilManiacsHouse_Text_CrammedWithBooks:
	.string "『地層が できるまで』\n"
	.string "『雨 降って 地面 固まる』\l"
	.string "『石と 土と 岩石と』\p"
	.string "たくさんの 本が 並んでる!$"
