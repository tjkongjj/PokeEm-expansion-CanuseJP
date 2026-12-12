MtPyre_4F_MapScripts::
	.byte 0

@ Seems like the scripts for the 4F and 5F were swapped

MtPyre_5F_EventScript_Atsushi::
	trainerbattle_single TRAINER_ATSUSHI, MtPyre_5F_Text_AtsushiIntro, MtPyre_5F_Text_AtsushiDefeat
	msgbox MtPyre_5F_Text_AtsushiPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_5F_Text_AtsushiIntro:
	.string "お師匠さま……\n今の わたしの 実力\l見ていて ください!"
	.string "$"

MtPyre_5F_Text_AtsushiDefeat:
	.string "お師匠さま……\nすんません……"
	.string "$"

MtPyre_5F_Text_AtsushiPostBattle:
	.string "もっと 強くならないと\nここに 眠る お師匠さまも\l安心 できないよな……"
	.string "$"
