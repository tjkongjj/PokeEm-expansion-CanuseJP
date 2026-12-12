Route110_TrickHousePuzzle8_MapScripts::
	.byte 0

Route110_TrickHousePuzzle8_EventScript_Scroll::
	lockall
	goto_if_eq VAR_TRICK_HOUSE_PUZZLE_8_STATE, 0, Route110_TrickHousePuzzle8_EventScript_FoundScroll
	goto Route110_TrickHousePuzzle_EventScript_ReadScrollAgain
	end

Route110_TrickHousePuzzle8_EventScript_FoundScroll::
	setvar VAR_TRICK_HOUSE_PUZZLE_8_STATE, 1
	goto Route110_TrickHousePuzzle_EventScript_FoundScroll
	end

Route110_TrickHousePuzzle8_EventScript_Vincent::
	trainerbattle_single TRAINER_VINCENT, Route110_TrickHousePuzzle8_Text_VincentIntro, Route110_TrickHousePuzzle8_Text_VincentDefeat
	msgbox Route110_TrickHousePuzzle8_Text_VincentPostBattle, MSGBOX_AUTOCLOSE
	end

Route110_TrickHousePuzzle8_EventScript_Keira::
	trainerbattle_single TRAINER_KEIRA, Route110_TrickHousePuzzle8_Text_KeiraIntro, Route110_TrickHousePuzzle8_Text_KeiraDefeat
	msgbox Route110_TrickHousePuzzle8_Text_KeiraPostBattle, MSGBOX_AUTOCLOSE
	end

Route110_TrickHousePuzzle8_EventScript_Leroy::
	trainerbattle_single TRAINER_LEROY, Route110_TrickHousePuzzle8_Text_LeroyIntro, Route110_TrickHousePuzzle8_Text_LeroyDefeat
	msgbox Route110_TrickHousePuzzle8_Text_LeroyPostBattle, MSGBOX_AUTOCLOSE
	end

Route110_TrickHousePuzzle8_Text_WroteSecretCodeLockOpened::
	.string "{PLAYER}は 合言葉を\n扉に 書き付けた!\p「カラクリ大王 さま あいしてる」\p…… …… ……\p鍵の 外れる 音がした!$"

Route110_TrickHousePuzzle8_Text_VincentIntro:
	.string "ここまで 来られる トレーナーは\nそうは いないよな!$"

Route110_TrickHousePuzzle8_Text_VincentDefeat:
	.string "つまり キミも\nすごいって ことだよな…$"

Route110_TrickHousePuzzle8_Text_VincentPostBattle:
	.string "えっ ポケモンリーグの チャンピオンに\n勝ったって? す すごい……!$"

Route110_TrickHousePuzzle8_Text_KeiraIntro:
	.string "わたしと 勝負 できるなんて\nあなた 幸せよ!$"

Route110_TrickHousePuzzle8_Text_KeiraDefeat:
	.string "そんな わたしが\n負けるなんて……!$"

Route110_TrickHousePuzzle8_Text_KeiraPostBattle:
	.string "わたしに 勝つなんて 奇跡よ!\n自慢 できる ことだわ!$"

Route110_TrickHousePuzzle8_Text_LeroyIntro:
	.string "あなたも カラクリ屋敷に\n挑戦 し続けて いるんですね!$"

Route110_TrickHousePuzzle8_Text_LeroyDefeat:
	.string "なるほど……\n素晴らしい センスですね!$"

Route110_TrickHousePuzzle8_Text_LeroyPostBattle:
	.string "あなた みたいな 人が 来てくれて\nカラクリ大王も 満足 でしょうね!$"

