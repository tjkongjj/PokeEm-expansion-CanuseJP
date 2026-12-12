SafariZone_EventScript_OutOfBallsMidBattle::
	setvar VAR_SAFARI_WARP_STATE, SAFARI_WARP_NO_BALLS_MID_BATTLE
	safari_exitnowarp
	end

SafariZone_EventScript_Exit::
	safari_exit
	end

SafariZone_EventScript_RetirePrompt::
	lockall
	msgbox SafariZone_Text_WouldYouLikeToExit, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SafariZone_EventScript_Retire
	releaseall
	end

SafariZone_EventScript_Retire::
	setvar VAR_SAFARI_WARP_STATE, SAFARI_WARP_RETIRING
	goto SafariZone_EventScript_Exit

SafariZone_EventScript_TimesUp::
	lockall
	playse SE_DING_DONG
	message SafariZone_Text_TimesUp
	waitmessage
	waitbuttonpress
	releaseall
	setvar VAR_SAFARI_WARP_STATE, SAFARI_WARP_NO_STEPS
	goto SafariZone_EventScript_Exit

SafariZone_EventScript_OutOfBalls::
	lockall
	playse SE_DING_DONG
	message SafariZone_Text_OutOfBalls
	waitmessage
	waitbuttonpress
	releaseall
	setvar VAR_SAFARI_WARP_STATE, SAFARI_WARP_NO_BALLS
	goto SafariZone_EventScript_Exit

EventScript_PokeBlockFeeder::
	lockall
	special GetPokeblockFeederInFront
	goto_if_ne VAR_RESULT, 0xFFFF, SafariZone_EventScript_PokeblockPresent
	msgbox SafariZone_Text_PlacePokeblockOnFeeder, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SafariZone_EventScript_ChoosePokeblock
	releaseall
	end

SafariZone_EventScript_ChoosePokeblock::
	fadescreen FADE_TO_BLACK
	special OpenPokeblockCaseOnFeeder
	goto_if_ne VAR_RESULT, 0xFFFF, SafariZone_EventScript_PokeblockPlaced
	releaseall
	end

SafariZone_EventScript_PokeblockPlaced::
	message SafariZone_Text_PokeblockWasPlaced
	waitmessage
	waitbuttonpress
	releaseall
	end

SafariZone_EventScript_PokeblockPresent::
	message SafariZone_Text_PokeblockStillHere
	waitmessage
	waitbuttonpress
	releaseall
	end

SafariZone_Text_WouldYouLikeToExit:
	.string "サファリゾーンを\nこのまま 終了 しますか?$"

SafariZone_Text_TimesUp:
	.string "ピンポーン! 時間 でーす!\nサファリゲームを 終了 します$"

SafariZone_Text_OutOfBalls:
	.string "サファリボールを 使い切ったので\nサファリゲームを 終了 します$"

SafariZone_Text_PlacePokeblockOnFeeder:
	.string "ポロックおきばに ポロックを 置きますか?$"

SafariZone_Text_PokeblockStillHere:
	.string "まだ {STR_VAR_1}が 残っています$"

SafariZone_Text_PokeblockWasPlaced:
	.string "{STR_VAR_1}を\n置きました!$"

Route121_SafariZoneEntrance_Text_WelcomeToSafariZone:
	.string "サファリゾーンへ ようこそ!\pここでは ホウエンでは なかなか\n見ることの できない ポケモンを\p自然の 姿の まま\n目に することが できます\pまた ポケモントレーナーの\n要望に お応え して\pポケモンを\n捕まえる ことも できます!\pサファリゾーンを 楽しんで いってね!$"

Route121_SafariZoneEntrance_Text_WelcomeFirstTime:
	.string "サファリゾーンへ ようこそ!\nサファリゾーンは 初めて ですか?$"

Route121_SafariZoneEntrance_Text_ComeInAndEnjoy:
	.string "サファリゾーンを 楽しんで いってね!$"

Route121_SafariZoneEntrance_Text_FirstTimeInfo:
	.string "サファリゾーンでは\n30個の サファリボールを 使って\lポケモンを 捕まえる ことが できます\pサファリボールを 使い切るか\n500歩 歩くと\pゲームは 終了 です\pサファリゾーンを 楽しんで いってね!$"

Route121_SafariZoneEntrance_Text_WouldYouLikeToPlay:
	.string "サファリゾーンへ ようこそ!\p500円で ポケモン 捕まえ放題!\nサファリゲームに 参加 しますか?$"

Route121_SafariZoneEntrance_Text_PlayAnotherTime:
	.string "そうですか\n今度 ぜひ 参加 してください!$"

Route121_SafariZoneEntrance_Text_NotEnoughMoney:
	.string "お金が 足りませんよ!$"

Route121_SafariZoneEntrance_Text_ThatWillBe500Please:
	.string "それでは 500円 いただきます$"

Route121_SafariZoneEntrance_Text_HereAreYourSafariBalls:
	.string "では サファリボールを どうぞ!$"

Route121_SafariZoneEntrance_Text_Received30SafariBalls:
	.string "{PLAYER}は サファリボールを\n30個 受け取った!$"

Route121_SafariZoneEntrance_Text_PleaseEnjoyYourself:
	.string "時間に なりましたら\nこちらから お知らせ しますので\p存分に お楽しみ ください!\nでは いってらっしゃい!$"

Route121_SafariZoneEntrance_Text_PCIsFull:
	.string "お客さん!\nボックスが いっぱい ですよ!$"

Route121_SafariZoneEntrance_Text_YouNeedPokeblockCase:
	.string "あ! お客さん\nポロックケースを お持ちで ないですね?\pサファリゾーンは ポロックを 使うと\nより お楽しみ いただけますので\pぜひ ポロックケースを\nお持ちに なって お越し ください\pポロックケースは\nミナモシティの コンテスト会場で\l受け取ることが できますよ$"

SafariZone_South_Text_StillHaveTimeExit:
	.string "まだ 時間が 残っていますが\nサファリゾーンを やめますか?$"

SafariZone_South_Text_EnjoyTheRestOfYourAdventure:
	.string "では 引き続き お楽しみ ください!$"

SafariZone_South_Text_ExitEarlyThankYouForPlaying:
	.string "分かりました\pそれでは 残りの サファリボールを\nお預かり します\pお疲れさまでした\nまた ご利用 ください$"

SafariZone_South_Text_GoodLuck:
	.string "それでは いってらっしゃい!\l何か ありましたら\nわたしに 声を かけて くださいね$"

SafariZone_South_Text_Boy:
	.string "知ってた?\pあの 四角い はこに ポロックを 置くと\nポケモンが 集まって くるんだよ!$"

SafariZone_South_Text_Man:
	.string "この 先に 行きたい けど\nじてんしゃ 持って くるの 忘れた……\p奥に 珍しい ポケモンが\nいそうな 気が するのに!$"

SafariZone_Southwest_Text_Woman:
	.string "ポケモンに ポロックを 投げても\n知らんぷり される ときが あるのよ\pポケモンにも 好き嫌いが あるのかしら?$"

SafariZone_Northwest_Text_Man:
	.string "ぜぇ…… ぜぇ……\nやっと ここまで 来たけど……\p疲れちゃって ポケモン 捕まえる\n元気も 残って ないよ……$"

SafariZone_North_Text_Fisherman:
	.string "ホウエンに いない みずポケモンを\n探しに 来たんだけど……\p湖は どこにあるのか\n君 知ってるかい?$"

SafariZone_North_Text_Man:
	.string "ここで 珍しい ポケモンを\nたくさん 捕まえて\l友達と 交換 するんだ!$"

SafariZone_South_Text_Youngster:
	.string "ポロックおきばに 置いた ポロックが\nいつのまにか なくなっていた……\p知らない うちに\nポケモンが 食べちゃったのかな?$"

Route121_SafariZoneEntrance_Text_TrainerTip:
	.string "サファリゾーンの お得な 情報!\p出会った ポケモンに\nポロックを 投げると 逃げにくく なります!$"

SafariZone_Southwest_Text_RestHouseSign:
	.string "歩き 疲れたら ちょっと 一息!\n「みんなの 休憩所」$"

SafariZone_RestHouse_Text_Youngster:
	.string "おれ ポロック 持ってないけど\nポケモン たくさん 捕まえたよ\p近づいて ボールを 投げる だけで\nけっこう 捕まえられる ものだよ!$"

SafariZone_RestHouse_Text_PsychicM:
	.string "ポロックを 使うと いつもより\nちょっぴり 逃げにくく なるみたい\pだから 逃げにくい ポケモンに 使っても\nあんまり 意味が ないかもね$"

SafariZone_RestHouse_Text_FatMan:
	.string "ポロックおきばに ポロック 置いて\nポケモンを 捕まえると\p同じ ような 性格の ポケモンが\n集まる 気が するなあ$"

SafariZone_South_Text_AreaOffLimits1:
	.string "この先は ただいま 工事中 のため\n立ち入り 禁止に なっています$"

SafariZone_Southeast_Text_ExpansionIsFinished:
	.string "サファリゾーンの 拡張 工事が\n終了 しました\p新しい エリアも\n楽しんで くださいね!$"

SafariZone_South_Text_AreaOffLimits2:
	.string "この先は ただいま 工事中 のため\n立ち入り 禁止に なっています$"

SafariZone_Southeast_Text_LittleGirl:
	.string "わーい わーい!\n初めて 見る ポケモンが いっぱい!$"

SafariZone_Southeast_Text_FatMan:
	.string "この辺に いる ポケモンは\n初めて 見るやつ ばっかりだ!\pそんな 珍しい ポケモンが\n捕まえ 放題 だなんて すげー!$"

SafariZone_Southeast_Text_RichBoy:
	.string "この辺に いる ポケモンは\nホウエン地方 以外の 土地に\l住んでる ポケモン らしいぜ$"

SafariZone_Northeast_Text_Boy:
	.string "サファリボールが あと 少ししか\n残って ないんだよ\l何を 捕まえるか 迷っちゃうなあ$"

SafariZone_Northeast_Text_Woman:
	.string "ピカチュウが ここで 見られるって\n聞いたんだけど どこに いるのかしら$"

SafariZone_Northeast_Text_Girl:
	.string "あーん ポケモンが\nなかなか 捕まらないわっ!\pこのままじゃ 入場料の\nモトが 取れないわっ!$"
