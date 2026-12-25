Route119_WeatherInstitute_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route119_WeatherInstitute_2F_OnTransition
	.byte 0

Route119_WeatherInstitute_2F_OnTransition:
	call_if_eq VAR_WEATHER_INSTITUTE_STATE, 0, Route119_WeatherInstitute_2F_EventScript_SetScientistPosAquaHere
	call_if_eq VAR_WEATHER_INSTITUTE_STATE, 1, Route119_WeatherInstitute_2F_EventScript_SetScientistPosAquaGone
	call_if_set FLAG_SYS_GAME_CLEAR, Route119_WeatherInstitute_2F_EventScript_SetScientistPosGameClear
	call_if_unset FLAG_SYS_GAME_CLEAR, Route119_WeatherInstitute_2F_EventScript_HideCastformGiver
	call_if_set FLAG_SYS_GAME_CLEAR, Route119_WeatherInstitute_2F_EventScript_ShowCastformGiver
	end

@ The additional Castform giver only appears after the Hall of Fame.
Route119_WeatherInstitute_2F_EventScript_HideCastformGiver::
	removeobject LOCALID_WEATHER_INSTITUTE_2F_CASTFORM_GIVER
	return

Route119_WeatherInstitute_2F_EventScript_ShowCastformGiver::
	addobject LOCALID_WEATHER_INSTITUTE_2F_CASTFORM_GIVER
	return

Route119_WeatherInstitute_2F_EventScript_SetScientistPosAquaHere::
	setobjectxyperm LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, 1, 6
	setobjectmovementtype LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, MOVEMENT_TYPE_FACE_RIGHT
	return

Route119_WeatherInstitute_2F_EventScript_SetScientistPosAquaGone::
	setobjectxyperm LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, 4, 6
	setobjectmovementtype LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, MOVEMENT_TYPE_FACE_RIGHT
	return

Route119_WeatherInstitute_2F_EventScript_SetScientistPosGameClear::
	setobjectxyperm LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, 2, 2
	setobjectmovementtype LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, MOVEMENT_TYPE_FACE_UP
	return

Route119_WeatherInstitute_2F_EventScript_Grunt5::
	trainerbattle_single TRAINER_GRUNT_WEATHER_INST_5, Route119_WeatherInstitute_2F_Text_Grunt5Intro, Route119_WeatherInstitute_2F_Text_Grunt5Defeat
	msgbox Route119_WeatherInstitute_2F_Text_Grunt5PostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_2F_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_WEATHER_INST_2, Route119_WeatherInstitute_2F_Text_Grunt2Intro, Route119_WeatherInstitute_2F_Text_Grunt2Defeat
	msgbox Route119_WeatherInstitute_2F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_2F_EventScript_Grunt3::
	trainerbattle_single TRAINER_GRUNT_WEATHER_INST_3, Route119_WeatherInstitute_2F_Text_Grunt3Intro, Route119_WeatherInstitute_2F_Text_Grunt3Defeat
	msgbox Route119_WeatherInstitute_2F_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_2F_EventScript_Shelly::
	trainerbattle_single TRAINER_SHELLY_WEATHER_INSTITUTE, Route119_WeatherInstitute_2F_Text_ShellyIntro, Route119_WeatherInstitute_2F_Text_ShellyDefeat, Route119_WeatherInstitute_2F_EventScript_ShellyDefeated
	msgbox Route119_WeatherInstitute_2F_Text_ShellyPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_2F_EventScript_ShellyDefeated::
	msgbox Route119_WeatherInstitute_2F_Text_ShellyPostBattle, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_WEATHER_INSTITUTE_2F_GRUNT_3
	applymovement LOCALID_WEATHER_INSTITUTE_2F_GRUNT_3, Route119_WeatherInstitute_2F_Movement_GruntApproachShelly
	applymovement LOCALID_PLAYER, Route119_WeatherInstitute_2F_Movement_ShovePlayerOutOfWay
	waitmovement 0
	msgbox Route119_WeatherInstitute_2F_Text_TeamMagmaJustPassedBy, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_WEATHER_INSTITUTE_2F_SHELLY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_WEATHER_INSTITUTE_2F_SHELLY, Common_Movement_Delay48
	waitmovement 0
	msgbox Route119_WeatherInstitute_2F_Text_WeHaveToHurryToMtPyre, MSGBOX_DEFAULT
	closemessage
	setvar VAR_WEATHER_INSTITUTE_STATE, 1
	clearflag FLAG_HIDE_WEATHER_INSTITUTE_2F_WORKERS
	fadedefaultbgm
	fadescreen FADE_TO_BLACK
	setflag FLAG_HIDE_ROUTE_119_TEAM_AQUA
	setflag FLAG_HIDE_WEATHER_INSTITUTE_2F_AQUA_GRUNT_M
	removeobject LOCALID_WEATHER_INSTITUTE_2F_GRUNT_1
	removeobject LOCALID_WEATHER_INSTITUTE_2F_GRUNT_2
	removeobject LOCALID_WEATHER_INSTITUTE_2F_SHELLY
	removeobject LOCALID_WEATHER_INSTITUTE_2F_GRUNT_4
	removeobject LOCALID_WEATHER_INSTITUTE_2F_GRUNT_3
	applymovement LOCALID_PLAYER, Route119_WeatherInstitute_2F_Movement_PlayerReturnToPosition
	waitmovement 0
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, Route119_WeatherInstitute_2F_Movement_ScientistApproachPlayer
	waitmovement 0
	copyobjectxytoperm LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST
	goto Route119_WeatherInstitute_2F_EventScript_ReceiveCastform
	end

Route119_WeatherInstitute_2F_EventScript_ReceiveCastform::
	msgbox Route119_WeatherInstitute_2F_Text_ThanksPleaseTakePokemon, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CASTFORM_NORMAL
	givemon SPECIES_CASTFORM_NORMAL, 25, ITEM_MYSTIC_WATER
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, Route119_WeatherInstitute_2F_EventScript_ReceiveCastformParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Route119_WeatherInstitute_2F_EventScript_ReceiveCastformPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

Route119_WeatherInstitute_2F_EventScript_ReceiveCastformParty::
	call Route119_WeatherInstitute_2F_EventScript_ReceivedCastformFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route119_WeatherInstitute_2F_EventScript_ExplainCastform
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto Route119_WeatherInstitute_2F_EventScript_ExplainCastform
	end

Route119_WeatherInstitute_2F_EventScript_ReceiveCastformPC::
	call Route119_WeatherInstitute_2F_EventScript_ReceivedCastformFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route119_WeatherInstitute_2F_EventScript_SendCastformToPC
	call Common_EventScript_NameReceivedBoxMon
	goto Route119_WeatherInstitute_2F_EventScript_SendCastformToPC
	end

Route119_WeatherInstitute_2F_EventScript_SendCastformToPC::
	call Common_EventScript_TransferredToPC
	goto Route119_WeatherInstitute_2F_EventScript_ExplainCastform
	end

Route119_WeatherInstitute_2F_EventScript_ReceivedCastformFanfare::
	playfanfare MUS_OBTAIN_ITEM
	message Route119_WeatherInstitute_2F_Text_PlayerReceivedCastform
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_CASTFORM_NORMAL
	return

Route119_WeatherInstitute_2F_EventScript_ExplainCastform::
	msgbox Route119_WeatherInstitute_2F_Text_PokemonChangesWithWeather, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_CASTFORM
	goto_if_unset FLAG_RECEIVED_FLYINIUM_Z, Route119_WeatherInstitute_2F_EventScript_GiveFlyiniumZ
	release
	end

Route119_WeatherInstitute_2F_EventScript_GiveFlyiniumZ::
	msgbox Route119_WeatherInstitute_2F_Text_GiveFlyiniumZ, MSGBOX_DEFAULT
	giveitem ITEM_FLYINIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_FLYINIUM_Z
	release
	end

Route119_WeatherInstitute_2F_Text_GiveFlyiniumZ:
	.string "{JPN}研究所を 守ってくれた\nお礼に ヒコウZも どうぞ$"


@ Post-Hall-of-Fame Castform giver: repeatedly offers another Castform.
@ Declining the offer simply ends the conversation.
Route119_WeatherInstitute_2F_EventScript_CastformGiver::
	lock
	faceplayer
	goto Route119_WeatherInstitute_2F_EventScript_OfferCastformAgain
	end

Route119_WeatherInstitute_2F_EventScript_ScientistMentionWeather::
	goto_if_set FLAG_SYS_GAME_CLEAR, Route119_WeatherInstitute_2F_EventScript_TryStartAbnormalWeather
	msgbox Route119_WeatherInstitute_2F_Text_ChangingWeatherRidiculous, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_OfferCastformAgain::
	msgbox Route119_WeatherInstitute_2F_Text_OfferCastformAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route119_WeatherInstitute_2F_EventScript_ReceiveCastformAgain
	release
	end

Route119_WeatherInstitute_2F_EventScript_ReceiveCastformAgain::
	msgbox Route119_WeatherInstitute_2F_Text_TakeCastformAgain, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CASTFORM_NORMAL
	givemon SPECIES_CASTFORM_NORMAL, 25, ITEM_MYSTIC_WATER
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, Route119_WeatherInstitute_2F_EventScript_ReceiveCastformParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Route119_WeatherInstitute_2F_EventScript_ReceiveCastformPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

Route119_WeatherInstitute_2F_EventScript_TryStartAbnormalWeather::
	goto_if_set FLAG_SYS_GAME_CLEAR, Route119_WeatherInstitute_2F_EventScript_LegendaryCavesPostHoF
	setvar VAR_0x8004, 0
	call_if_set FLAG_DEFEATED_KYOGRE, Route119_WeatherInstitute_2F_EventScript_LegendaryDefeated
	call_if_set FLAG_DEFEATED_GROUDON, Route119_WeatherInstitute_2F_EventScript_LegendaryDefeated
	goto_if_eq VAR_0x8004, 2, Route119_WeatherInstitute_2F_EventScript_NoAbnormalWeather  @ Both defeated
	call_if_unset FLAG_TEMP_2, Route119_WeatherInstitute_2F_EventScript_CreateAbnormalWeather
	specialvar VAR_RESULT, GetAbnormalWeatherMapNameAndType
	goto_if_eq VAR_RESULT, 1, Route119_WeatherInstitute_2F_EventScript_KyogreWeather
	msgbox Route119_WeatherInstitute_2F_Text_GroudonWeather, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_LegendaryCavesPostHoF::
	special GetPostHoFLegendaryCaveMapNames
	goto_if_unset FLAG_DAILY_GROUDON_DONE, Route119_WeatherInstitute_2F_EventScript_GroudonWeatherPostHoF
	goto_if_unset FLAG_DAILY_KYOGRE_DONE, Route119_WeatherInstitute_2F_EventScript_KyogreOnlyWeatherPostHoF
	msgbox Route119_WeatherInstitute_2F_Text_NoLegendaryWeatherPostHoF, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_GroudonWeatherPostHoF::
	goto_if_unset FLAG_DAILY_KYOGRE_DONE, Route119_WeatherInstitute_2F_EventScript_BothWeatherPostHoF
	msgbox Route119_WeatherInstitute_2F_Text_GroudonOnlyWeatherPostHoF, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_BothWeatherPostHoF::
	msgbox Route119_WeatherInstitute_2F_Text_LegendaryCavesPostHoF, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_KyogreOnlyWeatherPostHoF::
	msgbox Route119_WeatherInstitute_2F_Text_KyogreOnlyWeatherPostHoF, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_KyogreWeather::
	msgbox Route119_WeatherInstitute_2F_Text_KyogreWeather, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_CreateAbnormalWeather::
	special CreateAbnormalWeatherEvent
	setflag FLAG_TEMP_2
	return

Route119_WeatherInstitute_2F_EventScript_LegendaryDefeated::
	addvar VAR_0x8004, 1
	return

Route119_WeatherInstitute_2F_EventScript_NoAbnormalWeather::
	msgbox Route119_WeatherInstitute_2F_Text_NoAbnormalWeather, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_Movement_GruntApproachShelly:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

Route119_WeatherInstitute_2F_Movement_ShovePlayerOutOfWay:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	ride_water_current_up
	walk_in_place_faster_down
	step_end

Route119_WeatherInstitute_2F_Movement_PlayerReturnToPosition:
	slide_down
	walk_in_place_faster_left
	step_end

Route119_WeatherInstitute_2F_Movement_ScientistApproachPlayer:
	walk_right
	walk_right
	walk_right
	step_end

Route119_WeatherInstitute_2F_EventScript_WeatherScientist::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_CASTFORM, Route119_WeatherInstitute_2F_EventScript_CheckFlyiniumZ
	goto Route119_WeatherInstitute_2F_EventScript_ReceiveCastform
	end

Route119_WeatherInstitute_2F_EventScript_CheckFlyiniumZ::
	goto_if_unset FLAG_RECEIVED_FLYINIUM_Z, Route119_WeatherInstitute_2F_EventScript_GiveFlyiniumZ
	goto Route119_WeatherInstitute_2F_EventScript_ScientistMentionWeather
	end


Route119_WeatherInstitute_2F_Text_Grunt2Intro:
	.string "この 研究所で 生み出された\nポケモンは 天気と 関係ある って\l聞いたから いただきに 来たのさ!"
	.string ""
	.string "$"

Route119_WeatherInstitute_2F_Text_Grunt2Defeat:
	.string "こんな 子供に 邪魔 されるのか!?$"

Route119_WeatherInstitute_2F_Text_Grunt2PostBattle:
	.string "ここで 生み出された ポケモンが\nもし 天気を 自由に 操れるなら\l絶対 アクア団に 必要 だぜ!"
	.string ""
	.string "$"

Route119_WeatherInstitute_2F_Text_Grunt3Intro:
	.string "おれたち アクア団!\n珍しい ものが ある ところなら\lどこにでも 現れる!"
	.string ""
	.string "$"

Route119_WeatherInstitute_2F_Text_Grunt3Defeat:
	.string "こいつは 参った!$"

Route119_WeatherInstitute_2F_Text_Grunt3PostBattle:
	.string "アクア団の 理想を 知らないくせに\n邪魔 するんじゃ ないよ!"
	.string ""
	.string "$"

Route119_WeatherInstitute_2F_Text_Grunt5Intro:
	.string "あなたも 天気に 関係のある\nポケモンを 探しに 来たの?\pだめよ!\nあたしたちが 先に いただくんだから!"
	.string ""
	.string ""
	.string "$"

Route119_WeatherInstitute_2F_Text_Grunt5Defeat:
	.string "んもー ポケモンがー$"

Route119_WeatherInstitute_2F_Text_Grunt5PostBattle:
	.string "ふん いいさ!\pあたしたちが 本当に 欲しいのは\nもっと 他に…… イヒヒヒ"
	.string ""
	.string ""
	.string "$"

Route119_WeatherInstitute_2F_Text_ShellyIntro:
	.string "オーッホッホ!\p我々 アクア団の\n邪魔を しようと いうの!?\pもう 怖いもの知らず といおうか\nただの 愚か者と いおうか……\pかわいすぎて 憎らしく なっちゃう!\nやっつけて あげるわね!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

Route119_WeatherInstitute_2F_Text_ShellyDefeat:
	.string "オーッホッホ!\n強くて 憎らしく なっちゃうわ!"
	.string "$"

Route119_WeatherInstitute_2F_Text_ShellyPostBattle:
	.string "マグマ団 だけでも 目障り なのに\nあなた どうして わたしたちの 周りを\lチョロチョロ 嗅ぎ回って いるの!"
	.string ""
	.string ""
	.string "$"

Route119_WeatherInstitute_2F_Text_TeamMagmaJustPassedBy:
	.string "大変です!\pたった今 マグマ団の 連中が\n天気研究所を 通過して\lおくりびやま 方面に\l向かって 行きました!"
	.string ""
	.string ""
	.string ""
	.string "$"

Route119_WeatherInstitute_2F_Text_WeHaveToHurryToMtPyre:
	.string "何ですって!\pえーい こうしちゃ いられない\n我々も おくりびやまに 急ぐわよ!\pオーッホッホ!\nマグマ団め 待ってなさーい!"
	.string ""
	.string ""
	.string ""
	.string "$"

Route119_WeatherInstitute_2F_Text_ThanksPleaseTakePokemon:
	.string "ありがとうよ\n君の おかげで 助かったよ\pお礼と いっては 何だが\nこの ポケモンを もらって おくれ"
	.string ""
	.string ""
	.string "$"

@ Unused
Route119_WeatherInstitute_2F_Text_NoRoomForPokemon:
	.string "{JPN}あら? それ以上\nポケモンを 持てないようだよ"
	.string "$"

Route119_WeatherInstitute_2F_Text_PlayerReceivedCastform:
	.string "{PLAYER}は\nポワルンを もらった!$"

Route119_WeatherInstitute_2F_Text_PokemonChangesWithWeather:
	.string "そいつは そのときの 天気に よって\n姿を 変える ポケモン なんだよ\p研究所 には たくさん いるから\n遠慮せずに もらって おくれよ"
	.string ""
	.string ""
	.string "$"

Route119_WeatherInstitute_2F_Text_OfferCastformAgain:
	.string "研究所には ポワルンが\nたくさん いるんだよ\pもう 1匹\nもらって いくかい?$"

Route119_WeatherInstitute_2F_Text_TakeCastformAgain:
	.string "遠慮せずに\nもらって おくれよ$"

Route119_WeatherInstitute_2F_Text_ChangingWeatherRidiculous:
	.string "わたしも 長い 間\n雨の 研究を してるが\l天気を 自由自在に 変えるだなんて\l人間には 無理な 話 だよ"
	.string ""
	.string "$"

Route119_WeatherInstitute_2F_Text_GroudonWeather:
	.string "わたしは ホウエン地方の 天気を\n観測 しています\p現在 {STR_VAR_1}で\n日照りが 発生 しています!\pということは\n{STR_VAR_1}の どこかに……?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

Route119_WeatherInstitute_2F_Text_KyogreWeather:
	.string "わたしは ホウエン地方の 天気を\n観測 しています\p現在 {STR_VAR_1}で\n激しい 大雨が 降っています!\pということは\n{STR_VAR_1}の どこかに……?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

Route119_WeatherInstitute_2F_Text_NoAbnormalWeather:
	.string "異常 気象は\nもう 観測 されなく なりました\pたまに 雨が 降っても\nそれは 恵みの雨と 言えるでしょう!$"

Route119_WeatherInstitute_2F_Text_LegendaryCavesPostHoF:
	.string "現在 {STR_VAR_1}で\n日照りが 発生 しています!\p{STR_VAR_2}では\n激しい 大雨が 降っています!$"

Route119_WeatherInstitute_2F_Text_GroudonOnlyWeatherPostHoF:
	.string "現在 {STR_VAR_1}で\n日照りが 発生 しています!$"

Route119_WeatherInstitute_2F_Text_KyogreOnlyWeatherPostHoF:
	.string "現在 {STR_VAR_2}で\n激しい 大雨が 降っています!$"

Route119_WeatherInstitute_2F_Text_NoLegendaryWeatherPostHoF:
	.string "今日は 異常 気象は\n観測 されていません\pまた 明日\n聞きに 来て ください!$"
