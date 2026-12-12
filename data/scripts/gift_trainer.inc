MysteryGiftScript_VisitingTrainer::
	setvaddress MysteryGiftScript_VisitingTrainer
	special ValidateEReaderTrainer
	vgoto_if_eq VAR_RESULT, 0, MysteryGiftScript_VisitingTrainerArrived
	lock
	faceplayer
	vmessage sText_MysteryGiftVisitingTrainerInstructions
	waitmessage
	waitbuttonpress
	release
	end

MysteryGiftScript_VisitingTrainerArrived:
	lock
	faceplayer
	vmessage sText_MysteryGiftVisitingTrainerArrived
	waitmessage
	waitbuttonpress
	release
	end

sText_MysteryGiftVisitingTrainerInstructions:
	.string "{JPN}ふしぎなおくりもの を ご利用\nいただき ありがとう ございます\pこの 不思議なカードを 持っていると\nフレンドリーショップの アンケートで\pいろいろな トレーナーを ルネシティに\n呼ぶことが できますよ!\p……内緒で ひとつ アンケートの\n合言葉を 教えて あげましょう\p「すごい トレーナー\n くれ くれ」\pこの言葉を アンケートに 書いて\nぜひ ジョイスポットと\l通信して みてください!$"

sText_MysteryGiftVisitingTrainerArrived:
	.string "{JPN}ふしぎなおくりもの を ご利用\nいただき ありがとう ございます\pルネシティに トレーナーが\n来ている ようですよ\pぜひ 対戦を\n楽しんで くださいませ!\pほかの 合言葉 でも\n別の トレーナーが 呼べますので\p合言葉を いろいろと\n探して みて ください$"
