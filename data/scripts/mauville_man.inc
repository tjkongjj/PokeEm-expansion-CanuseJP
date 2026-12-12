MauvilleCity_PokemonCenter_1F_EventScript_MauvilleOldMan::
	special Script_GetCurrentMauvilleMan
	switch VAR_RESULT
	case MAUVILLE_MAN_BARD, MauvilleCity_PokemonCenter_1F_EventScript_Bard
	case MAUVILLE_MAN_HIPSTER, MauvilleCity_PokemonCenter_1F_EventScript_Hipster
	case MAUVILLE_MAN_TRADER, MauvilleCity_PokemonCenter_1F_EventScript_Trader
	case MAUVILLE_MAN_STORYTELLER, MauvilleCity_PokemonCenter_1F_EventScript_Storyteller
	case MAUVILLE_MAN_GIDDY, MauvilleCity_PokemonCenter_1F_EventScript_Giddy
	end

@ Bard
MauvilleCity_PokemonCenter_1F_EventScript_Bard::
	lock
	faceplayer
	msgbox MauvilleCity_PokemonCenter_1F_Text_WouldYouLikeToHearMySong, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_PokemonCenter_1F_EventScript_PlaySong
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_DeclineSong
	end

MauvilleCity_PokemonCenter_1F_EventScript_PlaySong::
	setvar VAR_0x8004, FALSE  @ Play his current song
	special PlayBardSong
	delay 60
	special HasBardSongBeenChanged
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_PokemonCenter_1F_EventScript_AskToWriteLyrics
	msgbox MauvilleCity_PokemonCenter_1F_Text_WishICouldPlaySongForOthers, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_DeclineSong::
	msgbox MauvilleCity_PokemonCenter_1F_Text_BardFeelingTheBlues1, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_AskToWriteLyrics::
	msgbox MauvilleCity_PokemonCenter_1F_Text_WouldYouLikeToWriteSomeLyrics, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_PokemonCenter_1F_EventScript_WriteLyrics
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_DeclineWritingLyrics
	end

MauvilleCity_PokemonCenter_1F_EventScript_WriteLyrics::
	setvar VAR_0x8004, EASY_CHAT_TYPE_BARD_SONG
	call Common_ShowEasyChatScreen
	lock
	faceplayer
	goto_if_eq VAR_RESULT, 0, MauvilleCity_PokemonCenter_1F_EventScript_DeclineWritingLyrics
	msgbox MauvilleCity_PokemonCenter_1F_Text_LetMeSingItForYou, MSGBOX_DEFAULT
	setvar VAR_0x8004, TRUE  @ Play the new song
	special PlayBardSong
	delay 60
	msgbox MauvilleCity_PokemonCenter_1F_Text_ThatHowYouWantedSongToGo, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_WriteLyrics
	special SaveBardSongLyrics
	msgbox MauvilleCity_PokemonCenter_1F_Text_IllSingThisSongForAWhile, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_DeclineWritingLyrics::
	msgbox MauvilleCity_PokemonCenter_1F_Text_BardFeelingTheBlues2, MSGBOX_DEFAULT
	release
	end

@ Hipster
MauvilleCity_PokemonCenter_1F_EventScript_Hipster::
	lock
	faceplayer
	setflag FLAG_UNLOCKED_TRENDY_SAYINGS
	msgbox MauvilleCity_PokemonCenter_1F_Text_TeachWhatsHipAndHappening, MSGBOX_DEFAULT
	special HasHipsterTaughtWord
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_PokemonCenter_1F_EventScript_TryTeachWord
	msgbox MauvilleCity_PokemonCenter_1F_Text_IAlreadyTaughtYou, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_TryTeachWord::
	special HipsterTryTeachWord
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_PokemonCenter_1F_EventScript_TeachWord
	msgbox MauvilleCity_PokemonCenter_1F_Text_IveGotNothingNewToTeach, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_TeachWord::
	msgbox MauvilleCity_PokemonCenter_1F_Text_HaveYouHeardOfWord, MSGBOX_DEFAULT
	special SetHipsterTaughtWord
	release
	end

@ Trader
MauvilleCity_PokemonCenter_1F_Text_WantToTradeDecor:
	.string "わし グッズ交換オヤジ\nわしと グッズの 交換 する?$"

MauvilleCity_PokemonCenter_1F_Text_TraderFeelingTheBlues:
	.string "そう……\nわし 残念……$"

MauvilleCity_PokemonCenter_1F_Text_WeveAlreadyTraded:
	.string "でも 君とは この前\nグッズの 交換 したよね$"

MauvilleCity_PokemonCenter_1F_Text_PickADecorItem:
	.string "これ わしが 持ってる グッズ\n何か 欲しいの あったら 言ってね$"

MauvilleCity_PokemonCenter_1F_Text_YouDontWantAnything:
	.string "欲しい グッズ ないの?\nわし 残念……$"

MauvilleCity_PokemonCenter_1F_Text_OnceBelongedToPlayerDoYouWantIt:
	.string "それは {STR_VAR_1}さんが\n使ってた グッズ だよ\pこれに するかい?$"

MauvilleCity_PokemonCenter_1F_Text_YouDontHaveAnyDecor:
	.string "……って 君 グッズ\n一つも 持ってない じゃん!$"

MauvilleCity_PokemonCenter_1F_Text_PickTheDecorToTrade:
	.string "じゃあ 交換に 出してくれる\nグッズを 選んで!$"

MauvilleCity_PokemonCenter_1F_Text_YouDontWantToTrade:
	.string "交換 して くれないの?\nわし 残念……$"

MauvilleCity_PokemonCenter_1F_Text_YouveNoRoomForThis:
	.string "君 {STR_VAR_2}が いっぱいで\nもう 持てないよ$"

MauvilleCity_PokemonCenter_1F_Text_SoWellTradeTheseDecor:
	.string "じゃあ わしの {STR_VAR_3}と\n君の {STR_VAR_2}を 交換するよ?$"

MauvilleCity_PokemonCenter_1F_Text_ThatDecorIsInUse:
	.string "君 今 そのグッズ 飾ってるね\n飾ってる グッズは 交換 できないよ$"

MauvilleCity_PokemonCenter_1F_Text_SendDecorToYourPC:
	.string "じゃあ 交換!\l君の パソコンに\nグッズを 送っておくよ$"

MauvilleCity_PokemonCenter_1F_Text_CantTradeThatOne:
	.string "ああ! ごめん!\nそれ とっても レアな グッズ だから\l交換 できないんだ!\p他に 欲しい グッズ ある?$"

MauvilleCity_PokemonCenter_1F_EventScript_Trader::
	lock
	faceplayer
	msgbox MauvilleCity_PokemonCenter_1F_Text_WantToTradeDecor, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_DeclineTrade
	special GetTraderTradedFlag
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_PokemonCenter_1F_EventScript_AlreadyTraded
	message MauvilleCity_PokemonCenter_1F_Text_PickADecorItem
	waitmessage
	goto MauvilleCity_PokemonCenter_1F_EventScript_PickDecorToReceive
	end

MauvilleCity_PokemonCenter_1F_EventScript_DeclineTrade::
	msgbox MauvilleCity_PokemonCenter_1F_Text_TraderFeelingTheBlues, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_AlreadyTraded::
	msgbox MauvilleCity_PokemonCenter_1F_Text_WeveAlreadyTraded, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_PickDecorToReceive::
	special TraderMenuGetDecoration
	goto_if_eq VAR_0x8004, 0, MauvilleCity_PokemonCenter_1F_EventScript_CancelPickDecor
	goto_if_eq VAR_0x8004, 0xFFFF, MauvilleCity_PokemonCenter_1F_EventScript_InvalidDecor
	msgbox MauvilleCity_PokemonCenter_1F_Text_OnceBelongedToPlayerDoYouWantIt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_PickDifferentDecor
	special DoesPlayerHaveNoDecorations
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_PokemonCenter_1F_EventScript_DontHaveAnyDecor
	goto MauvilleCity_PokemonCenter_1F_EventScript_PickDecorToGive
	end

MauvilleCity_PokemonCenter_1F_EventScript_CancelPickDecor::
	msgbox MauvilleCity_PokemonCenter_1F_Text_YouDontWantAnything, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_InvalidDecor::
	message MauvilleCity_PokemonCenter_1F_Text_CantTradeThatOne
	waitmessage
	goto MauvilleCity_PokemonCenter_1F_EventScript_PickDecorToReceive
	end

MauvilleCity_PokemonCenter_1F_EventScript_PickDifferentDecor::
	message MauvilleCity_PokemonCenter_1F_Text_PickADecorItem
	waitmessage
	goto MauvilleCity_PokemonCenter_1F_EventScript_PickDecorToReceive
	end

MauvilleCity_PokemonCenter_1F_EventScript_DontHaveAnyDecor::
	msgbox MauvilleCity_PokemonCenter_1F_Text_YouDontHaveAnyDecor, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_PickDecorToGive::
	msgbox MauvilleCity_PokemonCenter_1F_Text_PickTheDecorToTrade, MSGBOX_DEFAULT
	special TraderShowDecorationMenu
	goto_if_eq VAR_0x8006, 0, MauvilleCity_PokemonCenter_1F_EventScript_CancelGiveDecor
	goto_if_eq VAR_0x8006, 0xFFFF, MauvilleCity_PokemonCenter_1F_EventScript_DecorInUse
	special IsDecorationCategoryFull
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_PokemonCenter_1F_EventScript_NoRoomForDecor
	msgbox MauvilleCity_PokemonCenter_1F_Text_SoWellTradeTheseDecor, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_PickDecorToGive
	special TraderDoDecorationTrade
	msgbox MauvilleCity_PokemonCenter_1F_Text_SendDecorToYourPC, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_CancelGiveDecor::
	msgbox MauvilleCity_PokemonCenter_1F_Text_YouDontWantToTrade, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_DecorInUse::
	msgbox MauvilleCity_PokemonCenter_1F_Text_ThatDecorIsInUse, MSGBOX_DEFAULT
	goto MauvilleCity_PokemonCenter_1F_EventScript_PickDecorToGive
	end

MauvilleCity_PokemonCenter_1F_EventScript_NoRoomForDecor::
	msgbox MauvilleCity_PokemonCenter_1F_Text_YouveNoRoomForThis, MSGBOX_DEFAULT
	release
	end

@ Storyteller
MauvilleCity_PokemonCenter_1F_Text_WillYouHearMyTale:
	.string "わし 伝説おやじ\n伝説の トレーナーの 話 するよ\pわしの ハナシ 聞きたい?$"

MauvilleCity_PokemonCenter_1F_Text_StorytellerFeelingTheBlues:
	.string "そう……\nわし 残念……$"

MauvilleCity_PokemonCenter_1F_Text_WhichTaleToTell:
	.string "わしが 知ってる 伝説は これだけ\nどの 伝説が 聞きたい?$"

MauvilleCity_PokemonCenter_1F_Text_IKnowNoTales:
	.string "でも わし……\n伝説の トレーナーの 話\l何も 知らない\pどこかに 伝説に 残る\nトレーナーは いないかなあ$"

MauvilleCity_PokemonCenter_1F_Text_YouDidStatXTimes:
	.string "……え!!!\p君 {STR_VAR_1}回 も\n{STR_VAR_2} の!?\p……ううむ それは 凄い!\n新しい 伝説の 始まりだ!$"

MauvilleCity_PokemonCenter_1F_Text_CouldThereBeOtherLegends:
	.string "これより もっと凄い\n伝説を 持ってる トレーナー\lどこかに いない かなあ…$"

MauvilleCity_PokemonCenter_1F_Text_HaveYouAnyLegendaryTales:
	.string "……君 トレーナー?\pだったら 何か 伝説っぽい 話\n聞かせてよ$"

@ Unused
MauvilleCity_PokemonCenter_1F_Text_HearAnotherLegendaryTale:
	.string "{JPN}ところで…\nまだ 伝説 聞きたい?$"

MauvilleCity_PokemonCenter_1F_Text_NotWorthyOfLegend:
	.string "……うーん 物足りない なあ\pもっと 凄い 話を\n聞かせて 欲しいなあ$"

MauvilleCity_PokemonCenter_1F_Text_IWishMorePeopleWereInterested:
	.string "もっと たくさんの 人に\n伝説の トレーナーの 話\l聞いて 欲しいなあ$"

MauvilleCity_PokemonCenter_1F_Text_SavedGameTitle::
	.string "{JPN}レポートを 書きまくった トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_SavedGameAction::
	.string "{JPN}レポートを 書いた$"

MauvilleCity_PokemonCenter_1F_Text_SavedGameStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\p{STR_VAR_1}回も\nレポートを 書いた らしい!\p{STR_VAR_3}ほど 用心 深い\nトレーナーは いない だろう!$"

MauvilleCity_PokemonCenter_1F_Text_TrendsStartedTitle::
	.string "{JPN}流行 発信 トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_TrendsStartedAction::
	.string "{JPN}流行を 作った$"

MauvilleCity_PokemonCenter_1F_Text_TrendsStartedStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\p{STR_VAR_1}回も\n流行を 生み出した らしい!\p{STR_VAR_3}こそが 次々と\nホウエンの 流行を 生み出している!$"

MauvilleCity_PokemonCenter_1F_Text_BerriesPlantedTitle::
	.string "{JPN}きのみを 植えまくった トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_BerriesPlantedAction::
	.string "{JPN}きのみを 植えた$"

MauvilleCity_PokemonCenter_1F_Text_BerriesPlantedStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\p{STR_VAR_1}回も\nきのみを 埋めた そうだ!\p{STR_VAR_3}は 伝説の\nきのみ 好き だな!$"

MauvilleCity_PokemonCenter_1F_Text_BikeTradesTitle::
	.string "{JPN}自転車 大好き トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_BikeTradesAction::
	.string "{JPN}自転車を 交換した$"

MauvilleCity_PokemonCenter_1F_Text_BikeTradesStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\n自転車を 交換した そうだ!\p{STR_VAR_3}は よほどの\n自転車 大好き トレーナー だな!$"

MauvilleCity_PokemonCenter_1F_Text_InterviewsTitle::
	.string "{JPN}インタビューに 答えまくった トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_InterviewsAction::
	.string "{JPN}インタビューに 答えた$"

MauvilleCity_PokemonCenter_1F_Text_InterviewsStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nインタビューを 受けた そうだ!\p{STR_VAR_3}は とても\n注目 される トレーナー だろう!$"

MauvilleCity_PokemonCenter_1F_Text_TrainerBattlesTitle::
	.string "{JPN}勝負 大好き トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_TrainerBattlesAction::
	.string "{JPN}勝負 した$"

MauvilleCity_PokemonCenter_1F_Text_TrainerBattlesStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nポケモン 勝負を した そうだ!\p{STR_VAR_3}は トレーナーを 見ると\n勝負 せずに おれない トレーナーだ!$"

MauvilleCity_PokemonCenter_1F_Text_PokemonCaughtTitle::
	.string "{JPN}捕まえまくった トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_PokemonCaughtAction::
	.string "{JPN}ポケモンを 捕まえた$"

MauvilleCity_PokemonCenter_1F_Text_PokemonCaughtStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}匹 もの\nポケモンを 捕まえた そうだ!\p{STR_VAR_3}こそ 伝説の\nポケモン 捕まえ 上手 だ!$"

MauvilleCity_PokemonCenter_1F_Text_FishingPokemonCaughtTitle::
	.string "{JPN}釣りまくった トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_FishingPokemonCaughtAction::
	.string "{JPN}ポケモンを 釣った$"

MauvilleCity_PokemonCenter_1F_Text_FishingPokemonCaughtStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}匹 もの\nポケモンを 釣った そうだ!\p{STR_VAR_3}こそ 伝説の\n釣り 名人 だ!$"

MauvilleCity_PokemonCenter_1F_Text_EggsHatchedTitle::
	.string "{JPN}タマゴを 温め 続けた トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_EggsHatchedAction::
	.string "{JPN}タマゴを 孵した$"

MauvilleCity_PokemonCenter_1F_Text_EggsHatchedStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\p{STR_VAR_1}個 もの タマゴを\n孵した そうだ!\p{STR_VAR_3}こそ 伝説の\nタマゴ 温め トレーナーだ!$"

MauvilleCity_PokemonCenter_1F_Text_PokemonEvolvedTitle::
	.string "{JPN}進化 させまくった トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_PokemonEvolvedAction::
	.string "{JPN}ポケモンを 進化 させた$"

MauvilleCity_PokemonCenter_1F_Text_PokemonEvolvedStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}匹もの\nポケモンを 進化 させたそうだ!\p{STR_VAR_3}こそ 最高の\nポケモン 進化 マスターだ!$"

MauvilleCity_PokemonCenter_1F_Text_UsedPokemonCenterTitle::
	.string "{JPN}ポケモンセンター 大好き トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_UsedPokemonCenterAction::
	.string "{JPN}ポケモンセンターで 回復した$"

MauvilleCity_PokemonCenter_1F_Text_UsedPokemonCenterStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nポケモンセンターで 回復 したのだ!\p{STR_VAR_3}ほど ポケモンセンターが\n好きな トレーナーも いない だろう!$"

MauvilleCity_PokemonCenter_1F_Text_RestedAtHomeTitle::
	.string "{JPN}里帰り 大好き トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_RestedAtHomeAction::
	.string "{JPN}自分の 家で 回復した$"

MauvilleCity_PokemonCenter_1F_Text_RestedAtHomeStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\n自分の 家で 回復 したのだ!\p{STR_VAR_3}ほど 里帰りが\n好きな トレーナーも いないだろう!$"

MauvilleCity_PokemonCenter_1F_Text_SafariGamesTitle::
	.string "{JPN}サファリゾーンに 入り浸った トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_SafariGamesAction::
	.string "{JPN}サファリゾーンに 入った$"

MauvilleCity_PokemonCenter_1F_Text_SafariGamesStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nサファリゾーンに 入った そうだ!\p{STR_VAR_3}は サファリゾーンでは\n野生の 血が 騒ぐ トレーナーだ!$"

MauvilleCity_PokemonCenter_1F_Text_UsedCutTitle::
	.string "{JPN}いあいぎりを しまくった トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_UsedCutAction::
	.string "{JPN}いあいぎり した$"

MauvilleCity_PokemonCenter_1F_Text_UsedCutStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nいあいぎりを 使った そうだ!\p{STR_VAR_3}は いあいぎりが\n好きで しょうがない トレーナー なのだ!$"

MauvilleCity_PokemonCenter_1F_Text_UsedRockSmashTitle::
	.string "{JPN}岩を 砕かずに おれない トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_UsedRockSmashAction::
	.string "{JPN}いわくだき した$"

MauvilleCity_PokemonCenter_1F_Text_UsedRockSmashStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nいわくだきを 使った そうだ!\p{STR_VAR_3}は 岩を 見たら\n砕かずに おれない トレーナー なのだ!$"

MauvilleCity_PokemonCenter_1F_Text_MovedBasesTitle::
	.string "{JPN}引越し 大好き トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_MovedBasesAction::
	.string "{JPN}引越し した$"

MauvilleCity_PokemonCenter_1F_Text_MovedBasesStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nひみつきちを 引越し したそうだ!\p{STR_VAR_3}は 引越しが\nとっても 好きな トレーナー なのだ!$"

MauvilleCity_PokemonCenter_1F_Text_UsedSplashTitle::
	.string "{JPN}跳ねまくり トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_UsedSplashAction::
	.string "{JPN}はねるを 使った$"

MauvilleCity_PokemonCenter_1F_Text_UsedSplashStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nはねるを 使った らしい!\p{STR_VAR_3}は はねる のが\nとっても 好きな トレーナー なのだ!$"

MauvilleCity_PokemonCenter_1F_Text_UsedStruggleTitle::
	.string "{JPN}諦めない トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_UsedStruggleAction::
	.string "{JPN}わるあがき した$"

MauvilleCity_PokemonCenter_1F_Text_UsedStruggleStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nわるあがきを した らしい!\p{STR_VAR_3}は どんな 状況 でも\n決して 諦めない トレーナーだ!$"

MauvilleCity_PokemonCenter_1F_Text_SlotJackpotsTitle::
	.string "{JPN}スロットの 名人$"

MauvilleCity_PokemonCenter_1F_Text_SlotJackpotsAction::
	.string "{JPN}スロットで 大当たり した$"

MauvilleCity_PokemonCenter_1F_Text_SlotJackpotsStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nスロットで 大当たり した らしい!\p{STR_VAR_3}は スロットマシンを\n知り尽くして いる トレーナーだ!$"

MauvilleCity_PokemonCenter_1F_Text_RouletteWinsTitle::
	.string "{JPN}ルーレットの 名人$"

MauvilleCity_PokemonCenter_1F_Text_RouletteWinsAction::
	.string "{JPN}ルーレットを 連続で 当てた$"

MauvilleCity_PokemonCenter_1F_Text_RouletteWinsStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nルーレットを 連続で 当てた らしい!\p{STR_VAR_3}は はっきり 言って\nルーレットを 見切っている トレーナーだ!$"

MauvilleCity_PokemonCenter_1F_Text_BattleTowerChallengesTitle::
	.string "{JPN}バトルタワーの 挑戦者$"

MauvilleCity_PokemonCenter_1F_Text_BattleTowerChallengesAction::
	.string "{JPN}バトルタワーに 挑戦 した$"

MauvilleCity_PokemonCenter_1F_Text_BattleTowerChallengesStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nバトルタワーに 挑んだ そうだ!\p{STR_VAR_3}は バトルタワーに\nこだわりを 持っている トレーナーだ!$"

MauvilleCity_PokemonCenter_1F_Text_MadePokeblocksTitle::
	.string "{JPN}ブレンド 大好き トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_MadePokeblocksAction::
	.string "{JPN}ポロックを 作った$"

MauvilleCity_PokemonCenter_1F_Text_MadePokeblocksStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\p{STR_VAR_1}回も\nポロックを 作った そうだ!\p{STR_VAR_3}に きのみブレンダーを\n使わせたら 右に 出るものは ないな!$"

MauvilleCity_PokemonCenter_1F_Text_EnteredContestsTitle::
	.string "{JPN}コンテスト 大好き トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_EnteredContestsAction::
	.string "{JPN}コンテストに 参加 した$"

MauvilleCity_PokemonCenter_1F_Text_EnteredContestsStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\p{STR_VAR_1}回も\nコンテストに 参加 した そうだ!\p{STR_VAR_3}は 自分の ポケモンを\n人に 見せるのが 大好き なんだろう!$"

MauvilleCity_PokemonCenter_1F_Text_WonContestsTitle::
	.string "{JPN}コンテストの 達人$"

MauvilleCity_PokemonCenter_1F_Text_WonContestsAction::
	.string "{JPN}コンテストで 優勝 した$"

MauvilleCity_PokemonCenter_1F_Text_WonContestsStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nコンテストで 優勝 した そうだ!\p{STR_VAR_3}は とてつも ない\nコンテスト マスター だろう!$"

MauvilleCity_PokemonCenter_1F_Text_TimesShoppedTitle::
	.string "{JPN}買い物 大好き トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_TimesShoppedAction::
	.string "{JPN}買い物を した$"

MauvilleCity_PokemonCenter_1F_Text_TimesShoppedStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nお店で 買い物を した らしい!\p{STR_VAR_3}は お店に 入ると\nついつい 買い物 する トレーナーだな!$"

MauvilleCity_PokemonCenter_1F_Text_UsedItemFinderTitle::
	.string "{JPN}ダウジング 大好き トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_UsedItemFinderAction::
	.string "{JPN}ダウジングマシンを 使った$"

MauvilleCity_PokemonCenter_1F_Text_UsedItemFinderStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nダウジングマシンを 使った らしい!\p{STR_VAR_3}は\n探しものが 大好きな トレーナーだな!$"

MauvilleCity_PokemonCenter_1F_Text_TimesRainedTitle::
	.string "{JPN}雨に 降られた トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_TimesRainedAction::
	.string "{JPN}雨に 降られた$"

MauvilleCity_PokemonCenter_1F_Text_TimesRainedStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\n雨で ずぶ濡れに なった らしい!\p{STR_VAR_3}は 水も 滴る\nいい トレーナーっていう 感じ だな!$"

MauvilleCity_PokemonCenter_1F_Text_CheckedPokedexTitle::
	.string "{JPN}図鑑で 調べまくった トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_CheckedPokedexAction::
	.string "{JPN}図鑑を 見た$"

MauvilleCity_PokemonCenter_1F_Text_CheckedPokedexStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\n図鑑を 見た そうだ!\p{STR_VAR_3}は 図鑑で ポケモンを\n調べるのが 大好きな トレーナーだな!$"

MauvilleCity_PokemonCenter_1F_Text_ReceivedRibbonsTitle::
	.string "{JPN}リボンを たくさん 集めた トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_ReceivedRibbonsAction::
	.string "{JPN}リボンを もらった$"

MauvilleCity_PokemonCenter_1F_Text_ReceivedRibbonsStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nリボンを もらった らしい!\p{STR_VAR_3}は リボンを 集めるのが\nとても 大好きな トレーナーだな!$"

MauvilleCity_PokemonCenter_1F_Text_LedgesJumpedTitle::
	.string "{JPN}段差を 飛び降りまくった トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_LedgesJumpedAction::
	.string "{JPN}段差を 飛び降りた$"

MauvilleCity_PokemonCenter_1F_Text_LedgesJumpedStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\n段差を 飛び降りた らしい!\p{STR_VAR_3}は 段差を 見ると\n飛び降りずに おれない トレーナーだな!$"

MauvilleCity_PokemonCenter_1F_Text_TVWatchedTitle::
	.string "{JPN}伝説の テレビ ウォッチャー$"

MauvilleCity_PokemonCenter_1F_Text_TVWatchedAction::
	.string "{JPN}テレビを 見た$"

MauvilleCity_PokemonCenter_1F_Text_TVWatchedStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nテレビを 見た らしい!\p{STR_VAR_3}は\nテレビ 大好き トレーナーだな!$"

MauvilleCity_PokemonCenter_1F_Text_CheckedClockTitle::
	.string "{JPN}時間を 気に する トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_CheckedClockAction::
	.string "{JPN}時計を 見た$"

MauvilleCity_PokemonCenter_1F_Text_CheckedClockStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\n時計を 見た らしい!\p{STR_VAR_3}は 時間を 気に する\n几帳面な トレーナーだな!$"

MauvilleCity_PokemonCenter_1F_Text_WonLotteryTitle::
	.string "{JPN}ポケモンくじに 当たりまくった トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_WonLotteryAction::
	.string "{JPN}ポケモンくじで 当たった$"

MauvilleCity_PokemonCenter_1F_Text_WonLotteryStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nポケモンくじで 当たった らしい!\p{STR_VAR_3}は ポケモンを 交換 する\n友達が とても 多い トレーナーだ!$"

MauvilleCity_PokemonCenter_1F_Text_UsedDaycareTitle::
	.string "{JPN}育て屋を 使いこなす トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_UsedDaycareAction::
	.string "{JPN}育て屋に ポケモンを 預けた$"

MauvilleCity_PokemonCenter_1F_Text_UsedDaycareStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\n育て屋に 預けた らしい!\p{STR_VAR_3}は とにかく 育てまくる\nモーレツな トレーナーに 違いない!$"

MauvilleCity_PokemonCenter_1F_Text_RodeCableCarTitle::
	.string "{JPN}ロープウェイ 大好き トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_RodeCableCarAction::
	.string "{JPN}ロープウェイに 乗った$"

MauvilleCity_PokemonCenter_1F_Text_RodeCableCarStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\nロープウェイに 乗った らしい!\p{STR_VAR_3}は 上に 下にと\n大忙しの トレーナーだな!$"

MauvilleCity_PokemonCenter_1F_Text_HotSpringsTitle::
	.string "{JPN}温泉に 通い詰めの トレーナー$"

MauvilleCity_PokemonCenter_1F_Text_HotSpringsAction::
	.string "{JPN}温泉に 入った$"

MauvilleCity_PokemonCenter_1F_Text_HotSpringsStory::
	.string "{JPN}{STR_VAR_3}という\nトレーナーの 話 だが……\pなんと {STR_VAR_1}回も\n温泉に 入った らしい!\p{STR_VAR_3}は きっと\nお肌が ツルツルの トレーナー だろう!$"


MauvilleCity_PokemonCenter_1F_EventScript_Storyteller::
	lock
	faceplayer
	setvar VAR_0x8008, 0
	setvar VAR_0x8009, 0
	setvar VAR_0x800A, 0
	setvar VAR_0x800B, 0
	msgbox MauvilleCity_PokemonCenter_1F_Text_WillYouHearMyTale, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_DeclineStoryteller
	specialvar VAR_RESULT, StorytellerGetFreeStorySlot
	goto_if_eq VAR_RESULT, 0, MauvilleCity_PokemonCenter_1F_EventScript_KnowNoTales
	message MauvilleCity_PokemonCenter_1F_Text_WhichTaleToTell
	waitmessage
	special StorytellerStoryListMenu
	goto_if_eq VAR_RESULT, 0, MauvilleCity_PokemonCenter_1F_EventScript_CancelStorySelection
	setvar VAR_0x8008, 1
	special Script_StorytellerDisplayStory
	waitmessage
	waitbuttonpress
	specialvar VAR_RESULT, StorytellerUpdateStat
	goto_if_eq VAR_RESULT, 0, MauvilleCity_PokemonCenter_1F_EventScript_AreThereOtherTales
	goto MauvilleCity_PokemonCenter_1F_EventScript_TellPlayersTale

MauvilleCity_PokemonCenter_1F_EventScript_CancelStorySelection::
	goto MauvilleCity_PokemonCenter_1F_EventScript_DeclineStoryteller
	end

MauvilleCity_PokemonCenter_1F_EventScript_AreThereOtherTales::
	msgbox MauvilleCity_PokemonCenter_1F_Text_CouldThereBeOtherLegends, MSGBOX_DEFAULT
	specialvar VAR_RESULT, HasStorytellerAlreadyRecorded
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_PokemonCenter_1F_EventScript_StorytellerEnd
	goto MauvilleCity_PokemonCenter_1F_EventScript_DoYouHaveAnyTales

MauvilleCity_PokemonCenter_1F_EventScript_KnowNoTales::
	msgbox MauvilleCity_PokemonCenter_1F_Text_IKnowNoTales, MSGBOX_DEFAULT
MauvilleCity_PokemonCenter_1F_EventScript_DoYouHaveAnyTales::
	msgbox MauvilleCity_PokemonCenter_1F_Text_HaveYouAnyLegendaryTales, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_DeclineStoryteller
	specialvar VAR_RESULT, Script_StorytellerInitializeRandomStat
	goto_if_eq VAR_RESULT, 1, MauvilleCity_PokemonCenter_1F_EventScript_TellPlayersTale
	msgbox MauvilleCity_PokemonCenter_1F_Text_NotWorthyOfLegend, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_TellPlayersTale::
	msgbox MauvilleCity_PokemonCenter_1F_Text_YouDidStatXTimes, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_DeclineStoryteller::
	msgbox MauvilleCity_PokemonCenter_1F_Text_StorytellerFeelingTheBlues, MSGBOX_DEFAULT
	release
	end

@ Unused
MauvilleCity_PokemonCenter_1F_EventScript_WaitingForRecordMix::
	msgbox MauvilleCity_PokemonCenter_1F_Text_IWishMorePeopleWereInterested, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_StorytellerEnd::
	release
	end

@ Giddy
MauvilleCity_PokemonCenter_1F_Text_HearMyStory:
	.string "わし メルヘンおやじ\nとても いい 話 するよ\pわしの ハナシ 聞きたい?$"

MauvilleCity_PokemonCenter_1F_Text_GiddyFeelingTheBlues:
	.string "そう…\nわし 残念…$"

MauvilleCity_PokemonCenter_1F_Text_AlsoIWasThinking:
	.string "あと 思ったんだけどさ…$"

MauvilleCity_PokemonCenter_1F_Text_WeShouldChatAgain:
	.string "そのぐらい かな・・・\pまた 話 しようね!\nばいばい!$"

MauvilleCity_PokemonCenter_1F_EventScript_Giddy::
	lock
	faceplayer
	msgbox MauvilleCity_PokemonCenter_1F_Text_HearMyStory, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_PokemonCenter_1F_EventScript_TryTellTale
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_DeclineGiddy
	end

MauvilleCity_PokemonCenter_1F_EventScript_TryTellTale::
	special GiddyShouldTellAnotherTale
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_PokemonCenter_1F_EventScript_GiddyTellTale
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_PokemonCenter_1F_EventScript_ToldEnoughTales
	end

MauvilleCity_PokemonCenter_1F_EventScript_TryTellNewTale::
	special GiddyShouldTellAnotherTale
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_PokemonCenter_1F_EventScript_GiddyStartNewTale
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_PokemonCenter_1F_EventScript_ToldEnoughTales
	end

MauvilleCity_PokemonCenter_1F_EventScript_GiddyStartNewTale::
	msgbox MauvilleCity_PokemonCenter_1F_Text_AlsoIWasThinking, MSGBOX_DEFAULT
	goto MauvilleCity_PokemonCenter_1F_EventScript_GiddyTellTale
	end

@ Giddy will continue to tell stories regardless of whether yes or no is selected below.
@ Each story there is a 10% chance it will be his last. Otherwise he will stop at 10 stories.
MauvilleCity_PokemonCenter_1F_EventScript_GiddyTellTale::
	special GenerateGiddyLine
	special ShowFieldMessageStringVar4
	waitmessage
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, YES, MauvilleCity_PokemonCenter_1F_EventScript_TryTellNewTale
	goto_if_eq VAR_RESULT, NO, MauvilleCity_PokemonCenter_1F_EventScript_TryTellNewTale
	end

MauvilleCity_PokemonCenter_1F_EventScript_DeclineGiddy::
	msgbox MauvilleCity_PokemonCenter_1F_Text_GiddyFeelingTheBlues, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_ToldEnoughTales::
	msgbox MauvilleCity_PokemonCenter_1F_Text_WeShouldChatAgain, MSGBOX_DEFAULT
	release
	end

MauvilleCity_PokemonCenter_1F_Text_WouldYouLikeToHearMySong:
	.string "わし シンガーソングおやじ\nわしの 歌 聞いてくれる?$"

MauvilleCity_PokemonCenter_1F_Text_BardFeelingTheBlues1:
	.string "そう……\nわし 残念……$"

MauvilleCity_PokemonCenter_1F_Text_WishICouldPlaySongForOthers:
	.string "あぁ いい 歌 だなぁ\n他の 人にも 聞かせて みたいなあ$"

MauvilleCity_PokemonCenter_1F_Text_WouldYouLikeToWriteSomeLyrics:
	.string "どう? わしの 歌?\pでも ちょっと 歌詞が 気に入らない\pだから 君 ちょっと 変えてくれる?$"

MauvilleCity_PokemonCenter_1F_Text_BardFeelingTheBlues2:
	.string "そう……\nわし 残念……$"

MauvilleCity_PokemonCenter_1F_Text_LetMeSingItForYou:
	.string "ありがとう!\nじゃあ 歌って みるぞ!$"

MauvilleCity_PokemonCenter_1F_Text_ThatHowYouWantedSongToGo:
	.string "こんな 感じで いいの?$"

MauvilleCity_PokemonCenter_1F_Text_IllSingThisSongForAWhile:
	.string "よし 分かった!\nしばらく この歌を 歌って みるよ!$"

MauvilleCity_PokemonCenter_1F_Text_TeachWhatsHipAndHappening:
	.string "わし ナウイおやじ\n今時の ナウイ言葉 教えるよ$"

MauvilleCity_PokemonCenter_1F_Text_IAlreadyTaughtYou:
	.string "でも 君には この前 教えたよね\p今度は 他の 人に 教えたいなぁ$"

MauvilleCity_PokemonCenter_1F_Text_IveGotNothingNewToTeach:
	.string "でも 君 言葉 たくさん 知ってるね\n教えること 全然 ないよ$"

MauvilleCity_PokemonCenter_1F_Text_HaveYouHeardOfWord:
	.string "君 {STR_VAR_1}って\n言葉 知ってる?\p意味? それはね……\nお父さんか お母さんに 聞いてみて$"
