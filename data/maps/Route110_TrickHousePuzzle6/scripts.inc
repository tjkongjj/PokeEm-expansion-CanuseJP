Route110_TrickHousePuzzle6_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route110_TrickHousePuzzle6_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, Route110_TrickHousePuzzle6_OnWarp
	.byte 0

Route110_TrickHousePuzzle6_OnTransition:
	special RotatingGate_InitPuzzle
	end

Route110_TrickHousePuzzle6_OnWarp:
	map_script_2 VAR_TEMP_0, VAR_TEMP_0, Route110_TrickHousePuzzle6_EventScript_InitPuzzle
	.2byte 0

@ NOTE: This rotating gate puzzle makes use of VAR_TEMP_0 - VAR_TEMP_5
Route110_TrickHousePuzzle6_EventScript_InitPuzzle::
	special RotatingGate_InitPuzzleAndGraphics
	end

Route110_TrickHousePuzzle6_EventScript_Scroll::
	lockall
	goto_if_eq VAR_TRICK_HOUSE_PUZZLE_6_STATE, 0, Route110_TrickHousePuzzle6_EventScript_FoundScroll
	goto Route110_TrickHousePuzzle_EventScript_ReadScrollAgain
	end

Route110_TrickHousePuzzle6_EventScript_FoundScroll::
	setvar VAR_TRICK_HOUSE_PUZZLE_6_STATE, 1
	goto Route110_TrickHousePuzzle_EventScript_FoundScroll
	end

Route110_TrickHousePuzzle6_EventScript_Sophia::
	trainerbattle_single TRAINER_SOPHIA, Route110_TrickHousePuzzle6_Text_SophiaIntro, Route110_TrickHousePuzzle6_Text_SophiaDefeat
	msgbox Route110_TrickHousePuzzle6_Text_SophiaPostBattle, MSGBOX_AUTOCLOSE
	end

Route110_TrickHousePuzzle6_EventScript_Benny::
	trainerbattle_single TRAINER_BENNY, Route110_TrickHousePuzzle6_Text_BennyIntro, Route110_TrickHousePuzzle6_Text_BennyDefeat
	msgbox Route110_TrickHousePuzzle6_Text_BennyPostBattle, MSGBOX_AUTOCLOSE
	end

Route110_TrickHousePuzzle6_EventScript_Sebastian::
	trainerbattle_single TRAINER_SEBASTIAN, Route110_TrickHousePuzzle6_Text_SebastianIntro, Route110_TrickHousePuzzle6_Text_SebastianDefeat
	msgbox Route110_TrickHousePuzzle6_Text_SebastianPostBattle, MSGBOX_AUTOCLOSE
	end

Route110_TrickHousePuzzle6_Text_WroteSecretCodeLockOpened:
	.string "{PLAYER}は 合言葉を\n扉に 書き付けた!\p「カラクリ大王 さま いのち」\p…… …… ……\p鍵の 外れる 音がした!$"

Route110_TrickHousePuzzle6_Text_SophiaIntro:
	.string "さいきん へんな 屋しきが あるって\n聞いたから しらべに 来たのよ!$"

Route110_TrickHousePuzzle6_Text_SophiaDefeat:
	.string "強い トレーナーを 発見!$"

Route110_TrickHousePuzzle6_Text_SophiaPostBattle:
	.string "屋しきを しらべてたら おもしろくて\n何回も チャレンジ してるのよ!$"

Route110_TrickHousePuzzle6_Text_BennyIntro:
	.string "おいらの 鳥ポケモンで\n壁を 飛び越えて 行っちゃうか……?$"

Route110_TrickHousePuzzle6_Text_BennyDefeat:
	.string "わわっ しまった!$"

Route110_TrickHousePuzzle6_Text_BennyPostBattle:
	.string "てへへ… ズルしようと したから\n負けちゃったの かな……$"

Route110_TrickHousePuzzle6_Text_SebastianIntro:
	.string "回転 する とびらで\n目が 回ってきた……$"

Route110_TrickHousePuzzle6_Text_SebastianDefeat:
	.string "くーるくる くーるくる\nおれは もう ダメだ……$"

Route110_TrickHousePuzzle6_Text_SebastianPostBattle:
	.string "キミは 全然 平気 みたいだね\nそれとも ポーカーフェイス なの?$"

