SlateportCity_SternsShipyard_1F_MapScripts::
	.byte 0

SlateportCity_SternsShipyard_1F_EventScript_Dock::
	lockall
	goto_if_set FLAG_SYS_GAME_CLEAR, SlateportCity_SternsShipyard_1F_EventScript_FerryReady
	goto_if_set FLAG_BADGE07_GET, SlateportCity_SternsShipyard_1F_EventScript_BrineyJoined
	goto_if_set FLAG_DELIVERED_DEVON_GOODS, SlateportCity_SternsShipyard_1F_EventScript_NeedVeteran
	goto_if_set FLAG_DOCK_REJECTED_DEVON_GOODS, SlateportCity_SternsShipyard_1F_EventScript_GoFindStern
	msgbox SlateportCity_SternsShipyard_1F_Text_CantMakeHeadsOrTails, MSGBOX_DEFAULT
	applymovement LOCALID_DOCK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SlateportCity_SternsShipyard_1F_Text_MeetDockDeliverToStern, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DOCK, Common_Movement_FaceOriginalDirection
	waitmovement 0
	setflag FLAG_DOCK_REJECTED_DEVON_GOODS
	setflag FLAG_HIDE_SLATEPORT_CITY_TEAM_AQUA
	releaseall
	end

SlateportCity_SternsShipyard_1F_EventScript_FerryReady::
	applymovement LOCALID_DOCK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SlateportCity_SternsShipyard_1F_Text_FerryIsReady, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_SternsShipyard_1F_EventScript_BrineyJoined::
	applymovement LOCALID_DOCK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SlateportCity_SternsShipyard_1F_Text_BrineyJoinedUs, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_SternsShipyard_1F_EventScript_GoFindStern::
	applymovement LOCALID_DOCK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SlateportCity_SternsShipyard_1F_Text_CouldYouFindStern, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DOCK, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

SlateportCity_SternsShipyard_1F_EventScript_NeedVeteran::
	applymovement LOCALID_DOCK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SlateportCity_SternsShipyard_1F_Text_CouldUseAdviceFromVeteran, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_SternsShipyard_1F_EventScript_Scientist1::
	msgbox SlateportCity_SternsShipyard_1F_Text_SeaIsLikeLivingThing, MSGBOX_NPC
	end

SlateportCity_SternsShipyard_1F_EventScript_Scientist2::
	msgbox SlateportCity_SternsShipyard_1F_Text_GetSeasickEasily, MSGBOX_NPC
	end

SlateportCity_SternsShipyard_1F_EventScript_Briney::
	msgbox SlateportCity_SternsShipyard_1F_Text_DecidedToHelpDock, MSGBOX_NPC
	end

SlateportCity_SternsShipyard_1F_Text_CantMakeHeadsOrTails:
	.string "えーと…… これが こーなって\nそいでもって あれが あーなって\lと 言うことは それと これは どれ?\pああ もう 訳が 分からん!"
	.string ""
	.string ""
	.string "$"

SlateportCity_SternsShipyard_1F_Text_MeetDockDeliverToStern:
	.string "……ん?\p僕は クスノキ館長 から\n連絡船の 設計を 任された\lツガという ものだけど……\pあっ!?\nそれは デボンの荷物!\pうーん……\n困ったな……\pクスノキ館長\n他にも 仕事が あるからって\lどこかに 行っちゃったんだ\p悪いけど 君 クスノキ館長\n探して 荷物を 渡してあげてよ!"
	.string ""
	.string ""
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

SlateportCity_SternsShipyard_1F_Text_CouldYouFindStern:
	.string "ツガ『クスノキ館長\nどこに 行っちゃったのかな?\p悪いけど 君 クスノキ館長\n探して 荷物を 渡してあげてよ!"
	.string ""
	.string ""
	.string "$"

SlateportCity_SternsShipyard_1F_Text_CouldUseAdviceFromVeteran:
	.string "ツガ『船を作る っていうのは\n机の 上での 計算 だけでは\l分からないことも 多くてね\pやっぱり 海のことを 知り尽くした\nベテランの 知恵が 欲しいところだよ……"
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_SternsShipyard_1F_Text_BrineyJoinedUs:
	.string "ツガ『やあ! ハギ老人が ここで\n手伝って くれるように なったよ!\p伝説の 船乗りに 手伝ってもらえて\n連絡船は 着々と\l完成に 向かっているよ!"
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_SternsShipyard_1F_Text_FerryIsReady:
	.string "ツガ『ついに 船は 完成したよ!\pできた 連絡船 タイドリップ号は\nまさに 最高 傑作!\pだけど もっと いいものが できそうな……\nそんな 気も するんだよ\pそう……\n物作りに 終わりは ないのさ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_SternsShipyard_1F_Text_DecidedToHelpDock:
	.string "ハギ『おお! {PLAYER}{KUN}!\n久しぶり じゃのう!\pいやあ 君と 出会ってから\n船乗りの 血が 騒いでな……\pツガ君に 協力 して\n連絡船を 作りたく なったんじゃ!\p連絡船が できると 多くの\n人を 運べるように なるからのう\pしかし…… ふむう……\nツガ君は すごいのう……\p彼の 技術と わしの 経験を\n合体 させれば 必ずや\lすごい 船が できるに 違いない!"
	.string ""
	.string ""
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

SlateportCity_SternsShipyard_1F_Text_SeaIsLikeLivingThing:
	.string "季節や 天気や 月の位置 など\n様々な 条件 によって\l海は 常に 姿を 変えていきます\pそう! 海 というのは\n生き物 のような もの なんですよ!"
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_SternsShipyard_1F_Text_GetSeasickEasily:
	.string "僕は すぐに 船酔い するのよね\nだから ここで お手伝い してるのよね"
	.string "$"
