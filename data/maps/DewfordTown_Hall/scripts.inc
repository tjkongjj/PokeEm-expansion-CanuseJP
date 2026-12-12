DewfordTown_Hall_MapScripts::
	.byte 0

DewfordTown_Hall_EventScript_Girl::
	lock
	faceplayer
	call Common_EventScript_BufferTrendyPhrase
	special IsTrendyPhraseBoring
	goto_if_eq VAR_RESULT, TRUE, DewfordTown_Hall_EventScript_GirlBoredOfTrend
	msgbox DewfordTown_Hall_Text_CantImagineLifeWithoutTrend, MSGBOX_DEFAULT
	release
	end

DewfordTown_Hall_EventScript_GirlBoredOfTrend::
	msgbox DewfordTown_Hall_Text_GettingBoredOfTrend, MSGBOX_DEFAULT
	release
	end

DewfordTown_Hall_EventScript_Woman::
	lock
	faceplayer
	call Common_EventScript_BufferTrendyPhrase
	msgbox DewfordTown_Hall_Text_TeachingMonAboutTrend, MSGBOX_DEFAULT
	release
	end

DewfordTown_Hall_EventScript_Man::
	lock
	faceplayer
	call Common_EventScript_BufferTrendyPhrase
	special BufferDeepLinkPhrase
	msgbox DewfordTown_Hall_Text_DeepLinkBetweenXAndY, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DewfordTown_Hall_EventScript_ConfirmTrendLink
	goto_if_eq VAR_RESULT, NO, DewfordTown_Hall_EventScript_RejectTrendLink
	end

DewfordTown_Hall_EventScript_ConfirmTrendLink::
	msgbox DewfordTown_Hall_Text_MyHunchWasRight, MSGBOX_DEFAULT
	release
	end

DewfordTown_Hall_EventScript_RejectTrendLink::
	msgbox DewfordTown_Hall_Text_NotEasyToKeepUp, MSGBOX_DEFAULT
	release
	end

DewfordTown_Hall_EventScript_ExpertM::
	lock
	faceplayer
	call Common_EventScript_BufferTrendyPhrase
	msgbox DewfordTown_Hall_Text_TVShowAboutTrend, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DEWFORD_HALL_EXPERT_M, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	release
	end

DewfordTown_Hall_EventScript_Twin::
	lock
	faceplayer
	call Common_EventScript_BufferTrendyPhrase
	msgbox DewfordTown_Hall_Text_IsTrendMorePopularAcrossSea, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DEWFORD_HALL_TWIN, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	release
	end

DewfordTown_Hall_EventScript_LittleBoy::
	lock
	faceplayer
	call Common_EventScript_BufferTrendyPhrase
	msgbox DewfordTown_Hall_Text_CollectTrendMerchandise, MSGBOX_DEFAULT
	release
	end

DewfordTown_Hall_EventScript_Bookshelf::
	lockall
	call Common_EventScript_BufferTrendyPhrase
	msgbox DewfordTown_Hall_Text_BooksAboutTrend, MSGBOX_DEFAULT
	releaseall
	end

DewfordTown_Hall_EventScript_Painting::
	lockall
	call Common_EventScript_BufferTrendyPhrase
	special GetDewfordHallPaintingNameIndex
	switch VAR_RESULT
	case 0, DewfordTown_Hall_EventScript_ScreamTitle
	case 4, DewfordTown_Hall_EventScript_ScreamTitle
	case 1, DewfordTown_Hall_EventScript_SmileTitle
	case 5, DewfordTown_Hall_EventScript_ScreamTitle
	case 2, DewfordTown_Hall_EventScript_LastTitle
	case 6, DewfordTown_Hall_EventScript_LastTitle
	case 3, DewfordTown_Hall_EventScript_BirthTitle
	case 7, DewfordTown_Hall_EventScript_LastTitle
	end

DewfordTown_Hall_EventScript_ScreamTitle::
	msgbox DewfordTown_Hall_Text_TrendsScream, MSGBOX_DEFAULT
	releaseall
	end

DewfordTown_Hall_EventScript_SmileTitle::
	msgbox DewfordTown_Hall_Text_TrendsSmile, MSGBOX_DEFAULT
	releaseall
	end

DewfordTown_Hall_EventScript_LastTitle::
	msgbox DewfordTown_Hall_Text_LastTrend, MSGBOX_DEFAULT
	releaseall
	end

DewfordTown_Hall_EventScript_BirthTitle::
	msgbox DewfordTown_Hall_Text_BirthOfTrend, MSGBOX_DEFAULT
	releaseall
	end

DewfordTown_Hall_EventScript_SchoolKidM::
	lockall
	setvar VAR_0x8008, 0
	goto DewfordTown_Hall_EventScript_DoTrendDebate
	end

DewfordTown_Hall_EventScript_PsychicM::
	lockall
	setvar VAR_0x8008, 1
	goto DewfordTown_Hall_EventScript_DoTrendDebate
	end

DewfordTown_Hall_EventScript_DoTrendDebate::
	call Common_EventScript_BufferTrendyPhrase
	special GetDewfordHallPaintingNameIndex
	switch VAR_RESULT
	case 0, DewfordTown_Hall_EventScript_TrendDebate1
	case 1, DewfordTown_Hall_EventScript_TrendDebate1
	case 2, DewfordTown_Hall_EventScript_TrendDebate2
	case 3, DewfordTown_Hall_EventScript_TrendDebate2
	case 4, DewfordTown_Hall_EventScript_TrendDebate3
	case 5, DewfordTown_Hall_EventScript_TrendDebate3
	case 6, DewfordTown_Hall_EventScript_TrendDebate4
	case 7, DewfordTown_Hall_EventScript_TrendDebate5
	end

DewfordTown_Hall_EventScript_TrendDebate1::
	call DewfordTown_Hall_EventScript_DebateReact1
	msgbox DewfordTown_Hall_Text_SawTrendCoolestThing, MSGBOX_DEFAULT
	call DewfordTown_Hall_EventScript_DebateReact2
	msgbox DewfordTown_Hall_Text_AllegedTrendNotAuthentic, MSGBOX_DEFAULT
	releaseall
	end

DewfordTown_Hall_EventScript_TrendDebate2::
	call DewfordTown_Hall_EventScript_DebateReact1
	msgbox DewfordTown_Hall_Text_ComposedTrendThemeSong, MSGBOX_DEFAULT
	call DewfordTown_Hall_EventScript_DebateReact2
	msgbox DewfordTown_Hall_Text_WorkOnYourSinging, MSGBOX_DEFAULT
	releaseall
	end

DewfordTown_Hall_EventScript_TrendDebate3::
	call DewfordTown_Hall_EventScript_DebateReact1
	msgbox DewfordTown_Hall_Text_OrganizeTrendParty, MSGBOX_DEFAULT
	call DewfordTown_Hall_EventScript_DebateReact2
	msgbox DewfordTown_Hall_Text_BrilliantIndeed, MSGBOX_DEFAULT
	releaseall
	end

DewfordTown_Hall_EventScript_TrendDebate4::
	call DewfordTown_Hall_EventScript_DebateReact1
	msgbox DewfordTown_Hall_Text_TrendHasBecomePartOfLife, MSGBOX_DEFAULT
	call DewfordTown_Hall_EventScript_DebateReact2
	msgbox DewfordTown_Hall_Text_TrendWeighsHeavilyOnMind, MSGBOX_DEFAULT
	releaseall
	end

DewfordTown_Hall_EventScript_TrendDebate5::
	call DewfordTown_Hall_EventScript_DebateReact1
	msgbox DewfordTown_Hall_Text_IfWeTeamUpWellBeInvincible, MSGBOX_DEFAULT
	call DewfordTown_Hall_EventScript_DebateReact2
	msgbox DewfordTown_Hall_Text_WellBeTrendDuo, MSGBOX_DEFAULT
	releaseall
	end

DewfordTown_Hall_EventScript_DontMovePlayer1::
	return

DewfordTown_Hall_EventScript_DebateReact1::
	applymovement LOCALID_DEWFORD_HALL_PSYCHIC_M, DewfordTown_Hall_Movement_PsychicWalkInPlaceLeft
	waitmovement 0
	goto_if_eq VAR_0x8008, 0, DewfordTown_Hall_EventScript_PlayerReactWest
	goto_if_eq VAR_0x8008, 1, DewfordTown_Hall_EventScript_DontMovePlayer2
	end

DewfordTown_Hall_EventScript_PlayerReactWest::
	goto_if_eq VAR_FACING, DIR_EAST, DewfordTown_Hall_EventScript_DontMovePlayer1
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

DewfordTown_Hall_EventScript_DontMovePlayer2::
	return

DewfordTown_Hall_EventScript_DebateReact2::
	applymovement LOCALID_DEWFORD_HALL_SCHOOL_KID_M, DewfordTown_Hall_Movement_SchoolKidWalkInPlaceRight
	waitmovement 0
	goto_if_eq VAR_0x8008, 0, DewfordTown_Hall_EventScript_PlayerReactNorthSouth
	goto_if_eq VAR_0x8008, 1, DewfordTown_Hall_EventScript_PlayerReactEast
	end

DewfordTown_Hall_EventScript_PlayerReactNorthSouth::
	call_if_eq VAR_FACING, DIR_NORTH, DewfordTown_Hall_EventScript_PlayerWalkInPlaceUp
	call_if_eq VAR_FACING, DIR_SOUTH, DewfordTown_Hall_EventScript_PlayerWalkInPlaceDown
	return

DewfordTown_Hall_EventScript_PlayerWalkInPlaceUp::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

DewfordTown_Hall_EventScript_PlayerWalkInPlaceDown::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

DewfordTown_Hall_EventScript_PlayerReactEast::
	goto_if_eq VAR_FACING, DIR_WEST, DewfordTown_Hall_EventScript_DontMovePlayer1
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

DewfordTown_Hall_Movement_PsychicWalkInPlaceLeft:
	walk_in_place_left
	step_end

DewfordTown_Hall_Movement_SchoolKidWalkInPlaceRight:
	walk_in_place_right
	step_end

DewfordTown_Hall_EventScript_SludgeBombMan::
	lock
	faceplayer
	call Common_EventScript_BufferTrendyPhrase
	goto_if_set FLAG_RECEIVED_TM_SLUDGE_BOMB, DewfordTown_Hall_EventScript_ReceivedSludgeBomb
	msgbox DewfordTown_Hall_Text_GiveYouSludgeBomb, MSGBOX_DEFAULT
	giveitem ITEM_TM_SLUDGE_BOMB
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_SLUDGE_BOMB
	release
	end

DewfordTown_Hall_EventScript_ReceivedSludgeBomb::
	msgbox DewfordTown_Hall_Text_LoveSludgeBombButTrendInToo, MSGBOX_DEFAULT
	release
	end

DewfordTown_Hall_Text_CantImagineLifeWithoutTrend:
	.string "今の 流行って 言ったら やっぱり\n「{STR_VAR_1}」よね!\p「{STR_VAR_1}」の ない\n生活 なんか 考えられない!$"

DewfordTown_Hall_Text_GettingBoredOfTrend:
	.string "今の 流行って 言ったら やっぱり\n「{STR_VAR_1}」よね!\pでも もう そろそろ\nあきてきたなー\p新しい 流行でも 探そっかなー$"

DewfordTown_Hall_Text_TeachingMonAboutTrend:
	.string "わたしは ポケモンにも\n「{STR_VAR_1}」を\l教えてるんだけど\pこれが なかなか\n大変 なのよねー$"

DewfordTown_Hall_Text_DeepLinkBetweenXAndY:
	.string "今 流行りの\n「{STR_VAR_1}」のことを\l調べてるんだけど\p「{STR_VAR_1}」と\n「{STR_VAR_2}」ってのは\p深い 関係が あるって 言うのは\n本当の ことなのかい?$"

DewfordTown_Hall_Text_MyHunchWasRight:
	.string "お!\nやっぱり そうなのか\pこれで おじさんも また一歩\n流行に 近づいたぞ!$"

DewfordTown_Hall_Text_NotEasyToKeepUp:
	.string "何!?\nそうなのか!?\pいやー おじさんが 流行に\nついて 行くのは 大変だ!$"

DewfordTown_Hall_Text_TVShowAboutTrend:
	.string "「{STR_VAR_1}」の\nテレビって 言うのは\lやってないのかのう……$"

DewfordTown_Hall_Text_IsTrendMorePopularAcrossSea:
	.string "海の 向こうでは\pもっと 「{STR_VAR_1}」が\n流行ってるのかな?$"

DewfordTown_Hall_Text_CollectTrendMerchandise:
	.string "ぼくは 「{STR_VAR_1}」の\nグッズを いっぱい 集めて いるんだ!\p「{STR_VAR_1}」人形\nとか\p「{STR_VAR_1}」洋服\p「{STR_VAR_1}」の 絵本\nなんかも 持ってるよ\pいいだろー!\n欲しくても あげないよー$"

DewfordTown_Hall_Text_BooksAboutTrend:
	.string "『良い「{STR_VAR_1}」と\n 悪い「{STR_VAR_1}」』\p『「{STR_VAR_1}」と\n ポケモンの 関係』\p『役に立つ\n 「{STR_VAR_1}」』\p「{STR_VAR_1}」に\nついての 本が ずらっと 並んでいる!$"

DewfordTown_Hall_Text_TrendsScream:
	.string "『「{STR_VAR_1}」の\n 叫び』\pという 題名 だ!$"

DewfordTown_Hall_Text_TrendsSmile:
	.string "『「{STR_VAR_1}」の\n 微笑み』\pという 題名 だ!$"

DewfordTown_Hall_Text_LastTrend:
	.string "『最後の\n 「{STR_VAR_1}」』\pという 題名 だ!$"

DewfordTown_Hall_Text_BirthOfTrend:
	.string "『「{STR_VAR_1}」の\n 誕生』\pという 題名 だ!$"

DewfordTown_Hall_Text_SawTrendCoolestThing:
	.string "ぼく 最近 流行りの\p「{STR_VAR_1}」を\n見たんだ いいだろ!\pすごかったよ\n本物 だぜ!$"

DewfordTown_Hall_Text_AllegedTrendNotAuthentic:
	.string "いや 君の 見た\n「{STR_VAR_1}」は\l本物 じゃないね!\p本物は もっと\nキレが あるというか\l美しい というか……\pまあ とにかく\nもっと 凄いんだよ!$"

DewfordTown_Hall_Text_ComposedTrendThemeSong:
	.string "ぼく 最近 流行ってる\n「{STR_VAR_1}」の\lテーマ 曲を 考えたんだ\l聞いてくれよ!\p……\pおー!\n{STR_VAR_1} ー!\pすばらしい\n{STR_VAR_1} ーー!!$"

DewfordTown_Hall_Text_WorkOnYourSinging:
	.string "……\p君は\n「{STR_VAR_1}」 よりも\p歌の 勉強を\nしたほうが いいね$"

DewfordTown_Hall_Text_OrganizeTrendParty:
	.string "さっきの 話\nなんだけどさ\p今度 この 島で\n「{STR_VAR_1}」\lパーティーを 開こうぜ!$"

DewfordTown_Hall_Text_BrilliantIndeed:
	.string "お いいね!!\p誰が 一番\n「{STR_VAR_1}」が\l上手いかを 決めるんだね!\pじゃあ 今日から\p「{STR_VAR_1}」\n三昧だ!$"

DewfordTown_Hall_Text_TrendHasBecomePartOfLife:
	.string "……そうだなぁ\p「{STR_VAR_1}」は もう\n流行 じゃなくて\p生活の 一部\nという 感じかなぁ?$"

DewfordTown_Hall_Text_TrendWeighsHeavilyOnMind:
	.string "え?\nそんなに!?\p君は 寝ても 覚めても\n「{STR_VAR_1}」 のこと\lばっかり 考えてる からな\p「{STR_VAR_1} 博士」\nだね まったく$"

DewfordTown_Hall_Text_IfWeTeamUpWellBeInvincible:
	.string "ぼくと きみが\nコンビを 組めば\p『{STR_VAR_1}』では\nもう 無敵って ことだな!$"

DewfordTown_Hall_Text_WellBeTrendDuo:
	.string "その通り!\p「{STR_VAR_1} コンビ」\nっていう 感じだね!\pハハハ!!$"

DewfordTown_Hall_Text_GiveYouSludgeBomb:
	.string "最近 僕の 中では\n「ヘドロばくだん」が 大ブーム なのさ!\pえー 君\n「ヘドロばくだん」 知らないの?\pそれは 可哀想だな\nよし! 僕が あげるよ!$"

DewfordTown_Hall_Text_LoveSludgeBombButTrendInToo:
	.string "「ヘドロばくだん」も いいけど\n「{STR_VAR_1}」って\l技を 使える\lポケモンも いいよね!$"

