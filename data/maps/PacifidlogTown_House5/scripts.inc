PacifidlogTown_House5_MapScripts::
	.byte 0

PacifidlogTown_House5_EventScript_MirageIslandWatcher::
	lock
	faceplayer
	msgbox PacifidlogTown_House5_Text_MirageIslandComesAndGoes, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House5_EventScript_Gentleman::
	msgbox PacifidlogTown_House5_Text_MirageIslandAppearDependingOnWeather, MSGBOX_NPC
	end

PacifidlogTown_House5_Text_MirageIslandComesAndGoes:
	.string "マボロシじまは 消えたり 現れたり するのじゃ$"

PacifidlogTown_House5_Text_MirageIslandAppearDependingOnWeather:
	.string "マボロシじま……\nおそらく 蜃気楼の 関係で\l見えたり 見えなかったり するんだろう\pいや ひょっとしたら 本当に\n現れたり 消えたり しているのか……?$"

