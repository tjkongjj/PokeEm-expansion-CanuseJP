VictoryRoad_B2F_MapScripts::
	.byte 0

VictoryRoad_B2F_EventScript_Vito::
	trainerbattle_single TRAINER_VITO, VictoryRoad_B2F_Text_VitoIntro, VictoryRoad_B2F_Text_VitoDefeat
	msgbox VictoryRoad_B2F_Text_VitoPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Owen::
	trainerbattle_single TRAINER_OWEN, VictoryRoad_B2F_Text_OwenIntro, VictoryRoad_B2F_Text_OwenDefeat
	msgbox VictoryRoad_B2F_Text_OwenPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Caroline::
	trainerbattle_single TRAINER_CAROLINE, VictoryRoad_B2F_Text_CarolineIntro, VictoryRoad_B2F_Text_CarolineDefeat
	msgbox VictoryRoad_B2F_Text_CarolinePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Julie::
	trainerbattle_single TRAINER_JULIE, VictoryRoad_B2F_Text_JulieIntro, VictoryRoad_B2F_Text_JulieDefeat
	msgbox VictoryRoad_B2F_Text_JuliePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Felix::
	trainerbattle_single TRAINER_FELIX, VictoryRoad_B2F_Text_FelixIntro, VictoryRoad_B2F_Text_FelixDefeat
	msgbox VictoryRoad_B2F_Text_FelixPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Dianne::
	trainerbattle_single TRAINER_DIANNE, VictoryRoad_B2F_Text_DianneIntro, VictoryRoad_B2F_Text_DianneDefeat
	msgbox VictoryRoad_B2F_Text_DiannePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_Text_VitoIntro:
	.string "家族 全員で\nポケモンの 修行を してたんだ!\l誰にも 負けないぜ!$"

VictoryRoad_B2F_Text_VitoDefeat:
	.string "おれの 家族 より 強い!?\nそんなことって あるのか!?$"

VictoryRoad_B2F_Text_VitoPostBattle:
	.string "家族の 誰よりも 強かった おれ……\n今まで 誰にも 負けなかった おれ……\pだけど 自信 無くしちゃったよ\n家に 帰ろうかなあ$"

VictoryRoad_B2F_Text_OwenIntro:
	.string "強い 子供が いるって ウワサだ!\nそれって 君の ことかい?$"

VictoryRoad_B2F_Text_OwenDefeat:
	.string "たしかに 強い!$"

VictoryRoad_B2F_Text_OwenPostBattle:
	.string "おれが 聞いた ウワサだと\nその 強い 子供 ってのは\lトウカ 出身 らしいな!$"

VictoryRoad_B2F_Text_CarolineIntro:
	.string "そろそろ へばって 来たかな?$"

VictoryRoad_B2F_Text_CarolineDefeat:
	.string "全然 へばってないわ!$"

VictoryRoad_B2F_Text_CarolinePostBattle:
	.string "この チャンピオンロードも\nポケモンリーグも 長丁場!\l体力には 注意 してね!$"

VictoryRoad_B2F_Text_JulieIntro:
	.string "ジムバッジを たくさん 持ってるからって\n油断 しないでよ\l上には 上が いるんだから!$"

VictoryRoad_B2F_Text_JulieDefeat:
	.string "あなたの ほうが 上ね!$"

VictoryRoad_B2F_Text_JuliePostBattle:
	.string "自分の 集めた ジムバッジを 見て\n今までの トレーナーを 思い出すのよ$"

VictoryRoad_B2F_Text_FelixIntro:
	.string "ここまで 来て\n緊張 して お腹が 痛いんです!$"

VictoryRoad_B2F_Text_FelixDefeat:
	.string "ああ\n……痛い$"

VictoryRoad_B2F_Text_FelixPostBattle:
	.string "もうすぐ ポケモンリーグと 思うと\n緊張 して 緊張 して!\l見た目 ごまかすのが 精一杯 です$"

VictoryRoad_B2F_Text_DianneIntro:
	.string "エリート 中の エリートが 集まる\nこの 洞窟は どうかしら?$"

VictoryRoad_B2F_Text_DianneDefeat:
	.string "全然 動じて いないわ……!$"

VictoryRoad_B2F_Text_DiannePostBattle:
	.string "あなた 度胸が あるのね\n気に入ったわ 頑張って!$"
