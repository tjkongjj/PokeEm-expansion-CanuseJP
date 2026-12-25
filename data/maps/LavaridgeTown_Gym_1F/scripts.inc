LavaridgeTown_Gym_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LavaridgeTown_Gym_1F_OnTransition
	.byte 0

LavaridgeTown_Gym_1F_OnTransition:
	call LavaridgeTown_Gym_1F_EventScript_SetTrainerTempVars
	call LavaridgeTown_Gym_1F_EventScript_CheckBuryTrainers
	end

@ Unclear where/if these temp vars are getting checked
LavaridgeTown_Gym_1F_EventScript_SetTrainerTempVars::
	setvar VAR_TEMP_B, 0
	setvar VAR_TEMP_C, 0
	setvar VAR_TEMP_D, 0
	setvar VAR_TEMP_E, 0
	setvar VAR_TEMP_F, 0
	goto_if_defeated TRAINER_COLE, LavaridgeTown_Gym_1F_EventScript_SetGeraldTempVar
	setvar VAR_TEMP_B, 1
LavaridgeTown_Gym_1F_EventScript_SetGeraldTempVar::
	goto_if_defeated TRAINER_GERALD, LavaridgeTown_Gym_1F_EventScript_SetAxleTempVar
	setvar VAR_TEMP_C, 1
LavaridgeTown_Gym_1F_EventScript_SetAxleTempVar::
	goto_if_defeated TRAINER_AXLE, LavaridgeTown_Gym_1F_EventScript_SetDanielleTempVar
	setvar VAR_TEMP_D, 1
LavaridgeTown_Gym_1F_EventScript_SetDanielleTempVar::
	goto_if_defeated TRAINER_DANIELLE, LavaridgeTown_Gym_1F_EventScript_EndSetTrainerTempVars
	setvar VAR_TEMP_E, 1
LavaridgeTown_Gym_1F_EventScript_EndSetTrainerTempVars::
	return

LavaridgeTown_Gym_1F_EventScript_CheckBuryTrainers::
	goto_if_defeated TRAINER_COLE, LavaridgeTown_Gym_1F_EventScript_CheckBuryGerald
	setobjectmovementtype LOCALID_COLE, MOVEMENT_TYPE_BURIED
LavaridgeTown_Gym_1F_EventScript_CheckBuryGerald::
	goto_if_defeated TRAINER_GERALD, LavaridgeTown_Gym_1F_EventScript_CheckBuryAxle
	setobjectmovementtype LOCALID_GERALD, MOVEMENT_TYPE_BURIED
LavaridgeTown_Gym_1F_EventScript_CheckBuryAxle::
	goto_if_defeated TRAINER_AXLE, LavaridgeTown_Gym_1F_EventScript_CheckBuryDanielle
	setobjectmovementtype LOCALID_AXLE, MOVEMENT_TYPE_BURIED
LavaridgeTown_Gym_1F_EventScript_CheckBuryDanielle::
	goto_if_defeated TRAINER_DANIELLE, LavaridgeTown_Gym_1F_EventScript_EndCheckBuryTrainers
	setobjectmovementtype LOCALID_DANIELLE, MOVEMENT_TYPE_BURIED
LavaridgeTown_Gym_1F_EventScript_EndCheckBuryTrainers::
	return

LavaridgeTown_Gym_1F_EventScript_Flannery::
	trainerbattle_single TRAINER_FLANNERY_1, LavaridgeTown_Gym_1F_Text_FlanneryIntro, LavaridgeTown_Gym_1F_Text_FlanneryDefeat, LavaridgeTown_Gym_1F_EventScript_FlanneryDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, LavaridgeTown_Gym_1F_EventScript_FlanneryRematch
	goto_if_unset FLAG_RECEIVED_TM_OVERHEAT, LavaridgeTown_Gym_1F_EventScript_GiveOverheat2
	goto_if_unset FLAG_RECEIVED_DYNAMAX_BAND, LavaridgeTown_Gym_1F_EventScript_GiveDynamaxBand2
	msgbox LavaridgeTown_Gym_1F_Text_FlanneryPostBattle, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Gym_1F_EventScript_FlanneryDefeated::
	message LavaridgeTown_Gym_1F_Text_ReceivedHeatBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox LavaridgeTown_Gym_1F_Text_ExplainHeatBadgeTakeThis, MSGBOX_DEFAULT
	setflag FLAG_WHITEOUT_TO_LAVARIDGE
	setflag FLAG_DEFEATED_LAVARIDGE_GYM
	setflag FLAG_BADGE04_GET
	clearflag FLAG_HIDE_RAID_DENS
	addvar VAR_PETALBURG_GYM_STATE, 1
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	setvar VAR_0x8008, 4
	call Common_EventScript_SetGymTrainers
	setflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLY
	setvar VAR_LAVARIDGE_TOWN_STATE, 1
	call LavaridgeTown_Gym_1F_EventScript_GiveOverheat
	call LavaridgeTown_Gym_1F_EventScript_GiveDynamaxBand
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox LavaridgeTown_Gym_1F_Text_RegisteredFlannery, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_FLANNERY_MATCH_CALL
	release
	end

LavaridgeTown_Gym_1F_EventScript_GiveOverheat2::
	giveitem ITEM_TM_OVERHEAT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox LavaridgeTown_Gym_1F_Text_ExplainOverheat, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_OVERHEAT
	release
	end

LavaridgeTown_Gym_1F_EventScript_GiveOverheat::
	giveitem ITEM_TM_OVERHEAT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox LavaridgeTown_Gym_1F_Text_ExplainOverheat, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_OVERHEAT
	return

LavaridgeTown_Gym_1F_EventScript_GiveDynamaxBand::
	goto_if_set FLAG_RECEIVED_DYNAMAX_BAND, LavaridgeTown_Gym_1F_EventScript_GiveDynamaxBandReturn
	msgbox LavaridgeTown_Gym_1F_Text_ExplainDynamaxBand, MSGBOX_DEFAULT
	giveitem ITEM_DYNAMAX_BAND
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	setflag FLAG_RECEIVED_DYNAMAX_BAND
LavaridgeTown_Gym_1F_EventScript_GiveDynamaxBandReturn::
	return

LavaridgeTown_Gym_1F_EventScript_GiveDynamaxBand2::
	msgbox LavaridgeTown_Gym_1F_Text_ExplainDynamaxBand, MSGBOX_DEFAULT
	giveitem ITEM_DYNAMAX_BAND
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_DYNAMAX_BAND
	release
	end

LavaridgeTown_Gym_1F_EventScript_FlanneryRematch::
	trainerbattle_rematch TRAINER_FLANNERY_1, LavaridgeTown_Gym_1F_Text_FlanneryPreRematch, LavaridgeTown_Gym_1F_Text_FlanneryRematchDefeat
	msgbox LavaridgeTown_Gym_1F_Text_FlanneryPostRematch, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_1F_EventScript_Cole::
	trainerbattle_lavaridge LOCALID_COLE, TRAINER_COLE, LavaridgeTown_Gym_1F_Text_ColeIntro, LavaridgeTown_Gym_1F_Text_ColeDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	end

LavaridgeTown_Gym_EventScript_CheckTrainerScript::
	call LavaridgeTown_Gym_1F_EventScript_SetTrainerTempVars
	release
	special ShouldTryGetTrainerScript
	goto_if_eq VAR_RESULT, 1, EventScript_GotoTrainerScript
	end

LavaridgeTown_Gym_1F_EventScript_Axle::
	trainerbattle_lavaridge LOCALID_AXLE, TRAINER_AXLE, LavaridgeTown_Gym_1F_Text_AxleIntro, LavaridgeTown_Gym_1F_Text_AxleDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_1F_Text_AxlePostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_B1F_EventScript_Keegan::
	trainerbattle_lavaridge LOCALID_KEEGAN, TRAINER_KEEGAN, LavaridgeTown_Gym_B1F_Text_KeeganIntro, LavaridgeTown_Gym_B1F_Text_KeeganDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_B1F_Text_KeeganPostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_1F_EventScript_Danielle::
	trainerbattle_lavaridge LOCALID_DANIELLE, TRAINER_DANIELLE, LavaridgeTown_Gym_1F_Text_DanielleIntro, LavaridgeTown_Gym_1F_Text_DanielleDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_1F_Text_DaniellePostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_1F_EventScript_Gerald::
	trainerbattle_lavaridge LOCALID_GERALD, TRAINER_GERALD, LavaridgeTown_Gym_1F_Text_GeraldIntro, LavaridgeTown_Gym_1F_Text_GeraldDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_1F_Text_GeraldPostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_B1F_EventScript_Jace::
	trainerbattle_lavaridge LOCALID_JACE, TRAINER_JACE, LavaridgeTown_Gym_B1F_Text_JaceIntro, LavaridgeTown_Gym_B1F_Text_JaceDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_B1F_Text_JacePostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_B1F_EventScript_Jeff::
	trainerbattle_lavaridge LOCALID_JEFF, TRAINER_JEFF, LavaridgeTown_Gym_B1F_Text_JeffIntro, LavaridgeTown_Gym_B1F_Text_JeffDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_B1F_Text_JeffPostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_B1F_EventScript_Eli::
	trainerbattle_lavaridge LOCALID_ELI, TRAINER_ELI, LavaridgeTown_Gym_B1F_Text_EliIntro, LavaridgeTown_Gym_B1F_Text_EliDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_B1F_Text_EliPostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_1F_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, LavaridgeTown_Gym_1F_EventScript_GymGuidePostVictory
	msgbox LavaridgeTown_Gym_1F_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Gym_1F_EventScript_GymGuidePostVictory::
	msgbox LavaridgeTown_Gym_1F_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Gym_1F_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE04_GET, LavaridgeTown_Gym_1F_EventScript_GymStatueCertified
	goto LavaridgeTown_Gym_1F_EventScript_GymStatue
	end

LavaridgeTown_Gym_1F_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE04_GET, LavaridgeTown_Gym_1F_EventScript_GymStatueCertified
	goto LavaridgeTown_Gym_1F_EventScript_GymStatue
	end

LavaridgeTown_Gym_1F_EventScript_GymStatueCertified::
	msgbox LavaridgeTown_Gym_1F_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

LavaridgeTown_Gym_1F_EventScript_GymStatue::
	msgbox LavaridgeTown_Gym_1F_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

LavaridgeTown_Gym_1F_Text_GymGuideAdvice:
	.string "元気 しとぉや!!\nチャンピオンを 目指す {PLAYER}!!\pフエンタウン ジムの リーダー アスナは\nほのおタイプ ポケモンの 使い手だ!\pポケモンに 対する 情熱は\n火山 よりも 激しく あちィ!\pうっかり 近づくと 火傷 するから\n水で 冷やしながら\l気張ってこー な!!$"

LavaridgeTown_Gym_1F_Text_GymGuidePostVictory:
	.string "いやあー あちィ 戦い だった!$"

LavaridgeTown_Gym_1F_Text_ColeIntro:
	.string "あちちちちちっ!\nぷはーっ! 暑かったーっ!$"

LavaridgeTown_Gym_1F_Text_ColeDefeat:
	.string "汗が 目に 染みるぜ……$"

LavaridgeTown_Gym_1F_Text_ColePostBattle:
	.string "{JPN}砂ブロは 血行が 良くなって\n関節の 痛みに 効果的 だぜ!$"

LavaridgeTown_Gym_1F_Text_AxleIntro:
	.string "ストレスを 解消 する\nおれの ひとときを 邪魔 するなーっ!$"

LavaridgeTown_Gym_1F_Text_AxleDefeat:
	.string "アスナさんに 負けてしまえーっ!$"

LavaridgeTown_Gym_1F_Text_AxlePostBattle:
	.string "はあ ふう……\p砂ブロに 長く 入っていると\n結構 疲れちゃう もんだよ……$"

LavaridgeTown_Gym_B1F_Text_KeeganIntro:
	.string "さすがに 疲れてきた ようだね\n砂ブロで 一休み したいだろう?\pだが 気力を 保つ ことも\nトレーナーに 必要な 才能 だよ$"

LavaridgeTown_Gym_B1F_Text_KeeganDefeat:
	.string "火遊びは 怪我のもと だったか……$"

LavaridgeTown_Gym_B1F_Text_KeeganPostBattle:
	.string "君の 力は 本物だ……\nでも リーダー アスナさんは 強いよ!\p甘く 見ていると 大火傷 するぜ!$"

LavaridgeTown_Gym_1F_Text_GeraldIntro:
	.string "おまえの ポケモン\n200度の 熱さに 耐えられるかよ!?$"

LavaridgeTown_Gym_1F_Text_GeraldDefeat:
	.string "燃え方が 足りなかったか……$"

LavaridgeTown_Gym_1F_Text_GeraldPostBattle:
	.string "200度の 熱さ ってのは\n溶岩の 温度!\pおまえの ポケモン おれに 勝てたんだから\n溶岩の 中でも 平気 だろうな!$"

LavaridgeTown_Gym_1F_Text_DanielleIntro:
	.string "えーっと!\nじゃあ 勝負の 相手 しますね!$"

LavaridgeTown_Gym_1F_Text_DanielleDefeat:
	.string "なんて 強いの!?$"

LavaridgeTown_Gym_1F_Text_DaniellePostBattle:
	.string "あたしも アスナさんと 一緒に\n綺麗で 強い トレーナーに なるんだ!$"

LavaridgeTown_Gym_B1F_Text_JaceIntro:
	.string "ほら ほらっ!\n気持ちが 冷めない うちに 行くぜっ!$"

LavaridgeTown_Gym_B1F_Text_JaceDefeat:
	.string "こんなに 暑いのに\nおれの 心が 寒い……$"

LavaridgeTown_Gym_B1F_Text_JacePostBattle:
	.string "そのくらい 闘志を 燃やして いれば\nもしかしたら リーダーにも 勝てるかもな$"

LavaridgeTown_Gym_B1F_Text_JeffIntro:
	.string "見よ この 燃え盛る 炎を!\nオレの 勝利を 予言して いるのだ!$"

LavaridgeTown_Gym_B1F_Text_JeffDefeat:
	.string "おかしいなあ$"

LavaridgeTown_Gym_B1F_Text_JeffPostBattle:
	.string "いいもんね! オレなんて\n焚き火の 上を 裸足で 走れるぜ!\p…… おまえは 真似 するなよ$"

LavaridgeTown_Gym_B1F_Text_EliIntro:
	.string "山の 中でも 特に\n火山が 大好き でして……$"

LavaridgeTown_Gym_B1F_Text_EliDefeat:
	.string "あれよ あれよと 言う間に\n負けちまった わけでして$"

LavaridgeTown_Gym_B1F_Text_EliPostBattle:
	.string "アスナさんの 強さに 惚れて\nわしは ここに いるわけ でして……\lへへへへ$"

LavaridgeTown_Gym_1F_Text_FlanneryIntro:
	.string "ようこそ ……じゃなくて\pよくぞ ここまで 来た ものだな!\pわたしは ここの ジムリーダーを\n務めさせて いただく ……じゃなくて\pジムリーダーを 任された アスナだ!\pくう……\nジムリーダーに なりたて だからって\l油断 など しないことだ!\pおじいちゃん 譲りの 才能と\nこの土地で 磨き上げた ホットな 技\lあなたに 見せてやる!$"

LavaridgeTown_Gym_1F_Text_FlanneryDefeat:
	.string "くう……\n肩に 力 入っちゃって……\pあたし……\nジムリーダーに なりたて だからって\lちょっと 無理 していたのかな……\pやっぱ 自分らしく でないと\n一緒に 戦ってくれる\lポケモンも 困っちゃうよね!\pそれを 教えてくれた\nあなたに これ あげる!$"

LavaridgeTown_Gym_1F_Text_ReceivedHeatBadge:
	.string "{PLAYER}は アスナから\nヒートバッジを もらった!$"

LavaridgeTown_Gym_1F_Text_ExplainHeatBadgeTakeThis:
	.string "ヒートバッジが あれば\nレベル50 までなら\l人から もらった ポケモンでも\l言うことを 聞いて くれるんだ!\pそれに 秘伝技の かいりき が\n使えるようにも なるよ!\pこれは 感謝の 気持ち\n遠慮 せずに もらって!$"

LavaridgeTown_Gym_1F_Text_ExplainOverheat:
	.string "わざマシン50 には\nオーバーヒートが 入ってるよ!\pその 技は 相手に\n大きな ダメージを 与えるんだ!\pだけど 特攻が\nがくっと 下がっちゃう から\l長い 勝負には 向かないかも\p…… …… ……$"

LavaridgeTown_Gym_1F_Text_ExplainDynamaxBand:
	.string "あたしが 使っていた ダイマックスは\n"
	.string "この ダイマックスバンドが あれば\l"
	.string "あなたにも 使えるよ!\p"
	.string "{JPN}それと バンドの 力で これからは\n"
	.string "{JPN}各地に レイドの 巣が 現れるよ!\p"
	.string "{JPN}特殊な 空間に つながる 巣だから\n"
	.string "{JPN}見かけたら 挑戦 してみてね!$"

LavaridgeTown_Gym_1F_Text_RegisteredFlannery:
	.string "ジムリーダー アスナを\nポケナビに 登録 した!$"

LavaridgeTown_Gym_1F_Text_FlanneryPostBattle:
	.string "あなたの 強さ\n誰かを 思い出させるの よね……\pそうだ! トウカシティの ジムリーダー\nセンリさんに 似ているんだ!$"

LavaridgeTown_Gym_1F_Text_GymStatue:
	.string "フエンタウン ポケモンジム$"

LavaridgeTown_Gym_1F_Text_GymStatueCertified:
	.string "フエンタウン ポケモンジム\pアスナ 認定 トレーナー!\n{PLAYER}$"

LavaridgeTown_Gym_1F_Text_FlanneryPreRematch:
	.string "アスナ『勝負に 負けた ぐらいで\nあたしは へこたれたり しない!\pなぜなら あたしは ポケモンが 好きで\n勝負を するのが 好きで\lそれに…… このジムが 好きだから!\pさあ もう一度 一緒に\nホットな 技を ぶつけ合いましょう!$"

LavaridgeTown_Gym_1F_Text_FlanneryRematchDefeat:
	.string "ふぅ! 爆発 寸前!$"

LavaridgeTown_Gym_1F_Text_FlanneryPostRematch:
	.string "アスナ『勝負には 負けたけど\nこんなに ヒートする 戦いが できて\lあたしは 満足よ!\pそのうち また 勝負 しましょうね!$"

LavaridgeTown_Gym_1F_Text_FlanneryRematchNeedTwoMons:
	.string "アスナ『勝負に 負けた ぐらいで\nあたしは へこたれたり しない!\pなぜなら あたしは ポケモンが 好きで\n勝負を するのが 好きで\lそれに…… このジムが 好きだから!\pさあ もう一度 一緒に\nホットな 技を ぶつけ合いましょう!\p……あら? 戦える ポケモンを\n1匹しか 持って いないんですね\pすみませんけど 2匹 以上の\nポケモンを 持って 来てください$"
