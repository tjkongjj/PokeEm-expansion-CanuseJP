LilycoveCity_MoveDeletersHouse_MapScripts::
	.byte 0

LilycoveCity_MoveDeletersHouse_EventScript_MoveDeleter::
	lockall
	applymovement LOCALID_MOVE_DELETER, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_ge VAR_MOVE_TUTOR_USE_COUNT, 10, LilycoveCity_MoveDeletersHouse_EventScript_UnlockedTutor
	msgbox LilycoveCity_MoveDeletersHouse_Text_ICanMakeMonForgetMove, MSGBOX_YESNO
	switch VAR_RESULT
	case YES, LilycoveCity_MoveDeletersHouse_EventScript_ChooseMonAndMoveToForget
	case NO, LilycoveCity_MoveDeletersHouse_EventScript_ComeAgain
	releaseall
	end

LilycoveCity_MoveDeletersHouse_EventScript_UnlockedTutor::
	msgbox LilycoveCity_MoveDeletersHouse_Text_UnlockedGreeting, MSGBOX_DEFAULT
	goto Common_EventScript_MoveRelearnerPaid
	end

LilycoveCity_MoveDeletersHouse_EventScript_ChooseMonAndMoveToForget::
	msgbox LilycoveCity_MoveDeletersHouse_Text_WhichMonShouldForget, MSGBOX_DEFAULT
	chooseboxmon SELECT_PC_MON_MOVE_DELETER
	waitstate
	goto_if_eq VAR_0x8004, PARTY_SLOT_CANCEL, LilycoveCity_MoveDeletersHouse_EventScript_ComeAgain
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, LilycoveCity_MoveDeletersHouse_EventScript_EggCantForgetMoves
	special GetNumMovesSelectedMonHas
	goto_if_eq VAR_RESULT, 1, LilycoveCity_MoveDeletersHouse_EventScript_MonOnlyKnowsOneMove
	msgbox LilycoveCity_MoveDeletersHouse_Text_WhichMoveShouldBeForgotten, MSGBOX_DEFAULT
	fadescreen FADE_TO_BLACK
	special MoveDeleterChooseMoveToForget
	fadescreen FADE_FROM_BLACK
	goto_if_eq VAR_0x8005, MAX_MON_MOVES, LilycoveCity_MoveDeletersHouse_EventScript_ChooseMonAndMoveToForget
	special BufferMoveDeleterNicknameAndMove
	msgbox LilycoveCity_MoveDeletersHouse_Text_MonsMoveShouldBeForgotten, MSGBOX_YESNO
	switch VAR_RESULT
	case YES, LilycoveCity_MoveDeletersHouse_EventScript_TryForgetMove
	case NO, LilycoveCity_MoveDeletersHouse_EventScript_ComeAgain
	releaseall
	end

LilycoveCity_MoveDeletersHouse_EventScript_TryForgetMove::
	special IsLastMonThatKnowsSurf
	goto_if_eq VAR_RESULT, TRUE, LilycoveCity_MoveDeletersHouse_EventScript_LastMonWithSurf
	special MoveDeleterForgetMove
	playfanfare MUS_MOVE_DELETED
	waitfanfare
	msgbox LilycoveCity_MoveDeletersHouse_Text_MonHasForgottenMove, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_MoveDeletersHouse_EventScript_MonOnlyKnowsOneMove::
	special BufferMoveDeleterNicknameAndMove
	msgbox LilycoveCity_MoveDeletersHouse_Text_MonOnlyKnowsOneMove, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_MoveDeletersHouse_EventScript_EggCantForgetMoves::
	msgbox LilycoveCity_MoveDeletersHouse_Text_EggCantForgetMoves, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_MoveDeletersHouse_EventScript_ComeAgain::
	msgbox LilycoveCity_MoveDeletersHouse_Text_ComeAgain, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_MoveDeletersHouse_EventScript_LastMonWithSurf::
	special BufferMoveDeleterNicknameAndMove
	msgbox LilycoveCity_MoveDeletersHouse_Text_CantForgetSurf, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_MoveDeletersHouse_Text_ICanMakeMonForgetMove:
	.string "えーと……\nそうじゃ わし わすれじいさん\pポケモンの 技を\n忘れさせる ことが できるんじゃ!\p技を 忘れ させるかね?$"

LilycoveCity_MoveDeletersHouse_Text_WhichMonShouldForget:
	.string "どの ポケモンに するんじゃ?$"

LilycoveCity_MoveDeletersHouse_Text_WhichMoveShouldBeForgotten:
	.string "どの 技を\n"
	.string "忘れ させるんじゃ?$"

LilycoveCity_MoveDeletersHouse_Text_MonOnlyKnowsOneMove:
	.string "{STR_VAR_1}は 技を 1つしか\n持ってない ようじゃ……$"

LilycoveCity_MoveDeletersHouse_Text_MonsMoveShouldBeForgotten:
	.string "むむ!\n"
	.string "{STR_VAR_1}の {STR_VAR_2}じゃな?$"

LilycoveCity_MoveDeletersHouse_Text_MonHasForgottenMove:
	.string "大成功 じゃ!\p"
	.string "{STR_VAR_1}は {STR_VAR_2}を\n"
	.string "忘れた ようじゃ!$"

LilycoveCity_MoveDeletersHouse_Text_ComeAgain:
	.string "忘れさせたい 技が あったら\n"
	.string "また 来るのじゃぞ!$"

LilycoveCity_MoveDeletersHouse_Text_EggCantForgetMoves:
	.string "{JPN}なぬ!? タマゴは\n"
	.string "技を 覚えていない ようじゃが{0xB0}{0xB0}?$"

LilycoveCity_MoveDeletersHouse_Text_CantForgetSurf:
	.string "むむ!\p"
	.string "{STR_VAR_1}は なみのりを\n"
	.string "忘れたくない ようじゃ!$"


LilycoveCity_MoveDeletersHouse_Text_UnlockedGreeting:
	.string "えーと……\nそうじゃ わし わすれじいさん\pハジツゲの わざマニアから\n聞いておるぞ\p技を 教えることも\nできるようになったんじゃ!\p1回 教えるごとに\nハートのウロコを 1枚 もらうぞ\p忘れさせるのは\n今までどおり タダじゃ!$"
