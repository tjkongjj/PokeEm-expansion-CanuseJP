VictoryRoad_B1F_MapScripts::
	.byte 0

VictoryRoad_B1F_EventScript_Samuel::
	trainerbattle_single TRAINER_SAMUEL, VictoryRoad_B1F_Text_SamuelIntro, VictoryRoad_B1F_Text_SamuelDefeat
	msgbox VictoryRoad_B1F_Text_SamuelPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Shannon::
	trainerbattle_single TRAINER_SHANNON, VictoryRoad_B1F_Text_ShannonIntro, VictoryRoad_B1F_Text_ShannonDefeat
	msgbox VictoryRoad_B1F_Text_ShannonPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Michelle::
	trainerbattle_single TRAINER_MICHELLE, VictoryRoad_B1F_Text_MichelleIntro, VictoryRoad_B1F_Text_MichelleDefeat
	msgbox VictoryRoad_B1F_Text_MichellePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Mitchell::
	trainerbattle_single TRAINER_MITCHELL, VictoryRoad_B1F_Text_MitchellIntro, VictoryRoad_B1F_Text_MitchellDefeat
	msgbox VictoryRoad_B1F_Text_MitchellPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Halle::
	trainerbattle_single TRAINER_HALLE, VictoryRoad_B1F_Text_HalleIntro, VictoryRoad_B1F_Text_HalleDefeat
	msgbox VictoryRoad_B1F_Text_HallePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_Text_SamuelIntro:
	.string "ポケモンリーグに 近づいていると 思うと\nなんだか ドキドキ してきたよ……$"

VictoryRoad_B1F_Text_SamuelDefeat:
	.string "何も できなかった……$"

VictoryRoad_B1F_Text_SamuelPostBattle:
	.string "ポケモンリーグが 遠のいたよ……\nなんだか がっかり するな……$"

VictoryRoad_B1F_Text_ShannonIntro:
	.string "ポケモンリーグで 勝ち抜くには\nポケモンへの 信頼が 必要 なの$"

VictoryRoad_B1F_Text_ShannonDefeat:
	.string "信頼 関係 バッチリね!$"

VictoryRoad_B1F_Text_ShannonPostBattle:
	.string "いつも 一緒に いることで\nポケモンと トレーナーとの 間に\l信頼 関係が できるの$"

VictoryRoad_B1F_Text_MichelleIntro:
	.string "ここは ゴール じゃないの\nポケモンリーグへの 通過点 よ!$"

VictoryRoad_B1F_Text_MichelleDefeat:
	.string "その 調子!$"

VictoryRoad_B1F_Text_MichellePostBattle:
	.string "あなたなら 大丈夫よ きっと!\nポケモンも やる気 満々 だしね!$"

VictoryRoad_B1F_Text_MitchellIntro:
	.string "わたしの ポケモンは 素晴らしいですよ!$"

VictoryRoad_B1F_Text_MitchellDefeat:
	.string "あなた みたいな 方\n初めて です$"

VictoryRoad_B1F_Text_MitchellPostBattle:
	.string "あなたと あなたの ポケモンが\n一緒に いるだけで\lすごい パワーを 感じます$"

VictoryRoad_B1F_Text_HalleIntro:
	.string "オーケイ そんなに 構えないで!\nリラックス して 行きましょ!$"

VictoryRoad_B1F_Text_HalleDefeat:
	.string "ワンダフル!$"

VictoryRoad_B1F_Text_HallePostBattle:
	.string "チャンピオンロード だって\n今までの 道のりと 変わらないわ\l残りも エンジョイしてね$"
