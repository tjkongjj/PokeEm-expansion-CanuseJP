MauvilleCity_BikeShop_MapScripts::
	.byte 0

MauvilleCity_BikeShop_EventScript_Rydel::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_BIKE, MauvilleCity_BikeShop_EventScript_AskSwitchBikes
	goto_if_set FLAG_DECLINED_BIKE, MauvilleCity_BikeShop_EventScript_SkipGreeting
	msgbox MauvilleCity_BikeShop_Text_RydelGreeting, MSGBOX_DEFAULT
	msgbox MauvilleCity_BikeShop_Text_DidYouComeFromFarAway, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_BikeShop_EventScript_YesFar
	goto_if_eq VAR_RESULT, NO, MauvilleCity_BikeShop_EventScript_NotFar
	end

MauvilleCity_BikeShop_EventScript_SkipGreeting::
	msgbox MauvilleCity_BikeShop_Text_DidYouComeFromFarAway, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_BikeShop_EventScript_YesFar
	goto_if_eq VAR_RESULT, NO, MauvilleCity_BikeShop_EventScript_NotFar
	end

MauvilleCity_BikeShop_EventScript_ChooseBike::
	message MauvilleCity_BikeShop_Text_ExplainBikesChooseWhichOne
	waitmessage
	multichoice 21, 8, MULTI_BIKE, TRUE
	switch VAR_RESULT
	case 0, MauvilleCity_BikeShop_EventScript_GetMachBike
	case 1, MauvilleCity_BikeShop_EventScript_GetAcroBike
	end

MauvilleCity_BikeShop_EventScript_NotFar::
	setflag FLAG_DECLINED_BIKE
	msgbox MauvilleCity_BikeShop_Text_GuessYouDontNeedBike, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_EventScript_YesFar::
	setflag FLAG_RECEIVED_BIKE
	goto MauvilleCity_BikeShop_EventScript_ChooseBike
	end

MauvilleCity_BikeShop_EventScript_GetMachBike::
	msgbox MauvilleCity_BikeShop_Text_ChoseMachBike, MSGBOX_DEFAULT
	giveitem ITEM_MACH_BIKE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	goto MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes
	end

MauvilleCity_BikeShop_EventScript_GetAcroBike::
	msgbox MauvilleCity_BikeShop_Text_ChoseAcroBike, MSGBOX_DEFAULT
	giveitem ITEM_ACRO_BIKE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	goto MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes
	end

MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes::
	msgbox MauvilleCity_BikeShop_Text_ComeBackToSwitchBikes, MSGBOX_DEFAULT
	special SwapRegisteredBike
	release
	end

MauvilleCity_BikeShop_EventScript_AskSwitchBikes::
	msgbox MauvilleCity_BikeShop_Text_WantToSwitchBikes, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_BikeShop_EventScript_SwitchBikes
	goto_if_eq VAR_RESULT, NO, MauvilleCity_BikeShop_EventScript_KeepBike
	end

@ If the player does not have a bike on them Rydel assumes its stored in the PC
MauvilleCity_BikeShop_EventScript_SwitchBikes::
	msgbox MauvilleCity_BikeShop_Text_IllSwitchBikes, MSGBOX_DEFAULT
	checkitem ITEM_ACRO_BIKE
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_BikeShop_EventScript_SwitchAcroForMach
	checkitem ITEM_MACH_BIKE
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_BikeShop_EventScript_SwitchMachForAcro
	msgbox MauvilleCity_BikeShop_Text_OhYourBikeIsInPC, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_EventScript_KeepBike::
	msgbox MauvilleCity_BikeShop_Text_HappyYouLikeIt, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_EventScript_SwitchAcroForMach::
	incrementgamestat GAME_STAT_TRADED_BIKES
	msgbox MauvilleCity_BikeShop_Text_ExchangedAcroForMach, MSGBOX_DEFAULT
	removeitem ITEM_ACRO_BIKE
	giveitem ITEM_MACH_BIKE
	goto MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes
	end

MauvilleCity_BikeShop_EventScript_SwitchMachForAcro::
	incrementgamestat GAME_STAT_TRADED_BIKES
	msgbox MauvilleCity_BikeShop_Text_ExchangedMachForAcro, MSGBOX_DEFAULT
	removeitem ITEM_MACH_BIKE
	giveitem ITEM_ACRO_BIKE
	goto MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes
	end

MauvilleCity_BikeShop_EventScript_Assistant::
	msgbox MauvilleCity_BikeShop_Text_HandbooksAreInBack, MSGBOX_NPC
	end

MauvilleCity_BikeShop_EventScript_MachBikeHandbook::
	message MauvilleCity_BikeShop_Text_MachHandbookWhichPage
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage
	end

MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage::
	multichoice 0, 0, MULTI_MACH_BIKE_INFO, FALSE
	switch VAR_RESULT
	case 0, MauvilleCity_BikeShop_EventScript_HowToRide
	case 1, MauvilleCity_BikeShop_EventScript_HowToTurn
	case 2, MauvilleCity_BikeShop_EventScript_SandySlopes
	case 3, MauvilleCity_BikeShop_EventScript_ExitMachHandbook
	case MULTI_B_PRESSED, MauvilleCity_BikeShop_EventScript_ExitMachHandbook
	end

MauvilleCity_BikeShop_EventScript_HowToRide::
	message MauvilleCity_BikeShop_Text_HowToRideMachBike
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage
	end

MauvilleCity_BikeShop_EventScript_HowToTurn::
	message MauvilleCity_BikeShop_Text_HowToTurnMachBike
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage
	end

MauvilleCity_BikeShop_EventScript_SandySlopes::
	message MauvilleCity_BikeShop_Text_SandySlopes
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage
	end

MauvilleCity_BikeShop_EventScript_ExitMachHandbook::
	release
	end

MauvilleCity_BikeShop_EventScript_AcroBikeHandbook::
	message MauvilleCity_BikeShop_Text_AcroHandbookWhichPage
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage
	end

MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage::
	multichoice 0, 0, MULTI_ACRO_BIKE_INFO, FALSE
	switch VAR_RESULT
	case 0, MauvilleCity_BikeShop_EventScript_Wheelies
	case 1, MauvilleCity_BikeShop_EventScript_BunnyHops
	case 2, MauvilleCity_BikeShop_EventScript_Jumps
	case 3, MauvilleCity_BikeShop_EventScript_ExitAcroHandbook
	case MULTI_B_PRESSED, MauvilleCity_BikeShop_EventScript_ExitAcroHandbook
	end

MauvilleCity_BikeShop_EventScript_Wheelies::
	message MauvilleCity_BikeShop_Text_Wheelies
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage
	end

MauvilleCity_BikeShop_EventScript_BunnyHops::
	message MauvilleCity_BikeShop_Text_BunnyHops
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage
	end

MauvilleCity_BikeShop_EventScript_Jumps::
	message MauvilleCity_BikeShop_Text_Jumps
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage
	end

MauvilleCity_BikeShop_EventScript_ExitAcroHandbook::
	release
	end

MauvilleCity_BikeShop_Text_RydelGreeting:
	.string "……おや? こりゃまた ずいぶん\n元気そうな お客さんが 来たのう!\pわたしは 人呼んで ミスターカゼノ\nこの サイクルショップの オーナーさ!"
	.string ""
	.string ""
	.string "$"

MauvilleCity_BikeShop_Text_DidYouComeFromFarAway:
	.string "カゼノ『君の ランニングシューズ\nものすごく 汚れて いるけど\lどこか 遠くから やって来たのかい?"
	.string ""
	.string "$"

MauvilleCity_BikeShop_Text_GuessYouDontNeedBike:
	.string "カゼノ『そうかい?\nじゃあ わたしの 自転車は\l必要 なさそうだね"
	.string ""
	.string "$"

MauvilleCity_BikeShop_Text_ExplainBikesChooseWhichOne:
	.string "カゼノ『フムフム……\pなんと ミシロタウンから はるばると!?\nすごい 遠く じゃないか?\pわたしの 自転車が あれば\n心地よい 風を 感じながら\l楽に いろんな ところへ 行けるのに!\pよーし!\n君に 自転車を あげよう!\pいや ちょっと 待て!\p自転車 には 2種類の\nタイプが あるのを 忘れとった!\pそれはな……\nマッハじてんしゃと ダートじてんしゃだ!\pマッハじてんしゃは\n全身で 風を 感じたい 人に!\pダートじてんしゃは\nテクニックを 楽しみたい 人に!\pおじさん 親切 だから\n君の 好きな 方を あげちゃうよ!\pさあ! どちらを 選ぶ?"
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
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_BikeShop_Text_ChoseMachBike:
	.string "{PLAYER}は\nマッハじてんしゃを 選んだ!$"

MauvilleCity_BikeShop_Text_ChoseAcroBike:
	.string "{PLAYER}は\nダートじてんしゃを 選んだ!$"

MauvilleCity_BikeShop_Text_ComeBackToSwitchBikes:
	.string "カゼノ『もしも 別の タイプと\n交換 したくなった ときには\lいつでも わたしに 声を かけてくれ!"
	.string ""
	.string "$"

MauvilleCity_BikeShop_Text_WantToSwitchBikes:
	.string "カゼノ『おや? 違う タイプの\n自転車に 乗り換えたく なったのかな?"
	.string "$"

MauvilleCity_BikeShop_Text_IllSwitchBikes:
	.string "カゼノ『じゃあ 君が 今 持っている\n自転車を 交換 してあげよう!"
	.string "$"

MauvilleCity_BikeShop_Text_ExchangedMachForAcro:
	.string "{PLAYER}は マッハじてんしゃを\nダートじてんしゃに 替えてもらった!"
	.string "$"

MauvilleCity_BikeShop_Text_ExchangedAcroForMach:
	.string "{PLAYER}は ダートじてんしゃを\nマッハじてんしゃに 替えてもらった!"
	.string "$"

MauvilleCity_BikeShop_Text_HappyYouLikeIt:
	.string "カゼノ『そうか そうか!\n気に入ってくれて 嬉しいぞ!"
	.string "$"

MauvilleCity_BikeShop_Text_OhYourBikeIsInPC:
	.string "……おや?\n君に あげた 自転車 どうした?\pそうか パソコンに 預けてあるのか\pパソコンから 取り出して 持ってきたら\n交換して あげる からな!\p君の 冒険に……\n追い風が 吹くことを 祈ってるよ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_BikeShop_Text_HandbooksAreInBack:
	.string "僕は ここで 働き ながら\n自転車の 勉強を してるんだ\p自転車の 乗り方で\n何か 分からないことが あったら\p奥の部屋に 解説書が あるから\nそれを 読んでみると いいよ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_BikeShop_Text_MachHandbookWhichPage:
	.string "マッハじてんしゃの\n解説書が 置いてある!\pどの ページを 読もうかな?"
	.string ""
	.string "$"

MauvilleCity_BikeShop_Text_HowToRideMachBike:
	.string "自転車に 乗って 十字ボタンを\n押した方に 自転車は 走ります!\p少し 走っていく うちに\nスピードが 上がっていく でしょう!\p止まりたいときは 十字ボタンから\n手を 離せば スピードが 落ちて\l自然に 止まって くれるはずです!\p……別の ページを 読みますか?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_BikeShop_Text_HowToTurnMachBike:
	.string "マッハじてんしゃは スピードが 速くて\n急に 止まることは できません\pだから 角を 曲がるときには\nちょっとした コツが 必要です!\p曲がりたい 角の 少し 手前で\n十字ボタンから 手を 離して\lスピードを 落として 曲がりましょう!\p……別の ページを 読みますか?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_BikeShop_Text_SandySlopes:
	.string "ホウエン地方には ところどころに\n小さな 砂の坂が あります!\pそこは 砂が 崩れやすい ために\n普通は 登ることが できませんが\pマッハじてんしゃに 乗っていれば\n登ることが できるのです!\p……別の ページを 読みますか?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_BikeShop_Text_AcroHandbookWhichPage:
	.string "ダートじてんしゃの\n解説書が 置いてある!\pどの ページを 読もうかな?"
	.string ""
	.string "$"

MauvilleCity_BikeShop_Text_Wheelies:
	.string "自転車に 乗って Bボタンを 押すと\nその場で 前輪が 持ち上がります!\pそのままで 十字ボタンを 押せば\n前輪を 上げた 状態で\l走ることが できるのです!\pそれが ウイリーという テクニック!\p……別の ページを 読みますか?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_BikeShop_Text_BunnyHops:
	.string "Bボタンを 押したままに していると\nウイリーしながら その場で ピョンピョン\l跳び跳ねることが できます!\pそれが ダニエルという テクニック!\pダニエルのまま 走ることも できます!\p……別の ページを 読みますか?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_BikeShop_Text_Jumps:
	.string "ダートじてんしゃに 乗っているとき\n十字ボタンと Bボタンを\l同時に 押すと ジャンプします!\p横へ 押せば 横に ジャンプ!\p後ろへ 押せば ジャンプしながら\n方向を 変えることが できます!\p……別の ページを 読みますか?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"
