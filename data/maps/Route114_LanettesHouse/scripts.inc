Route114_LanettesHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route114_LanettesHouse_OnTransition
	.byte 0

Route114_LanettesHouse_OnTransition:
	setflag FLAG_LANDMARK_LANETTES_HOUSE
	end

Route114_LanettesHouse_EventScript_Lanette::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_DOLL_LANETTE, Route114_LanettesHouse_EventScript_OfferAdvice
	setflag FLAG_SYS_PC_LANETTE
	msgbox Route114_LanettesHouse_Text_EverythingClutteredKeepThis, MSGBOX_DEFAULT
	givedecoration DECOR_LOTAD_DOLL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowNoRoomForDecor
	setflag FLAG_RECEIVED_DOLL_LANETTE
	release
	end

Route114_LanettesHouse_EventScript_OfferAdvice::
	msgbox Route114_LanettesHouse_Text_OrganizeYourBoxes, MSGBOX_DEFAULT
	release
	end

Route114_LanettesHouse_EventScript_Notebook::
	lockall
	msgbox Route114_LanettesHouse_Text_ResearchNotesPage1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route114_LanettesHouse_EventScript_NotebookPage2
	msgbox Route114_LanettesHouse_Text_ClosedTheNotebook, MSGBOX_DEFAULT
	releaseall
	end

Route114_LanettesHouse_EventScript_NotebookPage2::
	msgbox Route114_LanettesHouse_Text_ResearchNotesPage2, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Route114_LanettesHouse_EventScript_NotebookPage3
	releaseall
	end

Route114_LanettesHouse_EventScript_NotebookPage3::
	msgbox Route114_LanettesHouse_Text_ResearchNotesPage3, MSGBOX_DEFAULT
	return

Route114_LanettesHouse_EventScript_PC::
	msgbox Route114_LanettesHouse_Text_EmailFromBill, MSGBOX_SIGN
	end

Route114_LanettesHouse_Text_EverythingClutteredKeepThis:
	.string "マユミ『あっ! {PLAYER}{KUN}\p散らかっていて ごめんなさい……\n研究に 夢中に なると\lつい こう なっちゃうんです……\p恥ずかしいから ヒミツに してくださいね\nこれ あげますから……$"

Route114_LanettesHouse_Text_OrganizeYourBoxes:
	.string "あずかりシステムを 作った\n"
	.string "あたしからの アドバイス です\p"
	.string "どの ボックスに どの ポケモンを\n"
	.string "預けたか わかるように\l"
	.string "きちんと 整理 したほうが いいですよ!$"

Route114_LanettesHouse_Text_ResearchNotesPage1:
	.string "研究 用の ノートだ\n"
	.string "ボックスに ついて 書かれている!\p"
	.string "ボックス1つに 30匹の\n"
	.string "ポケモンを 預けられる ようにする\p"
	.string "パソコンには 全部で 420匹の\n"
	.string "ポケモンを 預けられる ようにする\p"
	.string "続きを 読みますか?$"

Route114_LanettesHouse_Text_ResearchNotesPage2:
	.string "ポケモンを マーキングすると ボックスが\n"
	.string "整理 しやすくなる ようにする\p"
	.string "ボックスの 名前 壁紙を\n"
	.string "変えられる ようにして 預けられた\l"
	.string "ポケモンが 喜ぶ ようにする\p"
	.string "続きを 読みますか?$"

Route114_LanettesHouse_Text_ResearchNotesPage3:
	.string "ポケモンが 転送 される ボックスは\n"
	.string "最後に 見た ボックスにする\p"
	.string "その ボックスが いっぱいの ときは\n"
	.string "次の ボックスに 転送 する\p"
	.string "つまり ボックスを 見ることで\n"
	.string "ポケモンを 転送 したい ボックスに\l"
	.string "切り替えられる ようにする$"

Route114_LanettesHouse_Text_ClosedTheNotebook:
	.string "{PLAYER}は ノートを 閉じた$"

Route114_LanettesHouse_Text_EmailFromBill:
	.string "パソコンを 見ると\nなんと 電子メールが 来ていた!\p「…… …… ……\p君の あずかり システム\nなかなか 便利 やな\pいろんな ところに\n女性 らしい 気配りが あって\l使ってて 楽しいし\p一緒に 開発 した\n仲間 として 嬉しいわ!\pほな これからも あずかりシステムの\n研究 頑張ってな\p…… …… ……」$"

