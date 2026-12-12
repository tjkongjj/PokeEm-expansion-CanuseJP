SlateportCity_OceanicMuseum_1F_MapScripts::
	.byte 0

SlateportCity_OceanicMuseum_1F_EventScript_EntranceAttendant::
	msgbox SlateportCity_OceanicMuseum_1F_Text_PleaseEnjoyYourself, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_PayEntranceFeeLeft::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto SlateportCity_OceanicMuseum_1F_EventScript_PayEntranceFee
	end

SlateportCity_OceanicMuseum_1F_EventScript_PayEntranceFeeRight::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	goto SlateportCity_OceanicMuseum_1F_EventScript_PayEntranceFee
	end

SlateportCity_OceanicMuseum_1F_EventScript_PayEntranceFee::
	showmoneybox 0, 0
	msgbox SlateportCity_OceanicMuseum_1F_Text_WouldYouLikeToEnter, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SlateportCity_OceanicMuseum_1F_EventScript_CheckMoneyForFee
	closemessage
	hidemoneybox
	applymovement LOCALID_PLAYER, SlateportCity_OceanicMuseum_1F_Movement_PushPlayerBackFromCounter
	waitmovement 0
	releaseall
	end

SlateportCity_OceanicMuseum_1F_EventScript_CheckMoneyForFee::
	checkmoney 50
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_OceanicMuseum_1F_EventScript_NotEnoughMoney
	playse SE_SHOP
	removemoney 50
	updatemoneybox
	msgbox SlateportCity_OceanicMuseum_1F_Text_PleaseEnjoyYourself, MSGBOX_DEFAULT
	setvar VAR_SLATEPORT_MUSEUM_1F_STATE, 1
	hidemoneybox
	releaseall
	end

SlateportCity_OceanicMuseum_1F_EventScript_NotEnoughMoney::
	goto_if_unset FLAG_DELIVERED_DEVON_GOODS, SlateportCity_OceanicMuseum_1F_EventScript_AllowEntranceAnyway
	msgbox SlateportCity_OceanicMuseum_1F_Text_NotEnoughMoney, MSGBOX_DEFAULT
	closemessage
	hidemoneybox
	applymovement LOCALID_PLAYER, SlateportCity_OceanicMuseum_1F_Movement_PushPlayerBackFromCounter
	waitmovement 0
	releaseall
	end

SlateportCity_OceanicMuseum_1F_EventScript_AllowEntranceAnyway::
	msgbox SlateportCity_OceanicMuseum_1F_Text_CatchUpWithYourGroup, MSGBOX_DEFAULT
	setvar VAR_SLATEPORT_MUSEUM_1F_STATE, 1
	hidemoneybox
	releaseall
	end

SlateportCity_OceanicMuseum_1F_Movement_PushPlayerBackFromCounter:
	walk_down
	step_end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumGrunt1::
	msgbox SlateportCity_OceanicMuseum_1F_Text_AquaExistForGoodOfAll, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumGrunt2::
	msgbox SlateportCity_OceanicMuseum_1F_Text_OurBossIsntHere, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumGrunt3::
	msgbox SlateportCity_OceanicMuseum_1F_Text_WouldStuffHereMakeMeRich, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumGrunt4::
	msgbox SlateportCity_OceanicMuseum_1F_Text_CanLearnForNefariousDeeds, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumGrunt5::
	msgbox SlateportCity_OceanicMuseum_1F_Text_RustboroBungled, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumGrunt6::
	msgbox SlateportCity_OceanicMuseum_1F_Text_DidntHaveMoney, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_WhirlpoolExperiment::
	msgbox SlateportCity_OceanicMuseum_1F_Text_WhirlpoolExperiment, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_WaterfallExperiment::
	msgbox SlateportCity_OceanicMuseum_1F_Text_WaterfallExperiment, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_OceanSoilDisplay::
	msgbox SlateportCity_OceanicMuseum_1F_Text_OceanSoilDisplay, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_BeachSandDisplay::
	msgbox SlateportCity_OceanicMuseum_1F_Text_BeachSandDisplay, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_OceanicMinifact1::
	msgbox SlateportCity_OceanicMuseum_1F_Text_OceanicMinifact1, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_OceanicMinifact2::
	msgbox SlateportCity_OceanicMuseum_1F_Text_OceanicMinifact2, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_OceanicMinifact3::
	msgbox SlateportCity_OceanicMuseum_1F_Text_OceanicMinifact3, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_FossilDisplay::
	msgbox SlateportCity_OceanicMuseum_1F_Text_FossilDisplay, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_DepthMeasuringMachine::
	msgbox SlateportCity_OceanicMuseum_1F_Text_DepthMeasuringMachine, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumPatron1::
	msgbox SlateportCity_OceanicMuseum_1F_Text_LearnAboutSeaForBattling, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumPatron2::
	msgbox SlateportCity_OceanicMuseum_1F_Text_SternIsRoleModel, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumPatron3::
	msgbox SlateportCity_OceanicMuseum_1F_Text_MustBePokemonWeDontKnow, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumPatron4::
	msgbox SlateportCity_OceanicMuseum_1F_Text_WantSeaPokemon, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGrunt::
	lock
	faceplayer
	delay 8
	playse SE_PIN
	applymovement LOCALID_OCEANIC_MUSEUM_FAMILIAR_GRUNT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_OCEANIC_MUSEUM_FAMILIAR_GRUNT, Common_Movement_Delay48
	waitmovement 0
	msgbox SlateportCity_OceanicMuseum_1F_Text_RememberMeTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_TM_THIEF
	goto_if_eq VAR_RESULT, 0, SlateportCity_OceanicMuseum_1F_EventScript_NoRoomForThief
	setflag FLAG_RECEIVED_TM_THIEF
	msgbox SlateportCity_OceanicMuseum_1F_Text_HopeINeverSeeYouAgain, MSGBOX_DEFAULT
	closemessage
	goto_if_eq VAR_FACING, DIR_NORTH, SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExitNorth
	goto_if_eq VAR_FACING, DIR_SOUTH, SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExitSouth
	goto_if_eq VAR_FACING, DIR_WEST, SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExitWestEast
	goto_if_eq VAR_FACING, DIR_EAST, SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExitWestEast
	end

SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExitNorth::
	applymovement LOCALID_PLAYER, SlateportCity_OceanicMuseum_1F_Movement_PlayerWatchGruntExitNorth
	applymovement LOCALID_OCEANIC_MUSEUM_FAMILIAR_GRUNT, SlateportCity_OceanicMuseum_1F_Movement_FamiliarGruntExitNorth
	waitmovement 0
	goto SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExited
	end

SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExitSouth::
	applymovement LOCALID_OCEANIC_MUSEUM_FAMILIAR_GRUNT, SlateportCity_OceanicMuseum_1F_Movement_FamiliarGruntExit
	waitmovement 0
	goto SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExited
	end

SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExitWestEast::
	applymovement LOCALID_PLAYER, SlateportCity_OceanicMuseum_1F_Movement_PlayerWatchGruntExitWestEast
	applymovement LOCALID_OCEANIC_MUSEUM_FAMILIAR_GRUNT, SlateportCity_OceanicMuseum_1F_Movement_FamiliarGruntExit
	waitmovement 0
	goto SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExited
	end

SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExited::
	setflag FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_FAMILIAR_AQUA_GRUNT
	playse SE_EXIT
	removeobject LOCALID_OCEANIC_MUSEUM_FAMILIAR_GRUNT
	release
	end

SlateportCity_OceanicMuseum_1F_EventScript_NoRoomForThief::
	msgbox SlateportCity_OceanicMuseum_1F_Text_YouHaveToTakeThis, MSGBOX_DEFAULT
	release
	end

SlateportCity_OceanicMuseum_1F_Movement_PlayerWatchGruntExitNorth:
	delay_16
	delay_8
	delay_4
	walk_in_place_faster_down
	step_end

SlateportCity_OceanicMuseum_1F_Movement_PlayerWatchGruntExitWestEast:
	delay_16
	walk_in_place_faster_down
	step_end

SlateportCity_OceanicMuseum_1F_Movement_FamiliarGruntExit:
	face_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	delay_8
	step_end

SlateportCity_OceanicMuseum_1F_Movement_FamiliarGruntExitNorth:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	delay_8
	step_end

SlateportCity_OceanicMuseum_1F_Text_WouldYouLikeToEnter:
	.string "海の 科学 博物館へ\nようこそ いらっしゃいませ!\p入場料 50円に なります\n見学 して いきますか?"
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_PleaseEnjoyYourself:
	.string "ごゆっくり どうぞ!$"

SlateportCity_OceanicMuseum_1F_Text_NotEnoughMoney:
	.string "……あら お金が 足りませんわ$"

SlateportCity_OceanicMuseum_1F_Text_CatchUpWithYourGroup:
	.string "……あら さっきの 団体さん?\nあなただけ 遅れちゃって 仕方ないわね\l早く 通っちゃって!"
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_AquaExistForGoodOfAll:
	.string "みんなの ために\n我々 アクア団は いるのよ!"
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_OurBossIsntHere:
	.string "現地集合 で\nここに 集まったのは いいけど……\p肝心の リーダーが まだ 来ないんだ"
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_WouldStuffHereMakeMeRich:
	.string "ここに 置いてある もの\nかっぱらうと 儲かるかな?"
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_CanLearnForNefariousDeeds:
	.string "この 知識を 活かして\n悪いこと してやるか……"
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_RustboroBungled:
	.string "仲間が カナズミで ドジらなければ\nここに 来なくて 済んだのによ!"
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_DidntHaveMoney:
	.string "さっき 50円が なくて\n受付で 凄い 時間 かかったよ……"
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_LearnAboutSeaForBattling:
	.string "海のこと 勉強 して\nポケモン勝負に 役立てたいの"
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_SternIsRoleModel:
	.string "わたくしッ\n海を 見ると 興奮 するのですッ!\pそんな わたくしに とって\nクスノキ館長は\l憧れの 人 ナンバー1 なのですッ!"
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_MustBePokemonWeDontKnow:
	.string "海は 果てしなく 広く\nどこまでも 深い……\pきっと 我々が 知らない ポケモンも\nいっぱい いるのだろうね"
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_WantSeaPokemon:
	.string "あたし 海の ポケモンが ほしいの\pだって ひんやりと してて\nだきしめたら 気持ちよさそう だもの"
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_RememberMeTakeThis:
	.string "ひえー!!\n何で おまえ ここに いるんだよ!?\pおれ? おれは カナシダ トンネルで\nおまえに コテンパンに された\lアクア団 だよ\pこれを やるから 許してくれよ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_HopeINeverSeeYouAgain:
	.string "その 技マシン\nおれより おまえのほうが 似合うぜ!\pじゃあな わはははー!"
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_YouHaveToTakeThis:
	.string "頼むから\n何とかして 受け取ってくれよ!"
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_WhirlpoolExperiment:
	.string "ガラスの 中で 青い 水が\nくるくると 回って いる!\p「これは 風の 力で 人工的に\n うずしおを 起こす 実験 です」"
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_WaterfallExperiment:
	.string "ガラスの 中で 赤い ボールが\n浮かんだり 沈んだり している!\p「これは ボールの 浮力を 利用した\n 滝登りの 原理の 実験 です」"
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_OceanSoilDisplay:
	.string "海の 底の 土の 見本だ!\p「海底には 長い 年月を かけて\n 生物の 死骸が 降り積もり\l 地層が 形 づくられて いきます」\p「これらを 分析 することで\n 遠い 昔の ことが 分かるのです」"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_BeachSandDisplay:
	.string "海辺の 砂の 見本だ!\p「山から 川を 伝って 来た 石は\n 水の 中で 転がる うちに\l 砕かれたり 削られたり していきます」\p「それらが 小さな 粒に なって\n 海辺の 砂が できて いくのです」"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_OceanicMinifact1:
	.string "「海の 豆知識 その1\n なぜ 海の 水は 青いの?」\p「光には いくつもの 色が あって\n ほとんどの 光は 水に 入ると\l その 色が なくなって いきます」\p「けれど 青い 光 だけは\n そのままの 色で 残る ため\l 海は 青く 見えるのです」"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_OceanicMinifact2:
	.string "「海の 豆知識 その2\n なぜ 海の 水は しょっぱいの?」\p「海水 には 岩から 滲み出た\p 塩の 元に なる\n ナトリウムイオン と 塩素イオン\l という 物質が 多く 含まれ\l だから 舐めると しょっぱいのです」"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_OceanicMinifact3:
	.string "「海の 豆知識 その3\n 海と 陸は どちらが 広いの?」\p「だいたい 海が 70パーセントで\n 陸が 30パーセント くらいです\p 陸地に 比べて 海は\n その 2倍 以上も あるのです」"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_FossilDisplay:
	.string "デコボコに 波打った 化石が ある!\p「海の 底に 溜まった 土には\n 海水が 流れる 影響で\l 波の ような 模様が できます」\p「それが そのまま 化石に なったものを\n リップルマークと 呼んでいます」"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_1F_Text_DepthMeasuringMachine:
	.string "丸い ドームの 中で 何だか\nよく 分からない 機械が 回ってる!\p何かの 深さを 調べるのかな?"
	.string ""
	.string "$"
