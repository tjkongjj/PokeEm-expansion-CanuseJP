Debug_FlagsAndVarNotSetBattleConfigMessage::
	lockall
	message Debug_FlagsAndVarNotSetBattleConfigMessage_Text
	waitmessage
	waitbuttonpress
	releaseall
	end

Debug_FlagsAndVarNotSetBattleConfigMessage_Text:
	.string "機能が 使えません!\n"
	.string "使えるフラグと変数を\l設定してください:\l"
	.string "コンフィグ バトル!$"
