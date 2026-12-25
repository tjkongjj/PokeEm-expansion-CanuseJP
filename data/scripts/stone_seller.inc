@ Traveling mega stone seller (starter mega stones, 1500 yen each).
@ One seller tours four maps in order, interviewer-style (see gabby_and_ty.inc):
@   stage 0: Route 114 - the two Hoenn starter stones the player did not pick
@   stage 1: Route 110 (under the Cycling Road) - Chesnaughtite / Emboarite
@   stage 2: Route 123 (central) - Meganiumite / Feraligite
@   stage 3: Route 134 (sandbar) - Greninjite / Delphoxite
@   stage 4: tour finished, the seller no longer appears
@ Each map's OnTransition calls StoneSeller_EventScript_UpdateLocation, which
@ shows the seller only on the current stage's map.
@
@ VAR_STONE_SELLER_TOUR_STATE holds the stage (0-4) plus purchase bits for the
@ current stage: +4 once the first stone has been bought, +8 for the second.
@ The bits are needed because checkitem only looks in the bag: a stone bought
@ while the stone case is owned is deposited straight into the case
@ (AddBagItem -> StoneCase_TryDeposit) and checkitem cannot see it, so
@ checkitem alone could never tell that both stones were bought.
@ Owning both stones in the bag (e.g. obtained elsewhere) also counts.

StoneSeller_EventScript_UpdateLocation::
	switch VAR_STONE_SELLER_TOUR_STATE
	case 0, StoneSeller_EventScript_ShowAtRoute114
	case 4, StoneSeller_EventScript_ShowAtRoute114
	case 8, StoneSeller_EventScript_ShowAtRoute114
	case 12, StoneSeller_EventScript_ShowAtRoute114
	case 1, StoneSeller_EventScript_ShowAtRoute110
	case 5, StoneSeller_EventScript_ShowAtRoute110
	case 9, StoneSeller_EventScript_ShowAtRoute110
	case 13, StoneSeller_EventScript_ShowAtRoute110
	case 2, StoneSeller_EventScript_ShowAtRoute123
	case 6, StoneSeller_EventScript_ShowAtRoute123
	case 10, StoneSeller_EventScript_ShowAtRoute123
	case 14, StoneSeller_EventScript_ShowAtRoute123
	case 3, StoneSeller_EventScript_ShowAtRoute134
	case 7, StoneSeller_EventScript_ShowAtRoute134
	case 11, StoneSeller_EventScript_ShowAtRoute134
	case 15, StoneSeller_EventScript_ShowAtRoute134
	goto StoneSeller_EventScript_HideEverywhere
	end

StoneSeller_EventScript_ShowAtRoute114::
	clearflag FLAG_HIDE_STONE_SELLER_ROUTE114
	setflag FLAG_HIDE_STONE_SELLER_ROUTE110
	setflag FLAG_HIDE_STONE_SELLER_ROUTE123
	setflag FLAG_HIDE_STONE_SELLER_ROUTE134
	return

StoneSeller_EventScript_ShowAtRoute110::
	setflag FLAG_HIDE_STONE_SELLER_ROUTE114
	clearflag FLAG_HIDE_STONE_SELLER_ROUTE110
	setflag FLAG_HIDE_STONE_SELLER_ROUTE123
	setflag FLAG_HIDE_STONE_SELLER_ROUTE134
	return

StoneSeller_EventScript_ShowAtRoute123::
	setflag FLAG_HIDE_STONE_SELLER_ROUTE114
	setflag FLAG_HIDE_STONE_SELLER_ROUTE110
	clearflag FLAG_HIDE_STONE_SELLER_ROUTE123
	setflag FLAG_HIDE_STONE_SELLER_ROUTE134
	return

StoneSeller_EventScript_ShowAtRoute134::
	setflag FLAG_HIDE_STONE_SELLER_ROUTE114
	setflag FLAG_HIDE_STONE_SELLER_ROUTE110
	setflag FLAG_HIDE_STONE_SELLER_ROUTE123
	clearflag FLAG_HIDE_STONE_SELLER_ROUTE134
	return

StoneSeller_EventScript_HideEverywhere::
	setflag FLAG_HIDE_STONE_SELLER_ROUTE114
	setflag FLAG_HIDE_STONE_SELLER_ROUTE110
	setflag FLAG_HIDE_STONE_SELLER_ROUTE123
	setflag FLAG_HIDE_STONE_SELLER_ROUTE134
	return

@ Talk entry points. VAR_TEMP_0 / VAR_TEMP_1 = the two stones on sale,
@ VAR_TEMP_2 = stage.
StoneSeller_EventScript_Route114::
	lock
	faceplayer
	setvar VAR_TEMP_2, 0
	switch VAR_STARTER_MON
	case 0, StoneSeller_EventScript_HoennPickedTreecko
	case 1, StoneSeller_EventScript_HoennPickedTorchic
	goto StoneSeller_EventScript_HoennPickedMudkip
	end

StoneSeller_EventScript_HoennPickedTreecko::
	setvar VAR_TEMP_0, ITEM_BLAZIKENITE
	setvar VAR_TEMP_1, ITEM_SWAMPERTITE
	goto StoneSeller_EventScript_Talk
	end

StoneSeller_EventScript_HoennPickedTorchic::
	setvar VAR_TEMP_0, ITEM_SCEPTILITE
	setvar VAR_TEMP_1, ITEM_SWAMPERTITE
	goto StoneSeller_EventScript_Talk
	end

StoneSeller_EventScript_HoennPickedMudkip::
	setvar VAR_TEMP_0, ITEM_SCEPTILITE
	setvar VAR_TEMP_1, ITEM_BLAZIKENITE
	goto StoneSeller_EventScript_Talk
	end

StoneSeller_EventScript_Route110::
	lock
	faceplayer
	setvar VAR_TEMP_2, 1
	setvar VAR_TEMP_0, ITEM_CHESNAUGHTITE
	setvar VAR_TEMP_1, ITEM_EMBOARITE
	goto StoneSeller_EventScript_Talk
	end

StoneSeller_EventScript_Route123::
	lock
	faceplayer
	setvar VAR_TEMP_2, 2
	setvar VAR_TEMP_0, ITEM_MEGANIUMITE
	setvar VAR_TEMP_1, ITEM_FERALIGITE
	goto StoneSeller_EventScript_Talk
	end

StoneSeller_EventScript_Route134::
	lock
	faceplayer
	setvar VAR_TEMP_2, 3
	setvar VAR_TEMP_0, ITEM_GRENINJITE
	setvar VAR_TEMP_1, ITEM_DELPHOXITE
	goto StoneSeller_EventScript_Talk
	end

StoneSeller_EventScript_Talk::
	call StoneSeller_EventScript_ComputeSoldOut
	goto_if_ne VAR_TEMP_3, TRUE, StoneSeller_EventScript_Shop
	goto_if_eq VAR_TEMP_4, TRUE, StoneSeller_EventScript_Advance
	goto StoneSeller_EventScript_Shop
	end

@ Sets VAR_TEMP_3 / VAR_TEMP_4 to TRUE when the first / second stone is
@ sold out (bought from the seller, or already owned in the bag).
StoneSeller_EventScript_ComputeSoldOut::
	setvar VAR_TEMP_3, FALSE
	setvar VAR_TEMP_4, FALSE
	copyvar VAR_TEMP_5, VAR_STONE_SELLER_TOUR_STATE
	subvar VAR_TEMP_5, VAR_TEMP_2
	call_if_eq VAR_TEMP_5, 4, StoneSeller_EventScript_MarkFirstSoldOut
	call_if_eq VAR_TEMP_5, 12, StoneSeller_EventScript_MarkFirstSoldOut
	call_if_eq VAR_TEMP_5, 8, StoneSeller_EventScript_MarkSecondSoldOut
	call_if_eq VAR_TEMP_5, 12, StoneSeller_EventScript_MarkSecondSoldOut
	checkitem VAR_TEMP_0
	call_if_eq VAR_RESULT, TRUE, StoneSeller_EventScript_MarkFirstSoldOut
	checkitem VAR_TEMP_1
	call_if_eq VAR_RESULT, TRUE, StoneSeller_EventScript_MarkSecondSoldOut
	return

StoneSeller_EventScript_MarkFirstSoldOut::
	setvar VAR_TEMP_3, TRUE
	return

StoneSeller_EventScript_MarkSecondSoldOut::
	setvar VAR_TEMP_4, TRUE
	return

@ Both stones are gone: hint at the next stop and move on.
StoneSeller_EventScript_Advance::
	switch VAR_TEMP_2
	case 0, StoneSeller_EventScript_AdvanceFromRoute114
	case 1, StoneSeller_EventScript_AdvanceFromRoute110
	case 2, StoneSeller_EventScript_AdvanceFromRoute123
	goto StoneSeller_EventScript_AdvanceFromRoute134
	end

StoneSeller_EventScript_AdvanceFromRoute114::
	msgbox StoneSeller_Text_AdvanceFromRoute114, MSGBOX_DEFAULT
	setvar VAR_STONE_SELLER_TOUR_STATE, 1
	goto StoneSeller_EventScript_AdvanceFinish
	end

StoneSeller_EventScript_AdvanceFromRoute110::
	msgbox StoneSeller_Text_AdvanceFromRoute110, MSGBOX_DEFAULT
	setvar VAR_STONE_SELLER_TOUR_STATE, 2
	goto StoneSeller_EventScript_AdvanceFinish
	end

StoneSeller_EventScript_AdvanceFromRoute123::
	msgbox StoneSeller_Text_AdvanceFromRoute123, MSGBOX_DEFAULT
	setvar VAR_STONE_SELLER_TOUR_STATE, 3
	goto StoneSeller_EventScript_AdvanceFinish
	end

StoneSeller_EventScript_AdvanceFromRoute134::
	msgbox StoneSeller_Text_AdvanceFromRoute134, MSGBOX_DEFAULT
	setvar VAR_STONE_SELLER_TOUR_STATE, 4
	goto StoneSeller_EventScript_AdvanceFinish
	end

StoneSeller_EventScript_AdvanceFinish::
	removeobject VAR_LAST_TALKED
	release
	end

StoneSeller_EventScript_Shop::
	switch VAR_TEMP_2
	case 0, StoneSeller_EventScript_GreetingRoute114
	case 1, StoneSeller_EventScript_GreetingRoute110
	case 2, StoneSeller_EventScript_GreetingRoute123
	goto StoneSeller_EventScript_GreetingRoute134
	end

StoneSeller_EventScript_GreetingRoute114::
	msgbox StoneSeller_Text_GreetingRoute114, MSGBOX_DEFAULT
	goto StoneSeller_EventScript_MenuOpen
	end

StoneSeller_EventScript_GreetingRoute110::
	msgbox StoneSeller_Text_GreetingRoute110, MSGBOX_DEFAULT
	goto StoneSeller_EventScript_MenuOpen
	end

StoneSeller_EventScript_GreetingRoute123::
	msgbox StoneSeller_Text_GreetingRoute123, MSGBOX_DEFAULT
	goto StoneSeller_EventScript_MenuOpen
	end

StoneSeller_EventScript_GreetingRoute134::
	msgbox StoneSeller_Text_GreetingRoute134, MSGBOX_DEFAULT
	goto StoneSeller_EventScript_MenuOpen
	end

StoneSeller_EventScript_MenuOpen::
	showmoneybox 0, 0
	goto StoneSeller_EventScript_Menu
	end

StoneSeller_EventScript_Menu::
	call StoneSeller_EventScript_ComputeSoldOut
	message StoneSeller_Text_Choose
	waitmessage
	switch VAR_TEMP_2
	case 0, StoneSeller_EventScript_MenuRoute114
	case 1, StoneSeller_EventScript_MenuRoute110
	case 2, StoneSeller_EventScript_MenuRoute123
	goto StoneSeller_EventScript_MenuRoute134
	end

StoneSeller_EventScript_MenuRoute114::
	switch VAR_STARTER_MON
	case 0, StoneSeller_EventScript_MenuHoennPickedTreecko
	case 1, StoneSeller_EventScript_MenuHoennPickedTorchic
	goto StoneSeller_EventScript_MenuHoennPickedMudkip
	end

StoneSeller_EventScript_MenuHoennPickedTreecko::
	goto_if_eq VAR_TEMP_3, TRUE, StoneSeller_EventScript_MenuHoennTreeckoFirstSoldOut
	dynmultipush StoneSeller_Text_FadedBlazikenite, 0
	goto StoneSeller_EventScript_MenuHoennTreeckoSecond
	end

StoneSeller_EventScript_MenuHoennTreeckoFirstSoldOut::
	dynmultipush StoneSeller_Text_FadedBlazikeniteSoldOut, 0
	goto StoneSeller_EventScript_MenuHoennTreeckoSecond
	end

StoneSeller_EventScript_MenuHoennTreeckoSecond::
	goto_if_eq VAR_TEMP_4, TRUE, StoneSeller_EventScript_MenuHoennTreeckoSecondSoldOut
	dynmultipush StoneSeller_Text_FadedSwampertite, 1
	goto StoneSeller_EventScript_MenuQuitOption
	end

StoneSeller_EventScript_MenuHoennTreeckoSecondSoldOut::
	dynmultipush StoneSeller_Text_FadedSwampertiteSoldOut, 1
	goto StoneSeller_EventScript_MenuQuitOption
	end

StoneSeller_EventScript_MenuHoennPickedTorchic::
	goto_if_eq VAR_TEMP_3, TRUE, StoneSeller_EventScript_MenuHoennTorchicFirstSoldOut
	dynmultipush StoneSeller_Text_FadedSceptilite, 0
	goto StoneSeller_EventScript_MenuHoennTorchicSecond
	end

StoneSeller_EventScript_MenuHoennTorchicFirstSoldOut::
	dynmultipush StoneSeller_Text_FadedSceptiliteSoldOut, 0
	goto StoneSeller_EventScript_MenuHoennTorchicSecond
	end

StoneSeller_EventScript_MenuHoennTorchicSecond::
	goto_if_eq VAR_TEMP_4, TRUE, StoneSeller_EventScript_MenuHoennTorchicSecondSoldOut
	dynmultipush StoneSeller_Text_FadedSwampertite, 1
	goto StoneSeller_EventScript_MenuQuitOption
	end

StoneSeller_EventScript_MenuHoennTorchicSecondSoldOut::
	dynmultipush StoneSeller_Text_FadedSwampertiteSoldOut, 1
	goto StoneSeller_EventScript_MenuQuitOption
	end

StoneSeller_EventScript_MenuHoennPickedMudkip::
	goto_if_eq VAR_TEMP_3, TRUE, StoneSeller_EventScript_MenuHoennMudkipFirstSoldOut
	dynmultipush StoneSeller_Text_FadedSceptilite, 0
	goto StoneSeller_EventScript_MenuHoennMudkipSecond
	end

StoneSeller_EventScript_MenuHoennMudkipFirstSoldOut::
	dynmultipush StoneSeller_Text_FadedSceptiliteSoldOut, 0
	goto StoneSeller_EventScript_MenuHoennMudkipSecond
	end

StoneSeller_EventScript_MenuHoennMudkipSecond::
	goto_if_eq VAR_TEMP_4, TRUE, StoneSeller_EventScript_MenuHoennMudkipSecondSoldOut
	dynmultipush StoneSeller_Text_FadedBlazikenite, 1
	goto StoneSeller_EventScript_MenuQuitOption
	end

StoneSeller_EventScript_MenuHoennMudkipSecondSoldOut::
	dynmultipush StoneSeller_Text_FadedBlazikeniteSoldOut, 1
	goto StoneSeller_EventScript_MenuQuitOption
	end

StoneSeller_EventScript_MenuRoute110::
	goto_if_eq VAR_TEMP_3, TRUE, StoneSeller_EventScript_MenuRoute110FirstSoldOut
	dynmultipush StoneSeller_Text_Chesnaughtite, 0
	goto StoneSeller_EventScript_MenuRoute110Second
	end

StoneSeller_EventScript_MenuRoute110FirstSoldOut::
	dynmultipush StoneSeller_Text_ChesnaughtiteSoldOut, 0
	goto StoneSeller_EventScript_MenuRoute110Second
	end

StoneSeller_EventScript_MenuRoute110Second::
	goto_if_eq VAR_TEMP_4, TRUE, StoneSeller_EventScript_MenuRoute110SecondSoldOut
	dynmultipush StoneSeller_Text_Emboarite, 1
	goto StoneSeller_EventScript_MenuQuitOption
	end

StoneSeller_EventScript_MenuRoute110SecondSoldOut::
	dynmultipush StoneSeller_Text_EmboariteSoldOut, 1
	goto StoneSeller_EventScript_MenuQuitOption
	end

StoneSeller_EventScript_MenuRoute123::
	goto_if_eq VAR_TEMP_3, TRUE, StoneSeller_EventScript_MenuRoute123FirstSoldOut
	dynmultipush StoneSeller_Text_Meganiumite, 0
	goto StoneSeller_EventScript_MenuRoute123Second
	end

StoneSeller_EventScript_MenuRoute123FirstSoldOut::
	dynmultipush StoneSeller_Text_MeganiumiteSoldOut, 0
	goto StoneSeller_EventScript_MenuRoute123Second
	end

StoneSeller_EventScript_MenuRoute123Second::
	goto_if_eq VAR_TEMP_4, TRUE, StoneSeller_EventScript_MenuRoute123SecondSoldOut
	dynmultipush StoneSeller_Text_Feraligite, 1
	goto StoneSeller_EventScript_MenuQuitOption
	end

StoneSeller_EventScript_MenuRoute123SecondSoldOut::
	dynmultipush StoneSeller_Text_FeraligiteSoldOut, 1
	goto StoneSeller_EventScript_MenuQuitOption
	end

StoneSeller_EventScript_MenuRoute134::
	goto_if_eq VAR_TEMP_3, TRUE, StoneSeller_EventScript_MenuRoute134FirstSoldOut
	dynmultipush StoneSeller_Text_Greninjite, 0
	goto StoneSeller_EventScript_MenuRoute134Second
	end

StoneSeller_EventScript_MenuRoute134FirstSoldOut::
	dynmultipush StoneSeller_Text_GreninjiteSoldOut, 0
	goto StoneSeller_EventScript_MenuRoute134Second
	end

StoneSeller_EventScript_MenuRoute134Second::
	goto_if_eq VAR_TEMP_4, TRUE, StoneSeller_EventScript_MenuRoute134SecondSoldOut
	dynmultipush StoneSeller_Text_Delphoxite, 1
	goto StoneSeller_EventScript_MenuQuitOption
	end

StoneSeller_EventScript_MenuRoute134SecondSoldOut::
	dynmultipush StoneSeller_Text_DelphoxiteSoldOut, 1
	goto StoneSeller_EventScript_MenuQuitOption
	end

StoneSeller_EventScript_MenuQuitOption::
	dynmultipush StoneSeller_Text_Quit, 2
	dynmultistack 0, 0, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, StoneSeller_EventScript_BuyFirst
	case 1, StoneSeller_EventScript_BuySecond
	goto StoneSeller_EventScript_Quit
	end

StoneSeller_EventScript_BuyFirst::
	goto_if_eq VAR_TEMP_3, TRUE, StoneSeller_EventScript_SoldOut
	copyvar VAR_TEMP_6, VAR_TEMP_0
	setvar VAR_TEMP_7, 4
	goto StoneSeller_EventScript_TryBuy
	end

StoneSeller_EventScript_BuySecond::
	goto_if_eq VAR_TEMP_4, TRUE, StoneSeller_EventScript_SoldOut
	copyvar VAR_TEMP_6, VAR_TEMP_1
	setvar VAR_TEMP_7, 8
	goto StoneSeller_EventScript_TryBuy
	end

StoneSeller_EventScript_TryBuy::
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, StoneSeller_EventScript_NotEnoughMoney
	giveitem VAR_TEMP_6
	goto_if_eq VAR_RESULT, FALSE, StoneSeller_EventScript_Menu
	removemoney 1500
	updatemoneybox
	call_if_eq VAR_TEMP_7, 4, StoneSeller_EventScript_MarkFirstBought
	call_if_eq VAR_TEMP_7, 8, StoneSeller_EventScript_MarkSecondBought
	goto StoneSeller_EventScript_Menu
	end

StoneSeller_EventScript_MarkFirstBought::
	addvar VAR_STONE_SELLER_TOUR_STATE, 4
	return

StoneSeller_EventScript_MarkSecondBought::
	addvar VAR_STONE_SELLER_TOUR_STATE, 8
	return

StoneSeller_EventScript_SoldOut::
	msgbox StoneSeller_Text_SoldOut, MSGBOX_DEFAULT
	goto StoneSeller_EventScript_Menu
	end

StoneSeller_EventScript_NotEnoughMoney::
	msgbox StoneSeller_Text_NotEnoughMoney, MSGBOX_DEFAULT
	goto StoneSeller_EventScript_Menu
	end

StoneSeller_EventScript_Quit::
	hidemoneybox
	call StoneSeller_EventScript_ComputeSoldOut
	goto_if_ne VAR_TEMP_3, TRUE, StoneSeller_EventScript_Farewell
	goto_if_ne VAR_TEMP_4, TRUE, StoneSeller_EventScript_Farewell
	@ Both stones were bought on the spot: give the next-stop hint and
	@ move on right away, like a fresh talk in the sold-out state would.
	goto StoneSeller_EventScript_Advance
	end

StoneSeller_EventScript_Farewell::
	msgbox StoneSeller_Text_Farewell, MSGBOX_DEFAULT
	release
	end

StoneSeller_Text_GreetingRoute114:
	.string "{JPN}やあ 旅の 人。\n色あせた 石を 売って いるんだ。\pどれも 1個 1500円。\n見て いって くれよ。$"

StoneSeller_Text_GreetingRoute110:
	.string "{JPN}やあ また 会ったね。\n今度は こんな 石を 持って きたよ。\pどれも 1個 1500円。\n見て いって くれよ。$"

StoneSeller_Text_GreetingRoute123:
	.string "{JPN}やあ また 会ったね。\n石の 品ぞろえが 変わったよ。\pどれも 1個 1500円。\n見て いって くれよ。$"

StoneSeller_Text_GreetingRoute134:
	.string "{JPN}やあ こんな ところまで\nよく 来たね。\p最後の 石を 持って きたよ。\nどれも 1個 1500円だ。$"

StoneSeller_Text_Choose:
	.string "{JPN}どれを 買う?$"

StoneSeller_Text_SoldOut:
	.string "{JPN}ああ それは もう\n売り切れ なんだ。$"

StoneSeller_Text_NotEnoughMoney:
	.string "{JPN}お金が 足りない ようだね。\nまた 来て くれよ。$"

StoneSeller_Text_Farewell:
	.string "{JPN}ありがとう。\nまた 会おう。$"

StoneSeller_Text_AdvanceFromRoute114:
	.string "{JPN}おかげで 石は 全部\n売り切れたよ。\p次は からくり屋敷の 近くに\n用が あるんだ。\pじゃあ また どこかで\n会おう。$"

StoneSeller_Text_AdvanceFromRoute110:
	.string "{JPN}おかげで 石は 全部\n売り切れたよ。\p次は おくりびやまの 近くへ\n探し物を 探しに 行くんだ。\pじゃあ また どこかで\n会おう。$"

StoneSeller_Text_AdvanceFromRoute123:
	.string "{JPN}おかげで 石は 全部\n売り切れたよ。\pキナギタウンの 近くに\n忘れ物が あるんだ。\pじゃあ また どこかで\n会おう。$"

StoneSeller_Text_AdvanceFromRoute134:
	.string "{JPN}おかげで 石は 全部\n売り切れたよ。\p長い 旅に つきあって くれて\nありがとう。\pこれで 私の 商売も\nおしまいだ。元気でね。$"

StoneSeller_Text_FadedSceptilite:
	.string "{JPN}色あせたジュカインナイト$"

StoneSeller_Text_FadedSceptiliteSoldOut:
	.string "{JPN}色あせたジュカインナイト 売り切れ$"

StoneSeller_Text_FadedBlazikenite:
	.string "{JPN}色あせたバシャーモナイト$"

StoneSeller_Text_FadedBlazikeniteSoldOut:
	.string "{JPN}色あせたバシャーモナイト 売り切れ$"

StoneSeller_Text_FadedSwampertite:
	.string "{JPN}色あせたラグラージナイト$"

StoneSeller_Text_FadedSwampertiteSoldOut:
	.string "{JPN}色あせたラグラージナイト 売り切れ$"

StoneSeller_Text_Chesnaughtite:
	.string "{JPN}ブリガロナイト$"

StoneSeller_Text_ChesnaughtiteSoldOut:
	.string "{JPN}ブリガロナイト 売り切れ$"

StoneSeller_Text_Emboarite:
	.string "{JPN}エンブオナイト$"

StoneSeller_Text_EmboariteSoldOut:
	.string "{JPN}エンブオナイト 売り切れ$"

StoneSeller_Text_Meganiumite:
	.string "{JPN}メガニウムナイト$"

StoneSeller_Text_MeganiumiteSoldOut:
	.string "{JPN}メガニウムナイト 売り切れ$"

StoneSeller_Text_Feraligite:
	.string "{JPN}オーダイルナイト$"

StoneSeller_Text_FeraligiteSoldOut:
	.string "{JPN}オーダイルナイト 売り切れ$"

StoneSeller_Text_Greninjite:
	.string "{JPN}ゲッコウガナイト$"

StoneSeller_Text_GreninjiteSoldOut:
	.string "{JPN}ゲッコウガナイト 売り切れ$"

StoneSeller_Text_Delphoxite:
	.string "{JPN}マフォクシナイト$"

StoneSeller_Text_DelphoxiteSoldOut:
	.string "{JPN}マフォクシナイト 売り切れ$"

StoneSeller_Text_Quit:
	.string "{JPN}やめる$"
