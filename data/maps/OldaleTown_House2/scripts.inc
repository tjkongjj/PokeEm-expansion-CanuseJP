OldaleTown_House2_MapScripts::
	.byte 0

OldaleTown_House2_EventScript_Woman::
	msgbox OldaleTown_House2_Text_PokemonLevelUp, MSGBOX_NPC
	end

OldaleTown_House2_EventScript_Man::
	msgbox OldaleTown_House2_Text_YoullGoFurtherWithStrongPokemon, MSGBOX_NPC
	end

OldaleTown_House2_Text_PokemonLevelUp:
	.string "ポケモンって 戦うと\nレベルアップして 強くなるのよ!$"

OldaleTown_House2_Text_YoullGoFurtherWithStrongPokemon:
	.string "つれて 歩く ポケモンが 強かったら\n遠くまで 行けるように なるね!$"

