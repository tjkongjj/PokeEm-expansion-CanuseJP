DewfordTown_House2_MapScripts::
	.byte 0

DewfordTown_House2_EventScript_Man::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_SILK_SCARF, DewfordTown_House2_EventScript_ExplainSilkScarf
	msgbox DewfordTown_House2_Text_WantYouToHaveSilkScarf, MSGBOX_DEFAULT
	giveitem ITEM_SILK_SCARF
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_House2_EventScript_NoRoomForScarf
	setflag FLAG_RECEIVED_SILK_SCARF
	release
	end

DewfordTown_House2_EventScript_NoRoomForScarf::
	msgbox DewfordTown_House2_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

DewfordTown_House2_EventScript_ExplainSilkScarf::
	msgbox DewfordTown_House2_Text_ExplainSilkScarf, MSGBOX_DEFAULT
	release
	end

DewfordTown_House2_EventScript_Boy::
	msgbox DewfordTown_House2_Text_BrawlySoCool, MSGBOX_NPC
	end

DewfordTown_House2_Text_WantYouToHaveSilkScarf:
	.string "ほら! 流行 最先端の\nこの シルクのスカーフ ステキだろ!\pおっ 目が 輝いてるね!\nオレの センスが 分かるんだな 君は!\p嬉しいね!\nこれは プレゼント するよ!$"

DewfordTown_House2_Text_NoRoom:
	.string "え 持てないの?\n君の 荷物を 全部 売ってでも\l持つべき スカーフだぜ これは!$"

DewfordTown_House2_Text_ExplainSilkScarf:
	.string "シルクのスカーフは ノーマルタイプの\n技の 威力を 上げてくれる!\pほとんどの ポケモンに 似合う\n素敵な スカーフ ってことだぜ!$"

DewfordTown_House2_Text_BrawlySoCool:
	.string "へえ! きみ 海を 越えて\nわざわざ ムロまで 来たの!\pもしかして トウキさんの うわさを 聞いて\n会いに 来たんじゃない?\pトウキさん かっこよくて\nみんなが あこがれるもんな!$"

