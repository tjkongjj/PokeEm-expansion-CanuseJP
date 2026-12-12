Route119_House_MapScripts::
	.byte 0

Route119_House_EventScript_Woman::
	msgbox Route119_House_Text_RumorAboutCaveOfOrigin, MSGBOX_NPC
	end

Route119_House_EventScript_Wingull::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox Route119_House_Text_Wingull, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Route119_House_Text_RumorAboutCaveOfOrigin:
	.string "どこかに めざめのほこら と呼ばれる\n洞窟が あるんですって!\pポケモンの 魂が 蘇る ところ\nという 噂 だけど\lそんなこと 本当に あるのかしら?"
	.string ""
	.string ""
	.string ""
	.string "$"

Route119_House_Text_Wingull:
	.string "キャモメ『ぴひょ?$"
