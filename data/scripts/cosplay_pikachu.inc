Cosplay_EventScript_Stylist::
	lock
	faceplayer
	@ Verdanturf stylist only: Cosplay Pikachu claims are handed out here.
	@ Entering a Verdanturf contest earns one claim, and each Verdanturf
	@ (Beginner) win earns one more (counts kept in game stats, checked by
	@ Special_CosplayCanClaim). The stylists in the other lobbies only do
	@ costume changes (see Cosplay_EventScript_StylistOtherVenue below).
	specialvar VAR_RESULT, Special_CosplayCanClaim
	goto_if_eq VAR_RESULT, TRUE, Cosplay_EventScript_ClaimOffer
	goto Cosplay_EventScript_AskCostume
	end

@ Stylist in every lobby except Verdanturf: costume changes only. Claims
@ are handed out by the Verdanturf stylist, so when the player has an
@ unclaimed Cosplay Pikachu waiting, point them to Verdanturf first and
@ then fall through to the usual costume prompt.
Cosplay_EventScript_StylistOtherVenue::
	lock
	faceplayer
	specialvar VAR_RESULT, Special_CosplayCanClaim
	goto_if_eq VAR_RESULT, TRUE, Cosplay_EventScript_ClaimGuidance
	goto Cosplay_EventScript_AskCostume
	end

Cosplay_EventScript_ClaimGuidance::
	msgbox Cosplay_Text_ClaimAtVerdanturf, MSGBOX_DEFAULT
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

@ One-time intro event: right after the player's first Verdanturf contest,
@ the stylist walks up and offers the first Cosplay Pikachu herself, so the
@ player does not have to know they should talk to her. Triggered by the
@ coord event at (5, 5) in the Verdanturf lobby while VAR_COSPLAY_INTRO_STATE
@ is 1 (armed by the stage script when the first claim becomes available).
@ Declining (or having no room) keeps the claim itself; only the approach is
@ one-time, and the normal talk-to-the-stylist claim above stays available.
Cosplay_EventScript_IntroApproach::
	lockall
	setvar VAR_COSPLAY_INTRO_STATE, 0
	clearflag FLAG_COSPLAY_INTRO_PENDING
	applymovement LOCALID_PLAYER, Cosplay_Movement_PlayerStepBackForStylist
	applymovement LOCALID_VERDANTURF_CONTEST_STYLIST, Cosplay_Movement_StylistApproach
	waitmovement 0
	msgbox Cosplay_Text_IntroGreeting, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Cosplay_EventScript_IntroDeclined
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_PIKACHU_COSPLAY
	givemon SPECIES_PIKACHU_COSPLAY, 15, gender = MON_FEMALE
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, Cosplay_EventScript_IntroReceivedParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Cosplay_EventScript_IntroReceivedPC
	msgbox Cosplay_Text_ClaimNoRoom, MSGBOX_DEFAULT
	goto Cosplay_EventScript_IntroReturn
	end

Cosplay_EventScript_IntroReceivedParty::
	incrementgamestat GAME_STAT_COSPLAY_CLAIMS
	call Cosplay_EventScript_ClaimFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Cosplay_EventScript_IntroReceivedDone
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto Cosplay_EventScript_IntroReceivedDone
	end

Cosplay_EventScript_IntroReceivedPC::
	incrementgamestat GAME_STAT_COSPLAY_CLAIMS
	call Cosplay_EventScript_ClaimFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Cosplay_EventScript_IntroTransferred
	call Common_EventScript_NameReceivedBoxMon
Cosplay_EventScript_IntroTransferred::
	call Common_EventScript_TransferredToPC
	goto Cosplay_EventScript_IntroReceivedDone
	end

Cosplay_EventScript_IntroReceivedDone::
	msgbox Cosplay_Text_IntroClosing, MSGBOX_DEFAULT
	goto Cosplay_EventScript_IntroReturn
	end

Cosplay_EventScript_IntroDeclined::
	msgbox Cosplay_Text_IntroDeclined, MSGBOX_DEFAULT
	goto Cosplay_EventScript_IntroReturn
	end

Cosplay_EventScript_IntroReturn::
	closemessage
	applymovement LOCALID_VERDANTURF_CONTEST_STYLIST, Cosplay_Movement_StylistReturn
	waitmovement 0
	releaseall
	end

Cosplay_Movement_PlayerStepBackForStylist:
	walk_up
	walk_in_place_faster_right
	step_end

Cosplay_Movement_StylistApproach:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Cosplay_Movement_StylistReturn:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_down
	step_end

Cosplay_Text_ClaimOffer:
	.string "{JPN}あら コンテストの 記念の\nお着替えピカチュウが 届いてるわ\p受け取って いく？$"

Cosplay_Text_ClaimAtVerdanturf:
	.string "{JPN}あら お着替えピカチュウが\n届いてるみたいね\p受け取りは シダケの 会場よ\nシダケの スタイリストに 声を かけてね$"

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

Cosplay_Text_IntroGreeting:
	.string "{JPN}あら コンテスト\nお疲れさま!\p初めての 出場 記念に\nお着替えピカチュウを 預かってるの\p受け取って いく？$"

Cosplay_Text_IntroDeclined:
	.string "{JPN}そう なら 気が 向いたら\n声を かけてね\pわたしは 向こうに いるから\nいつでも 渡せるわ$"

Cosplay_Text_IntroClosing:
	.string "{JPN}その子の 衣装チェンジも\nわたしに おまかせね\pビギナーランクで 優勝するたび\n新しい子を 預かるから\p受け取りは いつでも\nわたしに 声を かけてね$"
