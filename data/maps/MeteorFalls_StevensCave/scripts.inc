MeteorFalls_StevensCave_MapScripts::
	.byte 0

MeteorFalls_StevensCave_EventScript_Steven::
	lock
	goto_if_set FLAG_DEFEATED_METEOR_FALLS_STEVEN, MeteorFalls_StevensCave_EventScript_Defeated
	waitse
	playse SE_PIN
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_STEVEN, MeteorFalls_StevensCave_Text_StevenDefeat
	msgbox MeteorFalls_StevensCave_Text_MyPredictionCameTrue, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_METEOR_FALLS_STEVEN
	release
	end

MeteorFalls_StevensCave_EventScript_Defeated::
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_MyPredictionCameTrue, MSGBOX_DEFAULT
	release
	end

MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst:
	.string "ダイゴ『へぇ {PLAYER}{KUN}\nボクが ここにいるって よく 分かったね\pもしかして 君…… ボクを\nただの 石マニアだと 思ってる?\p……いや トクサネの 宇宙センターで\n一緒に 戦ったから\pボクが どれくらい 強いのか\n君だって 知ってるはず だよね\pよし {PLAYER}{KUN}\p本気で 勝負 するなら\n覚悟して くれよな!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MeteorFalls_StevensCave_Text_StevenDefeat:
	.string "君は……\nこれほどまでに 強くなって いたのか"
	.string "$"

MeteorFalls_StevensCave_Text_MyPredictionCameTrue:
	.string "ダイゴ『そういえば……\nムロ タウンの いしのどうくつで\l初めて 会った ときから\pいずれ 君は チャンピオンに\nなるような 気が していた\pボクの 予想は\nだいたい いつも 当たるんだよ\pじゃあ……\n次に 君が 向かうのは……\p…… …… ……\n…… …… ……\pふふふ さすがの ボクも\nそんなこと までは 分からないな"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"
