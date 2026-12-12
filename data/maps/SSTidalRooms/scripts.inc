SSTidalRooms_MapScripts::
	.byte 0

SSTidalRooms_EventScript_SnatchGiver::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_SNATCH, SSTidalRooms_EventScript_ExplainSnatch
	msgbox SSTidalRooms_Text_NotSuspiciousTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_TM_SNATCH
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_SNATCH
	msgbox SSTidalRooms_Text_ExplainSnatch, MSGBOX_DEFAULT
	release
	end

SSTidalRooms_EventScript_ExplainSnatch::
	msgbox SSTidalRooms_Text_ExplainSnatch, MSGBOX_DEFAULT
	release
	end

SSTidalRooms_EventScript_Bed::
	lockall
	msgbox SSTidalRooms_Text_TakeRestOnBed, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	call SSTidalRooms_EventScript_ProgessCruiseAfterBed
	releaseall
	end

SSTidalRooms_EventScript_Colton::
	trainerbattle_single TRAINER_COLTON, SSTidalRooms_Text_ColtonIntro, SSTidalRooms_Text_ColtonDefeat
	msgbox SSTidalRooms_Text_ColtonPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalRooms_EventScript_Micah::
	trainerbattle_single TRAINER_MICAH, SSTidalRooms_Text_MicahIntro, SSTidalRooms_Text_MicahDefeat
	msgbox SSTidalRooms_Text_MicahPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalRooms_EventScript_Thomas::
	trainerbattle_single TRAINER_THOMAS, SSTidalRooms_Text_ThomasIntro, SSTidalRooms_Text_ThomasDefeat
	msgbox SSTidalRooms_Text_ThomasPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalRooms_EventScript_Jed::
	trainerbattle_double TRAINER_LEA_AND_JED, SSTidalRooms_Text_JedIntro, SSTidalRooms_Text_JedDefeat, SSTidalRooms_Text_JedNotEnoughMons
	msgbox SSTidalRooms_Text_JedPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalRooms_EventScript_Lea::
	trainerbattle_double TRAINER_LEA_AND_JED, SSTidalRooms_Text_LeaIntro, SSTidalRooms_Text_LeaDefeat, SSTidalRooms_Text_LeaNotEnoughMons
	msgbox SSTidalRooms_Text_LeaPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalRooms_EventScript_Garret::
	trainerbattle_single TRAINER_GARRET, SSTidalRooms_Text_GarretIntro, SSTidalRooms_Text_GarretDefeat
	msgbox SSTidalRooms_Text_GarretPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalRooms_EventScript_Naomi::
	trainerbattle_single TRAINER_NAOMI, SSTidalRooms_Text_NaomiIntro, SSTidalRooms_Text_NaomiDefeat
	msgbox SSTidalRooms_Text_NaomiPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalRooms_Text_TakeRestOnBed:
	.string "ベッドが ある……\n休んでいこう$"

SSTidalRooms_Text_ColtonIntro:
	.string "ミナモシティには よく 行くんだ\p"
	.string "コンテストの 見学が\n"
	.string "わたしの 楽しみ なんだよ$"

SSTidalRooms_Text_ColtonDefeat:
	.string "楽しい 勝負 だったよ$"

SSTidalRooms_Text_ColtonPostBattle:
	.string "次の コンテストには\n"
	.string "どんな ポケモンが 出るのか\l"
	.string "楽しみで たまらないよ$"

SSTidalRooms_Text_MicahIntro:
	.string "君の 友達は 強いのかね?$"

SSTidalRooms_Text_MicahDefeat:
	.string "強い 友達 だね!$"

SSTidalRooms_Text_MicahPostBattle:
	.string "人間 だけが 友達 じゃない\n"
	.string "わたしに とっては ポケモンが\l"
	.string "大切な 友達 なんだよ!$"

SSTidalRooms_Text_ThomasIntro:
	.string "お客さん\n"
	.string "ノックは したかね?$"

SSTidalRooms_Text_ThomasDefeat:
	.string "負けても\n"
	.string "慌てず 騒がず$"

SSTidalRooms_Text_ThomasPostBattle:
	.string "どんな ときでも 取り乱さないのが\n"
	.string "紳士の 身だしなみ だよ$"

SSTidalRooms_Text_JedIntro:
	.string "ジン『ちょっと 恥ずかしいけど\n"
	.string "ぼくたちの ラブラブ パワー 見せようかな$"

SSTidalRooms_Text_JedDefeat:
	.string "ジン『はぁ……$"

SSTidalRooms_Text_JedPostBattle:
	.string "ジン『ぼくたちの ラブラブ パワーでも\n勝てないのは 初めて だよ!\l君は すごい トレーナー なんだね!$"

SSTidalRooms_Text_JedNotEnoughMons:
	.string "ジン『ポケモン 一匹?\n"
	.string "それだと 寂しくないか?$"

SSTidalRooms_Text_LeaIntro:
	.string "カホ『ちょっと 恥ずかしいけど\n"
	.string "二人の ラブラブ パワー 見せてあげる!$"

SSTidalRooms_Text_LeaDefeat:
	.string "カホ『やん!$"

SSTidalRooms_Text_LeaPostBattle:
	.string "カホ『二人の ラブラブ パワーでも\n"
	.string "勝てない だなんて\l"
	.string "あなた すごい トレーナー なのね!$"

SSTidalRooms_Text_LeaNotEnoughMons:
	.string "カホ『勝負 したかったのに……\nポケモン 2匹 いないのね……$"

SSTidalRooms_Text_GarretIntro:
	.string "キミ ちょうど いいところに 来たね!\p"
	.string "ボク たいくつで たまらないんだ\n"
	.string "ちょっと 楽しませて くれよ$"

SSTidalRooms_Text_GarretDefeat:
	.string "……もう いいよ$"

SSTidalRooms_Text_GarretPostBattle:
	.string "パパに たのんで ボク せんようの\n"
	.string "ヨットを 買ってもらおうかな?\l"
	.string "ポケモンと 一緒に 乗れる ヨット!$"

SSTidalRooms_Text_NaomiIntro:
	.string "あら かわいい トレーナーさん\n"
	.string "お茶に なさる?\l"
	.string "それとも 勝負 かしら?$"

SSTidalRooms_Text_NaomiDefeat:
	.string "活発で いらっしゃるのね$"

SSTidalRooms_Text_NaomiPostBattle:
	.string "優雅な 客船で\n世界 一周も よろしいけど……\p連絡船で のんびり\nホウエンを 見るのも 素敵 ですわ$"

SSTidalRooms_Text_NotSuspiciousTakeThis:
	.string "わたし 怪しく ないです!\n"
	.string "だから これを あなたに あげます!\p"
	.string "別に 誰か から\n"
	.string "横取りした モノじゃ ないです!\l"
	.string "安心 して 使って ください!$"

SSTidalRooms_Text_ExplainSnatch:
	.string "横取り という 技は\n"
	.string "相手が 使おうとする 技を\l"
	.string "自分で 使って しまうのです!$"

