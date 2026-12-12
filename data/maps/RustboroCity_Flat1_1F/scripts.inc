RustboroCity_Flat1_1F_MapScripts::
	.byte 0

RustboroCity_Flat1_1F_EventScript_Man::
	msgbox RustboroCity_Flat1_1F_Text_EveryPokemonHasAbility, MSGBOX_NPC
	end

RustboroCity_Flat1_1F_EventScript_Woman::
	msgbox RustboroCity_Flat1_1F_Text_PokemonStrange, MSGBOX_NPC
	end

RustboroCity_Flat1_1F_Text_EveryPokemonHasAbility:
	.string "ポケモンには それぞれ\n特性 と呼ばれる 不思議な 力が\l備わって いるんだよな$"

RustboroCity_Flat1_1F_Text_PokemonStrange:
	.string "本当に ポケモンって\n不思議な 生き物 なのね$"

