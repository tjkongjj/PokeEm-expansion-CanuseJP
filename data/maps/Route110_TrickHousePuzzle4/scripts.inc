Route110_TrickHousePuzzle4_MapScripts::
	.byte 0

Route110_TrickHousePuzzle4_EventScript_Scroll::
	lockall
	goto_if_eq VAR_TRICK_HOUSE_PUZZLE_4_STATE, 0, Route110_TrickHousePuzzle4_EventScript_FoundScroll
	goto Route110_TrickHousePuzzle_EventScript_ReadScrollAgain
	end

Route110_TrickHousePuzzle4_EventScript_FoundScroll::
	setvar VAR_TRICK_HOUSE_PUZZLE_4_STATE, 1
	goto Route110_TrickHousePuzzle_EventScript_FoundScroll
	end

Route110_TrickHousePuzzle4_EventScript_Cora::
	trainerbattle_single TRAINER_CORA, Route110_TrickHousePuzzle4_Text_CoraIntro, Route110_TrickHousePuzzle4_Text_CoraDefeat
	msgbox Route110_TrickHousePuzzle4_Text_CoraPostBattle, MSGBOX_AUTOCLOSE
	end

Route110_TrickHousePuzzle4_EventScript_Yuji::
	trainerbattle_single TRAINER_YUJI, Route110_TrickHousePuzzle4_Text_YujiIntro, Route110_TrickHousePuzzle4_Text_YujiDefeat
	msgbox Route110_TrickHousePuzzle4_Text_YujiPostBattle, MSGBOX_AUTOCLOSE
	end

Route110_TrickHousePuzzle4_EventScript_Paula::
	trainerbattle_single TRAINER_PAULA, Route110_TrickHousePuzzle4_Text_PaulaIntro, Route110_TrickHousePuzzle4_Text_PaulaDefeat
	msgbox Route110_TrickHousePuzzle4_Text_PaulaPostBattle, MSGBOX_AUTOCLOSE
	end

Route110_TrickHousePuzzle4_Text_WroteSecretCodeLockOpened:
	.string "{PLAYER}は 合言葉を\n扉に 書き付けた!\p「カラクリ大王 さま かっこいい」\p…… …… ……\p鍵の 外れる 音がした!$"

Route110_TrickHousePuzzle4_Text_CoraIntro:
	.string "こういうの 考えるのって めんどう!\nわたしは 勝負だけ したいのにー!$"

Route110_TrickHousePuzzle4_Text_CoraDefeat:
	.string "負けちゃった けど やっぱり\n勝負が 一番 楽しい!$"

Route110_TrickHousePuzzle4_Text_CoraPostBattle:
	.string "トレーナーが いそうな ところは\nどこにでも 行きたく なるわよね!$"

Route110_TrickHousePuzzle4_Text_YujiIntro:
	.string "このくらいの 岩は\n指 一本で 楽勝 だぜ!$"

Route110_TrickHousePuzzle4_Text_YujiDefeat:
	.string "岩が 押せても\nパズルが 解けない……$"

Route110_TrickHousePuzzle4_Text_YujiPostBattle:
	.string "力が 強いだけじゃ ダメだね……\nアタマ 使わないと$"

Route110_TrickHousePuzzle4_Text_PaulaIntro:
	.string "カラクリ屋しきも だんだん\nむずかしく なってきたわね!$"

Route110_TrickHousePuzzle4_Text_PaulaDefeat:
	.string "ああっ!$"

Route110_TrickHousePuzzle4_Text_PaulaPostBattle:
	.string "さいごまで 行った\n人って いるのかしらね?$"

