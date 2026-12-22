MtPyre_1F_MapScripts::
	.byte 0

MtPyre_1F_EventScript_CleanseTagWoman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_MIMIKIUM_Z, MtPyre_1F_EventScript_CleanseTagNormal
	setvar VAR_0x8004, SPECIES_MIMIKYU
	specialvar VAR_RESULT, DoesPlayerPartyContainSpecies
	goto_if_eq VAR_RESULT, TRUE, MtPyre_1F_EventScript_GiveMimikiumZ

MtPyre_1F_EventScript_CleanseTagNormal::
	goto_if_set FLAG_RECEIVED_CLEANSE_TAG, MtPyre_1F_EventScript_ReceivedCleanseTag
	msgbox MtPyre_1F_Text_TakeThisForYourOwnGood, MSGBOX_DEFAULT
	giveitem ITEM_CLEANSE_TAG
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_CLEANSE_TAG
	release
	end

MtPyre_1F_EventScript_ReceivedCleanseTag::
	msgbox MtPyre_1F_Text_ExplainCleanseTag, MSGBOX_DEFAULT
	release
	end

MtPyre_1F_EventScript_PokefanF::
	msgbox MtPyre_1F_Text_ComeToPayRespects, MSGBOX_NPC
	end

MtPyre_1F_EventScript_Man::
	msgbox MtPyre_1F_Text_RestingPlaceOfZigzagoon, MSGBOX_NPC
	end

MtPyre_1F_Text_TakeThisForYourOwnGood:
	.string "この おくりびやま には\n色んな ものが 彷徨っておる……\p何が 起きるか 分からん\n念のため これを 持っていきなされ"
	.string ""
	.string ""
	.string "$"

MtPyre_1F_Text_ExplainCleanseTag:
	.string "きよめのおふだ をな\nポケモンに 持たせて おく\pすると 野生の ポケモンが\nあんまり 飛び出して 来なくなるぞよ"
	.string ""
	.string "$"

MtPyre_1F_Text_ComeToPayRespects:
	.string "あなたも お墓 参りに 来たの?\n随分と ポケモン 想い なのね"
	.string ""
	.string "$"

MtPyre_1F_Text_RestingPlaceOfZigzagoon:
	.string "ここには 僕が 大切に していた\nジグザグマが 安らかに 眠ってる……"
	.string "$"

MtPyre_1F_EventScript_GiveMimikiumZ::
	msgbox MtPyre_1F_Text_GiveMimikiumZ, MSGBOX_DEFAULT
	giveitem ITEM_MIMIKIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_MIMIKIUM_Z
	release
	end

MtPyre_1F_Text_GiveMimikiumZ:
	.string "{JPN}おや ミミッキュを\n連れて おるのか\pキミに これを 授けよう\nミミッキュZ じゃ$"
