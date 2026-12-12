SlateportCity_NameRatersHouse_MapScripts::
	.byte 0

SlateportCity_NameRatersHouse_EventScript_NameRater::
	lock
	faceplayer
	msgbox SlateportCity_NameRatersHouse_Text_PleasedToRateMonNickname, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SlateportCity_NameRatersHouse_EventScript_ChooseMonToRate
	goto_if_eq VAR_RESULT, NO, SlateportCity_NameRatersHouse_EventScript_DeclineNameRate
	end

SlateportCity_NameRatersHouse_EventScript_ChooseMonToRate::
	msgbox SlateportCity_NameRatersHouse_Text_CritiqueWhichMonNickname, MSGBOX_DEFAULT
	chooseboxmon
	waitstate
	goto_if_ne VAR_0x8004, PARTY_SLOT_CANCEL, SlateportCity_NameRatersHouse_EventScript_RateMonNickname
	goto_if_eq VAR_0x8004, PARTY_SLOT_CANCEL, SlateportCity_NameRatersHouse_EventScript_DeclineNameRate
	end

SlateportCity_NameRatersHouse_EventScript_DeclineNameRate::
	msgbox SlateportCity_NameRatersHouse_Text_DoVisitAgain, MSGBOX_DEFAULT
	release
	end

SlateportCity_NameRatersHouse_EventScript_RateMonNickname::
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, SlateportCity_NameRatersHouse_EventScript_CantRateEgg
	special BufferMonNickname
	special IsMonOTIDNotPlayers
	goto_if_eq VAR_RESULT, TRUE, SlateportCity_NameRatersHouse_EventScript_PlayerNotMonsOT
	specialvar VAR_RESULT, MonOTNameNotPlayer
	special BufferMonNickname
	goto_if_eq VAR_RESULT, TRUE, SlateportCity_NameRatersHouse_EventScript_PlayerNotMonsOT
	msgbox SlateportCity_NameRatersHouse_Text_FineNameSuggestBetterOne, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SlateportCity_NameRatersHouse_EventScript_ChangeNickname
	goto_if_eq VAR_RESULT, NO, SlateportCity_NameRatersHouse_EventScript_DeclineNameRate
	end

SlateportCity_NameRatersHouse_EventScript_CantRateEgg::
	msgbox SlateportCity_NameRatersHouse_Text_ThatIsMerelyAnEgg, MSGBOX_DEFAULT
	release
	end

SlateportCity_NameRatersHouse_EventScript_PlayerNotMonsOT::
	msgbox SlateportCity_NameRatersHouse_Text_MagnificentName, MSGBOX_DEFAULT
	release
	end

SlateportCity_NameRatersHouse_EventScript_ChangeNickname::
	msgbox SlateportCity_NameRatersHouse_Text_WhatShallNewNameBe, MSGBOX_DEFAULT
	call Common_EventScript_NameReceivedPartyMon
	specialvar VAR_RESULT, TryPutNameRaterShowOnTheAir
	special BufferMonNickname
	goto_if_eq VAR_RESULT, TRUE, SlateportCity_NameRatersHouse_EventScript_NewNameDifferent
	msgbox SlateportCity_NameRatersHouse_Text_NameNoDifferentYetSuperior, MSGBOX_DEFAULT
	release
	end

SlateportCity_NameRatersHouse_EventScript_NewNameDifferent::
	msgbox SlateportCity_NameRatersHouse_Text_MonShallBeKnownAsName, MSGBOX_DEFAULT
	release
	end

SlateportCity_NameRatersHouse_Text_PleasedToRateMonNickname:
	.string "はい はい!\nわたしは 姓名 判断士\l言うなれば 名前の 占いです\pはい あなたの ポケモンの\nニックネームを 占って あげるよ$"

SlateportCity_NameRatersHouse_Text_CritiqueWhichMonNickname:
	.string "どの ポケモンの\nニックネームを 占うかね?$"

SlateportCity_NameRatersHouse_Text_FineNameSuggestBetterOne:
	.string "うーむ {STR_VAR_1}か……\nなかなか いい ニックネームを 付けたね\pでもねー\nもう 少しだけ いい 名前を\lわたしが 付けて あげようか? どうかな?$"

SlateportCity_NameRatersHouse_Text_WhatShallNewNameBe:
	.string "そうか では\nどんな ニックネームに しようかな$"

SlateportCity_NameRatersHouse_Text_MonShallBeKnownAsName:
	.string "よし これから\nこの ポケモンは {STR_VAR_1}だ!\p前より いい 名前 じゃないか\nよかったな!$"

SlateportCity_NameRatersHouse_Text_DoVisitAgain:
	.string "そうか\n分かった また 来なさいよ$"

SlateportCity_NameRatersHouse_Text_NameNoDifferentYetSuperior:
	.string "よし これから\nこの ポケモンは {STR_VAR_1}だ!\p前と 同じように 見えるが\nこっちの ほうが 断然 いいぞ!\lよかったな!$"

SlateportCity_NameRatersHouse_Text_MagnificentName:
	.string "うーむ {STR_VAR_1}か!\nこれは 素晴らしい ニックネームだ!\lけちの 付けようもない!\pこれからも {STR_VAR_1}を\nかわいがって あげなさいよ!$"

SlateportCity_NameRatersHouse_Text_ThatIsMerelyAnEgg:
	.string "おいおい……\nそれは タマゴ じゃないか!$"

