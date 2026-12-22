FurfrouTrim_EventScript_Groomer::
	lock
	faceplayer
	msgbox FurfrouTrim_Text_Ask, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, FurfrouTrim_EventScript_Cancel
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, FurfrouTrim_EventScript_NoMoney
	msgbox FurfrouTrim_Text_ChooseMon, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, FurfrouTrim_EventScript_Cancel
	specialvar VAR_RESULT, Special_FurfrouTrimCheckMon
	goto_if_eq VAR_RESULT, FALSE, FurfrouTrim_EventScript_NotFurfrou
	special BufferMonNickname
	msgbox FurfrouTrim_Text_ChooseTrim, MSGBOX_DEFAULT
	multichoicegrid 0, 0, MULTI_FURFROU_TRIM, 2, FALSE
	goto_if_eq VAR_RESULT, 10, FurfrouTrim_EventScript_Cancel
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, FurfrouTrim_EventScript_Cancel
	copyvar VAR_0x8005, VAR_RESULT
	specialvar VAR_RESULT, Special_FurfrouTrimIsSame
	goto_if_eq VAR_RESULT, TRUE, FurfrouTrim_EventScript_SameTrim
	removemoney 500
	special Special_FurfrouTrimApply
	playse SE_M_HEAL_BELL
	msgbox FurfrouTrim_Text_Done, MSGBOX_DEFAULT
	release
	end

FurfrouTrim_EventScript_Cancel::
	msgbox FurfrouTrim_Text_Cancel, MSGBOX_DEFAULT
	release
	end

FurfrouTrim_EventScript_NoMoney::
	msgbox FurfrouTrim_Text_NoMoney, MSGBOX_DEFAULT
	release
	end

FurfrouTrim_EventScript_NotFurfrou::
	msgbox FurfrouTrim_Text_NotFurfrou, MSGBOX_DEFAULT
	release
	end

FurfrouTrim_EventScript_SameTrim::
	msgbox FurfrouTrim_Text_SameTrim, MSGBOX_DEFAULT
	release
	end

FurfrouTrim_Text_Ask:
	.string "{JPN}こんにちは わたしは\nトリミアンの カットが 専門なの\p500円で 素敵に\nカットして あげるけど どう？$"

FurfrouTrim_Text_ChooseMon:
	.string "{JPN}どの トリミアンを\nカットする？$"

FurfrouTrim_Text_ChooseTrim:
	.string "{JPN}{STR_VAR_1}を\nどんな カットに する？$"

FurfrouTrim_Text_Done:
	.string "{JPN}チョキチョキ チョキチョキ…\pはい できたわ\n{STR_VAR_1} 素敵に なったわね！$"

FurfrouTrim_Text_Cancel:
	.string "{JPN}そう また いつでも\n来てね$"

FurfrouTrim_Text_NoMoney:
	.string "{JPN}あら お金が\n足りないみたいね$"

FurfrouTrim_Text_NotFurfrou:
	.string "{JPN}あら その子は\nトリミアンじゃ ないわね$"

FurfrouTrim_Text_SameTrim:
	.string "{JPN}その子は もう\nその カットに なってるわよ$"
