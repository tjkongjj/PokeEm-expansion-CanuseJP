@ All the LOCALID constants used in this file are essentially redundant.
@ They're all used to have the NPC the player talked to turn back so they're facing
@ their original direction (because they're watching/participating in the contests).
@ They could all be substituted for VAR_LAST_TALKED.
LilycoveCity_ContestHall_MapScripts::
	.byte 0

LilycoveCity_ContestHall_EventScript_SmartContestMC::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_GiveItBestSmartAppeal, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_MC, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestJudge::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_AreYouEnjoyingThisContest, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_JUDGE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestant1::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_EnteredWrongContest, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_CONTESTANT_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestant2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_RaisedMonToBeSmart, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_CONTESTANT_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestant3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_IfMonPullsSmartMoveNext, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_CONTESTANT_3, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestant4::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_DontAppreciateCuteLeechLife, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_CONTESTANT_4, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestAudience1::
	msgbox LilycoveCity_ContestHall_Text_YoureBeautifulGrandpa, MSGBOX_SIGN
	end

LilycoveCity_ContestHall_EventScript_SmartContestAudience2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_AllSeemToUseDifferentMoves, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_AUDIENCE_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestAudience3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_PokemonSmarterThanTrainers, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_AUDIENCE_3, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestAudience4::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_StillLoveSmartnessContests, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SMART_AUDIENCE_4, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestMC::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_AreYouEnteringBeautyContest, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_MC, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestJudge::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_EveryPokemonPristineBeauty, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_JUDGE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestant1::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_EyesWillBeGluedToMyBeauty, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_CONTESTANT_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestant2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_OverdidGrooming, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_CONTESTANT_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestant3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_JudgeWontSeeAuroraBeam, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_CONTESTANT_3, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestant4::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_PokemonLooksLikeYoungerMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_CONTESTANT_4, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestAudience1::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_WinBeautyContestMakesMeHappy, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_AUDIENCE_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestAudience2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_GanderAtAllThosePrettyPokemon, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_AUDIENCE_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestAudience3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_CantWinOnBeautyAlone, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BEAUTY_AUDIENCE_3, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestMC::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_InTheMiddleOfContest, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_MC, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestJudge::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_SuchCharmingCuteAppeals, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_JUDGE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestant1::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_MyAzurillWasDistracted, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_CONTESTANT_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestant2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_NeverWonBattleButContest, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_CONTESTANT_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestant3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_PetalDanceIsMarvel, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_CONTESTANT_3, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestant4::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_MyMonAppealSoMuchCuter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_CONTESTANT_4, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestAudience1::
	lockall
	applymovement LOCALID_CUTE_AUDIENCE_1, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LilycoveCity_ContestHall_Text_MyChildIsInContest, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_AUDIENCE_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	delay 25
	msgbox LilycoveCity_ContestHall_Text_ComeOnDear, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_ContestHall_EventScript_CuteContestAudience2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_WantCuteMonOfMyOwn, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_AUDIENCE_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestAudience3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_ThatGirlThereIsCutest, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CUTE_AUDIENCE_3, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyStageSign::
	msgbox LilycoveCity_ContestHall_Text_BeautyContestStage, MSGBOX_SIGN
	end

LilycoveCity_ContestHall_EventScript_CuteStageSign::
	msgbox LilycoveCity_ContestHall_Text_CuteContestStage, MSGBOX_SIGN
	end

LilycoveCity_ContestHall_EventScript_SmartStageSign::
	msgbox LilycoveCity_ContestHall_Text_SmartContestStage, MSGBOX_SIGN
	end

LilycoveCity_ContestHall_Text_GiveItBestSmartAppeal:
	.string "{JPN}司会『はあい 賢い ポケモンと\nそして トレーナーの 皆さーん!\l頑張ってくださーーい!\lレッツ! アピール!!$"

LilycoveCity_ContestHall_Text_AreYouEnjoyingThisContest:
	.string "{JPN}審査員『コンテスト 楽しんでますか?\pお友だちを 3人 連れてくれば\n4人 一緒に 参加 できますよ!$"

LilycoveCity_ContestHall_Text_EnteredWrongContest:
	.string "{JPN}あわわわ……\n出る コンテスト 間違えた……\p逞しい ポケモンを\nかしこさ コンテストに……\pよ よしっ\n賢そうな いわくだき 頼むぞ!$"

LilycoveCity_ContestHall_Text_RaisedMonToBeSmart:
	.string "{JPN}わしが 長年\n知識の すべてを かけて\l賢く 育てた ポケモン!\p若い やつらの ポケモン なんぞに\nそう 安々と 負けたりは せんぞ!\pばあさん 見とるかー!?$"

LilycoveCity_ContestHall_Text_IfMonPullsSmartMoveNext:
	.string "{JPN}よし! おれの ポケモンが\nこの次に 賢い 技を出せば\l一気に 会場が エキサイトするぞ!$"

LilycoveCity_ContestHall_Text_DontAppreciateCuteLeechLife:
	.string "{JPN}やだあ!\pわたしの ズバットちゃんの\nきゅうけつが あんまり 素敵で\l続けて 何度も 出してたら\lなんか がっかり されちゃってるー!$"

LilycoveCity_ContestHall_Text_YoureBeautifulGrandpa:
	.string "{JPN}キャー! おじいさん 素敵ー!$"

LilycoveCity_ContestHall_Text_AllSeemToUseDifferentMoves:
	.string "{JPN}同じ ポケモンを 使っていても\nトレーナーに よって\lぜんぜん 違う わざで\lアピールして くるんだよね\pそれは しょうぶと いっしょだね!$"

LilycoveCity_ContestHall_Text_PokemonSmarterThanTrainers:
	.string "{JPN}トレーナーより ポケモンの ほうが\n頭 よさそうに 見えるなあ$"

LilycoveCity_ContestHall_Text_StillLoveSmartnessContests:
	.string "{JPN}やっぱり かしこさ コンテストよ!\p知性的な 緑色が\nうーん クールだわー!$"

LilycoveCity_ContestHall_Text_AreYouEnteringBeautyContest:
	.string "{JPN}司会『あら? あなたも\nうつくしさ コンテストに 出るの?\l頑張ってね!$"

LilycoveCity_ContestHall_Text_EveryPokemonPristineBeauty:
	.string "{JPN}審査員『どの ポケモンも\n実に 美しい ですなぁ!\p思わず 採点を 忘れますよ!$"

LilycoveCity_ContestHall_Text_EyesWillBeGluedToMyBeauty:
	.string "{JPN}こんなに 美しい ポケモン\n他に いないわよ ねえ\pみんなの 目を 釘付けに しちゃうわ!$"

LilycoveCity_ContestHall_Text_OverdidGrooming:
	.string "{JPN}うわーん!\pこの コンテストの ために\n一生けんめい けづくろい したら\pやりすぎて あたしの ポケモン\nボサボサに なっちゃった!\pどうしよう……$"

LilycoveCity_ContestHall_Text_JudgeWontSeeAuroraBeam:
	.string "{JPN}この 眩しすぎる オーロラビームに\n審査員も 目を 開けられない!\p……あれ?\nそれじゃ 意味が ないのか?$"

LilycoveCity_ContestHall_Text_PokemonLooksLikeYoungerMe:
	.string "{JPN}この 綺麗な ポケモン\n"
	.string "あたしの 若い 頃に そっくり!\p"
	.string "って 言ったら…… 父ちゃんが\n"
	.string "飲んでた お茶を 吹き出したよ\p"
	.string "あたし なんか 変なこと 言ったかね?$"

LilycoveCity_ContestHall_Text_WinBeautyContestMakesMeHappy:
	.string "{JPN}やっぱり 女性と しては\pうつくしさコンテストで 勝てると\nいつもより ちょっぴり 嬉しいのよねー!$"

LilycoveCity_ContestHall_Text_GanderAtAllThosePrettyPokemon:
	.string "{JPN}うわっはっは!\p"
	.string "べっぴんな ポケモンちゃん が\n"
	.string "いっぱいだ……\l"
	.string "こりゃ 華やかで ええのう!$"

LilycoveCity_ContestHall_Text_CantWinOnBeautyAlone:
	.string "{JPN}ただ 美しい だけじゃ\nなかなか 勝てないわよ!\pあたしの ポケモンみたいに\nお手入れして ツヤツヤ じゃなきゃ!$"

LilycoveCity_ContestHall_Text_InTheMiddleOfContest:
	.string "{JPN}司会『あら あらー!\n今は コンテスト 中 ですよー!\p受付で エントリー してから\n出て くださーい! ねっ!$"

LilycoveCity_ContestHall_Text_SuchCharmingCuteAppeals:
	.string "{JPN}審査員『おお\nみんな かわいい アピールだなあ!\pおおっ なんて かわいい\nみずあそびの アピールなんだろう!$"

LilycoveCity_ContestHall_Text_MyAzurillWasDistracted:
	.string "{JPN}ああ ぼくの ルリリちゃんが\nほかの ポケモンに 気を とられちゃった!$"

LilycoveCity_ContestHall_Text_NeverWonBattleButContest:
	.string "{JPN}わたしの ポケモンって 勝負だと\n1度も 勝った こと ないけど\lコンテストは おとくい なのよ!$"

LilycoveCity_ContestHall_Text_PetalDanceIsMarvel:
	.string "{JPN}ぼくの ポケモンの 華麗な\n"
	.string "はなびらのまい……\l"
	.string "誰にも 邪魔は させないぞ!$"

LilycoveCity_ContestHall_Text_MyMonAppealSoMuchCuter:
	.string "{JPN}どなたの ポケモンも\n本当に かわいいわねえ\pでも わたしの ポケモンが\nかわいく アピール すれば……\pきっと もっと かわいい はずよ$"

LilycoveCity_ContestHall_Text_MyChildIsInContest:
	.string "{JPN}うちの子が コンテストに 出てるんですよ$"

LilycoveCity_ContestHall_Text_ComeOnDear:
	.string "{JPN}ほらっ 頑張って!\nあなたの ポケモンが 一番よっ!$"

LilycoveCity_ContestHall_Text_ThatGirlThereIsCutest:
	.string "{JPN}ワシは あの 女の子が\n一番 かわいいと 思うな……\pえっ? ポケモンの 見た目を\n比べてるんか!?$"

LilycoveCity_ContestHall_Text_WantCuteMonOfMyOwn:
	.string "{JPN}ああん 見てたら\nあの ポケモン ほしく なっちゃった\lつかまえに いこっと!$"

LilycoveCity_ContestHall_Text_BeautyContestStage:
	.string "{JPN}うつくしさコンテスト ステージ\nビューティフル ポケモンに クラクラ!$"

LilycoveCity_ContestHall_Text_CuteContestStage:
	.string "{JPN}かわいさコンテスト ステージ\nキュートな ポケモンに ウキウキ!$"

LilycoveCity_ContestHall_Text_SmartContestStage:
	.string "{JPN}かしこさコンテスト ステージ\nインテリ ポケモンに トロトロ!$"

