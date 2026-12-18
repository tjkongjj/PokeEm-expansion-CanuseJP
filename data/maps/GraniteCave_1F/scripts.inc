GraniteCave_1F_MapScripts::
	.byte 0

GraniteCave_1F_EventScript_Hiker::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_FLASH, GraniteCave_1F_EventScript_ReceivedFlash
	msgbox GraniteCave_1F_Text_GetsDarkAheadHereYouGo, MSGBOX_DEFAULT
	giveitem ITEM_HM_FLASH
	setflag FLAG_RECEIVED_HM_FLASH
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_ReceivedFlash::
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_Text_GetsDarkAheadHereYouGo:
	.string "おい おまえ\nこの先は 暗いから\l探検 するのも 大変 だぞ!\pさっきの 男……\nダイゴって 言ったっけか?\pあいつは フラッシュが 使えたから\n大丈夫 だろうが……\pうむ! 山男は 出会った\n相手に 優しく するのが モットー!\lこれを 譲ってやると するか!$"

GraniteCave_1F_Text_ExplainFlash:
	.string "秘伝 フラッシュを\nポケモンに 覚えさせて 使うとだな\p真っ暗な 洞窟も\n明るく 照らせるんだぞ!\pまあ 使うには ムロ ポケモンジムの\nジムバッジが 必要 だがな$"

GraniteCave_1F_EventScript_RaidDen::
	setvar VAR_0x8004, 4
	goto Common_EventScript_RaidDen
