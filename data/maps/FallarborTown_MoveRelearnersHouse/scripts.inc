FallarborTown_MoveRelearnersHouse_MapScripts::
	.byte 0

FallarborTown_MoveRelearnersHouse_EventScript_MoveRelearner::
	lockall
	applymovement LOCALID_MOVE_RELEARNER, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_ge VAR_MOVE_TUTOR_USE_COUNT, 10, FallarborTown_MoveRelearnersHouse_EventScript_UnlockedTutor
	goto_if_set FLAG_TEMP_1, FallarborTown_MoveRelearnersHouse_EventScript_AskTeachMove
	msgbox FallarborTown_MoveRelearnersHouse_Text_ImTheMoveTutor, MSGBOX_DEFAULT
	setflag FLAG_TEMP_1
	goto FallarborTown_MoveRelearnersHouse_EventScript_AskTeachMove
	end

FallarborTown_MoveRelearnersHouse_EventScript_UnlockedTutor::
	msgbox FallarborTown_MoveRelearnersHouse_Text_UnlockedGreeting, MSGBOX_DEFAULT
	goto Common_EventScript_MoveRelearnerPaid
	end

FallarborTown_MoveRelearnersHouse_EventScript_AskTeachMove::
	checkitem ITEM_HEART_SCALE
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_MoveRelearnersHouse_EventScript_ComeBackWithHeartScale
	msgbox FallarborTown_MoveRelearnersHouse_Text_ThatsAHeartScaleWantMeToTeachMove, MSGBOX_YESNO
	switch VAR_RESULT
	case NO, FallarborTown_MoveRelearnersHouse_EventScript_ComeBackWithHeartScale
	goto FallarborTown_MoveRelearnersHouse_EventScript_ChooseMon
	end

FallarborTown_MoveRelearnersHouse_EventScript_ChooseMon::
	msgbox FallarborTown_MoveRelearnersHouse_Text_TutorWhichMon, MSGBOX_DEFAULT
	setmoverelearnerstate MOVE_RELEARNER_LEVEL_UP_MOVES @ Specifically supposed to teach level up moves
	chooseboxmon SELECT_PC_MON_MOVE_RELEARNER
	waitstate
	goto_if_eq VAR_0x8004, PARTY_SLOT_CANCEL, FallarborTown_MoveRelearnersHouse_EventScript_ComeBackWithHeartScale
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, FallarborTown_MoveRelearnersHouse_EventScript_CantTeachEgg
	special Special_HasMoveToRelearn
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_MoveRelearnersHouse_EventScript_NoMoveToTeachMon
	goto FallarborTown_MoveRelearnersHouse_EventScript_ChooseMove
	end

FallarborTown_MoveRelearnersHouse_EventScript_ChooseMove::
	msgbox FallarborTown_MoveRelearnersHouse_Text_TeachWhichMove, MSGBOX_DEFAULT
	special TeachMoveRelearnerMove
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_MoveRelearnersHouse_EventScript_ChooseMon
	msgbox FallarborTown_MoveRelearnersHouse_Text_HandedOverHeartScale, MSGBOX_DEFAULT
	removeitem ITEM_HEART_SCALE
	addvar VAR_MOVE_TUTOR_USE_COUNT, 1
	goto_if_ge VAR_MOVE_TUTOR_USE_COUNT, 10, FallarborTown_MoveRelearnersHouse_EventScript_UnlockNow
	buffernumberstring STR_VAR_1, VAR_MOVE_TUTOR_USE_COUNT
	msgbox FallarborTown_MoveRelearnersHouse_Text_UseCountProgress, MSGBOX_DEFAULT
	goto FallarborTown_MoveRelearnersHouse_EventScript_ComeBackWithHeartScale
	end

FallarborTown_MoveRelearnersHouse_EventScript_UnlockNow::
	msgbox FallarborTown_MoveRelearnersHouse_Text_UnlockedNow, MSGBOX_DEFAULT
	releaseall
	end

FallarborTown_MoveRelearnersHouse_EventScript_NoMoveToTeachMon::
	msgbox FallarborTown_MoveRelearnersHouse_Text_DontHaveMoveToTeachPokemon, MSGBOX_DEFAULT
	goto FallarborTown_MoveRelearnersHouse_EventScript_ChooseMon
	end

FallarborTown_MoveRelearnersHouse_EventScript_CantTeachEgg::
	msgbox FallarborTown_MoveRelearnersHouse_Text_CantTeachEgg, MSGBOX_DEFAULT
	goto FallarborTown_MoveRelearnersHouse_EventScript_ChooseMon
	end

FallarborTown_MoveRelearnersHouse_EventScript_ComeBackWithHeartScale::
	msgbox FallarborTown_MoveRelearnersHouse_Text_ComeBackWithHeartScale, MSGBOX_DEFAULT
	releaseall
	end

FallarborTown_MoveRelearnersHouse_Text_ImTheMoveTutor:
	.string "僕 ポケモン わざマニア\pポケモンが 成長して 覚えていく\n技を 全て 知っていて\lポケモンに 教えることが できるんだ!\p僕が 今 集めている\nハートのウロコを くれたら\l知ってる 技を 教えてあげるよ!\pそうそう 10回 教えたら\nいいことが あるかもね! お楽しみに!$"

FallarborTown_MoveRelearnersHouse_Text_ThatsAHeartScaleWantMeToTeachMove:
	.string "おおっ!\nそれは まさしく ハートのウロコ!\p技を 覚えさせたいんだね?$"

FallarborTown_MoveRelearnersHouse_Text_TutorWhichMon:
	.string "どの ポケモンに するんだい?$"

FallarborTown_MoveRelearnersHouse_Text_TeachWhichMove:
	.string "どの 技に するんだい?$"

FallarborTown_MoveRelearnersHouse_Text_DontHaveMoveToTeachPokemon:
	.string "ごめんね……\p僕が その ポケモンに\n教えられる 技は ないみたいだよ$"

FallarborTown_MoveRelearnersHouse_Text_HandedOverHeartScale:
	.string "{PLAYER}は お礼に\nハートのウロコを 1枚 あげた!$"

FallarborTown_MoveRelearnersHouse_Text_ComeBackWithHeartScale:
	.string "覚えさせたい 技が あったら\nハートのウロコを 持ってきてね!$"

FallarborTown_MoveRelearnersHouse_Text_CantTeachEgg:
	.string "えっ?\nタマゴに 教えられる 技は ないよ$"

FallarborTown_MoveRelearnersHouse_Text_UseCountProgress:
	.string "これで {STR_VAR_1}回目だね!\p10回 教えたら 特別に\nいろんな 種類の 技を 教えるよ!$"

FallarborTown_MoveRelearnersHouse_Text_UnlockedNow:
	.string "これで 10回目だね!\p約束どおり 次からは\nミナモの おじいさんから 教わった\pすごい マニアな 知識を\n教えてあげる!\pレベルアップだけじゃなく\nタマゴわざや 教えわざも OKだよ!\p今は 技を 忘れさせてくれるけど\nあの人の 知識も すごいんだよ!\p今なら おじいさんも\n教えてくれるかもね!\pまた 話しかけてね!$"

FallarborTown_MoveRelearnersHouse_Text_UnlockedGreeting:
	.string "やあ! 特別な 技教えだよ!\p1回 教えるごとに\nハートのウロコを 1枚 もらうね!$"

