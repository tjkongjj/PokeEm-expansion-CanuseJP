LilycoveCity_House1_MapScripts::
	.byte 0

LilycoveCity_House1_EventScript_ExpertM::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_MEOWSTICITE, LilycoveCity_House1_EventScript_ExpertMNormal
	msgbox LilycoveCity_House1_Text_GiveMeowsticite, MSGBOX_DEFAULT
	giveitem ITEM_MEOWSTICITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_MEOWSTICITE
	release
	end

LilycoveCity_House1_EventScript_ExpertMNormal::
	msgbox LilycoveCity_House1_Text_PokemonPartnersNotTools, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House1_EventScript_Kecleon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KECLEON, CRY_MODE_NORMAL
	msgbox LilycoveCity_House1_Text_Kecleon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

LilycoveCity_House1_Text_PokemonPartnersNotTools:
	.string "ポケモンは 人間の パートナーであって\n決して 人間の 道具 じゃないよ\pそこを 勘違い しておる\n人間も たまに いるんだよ……$"

LilycoveCity_House1_Text_Kecleon:
	.string "カクレオン『るろろ……?$"


LilycoveCity_House1_Text_GiveMeowsticite:
	.string "{JPN}君は ポケモンを 大切に\nしておるようじゃな\pニャオニクスナイトを\n預けよう$"
