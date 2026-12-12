FortreeCity_House5_MapScripts::
	.byte 0

FortreeCity_House5_EventScript_PokefanF::
	msgbox FortreeCity_House5_Text_TreeHousesAreGreat, MSGBOX_NPC
	end

FortreeCity_House5_EventScript_Man::
	msgbox FortreeCity_House5_Text_AdaptedToNature, MSGBOX_NPC
	end

FortreeCity_House5_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox FortreeCity_House5_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

FortreeCity_House5_Text_TreeHousesAreGreat:
	.string "ヒワマキの ツリーハウスって 最高!\nポケモンと 一緒に 暮らすなら\l一番の 町だと 思っているわ!$"

FortreeCity_House5_Text_AdaptedToNature:
	.string "ポケモンも 人も\n自然に 合わせて 暮らしてきたからな\p今さら 自分らの 都合に\n自然を 合わせなくて いいんだよ$"

FortreeCity_House5_Text_Zigzagoon:
	.string "ジグザグマ『ぶふう!!$"

