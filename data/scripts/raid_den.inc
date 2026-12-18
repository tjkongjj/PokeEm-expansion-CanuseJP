Common_EventScript_RaidDen::
	lock
	goto_if_unset FLAG_BADGE04_GET, Common_EventScript_RaidDenEnd
	specialvar VAR_RESULT, CheckRaidDenClosedToday
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_RaidDenClosed
	special OpenRaidIntroScreen
	goto_if_ne VAR_RESULT, 1, Common_EventScript_RaidDenEnd
	special PrepareRaidBattle
	special BattleSetup_StartRaidBattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_RaidDenCaught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Common_EventScript_RaidDenWon
	special ClearRaidBattleState
	release
	end

Common_EventScript_RaidDenClosed::
	msgbox Common_Text_RaidDenClosed, MSGBOX_DEFAULT
	release
	end

Common_EventScript_RaidDenEnd::
	release
	end

Common_EventScript_RaidDenCaught::
	setvar VAR_0x8004, 1
	special PrepareRaidResult
	special OpenRaidResultScreen
	release
	end

Common_EventScript_RaidDenWon::
	setvar VAR_0x8004, 0
	special PrepareRaidResult
	special OpenRaidResultScreen
	release
	end

Common_Text_RaidDenClosed:
	.string "{JPN}巣は しずかに なっている…\n"
	.string "{JPN}また あした ちょうせん してみよう$"
