MtPyre_5F_MapScripts::
	.byte 0

@ Seems like the scripts for the 4F and 5F were swapped

MtPyre_4F_EventScript_Tasha::
	trainerbattle_single TRAINER_TASHA, MtPyre_4F_Text_TashaIntro, MtPyre_4F_Text_TashaDefeat
	msgbox MtPyre_4F_Text_TashaPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_4F_Text_TashaIntro:
	.string "怖いものが 好きで……\n好きで 好きで たまらない……\pあたし ここに いると\n怖くて 震えるの……"
	.string ""
	.string ""
	.string "$"

MtPyre_4F_Text_TashaDefeat:
	.string "負けるのは 嫌い……$"

MtPyre_4F_Text_TashaPostBattle:
	.string "怖いもの 見たさで\nここから 離れられないの……\pねえ……\nあなたも 一緒に いない……?"
	.string ""
	.string ""
	.string "$"
