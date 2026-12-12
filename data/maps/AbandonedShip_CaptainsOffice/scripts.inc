AbandonedShip_CaptainsOffice_MapScripts::
	.byte 0

AbandonedShip_CaptainsOffice_EventScript_CaptSternAide::
	lock
	faceplayer
	goto_if_set FLAG_EXCHANGED_SCANNER, AbandonedShip_CaptainsOffice_EventScript_ThisIsSSCactus
	checkitem ITEM_SCANNER
	goto_if_eq VAR_RESULT, TRUE, AbandonedShip_CaptainsOffice_EventScript_CanYouDeliverScanner
	goto_if_set FLAG_ITEM_ABANDONED_SHIP_HIDDEN_FLOOR_ROOM_2_SCANNER, AbandonedShip_CaptainsOffice_EventScript_ThisIsSSCactus
	msgbox AbandonedShip_CaptainsOffice_Text_NoSuccessFindingScanner, MSGBOX_DEFAULT
	release
	end

AbandonedShip_CaptainsOffice_EventScript_CanYouDeliverScanner::
	msgbox AbandonedShip_CaptainsOffice_Text_OhCanYouDeliverScanner, MSGBOX_DEFAULT
	release
	end

AbandonedShip_CaptainsOffice_EventScript_ThisIsSSCactus::
	msgbox AbandonedShip_CaptainsOffice_Text_ThisIsSSCactus, MSGBOX_DEFAULT
	release
	end

AbandonedShip_CaptainsOffice_Text_NoSuccessFindingScanner:
	.string "クスノキ 艦長に 頼まれてね\nこの船の 調査を しているんだ\pついでに たんちきを 探してきて\n欲しいって 言われたんだけど\l見当たらないなあ……$"

AbandonedShip_CaptainsOffice_Text_OhCanYouDeliverScanner:
	.string "あ! たんちき じゃないか!\p……良かったら それ\nクスノキ 艦長に\l渡してきて くれないかなあ\pもう少し この船 調べたいんだ$"

AbandonedShip_CaptainsOffice_Text_ThisIsSSCactus:
	.string "この 船は カクタス号と 言ってね\nちょいと 昔の 船 らしいんだ$"

