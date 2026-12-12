PacifidlogTown_House4_MapScripts::
	.byte 0

PacifidlogTown_House4_EventScript_LittleGirl::
	msgbox PacifidlogTown_House4_Text_SkyPokemon, MSGBOX_NPC
	end

PacifidlogTown_House4_EventScript_Woman::
	msgbox PacifidlogTown_House4_Text_PeopleSawHighFlyingPokemon, MSGBOX_NPC
	end

PacifidlogTown_House4_EventScript_Boy::
	lock
	faceplayer
	msgbox PacifidlogTown_House4_Text_WhereDidYouComeFrom, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PacifidlogTown_House4_EventScript_Yes
	goto_if_eq VAR_RESULT, NO, PacifidlogTown_House4_EventScript_No
	end

PacifidlogTown_House4_EventScript_Yes::
	msgbox PacifidlogTown_House4_Text_YesTown, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House4_EventScript_No::
	msgbox PacifidlogTown_House4_Text_YouHaveToComeFromSomewhere, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House4_Text_PeopleSawHighFlyingPokemon:
	.string "ホウエンの 空高くを 飛んでいく\nポケモンを 見た! って 人が いるけど\pずっと 飛び回って いるのかしら?\nどこかで 休んだり しそうだけど$"

PacifidlogTown_House4_Text_SkyPokemon:
	.string "お空の ポケモン!\nお空の ポケモン!$"

PacifidlogTown_House4_Text_WhereDidYouComeFrom:
	.string "きみ どこから 来たの?$"

PacifidlogTown_House4_Text_YesTown:
	.string "はい……?\nハイ… タウン……?\p知らないなぁ そんな 町$"

PacifidlogTown_House4_Text_YouHaveToComeFromSomewhere:
	.string "いいえ って そんな……\nどこからも 来てない はずが ないでしょ\pま まさか きみ……\n海の 底で 生まれた とか……?$"

