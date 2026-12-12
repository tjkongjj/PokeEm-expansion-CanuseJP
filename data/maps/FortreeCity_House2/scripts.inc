FortreeCity_House2_MapScripts::
	.byte 0

FortreeCity_House2_EventScript_HiddenPowerGiver::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_HIDDEN_POWER, FortreeCity_House2_EventScript_ExplainHiddenPower
	call_if_unset FLAG_MET_HIDDEN_POWER_GIVER, FortreeCity_House2_EventScript_Greeting
	msgbox FortreeCity_House2_Text_CoinInWhichHand, MSGBOX_DEFAULT
	multichoice 21, 8, MULTI_RIGHTLEFT, TRUE
	switch VAR_RESULT
	case 1, FortreeCity_House2_EventScript_WrongGuess
	msgbox FortreeCity_House2_Text_CorrectTryAgainWhichHand, MSGBOX_DEFAULT
	multichoice 21, 8, MULTI_RIGHTLEFT, TRUE
	switch VAR_RESULT
	case 1, FortreeCity_House2_EventScript_WrongGuess
	msgbox FortreeCity_House2_Text_CorrectTryAgainWhichHand2, MSGBOX_DEFAULT
	multichoice 21, 8, MULTI_RIGHTLEFT, TRUE
	switch VAR_RESULT
	case 0, FortreeCity_House2_EventScript_WrongGuess
	msgbox FortreeCity_House2_Text_YourHiddenPowerHasAwoken, MSGBOX_DEFAULT
	giveitem ITEM_TM_HIDDEN_POWER
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_HIDDEN_POWER
	msgbox FortreeCity_House2_Text_ExplainHiddenPower, MSGBOX_DEFAULT
	release
	end

FortreeCity_House2_EventScript_Greeting::
	msgbox FortreeCity_House2_Text_HiddenPowersArousedByNature, MSGBOX_DEFAULT
	setflag FLAG_MET_HIDDEN_POWER_GIVER
	return

FortreeCity_House2_EventScript_ExplainHiddenPower::
	msgbox FortreeCity_House2_Text_ExplainHiddenPower, MSGBOX_DEFAULT
	release
	end

FortreeCity_House2_EventScript_WrongGuess::
	msgbox FortreeCity_House2_Text_YouGuessedWrong, MSGBOX_DEFAULT
	release
	end

FortreeCity_House2_Text_HiddenPowersArousedByNature:
	.string "人も ポケモンも\n自然の 中で 暮らすことで\lもともとの パワーが 目覚める……$"

FortreeCity_House2_Text_CoinInWhichHand:
	.string "おぬしの パワーが 目覚めているか\n確かめると するかの……\pどれ…… わしの 右手と 左手\nどちらに コインが 入っておるか\l直感で 選んで みなさい$"

FortreeCity_House2_Text_CorrectTryAgainWhichHand:
	.string "おお! 正解 じゃ!\p次は 右手と 左手\nどちらに コインが 入っておるか\l直感で 選んで みなさい$"

FortreeCity_House2_Text_CorrectTryAgainWhichHand2:
	.string "おお! 正解 じゃ!\p次は 右手と 左手\nどちらに コインが 入っておるか\l直感で 選んで みなさい$"

FortreeCity_House2_Text_YourHiddenPowerHasAwoken:
	.string "おお! 見事 じゃ!\nおぬしの パワーは 目覚めているの!\pこれを あげるから\nおぬしの ポケモンも パワーを\l目覚めさせて やると ええぞ!$"

FortreeCity_House2_Text_ExplainHiddenPower:
	.string "めざめるパワーは ポケモンによって\n威力が 変わる 技 なんじゃよ!$"

FortreeCity_House2_Text_YouGuessedWrong:
	.string "残念……\n外れ じゃ……$"

