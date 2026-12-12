Route119_WeatherInstitute_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route119_WeatherInstitute_1F_OnTransition
	.byte 0

Route119_WeatherInstitute_1F_OnTransition:
	call_if_eq VAR_WEATHER_INSTITUTE_STATE, 0, Route119_WeatherInstitute_1F_EventScript_SetLittleBoyPos
	end

Route119_WeatherInstitute_1F_EventScript_SetLittleBoyPos::
	setobjectxyperm LOCALID_WEATHER_INSTITUTE_LITTLE_BOY, 0, 5
	setobjectmovementtype LOCALID_WEATHER_INSTITUTE_LITTLE_BOY, MOVEMENT_TYPE_FACE_RIGHT
	return

Route119_WeatherInstitute_1F_EventScript_LittleBoy::
	lock
	faceplayer
	special GetPlayerBigGuyGirlString
	goto_if_eq VAR_WEATHER_INSTITUTE_STATE, 0, Route119_WeatherInstitute_1F_EventScript_LittleBoyTeamAquaHere
	msgbox Route119_WeatherInstitute_1F_Text_WowYoureStrong, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_LittleBoyTeamAquaHere::
	msgbox Route119_WeatherInstitute_1F_Text_EveryoneWentUpstairs, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_InstituteWorker1::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Route119_WeatherInstitute_1F_EventScript_StudyingRain
	setvar VAR_0x8004, 0
	call_if_set FLAG_DEFEATED_KYOGRE, Route119_WeatherInstitute_1F_EventScript_LegendaryDefeated
	call_if_set FLAG_DEFEATED_GROUDON, Route119_WeatherInstitute_1F_EventScript_LegendaryDefeated
	goto_if_eq VAR_0x8004, 2, Route119_WeatherInstitute_1F_EventScript_StudyingRain  @ Both defeated
	msgbox Route119_WeatherInstitute_1F_Text_NoticingAbnormalWeather, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_LegendaryDefeated::
	addvar VAR_0x8004, 1
	return

Route119_WeatherInstitute_1F_EventScript_StudyingRain::
	msgbox Route119_WeatherInstitute_1F_Text_ProfStudyingRain, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_InstituteWorker2::
	msgbox Route119_WeatherInstitute_1F_Text_WhatWereAquasUpTo, MSGBOX_NPC
	end

Route119_WeatherInstitute_1F_EventScript_Bed::
	lockall
	msgbox Route119_WeatherInstitute_1F_Text_TakeRestInBed, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	releaseall
	end

Route119_WeatherInstitute_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_WEATHER_INST_1, Route119_WeatherInstitute_1F_Text_Grunt1Intro, Route119_WeatherInstitute_1F_Text_Grunt1Defeat
	msgbox Route119_WeatherInstitute_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_1F_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_WEATHER_INST_4, Route119_WeatherInstitute_1F_Text_Grunt4Intro, Route119_WeatherInstitute_1F_Text_Grunt4Defeat
	msgbox Route119_WeatherInstitute_1F_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_1F_Text_Grunt1Intro:
	.string "リーダーが ここでの 研究に\n興味を 持ったらしくて\lおれらを よこしたんだ! ジャマするな!"
	.string ""
	.string ""
	.string "$"

Route119_WeatherInstitute_1F_Text_Grunt1Defeat:
	.string "くそー\n子供に 負けた……"
	.string "$"

Route119_WeatherInstitute_1F_Text_Grunt1PostBattle:
	.string "リーダーは 何でも 知っている……\pしかし 何を 考えて いるのか\n下っ端の おれらには さっぱりだ"
	.string ""
	.string "$"

Route119_WeatherInstitute_1F_Text_Grunt4Intro:
	.string "あら?\nどうして ここに 子供が いるのかしら?"
	.string "$"

Route119_WeatherInstitute_1F_Text_Grunt4Defeat:
	.string "あらー\n負けちゃったー!?"
	.string "$"

Route119_WeatherInstitute_1F_Text_Grunt4PostBattle:
	.string "あらら……\n子供に 負けたら 怒られちゃう……\pベッドで 寝てようかしら?"
	.string ""
	.string "$"

Route119_WeatherInstitute_1F_Text_EveryoneWentUpstairs:
	.string "ぼくが ベッドで 寝てる 間に\nみんな 2階に 行っちゃったよ"
	.string "$"

Route119_WeatherInstitute_1F_Text_WowYoureStrong:
	.string "{STR_VAR_1} 強いんだね!\pぼくも {STR_VAR_1} みたいな\nポケモントレーナーに なりたいや!"
	.string ""
	.string "$"

Route119_WeatherInstitute_1F_Text_ProfStudyingRain:
	.string "博士は 雨が 大好き なのです\pですが 雨が 降り続くと\n困ってしまう 人も いるわけです\pそこで 博士は\nこの 雨を 何かに 使えないか\l研究 なさっているのです"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

Route119_WeatherInstitute_1F_Text_NoticingAbnormalWeather:
	.string "この 研究所の 2階では\nホウエン地方の 天気の\l移り変わりを 調べています\p最近 また あちこちで\n一時的な 日照りや 大雨が\l観測 されている ようですが……"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

Route119_WeatherInstitute_1F_Text_WhatWereAquasUpTo:
	.string "やあ!\nあなたの おかげで 助かりましたよ!\lそれにしても……\pアクア団の 連中は\n何を するつもり だったのでしょう?"
	.string ""
	.string ""
	.string "$"

Route119_WeatherInstitute_1F_Text_TakeRestInBed:
	.string "ベッドが ある……\n休んでいこう"
	.string "$"
