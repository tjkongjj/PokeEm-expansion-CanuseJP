RustboroCity_Flat1_2F_MapScripts::
	.byte 0

RustboroCity_Flat1_2F_EventScript_WaldasDad::
	lock
	faceplayer
	specialvar VAR_RESULT, TryBufferWaldaPhrase
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_Flat1_2F_EventScript_WaldasDadFirstPhrase
	goto_if_eq VAR_RESULT, TRUE, RustboroCity_Flat1_2F_EventScript_WaldasDadNewPhrase

RustboroCity_Flat1_2F_EventScript_GivePhrase::
	special DoWaldaNamingScreen
	goto_if_eq VAR_0x8004, 1, RustboroCity_Flat1_2F_EventScript_CancelGivePhrase
	goto_if_eq VAR_0x8004, 2, RustboroCity_Flat1_2F_EventScript_CancelGiveFirstPhrase
	specialvar VAR_RESULT, TryGetWallpaperWithWaldaPhrase
	goto_if_eq VAR_RESULT, TRUE, RustboroCity_Flat1_2F_EventScript_WaldaLikesPhrase
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_Flat1_2F_EventScript_WaldaDoesntLikePhrase
	end

RustboroCity_Flat1_2F_EventScript_WaldasDadFirstPhrase::
	msgbox RustboroCity_Flat1_2F_Text_HelloDoYouKnowFunnyPhrase, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_Flat1_2F_EventScript_DeclineGivePhrase
	msgbox RustboroCity_Flat1_2F_Text_WonderfulLetsHearSuggestion, MSGBOX_DEFAULT
	goto RustboroCity_Flat1_2F_EventScript_GivePhrase

RustboroCity_Flat1_2F_EventScript_WaldasDadNewPhrase::
	msgbox RustboroCity_Flat1_2F_Text_BeenSayingXDoYouKnowBetterPhrase, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_Flat1_2F_EventScript_DeclineGivePhrase
	msgbox RustboroCity_Flat1_2F_Text_WonderfulLetsHearSuggestion, MSGBOX_DEFAULT
	goto RustboroCity_Flat1_2F_EventScript_GivePhrase

RustboroCity_Flat1_2F_EventScript_DeclineGivePhrase::
	msgbox RustboroCity_Flat1_2F_Text_OhIsThatRight, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat1_2F_EventScript_CancelGivePhrase::
	msgbox RustboroCity_Flat1_2F_Text_OhYouDontKnowAny, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat1_2F_EventScript_CancelGiveFirstPhrase::
	msgbox RustboroCity_Flat1_2F_Text_ThinkOfMyOwnPhrase, MSGBOX_DEFAULT
	call RustboroCity_Flat1_2F_EventScript_WaldasDadFaceWalda
	msgbox RustboroCity_Flat1_2F_Text_ShesNotSmilingAtAll2, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat1_2F_EventScript_WaldaLikesPhrase::
	msgbox RustboroCity_Flat1_2F_Text_LetsGiveItATry2, MSGBOX_DEFAULT
	call RustboroCity_Flat1_2F_EventScript_WaldasDadFaceWalda
	msgbox RustboroCity_Flat1_2F_Text_OhShesLaughing, MSGBOX_DEFAULT
	applymovement LOCALID_WALDAS_DAD, Common_Movement_FacePlayer
	waitmovement 0
	msgbox RustboroCity_Flat1_2F_Text_ThankYouIllGiveYouWallpaper, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat1_2F_EventScript_WaldaDoesntLikePhrase::
	msgbox RustboroCity_Flat1_2F_Text_LetsGiveItATry, MSGBOX_DEFAULT
	call RustboroCity_Flat1_2F_EventScript_WaldasDadFaceWalda
	msgbox RustboroCity_Flat1_2F_Text_ShesNotSmilingAtAll, MSGBOX_DEFAULT
	release
	end

RustboroCity_Flat1_2F_EventScript_WaldasDadFaceWalda::
	turnobject LOCALID_WALDAS_DAD, DIR_EAST
	return

RustboroCity_Flat1_2F_EventScript_WaldasMom::
	msgbox RustboroCity_Flat1_2F_Text_ComingUpWithMealsIsHard, MSGBOX_NPC
	end

RustboroCity_Flat1_2F_EventScript_PokeDoll::
	msgbox RustboroCity_Flat1_2F_Text_ItsAPokemonPlushDoll, MSGBOX_SIGN
	end

RustboroCity_Flat1_2F_Text_ComingUpWithMealsIsHard:
	.string "もうね 大変 なのよ!\p何が 大変って\nそんなの 決まってるでしょ!\p毎日の お献立 よッ!\p毎日 毎日 考えるのって\n本当に 大変 なんだからッ!$"

RustboroCity_Flat1_2F_Text_HelloDoYouKnowFunnyPhrase:
	.string "やあ いらっしゃい\nハコガミ家 へ ようこそ!\pちょっと 質問が あるんだけど\n君 子守り したこと ある?\pおじさん 初めて\n育児 してるんだけどさ\pうちの アヤノ\nなかなか 笑って くれないんだよね\pおもしろーい 言葉 で\n笑って くれないかなーって\l思うんだけど\lおもしろーい 言葉 教えて くれない?$"

RustboroCity_Flat1_2F_Text_BeenSayingXDoYouKnowBetterPhrase:
	.string "今は {STR_VAR_1} って\n言葉を 使ってるんだけど\pおもしろそうな 言葉\n見つけて きたの?$"

RustboroCity_Flat1_2F_Text_WonderfulLetsHearSuggestion:
	.string "そうか そうか\nじゃあ さっそく 教えて くれよ$"

RustboroCity_Flat1_2F_Text_OhIsThatRight:
	.string "そうか そうか\n何か おもしろそうな 言葉を\l見つけたら 教えて くれよ$"

RustboroCity_Flat1_2F_Text_LetsGiveItATry2:
	.string "なるほどー\nじゃあ 試して みようかな$"

RustboroCity_Flat1_2F_Text_OhShesLaughing:
	.string "{STR_VAR_1}\n{STR_VAR_1}\p笑ってる 笑ってる!\nなんだか うれしいなあ$"

RustboroCity_Flat1_2F_Text_LetsGiveItATry:
	.string "なるほどー\nじゃあ 試して みようかな$"

RustboroCity_Flat1_2F_Text_ShesNotSmilingAtAll:
	.string "{STR_VAR_1}\n{STR_VAR_1}\pうーん 笑わないなあ\nこの子 クール なのかな$"

RustboroCity_Flat1_2F_Text_ThinkOfMyOwnPhrase:
	.string "いい 言葉 知らないかー\nじゃあ 自分で 考えるかー\pうーん\n{STR_VAR_1} とか どうかな\lよし! 試してみよう$"

RustboroCity_Flat1_2F_Text_ShesNotSmilingAtAll2:
	.string "{STR_VAR_1}\n{STR_VAR_1}\pうーん 笑わないなあ\nこの子 クール なのかな$"

RustboroCity_Flat1_2F_Text_OhYouDontKnowAny:
	.string "いい 言葉 知らないかー\nじゃあ 前の 言葉で\l頑張って あやすかー\pおもしろそうな 言葉 見つけたら\nおじさんに 教えてね$"

RustboroCity_Flat1_2F_Text_ThankYouIllGiveYouWallpaper:
	.string "ありがとう!\p君の おかげで アヤノが\n笑って くれたよ!\p実は おじさん\nこう 見えても\pデボンコーポレーションの\n凄腕 研究員 なんだよ\pそうだなー じゃあ お礼に\n君が ポケモンを 預けている\lボックスの 壁紙を\l増やして あげよう!\p壁紙の 中から\n「だいすき」って いうのを 選ぶと\l新しい 壁紙が 選べるよ!$"

RustboroCity_Flat1_2F_Text_ItsAPokemonPlushDoll:
	.string "ポケモンの ぬいぐるみ だ!$"

