SlateportCity_NameRatersHouse_MapScripts::
	.byte 0

SlateportCity_NameRatersHouse_EventScript_NameRater::
	lock
	faceplayer
	msgbox SlateportTeishokuya_Text_Greeting, MSGBOX_DEFAULT
	goto_if_unset FLAG_BADGE08_GET, SlateportTeishokuya_EventScript_NotOpenYet
	dynmultipush SlateportTeishokuya_Text_Order, 0
	dynmultipush SlateportTeishokuya_Text_AbilityPatchExchange, 1
	specialvar VAR_RESULT, Special_TeishokuyaHasGoldSymbol
	call_if_eq VAR_RESULT, TRUE, SlateportTeishokuya_EventScript_PushShinyMeal
	dynmultipush SlateportTeishokuya_Text_Cancel, 2
	dynmultistack 0, 0, FALSE, 4, 0, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	switch VAR_RESULT
	case 0, SlateportTeishokuya_EventScript_Order
	case 1, SlateportTeishokuya_EventScript_AbilityPatchExchange
	case 2, SlateportTeishokuya_EventScript_Cancel
	case TEISHOKUYA_MENU_SHINY_MEAL, SlateportTeishokuya_EventScript_ShinyMeal
	case MULTI_B_PRESSED, SlateportTeishokuya_EventScript_Cancel
	release
	end

SlateportTeishokuya_EventScript_PushShinyMeal::
	dynmultipush SlateportTeishokuya_Text_ShinyMeal, TEISHOKUYA_MENU_SHINY_MEAL
	return

SlateportTeishokuya_EventScript_ShinyMeal::
	msgbox SlateportTeishokuya_Text_ShinyMealPrompt, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GetFrontierBattlePoints
	goto_if_lt VAR_RESULT, TEISHOKUYA_SHINY_MEAL_COST, SlateportTeishokuya_EventScript_NotEnoughBP
	special ChooseNonEggPartyMon
	lock
	faceplayer
	goto_if_ge VAR_0x8004, PARTY_SIZE, SlateportTeishokuya_EventScript_Cancel
	specialvar VAR_RESULT, Special_TeishokuyaGetShinyMealStatus
	goto_if_eq VAR_RESULT, TEISHOKUYA_SHINY_MEAL_INVALID_MON, SlateportTeishokuya_EventScript_CantChooseEgg
	goto_if_eq VAR_RESULT, TEISHOKUYA_SHINY_MEAL_ALREADY_SHINY, SlateportTeishokuya_EventScript_AlreadyShiny
	goto_if_eq VAR_RESULT, TEISHOKUYA_SHINY_MEAL_NOT_ENOUGH_BP, SlateportTeishokuya_EventScript_NotEnoughBP
	goto_if_eq VAR_RESULT, TEISHOKUYA_SHINY_MEAL_CAN_RESTORE, SlateportTeishokuya_EventScript_ConfirmShinyMealRestore
	goto_if_ne VAR_RESULT, TEISHOKUYA_SHINY_MEAL_OK, SlateportTeishokuya_EventScript_ShinyMealFailed
	goto SlateportTeishokuya_EventScript_PlayShinyMeal

SlateportTeishokuya_EventScript_ConfirmShinyMealRestore::
	msgbox SlateportTeishokuya_Text_ConfirmShinyMealRestore, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SlateportTeishokuya_EventScript_Cancel
	closemessage
	goto SlateportTeishokuya_EventScript_PlayShinyMeal

SlateportTeishokuya_EventScript_PlayShinyMeal::
	special BufferMonNickname
	fadescreen FADE_TO_BLACK
	playse SE_BIKE_BELL
	waitse
	special Special_TeishokuyaPlayShinyMealScene
	goto_if_eq VAR_RESULT, TEISHOKUYA_SHINY_MEAL_RESTORED, SlateportTeishokuya_EventScript_ShinyMealRestored
	goto_if_ne VAR_RESULT, TEISHOKUYA_SHINY_MEAL_OK, SlateportTeishokuya_EventScript_ShinyMealFailed
	special Special_RefreshPartyRoamerMons
	msgbox SlateportTeishokuya_Text_ShinyMealDone, MSGBOX_DEFAULT
	release
	end

SlateportTeishokuya_EventScript_ShinyMealRestored::
	special Special_RefreshPartyRoamerMons
	msgbox SlateportTeishokuya_Text_ShinyMealRestored, MSGBOX_DEFAULT
	release
	end

SlateportTeishokuya_EventScript_NotEnoughBP::
	msgbox SlateportTeishokuya_Text_NotEnoughBP, MSGBOX_DEFAULT
	release
	end

SlateportTeishokuya_EventScript_AlreadyShiny::
	msgbox SlateportTeishokuya_Text_AlreadyShiny, MSGBOX_DEFAULT
	release
	end

SlateportTeishokuya_EventScript_ShinyMealFailed::
	msgbox SlateportTeishokuya_Text_ShinyMealFailed, MSGBOX_DEFAULT
	release
	end

SlateportTeishokuya_EventScript_AbilityPatchExchange::
	msgbox SlateportTeishokuya_Text_AbilityPatchExchangePrompt, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SlateportTeishokuya_EventScript_Cancel
	closemessage
	checkitem ITEM_ABILITY_CAPSULE
	goto_if_eq VAR_RESULT, FALSE, SlateportTeishokuya_EventScript_AbilityPatchExchangeNotEnough
	checkitem ITEM_HEART_SCALE
	goto_if_eq VAR_RESULT, FALSE, SlateportTeishokuya_EventScript_AbilityPatchExchangeNotEnough
	checkitem ITEM_MAX_MUSHROOMS
	goto_if_eq VAR_RESULT, FALSE, SlateportTeishokuya_EventScript_AbilityPatchExchangeNotEnough
	checkitem ITEM_MAX_HONEY
	goto_if_eq VAR_RESULT, FALSE, SlateportTeishokuya_EventScript_AbilityPatchExchangeNotEnough
	checkitemspace ITEM_ABILITY_PATCH
	goto_if_eq VAR_RESULT, FALSE, SlateportTeishokuya_EventScript_AbilityPatchExchangeBagFull
	removeitem ITEM_ABILITY_CAPSULE
	removeitem ITEM_HEART_SCALE
	removeitem ITEM_MAX_MUSHROOMS
	removeitem ITEM_MAX_HONEY
	giveitem ITEM_ABILITY_PATCH
	msgbox SlateportTeishokuya_Text_AbilityPatchExchangeDone, MSGBOX_DEFAULT
	release
	end

SlateportTeishokuya_EventScript_AbilityPatchExchangeNotEnough::
	msgbox SlateportTeishokuya_Text_AbilityPatchExchangeNotEnough, MSGBOX_DEFAULT
	release
	end

SlateportTeishokuya_EventScript_AbilityPatchExchangeBagFull::
	msgbox SlateportTeishokuya_Text_AbilityPatchExchangeBagFull, MSGBOX_DEFAULT
	release
	end

SlateportTeishokuya_EventScript_NotOpenYet::
	msgbox SlateportTeishokuya_Text_NotOpenYet, MSGBOX_DEFAULT
	release
	end

SlateportTeishokuya_EventScript_Order::
	checkitem ITEM_MAX_MUSHROOMS, 3
	goto_if_eq VAR_RESULT, FALSE, SlateportTeishokuya_EventScript_NotEnoughFee
	checkitem ITEM_MAX_HONEY, 1
	goto_if_eq VAR_RESULT, FALSE, SlateportTeishokuya_EventScript_NotEnoughFee
	msgbox SlateportTeishokuya_Text_ChooseMealMon, MSGBOX_DEFAULT
	special ChooseNonEggPartyMon
	lock
	faceplayer
	goto_if_ge VAR_0x8004, PARTY_SIZE, SlateportTeishokuya_EventScript_Cancel
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, SlateportTeishokuya_EventScript_CantChooseEgg
	special BufferMonNickname
	msgbox SlateportTeishokuya_Text_ChooseMenu, MSGBOX_DEFAULT
	special Special_TeishokuyaCanToggleGigantamax
	goto_if_eq VAR_RESULT, TRUE, SlateportTeishokuya_EventScript_ShowMenuWithGigantamax
	goto SlateportTeishokuya_EventScript_ShowMenu

SlateportTeishokuya_EventScript_ShowMenuWithGigantamax::
	call SlateportTeishokuya_EventScript_PushTeraTypeMenu
	dynmultipush PartyEatTime_Text_Gigantamax, TEISHOKUYA_MENU_GIGANTAMAX
	dynmultipush PartyEatTime_Text_FullPowerPointPudding, TEISHOKUYA_MENU_PP_MAX
	dynmultipush SlateportTeishokuya_Text_Cancel, TEISHOKUYA_MENU_CANCEL
	dynmultistack 0, 0, FALSE, 8, 0, 0, DYN_MULTICHOICE_CB_NONE
	goto SlateportTeishokuya_EventScript_HandleMenuResult

SlateportTeishokuya_EventScript_ShowMenu::
	call SlateportTeishokuya_EventScript_PushTeraTypeMenu
	dynmultipush PartyEatTime_Text_FullPowerPointPudding, TEISHOKUYA_MENU_PP_MAX
	dynmultipush SlateportTeishokuya_Text_Cancel, TEISHOKUYA_MENU_CANCEL
	dynmultistack 0, 0, FALSE, 8, 0, 0, DYN_MULTICHOICE_CB_NONE
	goto SlateportTeishokuya_EventScript_HandleMenuResult

SlateportTeishokuya_EventScript_PushTeraTypeMenu::
	dynmultipush PartyEatTime_Text_TypeNormal, TYPE_NORMAL
	dynmultipush PartyEatTime_Text_TypeFire, TYPE_FIRE
	dynmultipush PartyEatTime_Text_TypeGrass, TYPE_GRASS
	dynmultipush PartyEatTime_Text_TypeWater, TYPE_WATER
	dynmultipush PartyEatTime_Text_TypeElectric, TYPE_ELECTRIC
	dynmultipush PartyEatTime_Text_TypeIce, TYPE_ICE
	dynmultipush PartyEatTime_Text_TypeFighting, TYPE_FIGHTING
	dynmultipush PartyEatTime_Text_TypePoison, TYPE_POISON
	dynmultipush PartyEatTime_Text_TypeGround, TYPE_GROUND
	dynmultipush PartyEatTime_Text_TypeFlying, TYPE_FLYING
	dynmultipush PartyEatTime_Text_TypePsychic, TYPE_PSYCHIC
	dynmultipush PartyEatTime_Text_TypeBug, TYPE_BUG
	dynmultipush PartyEatTime_Text_TypeRock, TYPE_ROCK
	dynmultipush PartyEatTime_Text_TypeGhost, TYPE_GHOST
	dynmultipush PartyEatTime_Text_TypeDragon, TYPE_DRAGON
	dynmultipush PartyEatTime_Text_TypeDark, TYPE_DARK
	dynmultipush PartyEatTime_Text_TypeSteel, TYPE_STEEL
	dynmultipush PartyEatTime_Text_TypeFairy, TYPE_FAIRY
	dynmultipush PartyEatTime_Text_TypeStellar, TYPE_STELLAR
	return

SlateportTeishokuya_EventScript_HandleMenuResult::
	closemessage
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, SlateportTeishokuya_EventScript_Cancel
	goto_if_eq VAR_RESULT, TEISHOKUYA_MENU_CANCEL, SlateportTeishokuya_EventScript_Cancel
	copyvar VAR_0x8005, VAR_RESULT
	removeitem ITEM_MAX_MUSHROOMS, 3
	removeitem ITEM_MAX_HONEY, 1
	goto_if_eq VAR_0x8005, TEISHOKUYA_MENU_GIGANTAMAX, SlateportTeishokuya_EventScript_ToggleGigantamax
	goto_if_eq VAR_0x8005, TEISHOKUYA_MENU_PP_MAX, SlateportTeishokuya_EventScript_MaxMovePP
	copyvar VAR_RESULT, VAR_0x8005
	special Special_TeishokuyaChangeTeraType
	goto SlateportTeishokuya_EventScript_AfterOrder

SlateportTeishokuya_EventScript_ToggleGigantamax::
	special Special_TeishokuyaToggleGigantamax
	goto SlateportTeishokuya_EventScript_AfterOrder

SlateportTeishokuya_EventScript_MaxMovePP::
	special Special_TeishokuyaMaxMovePP
	goto SlateportTeishokuya_EventScript_AfterOrder

SlateportTeishokuya_EventScript_AfterOrder::
	fadescreen FADE_TO_BLACK
	playse SE_BIKE_BELL
	waitse
	special Special_TeishokuyaPlayMealScene
	special Special_TeishokuyaIncreasePartyFriendship
	msgbox SlateportTeishokuya_Text_Satisfied, MSGBOX_DEFAULT
	release
	end

SlateportTeishokuya_EventScript_NotEnoughFee::
	msgbox SlateportTeishokuya_Text_NotEnoughFee, MSGBOX_DEFAULT
	release
	end

SlateportTeishokuya_EventScript_CantChooseEgg::
	msgbox SlateportTeishokuya_Text_CantChooseEgg, MSGBOX_DEFAULT
	release
	end

SlateportTeishokuya_EventScript_Cancel::
	msgbox SlateportTeishokuya_Text_ComeAgain, MSGBOX_DEFAULT
	release
	end


SlateportTeishokuya_Text_Greeting:
	.string "{JPN}あら いらっしゃい\n"
	.string "おばあちゃんの 食堂だよ\p"
	.string "ごはんは ダイキノコ 3つと\n"
	.string "ダイミツ 1つで 食べられるよ\p"
	.string "ゆっくり していきな$"

SlateportTeishokuya_Text_NotOpenYet:
	.string "{JPN}まだ 開店準備中だよ\n"
	.string "ルネの バッジを とってから おいで$"

SlateportTeishokuya_Text_NotEnoughFee:
	.string "{JPN}注文には ダイキノコ3こ\n"
	.string "ダイミツ1こが いるんだよ\p"
	.string "レイドの 巣で 集めてきな$"

SlateportTeishokuya_Text_Order:
	.string "{JPN}ちゅうもんする$"

SlateportTeishokuya_Text_AbilityPatchExchange:
	.string "{JPN}とくせいパッチこうかん$"

SlateportTeishokuya_Text_AbilityPatchExchangePrompt:
	.string "{JPN}とくせいカプセル ハートのウロコ\n"
	.string "ダイキノコ ダイミツを 1こずつ\p"
	.string "とくせいパッチと こうかんするかい？$"

SlateportTeishokuya_Text_AbilityPatchExchangeNotEnough:
	.string "{JPN}ざいりょうが たりないよ\n"
	.string "4しゅるい 1こずつ もってきな$"

SlateportTeishokuya_Text_AbilityPatchExchangeBagFull:
	.string "{JPN}バッグに 空きが ないよ\n"
	.string "整理してから またおいで$"

SlateportTeishokuya_Text_AbilityPatchExchangeDone:
	.string "{JPN}はい どうぞ\n"
	.string "大事に お使い$"

SlateportTeishokuya_Text_ShinyMeal:
	.string "{JPN}いろちがいごはん$"

SlateportTeishokuya_Text_ShinyMealPrompt:
	.string "{JPN}あら 色違いごはんかい\n"
	.string "BP1つ もらうよ$"

SlateportTeishokuya_Text_NotEnoughBP:
	.string "{JPN}BPが たりないよ$"

SlateportTeishokuya_Text_AlreadyShiny:
	.string "{JPN}その子は もとから 色違いだよ$"

SlateportTeishokuya_Text_ConfirmShinyMealRestore:
	.string "{JPN}1BPで その子を もとの色に\n"
	.string "もどすかい？$"

SlateportTeishokuya_Text_ShinyMealFailed:
	.string "{JPN}ごめんね 今は つくれないよ\n"
	.string "BPは とってないから 安心しな$"

SlateportTeishokuya_Text_ShinyMealDone:
	.string "{JPN}{STR_VAR_1}は\n"
	.string "色違いに なった!$"

SlateportTeishokuya_Text_ShinyMealRestored:
	.string "{JPN}{STR_VAR_1}は\n"
	.string "もとの色に もどった!$"

SlateportTeishokuya_Text_Cancel:
	.string "{JPN}やめる$"

SlateportTeishokuya_Text_ChooseMealMon:
	.string "{JPN}どの子に 食べさせるかい？$"

SlateportTeishokuya_Text_ChooseMenu:
	.string "{JPN}さあ メニューだよ\n"
	.string "なにを 食べさせるかい？$"

SlateportTeishokuya_Text_Satisfied:
	.string "{JPN}{STR_VAR_1}たちは 満足したようだ!$"

SlateportTeishokuya_Text_CantChooseEgg:
	.string "{JPN}タマゴには まだ 早いよ$"

SlateportTeishokuya_Text_ComeAgain:
	.string "{JPN}また おいでね$"
