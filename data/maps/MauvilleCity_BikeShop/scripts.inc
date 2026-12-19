MauvilleCity_BikeShop_MapScripts::
	.byte 0

MauvilleCity_BikeShop_EventScript_Rydel::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_BIKE, MauvilleCity_BikeShop_EventScript_ExplainModes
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

MauvilleCity_BikeShop_EventScript_NotFar::
	setflag FLAG_DECLINED_BIKE
	msgbox MauvilleCity_BikeShop_Text_GuessYouDontNeedBike, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_EventScript_YesFar::
	setflag FLAG_RECEIVED_BIKE
	msgbox MauvilleCity_BikeShop_Text_GiveBike, MSGBOX_DEFAULT
	giveitem ITEM_BICYCLE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox MauvilleCity_BikeShop_Text_ExplainModes, MSGBOX_DEFAULT
	release
	end

@ Already received: convert any old mach/acro bike still held, hand over
@ the unified bike if it is missing (e.g. bag was full), explain modes.
MauvilleCity_BikeShop_EventScript_ExplainModes::
	special SwapRegisteredBike
	checkitem ITEM_BICYCLE
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_BikeShop_EventScript_ExplainModesText
	msgbox MauvilleCity_BikeShop_Text_GiveBike, MSGBOX_DEFAULT
	giveitem ITEM_BICYCLE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
MauvilleCity_BikeShop_EventScript_ExplainModesText::
	msgbox MauvilleCity_BikeShop_Text_ExplainModes, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_Text_RydelGreeting:
	.string "……おや? こりゃまた ずいぶん\n元気そうな お客さんが 来たのう!\pわたしは 人呼んで ミスターカゼノ\nこの サイクルショップの オーナーさ!"
	.string "$"

MauvilleCity_BikeShop_Text_DidYouComeFromFarAway:
	.string "カゼノ『君の ランニングシューズ\nものすごく 汚れて いるけど\lどこか 遠くから やって来たのかい?"
	.string "$"

MauvilleCity_BikeShop_Text_GuessYouDontNeedBike:
	.string "カゼノ『そうかい?\nじゃあ わたしの 自転車は\l必要 なさそうだね"
	.string "$"

MauvilleCity_BikeShop_Text_GiveBike:
	.string "カゼノ『フムフム……\pなんと ミシロタウンから はるばると!?\nすごい 遠く じゃないか?\pわたしの 自転車が あれば\n心地よい 風を 感じながら\p楽に いろんな ところへ 行けるのに!\pよーし!\n君に 自転車を あげよう!"
	.string "$"

MauvilleCity_BikeShop_Text_ExplainModes:
	.string "カゼノ『この 自転車は すごいぞ!\p乗っている間に Lボタンを 押すと\n通常・マッハ・ダートの 3つの モードを\p順番に 切り替えられるんだ!\pマッハモードは 全身で 風を 感じたい ときに!\nダートモードは テクニックを 楽しみたい ときに!\p交換に 来る 必要は もうないから\n好きな モードで 走り回ってくれ!"
	.string "$"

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

MauvilleCity_BikeShop_Text_HandbooksAreInBack:
	.string "僕は ここで 働き ながら\n自転車の 勉強を してるんだ\p自転車の 乗り方で\n何か 分からないことが あったら\p奥の部屋に 解説書が あるから\nそれを 読んでみると いいよ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_BikeShop_Text_MachHandbookWhichPage:
	.string "マッハモードの\n解説書が 置いてある!\pどの ページを 読もうかな?"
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
	.string "マッハモードは スピードが 速くて\n急に 止まることは できません\pだから 角を 曲がるときには\nちょっとした コツが 必要です!\p曲がりたい 角の 少し 手前で\n十字ボタンから 手を 離して\lスピードを 落として 曲がりましょう!\p……別の ページを 読みますか?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_BikeShop_Text_SandySlopes:
	.string "ホウエン地方には ところどころに\n小さな 砂の坂が あります!\pそこは 砂が 崩れやすい ために\n普通は 登ることが できませんが\pマッハモードに していれば\n登ることが できるのです!\p……別の ページを 読みますか?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MauvilleCity_BikeShop_Text_AcroHandbookWhichPage:
	.string "ダートモードの\n解説書が 置いてある!\pどの ページを 読もうかな?"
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
	.string "ダートモードに しているとき\n十字ボタンと Bボタンを\l同時に 押すと ジャンプします!\p横へ 押せば 横に ジャンプ!\p後ろへ 押せば ジャンプしながら\n方向を 変えることが できます!\p……別の ページを 読みますか?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"
