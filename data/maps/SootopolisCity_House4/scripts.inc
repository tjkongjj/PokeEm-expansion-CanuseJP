SootopolisCity_House4_MapScripts::
	.byte 0

SootopolisCity_House4_EventScript_Man::
	msgbox SootopolisCity_House4_Text_AncientTreasuresWaitingInSea, MSGBOX_NPC
	end

SootopolisCity_House4_EventScript_Woman::
	msgbox SootopolisCity_House4_Text_StrollUnderwaterWithPokemon, MSGBOX_NPC
	end

SootopolisCity_House4_EventScript_Azumarill::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_AZUMARILL, CRY_MODE_NORMAL
	msgbox SootopolisCity_House4_Text_Azumarill, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SootopolisCity_House4_Text_AncientTreasuresWaitingInSea:
	.string "いいことを 教えてやろう\pこの 辺りの 海の 底には\n古代の 遺跡が あるそうだ!\pひょっとしたら 昔の お宝が\nざくざく 見つかるかも しれないぜ!$"

SootopolisCity_House4_Text_StrollUnderwaterWithPokemon:
	.string "宝物 かぁ……\pあると いいけど\nそうでなくても ポケモンと 一緒に\l海底を お散歩 なんて す・て・き!$"

SootopolisCity_House4_Text_Azumarill:
	.string "マリルリ『まるりー$"
