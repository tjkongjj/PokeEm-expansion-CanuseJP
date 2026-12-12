MtPyre_3F_MapScripts::
	.byte 0

MtPyre_3F_EventScript_William::
	trainerbattle_single TRAINER_WILLIAM, MtPyre_3F_Text_WilliamIntro, MtPyre_3F_Text_WilliamDefeat
	msgbox MtPyre_3F_Text_WilliamPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_3F_EventScript_Kayla::
	trainerbattle_single TRAINER_KAYLA, MtPyre_3F_Text_KaylaIntro, MtPyre_3F_Text_KaylaDefeat
	msgbox MtPyre_3F_Text_KaylaPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_3F_EventScript_Gabrielle::
	trainerbattle_single TRAINER_GABRIELLE_1, MtPyre_3F_Text_GabrielleIntro, MtPyre_3F_Text_GabrielleDefeat, MtPyre_3F_EventScript_RegisterGabrielle
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtPyre_3F_EventScript_RematchGabrielle
	msgbox MtPyre_3F_Text_GabriellePostBattle, MSGBOX_DEFAULT
	release
	end

MtPyre_3F_EventScript_RegisterGabrielle::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MtPyre_3F_Text_GabrielleRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_GABRIELLE_1
	release
	end

MtPyre_3F_EventScript_RematchGabrielle::
	trainerbattle_rematch TRAINER_GABRIELLE_1, MtPyre_3F_Text_GabrielleRematchIntro, MtPyre_3F_Text_GabrielleRematchDefeat
	msgbox MtPyre_3F_Text_GabriellePostRematch, MSGBOX_AUTOCLOSE
	end

MtPyre_3F_Text_WilliamIntro:
	.string "霊験 あらたかな 山の 力で\nサイコパワーの アップした わたしに\l子供の おまえが 勝てるかな!?$"

MtPyre_3F_Text_WilliamDefeat:
	.string "アップ アップ……$"

MtPyre_3F_Text_WilliamPostBattle:
	.string "わたしの サイコパワーは 確実に\n強く なっている はずなのに……"
	.string "$"

MtPyre_3F_Text_KaylaIntro:
	.string "おほほほほっ!\pここは あなたの ような 子供が\n来る 場所 では ないのよっ!"
	.string ""
	.string "$"

MtPyre_3F_Text_KaylaDefeat:
	.string "あっさり 負けたわっ……!$"

MtPyre_3F_Text_KaylaPostBattle:
	.string "まだまだ 修行が 足りないのね……\n山頂を 目指すわよ……!\pファイト! わたし!"
	.string ""
	.string ""
	.string ""
	.string "$"

MtPyre_3F_Text_GabrielleIntro:
	.string "あなたは 何故 ここへ……?$"

MtPyre_3F_Text_GabrielleDefeat:
	.string "すごいわ!\nあなたは 素敵な トレーナーさんね"
	.string "$"

MtPyre_3F_Text_GabriellePostBattle:
	.string "今はもう いない ポケモン\n今 一緒に いる ポケモン\pそれに\nこれから 出会う ポケモン……\pすべて 大切な ポケモン なのよ\n覚えて おいて くださいね"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MtPyre_3F_Text_GabrielleRegister:
	.string "あなたの ポケモンが 育ったら\n見てみたいわ……\lさあ ポケナビを 出して"
	.string ""
	.string "$"

MtPyre_3F_Text_GabrielleRematchIntro:
	.string "あら あなたは……\n育てた ポケモン 見せてくれるの?"
	.string ""
	.string "$"

MtPyre_3F_Text_GabrielleRematchDefeat:
	.string "本当に すごいわ!\nあなたは 素敵ね"
	.string "$"

MtPyre_3F_Text_GabriellePostRematch:
	.string "今はもう いない ポケモン\n今 一緒に いる ポケモン\pそれに\nこれから 出会う ポケモン……\pすべて 大切な ポケモン なのよ\n覚えて くれて いたのね"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"
