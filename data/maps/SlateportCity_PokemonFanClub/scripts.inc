SlateportCity_PokemonFanClub_MapScripts::
	.byte 0

SlateportCity_PokemonFanClub_EventScript_Chairman::
	lock
	faceplayer
	goto_if_unset FLAG_ENTERED_CONTEST, SlateportCity_PokemonFanClub_EventScript_ChairmanNotEnteredContest
	call_if_unset FLAG_MET_SLATEPORT_FANCLUB_CHAIRMAN, SlateportCity_PokemonFanClub_EventScript_MeetChairman
	switch VAR_SLATEPORT_FAN_CLUB_STATE
	case 0, SlateportCity_PokemonFanClub_EventScript_ChairmanFirstAssessment
	case 1, SlateportCity_PokemonFanClub_EventScript_ChairmanTryAssessPokemon
	case 2, SlateportCity_PokemonFanClub_EventScript_NoMoreScarves
	release
	end

SlateportCity_PokemonFanClub_EventScript_ChairmanFirstAssessment::
	setvar VAR_SLATEPORT_FAN_CLUB_STATE, 1
	msgbox SlateportCity_PokemonFanClub_Text_AllowMeToExamineYourPokemon, MSGBOX_DEFAULT
	goto SlateportCity_PokemonFanClub_EventScript_ChairmanAssessLeadMon
	end

SlateportCity_PokemonFanClub_EventScript_ChairmanTryAssessPokemon::
	setvar VAR_TEMP_2, 0
	call_if_set FLAG_RECEIVED_YELLOW_SCARF, SlateportCity_PokemonFanClub_EventScript_CountReceivedScarf
	call_if_set FLAG_RECEIVED_GREEN_SCARF, SlateportCity_PokemonFanClub_EventScript_CountReceivedScarf
	call_if_set FLAG_RECEIVED_PINK_SCARF, SlateportCity_PokemonFanClub_EventScript_CountReceivedScarf
	call_if_set FLAG_RECEIVED_BLUE_SCARF, SlateportCity_PokemonFanClub_EventScript_CountReceivedScarf
	call_if_set FLAG_RECEIVED_RED_SCARF, SlateportCity_PokemonFanClub_EventScript_CountReceivedScarf
	call_if_eq VAR_TEMP_2, CONTEST_CATEGORIES_COUNT, SlateportCity_PokemonFanClub_EventScript_ReceivedAllScarves
	goto_if_eq VAR_SLATEPORT_FAN_CLUB_STATE, 2, SlateportCity_PokemonFanClub_EventScript_NoMoreScarves
	msgbox SlateportCity_PokemonFanClub_Text_HowIsYourPokemonGrowing, MSGBOX_DEFAULT
	goto SlateportCity_PokemonFanClub_EventScript_ChairmanAssessLeadMon
	end

SlateportCity_PokemonFanClub_EventScript_NoMoreScarves::
	msgbox SlateportCity_PokemonFanClub_Text_NothingElseToGiveYou, MSGBOX_DEFAULT
	release
	end

SlateportCity_PokemonFanClub_EventScript_ChairmanAssessLeadMon::
	msgbox SlateportCity_PokemonFanClub_Text_HmHmISee, MSGBOX_DEFAULT
	setvar VAR_TEMP_1, 0
	call_if_unset FLAG_RECEIVED_YELLOW_SCARF, SlateportCity_PokemonFanClub_EventScript_CheckMonTough
	call_if_unset FLAG_RECEIVED_GREEN_SCARF, SlateportCity_PokemonFanClub_EventScript_CheckMonSmart
	call_if_unset FLAG_RECEIVED_PINK_SCARF, SlateportCity_PokemonFanClub_EventScript_CheckMonCute
	call_if_unset FLAG_RECEIVED_BLUE_SCARF, SlateportCity_PokemonFanClub_EventScript_CheckMonBeauty
	call_if_unset FLAG_RECEIVED_RED_SCARF, SlateportCity_PokemonFanClub_EventScript_CheckMonCool
	bufferleadmonspeciesname STR_VAR_1
	switch VAR_TEMP_1
	case 0, SlateportCity_PokemonFanClub_EventScript_NoHighConditions
	case 1, SlateportCity_PokemonFanClub_EventScript_GiveRedScarf
	case 2, SlateportCity_PokemonFanClub_EventScript_GiveBlueScarf
	case 3, SlateportCity_PokemonFanClub_EventScript_GivePinkScarf
	case 4, SlateportCity_PokemonFanClub_EventScript_GiveGreenScarf
	case 5, SlateportCity_PokemonFanClub_EventScript_GiveYellowScarf
	release
	end

SlateportCity_PokemonFanClub_EventScript_ReceivedAllScarves::
	setvar VAR_SLATEPORT_FAN_CLUB_STATE, 2
	return

SlateportCity_PokemonFanClub_EventScript_CountReceivedScarf::
	addvar VAR_TEMP_2, 1
	return

SlateportCity_PokemonFanClub_EventScript_NoHighConditions::
	msgbox SlateportCity_PokemonFanClub_Text_GiveMonMorePokeblocks, MSGBOX_DEFAULT
	release
	end

SlateportCity_PokemonFanClub_EventScript_GiveRedScarf::
	checkitemspace ITEM_RED_SCARF
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_PokemonFanClub_EventScript_NoRoomForScarf
	msgbox SlateportCity_PokemonFanClub_Text_MonMostImpressiveGiveItThis, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_RED_SCARF
	giveitem ITEM_RED_SCARF
	msgbox SlateportCity_PokemonFanClub_Text_ExplainRedScarf, MSGBOX_DEFAULT
	release
	end

SlateportCity_PokemonFanClub_EventScript_GiveBlueScarf::
	checkitemspace ITEM_BLUE_SCARF
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_PokemonFanClub_EventScript_NoRoomForScarf
	msgbox SlateportCity_PokemonFanClub_Text_MonMostImpressiveGiveItThis, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_BLUE_SCARF
	giveitem ITEM_BLUE_SCARF
	msgbox SlateportCity_PokemonFanClub_Text_ExplainBlueScarf, MSGBOX_DEFAULT
	release
	end

SlateportCity_PokemonFanClub_EventScript_GivePinkScarf::
	checkitemspace ITEM_PINK_SCARF
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_PokemonFanClub_EventScript_NoRoomForScarf
	msgbox SlateportCity_PokemonFanClub_Text_MonMostImpressiveGiveItThis, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_PINK_SCARF
	giveitem ITEM_PINK_SCARF
	msgbox SlateportCity_PokemonFanClub_Text_ExplainPinkScarf, MSGBOX_DEFAULT
	release
	end

SlateportCity_PokemonFanClub_EventScript_GiveGreenScarf::
	checkitemspace ITEM_GREEN_SCARF
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_PokemonFanClub_EventScript_NoRoomForScarf
	msgbox SlateportCity_PokemonFanClub_Text_MonMostImpressiveGiveItThis, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_GREEN_SCARF
	giveitem ITEM_GREEN_SCARF
	msgbox SlateportCity_PokemonFanClub_Text_ExplainGreenScarf, MSGBOX_DEFAULT
	release
	end

SlateportCity_PokemonFanClub_EventScript_GiveYellowScarf::
	checkitemspace ITEM_YELLOW_SCARF
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_PokemonFanClub_EventScript_NoRoomForScarf
	msgbox SlateportCity_PokemonFanClub_Text_MonMostImpressiveGiveItThis, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_YELLOW_SCARF
	giveitem ITEM_YELLOW_SCARF
	msgbox SlateportCity_PokemonFanClub_Text_ExplainYellowScarf, MSGBOX_DEFAULT
	release
	end

SlateportCity_PokemonFanClub_EventScript_NoRoomForScarf::
	msgbox SlateportCity_PokemonFanClub_Text_NoSpaceForReward, MSGBOX_DEFAULT
	release
	end

SlateportCity_PokemonFanClub_EventScript_CheckMonCool::
	specialvar VAR_RESULT, CheckLeadMonCool
	call_if_eq VAR_RESULT, TRUE, SlateportCity_PokemonFanClub_EventScript_SetMonCool
	return

SlateportCity_PokemonFanClub_EventScript_SetMonCool::
	setvar VAR_TEMP_1, 1
	return

SlateportCity_PokemonFanClub_EventScript_CheckMonBeauty::
	specialvar VAR_RESULT, CheckLeadMonBeauty
	call_if_eq VAR_RESULT, TRUE, SlateportCity_PokemonFanClub_EventScript_SetMonBeauty
	return

SlateportCity_PokemonFanClub_EventScript_SetMonBeauty::
	setvar VAR_TEMP_1, 2
	return

SlateportCity_PokemonFanClub_EventScript_CheckMonCute::
	specialvar VAR_RESULT, CheckLeadMonCute
	call_if_eq VAR_RESULT, TRUE, SlateportCity_PokemonFanClub_EventScript_SetMonCute
	return

SlateportCity_PokemonFanClub_EventScript_SetMonCute::
	setvar VAR_TEMP_1, 3
	return

SlateportCity_PokemonFanClub_EventScript_CheckMonSmart::
	specialvar VAR_RESULT, CheckLeadMonSmart
	call_if_eq VAR_RESULT, TRUE, SlateportCity_PokemonFanClub_EventScript_SetMonSmart
	return

SlateportCity_PokemonFanClub_EventScript_SetMonSmart::
	setvar VAR_TEMP_1, 4
	return

SlateportCity_PokemonFanClub_EventScript_CheckMonTough::
	specialvar VAR_RESULT, CheckLeadMonTough
	call_if_eq VAR_RESULT, TRUE, SlateportCity_PokemonFanClub_EventScript_SetMonTough
	return

SlateportCity_PokemonFanClub_EventScript_SetMonTough::
	setvar VAR_TEMP_1, 5
	return

SlateportCity_PokemonFanClub_EventScript_ChairmanNotEnteredContest::
	goto_if_set FLAG_MET_SLATEPORT_FANCLUB_CHAIRMAN, SlateportCity_PokemonFanClub_EventScript_ChairmanEnterContest
	msgbox SlateportCity_PokemonFanClub_Text_MeetChairman, MSGBOX_DEFAULT
	setflag FLAG_MET_SLATEPORT_FANCLUB_CHAIRMAN
	release
	end

SlateportCity_PokemonFanClub_EventScript_ChairmanEnterContest::
	msgbox SlateportCity_PokemonFanClub_Text_LikeToSeeEnteredContestPokemon, MSGBOX_DEFAULT
	release
	end

SlateportCity_PokemonFanClub_EventScript_MeetChairman::
	msgbox SlateportCity_PokemonFanClub_Text_MeetChairman, MSGBOX_DEFAULT
	setflag FLAG_MET_SLATEPORT_FANCLUB_CHAIRMAN
	return

SlateportCity_PokemonFanClub_EventScript_SootheBellWoman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_SOOTHE_BELL, SlateportCity_PokemonFanClub_EventScript_ReceivedSootheBell
	msgbox SlateportCity_PokemonFanClub_Text_ShowMePokemonThatLoveYou, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GetLeadMonFriendshipScore
	goto_if_ge VAR_RESULT, FRIENDSHIP_150_TO_199, SlateportCity_PokemonFanClub_EventScript_GiveSootheBell
	release
	end

SlateportCity_PokemonFanClub_EventScript_GiveSootheBell::
	playse SE_PIN
	applymovement VAR_LAST_TALKED, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement VAR_LAST_TALKED, Common_Movement_Delay48
	waitmovement 0
	msgbox SlateportCity_PokemonFanClub_Text_PokemonAdoresYou, MSGBOX_DEFAULT
	giveitem ITEM_SOOTHE_BELL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_SOOTHE_BELL
	release
	end

SlateportCity_PokemonFanClub_EventScript_ReceivedSootheBell::
	msgbox SlateportCity_PokemonFanClub_Text_TreatPokemonWithLove, MSGBOX_DEFAULT
	release
	end

SlateportCity_PokemonFanClub_EventScript_Man::
	msgbox SlateportCity_PokemonFanClub_Text_PokemonDontLikeFainting, MSGBOX_NPC
	end

SlateportCity_PokemonFanClub_EventScript_Twin::
	msgbox SlateportCity_PokemonFanClub_Text_MonEnjoyedProtein, MSGBOX_NPC
	end

SlateportCity_PokemonFanClub_EventScript_Skitty::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
	msgbox SlateportCity_PokemonFanClub_Text_Skitty, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SlateportCity_PokemonFanClub_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox SlateportCity_PokemonFanClub_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SlateportCity_PokemonFanClub_EventScript_Azumarill::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_AZUMARILL, CRY_MODE_NORMAL
	msgbox SlateportCity_PokemonFanClub_Text_Azumarill, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SlateportCity_PokemonFanClub_Text_MeetChairman:
	.string "ウォッホン!!\pわしが ポケモン 大好きクラブで\n一番 偉い 会長 ですぞ!\pなんたって 会長 ですからな\nポケモンを 育てさせたら\l右に 出るもの なし!\pそんな ポケモンを 自慢できる\nポケモンコンテストという\l催しが あるの ですが…\pなにしろ 遠くの 町で やっているので\nあまり 参加 できんのですよ\pですから 今は ここで\n自分の ポケモンを 自慢したり\l皆さんの ポケモンを\l見せて いただくだけに しておるのです$"

SlateportCity_PokemonFanClub_Text_LikeToSeeEnteredContestPokemon:
	.string "ポケモンコンテストに 出た ことが\nある トレーナーの ポケモン…\lぜひとも 見て みたい ものですな$"

SlateportCity_PokemonFanClub_Text_AllowMeToExamineYourPokemon:
	.string "ウォッホン!!\nおっ コンテストに 出られましたな!\pどれ あなたは ポケモンを\nどんな 風に 育てられて いるのかな?\pいやー 人の 育てた ポケモンを\n拝見 するのは 楽しい ですぞ!\pきちんと 育てられた ポケモンの\n幸せそうな 顔……\pそれを 見つめる トレーナーの\n優しげな 瞳……\pいやー 幸せで\n胸が いっぱいに なりますな……\pおっと 失礼! ついつい\n話が 長くなって しまいましたな\pでは 早速 君の ポケモンが\nどれほど 育っているのか\l拝見 させて もらいますかな!$"

SlateportCity_PokemonFanClub_Text_HowIsYourPokemonGrowing:
	.string "君の ポケモン 育って ますかな?\nちょっと 拝見 させて もらいますぞ!$"

SlateportCity_PokemonFanClub_Text_HmHmISee:
	.string "ふむふむ……\nなるほど……$"

SlateportCity_PokemonFanClub_Text_GiveMonMorePokeblocks:
	.string "ふむう……\n悪くは ないんだが よくもない……\p親の トレーナーである 君の\n努力が 必要 ですな!\p例えば もっと たくさん\nポロックを あげるのは どうですかな?$"

SlateportCity_PokemonFanClub_Text_NoSpaceForReward:
	.string "あらら……\p結構 ポケモンが 育っているので\nいいものを あげようと 思ったのですが\l持ち物が いっぱい ですな$"

SlateportCity_PokemonFanClub_Text_MonMostImpressiveGiveItThis:
	.string "君の {STR_VAR_1} ですが\nなかなか 見事に 育って おりますな!\lいやー 大した ものです!\pだが この 道具を 使って あげたなら\nもっと 育つこと 間違いなし! ですぞ!$"

SlateportCity_PokemonFanClub_Text_ExplainRedScarf:
	.string "その あかいバンダナを 持たせると\nポケモンの かっこよさを\l皆に 認めさせることが できますぞ!$"

SlateportCity_PokemonFanClub_Text_ExplainBlueScarf:
	.string "その あおいバンダナを 持たせると\nポケモンの うつくしさを\l今より 際立たせることが できますぞ!$"

SlateportCity_PokemonFanClub_Text_ExplainPinkScarf:
	.string "その ピンクのバンダナを 持たせると\nポケモンの かわいさを\lもっと 引き出すことが できますぞ!$"

SlateportCity_PokemonFanClub_Text_ExplainGreenScarf:
	.string "その みどりのバンダナを 持たせると\nポケモンの かしこさを\lさらに 磨くことが できますぞ!$"

SlateportCity_PokemonFanClub_Text_ExplainYellowScarf:
	.string "その きいろのバンダナを 持たせると\nポケモンの 逞しさを\lいっそう アピール できますぞ!$"

SlateportCity_PokemonFanClub_Text_NothingElseToGiveYou:
	.string "君に あげる 道具は\nもう 何も ないですぞ!\pなにしろ 道具に 頼らんでも\n君の ポケモンを 育てる\l才能は バツグン ですからな!$"

SlateportCity_PokemonFanClub_Text_ShowMePokemonThatLoveYou:
	.string "わたし ポケモンが 懐いている\n姿を 見るのが 好き\pポケモンって 一緒に いる\n人の 気持ちに すごく 敏感!\pあなたが ポケモンを 大事に すれば\nポケモンも あなたに 懐いてくれるわ!\pあなたの ポケモンが あなたに 懐いたら\nわたしにも 見せてね$"

SlateportCity_PokemonFanClub_Text_PokemonAdoresYou:
	.string "あなたの ポケモン\nあなたに 懐いているのね\pポケモンに 優しい トレーナーさんに\n大好きクラブからの 贈り物 よ$"

SlateportCity_PokemonFanClub_Text_TreatPokemonWithLove:
	.string "ポケモンって 一緒に いる\n人の 気持ちに すごく 敏感!\pあなたが ポケモンを 大事に すれば\nポケモンも あなたに 懐いてくれるわ!$"

SlateportCity_PokemonFanClub_Text_PokemonDontLikeFainting:
	.string "ポケモン勝負に 負けて\nひんしに させて ばかりだと\lポケモンが どんどん すさんで\lトレーナーのこと 疑う ようになる\pつまり 懐いて くれなくなるよ$"

SlateportCity_PokemonFanClub_Text_MonEnjoyedProtein:
	.string "ポケモンって 道具\n使ってもらうのが 好きなのかな?\pだって タウリンとか あげると\nすごく うれしそうに するのよ!$"

SlateportCity_PokemonFanClub_Text_Skitty:
	.string "エネコ『ふにゃあーあ$"

SlateportCity_PokemonFanClub_Text_Zigzagoon:
	.string "ジグザグマ『キュウウ……$"

SlateportCity_PokemonFanClub_Text_Azumarill:
	.string "マリルリ『マリ マリ!?$"


@ Partner Pokemon giver: the player picks one of the two partner Pokemon here;
@ the other one waits at the Lilycove fan club. The first claim is free, and
@ each Hall of Fame entry earns one more claim here (claim counts are kept in
@ game stats, checked by Special_PartnerCanClaimSlateport).
SlateportCity_PokemonFanClub_EventScript_PartnerGiver::
	lock
	faceplayer
	specialvar VAR_RESULT, Special_PartnerCanClaimSlateport
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_PokemonFanClub_EventScript_PartnerGiverAfter
	specialvar VAR_RESULT, Special_PartnerClaimedAnySlateport
	goto_if_eq VAR_RESULT, TRUE, SlateportCity_PokemonFanClub_EventScript_PartnerIntroRepeat
	msgbox SlateportCity_PokemonFanClub_Text_PartnerIntro, MSGBOX_DEFAULT
	goto SlateportCity_PokemonFanClub_EventScript_PartnerChoose
	end

SlateportCity_PokemonFanClub_EventScript_PartnerIntroRepeat::
	msgbox SlateportCity_PokemonFanClub_Text_PartnerIntroRepeat, MSGBOX_DEFAULT
	goto SlateportCity_PokemonFanClub_EventScript_PartnerChoose
	end

SlateportCity_PokemonFanClub_EventScript_PartnerChoose::
	multichoice 0, 0, MULTI_PARTNER_CHOICE, FALSE
	switch VAR_RESULT
	case 0, SlateportCity_PokemonFanClub_EventScript_GivePartnerPikachu
	case 1, SlateportCity_PokemonFanClub_EventScript_GivePartnerEevee
	goto SlateportCity_PokemonFanClub_EventScript_PartnerDeclined
	end

SlateportCity_PokemonFanClub_EventScript_PartnerDeclined::
	msgbox SlateportCity_PokemonFanClub_Text_PartnerDeclined, MSGBOX_DEFAULT
	release
	end

SlateportCity_PokemonFanClub_EventScript_GivePartnerPikachu::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_PIKACHU_STARTER
	givemon SPECIES_PIKACHU_STARTER, 20
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, SlateportCity_PokemonFanClub_EventScript_PartnerPikachuParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, SlateportCity_PokemonFanClub_EventScript_PartnerPikachuPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

SlateportCity_PokemonFanClub_EventScript_GivePartnerEevee::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_EEVEE_STARTER
	givemon SPECIES_EEVEE_STARTER, 20
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, SlateportCity_PokemonFanClub_EventScript_PartnerEeveeParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, SlateportCity_PokemonFanClub_EventScript_PartnerEeveePC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

SlateportCity_PokemonFanClub_EventScript_PartnerPikachuParty::
	setflag FLAG_CHOSE_PARTNER_PIKACHU
	goto SlateportCity_PokemonFanClub_EventScript_PartnerReceivedParty
	end

SlateportCity_PokemonFanClub_EventScript_PartnerEeveeParty::
	clearflag FLAG_CHOSE_PARTNER_PIKACHU
	goto SlateportCity_PokemonFanClub_EventScript_PartnerReceivedParty
	end

SlateportCity_PokemonFanClub_EventScript_PartnerPikachuPC::
	setflag FLAG_CHOSE_PARTNER_PIKACHU
	goto SlateportCity_PokemonFanClub_EventScript_PartnerReceivedPC
	end

SlateportCity_PokemonFanClub_EventScript_PartnerEeveePC::
	clearflag FLAG_CHOSE_PARTNER_PIKACHU
	goto SlateportCity_PokemonFanClub_EventScript_PartnerReceivedPC
	end

SlateportCity_PokemonFanClub_EventScript_PartnerReceivedParty::
	incrementgamestat GAME_STAT_PARTNER_CLAIMS_SLATEPORT
	call SlateportCity_PokemonFanClub_EventScript_PartnerFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SlateportCity_PokemonFanClub_EventScript_PartnerFinish
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto SlateportCity_PokemonFanClub_EventScript_PartnerFinish
	end

SlateportCity_PokemonFanClub_EventScript_PartnerReceivedPC::
	incrementgamestat GAME_STAT_PARTNER_CLAIMS_SLATEPORT
	call SlateportCity_PokemonFanClub_EventScript_PartnerFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SlateportCity_PokemonFanClub_EventScript_PartnerTransferred
	call Common_EventScript_NameReceivedBoxMon
	goto SlateportCity_PokemonFanClub_EventScript_PartnerTransferred
	end

SlateportCity_PokemonFanClub_EventScript_PartnerTransferred::
	call Common_EventScript_TransferredToPC
	goto SlateportCity_PokemonFanClub_EventScript_PartnerFinish
	end

SlateportCity_PokemonFanClub_EventScript_PartnerFanfare::
	bufferspeciesname STR_VAR_1, VAR_TEMP_TRANSFERRED_SPECIES
	playfanfare MUS_LEVEL_UP
	message gText_PlayerObtainedTheMon
	waitmessage
	waitfanfare
	return

SlateportCity_PokemonFanClub_EventScript_PartnerFinish::
	msgbox SlateportCity_PokemonFanClub_Text_PartnerOtherWaits, MSGBOX_DEFAULT
	release
	end

SlateportCity_PokemonFanClub_EventScript_PartnerGiverAfter::
	msgbox SlateportCity_PokemonFanClub_Text_PartnerAfter, MSGBOX_NPC
	end

SlateportCity_PokemonFanClub_Text_PartnerIntro:
	.string "{JPN}だいすきクラブの あつまりで\n特別な パートナーを 探してる子が いるの\pピカチュウと イーブイ\nどちらか 1匹だけ 連れて いけるわ\pどちらの子と\nパートナーに なる？$"

SlateportCity_PokemonFanClub_Text_PartnerIntroRepeat:
	.string "{JPN}殿堂入りの お祝いに\nまた パートナーを 探してる子が 来たわ\pピカチュウと イーブイ\nどちらか 1匹だけ 連れて いけるわ\pどちらの子と\nパートナーに なる？$"

SlateportCity_PokemonFanClub_Text_PartnerDeclined:
	.string "{JPN}あら そう\n気が 変わったら また 来てね$"

SlateportCity_PokemonFanClub_Text_PartnerOtherWaits:
	.string "{JPN}もう 1匹は ミナモシティの\nだいすきクラブで 待ってるわ\pきっと また\n会いに 行って あげてね$"

SlateportCity_PokemonFanClub_Text_PartnerAfter:
	.string "{JPN}パートナーとは\n仲良く してる？\p殿堂入り するたびに また\nパートナーを 探しに 来るわ$"
