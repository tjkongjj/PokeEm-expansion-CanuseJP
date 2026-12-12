LavaridgeTown_House_MapScripts::
	.byte 0

LavaridgeTown_House_EventScript_OldMan::
	msgbox LavaridgeTown_House_Text_WifeWarmingEggInHotSprings, MSGBOX_NPC
	end

LavaridgeTown_House_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox LavaridgeTown_House_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

LavaridgeTown_House_Text_WifeWarmingEggInHotSprings:
	.string "温泉で タマゴを 温めている\nばあさんから 聞いたんじゃが……\p育て屋に ポケモンを\n2匹 一緒に 預けたらの\lなんと タマゴが 見つかったそうじゃ!!$"

LavaridgeTown_House_Text_Zigzagoon:
	.string "ジグザグマ『ぷしゅー!$"

