Route109_SeashoreHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route109_SeashoreHouse_OnTransition
	.byte 0

Route109_SeashoreHouse_OnTransition:
	setflag FLAG_LANDMARK_SEASHORE_HOUSE
	end

Route109_SeashoreHouse_EventScript_Owner::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_SEASHORE_HOUSE, Route109_SeashoreHouse_EventScript_CheckWateriumZ
	goto_if_set FLAG_RECEIVED_6_SODA_POP, Route109_SeashoreHouse_EventScript_AlreadyReceivedSodaPop
	goto_if_set FLAG_DEFEATED_SEASHORE_HOUSE, Route109_SeashoreHouse_EventScript_DefeatedTrainers
	goto_if_set FLAG_TEMP_2, Route109_SeashoreHouse_EventScript_AlreadyGaveIntroduction
	msgbox Route109_SeashoreHouse_Text_SeashoreHouseIntro, MSGBOX_DEFAULT
	setflag FLAG_TEMP_2
	release
	end

Route109_SeashoreHouse_EventScript_AlreadyGaveIntroduction::
	msgbox Route109_SeashoreHouse_Text_ShowMeSomeHotMatches, MSGBOX_DEFAULT
	release
	end

Route109_SeashoreHouse_EventScript_DefeatedTrainers::
	msgbox Route109_SeashoreHouse_Text_TakeTheseSodaPopBottles, MSGBOX_DEFAULT
	giveitem ITEM_SODA_POP, 6
	goto_if_eq VAR_RESULT, FALSE, Route109_SeashoreHouse_EventScript_BagFull
	setflag FLAG_RECEIVED_6_SODA_POP
	release
	end

Route109_SeashoreHouse_EventScript_BagFull::
	msgbox Route109_SeashoreHouse_Text_BagFull, MSGBOX_DEFAULT
	release
	end

Route109_SeashoreHouse_EventScript_AlreadyReceivedSodaPop::
	showmoneybox 0, 0
	msgbox Route109_SeashoreHouse_Text_WantToBuySodaPop, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route109_SeashoreHouse_EventScript_BuySodaPop
	msgbox Route109_SeashoreHouse_Text_ThatsTooBad, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

Route109_SeashoreHouse_EventScript_BuySodaPop::
	checkmoney 300
	goto_if_eq VAR_RESULT, FALSE, Route109_SeashoreHouse_EventScript_NotEnoughMoney
	checkitemspace ITEM_SODA_POP
	goto_if_eq VAR_RESULT, FALSE, Route109_SeashoreHouse_EventScript_NotEnoughSpace
	msgbox Route109_SeashoreHouse_Text_HereYouGo, MSGBOX_DEFAULT
	removemoney 300
	updatemoneybox
.if OW_SHOW_ITEM_DESCRIPTIONS != OW_ITEM_DESCRIPTIONS_OFF
	hidemoneybox
	giveitem ITEM_SODA_POP
.else
	giveitem ITEM_SODA_POP
	hidemoneybox
.endif
	release
	end

Route109_SeashoreHouse_EventScript_NotEnoughMoney::
	msgbox Route109_SeashoreHouse_Text_NotEnoughMoney, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

Route109_SeashoreHouse_EventScript_NotEnoughSpace::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

Route109_SeashoreHouse_EventScript_Dwayne::
	trainerbattle_single TRAINER_DWAYNE, Route109_SeashoreHouse_Text_DwayneIntro, Route109_SeashoreHouse_Text_DwayneDefeated, Route109_SeashoreHouse_EventScript_CheckTrainersCompletion
	msgbox Route109_SeashoreHouse_Text_DwaynePostBattle, MSGBOX_AUTOCLOSE
	end

Route109_SeashoreHouse_EventScript_Johanna::
	trainerbattle_single TRAINER_JOHANNA, Route109_SeashoreHouse_Text_JohannaIntro, Route109_SeashoreHouse_Text_JohannaDefeated, Route109_SeashoreHouse_EventScript_CheckTrainersCompletion
	msgbox Route109_SeashoreHouse_Text_JohannaPostBattle, MSGBOX_AUTOCLOSE
	end

Route109_SeashoreHouse_EventScript_Simon::
	trainerbattle_single TRAINER_SIMON, Route109_SeashoreHouse_Text_SimonIntro, Route109_SeashoreHouse_Text_SimonDefeated, Route109_SeashoreHouse_EventScript_CheckTrainersCompletion
	msgbox Route109_SeashoreHouse_Text_SimonPostBattle, MSGBOX_AUTOCLOSE
	end

Route109_SeashoreHouse_EventScript_CheckTrainersCompletion::
	goto_if_not_defeated TRAINER_DWAYNE, Route109_SeashoreHouse_EventScript_TrainersNotCompleted
	goto_if_not_defeated TRAINER_JOHANNA, Route109_SeashoreHouse_EventScript_TrainersNotCompleted
	goto_if_not_defeated TRAINER_SIMON, Route109_SeashoreHouse_EventScript_TrainersNotCompleted
	setflag FLAG_DEFEATED_SEASHORE_HOUSE
	release
	end

Route109_SeashoreHouse_EventScript_TrainersNotCompleted::
	release
	end

Route109_SeashoreHouse_Text_SeashoreHouseIntro:
	.string "わし 海の家 の オヤジ!\n人呼んで うみサン!\pとにかく 熱い ポケモン勝負を\n見ることが 大好き なんだよねー!\pキミもねー 熱ーい ハートで\nここに いる トレーナー全員に\l勝てたら いいものを あげるよー$"

Route109_SeashoreHouse_Text_ShowMeSomeHotMatches:
	.string "熱ーい 勝負 見せてくれー!\pそのためだけに わし\nこの 海の家を やってるんだねー!$"

Route109_SeashoreHouse_Text_TakeTheseSodaPopBottles:
	.string "君 すごいねー!\n熱い ポケモン勝負 だったー\lわし 大満足 だよー!\pこれは 熱い 勝負を 見せてくれた\n君への お礼 だよー\pサイコソーダ 半ダース 持っていきなよー$"

Route109_SeashoreHouse_Text_BagFull:
	.string "と 思ったけど バッグ いっぱいかー\nじゃあ 預かっておくよー$"

Route109_SeashoreHouse_Text_WantToBuySodaPop:
	.string "ポケモンも 大好き サイコソーダ\n"
	.string "1本 300円 だよー\l"
	.string "買って いきなよー!$"

Route109_SeashoreHouse_Text_HereYouGo:
	.string "はいよー$"

Route109_SeashoreHouse_Text_NotEnoughMoney:
	.string "お金が ないよー$"

Route109_SeashoreHouse_Text_ThatsTooBad:
	.string "それは 残念 だねー$"

Route109_SeashoreHouse_Text_DwayneIntro:
	.string "この 海の家で 一番\n"
	.string "熱い ポケモン勝負が できるのは\l"
	.string "この オレさま だぜ!!$"

Route109_SeashoreHouse_Text_DwayneDefeated:
	.string "確かに 熱い 勝負 だった\n"
	.string "負けて 納得 って 感じ だぜ!$"

Route109_SeashoreHouse_Text_DwaynePostBattle:
	.string "オレは カイナに 来るたびに\n"
	.string "ここで 熱い 勝負と\l"
	.string "冷たい サイコソーダを 楽しむんだ!$"

Route109_SeashoreHouse_Text_JohannaIntro:
	.string "退屈な 勝負 なんて ムダ!\p"
	.string "燃え上がるような 勝負 こそ\n"
	.string "トレーナーと ポケモンを 鍛えるのよ!$"

Route109_SeashoreHouse_Text_JohannaDefeated:
	.string "熱い じゃない!$"

Route109_SeashoreHouse_Text_JohannaPostBattle:
	.string "あーあ のどが 渇いちゃった\n"
	.string "サイコソーダ 飲もうかな?$"

Route109_SeashoreHouse_Text_SimonIntro:
	.string "ぼくの ポケモンの すごいところ\n"
	.string "見せちゃうけど 泣かないでよ!$"

Route109_SeashoreHouse_Text_SimonDefeated:
	.string "……負けたけど 泣かないぞ$"

Route109_SeashoreHouse_Text_SimonPostBattle:
	.string "ポケモンが ぼくを 乗せて\n"
	.string "水の 上を 進む 技を 使えたら\l"
	.string "浮き輪も いらなくなるのに$"


Route109_SeashoreHouse_EventScript_CheckWateriumZ::
	goto_if_unset FLAG_RECEIVED_WATERIUM_Z, Route109_SeashoreHouse_EventScript_GiveWateriumZ
	goto_if_unset FLAG_RECEIVED_HAWLUCHANITE, Route109_SeashoreHouse_EventScript_GiveHawluchanite
	goto_if_set FLAG_RECEIVED_6_SODA_POP, Route109_SeashoreHouse_EventScript_AlreadyReceivedSodaPop
	goto Route109_SeashoreHouse_EventScript_DefeatedTrainers

Route109_SeashoreHouse_EventScript_GiveWateriumZ::
	msgbox Route109_SeashoreHouse_Text_GiveWateriumZ, MSGBOX_DEFAULT
	giveitem ITEM_WATERIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Route109_SeashoreHouse_EventScript_BagFull
	setflag FLAG_RECEIVED_WATERIUM_Z
	goto Route109_SeashoreHouse_EventScript_CheckWateriumZ

Route109_SeashoreHouse_EventScript_GiveHawluchanite::
	msgbox Route109_SeashoreHouse_Text_GiveHawluchanite, MSGBOX_DEFAULT
	giveitem ITEM_HAWLUCHANITE
	goto_if_eq VAR_RESULT, FALSE, Route109_SeashoreHouse_EventScript_BagFull
	setflag FLAG_RECEIVED_HAWLUCHANITE
	goto Route109_SeashoreHouse_EventScript_CheckWateriumZ

Route109_SeashoreHouse_Text_GiveWateriumZ:
	.string "{JPN}全員に 勝った 君には\nミズZも あげちゃうよー$"

Route109_SeashoreHouse_Text_GiveHawluchanite:
	.string "{JPN}ついでに ルチャブルナイトも\n持っていきなよー$"
