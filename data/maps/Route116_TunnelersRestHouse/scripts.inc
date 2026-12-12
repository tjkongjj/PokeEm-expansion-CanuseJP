Route116_TunnelersRestHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route116_TunnelersRestHouse_OnTransition
	.byte 0

Route116_TunnelersRestHouse_OnTransition:
	setflag FLAG_LANDMARK_TUNNELERS_REST_HOUSE
	end

Route116_TunnelersRestHouse_EventScript_Tunneler1::
	msgbox Route116_TunnelersRestHouse_Text_WeHadToStopBoring, MSGBOX_NPC
	end

Route116_TunnelersRestHouse_EventScript_Tunneler2::
	msgbox Route116_TunnelersRestHouse_Text_ManDiggingHisWayToVerdanturf, MSGBOX_NPC
	end

Route116_TunnelersRestHouse_EventScript_Tunneler3::
	lock
	faceplayer
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, Route116_TunnelersRestHouse_EventScript_TunnelOpened
	msgbox Route116_TunnelersRestHouse_Text_GetToVerdanturfWithoutTunnel, MSGBOX_DEFAULT
	release
	end

Route116_TunnelersRestHouse_EventScript_TunnelOpened::
	msgbox Route116_TunnelersRestHouse_Text_TunnelHasGoneThrough, MSGBOX_DEFAULT
	release
	end

Route116_TunnelersRestHouse_Text_WeHadToStopBoring:
	.string "あの カナシダトンネル……\p初めは たくさんの 人間と\n最新の キカイで 掘り進んでいた\pだが そのまま 掘り進むと\n辺りの ポケモンに\l悪影響を 与える らしくてね\pで 俺ら どうしようもなく\nここで ぼんやりと しているわけさ$"

Route116_TunnelersRestHouse_Text_ManDiggingHisWayToVerdanturf:
	.string "どうしても シダケに 行きたい\n"
	.string "やつが 自分の 力 だけで\l"
	.string "トンネルを 掘っているよ\p"
	.string "人間の 力で 少しずつ 掘れば\n"
	.string "ポケモンを 驚かせなくて 済むし\l"
	.string "周りの 自然にも 悪い 影響を\l"
	.string "与えないで 済むって 言ってな$"	

Route116_TunnelersRestHouse_Text_GetToVerdanturfWithoutTunnel:
	.string "トンネルを 使わずに ここから\n"
	.string "シダケに 行くなら 海を 渡り\l"
	.string "ムロから カイナ そして\l"
	.string "キンセツを 通って 行くしか ないな!$"

Route116_TunnelersRestHouse_Text_TunnelHasGoneThrough:
	.string "何でも シダケ までの\n"
	.string "トンネルが 通じた らしいぞ!\p"
	.string "願い 続ければ\n"
	.string "いつかは 叶う って ことなんだな!$"

