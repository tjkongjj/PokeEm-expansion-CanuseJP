Cosplay_EventScript_Stylist::
	lock
	faceplayer
	@ Cosplay Pikachu claims are handed out here: entering a Verdanturf
	@ contest earns one claim, and each Verdanturf (Beginner) win earns one
	@ more (counts kept in game stats, checked by Special_CosplayCanClaim).
	specialvar VAR_RESULT, Special_CosplayCanClaim
	goto_if_eq VAR_RESULT, TRUE, Cosplay_EventScript_ClaimOffer
	goto Cosplay_EventScript_AskCostume
	end

Cosplay_EventScript_ClaimOffer::
	msgbox Cosplay_Text_ClaimOffer, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Cosplay_EventScript_AskCostume
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_PIKACHU_COSPLAY
	givemon SPECIES_PIKACHU_COSPLAY, 15, gender = MON_FEMALE
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, Cosplay_EventScript_ClaimReceivedParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Cosplay_EventScript_ClaimReceivedPC
	msgbox Cosplay_Text_ClaimNoRoom, MSGBOX_DEFAULT
	goto Cosplay_EventScript_AskCostume
	end

Cosplay_EventScript_ClaimReceivedParty::
	incrementgamestat GAME_STAT_COSPLAY_CLAIMS
	call Cosplay_EventScript_ClaimFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Cosplay_EventScript_AskCostume
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto Cosplay_EventScript_AskCostume
	end

Cosplay_EventScript_ClaimReceivedPC::
	incrementgamestat GAME_STAT_COSPLAY_CLAIMS
	call Cosplay_EventScript_ClaimFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Cosplay_EventScript_ClaimTransferred
	call Common_EventScript_NameReceivedBoxMon
	goto Cosplay_EventScript_ClaimTransferred
	end

Cosplay_EventScript_ClaimTransferred::
	call Common_EventScript_TransferredToPC
	goto Cosplay_EventScript_AskCostume
	end

Cosplay_EventScript_ClaimFanfare::
	bufferspeciesname STR_VAR_1, SPECIES_PIKACHU_COSPLAY
	playfanfare MUS_LEVEL_UP
	message gText_PlayerObtainedTheMon
	waitmessage
	waitfanfare
	return

Cosplay_EventScript_AskCostume::
	msgbox Cosplay_Text_Ask, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Cosplay_EventScript_Cancel
	msgbox Cosplay_Text_ChooseMon, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Cosplay_EventScript_Cancel
	specialvar VAR_RESULT, Special_CosplayCheckMon
	goto_if_eq VAR_RESULT, FALSE, Cosplay_EventScript_NotCosplay
	special BufferMonNickname
	msgbox Cosplay_Text_ChooseCostume, MSGBOX_DEFAULT
	multichoicegrid 0, 0, MULTI_COSPLAY_COSTUME, 2, FALSE
	goto_if_eq VAR_RESULT, 6, Cosplay_EventScript_Cancel
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Cosplay_EventScript_Cancel
	copyvar VAR_0x8005, VAR_RESULT
	specialvar VAR_RESULT, Special_CosplayIsSame
	goto_if_eq VAR_RESULT, TRUE, Cosplay_EventScript_SameCostume
	specialvar VAR_RESULT, Special_CosplayApply
	playse SE_M_HEAL_BELL
	goto_if_eq VAR_RESULT, FALSE, Cosplay_EventScript_MoveNotLearned
	msgbox Cosplay_Text_Done, MSGBOX_DEFAULT
	release
	end

Cosplay_EventScript_Cancel::
	msgbox Cosplay_Text_Cancel, MSGBOX_DEFAULT
	release
	end

Cosplay_EventScript_NotCosplay::
	msgbox Cosplay_Text_NotCosplay, MSGBOX_DEFAULT
	release
	end

Cosplay_EventScript_SameCostume::
	msgbox Cosplay_Text_SameCostume, MSGBOX_DEFAULT
	release
	end

Cosplay_EventScript_MoveNotLearned::
	msgbox Cosplay_Text_MoveNotLearned, MSGBOX_DEFAULT
	release
	end

Cosplay_Text_ClaimOffer:
	.string "{JPN}あら コンテストの 記念の\nお着替えピカチュウが 届いてるわ\p受け取って いく？$"

Cosplay_Text_ClaimNoRoom:
	.string "{JPN}あら 手持ちも ボックスも\nいっぱいで 渡せなかったわ\p空きを 作って また\n声を かけてね$"

Cosplay_Text_Ask:
	.string "{JPN}こんにちは わたしは\nお着替えピカチュウの スタイリストよ\p衣装チェンジは\nおまかせ どうぞ 着せ替える？$"

Cosplay_Text_ChooseMon:
	.string "{JPN}どの ピカチュウを\n着せ替える？$"

Cosplay_Text_ChooseCostume:
	.string "{JPN}{STR_VAR_1}に\nどんな 衣装を 着せる？$"

Cosplay_Text_Done:
	.string "{JPN}はい できたわ\n{STR_VAR_1} とっても 似合ってる！$"

Cosplay_Text_Cancel:
	.string "{JPN}そう また いつでも\n来てね$"

Cosplay_Text_NotCosplay:
	.string "{JPN}あら その子は\nお着替えピカチュウじゃ ないわね$"

Cosplay_Text_SameCostume:
	.string "{JPN}その子は もう\nその 衣装を 着てるわよ$"

Cosplay_Text_MoveNotLearned:
	.string "{JPN}衣装は 着せ替えたけど\n技が いっぱいで 覚えられなかったわ$"
