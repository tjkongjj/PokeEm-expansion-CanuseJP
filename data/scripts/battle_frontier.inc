BattleFrontier_ShowCaughtBannedSpecies::
	goto_if_eq VAR_0x8005, 0, BattleFrontier_ShowCaughtBannedSpeciesEnd
	msgbox BattleFrontier_DoYouWantToSeeTheListOfCaughtBannedSpecies, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BattleFrontier_ShowCaughtBannedSpeciesEnd
	callnative ShowBattleFrontierCaughtBannedSpecies
	waitstate
BattleFrontier_ShowCaughtBannedSpeciesEnd:
	return


BattleFrontier_DoYouWantToSeeTheListOfCaughtBannedSpecies:
	.string "連れていけない ポケモンの\n"
	.string "一覧を 見ますか？$"

BattleFrontier_EventScript_RuleStaffBannedSpecies::
	lock
	faceplayer
	special Special_GetFrontierAllowBannedSpecies
	goto_if_eq VAR_RESULT, TRUE, BattleFrontier_EventScript_RuleStaffAllowed
	msgbox BattleFrontier_Text_RuleStaffCurrentlyBanned, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BattleFrontier_EventScript_RuleStaffKeep
	special Special_SetFrontierAllowBannedSpecies
	msgbox BattleFrontier_Text_RuleStaffAllowedDone, MSGBOX_DEFAULT
	release
	end

BattleFrontier_EventScript_RuleStaffAllowed::
	msgbox BattleFrontier_Text_RuleStaffCurrentlyAllowed, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BattleFrontier_EventScript_RuleStaffKeep
	special Special_ClearFrontierAllowBannedSpecies
	msgbox BattleFrontier_Text_RuleStaffBannedDone, MSGBOX_DEFAULT
	release
	end

BattleFrontier_EventScript_RuleStaffKeep::
	msgbox BattleFrontier_Text_RuleStaffKeep, MSGBOX_DEFAULT
	release
	end

BattleFrontier_Text_RuleStaffCurrentlyBanned:
	.string "ルール案内です。\n"
	.string "きんしポケモンは 現在 参加できません。\p"
	.string "参加できるように\n"
	.string "変えますか？$"

BattleFrontier_Text_RuleStaffCurrentlyAllowed:
	.string "ルール案内です。\n"
	.string "きんしポケモンは 現在 参加できます。\p"
	.string "参加できないように\n"
	.string "変えますか？$"

BattleFrontier_Text_RuleStaffAllowedDone:
	.string "きんしポケモンの 参加を\n"
	.string "認める 設定に しました。$"

BattleFrontier_Text_RuleStaffBannedDone:
	.string "きんしポケモンの 参加を\n"
	.string "認めない 設定に しました。$"

BattleFrontier_Text_RuleStaffKeep:
	.string "設定は そのままに\n"
	.string "しておきます。$"
