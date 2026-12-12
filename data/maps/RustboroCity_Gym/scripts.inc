RustboroCity_Gym_MapScripts::
	.byte 0

RustboroCity_Gym_EventScript_Roxanne::
	trainerbattle_single TRAINER_ROXANNE_1, RustboroCity_Gym_Text_RoxanneIntro, RustboroCity_Gym_Text_RoxanneDefeat, RustboroCity_Gym_EventScript_RoxanneDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, RustboroCity_Gym_EventScript_RoxanneRematch
	goto_if_unset FLAG_RECEIVED_TM_ROCK_TOMB, RustboroCity_Gym_EventScript_GiveRockTomb
	msgbox RustboroCity_Gym_Text_RoxannePostBattle, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_RoxanneDefeated::
	message RustboroCity_Gym_Text_ReceivedStoneBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox RustboroCity_Gym_Text_StoneBadgeInfoTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_RUSTBORO_GYM
	setflag FLAG_BADGE01_GET
	setvar VAR_RUSTBORO_CITY_STATE, 1
	addvar VAR_PETALBURG_GYM_STATE, 1
	setvar VAR_0x8008, 1
	call Common_EventScript_SetGymTrainers
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	goto RustboroCity_Gym_EventScript_GiveRockTomb
	end

RustboroCity_Gym_EventScript_GiveRockTomb::
	giveitem ITEM_TM_ROCK_TOMB
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_ROCK_TOMB
	msgbox RustboroCity_Gym_Text_ExplainRockTomb, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_RoxanneRematch::
	trainerbattle_rematch_double TRAINER_ROXANNE_1, RustboroCity_Gym_Text_RoxannePreRematch, RustboroCity_Gym_Text_RoxanneRematchDefeat, RustboroCity_Gym_Text_RoxanneRematchNeedTwoMons
	msgbox RustboroCity_Gym_Text_RoxannePostRematch, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_Josh::
	trainerbattle_single TRAINER_JOSH, RustboroCity_Gym_Text_JoshIntro, RustboroCity_Gym_Text_JoshDefeat
	msgbox RustboroCity_Gym_Text_JoshPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_Tommy::
	trainerbattle_single TRAINER_TOMMY, RustboroCity_Gym_Text_TommyIntro, RustboroCity_Gym_Text_TommyDefeat
	msgbox RustboroCity_Gym_Text_TommyPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_Marc::
	trainerbattle_single TRAINER_MARC, RustboroCity_Gym_Text_MarcIntro, RustboroCity_Gym_Text_MarcDefeat
	msgbox RustboroCity_Gym_Text_MarcPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_RUSTBORO_GYM, RustboroCity_Gym_EventScript_GymGuidePostVictory
	msgbox RustboroCity_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_GymGuidePostVictory::
	msgbox RustboroCity_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE01_GET, RustboroCity_Gym_EventScript_GymStatueCertified
	goto RustboroCity_Gym_EventScript_GymStatue
	end

RustboroCity_Gym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE01_GET, RustboroCity_Gym_EventScript_GymStatueCertified
	goto RustboroCity_Gym_EventScript_GymStatue
	end

RustboroCity_Gym_EventScript_GymStatueCertified::
	msgbox RustboroCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

RustboroCity_Gym_EventScript_GymStatue::
	msgbox RustboroCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

RustboroCity_Gym_EventScript_RegisterRoxanne::
	lockall
	pokenavcall RustboroCity_Gym_Text_RoxanneRegisterCall
	waitmessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox RustboroCity_Gym_Text_RegisteredRoxanne, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_ROXANNE_MATCH_CALL
	clearflag FLAG_ENABLE_ROXANNE_FIRST_CALL
	releaseall
	end

RustboroCity_Gym_Text_GymGuideAdvice:
	.string "元気 しとぉや!!\pいきなり だが 君ぃ!\nチャンピオンを 目指して みないか!\p僕は トレーナー じゃないけど\n勝つ ために ばっちり\lアドバイス できる!\pよし 決まった! 一緒に\nポケモン チャンピオン 目指そう!\pトレーナーの 目的 といえば\nジムバッジを 集めること だろう\lだが ジムリーダーは 手強い!\pそこで 僕の 出番 というわけだ!\n君に ばっちり アドバイス するよ!\pここの ジムリーダー ツツジは\n岩タイプの ポケモンの 使い手!\p岩タイプは 頑丈 だけど\n水タイプや 草タイプの\l攻撃は 苦手 なんだよ!\pジムリーダーに 勝てたら\nまた 僕に 話しかけて くれよ!\pじゃ 気張ってこォー!!"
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
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

RustboroCity_Gym_Text_GymGuidePostVictory:
	.string "うおォ! 見事な 勝利!!\n僕の 応援が よかったのか!?\pよし! 君の\nトレーナーカードを 見たまえ!\pさっき 手に入れた ストーンバッジが\nきちんと 記録 されている だろう\pつまり……\p君は チャンピオンへの 階段を\n一歩 登ったんだ!\pごったましィー!!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

RustboroCity_Gym_Text_JoshIntro:
	.string "ジム トレーナーを なめるなよ!\n実力の 違いを 見せてやる!"
	.string "$"

RustboroCity_Gym_Text_JoshDefeat:
	.string "実力が 違いすぎた……!$"

RustboroCity_Gym_Text_JoshPostBattle:
	.string "岩タイプの おそろしさ\nまだまだ こんな ものじゃない!"
	.string "$"

RustboroCity_Gym_Text_TommyIntro:
	.string "ボクに 勝てる 実力が ないと\nツツジさん には ぜったい かなわないよ!"
	.string "$"

RustboroCity_Gym_Text_TommyDefeat:
	.string "すごい 実力だ!$"

RustboroCity_Gym_Text_TommyPostBattle:
	.string "ツツジさんは ボクの すうばい 強い!\nゆだん しない ほうが いいよ!"
	.string "$"

RustboroCity_Gym_Text_MarcIntro:
	.string "こんな 町中 でも\n岩タイプで 大暴れだ!"
	.string "$"

RustboroCity_Gym_Text_MarcDefeat:
	.string "おおーっ!\n勢いの いい 挑戦者 だな!"
	.string "$"

RustboroCity_Gym_Text_MarcPostBattle:
	.string "若くして 岩タイプに\n目を つける なんて\lうちの ジムリーダーは センスが いいぜ!"
	.string ""
	.string "$"

RustboroCity_Gym_Text_RoxanneIntro:
	.string "わたくし カナズミ ポケモンジム\nリーダーの ツツジ といいます\pトレーナーズ スクールで\n学んだこと 勝負に 生かしたくて\lジムリーダーに なったの\pあなた どのような ポケモンで\nどんなふうに 戦うのか\lわたくしに 教えて くださるかしら?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

RustboroCity_Gym_Text_RoxanneDefeat:
	.string "わたくし 負けたのね……\pもっと 多くの ことを\n学ぶ 必要が あるみたい……\p分かりましたわ\pポケモンリーグの 決まりでは\nジムリーダーに 勝った トレーナーに\lこれを 渡すことに なっています\pどうぞ ポケモンリーグ 公認の\nストーンバッジ 受け取って ください"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

RustboroCity_Gym_Text_ReceivedStoneBadge:
	.string "{PLAYER}は ツツジから\nストーンバッジを もらった!$"

RustboroCity_Gym_Text_StoneBadgeInfoTakeThis:
	.string "ストーンバッジ には あなたの\nポケモンの 攻撃力を\l高める 効果が あるの\pあと 戦っていない ときでも\nひでんわざの いあいぎり が\l使えるようにも なるわ\pそれから……\nこれも 持っていって ください"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

RustboroCity_Gym_Text_ExplainRockTomb:
	.string "その わざマシン39の 中には\nがんせきふうじが 入っているわ\p岩を 相手に 向かって 落として\nダメージを 与える だけでなくて\l素早さも 下げる 技 なの\pちなみに\nわざマシンを 使えば ポケモンに\l一瞬で 技を 教えられるの\pただし 使い捨て だから\n使うときは よく 考えてね"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

RustboroCity_Gym_Text_RoxannePostBattle:
	.string "それだけ 強いなら\nほかの ポケモンジムにも\l挑戦 したら どうかしら?\p多くの トレーナーと\n勝負を することで\l様々なこと 学べるはずよ"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

RustboroCity_Gym_Text_GymStatue:
	.string "カナズミシティ ポケモンジム$"

RustboroCity_Gym_Text_GymStatueCertified:
	.string "カナズミシティ ポケモンジム\pツツジ 認定 トレーナー!\n{PLAYER}"
	.string ""
	.string "$"

RustboroCity_Gym_Text_RoxanneRegisterCall:
	.string "{JPN}…… …… ……\n…… …… …… ピッ!\pツツジ『あっ {PLAYER}さん ですか?\nわたくし カナズミの ツツジです!\pトウキさんから 聞きましたよぉ\nあなた すごい 勢いで\l勝ち進んで いるらしい ですね!\pこちらも 負けっぱなしでは いられません\nもう一度 ジムを 鍛え直して\lいつかまた 挑戦を 受けますよ!\pその日が 来るのを\nどうぞ 待っていて くださいね!\p…… …… ……\n…… …… …… ツー"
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
	.string ""
	.string "$"

RustboroCity_Gym_Text_RegisteredRoxanne:
	.string "ジムリーダー ツツジを\nポケナビに 登録 した!"
	.string "$"

RustboroCity_Gym_Text_RoxannePreRematch:
	.string "ツツジ『また お目にかかれましたね\nジムリーダーの ツツジ です\pあれから お互いに\nいくつもの 勝負を 経験し\lどれほど 強く なれたのか……\pさあ お手合わせ 願います!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

RustboroCity_Gym_Text_RoxanneRematchDefeat:
	.string "くうぅ……\nまたしても わたくしの 負け……"
	.string "$"

RustboroCity_Gym_Text_RoxannePostRematch:
	.string "ツツジ『まだまだ ポケモン 勝負は\n学ぶことが たくさん あるのですね\pわたくし…… ポケモン 勝負が\nますます 好きに なりましたよ!"
	.string ""
	.string ""
	.string "$"

RustboroCity_Gym_Text_RoxanneRematchNeedTwoMons:
	.string "ツツジ『また お目にかかれましたね\nジムリーダーの ツツジ です\pあれから お互いに\nいくつもの 勝負を 経験し\lどれほど 強く なれたのか……\p……あら? 戦える ポケモンを\n1匹しか 持っていませんね\pどうぞ 2匹 以上の\nポケモンを 持って きてください"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"
