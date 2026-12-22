FallarborTown_CozmosHouse_MapScripts::
	.byte 0

FallarborTown_CozmosHouse_EventScript_ProfCozmo::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, FallarborTown_CozmosHouse_EventScript_ProfCozmoNormal
	goto_if_unset FLAG_RECEIVED_TM_RETURN, FallarborTown_CozmosHouse_EventScript_ProfCozmoNormal
	goto_if_set FLAG_RECEIVED_GALLADITE, FallarborTown_CozmosHouse_EventScript_ProfCozmoNormal
	msgbox FallarborTown_CozmosHouse_Text_GiveGalladite, MSGBOX_DEFAULT
	giveitem ITEM_GALLADITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_GALLADITE
	release
	end

FallarborTown_CozmosHouse_EventScript_ProfCozmoNormal::
	goto_if_set FLAG_RECEIVED_TM_RETURN, FallarborTown_CozmosHouse_EventScript_GaveMeteorite
	checkitem ITEM_METEORITE
	goto_if_eq VAR_RESULT, TRUE, FallarborTown_CozmosHouse_EventScript_PlayerHasMeteorite
	msgbox FallarborTown_CozmosHouse_Text_MeteoriteWillNeverBeMineNow, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_PlayerHasMeteorite::
	call_if_unset FLAG_TEMP_2, FallarborTown_CozmosHouse_EventScript_NoticeMeteorite
	call_if_set FLAG_TEMP_2, FallarborTown_CozmosHouse_EventScript_AskForMeteorite
	goto_if_eq VAR_RESULT, NO, FallarborTown_CozmosHouse_EventScript_DeclineGiveMeteorite
	msgbox FallarborTown_CozmosHouse_Text_PleaseUseThisTM, MSGBOX_DEFAULT
	giveitem ITEM_TM_RETURN
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setvar VAR_0x8004, ITEM_METEORITE
	call Common_EventScript_PlayerHandedOverTheItem
	setflag FLAG_RECEIVED_TM_RETURN
	msgbox FallarborTown_CozmosHouse_Text_ReallyGoingToHelpMyResearch, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_NoticeMeteorite::
	msgbox FallarborTown_CozmosHouse_Text_MeteoriteWillNeverBeMineNow, MSGBOX_DEFAULT
	msgbox FallarborTown_CozmosHouse_Text_IsThatMeteoriteMayIHaveIt, MSGBOX_YESNO
	return

FallarborTown_CozmosHouse_EventScript_AskForMeteorite::
	msgbox FallarborTown_CozmosHouse_Text_MayIHaveMeteorite, MSGBOX_YESNO
	return

FallarborTown_CozmosHouse_EventScript_DeclineGiveMeteorite::
	setflag FLAG_TEMP_2
	msgbox FallarborTown_CozmosHouse_Text_CrushedWithDisappointment, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_GaveMeteorite::
	msgbox FallarborTown_CozmosHouse_Text_ReallyGoingToHelpMyResearch, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_CozmosWife::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_RETURN, FallarborTown_CozmosHouse_EventScript_CozmoIsHappy
	goto_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, FallarborTown_CozmosHouse_EventScript_CozmoIsSad
	msgbox FallarborTown_CozmosHouse_Text_CozmoWentToMeteorFalls, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_CozmoIsSad::
	msgbox FallarborTown_CozmosHouse_Text_FeelSorryForCozmo, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_CozmoIsHappy::
	msgbox FallarborTown_CozmosHouse_Text_CozmoIsSoHappy, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_Text_MeteoriteWillNeverBeMineNow:
	.string "ソライシ『ああ……\nマグマだんに 騙されたからと 言って\l隕石が 手に 入る 場所を\l教えてしまったら 駄目 だなあ……\pりゅうせいのたき の 隕石\nもう 僕の モノには ならないよな……$"

FallarborTown_CozmosHouse_Text_IsThatMeteoriteMayIHaveIt:
	.string "おお! ええ?\pそれは……\pもしかして もしかすると……\pマグマだんが りゅうせいのたき から\n持っていった 隕石 ですか……!?\pよかったら 僕に ください!\pただで とは 言いません\n代わりに この わざマシンを\lあげますから……$"

FallarborTown_CozmosHouse_Text_PleaseUseThisTM:
	.string "ソライシ『この わざマシンは\n僕の 気持ちです\lぜひ 使ってください!$"

FallarborTown_CozmosHouse_Text_ReallyGoingToHelpMyResearch:
	.string "ソライシ『いやー すごく 嬉しいな\nこれで 僕の 研究も 捗ります!$"

FallarborTown_CozmosHouse_Text_CrushedWithDisappointment:
	.string "ソライシ『そんな……\nものすごく がっかりだよ……$"

FallarborTown_CozmosHouse_Text_MayIHaveMeteorite:
	.string "ソライシ『その 隕石……\nよかったら 僕に ください!\pただで とは 言いません\n代わりに この わざマシンを\lあげますから……$"

FallarborTown_CozmosHouse_Text_CozmoWentToMeteorFalls:
	.string "ソライシ博士は\nマグマだんの 人と 一緒に\l114番 道路に ある\lりゅうせいのたきに 行きましたよ$"

FallarborTown_CozmosHouse_Text_FeelSorryForCozmo:
	.string "ソライシ博士……\nあんなに 落ち込んで かわいそう!$"

FallarborTown_CozmosHouse_Text_CozmoIsSoHappy:
	.string "ソライシ博士 ったら\nあんなに 喜んで かわいい!$"


FallarborTown_CozmosHouse_Text_GiveGalladite:
	.string "{JPN}ソライシ『殿堂入り おめでとう!\n隕石の 研究も 進んだよ\pお礼に エルレイドナイトを\n受け取って ください!$"
