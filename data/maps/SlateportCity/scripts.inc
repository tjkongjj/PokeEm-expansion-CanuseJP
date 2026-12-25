SlateportCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SlateportCity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SlateportCity_OnFrame
	.byte 0

SlateportCity_OnTransition:
	setvar VAR_SLATEPORT_MUSEUM_1F_STATE, 0
	call SlateportCity_EventScript_UpdateNightStoneSeller
	call SlateportCity_EventScript_EnterSlateport
	call_if_eq VAR_SLATEPORT_CITY_STATE, 1, SlateportCity_EventScript_MovePeopleForSternInterview
	call_if_eq VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE, 1, SlateportCity_EventScript_SetReadyForScottScene
	end

SlateportCity_EventScript_EnterSlateport::
	setflag FLAG_VISITED_SLATEPORT_CITY
	setvar VAR_CONTEST_HALL_STATE, 0
	setflag FLAG_HIDE_SLATEPORT_CITY_CONTEST_REPORTER
	return

SlateportCity_EventScript_MovePeopleForSternInterview::
	setobjectxyperm LOCALID_SLATEPORT_CAPT_STERN, 28, 13
	setobjectxyperm LOCALID_SLATEPORT_OLD_WOMAN, 25, 13
	setobjectxyperm LOCALID_SLATEPORT_RICH_BOY, 25, 14
	setobjectxyperm LOCALID_SLATEPORT_COOK, 27, 16
	setobjectxyperm LOCALID_SLATEPORT_GIRL, 28, 16
	setobjectxyperm LOCALID_SLATEPORT_FAT_MAN, 29, 16
	setobjectxyperm LOCALID_SLATEPORT_MAN_1, 31, 14
	setobjectmovementtype LOCALID_SLATEPORT_CAPT_STERN, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_SLATEPORT_OLD_WOMAN, MOVEMENT_TYPE_FACE_DOWN_AND_RIGHT
	setobjectmovementtype LOCALID_SLATEPORT_RICH_BOY, MOVEMENT_TYPE_FACE_UP_AND_RIGHT
	setobjectmovementtype LOCALID_SLATEPORT_COOK, MOVEMENT_TYPE_FACE_UP
	setobjectmovementtype LOCALID_SLATEPORT_GIRL, MOVEMENT_TYPE_FACE_UP
	setobjectmovementtype LOCALID_SLATEPORT_FAT_MAN, MOVEMENT_TYPE_FACE_UP
	setobjectmovementtype LOCALID_SLATEPORT_MAN_1, MOVEMENT_TYPE_FACE_LEFT
	return

SlateportCity_EventScript_SetReadyForScottScene::
	setflag FLAG_HIDE_MAP_NAME_POPUP
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8004, 30, SlateportCity_EventScript_MoveScottLeft
	setobjectxyperm LOCALID_SLATEPORT_SCOTT, 23, 27
	setobjectmovementtype LOCALID_SLATEPORT_SCOTT, MOVEMENT_TYPE_FACE_RIGHT
	return

SlateportCity_EventScript_MoveScottLeft::
	setobjectxyperm LOCALID_SLATEPORT_SCOTT, 22, 27
	setobjectmovementtype LOCALID_SLATEPORT_SCOTT, MOVEMENT_TYPE_FACE_RIGHT
	return

SlateportCity_OnFrame:
	map_script_2 VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE, 1, SlateportCity_EventScript_ScottScene
	.2byte 0

SlateportCity_EventScript_ScottScene::
	lockall
	addobject LOCALID_SLATEPORT_SCOTT
	applymovement LOCALID_PLAYER, SlateportCity_Movement_PlayerFaceScott
	applymovement LOCALID_SLATEPORT_SCOTT, SlateportCity_Movement_ScottApproachPlayer
	waitmovement 0
	msgbox SlateportCity_Text_YouDroveTeamAquaAway, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_SCOTT, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 60
	msgbox SlateportCity_Text_MaybeThisTrainer, MSGBOX_DEFAULT
	applymovement LOCALID_SLATEPORT_SCOTT, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox SlateportCity_Text_LetsRegisterEachOther, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox SlateportCity_Text_RegisteredScott, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_SCOTT_MATCH_CALL
	msgbox SlateportCity_Text_KeepEyeOnTrainersBeSeeingYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_SCOTT, SlateportCity_Movement_ScottExit
	waitmovement 0
	removeobject LOCALID_SLATEPORT_SCOTT
	setobjectxyperm LOCALID_SLATEPORT_SCOTT, 10, 12
	setobjectmovementtype LOCALID_SLATEPORT_SCOTT, MOVEMENT_TYPE_FACE_DOWN
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	setvar VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE, 2
	addvar VAR_SCOTT_STATE, 1
	releaseall
	end

SlateportCity_Movement_PlayerFaceScott:
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

SlateportCity_Movement_ScottApproachPlayer:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

SlateportCity_Movement_ScottExit:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

SlateportCity_EventScript_EnergyGuru::
	lock
	faceplayer
	message SlateportCity_Text_EnergyGuruSellWhatYouNeed
	waitmessage
	pokemart SlateportCity_Pokemart_EnergyGuru
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SlateportCity_Pokemart_EnergyGuru:
	.2byte ITEM_PROTEIN
	.2byte ITEM_IRON
	.2byte ITEM_CARBOS
	.2byte ITEM_ZINC
	.2byte ITEM_CALCIUM
	.2byte ITEM_HP_UP
	pokemartlistend

SlateportCity_EventScript_UpdateNightStoneSeller::
	gettimeofday
	goto_if_eq VAR_0x8000, TIME_NIGHT, SlateportCity_EventScript_ShowNightStoneSeller
	setflag FLAG_HIDE_SLATEPORT_NIGHT_STONE_SELLER
	return

SlateportCity_EventScript_ShowNightStoneSeller::
	clearflag FLAG_HIDE_SLATEPORT_NIGHT_STONE_SELLER
	return

SlateportCity_EventScript_NightStoneSeller::
	lock
	faceplayer
	message SlateportCity_Text_NightStoneSeller
	waitmessage
	pokemart SlateportCity_Pokemart_NightStoneSeller
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SlateportCity_Pokemart_NightStoneSeller:
	.2byte ITEM_FIRE_STONE
	.2byte ITEM_WATER_STONE
	.2byte ITEM_THUNDER_STONE
	.2byte ITEM_LEAF_STONE
	.2byte ITEM_MOON_STONE
	.2byte ITEM_SUN_STONE
	.2byte ITEM_SHINY_STONE
	.2byte ITEM_DUSK_STONE
	.2byte ITEM_DAWN_STONE
	.2byte ITEM_ICE_STONE
	pokemartlistend

SlateportCity_EventScript_EffortRibbonWoman::
	lock
	faceplayer
	bufferleadmonspeciesname STR_VAR_1
	msgbox SlateportCity_Text_OhYourPokemon, MSGBOX_DEFAULT
	specialvar VAR_RESULT, LeadMonHasEffortRibbon
	call_if_eq VAR_RESULT, TRUE, SlateportCity_EventScript_MonHasEffortRibbon
	specialvar VAR_RESULT, Special_AreLeadMonEVsMaxedOut
	call_if_eq VAR_RESULT, FALSE, SlateportCity_EventScript_MonEVsNotMaxed
	msgbox SlateportCity_Text_PleaseGiveItThisEffortRibbon, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SlateportCity_Text_ReceivedEffortRibbon
	waitfanfare
	msgbox SlateportCity_Text_PutEffortRibbonOnMon, MSGBOX_DEFAULT
	special GiveLeadMonEffortRibbon
	release
	end

SlateportCity_EventScript_MonEVsNotMaxed::
	msgbox SlateportCity_Text_GoForItLittleHarder, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_MonHasEffortRibbon::
	msgbox SlateportCity_Text_EffortRibbonLooksGoodOnIt, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_Cook::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TATSUGIRINITE, SlateportCity_EventScript_CookNormal
	msgbox SlateportCity_Text_GiveTatsugirinite, MSGBOX_DEFAULT
	giveitem ITEM_TATSUGIRINITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TATSUGIRINITE
	release
	end

SlateportCity_EventScript_CookNormal::
	call_if_eq VAR_SLATEPORT_CITY_STATE, 1, SlateportCity_EventScript_CookSternInterview
	msgbox SlateportCity_Text_SeaweedFullOfLife, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_CookSternInterview::
	msgbox SlateportCity_Text_CaptainComeBackWithBigFish, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_OldWoman::
	lock
	faceplayer
	call_if_eq VAR_SLATEPORT_CITY_STATE, 1, SlateportCity_EventScript_OldWomanSternInterview
	msgbox SlateportCity_Text_HowTownIsBornAndGrows, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_OldWomanSternInterview::
	msgbox SlateportCity_Text_CaptSternBeingInterviewed, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_Girl::
	lock
	faceplayer
	call_if_eq VAR_SLATEPORT_CITY_STATE, 1, SlateportCity_EventScript_GirlSternInterview
	goto_if_set FLAG_RECEIVED_SECRET_POWER, SlateportCity_EventScript_GirlSecretBase
	msgbox SlateportCity_Text_SlateportWonderfulPlace, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_GirlSternInterview::
	msgbox SlateportCity_Text_InterviewerSoCool, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_GirlSecretBase::
	msgbox SlateportCity_Text_BuyBricksSoDecorWontGetDirty, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_RichBoy::
	lock
	faceplayer
	call_if_eq VAR_SLATEPORT_CITY_STATE, 1, SlateportCity_EventScript_RichBoySternInterview
	msgbox SlateportCity_Text_GoingToCompeteInBattleTent, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_RichBoySternInterview::
	msgbox SlateportCity_Text_SternSaysDiscoveredSomething, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_FatMan::
	goto_if_eq VAR_SLATEPORT_CITY_STATE, 1, SlateportCity_EventScript_FatManSternInterview
	msgbox SlateportCity_Text_BushedHikingFromMauville, MSGBOX_NPC
	end

SlateportCity_EventScript_FatManSternInterview::
	msgbox SlateportCity_Text_AmIOnTV, MSGBOX_SIGN
	end

SlateportCity_EventScript_Man1::
	lock
	faceplayer
	call_if_eq VAR_SLATEPORT_CITY_STATE, 1, SlateportCity_EventScript_Man1SternInterview
	msgbox SlateportCity_Text_EveryoneCallsHimCaptStern, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_Man1SternInterview::
	msgbox SlateportCity_Text_CaptainsACelebrity, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_Woman1::
	lock
	faceplayer
	goto_if_set FLAG_DOCK_REJECTED_DEVON_GOODS, SlateportCity_EventScript_Woman1AquaGone
	msgbox SlateportCity_Text_WhatsLongLineOverThere, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_Woman1AquaGone::
	msgbox SlateportCity_Text_VisitedMuseumOften, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_BattleTentSign::
	msgbox SlateportCity_Text_BattleTentSign, MSGBOX_SIGN
	end

SlateportCity_EventScript_ContestHallSign::
	msgbox SlateportCity_Text_ContestHallSign, MSGBOX_SIGN
	end

SlateportCity_EventScript_SternsShipyardSign::
	lockall
	goto_if_set FLAG_SYS_GAME_CLEAR, SlateportCity_EventScript_SternsShipyardFerryComplete
	goto_if_set FLAG_BADGE07_GET, SlateportCity_EventScript_SternsShipyardNearsCompletion
	msgbox SlateportCity_Text_SternsShipyardWantedSign, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_EventScript_SternsShipyardNearsCompletion::
	msgbox SlateportCity_Text_SternsShipyardNearsCompletion, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_EventScript_SternsShipyardFerryComplete::
	msgbox SlateportCity_Text_SternsShipyardFerryComplete, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_EventScript_PokemonFanClubSign::
	msgbox SlateportCity_Text_PokemonFanClubSign, MSGBOX_SIGN
	end

SlateportCity_EventScript_OceanicMuseumSign::
	msgbox SlateportCity_Text_OceanicMuseumSign, MSGBOX_SIGN
	end

SlateportCity_EventScript_CitySign::
	msgbox SlateportCity_Text_CitySign, MSGBOX_SIGN
	end

SlateportCity_EventScript_MarketSign::
	msgbox SlateportCity_Text_MarketSign, MSGBOX_SIGN
	end

SlateportCity_EventScript_HarborSign::
	lockall
	goto_if_set FLAG_SYS_GAME_CLEAR, SlateportCity_EventScript_HarborSignFerryComplete
	msgbox SlateportCity_Text_HarborFerryUnderConstruction, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_EventScript_HarborSignFerryComplete::
	msgbox SlateportCity_Text_HarborSign, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_EventScript_NameRatersHouseSign::
	msgbox SlateportCity_Text_NameRatersHouseSign, MSGBOX_SIGN
	end

SlateportCity_EventScript_Maniac::
	lock
	faceplayer
	call_if_eq VAR_SLATEPORT_CITY_STATE, 1, SlateportCity_EventScript_ManiacSternInterview
	msgbox SlateportCity_Text_GetNameRaterToHelpYou, MSGBOX_DEFAULT
	release
	end

@ Unclear if the text here was meant to be different, but its not
SlateportCity_EventScript_ManiacSternInterview::
	msgbox SlateportCity_Text_GetNameRaterToHelpYou, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_Woman2::
	msgbox SlateportCity_Text_CantChangeTradeMonName, MSGBOX_NPC
	end

SlateportCity_EventScript_Sailor1::
	msgbox SlateportCity_Text_SeaIsSoWet, MSGBOX_NPC
	end

SlateportCity_EventScript_Sailor2::
	msgbox SlateportCity_Text_SinkOldBoats, MSGBOX_NPC
	end

SlateportCity_EventScript_PokefanF::
	msgbox SlateportCity_Text_BuyTooMuch, MSGBOX_NPC
	end

SlateportCity_EventScript_Man2::
	msgbox SlateportCity_Text_BattleTentBuiltRecently, MSGBOX_NPC
	end

SlateportCity_EventScript_AquaGrunt1::
	lock
	faceplayer
	msgbox SlateportCity_Text_QuitPushing, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_GRUNT_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SlateportCity_EventScript_AquaGrunt2::
	lock
	faceplayer
	msgbox SlateportCity_Text_AquaHasPolicy, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_GRUNT_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SlateportCity_EventScript_AquaGrunt3::
	lock
	faceplayer
	msgbox SlateportCity_Text_BossIsBrilliant, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_GRUNT_3, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SlateportCity_EventScript_AquaGrunt4::
	lock
	faceplayer
	msgbox SlateportCity_Text_WhatsNewSchemeIWonder, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_GRUNT_4, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SlateportCity_EventScript_AquaGrunt5::
	lock
	faceplayer
	msgbox SlateportCity_Text_ShouldTakeItAll, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_GRUNT_5, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SlateportCity_EventScript_AquaGrunt6::
	lock
	faceplayer
	msgbox SlateportCity_Text_DontButtIn, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_GRUNT_6, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SlateportCity_EventScript_AquaGrunt7::
	lock
	faceplayer
	msgbox SlateportCity_Text_RemindsMeOfLongLineForGames, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_GRUNT_7, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SlateportCity_EventScript_AquaGrunt8::
	lock
	faceplayer
	msgbox SlateportCity_Text_WhyAreWeLiningUp, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_GRUNT_8, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SlateportCity_EventScript_AquaGrunt9::
	lock
	faceplayer
	playse SE_PIN
	applymovement LOCALID_SLATEPORT_GRUNT_9, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SLATEPORT_GRUNT_9, Common_Movement_Delay48
	waitmovement 0
	msgbox SlateportCity_Text_WhatDoYouWant, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_GRUNT_9, Common_Movement_FaceOriginalDirection
	waitmovement 0
	applymovement LOCALID_SLATEPORT_GRUNT_9, SlateportCity_Movement_DelayAquaGrunt
	waitmovement 0
	applymovement LOCALID_SLATEPORT_GRUNT_9, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SlateportCity_Text_IllReadSignForYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_GRUNT_9, Common_Movement_FaceOriginalDirection
	waitmovement 0
	applymovement LOCALID_SLATEPORT_GRUNT_9, SlateportCity_Movement_DelayAquaGrunt
	waitmovement 0
	msgbox SlateportCity_Text_SaysSomethingLikeSeaIsEndless, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_GRUNT_9, Common_Movement_FacePlayer
	waitmovement 0
	applymovement LOCALID_SLATEPORT_GRUNT_9, SlateportCity_Movement_DelayAquaGrunt
	waitmovement 0
	applymovement LOCALID_SLATEPORT_GRUNT_9, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SlateportCity_Movement_DelayAquaGrunt:
	delay_16
	delay_16
	step_end

SlateportCity_EventScript_AquaGrunt10::
	msgbox SlateportCity_Text_ShouldveBroughtMyGameBoy, MSGBOX_SIGN
	end

SlateportCity_EventScript_AquaGrunt11::
	lock
	faceplayer
	msgbox SlateportCity_Text_HotSpringsAfterOperation, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_GRUNT_11, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SlateportCity_EventScript_DollClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemartdecoration SlateportCity_PokemartDecor_Dolls
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SlateportCity_PokemartDecor_Dolls:
	.2byte DECOR_AZURILL_DOLL
	.2byte DECOR_MARILL_DOLL
	.2byte DECOR_SKITTY_DOLL
	pokemartlistend

SlateportCity_EventScript_ComeBackWithSecretPower::
	msgbox gText_ComeBackWithSecretPower, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_DecorClerk::
	lock
	faceplayer
	goto_if_unset FLAG_RECEIVED_SECRET_POWER, SlateportCity_EventScript_ComeBackWithSecretPower
	message gText_HowMayIServeYou
	waitmessage
	pokemartdecoration SlateportCity_PokemartDecor
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SlateportCity_PokemartDecor:
	.2byte DECOR_RED_BRICK
	.2byte DECOR_BLUE_BRICK
	.2byte DECOR_YELLOW_BRICK
	.2byte DECOR_RED_BALLOON
	.2byte DECOR_BLUE_BALLOON
	.2byte DECOR_YELLOW_BALLOON
	.2byte DECOR_C_LOW_NOTE_MAT
	.2byte DECOR_D_NOTE_MAT
	.2byte DECOR_E_NOTE_MAT
	.2byte DECOR_F_NOTE_MAT
	.2byte DECOR_G_NOTE_MAT
	.2byte DECOR_A_NOTE_MAT
	.2byte DECOR_B_NOTE_MAT
	.2byte DECOR_C_HIGH_NOTE_MAT
	pokemartlistend

SlateportCity_EventScript_PowerTMClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart SlateportCity_Pokemart_PowerTMs
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SlateportCity_Pokemart_PowerTMs:
	.2byte ITEM_TM_HIDDEN_POWER
	.2byte ITEM_TM_SECRET_POWER
	pokemartlistend

@ Scene with Capt Sterns interview and Team Aqua announcing plans to steal Submarine
SlateportCity_EventScript_CaptStern::
	lockall
	msgbox SlateportCity_Text_SternMoveAheadWithExploration, MSGBOX_DEFAULT
	msgbox SlateportCity_Text_GabbyWonderfulThanksForInterview, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_GABBY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 10
	applymovement LOCALID_SLATEPORT_TY, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 25
	applymovement LOCALID_SLATEPORT_CAPT_STERN, SlateportCity_Movement_SternWatchGabbyAndTyExit
	applymovement LOCALID_PLAYER, SlateportCity_Movement_PlayerFaceStern
	applymovement LOCALID_SLATEPORT_GABBY, SlateportCity_Movement_GabbyExit
	applymovement LOCALID_SLATEPORT_TY, SlateportCity_Movement_TyExit
	waitmovement 0
	removeobject LOCALID_SLATEPORT_GABBY
	removeobject LOCALID_SLATEPORT_TY
	msgbox SlateportCity_Text_SternWhewFirstInterview, MSGBOX_DEFAULT
	applymovement LOCALID_SLATEPORT_CAPT_STERN, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox SlateportCity_Text_OhPlayerWeMadeDiscovery, MSGBOX_DEFAULT
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	msgbox SlateportCity_Text_AquaWillAssumeControlOfSubmarine, MSGBOX_DEFAULT
	applymovement LOCALID_SLATEPORT_COOK, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_SLATEPORT_FAT_MAN, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_SLATEPORT_OLD_WOMAN, SlateportCity_Movement_OldWomanConcern
	applymovement LOCALID_SLATEPORT_RICH_BOY, Common_Movement_QuestionMark
	applymovement LOCALID_SLATEPORT_MAN_1, SlateportCity_Movement_ManConcern
	waitmovement 0
	applymovement LOCALID_SLATEPORT_CAPT_STERN, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox SlateportCity_Text_SternWhatWasAllThat, MSGBOX_DEFAULT
	playse SE_PIN
	applymovement LOCALID_SLATEPORT_CAPT_STERN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SLATEPORT_CAPT_STERN, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_SLATEPORT_CAPT_STERN, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox SlateportCity_Text_FromHarborTryingToTakeSub, MSGBOX_DEFAULT
	msgbox SlateportCity_Text_PleaseComeWithMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_CAPT_STERN, SlateportCity_Movement_SternEnterHarbor
	applymovement LOCALID_PLAYER, SlateportCity_Movement_PlayerEnterHarbor
	waitmovement 0
	removeobject LOCALID_SLATEPORT_CAPT_STERN
	clearflag FLAG_HIDE_SLATEPORT_CITY_HARBOR_CAPTAIN_STERN
	clearflag FLAG_HIDE_SLATEPORT_CITY_HARBOR_SUBMARINE_SHADOW
	clearflag FLAG_HIDE_SLATEPORT_CITY_HARBOR_AQUA_GRUNT
	clearflag FLAG_HIDE_SLATEPORT_CITY_HARBOR_ARCHIE
	setvar VAR_SLATEPORT_CITY_STATE, 2
	warp MAP_SLATEPORT_CITY_HARBOR, 11, 14
	waitstate
	releaseall
	end

SlateportCity_Movement_OldWomanConcern:
	delay_16
	delay_16
	emote_question_mark
	walk_in_place_faster_right
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

SlateportCity_Movement_ManConcern:
	emote_question_mark
	walk_in_place_faster_up
	delay_16
	walk_in_place_faster_down
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

SlateportCity_Movement_GabbyExit:
	delay_16
	walk_left
	walk_left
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

SlateportCity_Movement_TyExit:
	walk_down
	walk_left
	walk_left
	walk_left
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

SlateportCity_Movement_Unused:
	walk_down
	walk_in_place_faster_up
	step_end

SlateportCity_Movement_SternEnterHarbor:
	walk_right
	walk_up
	walk_up
	set_invisible
	step_end

SlateportCity_Movement_SternWatchGabbyAndTyExit:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_down
	walk_left
	step_end

SlateportCity_Movement_PlayerEnterHarbor:
	walk_in_place_faster_right
	delay_16
	delay_16
	walk_right
	walk_up
	step_end

SlateportCity_Movement_PlayerFaceStern:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_down
	step_end

SlateportCity_EventScript_Ty::
	msgbox SlateportCity_Text_BigSmileForCamera, MSGBOX_SIGN
	end

SlateportCity_EventScript_Gabby::
	msgbox SlateportCity_Text_MostInvaluableExperience, MSGBOX_SIGN
	end

SlateportCity_EventScript_Man3::
	msgbox SlateportCity_Text_WonderIfLighthouseStartlesPokemon, MSGBOX_NPC
	end

SlateportCity_EventScript_BerryPowderClerk::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_POWDER_JAR, SlateportCity_EventScript_ReceivedPowderJar
	msgbox SlateportCity_Text_ExplainBerries, MSGBOX_DEFAULT
	giveitem ITEM_POWDER_JAR
	setflag FLAG_RECEIVED_POWDER_JAR
	msgbox SlateportCity_Text_ExplainBerryPowder, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_ReceivedPowderJar::
	setvar VAR_0x8004, 1
	specialvar VAR_RESULT, HasEnoughBerryPowder
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_EventScript_ExplainBerryPowder
	msgbox SlateportCity_Text_BroughtMeSomeBerryPowder, MSGBOX_DEFAULT
	special DisplayBerryPowderVendorMenu
	goto SlateportCity_EventScript_ChooseBerryPowderItem
	end

SlateportCity_EventScript_ExplainBerryPowder::
	msgbox SlateportCity_Text_ExplainBerryPowder, MSGBOX_DEFAULT
	release
	end

SlateportCity_EventScript_ChooseBerryPowderItem::
	message SlateportCity_Text_ExchangeWhatWithIt
	waitmessage
	setvar VAR_0x8004, SCROLL_MULTI_BERRY_POWDER_VENDOR
	special ShowScrollableMultichoice
	switch VAR_RESULT
	case 0, SlateportCity_EventScript_EnergyPowder
	case 1, SlateportCity_EventScript_EnergyRoot
	case 2, SlateportCity_EventScript_HealPowder
	case 3, SlateportCity_EventScript_RevivalHerb
	case 4, SlateportCity_EventScript_Protein
	case 5, SlateportCity_EventScript_Iron
	case 6, SlateportCity_EventScript_Carbos
	case 7, SlateportCity_EventScript_Calcium
	case 8, SlateportCity_EventScript_Zinc
	case 9, SlateportCity_EventScript_HPUp
	case 10, SlateportCity_EventScript_PPUp
	case 11, SlateportCity_EventScript_CancelPowderItemSelect
	case MULTI_B_PRESSED, SlateportCity_EventScript_CancelPowderItemSelect
	end

SlateportCity_EventScript_EnergyPowder::
	bufferitemname STR_VAR_1, ITEM_ENERGY_POWDER
	setvar VAR_0x8008, ITEM_ENERGY_POWDER
	setvar VAR_0x8009, 50
	goto SlateportCity_EventScript_TryBuyBerryPowderItem
	end

SlateportCity_EventScript_EnergyRoot::
	bufferitemname STR_VAR_1, ITEM_ENERGY_ROOT
	setvar VAR_0x8008, ITEM_ENERGY_ROOT
	setvar VAR_0x8009, 80
	goto SlateportCity_EventScript_TryBuyBerryPowderItem
	end

SlateportCity_EventScript_HealPowder::
	bufferitemname STR_VAR_1, ITEM_HEAL_POWDER
	setvar VAR_0x8008, ITEM_HEAL_POWDER
	setvar VAR_0x8009, 50
	goto SlateportCity_EventScript_TryBuyBerryPowderItem
	end

SlateportCity_EventScript_RevivalHerb::
	bufferitemname STR_VAR_1, ITEM_REVIVAL_HERB
	setvar VAR_0x8008, ITEM_REVIVAL_HERB
	setvar VAR_0x8009, 300
	goto SlateportCity_EventScript_TryBuyBerryPowderItem
	end

SlateportCity_EventScript_Protein::
	bufferitemname STR_VAR_1, ITEM_PROTEIN
	setvar VAR_0x8008, ITEM_PROTEIN
	setvar VAR_0x8009, 1000
	goto SlateportCity_EventScript_TryBuyBerryPowderItem
	end

SlateportCity_EventScript_Iron::
	bufferitemname STR_VAR_1, ITEM_IRON
	setvar VAR_0x8008, ITEM_IRON
	setvar VAR_0x8009, 1000
	goto SlateportCity_EventScript_TryBuyBerryPowderItem
	end

SlateportCity_EventScript_Carbos::
	bufferitemname STR_VAR_1, ITEM_CARBOS
	setvar VAR_0x8008, ITEM_CARBOS
	setvar VAR_0x8009, 1000
	goto SlateportCity_EventScript_TryBuyBerryPowderItem
	end

SlateportCity_EventScript_Calcium::
	bufferitemname STR_VAR_1, ITEM_CALCIUM
	setvar VAR_0x8008, ITEM_CALCIUM
	setvar VAR_0x8009, 1000
	goto SlateportCity_EventScript_TryBuyBerryPowderItem
	end

SlateportCity_EventScript_Zinc::
	bufferitemname STR_VAR_1, ITEM_ZINC
	setvar VAR_0x8008, ITEM_ZINC
	setvar VAR_0x8009, 1000
	goto SlateportCity_EventScript_TryBuyBerryPowderItem
	end

SlateportCity_EventScript_HPUp::
	bufferitemname STR_VAR_1, ITEM_HP_UP
	setvar VAR_0x8008, ITEM_HP_UP
	setvar VAR_0x8009, 1000
	goto SlateportCity_EventScript_TryBuyBerryPowderItem
	end

SlateportCity_EventScript_PPUp::
	bufferitemname STR_VAR_1, ITEM_PP_UP
	setvar VAR_0x8008, ITEM_PP_UP
	setvar VAR_0x8009, 3000
	goto SlateportCity_EventScript_TryBuyBerryPowderItem
	end

SlateportCity_EventScript_CancelPowderItemSelect::
	msgbox SlateportCity_Text_ComeBackToTradeBerryPowder, MSGBOX_DEFAULT
	special RemoveBerryPowderVendorMenu
	release
	end

SlateportCity_EventScript_TryBuyBerryPowderItem::
	msgbox SlateportCity_Text_ExchangeBerryPowderForItem, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SlateportCity_EventScript_ChooseBerryPowderItem
	copyvar VAR_0x8004, VAR_0x8009
	specialvar VAR_RESULT, HasEnoughBerryPowder
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_EventScript_NotEnoughBerryPowder
	giveitem VAR_0x8008
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_EventScript_NoRoomForBerryPowderItem
	copyvar VAR_0x8004, VAR_0x8009
	special TakeBerryPowder
	special PrintPlayerBerryPowderAmount
	msgbox SlateportCity_Text_FineBerryPowderTradeSomethingElse, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SlateportCity_EventScript_ChooseBerryPowderItem
	msgbox SlateportCity_Text_WhenYouGetMoreBringItToMe, MSGBOX_DEFAULT
	special RemoveBerryPowderVendorMenu
	release
	end

SlateportCity_EventScript_NoRoomForBerryPowderItem::
	msgbox gText_TheBagIsFull, MSGBOX_DEFAULT
	special RemoveBerryPowderVendorMenu
	release
	end

SlateportCity_EventScript_NotEnoughBerryPowder::
	msgbox SlateportCity_Text_DontHaveEnoughBerryPowder, MSGBOX_DEFAULT
	goto SlateportCity_EventScript_ChooseBerryPowderItem
	end

SlateportCity_EventScript_ScottBattleTentScene::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	opendoor 10, 12
	waitdooranim
	addobject LOCALID_SLATEPORT_SCOTT
	applymovement LOCALID_PLAYER, SlateportCity_Movement_PushPlayerDown
	applymovement LOCALID_SLATEPORT_SCOTT, SlateportCity_Movement_ScottExitBattleTent
	waitmovement 0
	closedoor 10, 12
	waitdooranim
	msgbox SlateportCity_Text_TakingBattleTentChallenge, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, SlateportCity_Movement_PlayerWatchScottExit
	applymovement LOCALID_SLATEPORT_SCOTT, SlateportCity_Movement_ScottExitAfterBattleTent
	waitmovement 0
	removeobject LOCALID_SLATEPORT_SCOTT
	addvar VAR_SCOTT_STATE, 1
	setvar VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE, 3
	releaseall
	end

SlateportCity_Movement_PushPlayerDown:
	lock_facing_direction
	walk_down
	unlock_facing_direction
	step_end

SlateportCity_Movement_PlayerWatchScottExit:
	delay_16
	walk_in_place_faster_right
	step_end

SlateportCity_Movement_ScottExitBattleTent:
	delay_8
	walk_down
	step_end

SlateportCity_Movement_ScottExitAfterBattleTent:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

SlateportCity_EventScript_BerryCrushRankingsSign::
	lockall
	special ShowBerryCrushRankings
	releaseall
	end

SlateportCity_Text_EnergyGuruSellWhatYouNeed:
	.string "わし 頑張り屋!\n頑張って 色々 売りますよ!"
	.string "$"

SlateportCity_Text_NightStoneSeller:
	.string "ほっほ 夜の 市場じゃよ\n進化の 石を 見て いきなされ$"

SlateportCity_Text_OhYourPokemon:
	.string "あら?\n君の {STR_VAR_1}……"
	.string "$"

SlateportCity_Text_PleaseGiveItThisEffortRibbon:
	.string "物凄く 頑張ったのね!\pご褒美と して\nこの がんばリボンを 付けてあげて!"
	.string ""
	.string "$"

SlateportCity_Text_ReceivedEffortRibbon:
	.string "{PLAYER}は がんばリボンを もらった!$"

SlateportCity_Text_PutEffortRibbonOnMon:
	.string "{PLAYER}は がんばリボンを\n{STR_VAR_1}に 付けて あげた!"
	.string "$"

SlateportCity_Text_GoForItLittleHarder:
	.string "もっと 頑張ってみて!\p頑張れば わたしが ポケモンに\nいいもの あげるから!"
	.string ""
	.string "$"

SlateportCity_Text_EffortRibbonLooksGoodOnIt:
	.string "あっ! 君の {STR_VAR_1}\nがんばリボン 似合ってるよ!"
	.string "$"

SlateportCity_Text_WonderIfLighthouseStartlesPokemon:
	.string "灯台の 明かりは\n数10キロ先 にも 届くんだ\p海の 中の ポケモン\n眩しくて 驚いて いないかな?"
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_SeaweedFullOfLife:
	.string "ほれ 見てみろ!\pこの辺りで 取れる 海藻は\n新鮮 ピチピチ!\p今にも 襲い かかって きそうだ!"
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_HowTownIsBornAndGrows:
	.string "水の 綺麗な ところに\nたくさんの 実りが 集まり\p人々が やってくる ところに\n市場が できる……\pこうして 町は 大きくなるのさ"
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_SlateportWonderfulPlace:
	.string "海の 香りが する 場所で\n買い物が できるなんて……\pカイナって 素敵な ところ!"
	.string ""
	.string "$"

SlateportCity_Text_BuyBricksSoDecorWontGetDirty:
	.string "ぬいぐるみや クッションって\n床に 置くと 汚れちゃうでしょ?\pだから 綺麗なまま 飾れるように\nぬいぐるみや クッションを 置くための\lレンガを 買いに 来たの!"
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_GoingToCompeteInBattleTent:
	.string "うぉー! バトルテントに\nぼくも 出場 するぞおー!\pと その前に!\nポケモン つかまえて こなくちゃ!"
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_BushedHikingFromMauville:
	.string "ふぅ ふぅ……\pおれは キンセツシティ から\n歩いて ここまで 来たんだけど\lこの 町って 広いなぁ……\pこんな ことなら 自転車に\n乗って くれば よかったよ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_EveryoneCallsHimCaptStern:
	.string "この 博物館を 作ったのは\nクスノキさん といって\p海底を 探索する 潜水艇の\n館長 でも あるんだ!\p潜水艇の 館長で\n博物館の 館長……\pまあ どっちにせよ\nクスノキ館長 と 呼んでおけば\l間違い ないよな!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_WhatsLongLineOverThere:
	.string "何なのかしら\nあの 行列?"
	.string "$"

SlateportCity_Text_VisitedMuseumOften:
	.string "この 博物館 には\n子供の 頃 わたしも よく 来ました\p館内の 展示品を 見て\n海の 神秘に 憧れた ものです"
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_QuitPushing:
	.string "ちょっと あんた! 押さないでよ!\n順番 なんだから!"
	.string "$"

SlateportCity_Text_AquaHasPolicy:
	.string "おれたち アクア団の ポリシーは\n「現地 集合」 そして\l「現地 解散」 なんだぜ!"
	.string ""
	.string "$"

SlateportCity_Text_BossIsBrilliant:
	.string "リーダーほど 頭の いい 人が\n今さら 博物館に\l何の 用事が あるんだ……?"
	.string ""
	.string "$"

SlateportCity_Text_WhatsNewSchemeIWonder:
	.string "今度の 作戦は 何だろう?\pリーダーを 怒らせると 怖いから\n失敗 したくないぜ……"
	.string ""
	.string "$"

SlateportCity_Text_ShouldTakeItAll:
	.string "博物館に 欲しいもの あるなら\n丸ごと 奪っちゃえば いいのに……"
	.string "$"

SlateportCity_Text_DontButtIn:
	.string "おい こら!\n順番 抜かすなよ!"
	.string "$"

SlateportCity_Text_RemindsMeOfLongLineForGames:
	.string "行列 というと\n大人気の ゲームを 買ったときを\l思い出すなあ……"
	.string ""
	.string "$"

SlateportCity_Text_WhyAreWeLiningUp:
	.string "真面目に お金 払わずに\n無理やり 入れば いいのによ!"
	.string "$"

SlateportCity_Text_WhatDoYouWant:
	.string "何だ 何だ!?$"

SlateportCity_Text_IllReadSignForYou:
	.string "おまえ このカンバンが 読みたいのか?\nなら オレが 代わりに 読んでやらぁ!"
	.string "$"

SlateportCity_Text_SaysSomethingLikeSeaIsEndless:
	.string "えーと……\p『てしない それは の の』\p……って 書いて あるぜ!"
	.string ""
	.string "$"

SlateportCity_Text_ShouldveBroughtMyGameBoy:
	.string "ぶつぶつぶつ……\pゲームボーイが あれば\n行列も 退屈 しないぜ\pぶつぶつぶつ……"
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_HotSpringsAfterOperation:
	.string "この作戦が 終わったら\n温泉に 連れて行って やる!\pって リーダーが 言ってたんだ\n楽しみ だなぁ……"
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_SeaIsSoWet:
	.string "海って 大きいなあ……\pひょっとして 海って\nポケモンが 流した 涙で\lできてるのかなあ……"
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_SinkOldBoats:
	.string "古く なって 乗れない 船は\nどうするか 知って いるかね?\p海の 底に 沈めて\nポケモンの 住処に してやるのだよ!"
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_BuyTooMuch:
	.string "ここに 来ると 嬉しくて\nつい たくさん 買い物 しちゃう!\p"
	.string "{JPN}夜に なると 不思議な 石を\n"
	.string "{JPN}売ってる おばあさんが 来るのよ!$"

SlateportCity_Text_GetNameRaterToHelpYou:
	.string "ポケモンの ニックネームを 変えたいなら\n手持ちメニューで 変えられるんだね!"
	.string "$"

SlateportCity_Text_CantChangeTradeMonName:
	.string "人と 交換した ポケモンは\nニックネームを 変えられないわよ!\pだって 付けた 人の 気持ちが\n込められて いるんですもの!"
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_BattleTentBuiltRecently:
	.string "最近 カイナには\nバトルテントが できたんだ\lジムも いいけど バトルテントも いいぜ!\pおまえも 強い ポケモン 探しに\n行って みなよ!"
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_CaptSternBeingInterviewed:
	.string "有名な スターが 来ていたら\nサインを もらうつもり だったのに\pインタビュー されてるのは\nあれ…… クスノキさん でないかい?"
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_InterviewerSoCool:
	.string "あの インタビュアーの お姉さん\nかっこよくて 美人!\pあたしも 大きく なったら\n国際 ジャーナリストに なるわ!"
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_SternSaysDiscoveredSomething:
	.string "クスノキ館長は 海の 底で\n何かを 発見 したんだって!\pなんだろなー? なんだろなー?"
	.string ""
	.string "$"

SlateportCity_Text_CaptainComeBackWithBigFish:
	.string "何だ 何だ!?\p館長は 海の 底から\n大物 でも 釣り上げたのか?"
	.string ""
	.string "$"

SlateportCity_Text_AmIOnTV:
	.string "みんなー! 見てるかー!\nおれも テレビに 映ってるかー?"
	.string "$"

SlateportCity_Text_CaptainsACelebrity:
	.string "テレビが 取材に 来る なんて\n館長も 有名人 ですなあ!"
	.string "$"

SlateportCity_Text_BigSmileForCamera:
	.string "ダイ『はい クスノキさん\nそこで 笑顔!"
	.string "$"

SlateportCity_Text_MostInvaluableExperience:
	.string "マリ『なるほど なるほど それは\n貴重な 体験を なさいましたね……"
	.string "$"

SlateportCity_Text_SternMoveAheadWithExploration:
	.string "クスノキ『……というわけで 今後も\n調査は 続けて いきますよ!"
	.string "$"

SlateportCity_Text_GabbyWonderfulThanksForInterview:
	.string "マリ『そうですか いやあ クスノキさん!\n今日は お忙しい ところ\lどうも ありがとう ございました!\pまた 何か 発見が ありましたら\nぜひ 取材 させて くださいね!"
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_SternWhewFirstInterview:
	.string "クスノキ『ふう……\pテレビカメラに 映される なんて\n初めて だったから 緊張 したよ!"
	.string ""
	.string "$"

SlateportCity_Text_OhPlayerWeMadeDiscovery:
	.string "おっ! {PLAYER}{KUN}\n元気そう だね!\p今回の 海底 調査で\n凄い 発見を したんだよ!\p128番 水道で\n大昔に 絶滅 したと 言われる\lポケモンの 住処と 思われる\l海底 洞窟を 見つけた……"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_AquaWillAssumeControlOfSubmarine:
	.string "『フフフ……\nクスノキ館長 とやら\p君の 潜水艇は\n我々 アクア団が いただく!\p君たちは 我々に 黙って\n協力 すれば いいのだよ!\pフフフ……\nこれから アクア団が 何を するか\l楽しみに していたまえ!』"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_SternWhatWasAllThat:
	.string "クスノキ『今の 声は……?\p誰かが 拡声器を 使って……\pどこから 話してるんだ……?"
	.string ""
	.string "$"

SlateportCity_Text_FromHarborTryingToTakeSub:
	.string "船乗り場の 中!\p潜水艇が…… 奪われる……?"
	.string "$"

SlateportCity_Text_PleaseComeWithMe:
	.string "{PLAYER}{KUN}!\n一緒に 来てくれ!"
	.string "$"

SlateportCity_Text_BattleTentSign:
	.string "バトルテント カイナシティ 会場\n探せ! 最強 ポケモン"
	.string "$"

SlateportCity_Text_ContestHallSign:
	.string "ポケモンコンテスト カイナシティ 会場\nスーパーランク 開催中!$"

SlateportCity_Text_SternsShipyardWantedSign:
	.string "「クスノキ 造船所」\p波を 自在に 操る 船乗り\n大募集 してます!"
	.string ""
	.string "$"

SlateportCity_Text_SternsShipyardNearsCompletion:
	.string "「クスノキ 造船所」\pカイナと ミナモを 結ぶ\n連絡船 タイドリップ号は\l完成 まで あと わずか!"
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_SternsShipyardFerryComplete:
	.string "「クスノキ 造船所」\p連絡船 タイドリップ号に\n乗船を 希望 される 方は\l船乗り場 受付 まで どうぞ!"
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_PokemonFanClubSign:
	.string "「ポケモン 大好きクラブ」\nポケモンが 好きな人 みんな 集まれ!"
	.string "$"

SlateportCity_Text_OceanicMuseumSign:
	.string "果てしない 海……\nそれは 命の 源……\p「海の 科学 博物館」"
	.string ""
	.string "$"

SlateportCity_Text_CitySign:
	.string "ここは カイナ シティ\nヒトと ポケモンが 行き交う 港"
	.string "$"

SlateportCity_Text_MarketSign:
	.string "「カイナ 市場」\nここでしか 買えない もの たくさん!"
	.string "$"

SlateportCity_Text_HarborFerryUnderConstruction:
	.string "「カイナ シティ 船乗り場」\p連絡船 タイドリップ号 は\n造船所 にて 建造 中!\pもう しばらく お待ちください!"
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_HarborSign:
	.string "「カイナ シティ 船乗り場」\p連絡船 タイドリップ号で\n船の 旅を お楽しみ ください!"
	.string ""
	.string "$"

SlateportCity_Text_NameRatersHouseSign:
	.string "「せいめい はんだんし の いえ」\nそこに おおきく ばつが かかれている\p「しょくどう」 はじめました"
	.string "$"

SlateportCity_Text_ExplainBerries:
	.string "傷ついた 野生の ポケモンは\nきのみを かじって 怪我を 治すの\p知ってた?\pそれを 目撃した 誰かが\nきのみから 薬を 作ることを\l思いついたの\p知ってた?\pきのみを 薬に するためには\n粉々に 砕いて 粉に するの\p知ってた?\pあなた……\nきのみに 興味が ありそうね!\pいいものを あげるわ"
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

SlateportCity_Text_ExplainBerryPowder:
	.string "最近 ポケモンセンターの 2階の\nダイレクト コーナー というところに\lきのみを 潰す 機械を\l置いて もらったの\p知ってた?\pそこで きのみの 粉を 作ってきて!\pきのみの 粉を\nたくさん 作って きてくれたら\l色々な 薬を あげるわ"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_BroughtMeSomeBerryPowder:
	.string "きのみの 粉を 持ってきたの?$"

SlateportCity_Text_ExchangeWhatWithIt:
	.string "何と 交換 しましょ?$"

SlateportCity_Text_ExchangeBerryPowderForItem:
	.string "{STR_VAR_1} と\n交換 するのね?$"

SlateportCity_Text_DontHaveEnoughBerryPowder:
	.string "あれま!?\n粉が 足りない じゃないの!"
	.string "$"

SlateportCity_Text_FineBerryPowderTradeSomethingElse:
	.string "まあ いい粉 だこと!\pあなたが くれた 粉で\nまた いい薬を 作れるわ!\p他にも 何か 交換する?"
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_WhenYouGetMoreBringItToMe:
	.string "そう\n粉が できたら また よろしくね!"
	.string "$"

SlateportCity_Text_ComeBackToTradeBerryPowder:
	.string "薬と 交換 したくなったら\nまた ここに 来るのよ\pわたしが いつも\nお店 出してるから ね\p知ってた?"
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_YouDroveTeamAquaAway:
	.string "エニシダ『……あれ?\n君とは 前に どこかで 会ったよね\p自己紹介 したっけ?\nわたしは エニシダ って 言うんだ\p今 ここから アクア団が\n逃げ出して いったけど\lもしかして 君が やっつけたの かい?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_MaybeThisTrainer:
	.string "エニシダ『うーむ これは\nひょっとして ひょっとすると……"
	.string "$"

SlateportCity_Text_LetsRegisterEachOther:
	.string "エニシダ『……よっし!\n君とは 仲良く なれそう だから\lお互い ポケナビに\l名前を 登録 しておこう!\p…… …… ……"
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_RegisteredScott:
	.string "エニシダ という 人を\nポケナビに 登録 した!"
	.string "$"

SlateportCity_Text_KeepEyeOnTrainersBeSeeingYou:
	.string "エニシダ『ホントは 君に\nくっついて いきたい ところ だけど\l他の人の 才能も 気になるし\pもう少し 色んな 町を\n訪ね 歩いて みるよ!\pじゃあね {PLAYER}{KUN}!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_TakingBattleTentChallenge:
	.string "エニシダ『お おおっと\n{PLAYER}{KUN}か!\p……もしかして {PLAYER}{KUN}\nバトルテントに 挑戦 するのかい?\pうん! それは いいことだな!\n物凄く いいことだ!\lバトルテントには 強い トレーナーが\lとっても ふさわしい からね\pじゃ 頑張ってね!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_Text_GiveTatsugirinite:
	.string "{JPN}市場で 見つけた 掘り出し物だ\nシャリタツナイトを やろう$"
