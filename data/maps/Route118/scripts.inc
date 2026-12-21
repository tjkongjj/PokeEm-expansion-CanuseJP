Route118_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route118_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, Route118_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route118_OnFrame
	.byte 0

Route118_OnTransition:
	special EnsurePostHoFLegendaryCaveLocations
	call Route118_EventScript_ClearSouthernLandmark
	call_if_unset FLAG_RECEIVED_MEGA_RING, Route118_EventScript_HideTutorialJirachi
	call GabbyAndTy_EventScript_UpdateLocation
	call_if_eq VAR_SHOULD_END_ABNORMAL_WEATHER, 1, AbnormalWeather_EventScript_HideMapNamePopup
	call_if_eq VAR_ABNORMAL_WEATHER_LOCATION, ABNORMAL_WEATHER_ROUTE_118_EAST, AbnormalWeather_TryStartGroudonWeather
	call_if_eq VAR_ABNORMAL_WEATHER_LOCATION, ABNORMAL_WEATHER_ROUTE_118_WEST, AbnormalWeather_TryStartGroudonWeather
	end

@ Self-heal for saves where the Mega tutorial visit already registered
@ Southern Island: clear it unless the ship route is unlocked.
Route118_EventScript_ClearSouthernLandmark::
	goto_if_set FLAG_ENABLE_SHIP_SOUTHERN_ISLAND, Common_EventScript_NopReturn
	goto_if_eq VAR_MEGA_TUTORIAL_STATE, 3, Route118_EventScript_DoClearSouthernLandmark
	return

Route118_EventScript_DoClearSouthernLandmark::
	clearflag FLAG_LANDMARK_SOUTHERN_ISLAND
	return

Route118_OnLoad:
	special EnsurePostHoFLegendaryCaveLocations
	call_if_eq VAR_ABNORMAL_WEATHER_LOCATION, ABNORMAL_WEATHER_ROUTE_118_EAST, AbnormalWeather_EventScript_TryPlaceTilesRoute118East
	call_if_eq VAR_ABNORMAL_WEATHER_LOCATION, ABNORMAL_WEATHER_ROUTE_118_WEST, AbnormalWeather_EventScript_TryPlaceTilesRoute118West
	end

Route118_OnFrame:
	map_script_2 VAR_SHOULD_END_ABNORMAL_WEATHER, 1, AbnormalWeather_EventScript_EndEventAndCleanup_1
	map_script_2 VAR_MEGA_TUTORIAL_STATE, 5, Route118_EventScript_StevenFarewell
	.2byte 0

Route118_EventScript_GoodRodFisherman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_GOOD_ROD, Route118_EventScript_ReceivedGoodRod
	msgbox Route118_Text_YouAgreeGoodRodIsGood, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route118_EventScript_ReceiveGoodRod
	goto_if_eq VAR_RESULT, NO, Route118_EventScript_DeclineGoodRod
	end

Route118_EventScript_ReceiveGoodRod::
	msgbox Route118_Text_IdenticalMindsTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_GOOD_ROD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_GOOD_ROD
	msgbox Route118_Text_TryYourLuckFishing, MSGBOX_DEFAULT
	release
	end

Route118_EventScript_DeclineGoodRod::
	msgbox Route118_Text_DontYouLikeToFish, MSGBOX_DEFAULT
	release
	end

Route118_EventScript_ReceivedGoodRod::
	msgbox Route118_Text_TryCatchingMonWithGoodRod, MSGBOX_DEFAULT
	release
	end

Route118_EventScript_Girl::
	msgbox Route118_Text_CanCrossRiversWithSurf, MSGBOX_NPC
	end

Route118_EventScript_RouteSignMauville::
	msgbox Route118_Text_RouteSignMauville, MSGBOX_SIGN
	end

Route118_EventScript_RouteSign119::
	msgbox Route118_Text_RouteSign119, MSGBOX_SIGN
	end

Route118_EventScript_StevenTrigger0::
	lockall
	addobject LOCALID_ROUTE118_STEVEN
	setvar VAR_0x8008, 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	applymovement LOCALID_ROUTE118_STEVEN, Route118_Movement_StevenApproachLedge0
	waitmovement 0
	goto Route118_EventScript_StevenTrigger
	end

Route118_EventScript_StevenTrigger1::
	lockall
	addobject LOCALID_ROUTE118_STEVEN
	setvar VAR_0x8008, 1
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	goto Route118_EventScript_StevenTrigger
	end

Route118_EventScript_StevenTrigger2::
	lockall
	addobject LOCALID_ROUTE118_STEVEN
	setvar VAR_0x8008, 2
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	applymovement LOCALID_ROUTE118_STEVEN, Route118_Movement_StevenApproachLedge2
	waitmovement 0
	goto Route118_EventScript_StevenTrigger
	end

Route118_EventScript_HideTutorialJirachi::
	setflag FLAG_HIDE_MEGA_TUTORIAL_JIRACHI
	setflag FLAG_HIDE_MEGA_TUTORIAL_SOUTHERN
	return

Route118_EventScript_StevenTrigger::
	setvar VAR_MEGA_TUTORIAL_STATE, 0
	playse SE_LEDGE
	applymovement LOCALID_ROUTE118_STEVEN, Route118_Movement_StevenJumpLedge
	waitmovement 0
	delay 30
	msgbox Route118_Text_StevenQuestions, MSGBOX_DEFAULT
	closemessage
	delay 30
	playmoncry SPECIES_JIRACHI, CRY_MODE_NORMAL
	waitmoncry
	clearflag FLAG_HIDE_MEGA_TUTORIAL_JIRACHI
	addobject LOCALID_ROUTE118_JIRACHI
	applymovement LOCALID_ROUTE118_JIRACHI, Route118_Movement_JirachiApproach
	waitmovement 0
	call_if_eq VAR_0x8008, 0, Route118_EventScript_JirachiApproach0
	call_if_eq VAR_0x8008, 1, Route118_EventScript_JirachiApproach1
	call_if_eq VAR_0x8008, 2, Route118_EventScript_JirachiApproach2
	applymovement LOCALID_ROUTE118_STEVEN, Common_Movement_FaceRight
	waitmovement 0
	msgbox Route118_Text_StevenJirachi, MSGBOX_DEFAULT
	closemessage
	checkitemspace ITEM_MEGA_RING
	goto_if_eq VAR_RESULT, FALSE, Route118_EventScript_StevenPostpone
	checkitemspace ITEM_BERRY_POUCH
	goto_if_eq VAR_RESULT, FALSE, Route118_EventScript_StevenPostpone
	applymovement LOCALID_ROUTE118_STEVEN, Common_Movement_FaceDown
	waitmovement 0
	delay 30
	setfieldeffectargument 0, 1
	dofieldeffect FLDEFF_NPCFLY_OUT
	delay 15
	removeobject LOCALID_ROUTE118_STEVEN
	waitfieldeffect FLDEFF_NPCFLY_OUT
	delay 30
	fadescreen FADE_TO_BLACK
	setvar VAR_MEGA_TUTORIAL_STATE, 1
	clearflag FLAG_HIDE_MEGA_TUTORIAL_SOUTHERN
	warp MAP_SOUTHERN_ISLAND_EXTERIOR, 15, 7
	waitstate
	end

@ Runs from Route118_OnFrame after warping back from Southern Island.
@ Scripts do not continue past a warp, so the farewell cannot live in
@ SouthernIsland_Interior_EventScript_MegaTutorialWon.
Route118_EventScript_StevenFarewell::
	lockall
	setvar VAR_MEGA_TUTORIAL_STATE, 3
	addobject LOCALID_ROUTE118_STEVEN
	setobjectxy LOCALID_ROUTE118_STEVEN, 44, 10
	applymovement LOCALID_ROUTE118_STEVEN, Common_Movement_FaceDown
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox Route118_Text_StevenFarewell, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Route118_Movement_PlayerWatchStevenExit
	applymovement LOCALID_ROUTE118_STEVEN, Route118_Movement_StevenExit1
	waitmovement 0
	removeobject LOCALID_ROUTE118_STEVEN
	setflag FLAG_HIDE_ROUTE_118_STEVEN
	releaseall
	end

Route118_EventScript_JirachiApproach0::
	applymovement LOCALID_ROUTE118_JIRACHI, Route118_Movement_JirachiApproach0
	waitmovement 0
	return

Route118_EventScript_JirachiApproach1::
	applymovement LOCALID_ROUTE118_JIRACHI, Route118_Movement_JirachiApproach1
	waitmovement 0
	return

Route118_EventScript_JirachiApproach2::
	applymovement LOCALID_ROUTE118_JIRACHI, Route118_Movement_JirachiApproach2
	waitmovement 0
	return

Route118_EventScript_StevenPostpone::
	msgbox Route118_Text_StevenBagFull, MSGBOX_DEFAULT
	closemessage
	removeobject LOCALID_ROUTE118_JIRACHI
	call_if_eq VAR_0x8008, 0, Route118_EventScript_StevenExit0
	call_if_eq VAR_0x8008, 1, Route118_EventScript_StevenExit1
	call_if_eq VAR_0x8008, 2, Route118_EventScript_StevenExit2
	removeobject LOCALID_ROUTE118_STEVEN
	releaseall
	end

Route118_EventScript_StevenExit0::
	applymovement LOCALID_PLAYER, Route118_Movement_PlayerWatchStevenExit
	applymovement LOCALID_ROUTE118_STEVEN, Route118_Movement_StevenExit0
	waitmovement 0
	return

Route118_EventScript_StevenExit1::
	applymovement LOCALID_PLAYER, Route118_Movement_PlayerWatchStevenExit
	applymovement LOCALID_ROUTE118_STEVEN, Route118_Movement_StevenExit1
	waitmovement 0
	return

Route118_EventScript_StevenExit2::
	applymovement LOCALID_PLAYER, Route118_Movement_PlayerWatchStevenExit
	applymovement LOCALID_ROUTE118_STEVEN, Route118_Movement_StevenExit2
	waitmovement 0
	return

Route118_Movement_PlayerWatchStevenExit:
	delay_16
	walk_in_place_faster_right
	step_end

Route118_Movement_StevenApproachLedge0:
	walk_left
	step_end

Route118_Movement_StevenApproachLedge2:
	walk_right
	step_end

Route118_Movement_StevenJumpLedge:
	jump_2_down
	delay_16
	walk_down
	step_end

Route118_Movement_StevenExit0:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

Route118_Movement_StevenExit1:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

Route118_Movement_StevenExit2:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

Route118_Movement_JirachiApproach:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

Route118_Movement_JirachiApproach0:
	walk_left
	walk_left
	walk_left
	step_end

Route118_Movement_JirachiApproach1:
	walk_left
	walk_left
	step_end

Route118_Movement_JirachiApproach2:
	walk_left
	step_end

Route118_EventScript_Rose::
	trainerbattle_single TRAINER_ROSE_1, Route118_Text_RoseIntro, Route118_Text_RoseDefeat, Route118_EventScript_RegisterRose
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route118_EventScript_RematchRose
	msgbox Route118_Text_RosePostBattle, MSGBOX_DEFAULT
	release
	end

Route118_EventScript_RegisterRose::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route118_Text_RoseRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_ROSE_1
	release
	end

Route118_EventScript_RematchRose::
	trainerbattle_rematch TRAINER_ROSE_1, Route118_Text_RoseRematchIntro, Route118_Text_RoseRematchDefeat
	msgbox Route118_Text_RosePostRematch, MSGBOX_AUTOCLOSE
	end

Route118_EventScript_Barny::
	trainerbattle_single TRAINER_BARNY, Route118_Text_BarnyIntro, Route118_Text_BarnyDefeat
	msgbox Route118_Text_BarnyPostBattle, MSGBOX_AUTOCLOSE
	end

Route118_EventScript_Wade::
	trainerbattle_single TRAINER_WADE, Route118_Text_WadeIntro, Route118_Text_WadeDefeat
	msgbox Route118_Text_WadePostBattle, MSGBOX_AUTOCLOSE
	end

Route118_EventScript_Dalton::
	trainerbattle_single TRAINER_DALTON_1, Route118_Text_DaltonIntro, Route118_Text_DaltonDefeat, Route118_EventScript_RegisterDalton
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route118_EventScript_RematchDalton
	msgbox Route118_Text_DaltonPostBattle, MSGBOX_DEFAULT
	release
	end

Route118_EventScript_RegisterDalton::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route118_Text_DaltonRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_DALTON_1
	release
	end

Route118_EventScript_RematchDalton::
	trainerbattle_rematch TRAINER_DALTON_1, Route118_Text_DaltonRematchIntro, Route118_Text_DaltonRematchDefeat
	msgbox Route118_Text_DaltonPostRematch, MSGBOX_AUTOCLOSE
	end

Route118_EventScript_Perry::
	trainerbattle_single TRAINER_PERRY, Route118_Text_PerryIntro, Route118_Text_PerryDefeat
	msgbox Route118_Text_PerryPostBattle, MSGBOX_AUTOCLOSE
	end

Route118_EventScript_Chester::
	trainerbattle_single TRAINER_CHESTER, Route118_Text_ChesterIntro, Route118_Text_ChesterDefeat
	msgbox Route118_Text_ChesterPostBattle, MSGBOX_AUTOCLOSE
	end

Route118_EventScript_Deandre::
	trainerbattle_single TRAINER_DEANDRE, Route118_Text_DeandreIntro, Route118_Text_DeandreDefeat
	msgbox Route118_Text_DeandrePostBattle, MSGBOX_AUTOCLOSE
	end

Route118_Text_StevenQuestions:
	.string "ダイゴ『やあ {PLAYER}{KUN}!\pムロタウンの 洞窟で 会った\nダイゴだよ!\pあれから 君は どれだけ\nたくさんの ポケモンに 出会ったかな?\pこの 広い 世界には\nさまざまな ポケモンが いるんだ\p好きな タイプの ポケモン ばかりを\n育てるのも いいだろう\pあるいは いろんな タイプの ポケモンを\n育てるのも 楽しい だろう……\p君は ポケモン トレーナーとして\nどう 考えてる?\pボクが 気にする ことじゃない けどね\pじゃあ\nまた 会えると いいね$"

Route118_Text_StevenJirachi:
	.string "ダイゴ『……ん? 袖を 引っ張る\nキミは 誰だい?\pボク達に どこかに 案内したい\nみたいだ\p{PLAYER}{KUN}も 一緒に 来てくれ\nこの子が 助けを 求めている みたいだ\p…… よし 行こう!$"

Route118_Text_StevenBagFull:
	.string "ダイゴ『……と 思ったけど\nなんだろうか……\pなにか 胸騒ぎが するな……\nボクの 予感は よく 当たるんだ\p悪いことは いわない バッグを\n整理してくることを おすすめ するよ\p準備が ととのったら\nまた ここへ 来ておくれ$"

Route118_Text_StevenFarewell:
	.string "ダイゴ『お疲れ様 {PLAYER}{KUN}\n今回の キミの 活躍 期待以上 だったよ\pキミたちの 力が あれば この先に\n続く 119番道路も さらに その先にある\pヒワマキシティの ジムだって\n乗り越えられる かもしれないな\p次に 会ったときの キミは\nどれだけ 成長しているんだろう\p…… とっても 楽しみだよ\nじゃ またね {PLAYER}{KUN}$"

Route118_Text_YouAgreeGoodRodIsGood:
	.string "うむ!\nいいつりざおは 本当に いいよ!\p君も そう 思うでしょ?"
	.string ""
	.string "$"

Route118_Text_IdenticalMindsTakeThis:
	.string "うむ!\n君とは 気が 合うよ!\pうむ!\nいいつりざおを あげよう!"
	.string ""
	.string ""
	.string "$"

Route118_Text_TryYourLuckFishing:
	.string "水の ある ところなら\nどこでも 釣りを すると いいよ!"
	.string "$"

Route118_Text_DontYouLikeToFish:
	.string "釣りは 嫌い かい?$"

Route118_Text_TryCatchingMonWithGoodRod:
	.string "いいつりざおで\nいろんな ポケモンを 釣ると いいよ!"
	.string "$"

Route118_Text_CanCrossRiversWithSurf:
	.string "船を 持って いなくても\nなみのりを 覚えた ポケモンが いれば\l海や 川を わたって いけちゃうの!\pポケモンって たのもしーい!"
	.string ""
	.string ""
	.string ""
	.string "$"

Route118_Text_RouteSignMauville:
	.string "ここは 118番 道路\n{LEFT_ARROW} キンセツシティ"
	.string "$"

Route118_Text_RouteSign119:
	.string "ここは 118番 道路\n{UP_ARROW} 119番 道路"
	.string "$"
