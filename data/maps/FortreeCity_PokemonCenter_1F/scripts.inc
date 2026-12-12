FortreeCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

FortreeCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_FORTREE_CITY
	end

FortreeCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_FORTREE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

FortreeCity_PokemonCenter_1F_EventScript_Gentleman::
	msgbox FortreeCity_PokemonCenter_1F_Text_GoToSafariZone, MSGBOX_NPC
	end

FortreeCity_PokemonCenter_1F_EventScript_Man::
	msgbox FortreeCity_PokemonCenter_1F_Text_RecordCornerIsNeat, MSGBOX_NPC
	end

FortreeCity_PokemonCenter_1F_EventScript_Boy::
	msgbox FortreeCity_PokemonCenter_1F_Text_DoYouKnowAboutPokenav, MSGBOX_NPC
	end

FortreeCity_PokemonCenter_1F_Text_GoToSafariZone:
	.string "君ぃ\nポケモン図鑑 作っておるのか?\pふむぅ 121番 道路の\nサファリゾーンに 行っては どうかな?$"

FortreeCity_PokemonCenter_1F_Text_RecordCornerIsNeat:
	.string "レコードコーナー 使ってるかい?\pレコードって 記録の ことだろ\n記録が いろいろ 混ざるって……\pよく わかんないけど すごいよな!\nワクワク しちゃうよ!$"

FortreeCity_PokemonCenter_1F_Text_DoYouKnowAboutPokenav:
	.string "おっ ポケナビ 持ってるな!\nおれと おんなじ だ\pポケナビの エントリーコール 使うと\nもう一度 勝負 したがってる\lトレーナーが わかったり\lいつでも 話が できるってのが\l優れもの だよな! さすが デボンだぜ!$"

