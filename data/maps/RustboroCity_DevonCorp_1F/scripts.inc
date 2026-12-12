RustboroCity_DevonCorp_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_DevonCorp_1F_OnTransition
	.byte 0

RustboroCity_DevonCorp_1F_OnTransition:
	call_if_unset FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_BlockStairs
	end

RustboroCity_DevonCorp_1F_EventScript_BlockStairs::
	setobjectxyperm LOCALID_DEVON_CORP_STAIR_GUARD, 14, 2
	setobjectmovementtype LOCALID_DEVON_CORP_STAIR_GUARD, MOVEMENT_TYPE_FACE_DOWN
	return

RustboroCity_DevonCorp_1F_EventScript_Employee::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_GoodsRecovered
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_DevonCorp_1F_EventScript_RobberWasntBright
	msgbox RustboroCity_DevonCorp_1F_Text_ThoseShoesAreOurProduct, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_RobberWasntBright::
	msgbox RustboroCity_DevonCorp_1F_Text_RobberWasntVeryBright, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_GoodsRecovered::
	msgbox RustboroCity_DevonCorp_1F_Text_SoundsLikeStolenGoodsRecovered, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_StairGuard::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_AlwaysWelcome
	goto_if_set FLAG_RECOVERED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_GotRobbed
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_DevonCorp_1F_EventScript_GotRobbed
	msgbox RustboroCity_DevonCorp_1F_Text_OnlyAuthorizedPeopleEnter, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_AlwaysWelcome::
	msgbox RustboroCity_DevonCorp_1F_Text_YoureAlwaysWelcomeHere, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_GotRobbed::
	msgbox RustboroCity_DevonCorp_1F_Text_HowCouldWeGetRobbed, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_Greeter::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_WelcomeToDevonCorp
	goto_if_set FLAG_RECOVERED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_StaffGotRobbed
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_DevonCorp_1F_EventScript_StaffGotRobbed
	msgbox RustboroCity_DevonCorp_1F_Text_WelcomeToDevonCorp, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_WelcomeToDevonCorp::
	msgbox RustboroCity_DevonCorp_1F_Text_WelcomeToDevonCorp, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_StaffGotRobbed::
	msgbox RustboroCity_DevonCorp_1F_Text_StaffGotRobbed, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_RocksMetalDisplay::
	msgbox RustboroCity_DevonCorp_1F_Text_RocksMetalDisplay, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_1F_EventScript_ProductsDisplay::
	msgbox RustboroCity_DevonCorp_1F_Text_ProductDisplay, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_1F_Text_WelcomeToDevonCorp:
	.string "いらっしゃいませ!\nデボン コーポレーション です!\p皆さまの 生活に 役立つ\n道具や 薬を お作りしてます!"
	.string ""
	.string ""
	.string "$"

RustboroCity_DevonCorp_1F_Text_StaffGotRobbed:
	.string "ドジな 研究員が\n荷物を 取られちゃって……"
	.string "$"

RustboroCity_DevonCorp_1F_Text_ThoseShoesAreOurProduct:
	.string "おっ! ランニングシューズ!\p自分たちの 会社の 商品を\n実際に 使っている 人を 見ると\lすごく うれしくなるよね!"
	.string ""
	.string ""
	.string "$"

RustboroCity_DevonCorp_1F_Text_RobberWasntVeryBright:
	.string "確かに あの 荷物は\n大事な もの だけど\l他の 人が 盗んでいっても\l使えないと 思うんだよね\p僕の 推理では あの 泥棒……\n単なる マヌケ なんじゃないかな?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

RustboroCity_DevonCorp_1F_Text_SoundsLikeStolenGoodsRecovered:
	.string "どうやら デボンの荷物は\n戻ってきた らしいね"
	.string "$"

RustboroCity_DevonCorp_1F_Text_OnlyAuthorizedPeopleEnter:
	.string "おっと 関係者 以外の 方は\nここから 先には 入れませんよ!"
	.string "$"

RustboroCity_DevonCorp_1F_Text_HowCouldWeGetRobbed:
	.string "泥棒に 荷物を 奪われるなんて\nなんて ドジなんだろう……"
	.string "$"

RustboroCity_DevonCorp_1F_Text_YoureAlwaysWelcomeHere:
	.string "やあ!\n君なら いつでも 大歓迎 だよ!"
	.string "$"

RustboroCity_DevonCorp_1F_Text_RocksMetalDisplay:
	.string "石や 金属の サンプルが\nガラスケースの 中に 並んでいる!\pパネルに 説明が 書いてあるから\n読んでみよう……\p「デボン コーポレーションは もともと\n 山から 石を 切り出したり\p 砂鉄から 鉄材を 作るために\n 設立 された 会社 です」\p「やがて デボン コーポレーションは\n 材料 だけに とどまらず\p さまざまな 工業 製品も\n 作るように なったのです」"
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

RustboroCity_DevonCorp_1F_Text_ProductDisplay:
	.string "いろんな 道具の 試作品が\nガラスケースの 中に 並んでいる!\pパネルに 説明が 書いてあるから\n読んでみよう……\p「現在 デボン コーポレーションでは\n 工業 製品の ほかにも\l 日用品や 薬など\p 人々の 暮らしに 役立つ ものを\n 開発 しています」\p「また 現在では モンスターボールや\n ポケナビなどの トレーナー用品も\l 手がけるように なりました」"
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


