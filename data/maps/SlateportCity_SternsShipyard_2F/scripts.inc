SlateportCity_SternsShipyard_2F_MapScripts::
	.byte 0

SlateportCity_SternsShipyard_2F_EventScript_Scientist1::
	msgbox SlateportCity_SternsShipyard_2F_Text_ShipDesignMoreLikeBuilding, MSGBOX_NPC
	end

SlateportCity_SternsShipyard_2F_EventScript_Scientist2::
	msgbox SlateportCity_SternsShipyard_2F_Text_FloatsBecauseBuoyancy, MSGBOX_NPC
	end

SlateportCity_SternsShipyard_2F_Text_ShipDesignMoreLikeBuilding:
	.string "大きな 船を 作る というのは\n乗り物を 作る というよりも\l建物を 作るのに 似ているんだよ"
	.string ""
	.string "$"

SlateportCity_SternsShipyard_2F_Text_FloatsBecauseBuoyancy:
	.string "重たい 鉄で できている 船が\n海に 浮くなんて 不思議 だろう?\pあれは 「浮力」 という 原理を\n応用 しているんだ"
	.string ""
	.string ""
	.string "$"
