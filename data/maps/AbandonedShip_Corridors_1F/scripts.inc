AbandonedShip_Corridors_1F_MapScripts::
	.byte 0

AbandonedShip_Corridors_1F_EventScript_Youngster::
	msgbox AbandonedShip_Corridors_1F_Text_IsntItFunHere, MSGBOX_NPC
	end

AbandonedShip_Corridors_1F_EventScript_Charlie::
	trainerbattle_single TRAINER_CHARLIE, AbandonedShip_Corridors_1F_Text_CharlieIntro, AbandonedShip_Corridors_1F_Text_CharlieDefeat
	msgbox AbandonedShip_Corridors_1F_Text_CharliePostBattle, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Corridors_1F_Text_CharlieIntro:
	.string "船の 中でも\n浮き輪 持っていたら おかしい?$"

AbandonedShip_Corridors_1F_Text_CharlieDefeat:
	.string "うわぁ 強ーい!$"

AbandonedShip_Corridors_1F_Text_CharliePostBattle:
	.string "浮き輪を 持ったままだと\nモンスターボール 投げにくいよ$"

AbandonedShip_Corridors_1F_Text_IsntItFunHere:
	.string "ここって 面白いね!\nいるだけで ワクワク してくるよ!$"
