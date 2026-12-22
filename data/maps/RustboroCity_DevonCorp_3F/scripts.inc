RustboroCity_DevonCorp_3F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_DevonCorp_3F_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, RustboroCity_DevonCorp_3F_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RustboroCity_DevonCorp_3F_OnFrame
	.byte 0

RustboroCity_DevonCorp_3F_OnTransition:
	call_if_eq VAR_DEVON_CORP_3F_STATE, 0, RustboroCity_DevonCorp_3F_EventScript_SetEmployeePos
	call_if_set FLAG_BADGE03_GET, RustboroCity_DevonCorp_3F_EventScript_CheckSteeliumZRescue
	end

RustboroCity_DevonCorp_3F_EventScript_CheckSteeliumZRescue::
	call_if_unset FLAG_RECEIVED_STEELIUM_Z, RustboroCity_DevonCorp_3F_EventScript_ShowEmployeeForSteeliumZ
	return

RustboroCity_DevonCorp_3F_EventScript_ShowEmployeeForSteeliumZ::
	clearflag FLAG_HIDE_RUSTBORO_CITY_DEVON_CORP_3F_EMPLOYEE
	return

RustboroCity_DevonCorp_3F_EventScript_SetEmployeePos::
	setobjectxyperm LOCALID_DEVON_CORP_3F_EMPLOYEE, 3, 2
	setobjectmovementtype LOCALID_DEVON_CORP_3F_EMPLOYEE, MOVEMENT_TYPE_FACE_LEFT
	return

RustboroCity_DevonCorp_3F_OnWarp:
	map_script_2 VAR_DEVON_CORP_3F_STATE, 0, RustboroCity_DevonCorp_3F_EventScript_PlayerFaceEast
	.2byte 0

RustboroCity_DevonCorp_3F_EventScript_PlayerFaceEast::
	turnobject LOCALID_PLAYER, DIR_EAST
	end

RustboroCity_DevonCorp_3F_OnFrame:
	map_script_2 VAR_DEVON_CORP_3F_STATE, 0, RustboroCity_DevonCorp_3F_EventScript_MeetPresident
	.2byte 0

RustboroCity_DevonCorp_3F_EventScript_MeetPresident::
	lockall
	msgbox RustboroCity_DevonCorp_3F_Text_ThisIs3rdFloorWaitHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DEVON_CORP_3F_EMPLOYEE, RustboroCity_DevonCorp_3F_Movement_EmployeeWalkOffscreen
	waitmovement 0
	delay 80
	applymovement LOCALID_DEVON_CORP_3F_EMPLOYEE, RustboroCity_DevonCorp_3F_Movement_EmployeeReturnToPlayer
	waitmovement 0
	msgbox RustboroCity_DevonCorp_3F_Text_WordWithPresidentComeWithMe, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_FOLLOW_ME, FALSE
	applymovement LOCALID_DEVON_CORP_3F_EMPLOYEE, RustboroCity_DevonCorp_3F_Movement_LeadPlayerToPresident
	applymovement LOCALID_PLAYER, RustboroCity_DevonCorp_3F_Movement_PlayerFollowToPresident
	waitmovement 0
	msgbox RustboroCity_DevonCorp_3F_Text_PleaseGoAhead, MSGBOX_DEFAULT
	closemessage
	fadedefaultbgm
	applymovement LOCALID_DEVON_CORP_3F_EMPLOYEE, RustboroCity_DevonCorp_3F_Movement_EmployeeFaceDesk
	applymovement LOCALID_PLAYER, RustboroCity_DevonCorp_3F_Movement_PlayerApproachDesk
	waitmovement 0
	msgbox RustboroCity_DevonCorp_3F_Text_MrStoneIHaveFavor, MSGBOX_DEFAULT
	giveitem ITEM_LETTER
	msgbox RustboroCity_DevonCorp_3F_Text_MrStoneWantYouToHaveThis, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message RustboroCity_DevonCorp_3F_Text_ReceivedPokenav
	waitfanfare
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_RECEIVED_POKENAV
	setflag FLAG_HIDE_RUSTBORO_CITY_POKEMON_SCHOOL_SCOTT
	msgbox RustboroCity_DevonCorp_3F_Text_MrStoneExplainPokenavRestUp, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox RustboroCity_DevonCorp_3F_Text_MrStoneGoWithCautionAndCare, MSGBOX_DEFAULT
	setflag FLAG_HIDE_ROUTE_116_WANDAS_BOYFRIEND
	clearflag FLAG_HIDE_RUSTURF_TUNNEL_WANDAS_BOYFRIEND
	clearflag FLAG_HIDE_RUSTURF_TUNNEL_WANDA
	clearflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	clearflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	setvar VAR_BRINEY_LOCATION, 1
	clearflag FLAG_HIDE_RUSTBORO_CITY_RIVAL
	setvar VAR_DEVON_CORP_3F_STATE, 1
	setvar VAR_RUSTBORO_CITY_STATE, 6
	releaseall
	end

RustboroCity_DevonCorp_3F_Movement_Unused:
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_left
	step_end

RustboroCity_DevonCorp_3F_Movement_LeadPlayerToPresident:
	walk_right
	walk_right
	walk_right
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_left
	step_end

RustboroCity_DevonCorp_3F_Movement_EmployeeFaceDesk:
	delay_16
	walk_in_place_faster_down
	step_end

RustboroCity_DevonCorp_3F_Movement_EmployeeWalkOffscreen:
	walk_right
	walk_right
	walk_right
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

RustboroCity_DevonCorp_3F_Movement_EmployeeReturnToPlayer:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_left
	walk_left
	walk_left
	step_end

RustboroCity_DevonCorp_3F_Movement_PlayerFollowToPresident:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

RustboroCity_DevonCorp_3F_Movement_PlayerApproachDesk:
	delay_16
	delay_16
	walk_down
	walk_down
	walk_in_place_faster_right
	step_end

RustboroCity_DevonCorp_3F_EventScript_MrStone::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_EXP_SHARE, RustboroCity_DevonCorp_3F_EventScript_MrStoneAfterFavor
	goto_if_set FLAG_DELIVERED_STEVEN_LETTER, RustboroCity_DevonCorp_3F_EventScript_GiveExpShare
	msgbox RustboroCity_DevonCorp_3F_Text_CountingOnYou, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

RustboroCity_DevonCorp_3F_EventScript_GiveExpShare::
	msgbox RustboroCity_DevonCorp_3F_Text_ThankYouForDeliveringLetter, MSGBOX_DEFAULT
	giveitem ITEM_EXP_SHARE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_EXP_SHARE
	msgbox RustboroCity_DevonCorp_3F_Text_ExplainExpShare, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

RustboroCity_DevonCorp_3F_EventScript_MrStoneAfterFavor::
	msgbox RustboroCity_DevonCorp_3F_Text_NotFamiliarWithTrends, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

RustboroCity_DevonCorp_3F_EventScript_Employee::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE03_GET, RustboroCity_DevonCorp_3F_EventScript_EmployeeOriginal
	goto_if_unset FLAG_RECEIVED_STEELIUM_Z, RustboroCity_DevonCorp_3F_EventScript_GiveSteeliumZ
	goto RustboroCity_DevonCorp_3F_EventScript_EmployeeOriginal

RustboroCity_DevonCorp_3F_EventScript_EmployeeOriginal::
	goto_if_set FLAG_RECEIVED_REPEAT_BALL, RustboroCity_DevonCorp_3F_EventScript_EmployeeBalls
	msgbox RustboroCity_DevonCorp_3F_Text_VisitCaptSternShipyard, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_3F_EventScript_EmployeeBalls::
	msgbox RustboroCity_DevonCorp_3F_Text_RepeatAndTimerHugelyPopular, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_3F_EventScript_RareRocksDisplay::
	msgbox RustboroCity_DevonCorp_3F_Text_RareRocksDisplay, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_3F_Text_MrStoneIHaveFavor:
	.string "わしが デボン コーポレーション\n社長の ツワブキ だ!\p君の ことは さっき 聞いたよ!\pなんでも うちの 研究員を\n2度も 助けてくれた とか\p……で そんな すごい 君に\n頼みごとを したいのだ!\p君は 荷物を 届けに\nカイナの 造船所に 行くんだろう?\pその 途中に\nムロタウンにも 寄って ほしいのだよ!\pいやー ムロタウンに\nダイゴという 男が いるはずでね\lちょいと 手紙を 届けてほしいのだ!"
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

RustboroCity_DevonCorp_3F_Text_MrStoneWantYouToHaveThis:
	.string "ツワブキ『もちろん わしは\nすごーい 社長で あるからな!\pただで お願いすると いうような\nケチな 真似は しないのだ!\p君に こいつを プレゼントしよう!"
	.string ""
	.string ""
	.string ""
	.string "$"

RustboroCity_DevonCorp_3F_Text_ReceivedPokenav:
	.string "{PLAYER}は\nポケナビを 手に入れた!"
	.string "$"

RustboroCity_DevonCorp_3F_Text_MrStoneExplainPokenavRestUp:
	.string "ツワブキ『そいつは……\pポケモン ナビゲーター!\n略して ポケナビ といってな\p冒険を する トレーナーの\n必需品 なのだよ!\pそいつで ホウエンマップを 見れば\nムロや カイナの 場所 だって\lばっちり わかると いうものだ!\p……最近は アクアだの マグマだの\nといった 怪しげな 連中が\lあちこちで 悪さを してるらしい\pまずは 一休み していきなさい!"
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

RustboroCity_DevonCorp_3F_Text_MrStoneGoWithCautionAndCare:
	.string "ツワブキ『それでは {PLAYER}{KUN}\n十分 気をつけて 行くのだよ!"
	.string "$"

RustboroCity_DevonCorp_3F_Text_CountingOnYou:
	.string "ツワブキ『よろしく 頼むよ!$"

RustboroCity_DevonCorp_3F_Text_ThankYouForDeliveringLetter:
	.string "ツワブキ『手紙を 届けて くれたんだね\nいやいや ありがとう!\pこいつは お礼 だよ\nトレーナーの 君に 役立つ はずだ!"
	.string ""
	.string ""
	.string "$"

RustboroCity_DevonCorp_3F_Text_ExplainExpShare:
	.string "ツワブキ『がくしゅうそうちを 持たせた\nポケモンは 勝負を しなくても\l経験値を 分けて もらえる!\p弱い ポケモンを 育てるのに\nなかなか 便利な 道具 なのだよ!"
	.string ""
	.string ""
	.string ""
	.string "$"

RustboroCity_DevonCorp_3F_Text_NotFamiliarWithTrends:
	.string "ツワブキ『私は 若いころ から\n仕事 ばかり だったから\lいまいち わからんのだが……\p若者は やはり トレーナーとして\nポケモンリーグを 目指す もの なのかね"
	.string ""
	.string ""
	.string ""
	.string "$"

RustboroCity_DevonCorp_3F_Text_ThisIs3rdFloorWaitHere:
	.string "ここが デボン コーポレーション 3階\n社長の お部屋 なのよね!\pいやー! 君には\n感謝 感激 雨 あられ なのです\pところで…… 君が\n取り戻してくれた 荷物\pそいつを カイナシティの 造船所\nつまり 船の 工場へ\l届けて ほしいのです!\pまた おかしな やつらに\n奪われては たまりません からね\pえへへ……\nよろしく お願い しますよ\pちょっと 待っていて くださいね"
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

RustboroCity_DevonCorp_3F_Text_WordWithPresidentComeWithMe:
	.string "社長が ぜひ\nお話し したいそうです\p私に ついて 来てください"
	.string ""
	.string "$"

RustboroCity_DevonCorp_3F_Text_PleaseGoAhead:
	.string "ささ どうぞ!$"

RustboroCity_DevonCorp_3F_Text_VisitCaptSternShipyard:
	.string "カイナの 造船所 には\nクスノキさん という 人が いるから\l彼を 尋ねていくと いいですよ!"
	.string ""
	.string "$"

RustboroCity_DevonCorp_3F_Text_RepeatAndTimerHugelyPopular:
	.string "デボンの 新製品\nリピートボールと タイマーボール\lトレーナーに 大人気 なのよね!"
	.string ""
	.string "$"

RustboroCity_DevonCorp_3F_Text_RareRocksDisplay:
	.string "社長の 集めた\n珍しい 石が 飾ってある!"
	.string "$"



RustboroCity_DevonCorp_3F_EventScript_GiveSteeliumZ::
	msgbox RustboroCity_DevonCorp_3F_Text_GiveSteeliumZ, MSGBOX_DEFAULT
	giveitem ITEM_STEELIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_STEELIUM_Z
	call_if_set FLAG_DELIVERED_DEVON_GOODS, RustboroCity_DevonCorp_3F_EventScript_HideEmployeeAfterSteeliumZ
	release
	end

RustboroCity_DevonCorp_3F_EventScript_HideEmployeeAfterSteeliumZ::
	setflag FLAG_HIDE_RUSTBORO_CITY_DEVON_CORP_3F_EMPLOYEE
	return

RustboroCity_DevonCorp_3F_Text_GiveSteeliumZ:
	.string "{JPN}バッジを 3つも 集めたんですね\nデボンの 試作品 ハガネZを\p特別に おゆずり します$"
