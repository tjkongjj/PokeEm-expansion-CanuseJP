RustboroCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

RustboroCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_RUSTBORO_CITY
	call Common_EventScript_UpdateBrineyLocation
	end

RustboroCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_RUSTBORO_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

RustboroCity_PokemonCenter_1F_EventScript_Man::
	msgbox RustboroCity_PokemonCenter_1F_Text_PokemonHavePersonalities, MSGBOX_NPC
	end

RustboroCity_PokemonCenter_1F_EventScript_Boy::
	msgbox RustboroCity_PokemonCenter_1F_Text_MaleAndFemalePokemon, MSGBOX_NPC
	end

RustboroCity_PokemonCenter_1F_EventScript_Girl::
	msgbox RustboroCity_PokemonCenter_1F_Text_HMCutNextDoor, MSGBOX_NPC
	end

RustboroCity_PokemonCenter_1F_Text_PokemonHavePersonalities:
	.string "わしの ポケモンは 無邪気 で\n友達の ポケモンは 陽気 なんだよ\pポケモンにも 性格が ある というのは\nなかなか おもしろい もんだねー!$"

RustboroCity_PokemonCenter_1F_Text_MaleAndFemalePokemon:
	.string "にんげんと おなじで\nポケモンにも オスと メスが いるんだけど\lだから 何が ちがうのかは\lさっぱり わかっていない らしいよ$"

RustboroCity_PokemonCenter_1F_Text_HMCutNextDoor:
	.string "となりの 家の おじさんが くれた\nひでんマシンで あたしの ポケモン\lほそい 木を 切ることが できるんだ!$"

