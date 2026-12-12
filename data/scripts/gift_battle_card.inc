MysteryGiftScript_BattleCard::
	setvaddress MysteryGiftScript_BattleCard
	vgoto_if_set FLAG_MYSTERY_GIFT_DONE, MysteryGiftScript_BattleCardInfo
	setorcopyvar VAR_RESULT, GET_CARD_BATTLES_WON
	specialvar VAR_0x8008, GetMysteryGiftCardStat
	vgoto_if_ne VAR_0x8008, REQUIRED_CARD_BATTLES, MysteryGiftScript_BattleCardInfo
	lock
	faceplayer
	vmessage sText_MysteryGiftBattleCountCard_WonPrize
	waitmessage
	waitbuttonpress
	giveitem ITEM_POTION
	release
	setflag FLAG_MYSTERY_GIFT_DONE
	end

MysteryGiftScript_BattleCardInfo:
	lock
	faceplayer
	vmessage sText_MysteryGiftBattleCountCard
	waitmessage
	waitbuttonpress
	release
	end

sText_MysteryGiftBattleCountCard:
	.string "{JPN}ふしぎなおくりもの を ご利用\nいただき ありがとう ございます\pあなたの 持っている\n対戦 カウント カード は\p同じ カードを 持っている\nトレーナーと 対戦 することで\l成績が 記録されて いきます\pぜひ 同じ カードを持つ\nトレーナーと 対戦 してください\pまた ニュースを 読み込むことで\nランキングを 見れますので\lぜひ ご利用 ください!$"

sText_MysteryGiftBattleCountCard_WonPrize:
	.string "{JPN}ふしぎなおくりもの を ご利用\nいただき ありがとう ございます\pおめでとう ございます!\pただいま 対戦で 3勝した\nトレーナーには プレゼントを\l差し上げて います!\pこれからも どんどん\n対戦を 楽しんで ください!$"
