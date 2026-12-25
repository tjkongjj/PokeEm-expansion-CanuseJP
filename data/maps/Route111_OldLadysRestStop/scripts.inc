Route111_OldLadysRestStop_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route111_OldLadysRestStop_OnTransition
	.byte 0

Route111_OldLadysRestStop_OnTransition:
	setflag FLAG_LANDMARK_OLD_LADY_REST_SHOP
	end

Route111_OldLadysRestStop_EventScript_OldLady::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_LYCANIUM_Z, Route111_OldLadysRestStop_EventScript_RestNormal
	setvar VAR_0x8004, SPECIES_LYCANROC_MIDDAY
	specialvar VAR_RESULT, DoesPlayerPartyContainSpecies
	goto_if_eq VAR_RESULT, TRUE, Route111_OldLadysRestStop_EventScript_GiveLycaniumZ
	setvar VAR_0x8004, SPECIES_LYCANROC_MIDNIGHT
	specialvar VAR_RESULT, DoesPlayerPartyContainSpecies
	goto_if_eq VAR_RESULT, TRUE, Route111_OldLadysRestStop_EventScript_GiveLycaniumZ
	setvar VAR_0x8004, SPECIES_LYCANROC_DUSK
	specialvar VAR_RESULT, DoesPlayerPartyContainSpecies
	goto_if_eq VAR_RESULT, TRUE, Route111_OldLadysRestStop_EventScript_GiveLycaniumZ

Route111_OldLadysRestStop_EventScript_RestNormal::
	msgbox Route111_OldLadysRestStop_Text_RestUpHere, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route111_OldLadysRestStop_EventScript_Rest
	goto_if_eq VAR_RESULT, NO, Route111_OldLadysRestStop_EventScript_DeclineRest
	end

Route111_OldLadysRestStop_EventScript_Rest::
	msgbox Route111_OldLadysRestStop_Text_TakeYourTimeRestUp, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox Route111_OldLadysRestStop_Text_StillTiredTakeAnotherRest, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route111_OldLadysRestStop_EventScript_Rest
	goto_if_eq VAR_RESULT, NO, Route111_OldLadysRestStop_EventScript_DeclineRest
	end

Route111_OldLadysRestStop_EventScript_DeclineRest::
	msgbox Route111_OldLadysRestStop_Text_DontNeedToBeShy, MSGBOX_DEFAULT
	goto_if_set FLAG_RECEIVED_LYCANIUM_Z, Route111_OldLadysRestStop_EventScript_DeclineRestEnd
	msgbox Route111_OldLadysRestStop_Text_LycanrocHint, MSGBOX_DEFAULT
Route111_OldLadysRestStop_EventScript_DeclineRestEnd::
	release
	end

Route111_OldLadysRestStop_Text_RestUpHere:
	.string "あらあら あなたの ポケモン\n"
	.string "疲れてるんじゃ ないかえ?\p"
	.string "良かったら 休んで おいき!\n"
	.string "そうだ それがいい! そうしなさい!$"

Route111_OldLadysRestStop_Text_TakeYourTimeRestUp:
	.string "そうそう\n"
	.string "ここで ゆっくり して おいき!$"

Route111_OldLadysRestStop_Text_StillTiredTakeAnotherRest:
	.string "あらあら\n"
	.string "まだ 疲れてるんじゃ ないかえ?\p"
	.string "もう一度 休んで おいき!\n"
	.string "そうだ それがいい! そうしなさい!$"

Route111_OldLadysRestStop_Text_DontNeedToBeShy:
	.string "そうかね……\n本当に 大丈夫 かえ?\l遠慮 しなくたって いいんだよ$"

Route111_OldLadysRestStop_EventScript_GiveLycaniumZ::
	msgbox Route111_OldLadysRestStop_Text_GiveLycaniumZ, MSGBOX_DEFAULT
	giveitem ITEM_LYCANIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_LYCANIUM_Z
	release
	end

Route111_OldLadysRestStop_Text_GiveLycaniumZ:
	.string "{JPN}あらあら ルガルガンかね\n元気そうで なによりだよ\pキミに これを 授けよう\nルガルガンZ だよ$"

Route111_OldLadysRestStop_Text_LycanrocHint:
	.string "{JPN}そうだ ルガルガンを\n連れて きたら\p特別な 持ち物を\nあげるからね$"
