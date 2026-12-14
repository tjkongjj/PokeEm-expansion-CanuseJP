LilycoveCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LilycoveCity_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, LilycoveCity_OnLoad
	.byte 0

LilycoveCity_OnTransition:
	setflag FLAG_VISITED_LILYCOVE_CITY
	setvar VAR_CONTEST_HALL_STATE, 0
	setflag FLAG_HIDE_LILYCOVE_CONTEST_HALL_REPORTER
	call_if_set FLAG_SYS_WEATHER_CTRL, Common_EventScript_SetAbnormalWeather
	call Common_EventScript_SetupRivalGfxId
	end

LilycoveCity_OnLoad:
	call_if_unset FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, LilycoveCity_EventScript_SetWailmerMetatiles
	end

LilycoveCity_EventScript_SetWailmerMetatiles::
	setmetatile 76, 12, METATILE_Lilycove_Wailmer0, TRUE
	setmetatile 77, 12, METATILE_Lilycove_Wailmer1, TRUE
	setmetatile 76, 13, METATILE_Lilycove_Wailmer2, TRUE
	setmetatile 77, 13, METATILE_Lilycove_Wailmer3, TRUE
	setmetatile 76, 14, METATILE_Lilycove_Wailmer0_Alt, TRUE
	setmetatile 77, 14, METATILE_Lilycove_Wailmer1_Alt, TRUE
	setmetatile 76, 15, METATILE_Lilycove_Wailmer2, TRUE
	setmetatile 77, 15, METATILE_Lilycove_Wailmer3, TRUE
	setmetatile 77, 16, METATILE_Lilycove_Wailmer0_Alt, TRUE
	setmetatile 78, 16, METATILE_Lilycove_Wailmer1_Alt, TRUE
	setmetatile 77, 17, METATILE_Lilycove_Wailmer2, TRUE
	setmetatile 78, 17, METATILE_Lilycove_Wailmer3, TRUE
	return

LilycoveCity_EventScript_BerryGentleman::
	lock
	faceplayer
	dotimebasedevents
	goto_if_set FLAG_DAILY_LILYCOVE_RECEIVED_BERRY, LilycoveCity_EventScript_ReceivedBerry
	msgbox LilycoveCity_Text_BerrySuitsYou, MSGBOX_DEFAULT
	giverandomberry BERRY_ID_CHERI, BERRY_ID_SITRUS
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_LILYCOVE_RECEIVED_BERRY
	msgbox LilycoveCity_Text_BecauseYoureTrainer, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_ReceivedBerry::
	msgbox LilycoveCity_Text_PokeblocksSuitPokemon, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Man3::
	msgbox LilycoveCity_Text_ContestHallInTown, MSGBOX_NPC
	end

LilycoveCity_EventScript_Girl::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, LilycoveCity_EventScript_GirlAquaGone
	msgbox LilycoveCity_Text_StrangeCaveInCove, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_GirlAquaGone::
	msgbox LilycoveCity_Text_GoingToMoveDeleterForHMs, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_RichBoy::
	msgbox LilycoveCity_Text_ImFromKanto, MSGBOX_NPC
	end

LilycoveCity_EventScript_Sailor2::
	lock
	faceplayer
	goto_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, LilycoveCity_EventScript_Sailor2AquaGone
	msgbox LilycoveCity_Text_TeamAquaBeenTrainingWailmer, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Sailor2AquaGone::
	msgbox LilycoveCity_Text_SomeonePuntedTeamAquaOut, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Woman2::
	lock
	faceplayer
	goto_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, LilycoveCity_EventScript_Woman2AquaGone
	msgbox LilycoveCity_Text_SomeoneStoleMyPokemon, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Woman2AquaGone::
	msgbox LilycoveCity_Text_MissingPokemonCameBack, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Man2::
	msgbox LilycoveCity_Text_ImArtDealer, MSGBOX_NPC
	end

LilycoveCity_EventScript_ExpertM1::
	msgbox LilycoveCity_Text_SeaRemainsForeverYoung, MSGBOX_SIGN
	end

LilycoveCity_EventScript_ExpertF::
	msgbox LilycoveCity_Text_SixtyYearsAgoHusbandProposed, MSGBOX_SIGN
	end

LilycoveCity_EventScript_ExpertM2::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, LilycoveCity_EventScript_ExpertM2AquaGone
	msgbox LilycoveCity_Text_TeamAquaRenovatedCavern, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_ExpertM2AquaGone::
	msgbox LilycoveCity_Text_TeamAquaLotGoneForGood, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Sailor1::
	msgbox LilycoveCity_Text_HeardTowerCalledSkyPillar, MSGBOX_NPC
	end

LilycoveCity_EventScript_FatMan::
	msgbox LilycoveCity_Text_SawTallTowerOnRoute131, MSGBOX_NPC
	end

LilycoveCity_EventScript_Man1::
	lockall
	msgbox LilycoveCity_Text_JustArrivedAndSawRarePokemon, MSGBOX_NPC
	applymovement LOCALID_LILYCOVE_MAN_1, Common_Movement_FaceOriginalDirection
	end

LilycoveCity_EventScript_Woman1::
	lockall
	msgbox LilycoveCity_Text_HoneymoonVowToSeeRarePokemon, MSGBOX_NPC
	applymovement LOCALID_LILYCOVE_WOMAN_1, Common_Movement_FaceOriginalDirection
	end

LilycoveCity_EventScript_CitySign::
	msgbox LilycoveCity_Text_CitySign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_ContestHallSign::
	msgbox LilycoveCity_Text_ContestHallSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_MotelSign::
	msgbox LilycoveCity_Text_MotelSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_MuseumSign::
	lockall
	specialvar VAR_0x8004, CountPlayerMuseumPaintings
	switch VAR_0x8004
	case 0, LilycoveCity_EventScript_MuseumSignNoPaintings
	msgbox LilycoveCity_Text_MuseumSignPlayersExhibit, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_MuseumSignNoPaintings::
	msgbox LilycoveCity_Text_MuseumSign, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_HarborSign::
	lockall
	goto_if_set FLAG_SYS_GAME_CLEAR, LilycoveCity_EventScript_HarborSignFerryReady
	msgbox LilycoveCity_Text_HarborSignUnderConstruction, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_HarborSignFerryReady::
	msgbox LilycoveCity_Text_HarborSign, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_TrainerFanClubSign::
	msgbox LilycoveCity_Text_TrainerFanClubSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_DepartmentStoreSign::
	msgbox LilycoveCity_Text_DepartmentStoreSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_MoveDeletersHouseSign::
	msgbox LilycoveCity_Text_MoveDeletersHouseSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_WailmerTrainerGrunt::
	lockall
	goto_if_set FLAG_MET_WAILMER_TRAINER, LilycoveCity_EventScript_MetWailmerTrainer
	msgbox LilycoveCity_Text_WailmerLeapOutOfWater, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LilycoveCity_Text_GetLostMessingUpTraining, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	setflag FLAG_MET_WAILMER_TRAINER
	releaseall
	end

LilycoveCity_EventScript_MetWailmerTrainer::
	msgbox LilycoveCity_Text_WailmerLeapOutOfWater, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_AquaGrunt1::
	msgbox LilycoveCity_Text_MovedLootIntoHideoutToday, MSGBOX_NPC
	end

LilycoveCity_EventScript_AquaGrunt2::
	msgbox LilycoveCity_Text_ChanceToDoBigThings, MSGBOX_NPC
	end

LilycoveCity_EventScript_AquaGrunt3::
	msgbox LilycoveCity_Text_DontGoNearCaveInCove, MSGBOX_NPC
	end

LilycoveCity_EventScript_AquaGrunt4::
	msgbox LilycoveCity_Text_IfWorldBecomesOurs, MSGBOX_NPC
	end

LilycoveCity_EventScript_Rival::
	lock
	faceplayer
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, LilycoveCity_EventScript_May
	goto_if_eq VAR_RESULT, FEMALE, LilycoveCity_EventScript_Brendan
	end

LilycoveCity_EventScript_May::
	playbgm MUS_ENCOUNTER_MAY, TRUE
	call_if_set FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE, LilycoveCity_EventScript_MayAskToBattleAgain
	call_if_unset FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE, LilycoveCity_EventScript_MayAskToBattle
	goto_if_eq VAR_RESULT, NO, LilycoveCity_EventScript_DeclineMayBattle
	msgbox LilycoveCity_Text_MayWontBeBeaten, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, LilycoveCity_EventScript_BattleMayTreecko
	case 1, LilycoveCity_EventScript_BattleMayTorchic
	case 2, LilycoveCity_EventScript_BattleMayMudkip
	end

LilycoveCity_EventScript_MayAskToBattleAgain::
	msgbox LilycoveCity_Text_MayBattleMe, MSGBOX_YESNO
	return

LilycoveCity_EventScript_MayAskToBattle::
	msgbox LilycoveCity_Text_MayShoppingLetsBattle, MSGBOX_YESNO
	return

LilycoveCity_EventScript_DeclineMayBattle::
	setflag FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE
	msgbox LilycoveCity_Text_MayNotRaisingPokemon, MSGBOX_DEFAULT
	savebgm MUS_DUMMY
	fadedefaultbgm
	release
	end

LilycoveCity_EventScript_Brendan::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	call_if_set FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE, LilycoveCity_EventScript_BrendanAskToBattleAgain
	call_if_unset FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE, LilycoveCity_EventScript_BrendanAskToBattle
	goto_if_eq VAR_RESULT, NO, LilycoveCity_EventScript_DeclineBrendanBattle
	msgbox LilycoveCity_Text_BrendanWontBeBeaten, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, LilycoveCity_EventScript_BattleBrendanTreecko
	case 1, LilycoveCity_EventScript_BattleBrendanTorchic
	case 2, LilycoveCity_EventScript_BattleBrendanMudkip
	end

LilycoveCity_EventScript_BrendanAskToBattleAgain::
	msgbox LilycoveCity_Text_BrendanBattleMe, MSGBOX_YESNO
	return

LilycoveCity_EventScript_BrendanAskToBattle::
	msgbox LilycoveCity_Text_BrendanShoppingLetsBattle, MSGBOX_YESNO
	return

LilycoveCity_EventScript_DeclineBrendanBattle::
	setflag FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE
	msgbox LilycoveCity_Text_BrendanNoConfidence, MSGBOX_DEFAULT
	savebgm MUS_DUMMY
	fadedefaultbgm
	release
	end

LilycoveCity_EventScript_BattleMayTreecko::
	trainerbattle_no_intro TRAINER_MAY_LILYCOVE_TREECKO, LilycoveCity_Text_MayDefeat
	goto LilycoveCity_EventScript_DefeatedMay
	end

LilycoveCity_EventScript_BattleMayTorchic::
	trainerbattle_no_intro TRAINER_MAY_LILYCOVE_TORCHIC, LilycoveCity_Text_MayDefeat
	goto LilycoveCity_EventScript_DefeatedMay
	end

LilycoveCity_EventScript_BattleMayMudkip::
	trainerbattle_no_intro TRAINER_MAY_LILYCOVE_MUDKIP, LilycoveCity_Text_MayDefeat
	goto LilycoveCity_EventScript_DefeatedMay
	end

LilycoveCity_EventScript_BattleBrendanTreecko::
	trainerbattle_no_intro TRAINER_BRENDAN_LILYCOVE_TREECKO, LilycoveCity_Text_BrendanDefeat
	goto LilycoveCity_EventScript_DefeatedBrendan
	end

LilycoveCity_EventScript_BattleBrendanTorchic::
	trainerbattle_no_intro TRAINER_BRENDAN_LILYCOVE_TORCHIC, LilycoveCity_Text_BrendanDefeat
	goto LilycoveCity_EventScript_DefeatedBrendan
	end

LilycoveCity_EventScript_BattleBrendanMudkip::
	trainerbattle_no_intro TRAINER_BRENDAN_LILYCOVE_MUDKIP, LilycoveCity_Text_BrendanDefeat
	goto LilycoveCity_EventScript_DefeatedBrendan
	end

LilycoveCity_EventScript_DefeatedMay::
	msgbox LilycoveCity_Text_MayGoingBackToLittleroot, MSGBOX_DEFAULT
	setvar VAR_RESULT, FALSE
	call_if_set FLAG_BADGE06_GET, LilycoveCity_EventScript_CheckFinalBadge
	call_if_eq VAR_RESULT, FALSE, LilycoveCity_EventScript_MayCollectBadges
	call_if_eq VAR_RESULT, TRUE, LilycoveCity_EventScript_MayPokemonLeague
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_BEDROOM
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_2F_PICHU_DOLL
	goto LilycoveCity_EventScript_RivalFlyAway
	end

LilycoveCity_EventScript_CheckFinalBadge::
	goto_if_set FLAG_BADGE08_GET, LilycoveCity_EventScript_HasFinalBadge
	return

LilycoveCity_EventScript_HasFinalBadge::
	setvar VAR_RESULT, TRUE
	return

LilycoveCity_EventScript_MayCollectBadges::
	msgbox LilycoveCity_Text_MayYouGoingToCollectBadges, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_MayPokemonLeague::
	goto_if_set FLAG_SYS_GAME_CLEAR, LilycoveCity_EventScript_MayBattleFrontier
	msgbox LilycoveCity_Text_MayYouGoingToPokemonLeague, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_MayBattleFrontier::
	msgbox LilycoveCity_Text_MayYouGoingToBattleFrontier, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_DefeatedBrendan::
	msgbox LilycoveCity_Text_BrendanGoingBackToLittleroot, MSGBOX_DEFAULT
	setvar VAR_RESULT, FALSE
	call_if_set FLAG_BADGE06_GET, LilycoveCity_EventScript_CheckFinalBadge
	call_if_eq VAR_RESULT, FALSE, LilycoveCity_EventScript_BrendanCollectBadges
	call_if_eq VAR_RESULT, TRUE, LilycoveCity_EventScript_BrendanPokemonLeague
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_SWABLU_DOLL
	goto LilycoveCity_EventScript_RivalFlyAway
	end

LilycoveCity_EventScript_BrendanCollectBadges::
	msgbox LilycoveCity_Text_BrendanYouGoingToCollectBadges, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_BrendanPokemonLeague::
	goto_if_set FLAG_SYS_GAME_CLEAR, LilycoveCity_EventScript_BrendanBattleFrontier
	msgbox LilycoveCity_Text_BrendanYouGoingToPokemonLeague, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_BrendanBattleFrontier::
	msgbox LilycoveCity_Text_BrendanYouGoingToBattleFrontier, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_RivalFlyAway::
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 50
	setfieldeffectargument 0, 1
	dofieldeffect FLDEFF_NPCFLY_OUT
	delay 15
	removeobject VAR_LAST_TALKED
	waitfieldeffect FLDEFF_NPCFLY_OUT
	savebgm MUS_DUMMY
	fadedefaultbgm
	setflag FLAG_MET_RIVAL_LILYCOVE
	release
	end

LilycoveCity_EventScript_SchoolKidM::
	lock
	faceplayer
	msgbox LilycoveCity_Text_DoYouKnowAboutBerryBlender, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, LilycoveCity_EventScript_KnowAboutBerryBlender
	call_if_eq VAR_RESULT, NO, LilycoveCity_EventScript_DontKnowAboutBerryBlender
	release
	end

LilycoveCity_EventScript_KnowAboutBerryBlender::
	msgbox LilycoveCity_Text_FasterSpinBetterPokeblocks, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_DontKnowAboutBerryBlender::
	msgbox LilycoveCity_Text_ExplainBerryBlender, MSGBOX_DEFAULT
	return

LilycoveCity_Text_MayShoppingLetsBattle:
	.string "ハルカ『あら!?\n{PLAYER}{KUN}も お買い物?\pあたし ぬいぐるみとか ポスター\nいっぱい 買っちゃった!\pもちろん ポケモン いっぱい 捕まえたし\nちゃんと 育てて いるんだから!\pあたし としては {PLAYER}{KUN}が\nポケモン 育ててるか 心配 だな\p勝負 してあげるから\n{PLAYER}{KUN}の ポケモン 見せてよ!"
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

LilycoveCity_Text_MayNotRaisingPokemon:
	.string "ハルカ『えー なんで?\n{PLAYER}{KUN} ポケモン 育ててないの?\pそれじゃあ トレーナーとして\nまだまだ ね!"
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_MayBattleMe:
	.string "ハルカ『勝負 してあげるから\n{PLAYER}{KUN}の ポケモン 見せてよ!"
	.string "$"

LilycoveCity_Text_MayWontBeBeaten:
	.string "ハルカ『あたしの 育てた ポケモンが\n{PLAYER}{KUN}の ポケモンに\l負けるわけ ないんだから!"
	.string "$"

LilycoveCity_Text_MayDefeat:
	.string "…… …… ……\p103番 道路で\n{PLAYER}{KUN}と 勝負 したこと\l思い出しちゃった!\pあの 勝負が あったから\n{PLAYER}{KUN} ここまで\l強く なったんだね!"
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_MayGoingBackToLittleroot:
	.string "ハルカ『あたし そろそろ\nミシロタウンに 帰る つもりなの\pいろいろ ポケモン 捕まえて\n図鑑も 結構 できてきたから\lお父さんに 見せるんだ!"
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_MayYouGoingToCollectBadges:
	.string "{PLAYER}{KUN}は どうするの?\pあちこちの ジムバッジを 集めて\nポケモンリーグ 挑戦 するの?\pじゃあ あたし {PLAYER}{KUN}が\nバッジを 集めている 間に\lポケモン図鑑を 完成 させちゃお!\pじゃね!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_MayYouGoingToPokemonLeague:
	.string "{PLAYER}{KUN}は どうするの?\pポケモンリーグ 挑戦 するの?\pそれとも ポケモン図鑑\l完成 させるの?\pポケモン勝負 じゃ 負けちゃったけど\n図鑑は あたしの ほうが\l先に 完成 させるんだから!\pじゃね!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_MayYouGoingToBattleFrontier:
	.string "{PLAYER}{KUN}は どうするの?\pバトルフロンティアに 挑戦 する?\nそれとも 図鑑を 完成 させる?\pポケモン勝負 じゃ 負けちゃったけど\n図鑑は あたしの ほうが\l先に 完成 させるんだから!\pじゃね!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_BrendanShoppingLetsBattle:
	.string "ユウキ『なんだ {PLAYER}か\pオレ 父さんに 頼まれた\n買い物を してたんだ\l別に ぬいぐるみ なんか 買ってないよ\pそれよりも 久しぶりに 会ったんだ\pどっちが 上手く\nポケモン 育てているか\l勝負 してやろうか?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_BrendanNoConfidence:
	.string "ユウキ『なんだよ\n自信が ないのかよ"
	.string "$"

LilycoveCity_Text_BrendanBattleMe:
	.string "ユウキ『どっちが 上手く\nポケモン 育てているか\l勝負 してやろうか?"
	.string "$"

LilycoveCity_Text_BrendanWontBeBeaten:
	.string "ユウキ『まあ オレが\n{PLAYER}に 負けるわけ ないんだけど"
	.string "$"

LilycoveCity_Text_BrendanDefeat:
	.string "ふうん……\nかなり 育ててるんだな\pちょっと 悔しいな\nトレーナーとしては オレの ほうが\lセンパイ だったのに……"
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_BrendanGoingBackToLittleroot:
	.string "ユウキ『オレ……\nミシロタウンに 戻るつもり なんだ\p父さんの 手伝いで 作っている\nポケモン図鑑も 結構 できてきたし\l一度 父さんに 見せておかないと"
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_BrendanYouGoingToCollectBadges:
	.string "{PLAYER}は どうする?\pやっぱり 全部の ジムバッジ 集めて\nポケモンリーグ 挑戦 するのか?\pオレも そうしようかな\pまあ いいや\nとにかく 頑張れよ!"
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_BrendanYouGoingToPokemonLeague:
	.string "{PLAYER}は どうする?\pそんなに 強いんだから\nポケモンリーグに 挑戦 するのか?\pオレだって もうちょっと\nポケモン 育てれば {PLAYER}よりも\l強くなれる はずだからな\pまあ いいや\nとにかく 頑張れよ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_BrendanYouGoingToBattleFrontier:
	.string "{PLAYER}は どうする?\pバトルフロンティアに 挑戦 する?\nそれとも 図鑑を 完成 させる?\pそんなに 強いんだから\nバトルフロンティアに 挑戦 するか?\pオレだって もうちょっと\nポケモン 育てれば {PLAYER}よりも\l強くなれる はずだからな\lバトルフロンティアに 行ってみようかな?\pまあ いいや\nとにかく 頑張れよ!"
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

LilycoveCity_Text_MovedLootIntoHideoutToday:
	.string "ふふふ……\p今日も 奪った ブツを\nアジトに 運び込んだぞ……\pなっ なんだ おまえ!\nいっ 今のは 独り言 だぞ!"
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_ChanceToDoBigThings:
	.string "リーダーが 何 考えてるのか\n下っ端の オレには わからんが\pアクア団に いると\nすごいこと できそうだぜ!\pなっ なんだ おまえ!\nいっ 今のは 独り言 だぞ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_DontGoNearCaveInCove:
	.string "おい おまえ!\p入江に ある\n洞窟には 近づくなよ!\pなぜって? 理由は どうでも いいんだ!\n大人の 言うこと 聞けよな!!"
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_IfWorldBecomesOurs:
	.string "この 広い 世界 すべてが\nおれら アクア団の ものに なったら\lポケモンも 幸せに なれるはずだ!"
	.string ""
	.string "$"

LilycoveCity_Text_WailmerLeapOutOfWater:
	.string "それっ! ホエルコ!\nそこで 水面から ジャンプするのだ!"
	.string "$"

LilycoveCity_Text_GetLostMessingUpTraining:
	.string "……ん? なんだ おまえは?\pトレーニングの 邪魔に なるから\nあっちに 行っててくれ!"
	.string ""
	.string "$"

LilycoveCity_Text_ContestHallInTown:
	.string "この 町に ポケモンコンテストの\n会場が あるんだな!\pということは よく 育った ポケモンが\nいっぱい 集まって いるんだな!\pわしの ハートは わくわく なんだな!"
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_StrangeCaveInCove:
	.string "町の はずれの いりえに\nおかしな どうくつが あるの 見た?"
	.string "$"

LilycoveCity_Text_GoingToMoveDeleterForHMs:
	.string "あたしの ポケモン\nコンテストの ために 新しい 技を\l覚えさせる つもりなの!\pだからね 技忘れ じいさんに 頼んで\nひでん技を 忘れさせて もらうのよ!"
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_ImFromKanto:
	.string "ぼくは カントーから 来ました!\pホウエン 地方は 水と 緑に\nあふれた 美しい ところ ですね!\p……ん? ということは?\pこの 土地 だけに せいそくする\nめずらしい ポケモンが いるのかも?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_TeamAquaBeenTrainingWailmer:
	.string "アクア団の 連中が\n入江で ホエルコを\lトレーニング してるんだよ!\pおいらたち 船乗り\nこのままじゃ 海に 出られないよ!"
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_SomeonePuntedTeamAquaOut:
	.string "あんた 知ってるかい?\p誰かが アクア団を\n蹴散らしてくれた らしいんだ!\pおかげで ホエルコ いなくなって\n海に 出られるように なったよ!"
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_SomeoneStoleMyPokemon:
	.string "海辺の 宿で 波の 音を\n聞きながら のんびり お昼寝\l……を していたら\pわたしの ポケモン 取られちゃった!\p犯人は 誰ー!?\nアクア団? アクア団 なのー!?"
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_MissingPokemonCameBack:
	.string "いなくなってた わたしの ポケモン\nいつのまにか 帰ってきたの!"
	.string "$"

LilycoveCity_Text_ImArtDealer:
	.string "わたしは 画商 です!\pいや そういう 名前 なのではなく\n価値のある 絵を 買ったり 売ったりする\l職業の 名前 なんです!\pこの町の 美術館に 素晴らしい\n名画 が あると 聞いたの ですが……"
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_SeaRemainsForeverYoung:
	.string "わしらが しわくちゃに なっても\nこの海は いつまでも 若々しく\l命の 輝きに あふれとる\pふほほ ふほほほほ……"
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_SixtyYearsAgoHusbandProposed:
	.string "60年前 ここで おじいしゃんが\nわしに プロポーズ してくれた ときから\lこの海は 美しいまま ですのじゃ\pむふふ むふふふふ……"
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_TeamAquaRenovatedCavern:
	.string "この 入江の ところに おかしな\n洞窟の 入り口が ある じゃろう?\p以前は 天然の 洞窟 だったが\nアクア団 とかいう 連中が\l改造して あんなふうに したんじゃ!\p「自然を 愛する アクア団!」\n……と 言っておるが\p言うことと やることが 違っとる!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_TeamAquaLotGoneForGood:
	.string "入江に あった 洞窟……\nいつのまにやら カラッポに なっておる\pアクア団の 連中\nどこかへ 行って しまったらしい のう"
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_CitySign:
	.string "ここは ミナモ シティ\n陸地の 最果て 海の 始まり"
	.string ""
	.string "$"

LilycoveCity_Text_ContestHallSign:
	.string "ポケモンコンテスト ミナモシティ 会場\nハイパーランク 開催中!"
	.string "$"

LilycoveCity_Text_MotelSign:
	.string "「民宿 モナミ」\nミナモのモナミ と 覚えて ください"
	.string ""
	.string "$"

LilycoveCity_Text_MuseumSign:
	.string "「ミナモ 美術館」\nポケモン 名画展 開催 中!"
	.string ""
	.string "$"

LilycoveCity_Text_MuseumSignPlayersExhibit:
	.string "「ミナモ 美術館」\p{PLAYER}の ポケモン コレクション\n開催 中!"
	.string ""
	.string "$"

LilycoveCity_Text_HarborSignUnderConstruction:
	.string "「ミナモ シティ 船乗り場」\p連絡船 タイドリップ号 は\nカイナシティにて 建造 中!\pもう しばらく お待ちください!"
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_HarborSign:
	.string "「ミナモ シティ 船乗り場」\p連絡船 タイドリップ号で\n船の 旅を お楽しみ ください!"
	.string ""
	.string "$"

LilycoveCity_Text_TrainerFanClubSign:
	.string "「ポケモン トレーナー ファンクラブ」\p看板に 色んな トレーナーの\n名前が 落書き されている……"
	.string ""
	.string "$"

LilycoveCity_Text_DepartmentStoreSign:
	.string "「ミナモ デパート」\pグッズ いっぱい! ドキドキ いっぱい!\n何かが 見つかる すてきな ところ"
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_MoveDeletersHouseSign:
	.string "「技忘れ 爺さんの 家」\nポケモンの 技 忘れさせます"
	.string "$"

LilycoveCity_Text_DoYouKnowAboutBerryBlender:
	.string "きのみブレンダー っていう\nマシンを 知ってるかい?"
	.string "$"

LilycoveCity_Text_FasterSpinBetterPokeblocks:
	.string "みんなで 高速で 回し まくるんだ\pすっげー 早いと\nすっげー いいポロックが できるらしいぜ!"
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_ExplainBerryBlender:
	.string "ポロックっていう おかしが できるんだぜ\pいいポロックを 作ると ポケモンの\nコンディションも ぐーんと アップさ!"
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_HeardTowerCalledSkyPillar:
	.string "あのな どこかの 水道に\n空の柱 とかいう 塔が\l立ってる らしいぜ"
	.string ""
	.string "$"

LilycoveCity_Text_SawTallTowerOnRoute131:
	.string "オレな 131番 水道の あたりで\n高ーい 塔を 見たんだけど\lもしかして それって……?"
	.string ""
	.string "$"

LilycoveCity_Text_JustArrivedAndSawRarePokemon:
	.string "僕ら 新婚 旅行で\nこの町に 来たばかり なんだけど\pドラゴンタイプの ポケモンが\n空を 飛んで 行くのを 見たんだよ!\pホウエン 地方には\nあんな かっこいい ポケモンが\l生息 してるのかい?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

LilycoveCity_Text_HoneymoonVowToSeeRarePokemon:
	.string "わたしたちの 新婚 旅行は\n各地の 珍しい ポケモンを\lできるだけ たくさん 見ること なんです\pこの 町に 到着 したら\nいきなり 珍しい ポケモンが 見られて\lとても ハッピー だわ!"
	.string ""
	.string ""
	.string ""
	.string "$"
