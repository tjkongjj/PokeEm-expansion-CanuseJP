LittlerootTown_BrendansHouse_1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, LittlerootTown_BrendansHouse_1F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, LittlerootTown_BrendansHouse_1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LittlerootTown_BrendansHouse_1F_OnFrame
	.byte 0

LittlerootTown_BrendansHouse_1F_OnLoad:
	call_if_lt VAR_LITTLEROOT_INTRO_STATE, 6, LittlerootTown_BrendansHouse_1F_EventScript_SetMovingBoxes
	call_if_set FLAG_RECEIVED_RUNNING_SHOES, LittlerootTown_BrendansHouse_1F_EventScript_CheckShowShoesManual
	end

LittlerootTown_BrendansHouse_1F_EventScript_SetMovingBoxes::
	setmetatile 5, 4, METATILE_BrendansMaysHouse_MovingBox_Open, TRUE
	setmetatile 5, 2, METATILE_BrendansMaysHouse_MovingBox_Closed, TRUE
	return

LittlerootTown_BrendansHouse_1F_EventScript_CheckShowShoesManual::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, LittlerootTown_BrendansHouse_1F_EventScript_ShowRunningShoesManual
	return

LittlerootTown_BrendansHouse_1F_EventScript_ShowRunningShoesManual::
	setmetatile 3, 7, METATILE_BrendansMaysHouse_BookOnTable, TRUE
	return

LittlerootTown_BrendansHouse_1F_OnTransition:
	call_if_eq VAR_LITTLEROOT_INTRO_STATE, 3, LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToDoor
	call_if_eq VAR_LITTLEROOT_INTRO_STATE, 5, LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToStairs
	call_if_eq VAR_LITTLEROOT_INTRO_STATE, 6, LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToTV
	end

LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToStairs::
	setobjectxyperm LOCALID_PLAYERS_HOUSE_1F_MOM, 8, 4
	setobjectmovementtype LOCALID_PLAYERS_HOUSE_1F_MOM, MOVEMENT_TYPE_FACE_UP
	return

LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToTV::
	setobjectxyperm LOCALID_PLAYERS_HOUSE_1F_MOM, 4, 5
	setobjectmovementtype LOCALID_PLAYERS_HOUSE_1F_MOM, MOVEMENT_TYPE_FACE_UP
	return

LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToDoor::
	setobjectxyperm LOCALID_PLAYERS_HOUSE_1F_MOM, 9, 8
	setobjectmovementtype LOCALID_PLAYERS_HOUSE_1F_MOM, MOVEMENT_TYPE_FACE_UP
	return

@ Many of the below scripts have no gender check because they assume youre in the correct house
@ The below SS Ticket script uses Mays house state by accident(?), but theyre both set identically after the intro
LittlerootTown_BrendansHouse_1F_OnFrame:
	map_script_2 VAR_LITTLEROOT_INTRO_STATE, 3, LittlerootTown_BrendansHouse_1F_EventScript_EnterHouseMovingIn
	map_script_2 VAR_LITTLEROOT_INTRO_STATE, 5, LittlerootTown_BrendansHouse_1F_EventScript_GoUpstairsToSetClock
	map_script_2 VAR_LITTLEROOT_INTRO_STATE, 6, LittlerootTown_BrendansHouse_1F_EventScript_PetalburgGymReport
	map_script_2 VAR_LITTLEROOT_HOUSES_STATE_MAY, 1, LittlerootTown_BrendansHouse_1F_EventScript_YoureNewNeighbor
	map_script_2 VAR_LITTLEROOT_HOUSES_STATE_MAY, 3, PlayersHouse_1F_EventScript_GetSSTicketAndSeeLatiTV
	.2byte 0

LittlerootTown_BrendansHouse_1F_EventScript_GoUpstairsToSetClock::
	lockall
	msgbox PlayersHouse_1F_Text_GoSetTheClock, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, LittlerootTown_BrendansHouse_1F_Movement_PushTowardStairs
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, LittlerootTown_BrendansHouse_1F_Movement_PushTowardStairs
	waitmovement 0
	warp MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F, 7, 1
	waitstate
	releaseall
	end

LittlerootTown_BrendansHouse_1F_Movement_PushTowardStairs:
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_EventScript_EnterHouseMovingIn::
	lockall
	setvar VAR_0x8004, LOCALID_PLAYERS_HOUSE_1F_MOM
	setvar VAR_0x8005, MALE
	goto PlayersHouse_1F_EventScript_EnterHouseMovingIn
	end

LittlerootTown_BrendansHouse_1F_EventScript_PetalburgGymReport::
	lockall
	setvar VAR_0x8004, MALE
	setvar VAR_0x8005, LOCALID_PLAYERS_HOUSE_1F_MOM
	goto PlayersHouse_1F_EventScript_PetalburgGymReportMale
	end

LittlerootTown_BrendansHouse_1F_EventScript_YoureNewNeighbor::
	lockall
	playse SE_PIN
	applymovement LOCALID_RIVALS_HOUSE_1F_MOM, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RIVALS_HOUSE_1F_MOM, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_RIVALS_HOUSE_1F_MOM, LittlerootTown_BrendansHouse_1F_Movement_RivalMomApproach
	waitmovement 0
	special GetRivalSonDaughterString
	msgbox RivalsHouse_1F_Text_OhYoureTheNewNeighbor, MSGBOX_DEFAULT
	setflag FLAG_MET_RIVAL_MOM
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 2
	releaseall
	end

LittlerootTown_BrendansHouse_1F_Movement_RivalMomApproach:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

LittlerootTown_BrendansHouse_1F_EventScript_GoSeeRoom::
	lockall
	setvar VAR_0x8004, LOCALID_PLAYERS_HOUSE_1F_MOM
	setvar VAR_0x8005, MALE
	applymovement VAR_0x8004, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto PlayersHouse_1F_EventScript_MomGoSeeRoom
	end

LittlerootTown_BrendansHouse_1F_EventScript_MeetRival0::
	lockall
	setvar VAR_0x8008, 0
	goto LittlerootTown_BrendansHouse_1F_EventScript_MeetRival
	end

LittlerootTown_BrendansHouse_1F_EventScript_MeetRival1::
	lockall
	setvar VAR_0x8008, 1
	goto LittlerootTown_BrendansHouse_1F_EventScript_MeetRival
	end

LittlerootTown_BrendansHouse_1F_EventScript_MeetRival2::
	lockall
	setvar VAR_0x8008, 2
	goto LittlerootTown_BrendansHouse_1F_EventScript_MeetRival
	end

LittlerootTown_BrendansHouse_1F_EventScript_MeetRival::
	playse SE_EXIT
	delay 10
	addobject LOCALID_RIVALS_HOUSE_1F_RIVAL
	delay 30
	playse SE_PIN
	applymovement LOCALID_RIVALS_HOUSE_1F_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RIVALS_HOUSE_1F_RIVAL, Common_Movement_Delay48
	waitmovement 0
	call_if_ne VAR_0x8008, 1, LittlerootTown_BrendansHouse_1F_EventScript_PlayerFaceBrendan
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	call_if_eq VAR_0x8008, 0, LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer0
	call_if_eq VAR_0x8008, 1, LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer1
	call_if_eq VAR_0x8008, 2, LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer2
	msgbox RivalsHouse_1F_Text_BrendanWhoAreYou, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8008, 0, LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs0
	call_if_eq VAR_0x8008, 1, LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs1
	call_if_eq VAR_0x8008, 2, LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs2
	playse SE_EXIT
	removeobject LOCALID_RIVALS_HOUSE_1F_RIVAL
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_BRENDAN
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_POKE_BALL
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM
	delay 30
	setvar VAR_LITTLEROOT_RIVAL_STATE, 3
	setvar VAR_LITTLEROOT_TOWN_STATE, 1
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

LittlerootTown_BrendansHouse_1F_EventScript_PlayerFaceBrendan::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer0::
	applymovement LOCALID_RIVALS_HOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer0
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer1::
	applymovement LOCALID_RIVALS_HOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer1
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer2::
	applymovement LOCALID_RIVALS_HOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer2
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer0:
	walk_in_place_faster_left
	walk_left
	walk_in_place_faster_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer1:
	walk_up
	walk_up
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer2:
	walk_in_place_faster_right
	walk_right
	walk_in_place_faster_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs0::
	applymovement LOCALID_PLAYER, LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit0
	applymovement LOCALID_RIVALS_HOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs0
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs1::
	applymovement LOCALID_PLAYER, LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit1
	applymovement LOCALID_RIVALS_HOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs1
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs2::
	applymovement LOCALID_PLAYER, LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit2
	applymovement LOCALID_RIVALS_HOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs2
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit0:
	delay_16
	delay_8
	walk_in_place_faster_right
	step_end

LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit1:
	delay_16
	delay_8
	walk_in_place_faster_right
	delay_16
	delay_16
	walk_in_place_faster_up
	step_end

LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit2:
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs0:
	walk_in_place_faster_right
	walk_right
	walk_in_place_faster_up
	walk_up
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs1:
	walk_in_place_faster_right
	walk_right
	walk_in_place_faster_up
	walk_up
	walk_up
	walk_in_place_faster_left
	walk_left
	walk_in_place_faster_up
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs2:
	walk_in_place_faster_left
	walk_left
	walk_in_place_faster_up
	walk_up
	walk_up
	step_end

PlayersHouse_1F_Text_IsntItNiceInHere:
	.string "ママ『ほら {PLAYER}!\n"
	.string "{JPN}お家の 中も 素敵 でしょ!$"

PlayersHouse_1F_Text_MoversPokemonGoSetClock:
	.string "お家の 片付けは\n"
	.string "{JPN}引越し屋さんの ポケモンが\l"
	.string "{JPN}手伝って くれるから 楽ちんね!\p"
	.string "{JPN}{PLAYER}も 2階に ある\n"
	.string "{JPN}自分の お部屋に 行ってごらん!\p"
	.string "{JPN}パパが 引越しの お祝いに\n"
	.string "{JPN}買ってくれた 時計が あるから\l"
	.string "{JPN}時間を 合わせて おきなさいよ$"

PlayersHouse_1F_Text_ArentYouInterestedInRoom:
	.string "ママ『{PLAYER}\p"
	.string "{JPN}自分の 部屋を 見てこないの?$"

PlayersHouse_1F_Text_GoSetTheClock:
	.string "ママ『{PLAYER}\p"
	.string "{JPN}お部屋の 時計 合わせてきて$"

PlayersHouse_1F_Text_OhComeQuickly:
	.string "ママ『……あ! {PLAYER}! {PLAYER}!\n"
	.string "{JPN}早く こっちに いらっしゃい!$"

PlayersHouse_1F_Text_MaybeDadWillBeOn:
	.string "ママ『トウカの ジムが 映ってるわ\n"
	.string "{JPN}パパが 出るかもよ!!$"

PlayersHouse_1F_Text_ItsOverWeMissedHim:
	.string "ママ『あらら…… 終わっちゃった\p"
	.string "{JPN}パパが 出てたみたい だったのに 残念ね$"

PlayersHouse_1F_Text_GoIntroduceYourselfNextDoor:
	.string "……あ そうそう! この町 には\n"
	.string "{JPN}オダマキ博士 っていう\l"
	.string "{JPN}パパの お友達が いるの\p"
	.string "{JPN}博士の 家は お隣 だから\n"
	.string "{JPN}きちんと 挨拶 してくると いいわ!$"

PlayersHouse_1F_Text_SeeYouHoney:
	.string "ママ『行ってらっしゃい!$"

PlayersHouse_1F_Text_DidYouMeetProfBirch:
	.string "ママ『オダマキ博士 には 会えたの?$"

PlayersHouse_1F_Text_YouShouldRestABit:
	.string "ママ『どう? {PLAYER}\n"
	.string "{JPN}少し 疲れたんじゃ ないかしら?\p"
	.string "{JPN}お家で 休んでいくと いいわ$"

PlayersHouse_1F_Text_TakeCareHoney:
	.string "ママ『じゃあ 気をつけてね!$"

PlayersHouse_1F_Text_GotDadsBadgeHeresSomethingFromMom:
	.string "ママ『あら\n"
	.string "{JPN}その バッジ パパから 貰ったの!?\p"
	.string "{JPN}じゃあ ママも これ あげようかな$"

PlayersHouse_1F_Text_DontPushYourselfTooHard:
	.string "あんまり 無理は しないでね\n"
	.string "{JPN}何か あれば 帰って くればいいから\p"
	.string "{JPN}じゃあ 頑張ってね!$"

PlayersHouse_1F_Text_IsThatAPokenav:
	.string "ママ『なあに それ? ポケナビ?\n"
	.string "{JPN}デボンの 人から いただいたの?\p"
	.string "{JPN}じゃあ ママの ことも\n"
	.string "{JPN}登録して 貰っちゃおうかな!\p"
	.string "{JPN}…… …… ……$"

PlayersHouse_1F_Text_RegisteredMom:
	.string "ママを\n"
	.string "{JPN}ポケナビに 登録 した!$"

PlayersHouse_1F_Text_Vigoroth1:
	.string "ふぎーっ$"

PlayersHouse_1F_Text_Vigoroth2:
	.string "ふごっ ふご ふご……$"

PlayersHouse_1F_Text_ReportFromPetalburgGym:
	.string "インタビュアー『…… 以上\n"
	.string "{JPN}トウカジムの 前 からでした!$"

PlayersHouse_1F_Text_TheresAMovieOnTV:
	.string "テレビで 映画を やってる!\p"
	.string "{JPN}大人と 子供が 二人 並んで\n"
	.string "{JPN}大きな ピアノの 上で 踊ってる!\p"
	.string "{JPN}もう 行かなきゃ!$"

PlayersHouse_1F_Text_RunningShoesManual:
	.string "ランニングシューズの\n"
	.string "{JPN}説明書が ある!\p"
	.string "{JPN}「ランニングシューズは\n"
	.string "{JPN} Bボタンを 押すことで 今までよりも\l"
	.string "{JPN} 速く 走れるように なります!\p"
	.string "{JPN} ランニングシューズを 履いて\n"
	.string "{JPN} 思いっきり 外を 走ろう!」$"

PlayersHouse_1F_Text_TicketFromBrineyCameForYou:
	.string "パパ『ん?\n"
	.string "{JPN}{PLAYER}じゃ ないか!\p"
	.string "{JPN}久しぶりに 顔を 見たが\n"
	.string "{JPN}どこか 逞しくなった……\l"
	.string "{JPN}そんな 感じ だな\p"
	.string "{JPN}……おっと そうだった\n"
	.string "{JPN}ハギさん という 人から\l"
	.string "{JPN}お前宛てに 何か 届いていたぞ!$"

PlayersHouse_1F_Text_PortsInSlateportLilycove:
	.string "パパ『船のチケットか……\p"
	.string "{JPN}船に 乗るなら カイナか ミナモに\n"
	.string "{JPN}船乗り場が あったよな$"

PlayersHouse_1F_Text_BetterGetBackToGym:
	.string "では 私は\n"
	.string "{JPN}トウカの ジムに 戻るよ\p"
	.string "{JPN}ママ\n"
	.string "{JPN}家のこと 頼んだよ$"

PlayersHouse_1F_Text_DadShouldStayLonger:
	.string "ママ『パパったら\n"
	.string "{JPN}久しぶりに 帰って 来たのに\l"
	.string "{JPN}ポケモンの 話 ばっかり!\p"
	.string "{JPN}もっと ゆっくり すれば いいのにね!$"

PlayersHouse_1F_Text_IsThatABreakingStory:
	.string "ママ『何かの ニュース かしら?$"

PlayersHouse_1F_Text_LatiEmergencyNewsFlash:
	.string "臨時 ニュース です\p"
	.string "{JPN}ホウエン地方の 各地で\n"
	.string "{JPN}……色の ポケモンが 飛んでいた\l"
	.string "{JPN}という 情報が 寄せられています\p"
	.string "{JPN}今のところ 正体は\n"
	.string "{JPN}分かって いない ようです……\p"
	.string "{JPN}では 引き続き\n"
	.string "{JPN}映画を お楽しみ ください$"

PlayersHouse_1F_Text_WhatColorDidTheySay:
	.string "ママ『ねえ ねえ {PLAYER}\n"
	.string "{JPN}今の ニュース\l"
	.string "{JPN}何色の ポケモンって 言ってたの?$"

PlayersHouse_1F_Text_StillUnknownPokemon:
	.string "ママ『へえー まだまだ\n"
	.string "{JPN}知られていない ポケモンは いるのねえ$"
