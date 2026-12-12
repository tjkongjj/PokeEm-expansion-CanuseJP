CaveOfOrigin_B1F_MapScripts::
	.byte 0

CaveOfOrigin_B1F_EventScript_Wallace::
	lock
	faceplayer
	msgbox CaveOfOrigin_B1F_Text_WallaceStory, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 60
	playse SE_PIN
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_Delay48
	waitmovement 0
	delay 30
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_FacePlayer
	waitmovement 0
	message CaveOfOrigin_B1F_Text_WhereIsRayquaza
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_WheresRayquaza::
	multichoice 0, 0, MULTI_WHERES_RAYQUAZA, FALSE
	switch VAR_RESULT
	case 0, CaveOfOrigin_B1F_EventScript_AtCaveOfOrigin
	case 1, CaveOfOrigin_B1F_EventScript_AtMtPyre
	case 2, CaveOfOrigin_B1F_EventScript_AtSkyPillar
	case 3, CaveOfOrigin_B1F_EventScript_DontRemember
	goto CaveOfOrigin_B1F_EventScript_DontRemember
	end

CaveOfOrigin_B1F_EventScript_AtCaveOfOrigin::
	message CaveOfOrigin_B1F_Text_ButWereInCaveOfOrigin
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_AtMtPyre::
	message CaveOfOrigin_B1F_Text_OldLadyDidntMentionThat
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_DontRemember::
	message CaveOfOrigin_B1F_Text_CantYouRememberSomehow
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_AtSkyPillar::
	msgbox CaveOfOrigin_B1F_Text_WellHeadToSkyPillar, MSGBOX_DEFAULT
	closemessage
	playse SE_EXIT
	fadescreenspeed FADE_TO_BLACK, 4
	setflag FLAG_WALLACE_GOES_TO_SKY_PILLAR
	setvar VAR_SOOTOPOLIS_CITY_STATE, 3
	removeobject LOCALID_CAVE_OF_ORIGIN_WALLACE
	clearflag FLAG_HIDE_SKY_PILLAR_WALLACE
	fadescreen FADE_FROM_BLACK
	release
	end

CaveOfOrigin_B1F_Text_WallaceStory:
	.string "そうか 君が {PLAYER}{KUN}……\n君の 活躍は 聞いているよ\pわたしの 名前は ミクリ\nルネの ジムリーダーを していたけれど\lちょっと 訳が あってね\p今は 師匠の アダンさんに\nジムのことは お任せして いるのさ\p…… …… ……\n…… …… ……\p今 この町で 暴れている\nグラードンと カイオーガは\l超古代 ポケモンと 言われている\pけれど 超古代 ポケモンは\nあの2匹 だけじゃ なかった……\lどこかに もう1匹\pそう…… レックウザと 呼ばれる\n超古代 ポケモンが いるんだよ\p遠い 昔に\nあの2匹の 戦いを 鎮めたのも\lレックウザ だと 言われている\pだが レックウザが どこに いるかは\nわたしにも 分からない……$"

CaveOfOrigin_B1F_Text_WhereIsRayquaza:
	.string "ミクリ『{PLAYER}{KUN} ひょっとして\n君は レックウザが どこに いるか\l知っているのかい?\p良かったら 教えて くれないか……$"

CaveOfOrigin_B1F_Text_ButWereInCaveOfOrigin:
	.string "ミクリ『めざめのほこらか……\pって それは ここのこと じゃないか\n頼むよ しっかり してくれ!\pレックウザが どこに いるか\nもう一度 考えて みてくれ……$"

CaveOfOrigin_B1F_Text_OldLadyDidntMentionThat:
	.string "ミクリ『おくりびやまか……\pしかし この前 オババさまに\n会ったときは 何も 言ってなかった\pあの人が わたしに\n嘘を つくとも 思えないし……\p{PLAYER}{KUN} もう一度\nよく 考えて くれないか……$"

CaveOfOrigin_B1F_Text_CantYouRememberSomehow:
	.string "ミクリ『えっ 覚えてない って!?\nうーん それは 困ったな……\p何とか\n思い出して もらえない だろうか……$"

CaveOfOrigin_B1F_Text_WellHeadToSkyPillar:
	.string "ミクリ『そらのはしら……?\pそうか! そらのはしら だったか!\pよし {PLAYER}{KUN}\nこうしては いられない\l今すぐ そらのはしらへ 行くぞ!$"
