PetalburgCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

PetalburgCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_PETALBURG_CITY
	call Common_EventScript_UpdateBrineyLocation
	end

PetalburgCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_PETALBURG_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

PetalburgCity_PokemonCenter_1F_EventScript_FatMan::
	msgbox PetalburgCity_PokemonCenter_1F_Text_PCStorageSystem, MSGBOX_NPC
	end

PetalburgCity_PokemonCenter_1F_EventScript_Youngster::
	msgbox PetalburgCity_PokemonCenter_1F_Text_OranBerryRegainedHP, MSGBOX_NPC
	end

PetalburgCity_PokemonCenter_1F_EventScript_Woman::
	lock
	faceplayer
	msgbox PetalburgCity_PokemonCenter_1F_Text_ManyTypesOfPokemon, MSGBOX_DEFAULT
	specialvar VAR_RESULT, IsStarterInParty
	goto_if_eq VAR_RESULT, TRUE, PetalburgCity_PokemonCenter_1F_EventScript_SayStarterTypeInfo
	release
	end

PetalburgCity_PokemonCenter_1F_EventScript_SayStarterTypeInfo::
	call_if_eq VAR_STARTER_MON, 0, PetalburgCity_PokemonCenter_1F_EventScript_SayTreeckoType
	call_if_eq VAR_STARTER_MON, 1, PetalburgCity_PokemonCenter_1F_EventScript_SayTorchicType
	call_if_eq VAR_STARTER_MON, 2, PetalburgCity_PokemonCenter_1F_EventScript_SayMudkipType
	release
	end

PetalburgCity_PokemonCenter_1F_EventScript_SayTreeckoType::
	msgbox PetalburgCity_PokemonCenter_1F_Text_TreeckoIsGrassType, MSGBOX_DEFAULT
	return

PetalburgCity_PokemonCenter_1F_EventScript_SayTorchicType::
	msgbox PetalburgCity_PokemonCenter_1F_Text_TorchicIsFireType, MSGBOX_DEFAULT
	return

PetalburgCity_PokemonCenter_1F_EventScript_SayMudkipType::
	msgbox PetalburgCity_PokemonCenter_1F_Text_MudkipIsWaterType, MSGBOX_DEFAULT
	return

PetalburgCity_PokemonCenter_1F_Text_PCStorageSystem:
	.string "パソコンで 使える\nポケモン 預かり システム……\p作った やつは\nすげー 科学に 詳しいんだろうな!$"

PetalburgCity_PokemonCenter_1F_Text_OranBerryRegainedHP:
	.string "ポケモンに オレンのみ を 食べさせたら\n体力が かいふく したんだぜ!$"

PetalburgCity_PokemonCenter_1F_Text_ManyTypesOfPokemon:
	.string "ポケモンには\n色々 タイプが あるの!\pで タイプには 相性が あるから\nポケモン勝負の 時\l有利 だったり 不利 だったりするの$"

PetalburgCity_PokemonCenter_1F_Text_TreeckoIsGrassType:
	.string "例えば あなたの キモリは\nくさタイプ でしょ\pみずタイプや じめんタイプに 強くて\nほのおタイプが 苦手 なのよね!$"

PetalburgCity_PokemonCenter_1F_Text_TorchicIsFireType:
	.string "例えば あなたの\nアチャモは ほのおタイプ でしょ\pくさタイプや むしタイプに 強くて\nみずタイプが 苦手 なんだ!$"

PetalburgCity_PokemonCenter_1F_Text_MudkipIsWaterType:
	.string "例えば あなたの\nミズゴロウは みずタイプ だよね\pほのおタイプに 強くて\nくさタイプや でんきタイプが 苦手 ね!$"

