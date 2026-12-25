MauvilleCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MauvilleCity_OnTransition
	.byte 0

MauvilleCity_OnTransition:
	setflag FLAG_VISITED_MAUVILLE_CITY
	clearflag FLAG_FORCE_MIRAGE_TOWER_VISIBLE
	clearflag FLAG_HIDE_SLATEPORT_MUSEUM_POPULATION
	setflag FLAG_SYS_TV_START
	clearflag FLAG_MAUVILLE_GYM_BARRIERS_STATE
	setvar VAR_MAUVILLE_GYM_STATE, 0
	call_if_set FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON, MauvilleCity_EventScript_MoveWattsonBackToGym
	call_if_set FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON, MauvilleCity_EventScript_CheckWattsonZRescue
	end

MauvilleCity_EventScript_CheckWattsonZRescue::
	goto_if_unset FLAG_RECEIVED_ELECTRIUM_Z, MauvilleCity_EventScript_WattsonStayInCity
	goto_if_set FLAG_RECEIVED_ALORAICHIUM_Z, MauvilleCity_EventScript_WattsonZRescueReturn
	setvar VAR_0x8004, SPECIES_RAICHU_ALOLA
	special DoesPlayerPartyContainSpecies
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_EventScript_WattsonZRescueReturn
MauvilleCity_EventScript_WattsonStayInCity::
	clearflag FLAG_HIDE_MAUVILLE_CITY_WATTSON
	setflag FLAG_HIDE_MAUVILLE_GYM_WATTSON
MauvilleCity_EventScript_WattsonZRescueReturn::
	return

MauvilleCity_EventScript_MoveWattsonBackToGym::
	clearflag FLAG_HIDE_MAUVILLE_GYM_WATTSON
	setflag FLAG_HIDE_MAUVILLE_CITY_WATTSON
	setflag FLAG_WATTSON_REMATCH_AVAILABLE
	return

MauvilleCity_EventScript_Boy::
	msgbox MauvilleCity_Text_NurseHurtMonBackToHealth, MSGBOX_NPC
	end

MauvilleCity_EventScript_Maniac::
	msgbox MauvilleCity_Text_AllSortsOfPeopleComeThrough, MSGBOX_NPC
	end

MauvilleCity_EventScript_Woman::
	msgbox MauvilleCity_Text_RydelVeryGenerous, MSGBOX_NPC
	end

MauvilleCity_EventScript_RichBoy::
	msgbox MauvilleCity_Text_PokemonCanJumpYouOnBike, MSGBOX_NPC
	end

MauvilleCity_EventScript_CitySign::
	msgbox MauvilleCity_Text_CitySign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_GymSign::
	msgbox MauvilleCity_Text_GymSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_BikeShopSign::
	msgbox MauvilleCity_Text_BikeShopSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_GameCornerSign::
	msgbox MauvilleCity_Text_GameCornerSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_SchoolKidM::
	lock
	faceplayer
	goto_if_set FLAG_TV_EXPLAINED, MauvilleCity_EventScript_TVExplained
	msgbox MauvilleCity_Text_ExplainTV, MSGBOX_DEFAULT
	setflag FLAG_TV_EXPLAINED
	release
	end

MauvilleCity_EventScript_TVExplained::
	msgbox MauvilleCity_Text_BeenCheckingOutTV, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_WallysUncle::
	lock
	faceplayer
	goto_if_set FLAG_DECLINED_WALLY_BATTLE_MAUVILLE, MauvilleCity_EventScript_UncleAskPlayerToBattleWally
	msgbox MauvilleCity_Text_UncleHesTooPeppy, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MauvilleCity_EventScript_UncleAskPlayerToBattleWally::
	msgbox MauvilleCity_Text_UncleCanYouBattleWally, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MauvilleCity_EventScript_Wally::
	lockall
	goto_if_set FLAG_DECLINED_WALLY_BATTLE_MAUVILLE, MauvilleCity_EventScript_WallyRequestBattleAgain
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_WallyWantToChallengeGym, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_UncleYourePushingIt, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_WallyWeCanBeatAnyone, MSGBOX_DEFAULT
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_Delay48
	waitmovement 0
	msgbox MauvilleCity_Text_WallyWillYouBattleMe, MSGBOX_YESNO
	goto MauvilleCity_EventScript_BattleWallyPrompt
	end

MauvilleCity_EventScript_BattleWallyPrompt::
	call_if_eq VAR_RESULT, YES, MauvilleCity_EventScript_BattleWally
	goto_if_eq VAR_RESULT, NO, MauvilleCity_EventScript_DeclineWallyBattle
	closemessage
	switch VAR_FACING
	case DIR_NORTH, MauvilleCity_EventScript_WallyAndUncleExitNorth
	case DIR_EAST, MauvilleCity_EventScript_WallyAndUncleExitEast
	end

MauvilleCity_EventScript_WallyAndUncleExitNorth::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitNorth1
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitNorth1
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitNorth1
	waitmovement 0
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerFaceUncleNorth
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleApproachPlayerNorth
	waitmovement 0
	msgbox MauvilleCity_Text_UncleVisitUsSometime, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitNorth2
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitNorth2
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitNorth2
	waitmovement 0
	goto MauvilleCity_EventScript_DefeatedWally
	end

MauvilleCity_EventScript_WallyAndUncleExitEast::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitEast1
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitEast1
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitEast1
	waitmovement 0
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleApproachPlayerEast
	waitmovement 0
	msgbox MauvilleCity_Text_UncleVisitUsSometime, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitEast2
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitEast2
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitEast2
	waitmovement 0
	goto MauvilleCity_EventScript_DefeatedWally
	end

MauvilleCity_EventScript_DefeatedWally::
	removeobject LOCALID_MAUVILLE_WALLY
	removeobject LOCALID_MAUVILLE_WALLYS_UNCLE
	clearflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLY
	clearflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLYS_UNCLE
	setflag FLAG_DEFEATED_WALLY_MAUVILLE
	setvar VAR_WALLY_CALL_STEP_COUNTER, 0
	setflag FLAG_ENABLE_FIRST_WALLY_POKENAV_CALL
	call_if_eq VAR_FACING, DIR_NORTH, MauvilleCity_EventScript_ScottApproachPlayerNorth
	call_if_eq VAR_FACING, DIR_EAST, MauvilleCity_EventScript_ScottApproachPlayerEast
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox MauvilleCity_Text_ScottYouDidntHoldBack, MSGBOX_DEFAULT
	closemessage
	addvar VAR_SCOTT_STATE, 1
	call_if_eq VAR_FACING, DIR_NORTH, MauvilleCity_EventScript_ScottExitNorth
	call_if_eq VAR_FACING, DIR_EAST, MauvilleCity_EventScript_ScottExitEast
	removeobject LOCALID_MAUVILLE_SCOTT
	releaseall
	end

MauvilleCity_EventScript_ScottApproachPlayerNorth::
	addobject LOCALID_MAUVILLE_SCOTT
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottApproachPlayerNorth
	waitmovement 0
	return

MauvilleCity_EventScript_ScottApproachPlayerEast::
	setobjectxyperm LOCALID_MAUVILLE_SCOTT, 12, 13
	addobject LOCALID_MAUVILLE_SCOTT
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottApproachPlayerEast
	waitmovement 0
	return

MauvilleCity_EventScript_ScottExitNorth::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchScottExitNorth
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottExitNorth
	waitmovement 0
	return

MauvilleCity_EventScript_ScottExitEast::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchScottExitEast
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottExitEast
	waitmovement 0
	return

MauvilleCity_EventScript_BattleWally::
	msgbox MauvilleCity_Text_WallyHereICome, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLY_MAUVILLE, MauvilleCity_Text_WallyDefeat
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_WallyIllGoBackToVerdanturf, MSGBOX_DEFAULT
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MauvilleCity_Text_ThankYouNotEnoughToBattle, MSGBOX_DEFAULT
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_UncleNoNeedToBeDown, MSGBOX_DEFAULT
	return

MauvilleCity_EventScript_DeclineWallyBattle::
	setflag FLAG_DECLINED_WALLY_BATTLE_MAUVILLE
	msgbox MauvilleCity_Text_WallyMyUncleWontKnowImStrong, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_WallyRequestBattleAgain::
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MauvilleCity_Text_WallyPleaseBattleMe, MSGBOX_YESNO
	goto MauvilleCity_EventScript_BattleWallyPrompt
	end

MauvilleCity_Movement_WallyExitNorth1:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	step_end

MauvilleCity_Movement_WallyExitEast1:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_WallyExitNorth2:
	delay_16
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	delay_8
	step_end

MauvilleCity_Movement_WallyExitEast2:
	delay_16
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	delay_8
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitNorth2:
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitEast2:
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchScottExitNorth:
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchScottExitEast:
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitEast1:
	delay_16
	walk_in_place_faster_down
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitNorth1:
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_WallysUncleExitNorth1:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

MauvilleCity_Movement_WallysUncleExitEast1:
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_PlayerFaceUncleNorth:
	delay_16
	delay_8
	delay_4
	walk_in_place_faster_down
	step_end

MauvilleCity_Movement_WallysUncleApproachPlayerNorth:
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

MauvilleCity_Movement_WallysUncleApproachPlayerEast:
	walk_right
	walk_up
	step_end

MauvilleCity_Movement_WallysUncleExitNorth2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_WallysUncleExitEast2:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_ScottApproachPlayerNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

MauvilleCity_Movement_ScottApproachPlayerEast:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

MauvilleCity_Movement_ScottExitNorth:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_ScottExitEast:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_EventScript_Wattson::
	lock
	faceplayer
	setvar VAR_TEMP_9, 0
	goto_if_unset FLAG_BADGE03_GET, MauvilleCity_EventScript_WattsonOriginal
	goto_if_unset FLAG_RECEIVED_ELECTRIUM_Z, MauvilleCity_EventScript_GiveElectriumZ
	goto_if_unset FLAG_RECEIVED_ALORAICHIUM_Z, MauvilleCity_EventScript_CheckAloraichiumZ
	goto MauvilleCity_EventScript_WattsonOriginal

MauvilleCity_EventScript_WattsonOriginal::
	goto_if_set FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON, MauvilleCity_EventScript_ReceivedThunderbolt
	goto_if_eq VAR_NEW_MAUVILLE_STATE, 2, MauvilleCity_EventScript_CompletedNewMauville
	goto_if_set FLAG_GOT_BASEMENT_KEY_FROM_WATTSON, MauvilleCity_EventScript_BegunNewMauville
	msgbox MauvilleCity_Text_WattsonNeedFavorTakeKey, MSGBOX_DEFAULT
	giveitem ITEM_BASEMENT_KEY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_BASEMENT_KEY_FROM_WATTSON
	msgbox MauvilleCity_Text_WattsonWontBeChallenge, MSGBOX_DEFAULT
	goto MauvilleCity_EventScript_WattsonOriginalEnd

MauvilleCity_EventScript_BegunNewMauville::
	msgbox MauvilleCity_Text_WattsonWontBeChallenge, MSGBOX_DEFAULT
	goto MauvilleCity_EventScript_WattsonOriginalEnd

MauvilleCity_EventScript_CompletedNewMauville::
	msgbox MauvilleCity_Text_WattsonThanksTakeTM, MSGBOX_DEFAULT
	giveitem ITEM_TM_THUNDERBOLT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON
	msgbox MauvilleCity_Text_WattsonYoungTakeCharge, MSGBOX_DEFAULT
	goto MauvilleCity_EventScript_WattsonOriginalEnd

MauvilleCity_EventScript_ReceivedThunderbolt::
	msgbox MauvilleCity_Text_WattsonYoungTakeCharge, MSGBOX_DEFAULT
	goto MauvilleCity_EventScript_WattsonOriginalEnd

@ Entered from CheckAloraichiumZ when the player has no Alolan Raichu:
@ run the normal Wattson conversation, then append the Aloraichium Z hint.
MauvilleCity_EventScript_WattsonOriginalHint::
	setvar VAR_TEMP_9, 1
	goto MauvilleCity_EventScript_WattsonOriginal

MauvilleCity_EventScript_WattsonOriginalEnd::
	goto_if_ne VAR_TEMP_9, 1, MauvilleCity_EventScript_WattsonRelease
	setvar VAR_TEMP_9, 0
	msgbox MauvilleCity_Text_WattsonAlolaHint, MSGBOX_DEFAULT
MauvilleCity_EventScript_WattsonRelease::
	release
	end

MauvilleCity_EventScript_RegisterWallyCall::
	lockall
	pokenavcall MauvilleCity_Text_WallyPokenavCall
	waitmessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox MauvilleCity_Text_RegisteredWally, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_WALLY_MATCH_CALL
	clearflag FLAG_ENABLE_FIRST_WALLY_POKENAV_CALL
	releaseall
	end

MauvilleCity_Text_UncleHesTooPeppy:
	.string "おじさん『この子は ポケモンの おかげで\n元気に なれたような もんだけど\lちょっと 元気に なりすぎ なんだ……"
	.string ""
	.string "$"

MauvilleCity_Text_WallyWantToChallengeGym:
	.string "ミツル『おじさん お願い だから!\p自分が どれくらい 強くなったか\nこのジムで 試して みたいんだ!\pね ね いいでしょう!?"
	.string ""
	.string ""
	.string "$"

MauvilleCity_Text_UncleYourePushingIt:
	.string "おじさん『まあまあ ミツルくん!\pたしかに ポケモンと 一緒に\n暮らすように なってから\l君は ずいぶん 元気に なった!\pだからって いきなり ポケモンジムに\n挑戦 なんて 無理 してないかい?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_Text_WallyWeCanBeatAnyone:
	.string "ミツル『無理 なんか してません\p僕と ラルトスが 力を 合わせれば\n誰にだって 勝てる はずです!"
	.string ""
	.string "$"

MauvilleCity_Text_WallyWillYouBattleMe:
	.string "ミツル『あっ! {PLAYER}さん!\p僕 あれから 強くなったんだ!\pそれを {PLAYER}さんにも\nおじさんにも 分かって もらいたいんです!\p{PLAYER}さん お願いです!\n僕と 勝負 してください"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_Text_WallyMyUncleWontKnowImStrong:
	.string "ミツル『{PLAYER}さんが\n僕と 勝負 してくれないと……\pおじさんに 僕が 強くなったこと\n分かって もらえないよ……"
	.string ""
	.string ""
	.string "$"

MauvilleCity_Text_UncleCanYouBattleWally:
	.string "おじさん『{PLAYER}{KUN}とやら\n悪いけど ミツルくんと\l勝負 してあげて くれないかな?\pこのままだと 何を 言っても\n聞いて もらえそうに ないよ"
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_Text_WallyPleaseBattleMe:
	.string "ミツル『{PLAYER}さん お願いです!\n僕と 勝負 してください"
	.string "$"

MauvilleCity_Text_WallyHereICome:
	.string "ミツル『ありがとう {PLAYER}さん\pそれでは…… 行きますね!"
	.string "$"

MauvilleCity_Text_WallyDefeat:
	.string "ミツル『…… …… …… ……\p…… …… …… ……\p僕の 負け です……"
	.string ""
	.string "$"

MauvilleCity_Text_WallyIllGoBackToVerdanturf:
	.string "ミツル『おじさん……\n僕 シダケに 戻ります"
	.string "$"

MauvilleCity_Text_ThankYouNotEnoughToBattle:
	.string "{PLAYER}さん ありがとう\nやっぱり トレーナーって すごいんですね\pただ ポケモンを 持っていて\n戦わせる だけじゃ 本当の 意味で\lトレーナーには なれないんだ……"
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_Text_UncleNoNeedToBeDown:
	.string "おじさん『ミツルくん\nそんなに しょげることは ないよ\pこれから もっともっと\n強くなれば いいじゃないか!\pさあ 家に 帰ろう\nみんな 待ってるよ"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_Text_UncleVisitUsSometime:
	.string "おじさん『なるほど ミツルくんが\nポケモンを 捕まえるのを\l見守って くれたのは {PLAYER}{KUN}!\l君 だったんだね\pよかったら シダケにも\n遊びに 来てくれないか?\lミツルくん きっと 喜ぶから"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"


MauvilleCity_Text_WallyPokenavCall:
	.string "{JPN}…… …… ……\n…… …… …… ピッ!\pミツル『あっ {PLAYER}さん!\nあのね おじさんが 僕のために\lポケナビを 手に入れて くれたんです!\pこれで いつでも {PLAYER}さんと\n連絡が 取れますね!\p…… …… ……\n…… …… …… ツー"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_Text_RegisteredWally:
	.string "ミツルを\nポケナビに 登録 した!"
	.string "$"

MauvilleCity_Text_ScottYouDidntHoldBack:
	.string "エニシダ『へへ……\n今の 勝負 見ていたよ!\p君は あの ミツルくん とかいう\n少年と 友達 なんだろう?\pそれなのに 手加減 せずに 戦い\n見事に うち負かした……\pうん! それでこそ 本当の\nポケモン 勝負 と いうものだ!\pわたしは そういう トレーナーが\n大好きだなー!\p…… …… ……\nこれからも 応援 しているよ!"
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

MauvilleCity_Text_WattsonNeedFavorTakeKey:
	.string "テッセン『おお {PLAYER}{KUN}\n元気そうに しておるのう\lわっはははは! いいこと じゃよ!\pよしっ! 決めた!\n{PLAYER}{KUN}に お願いを するぞい!\p実は この キンセツには\nニューキンセツ という 地下都市が ある\pで {PLAYER}{KUN} には\nそこの 発電装置の スイッチを\l切ってきて ほしいんじゃよ!\p最近 発電装置が\n暴走気味で 何かと 危ないからのう\pほら これが ニューキンセツの\n扉を 開ける カギじゃ!"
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
	.string ""
	.string ""
	.string "$"

MauvilleCity_Text_WattsonWontBeChallenge:
	.string "テッセン『なーに\nおまえさんなら 大丈夫 じゃ\pちなみに ニューキンセツの 入り口は\n110番道路で なみのりを して\lすぐの ところに あるからのう\pでは よろしく 頼んだぞ!\nわっはははは!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_Text_WattsonThanksTakeTM:
	.string "テッセン『わっはははは!\pさすがは {PLAYER}{KUN}! おまえさんに\n頼んで 正解 じゃったよ!\pこれは お礼じゃ\n10まんボルトの わざマシン\l遠慮せずに 持っていくが いいぞ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_Text_WattsonYoungTakeCharge:
	.string "テッセン『わっはははは!\p若者の 頼もしい 姿を 見るのは\n喜ばしい こと じゃな!"
	.string ""
	.string "$"

MauvilleCity_Text_NurseHurtMonBackToHealth:
	.string "ポケモン勝負を するのも いいけど\pもしも じぶんの ポケモンが\nたたかいで 傷ついたり したなら\lやさしく いたわって あげなきゃね!"
	.string ""
	.string ""
	.string "$"

MauvilleCity_Text_AllSortsOfPeopleComeThrough:
	.string "この 町は 東西南北 に\n道が 通じて いるから\lいろんな 人が やってきます!"
	.string ""
	.string "$"

MauvilleCity_Text_RydelVeryGenerous:
	.string "あなた サイクルショップ には\nもう 行ってみた?\pあそこの ご主人の カゼノさんは\nすごく 気前が いいのよね!"
	.string ""
	.string ""
	.string "$"

MauvilleCity_Text_PokemonCanJumpYouOnBike:
	.string "じてんしゃに 乗っていても\n野生の ポケモンは 飛び出してくるよ!"
	.string "$"

MauvilleCity_Text_CitySign:
	.string "ここは キンセツ シティ\n明るく 輝く 楽しい 町"
	.string "$"

MauvilleCity_Text_GymSign:
	.string "キンセツ シティ ポケモンジム\nリーダー テッセン\lあっかるい 電撃 オヤジ!"
	.string ""
	.string "$"

MauvilleCity_Text_BikeShopSign:
	.string "砂利道 走れば 心も 弾む!\n「サイクルショップ カゼノ」"
	.string "$"

MauvilleCity_Text_GameCornerSign:
	.string "誰もが 遊べる 素敵な スポット!\n「キンセツ ゲームコーナー」"
	.string "$"

MauvilleCity_Text_ExplainTV:
	.string "ねえ きみ\nテレビって チェック してるかい?\p最近に なって おもしろい\n番組が 急に 増えたんだぜ!\pいいよね テレビって\nいきなり 友達の ことが\l紹介 されたり\p知らない うちに じぶんが\nテレビに 出ていたり するんだよ\p今度 ぼくも テレビに\n映んない かなー\pきみも 今度から\nちゃんと チェックを してみなよ!"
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
	.string ""
	.string "$"

MauvilleCity_Text_BeenCheckingOutTV:
	.string "やあ!\nテレビは ちゃんと チェック してる?"
	.string "$"

MauvilleCity_EventScript_GiveElectriumZ::
	msgbox MauvilleCity_Text_GiveElectriumZ, MSGBOX_DEFAULT
	giveitem ITEM_ELECTRIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_ELECTRIUM_Z
	goto_if_unset FLAG_RECEIVED_ALORAICHIUM_Z, MauvilleCity_EventScript_CheckAloraichiumZ
	release
	end

MauvilleCity_EventScript_CheckAloraichiumZ::
	setvar VAR_0x8004, SPECIES_RAICHU_ALOLA
	special DoesPlayerPartyContainSpecies
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_EventScript_WattsonOriginalHint
	msgbox MauvilleCity_Text_GiveAloraichiumZ, MSGBOX_DEFAULT
	giveitem ITEM_ALORAICHIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_ALORAICHIUM_Z
	release
	end

MauvilleCity_Text_GiveElectriumZ:
	.string "{JPN}テッセン『ジム戦の お礼に\nデンキZを あげよう!\pビリビリっと 使って\nおくれよ!$"

MauvilleCity_Text_GiveAloraichiumZ:
	.string "{JPN}テッセン『おお アローラの\nライチュウじゃ ないか!\pならば キミに\nアロライZを 授けよう$"

MauvilleCity_Text_WattsonAlolaHint:
	.string "{JPN}テッセン『おお そうじゃ!\nアローラの ライチュウを\p見せて くれたら 特別な\n持ち物を 授けようぞ!$"
