Route111_WinstrateFamilysHouse_MapScripts::
	.byte 0

Route111_WinstrateFamilysHouse_EventScript_Victor::
	lock
	faceplayer
	setvar VAR_0x8008, LOCALID_WINSTRATE_HOUSE_VICTOR
	msgbox Route111_WinstrateFamilysHouse_Text_MySonIsStrongerThanYou, MSGBOX_DEFAULT
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection
	end

Route111_WinstrateFamilysHouse_EventScript_Victoria::
	lock
	faceplayer
	setvar VAR_0x8008, LOCALID_WINSTRATE_HOUSE_VICTORIA
	goto_if_set FLAG_RECEIVED_MACHO_BRACE, Route111_WinstrateFamilysHouse_EventScript_ReceivedMachoBrace
	msgbox Route111_WinstrateFamilysHouse_Text_LikeYouToHaveMachoBrace, MSGBOX_DEFAULT
	giveitem ITEM_MACHO_BRACE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_MACHO_BRACE
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection
	end

Route111_WinstrateFamilysHouse_EventScript_ReceivedMachoBrace::
	msgbox Route111_WinstrateFamilysHouse_Text_PassionateAboutBattles, MSGBOX_DEFAULT
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection
	end

Route111_WinstrateFamilysHouse_EventScript_Vivi::
	lock
	faceplayer
	setvar VAR_0x8008, LOCALID_WINSTRATE_HOUSE_VIVI
	msgbox Route111_WinstrateFamilysHouse_Text_StrongerFamilyMembers, MSGBOX_DEFAULT
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection
	end

Route111_WinstrateFamilysHouse_EventScript_Vicky::
	lock
	faceplayer
	setvar VAR_0x8008, LOCALID_WINSTRATE_HOUSE_VICKY
	goto_if_set FLAG_TEMP_4, Route111_WinstrateFamilysHouse_EventScript_AlreadySpokenTo
	msgbox Route111_WinstrateFamilysHouse_Text_GrandsonStrong, MSGBOX_DEFAULT
	setflag FLAG_TEMP_4
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection
	end

Route111_WinstrateFamilysHouse_EventScript_AlreadySpokenTo::
	msgbox Route111_WinstrateFamilysHouse_Text_GrandsonStrongShort, MSGBOX_DEFAULT
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection
	end

Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection::
	closemessage
	applymovement VAR_0x8008, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

Route111_WinstrateFamilysHouse_Text_MySonIsStrongerThanYou:
	.string "君ほど ポケモンを 上手に\n"
	.string "使いこなす トレーナーは 初めてだ!\p"
	.string "だが 君よりも\n"
	.string "わたしの 息子の 方が 強いぞ!\p"
	.string "なんたって ポケモン リーグへ\n"
	.string "挑戦に 行った ぐらい だからな!$"

Route111_WinstrateFamilysHouse_Text_LikeYouToHaveMachoBrace:
	.string "この きょうせいギプスを 使って\n"
	.string "わたしたち 家族は\l"
	.string "ポケモンを 鍛えて います!\p"
	.string "わたしたち 家族 全員に 勝った\n"
	.string "あなたには 必要ない かもしれませんが\l"
	.string "ぜひ 受け取って くださいな!$"

Route111_WinstrateFamilysHouse_Text_PassionateAboutBattles:
	.string "わたしたちは ポケモンでの 勝負に\n"
	.string "情熱を 注いで います!$"

Route111_WinstrateFamilysHouse_Text_StrongerFamilyMembers:
	.string "パパより ママが 強くて\p"
	.string "ママより あたしが 強くて\p"
	.string "あたしより おばあちゃんが 強くて\p"
	.string "でも おばあちゃんより 強かったのが\n"
	.string "あたしの あにき なの!$"

Route111_WinstrateFamilysHouse_Text_GrandsonStrong:
	.string "あんたが いくら 強くても\nわしの 孫に 会ったら\l勝てなくて 泣き出すこと じゃろう……\pわしら 家族が 知ってる トレーナーの\n誰よりも 強かった からのう!\p孫の やつも 今ごろは\nポケモンリーグの チャンピオンに\l挑戦 しているの じゃろうか?\pそれとも わしの 孫 じゃから\nもう チャンピオン かもな…… ウヒヒ!$"

Route111_WinstrateFamilysHouse_Text_GrandsonStrongShort:
	.string "孫の やつも 今ごろは\nポケモンリーグの チャンピオンに\l挑戦 しているの じゃろうか?\pそれとも わしの 孫 じゃから\nもう チャンピオン かもな…… ウヒヒ!$"
