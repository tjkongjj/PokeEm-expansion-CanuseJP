DewfordTown_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DewfordTown_Gym_OnTransition
	.byte 0

DewfordTown_Gym_OnTransition:
	call DewfordTown_Gym_EventScript_SetFlashLevel
	end

DewfordTown_Gym_EventScript_SetFlashLevel::
	goto_if_defeated TRAINER_BRAWLY_1, DewfordTown_Gym_EventScript_SetLightsOn
	call DewfordTown_Gym_EventScript_CountTrainersDefeated
	copyvar VAR_0x8001, VAR_0x8000
	goto_if_eq VAR_0x8000, 0, DewfordTown_Gym_EventScript_SetFlashLevel7
	goto_if_eq VAR_0x8000, 1, DewfordTown_Gym_EventScript_SetFlashLevel6
	goto_if_eq VAR_0x8000, 2, DewfordTown_Gym_EventScript_SetFlashLevel5
	goto_if_eq VAR_0x8000, 3, DewfordTown_Gym_EventScript_SetFlashLevel4
	goto_if_eq VAR_0x8000, 4, DewfordTown_Gym_EventScript_SetFlashLevel3
	goto_if_eq VAR_0x8000, 5, DewfordTown_Gym_EventScript_SetFlashLevel2
	goto DewfordTown_Gym_EventScript_SetFlashLevel1

DewfordTown_Gym_EventScript_SetLightsOn::
	setflashlevel 0
	return

@ Brightest
DewfordTown_Gym_EventScript_SetFlashLevel1::
	setflashlevel 1
	return

DewfordTown_Gym_EventScript_SetFlashLevel2::
	setflashlevel 2
	return

DewfordTown_Gym_EventScript_SetFlashLevel3::
	setflashlevel 3
	return

DewfordTown_Gym_EventScript_SetFlashLevel4::
	setflashlevel 4
	return

DewfordTown_Gym_EventScript_SetFlashLevel5::
	setflashlevel 5
	return

DewfordTown_Gym_EventScript_SetFlashLevel6::
	setflashlevel 6
	return

@ Darkest
DewfordTown_Gym_EventScript_SetFlashLevel7::
	setflashlevel 7
	return

DewfordTown_Gym_EventScript_BrightenRoom::
	call DewfordTown_Gym_EventScript_CountTrainersDefeated
	nop1
	goto_if_eq VAR_0x8000, VAR_0x8001, DewfordTown_Gym_EventScript_NoLightChange
	copyvar VAR_0x8001, VAR_0x8000
	goto_if_eq VAR_0x8000, 1, DewfordTown_Gym_EventScript_AnimateFlash1Trainer
	goto_if_eq VAR_0x8000, 2, DewfordTown_Gym_EventScript_AnimateFlash2Trainers
	goto_if_eq VAR_0x8000, 3, DewfordTown_Gym_EventScript_AnimateFlash3Trainers
	goto_if_eq VAR_0x8000, 4, DewfordTown_Gym_EventScript_AnimateFlash4Trainers
	goto_if_eq VAR_0x8000, 5, DewfordTown_Gym_EventScript_AnimateFlash5Trainers
	goto_if_eq VAR_0x8000, 6, DewfordTown_Gym_EventScript_AnimateFlash6Trainers

DewfordTown_Gym_EventScript_NoLightChange::
	return

@ NOTE: A little confusingly, a larger animateflash param value is a smaller flash radius
DewfordTown_Gym_EventScript_AnimateFlash1Trainer::
	playse SE_SWITCH
	animateflash 6
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlash2Trainers::
	playse SE_SWITCH
	animateflash 5
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlash3Trainers::
	playse SE_SWITCH
	animateflash 4
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlash4Trainers::
	playse SE_SWITCH
	animateflash 3
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlash5Trainers::
	playse SE_SWITCH
	animateflash 2
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlash6Trainers::
	playse SE_SWITCH
	animateflash 1
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlashFullBrightness::
	playse SE_SWITCH
	animateflash 0
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_CountTrainersDefeated::
	setvar VAR_0x8000, 0
	goto_if_not_defeated TRAINER_TAKAO, DewfordTown_Gym_EventScript_CheckJocelyn
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_CheckJocelyn::
	goto_if_not_defeated TRAINER_JOCELYN, DewfordTown_Gym_EventScript_CheckLaura
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_CheckLaura::
	goto_if_not_defeated TRAINER_LAURA, DewfordTown_Gym_EventScript_CheckBrenden
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_CheckBrenden::
	goto_if_not_defeated TRAINER_BRENDEN, DewfordTown_Gym_EventScript_CheckCristian
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_CheckCristian::
	goto_if_not_defeated TRAINER_CRISTIAN, DewfordTown_Gym_EventScript_CheckLilith
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_CheckLilith::
	goto_if_not_defeated TRAINER_LILITH, DewfordTown_Gym_EventScript_StopCountingTrainers
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_StopCountingTrainers::
	return

DewfordTown_Gym_EventScript_Brawly::
	trainerbattle_single TRAINER_BRAWLY_1, DewfordTown_Gym_Text_BrawlyIntro, DewfordTown_Gym_Text_BrawlyDefeat, DewfordTown_Gym_EventScript_BrawlyDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, DewfordTown_Gym_EventScript_BrawlyRematch
	goto_if_unset FLAG_RECEIVED_TM_BULK_UP, DewfordTown_Gym_EventScript_GiveBulkUp2
	goto_if_unset FLAG_RECEIVED_Z_POWER_RING, DewfordTown_Gym_EventScript_GiveZPowerRing2
	goto_if_unset FLAG_RECEIVED_FIGHTINIUM_Z, DewfordTown_Gym_EventScript_GiveFightiniumZ2
	goto_if_unset FLAG_RECEIVED_CRYSTAL_CASE, DewfordTown_Gym_EventScript_GiveCrystalCase2
	msgbox DewfordTown_Gym_Text_BrawlyPostBattle, MSGBOX_DEFAULT
	release
	end

DewfordTown_Gym_EventScript_BrawlyDefeated::
	call DewfordTown_Gym_EventScript_AnimateFlashFullBrightness
	message DewfordTown_Gym_Text_ReceivedKnuckleBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox DewfordTown_Gym_Text_KnuckleBadgeInfoTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_DEWFORD_GYM
	setflag FLAG_BADGE02_GET
	addvar VAR_PETALBURG_GYM_STATE, 1
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	setvar VAR_0x8008, 2
	call Common_EventScript_SetGymTrainers
	call DewfordTown_Gym_EventScript_GiveBulkUp
	call DewfordTown_Gym_EventScript_GiveZPowerRing
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox DewfordTown_Gym_Text_RegisteredBrawly, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_BRAWLY_MATCH_CALL
	setvar VAR_ROXANNE_CALL_STEP_COUNTER, 0
	setflag FLAG_ENABLE_ROXANNE_FIRST_CALL
	release
	end

DewfordTown_Gym_EventScript_GiveBulkUp::
	giveitem ITEM_TM_BULK_UP
	goto_if_eq VAR_RESULT, 0, Common_EventScript_BagIsFull
	msgbox DewfordTown_Gym_Text_ExplainBulkUp, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_BULK_UP
	return

DewfordTown_Gym_EventScript_GiveBulkUp2:
	giveitem ITEM_TM_BULK_UP
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	msgbox DewfordTown_Gym_Text_ExplainBulkUp, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_BULK_UP
	release
	end

DewfordTown_Gym_EventScript_GiveZPowerRing::
	goto_if_set FLAG_RECEIVED_Z_POWER_RING, DewfordTown_Gym_EventScript_GiveFightiniumZ
	msgbox DewfordTown_Gym_Text_ExplainZPowerRing, MSGBOX_DEFAULT
	giveitem ITEM_Z_POWER_RING
	goto_if_eq VAR_RESULT, 0, Common_EventScript_BagIsFull
	setflag FLAG_RECEIVED_Z_POWER_RING
DewfordTown_Gym_EventScript_GiveFightiniumZ::
	goto_if_set FLAG_RECEIVED_FIGHTINIUM_Z, DewfordTown_Gym_EventScript_GiveCrystalCase
	giveitem ITEM_FIGHTINIUM_Z
	goto_if_eq VAR_RESULT, 0, Common_EventScript_BagIsFull
	setflag FLAG_RECEIVED_FIGHTINIUM_Z
DewfordTown_Gym_EventScript_GiveCrystalCase::
	goto_if_set FLAG_RECEIVED_CRYSTAL_CASE, DewfordTown_Gym_EventScript_GiveZPowerRingReturn
	giveitem ITEM_TM_CASE
	goto_if_eq VAR_RESULT, 0, Common_EventScript_BagIsFull
	setflag FLAG_RECEIVED_CRYSTAL_CASE
DewfordTown_Gym_EventScript_GiveZPowerRingReturn::
	return

DewfordTown_Gym_EventScript_GiveZPowerRing2::
	msgbox DewfordTown_Gym_Text_ExplainZPowerRing, MSGBOX_DEFAULT
	giveitem ITEM_Z_POWER_RING
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_Z_POWER_RING
	giveitem ITEM_FIGHTINIUM_Z
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_FIGHTINIUM_Z
	giveitem ITEM_TM_CASE
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_CRYSTAL_CASE
	release
	end

DewfordTown_Gym_EventScript_GiveFightiniumZ2::
	giveitem ITEM_FIGHTINIUM_Z
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_FIGHTINIUM_Z
	giveitem ITEM_TM_CASE
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_CRYSTAL_CASE
	release
	end

DewfordTown_Gym_EventScript_GiveCrystalCase2::
	giveitem ITEM_TM_CASE
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_CRYSTAL_CASE
	release
	end

DewfordTown_Gym_EventScript_BrawlyRematch::
	trainerbattle_rematch TRAINER_BRAWLY_1, DewfordTown_Gym_Text_BrawlyPreRematch, DewfordTown_Gym_Text_BrawlyRematchDefeat
	msgbox DewfordTown_Gym_Text_BrawlyPostRematch, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_Takao::
	trainerbattle_single TRAINER_TAKAO, DewfordTown_Gym_Text_TakaoIntro, DewfordTown_Gym_Text_TakaoDefeat, DewfordTown_Gym_EventScript_TakaoBrightenRoom
	msgbox DewfordTown_Gym_Text_TakaoPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_TakaoBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_Jocelyn::
	trainerbattle_single TRAINER_JOCELYN, DewfordTown_Gym_Text_JocelynIntro, DewfordTown_Gym_Text_JocelynDefeat, DewfordTown_Gym_EventScript_JocelynBrightenRoom
	msgbox DewfordTown_Gym_Text_JocelynPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_JocelynBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_Laura::
	trainerbattle_single TRAINER_LAURA, DewfordTown_Gym_Text_LauraIntro, DewfordTown_Gym_Text_LauraDefeat, DewfordTown_Gym_EventScript_LauraBrightenRoom
	msgbox DewfordTown_Gym_Text_LauraPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_LauraBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_Brenden::
	trainerbattle_single TRAINER_BRENDEN, DewfordTown_Gym_Text_BrendenIntro, DewfordTown_Gym_Text_BrendenDefeat, DewfordTown_Gym_EventScript_BrendenBrightenRoom
	msgbox DewfordTown_Gym_Text_BrendenPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_BrendenBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_Cristian::
	trainerbattle_single TRAINER_CRISTIAN, DewfordTown_Gym_Text_CristianIntro, DewfordTown_Gym_Text_CristianDefeat, DewfordTown_Gym_EventScript_CristianBrightenRoom
	msgbox DewfordTown_Gym_Text_CristianPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_CristianBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_Lilith::
	trainerbattle_single TRAINER_LILITH, DewfordTown_Gym_Text_LilithIntro, DewfordTown_Gym_Text_LilithDefeat, DewfordTown_Gym_EventScript_LilithBrightenRoom
	msgbox DewfordTown_Gym_Text_LilithPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_LilithBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_DEWFORD_GYM, DewfordTown_Gym_EventScript_GymGuidePostVictory
	msgbox DewfordTown_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

DewfordTown_Gym_EventScript_GymGuidePostVictory::
	msgbox DewfordTown_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

DewfordTown_Gym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE02_GET, DewfordTown_Gym_EventScript_GymStatueCertified
	goto DewfordTown_Gym_EventScript_GymStatue
	end

DewfordTown_Gym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE02_GET, DewfordTown_Gym_EventScript_GymStatueCertified
	goto DewfordTown_Gym_EventScript_GymStatue
	end

DewfordTown_Gym_EventScript_GymStatueCertified::
	msgbox DewfordTown_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

DewfordTown_Gym_EventScript_GymStatue::
	msgbox DewfordTown_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

DewfordTown_Gym_Text_GymGuideAdvice:
	.string "元気 しとぉや!!\n"
	.string "{JPN}チャンピオンを 目指す {PLAYER}!!\p"
	.string "{JPN}ムロタウン ジムの リーダー トウキは\n"
	.string "{JPN}かくとうタイプ ポケモンの 使い手だ!\p"
	.string "{JPN}ノーマルタイプで 向かうと\n"
	.string "{JPN}厳しぃー 一撃を 食らうから\l"
	.string "{JPN}気を 付けたほうが いいぞ!\p"
	.string "{JPN}しかも! この ジムの 中は\n"
	.string "{JPN}海の底 みたいに 暗いんだ!\p"
	.string "{JPN}でも! トレーナーを 一人 倒すごとに\n"
	.string "{JPN}だんだん 明るく なって いくぞ!\p"
	.string "{JPN}じゃ 気張ってこォー!!$"

DewfordTown_Gym_Text_GymGuidePostVictory:
	.string "うおォ! 随分 明るく なったな!\p"
	.string "{JPN}君の 未来も 明るいぞ!$"

DewfordTown_Gym_Text_TakaoIntro:
	.string "力 こそ 正義っ!\n"
	.string "{JPN}ドリャーッ!!$"

DewfordTown_Gym_Text_TakaoDefeat:
	.string "力不足 だった……!$"

DewfordTown_Gym_Text_TakaoPostBattle:
	.string "柔 よく 剛を 制す!\n"
	.string "{JPN}見事な 戦いぶり だった!$"

DewfordTown_Gym_Text_JocelynIntro:
	.string "トウキさまと 戦うまでも ないわ!\n"
	.string "{JPN}わたしが 倒して あげる!$"

DewfordTown_Gym_Text_JocelynDefeat:
	.string "まさか……\n"
	.string "{JPN}こんなに 簡単に やられるなんて$"

DewfordTown_Gym_Text_JocelynPostBattle:
	.string "この 負けを 無駄に しないため\n"
	.string "{JPN}もっと 特訓 する!\p"
	.string "{JPN}そして いつかは ジムリーダーに……\p"
	.string "{JPN}いえ ポケモンリーグの\n"
	.string "{JPN}チャンピオンに なるわよ!$"

DewfordTown_Gym_Text_LauraIntro:
	.string "あたしを 甘く 見ない ことね!\n"
	.string "{JPN}泣いても 知らないわよ!$"

DewfordTown_Gym_Text_LauraDefeat:
	.string "わぁーーーん!\n"
	.string "{JPN}負けたーーーっ!$"

DewfordTown_Gym_Text_LauraPostBattle:
	.string "暗闇の 中で 戦うことで\n"
	.string "{JPN}心を 鍛えるの\p"
	.string "{JPN}でも 真っ暗 だから\n"
	.string "{JPN}トウキさまの お顔を 見られない……$"

DewfordTown_Gym_Text_LilithIntro:
	.string "うふふ……!\n"
	.string "{JPN}暗くて 迷っているの かな?$"

DewfordTown_Gym_Text_LilithDefeat:
	.string "何よ もう\n"
	.string "{JPN}知らない!$"

DewfordTown_Gym_Text_LilithPostBattle:
	.string "あなた なんて このまま 迷って\n"
	.string "{JPN}入り口に 戻っちゃえば いーのよ!$"

DewfordTown_Gym_Text_BrendenIntro:
	.string "海の 男の 意地を\n"
	.string "{JPN}見せつけて やるぜぃ!$"

DewfordTown_Gym_Text_BrendenDefeat:
	.string "どうしたぃ!\n"
	.string "{JPN}俺と した ことが……$"

DewfordTown_Gym_Text_BrendenPostBattle:
	.string "おう! あんたなら\n"
	.string "{JPN}ジムリーダーに 挑むに 相応しいぜぃ!$"

DewfordTown_Gym_Text_CristianIntro:
	.string "ここを 通る なら\n"
	.string "{JPN}この わしを 倒してから じゃ!$"

DewfordTown_Gym_Text_CristianDefeat:
	.string "むうーん!\n"
	.string "{JPN}凄く 強い……!$"

DewfordTown_Gym_Text_CristianPostBattle:
	.string "わしの 負けじゃ!\n"
	.string "{JPN}頑張って バッジ 取ってこいよ!$"

DewfordTown_Gym_Text_BrawlyIntro:
	.string "ボクは ムロ ポケモンジム\n"
	.string "{JPN}リーダーの トウキ!\p"
	.string "{JPN}この 辺りの\n"
	.string "{JPN}激しい 波に 揉まれ……\p"
	.string "{JPN}暗い 洞窟で\n"
	.string "{JPN}修行 して いるのさ!\p"
	.string "{JPN}ボクに 挑戦 しよう という\n"
	.string "{JPN}キミの 実力……\l"
	.string "{JPN}どれほどの ものか 見せて もらうよ!$"

DewfordTown_Gym_Text_BrawlyDefeat:
	.string "ううーん 予想 していたより\n"
	.string "{JPN}キミは ビッグウェーブ!\p"
	.string "{JPN}分かった!\n"
	.string "{JPN}この バッジを 持っていきな!$"

DewfordTown_Gym_Text_ReceivedKnuckleBadge:
	.string "{PLAYER}は トウキから\n"
	.string "{JPN}ナックルバッジを もらった!$"

DewfordTown_Gym_Text_KnuckleBadgeInfoTakeThis:
	.string "ナックルバッジには\n"
	.string "{JPN}レベル30までの ポケモンなら\l"
	.string "{JPN}人から もらった ポケモンでも\l"
	.string "{JPN}素直に する 効果が ある!\p"
	.string "{JPN}それに 戦って いなくても\n"
	.string "{JPN}秘伝技の フラッシュを 使える!\p"
	.string "{JPN}この わざマシン\n"
	.string "{JPN}良かったら 使いな!$"

DewfordTown_Gym_Text_ExplainBulkUp:
	.string "その わざマシン08 には\n"
	.string "{JPN}ビルドアップが 入っている!\p"
	.string "{JPN}攻撃力と 防御力を\n"
	.string "{JPN}上げる 技 なのさ!\p"
	.string "{JPN}…… …… ……$"

DewfordTown_Gym_Text_ExplainZPowerRing:
	.string "ボクが 使っていた Z技は\n"
	.string "{JPN}この Zパワーリングが あれば\l"
	.string "{JPN}キミにも 使えるのさ!\p"
	.string "{JPN}クリスタルケースは Zクリスタルを\n"
	.string "{JPN}保存する 便利な ケースだよ!$"

DewfordTown_Gym_Text_RegisteredBrawly:
	.string "ジムリーダー トウキを\n"
	.string "{JPN}ポケナビに 登録 した!$"

DewfordTown_Gym_Text_BrawlyPostBattle:
	.string "キミの 才能は\n"
	.string "{JPN}いつの日か 大きな 波と なって\p"
	.string "{JPN}ポケモン トレーナーたちの 間に\n"
	.string "{JPN}驚きの 嵐を 巻き起こすだろう!$"

DewfordTown_Gym_Text_GymStatue:
	.string "ムロタウン ポケモンジム$"

DewfordTown_Gym_Text_GymStatueCertified:
	.string "ムロタウン ポケモンジム\p"
	.string "{JPN}トウキ 認定 トレーナー!\n"
	.string "{JPN}{PLAYER}$"

DewfordTown_Gym_Text_BrawlyPreRematch:
	.string "トウキ『波というのは 一度 引いても\n"
	.string "{JPN}いつか 必ず 浜辺に 戻ってくる\p"
	.string "{JPN}キミほどの ビッグウェーブだ\n"
	.string "{JPN}きっと また 来ると 思っていたよ!\p"
	.string "{JPN}さあ どれほど 高さを 増したのか\n"
	.string "{JPN}ボクに 見せてくれ!$"

DewfordTown_Gym_Text_BrawlyRematchDefeat:
	.string "わーおっ!\n"
	.string "{JPN}キミに 飲み込まれそうだ!$"

DewfordTown_Gym_Text_BrawlyPostRematch:
	.string "トウキ『やっぱり ポケモン 勝負は\n"
	.string "{JPN}底が 見えないほど 深く 広い!\l"
	.string "{JPN}まるで ホウエンの 海の ようだね!$"

DewfordTown_Gym_Text_BrawlyRematchNeedTwoMons:
	.string "トウキ『波というのは 一度 引いても\n"
	.string "{JPN}いつか 必ず 浜辺に 戻ってくる\p"
	.string "{JPN}キミほどの ビッグウェーブだ\n"
	.string "{JPN}きっと また 来ると 思っていたよ!\p"
	.string "{JPN}……あれ? 戦える ポケモンを\n"
	.string "{JPN}1匹しか 持っていないんだね\p"
	.string "{JPN}済まないけど 2匹 以上の\n"
	.string "{JPN}ポケモンを 持って また 来てくれよ$"
