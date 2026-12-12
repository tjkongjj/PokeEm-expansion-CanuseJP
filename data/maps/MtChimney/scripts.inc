MtChimney_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, MtChimney_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, MtChimney_OnTransition
	.byte 0

MtChimney_OnTransition:
	setvar VAR_JAGGED_PASS_ASH_WEATHER, 1
	end

MtChimney_OnResume:
	setstepcallback STEP_CB_ASH
	end

MtChimney_EventScript_Archie::
	lock
	faceplayer
	call_if_unset FLAG_EVIL_LEADER_PLEASE_STOP, MtChimney_EventScript_ArchieGoStopTeamMagma
	call_if_set FLAG_EVIL_LEADER_PLEASE_STOP, MtChimney_EventScript_ArchieBusyFighting
	closemessage
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	setflag FLAG_EVIL_LEADER_PLEASE_STOP
	release
	end

MtChimney_EventScript_ArchieGoStopTeamMagma::
	msgbox MtChimney_Text_ArchieGoStopTeamMagma, MSGBOX_DEFAULT
	return

MtChimney_EventScript_ArchieBusyFighting::
	msgbox MtChimney_Text_ArchieIHaveMyHandsFull, MSGBOX_DEFAULT
	return

MtChimney_EventScript_Maxie::
	lockall
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox MtChimney_Text_MeteoriteWillActivateVolcano, MSGBOX_DEFAULT
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_Delay48
	waitmovement 0
	msgbox MtChimney_Text_MaxieIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_MAXIE_MT_CHIMNEY, MtChimney_Text_MaxieDefeat
	msgbox MtChimney_Text_MaxieYouHaventSeenLastOfMagma, MSGBOX_DEFAULT
	closemessage
	delay 30
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_MT_CHIMNEY_MAXIE
	removeobject LOCALID_MT_CHIMNEY_MAGMA_GRUNT_1
	removeobject LOCALID_MT_CHIMNEY_TABITHA
	removeobject LOCALID_MT_CHIMNEY_MAGMA_GRUNT_2
	setflag FLAG_HIDE_MT_CHIMNEY_TEAM_MAGMA
	fadescreenswapbuffers FADE_FROM_BLACK
	setobjectxyperm LOCALID_MT_CHIMNEY_ARCHIE, 10, 12
	addobject LOCALID_MT_CHIMNEY_ARCHIE
	call_if_eq VAR_FACING, DIR_EAST, MtChimney_EventScript_ArchieApproachPlayerEast
	call_if_eq VAR_FACING, DIR_NORTH, MtChimney_EventScript_ArchieApproachPlayerNorth
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox MtChimney_Text_ArchieThankYou, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_FACING, DIR_EAST, MtChimney_EventScript_ArchieExitEast
	call_if_eq VAR_FACING, DIR_NORTH, MtChimney_EventScript_ArchieExitNorth
	removeobject LOCALID_MT_CHIMNEY_ARCHIE
	setflag FLAG_HIDE_MT_CHIMNEY_TEAM_AQUA
	setflag FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY
	clearflag FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO
	setflag FLAG_HIDE_METEOR_FALLS_1F_1R_COZMO
	clearflag FLAG_HIDE_MT_CHIMNEY_LAVA_COOKIE_LADY
	releaseall
	end

MtChimney_EventScript_ArchieApproachPlayerEast::
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieApproachPlayerEast
	waitmovement 0
	return

MtChimney_EventScript_ArchieApproachPlayerNorth::
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieApproachPlayerNorth
	waitmovement 0
	return

MtChimney_EventScript_ArchieExitEast::
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieExitEast
	waitmovement 0
	return

MtChimney_EventScript_ArchieExitNorth::
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieExitNorth
	waitmovement 0
	return

MtChimney_EventScript_LavaCookieLady::
	lock
	faceplayer
	showmoneybox 0, 0
	msgbox MtChimney_Text_LavaCookiesJust200, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtChimney_EventScript_DeclineLavaCookie
	checkmoney 200
	goto_if_eq VAR_RESULT, FALSE, MtChimney_EventScript_NotEnoughMoney
	msgbox MtChimney_Text_ThankYouDear, MSGBOX_DEFAULT
	checkitemspace ITEM_LAVA_COOKIE
	call_if_eq VAR_RESULT, TRUE, MtChimney_EventScript_RemoveMoney
.if OW_SHOW_ITEM_DESCRIPTIONS == OW_ITEM_DESCRIPTIONS_OFF
	giveitem ITEM_LAVA_COOKIE
	goto_if_eq VAR_RESULT, FALSE, MtChimney_EventScript_BagIsFull
	hidemoneybox
	release
	end

MtChimney_EventScript_BagIsFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	hidemoneybox
	release
	end
.else
	hidemoneybox
	giveitem ITEM_LAVA_COOKIE
	goto_if_eq VAR_RESULT, FALSE, MtChimney_EventScript_BagIsFull
	release
	end

MtChimney_EventScript_BagIsFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end
.endif @ OW_SHOW_ITEM_DESCRIPTIONS


MtChimney_EventScript_RemoveMoney::
	removemoney 200
	updatemoneybox
	return

MtChimney_EventScript_DeclineLavaCookie::
	msgbox MtChimney_Text_OhFineThen, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

MtChimney_EventScript_NotEnoughMoney::
	msgbox MtChimney_Text_YouveNotGotTheMoney, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

MtChimney_Movement_ArchieApproachPlayerEast:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	step_end

MtChimney_Movement_ArchieExitEast:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_ArchieApproachPlayerNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	step_end

MtChimney_Movement_ArchieExitNorth:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused1:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused2:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused3:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused4:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused5:
	delay_16
	delay_16
	delay_16
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused6:
	delay_16
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused7:
	delay_16
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused8:
	delay_16
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_down
	step_end

MtChimney_Movement_Unused9:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused10:
	walk_down
	step_end

MtChimney_Movement_Unused11:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused12:
	delay_16
	delay_16
	walk_in_place_faster_left
	delay_16
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused13:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	delay_16
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused14:
	lock_facing_direction
	walk_fast_left
	unlock_facing_direction
	face_right
	step_end

MtChimney_Movement_Unused15:
	walk_left
	walk_in_place_faster_right
	delay_16
	step_end

MtChimney_EventScript_BusyAquaGrunt1::
	msgbox MtChimney_Text_MagmaOutnumbersUs, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyAquaGrunt2::
	msgbox MtChimney_Text_LessHabitatForWaterPokemon, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyAquaGrunt3::
	msgbox MtChimney_Text_MagmasNameSimilar, MSGBOX_SIGN
	end

MtChimney_EventScript_Tabitha::
	trainerbattle_single TRAINER_TABITHA_MT_CHIMNEY, MtChimney_Text_TabithaIntro, MtChimney_Text_TabithaDefeat
	msgbox MtChimney_Text_TabithaPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_MT_CHIMNEY_2, MtChimney_Text_Grunt2Intro, MtChimney_Text_Grunt2Defeat
	msgbox MtChimney_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_BusyMagmaGrunt1::
	msgbox MtChimney_Text_TeamAquaAlwaysMessingWithPlans, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt2::
	msgbox MtChimney_Text_MeteoritesPackAmazingPower, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt3::
	msgbox MtChimney_Text_YouBetterNotMessWithUs, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt4::
	msgbox MtChimney_Text_AquasNameSimilar, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt5::
	msgbox MtChimney_Text_DouseThemInFire, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt6::
	msgbox MtChimney_Text_KeepMakingMoreLand, MSGBOX_SIGN
	end

MtChimney_EventScript_MagmaPoochyena::
	msgbox MtChimney_Text_Bufoh, MSGBOX_SIGN
	end

MtChimney_EventScript_AquaPoochyena::
	msgbox MtChimney_Text_Bushaa, MSGBOX_SIGN
	end

MtChimney_EventScript_MeteoriteMachine::
	lockall
	goto_if_unset FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, MtChimney_EventScript_MachineOn
	goto_if_set FLAG_RECEIVED_METEORITE, MtChimney_EventScript_MachineOff
	msgbox MtChimney_Text_RemoveTheMeteorite, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtChimney_EventScript_LeaveMeteoriteAlone
	msgbox MtChimney_Text_PlayerRemovedMeteorite, MSGBOX_DEFAULT
	giveitem ITEM_METEORITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_METEORITE
	releaseall
	end

MtChimney_EventScript_LeaveMeteoriteAlone::
	msgbox MtChimney_Text_PlayerLeftMeteorite, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_MachineOff::
	msgbox MtChimney_Text_MachineMakesNoResponse, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_MachineOn::
	msgbox MtChimney_Text_MeteoriteFittedOnMachine, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_RouteSign::
	msgbox MtChimney_Text_RouteSign, MSGBOX_SIGN
	end

MtChimney_EventScript_Shelby::
	trainerbattle_single TRAINER_SHELBY_1, MtChimney_Text_ShelbyIntro, MtChimney_Text_ShelbyDefeat, MtChimney_EventScript_DefeatedShelby
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtChimney_EventScript_RematchShelby
	msgbox MtChimney_Text_ShelbyPostBattle, MSGBOX_DEFAULT
	release
	end

MtChimney_EventScript_DefeatedShelby::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MtChimney_Text_ShelbyRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_SHELBY_1
	release
	end

MtChimney_EventScript_RematchShelby::
	trainerbattle_rematch TRAINER_SHELBY_1, MtChimney_Text_ShelbyRematchIntro, MtChimney_Text_ShelbyRematchDefeat
	msgbox MtChimney_Text_ShelbyPostRematch, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Melissa::
	trainerbattle_single TRAINER_MELISSA, MtChimney_Text_MelissaIntro, MtChimney_Text_MelissaDefeat
	msgbox MtChimney_Text_MelissaPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Sheila::
	trainerbattle_single TRAINER_SHEILA, MtChimney_Text_SheilaIntro, MtChimney_Text_SheilaDefeat
	msgbox MtChimney_Text_SheilaPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Shirley::
	trainerbattle_single TRAINER_SHIRLEY, MtChimney_Text_ShirleyIntro, MtChimney_Text_ShirleyDefeat
	msgbox MtChimney_Text_ShirleyPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_MT_CHIMNEY_1, MtChimney_Text_Grunt1Intro, MtChimney_Text_Grunt1Defeat
	msgbox MtChimney_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Sawyer::
	trainerbattle_single TRAINER_SAWYER_1, MtChimney_Text_SawyerIntro, MtChimney_Text_SawyerDefeat, MtChimney_EventScript_SawyerDefeated
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtChimney_EventScript_SawyerRematch
	msgbox MtChimney_Text_SawyerPostBattle, MSGBOX_DEFAULT
	release
	end

MtChimney_EventScript_SawyerDefeated::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MtChimney_Text_SawyerRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_SAWYER_1
	release
	end

MtChimney_EventScript_SawyerRematch::
	trainerbattle_rematch TRAINER_SAWYER_1, MtChimney_Text_SawyerRematchIntro, MtChimney_Text_SawyerRematchDefeat
	msgbox MtChimney_Text_SawyerPostRematch, MSGBOX_AUTOCLOSE
	end

MtChimney_Text_MeteoriteWillActivateVolcano:
	.string "隕石に 秘められた 力\pこの 装置で 増幅 すれば\nたちまちの うちに えんとつやまの\l火山 活動は 活発になる……\pその エネルギーが\n火口の 奥深くに 働きかけ\lそして ふふふ……"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MtChimney_Text_MaxieIntro:
	.string "マツブサ『ん? 誰だ おまえは\p…… …… ……\n…… …… ……\p最近 アクアだんの 活動を\n邪魔する 子供がいる と\lアオギリの 奴が ぼやいて いたが\lそれは おまえの ことか\p……ふん!\n我々 マグマだんの 邪魔も\lしてくれようって わけだな!\pいいか? 生き物は 陸地に 上がり\n進化を 繰り返してきた\pそう 大地こそが すべてなのだ!\pだから 我々 マグマだんは\n大地を 増やすことで\l人と ポケモンの 発展を 目指す!\pそのために 必要 なのが\nこの山に 眠る アイツ……\pおっと! そんなことまで\nおまえが 知る 必要は なかったな\pそんなことより\n我々の 邪魔を したら どうなるか\lおまえに 分からせて やろう!"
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
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MtChimney_Text_MaxieDefeat:
	.string "何!?\pこの マツブサとも あろう ものが\n油断 したか!?"
	.string "$"

MtChimney_Text_MaxieYouHaventSeenLastOfMagma:
	.string "マツブサ『まあ いい\nこの場は ひとまず 諦めよう……\pだが マグマだんの 活動は\nこれで 終わったわけでは ないのだ!\pふふふ……\p隕石など 使わなくとも\nあの 玉が 手に入れば ふふふ……"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MtChimney_Text_TabithaIntro:
	.string "ウヒョヒョ!\pおまえ ここまで 来たのか!\pだけど 遅かったぜ\nりゅうせいのたきで 見つけた\l隕石は リーダーに 渡したからな!"
	.string ""
	.string ""
	.string ""
	.string "$"

MtChimney_Text_TabithaDefeat:
	.string "ウヒョヒョ……\pオレが 負けても リーダーが ちゃんと\nアイツを 目覚めさせて……"
	.string ""
	.string "$"

MtChimney_Text_TabithaPostBattle:
	.string "リーダー! 早く!\n隕石の パワーを アイツに!\pウヒョヒョ……!"
	.string ""
	.string "$"

MtChimney_Text_Grunt2Intro:
	.string "オレら マグマだんは\nみんなの ために 頑張ってるんだ!\pだって アイツの 力で\n大地が 増えれば みんなも\l住むところが 増えて 嬉しいだろ?"
	.string ""
	.string ""
	.string ""
	.string "$"

MtChimney_Text_Grunt2Defeat:
	.string "あれー?\nオレ 負けたのー!?"
	.string "$"

MtChimney_Text_Grunt2PostBattle:
	.string "オレらの リーダーは\n「みんなが 喜ぶ ことだ」って\lいってるんだ!\pなのに なんで みんな ジャマするんだ?"
	.string ""
	.string ""
	.string "$"

MtChimney_Text_Grunt1Intro:
	.string "陸地が 増えて くれたら\n大きな マイホーム だって 持てるわ!\p溶岩の 上に 引っ越し するのよ!"
	.string ""
	.string "$"

MtChimney_Text_Grunt1Defeat:
	.string "わたしの マイホームの 夢が……$"

MtChimney_Text_Grunt1PostBattle:
	.string "あんた なんか 海に プカプカ\n浮かんで いれば いいのよ!"
	.string "$"

MtChimney_Text_TeamAquaAlwaysMessingWithPlans:
	.string "アクアだんの 奴らめ……\nいちいち オレたちの 邪魔を しやがって!"
	.string "$"

MtChimney_Text_MeteoritesPackAmazingPower:
	.string "隕石には 凄い パワーが あるのだ!$"

MtChimney_Text_YouBetterNotMessWithUs:
	.string "オレたちの 邪魔を するな!\pアイツを 復活 させるのは\nみんなの ために やってること なんだ!"
	.string ""
	.string "$"

MtChimney_Text_AquasNameSimilar:
	.string "オレたちは マグマだん!\p奴らは アクアだん!\p似たような 名前を 付けやがって\n忌々しい 奴らだ!"
	.string ""
	.string ""
	.string "$"

MtChimney_Text_DouseThemInFire:
	.string "よーし!\n炎を ぶっかけてやれー!!"
	.string "$"

MtChimney_Text_KeepMakingMoreLand:
	.string "もっと もっと 大地を 増やすぜ!!$"

MtChimney_Text_Bufoh:
	.string "ぶふぉー!!$"

MtChimney_Text_ArchieGoStopTeamMagma:
	.string "アオギリ『むむむ {PLAYER}!\nやっぱり ここにも 現れたか!\pほら! マグマだんの 連中が\n何を 企んで いるのか 見てみろ!\p奴らは 奪った 隕石の パワーを\n火山に 流し込もうと しているんだ!\pそんなことを したら\n火山が 大噴火 するじゃないか!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MtChimney_Text_ArchieIHaveMyHandsFull:
	.string "アオギリ『うーむ むむむ!\pマツブサの 奴を 止めに 行きたいが\nさすがの おれも\l3人 同時に 相手を していては\l手が 離せない!"
	.string ""
	.string ""
	.string ""
	.string "$"

MtChimney_Text_ArchieThankYou:
	.string "アオギリ『{PLAYER}…… 助かったよ\nおまえの おかげで マグマだんの\l破壊活動を 防ぐことが できた\pだが おまえは……\nどちらの 味方 なんだ……\pまあ いい\p我々は 引き続き\nマグマだんを 追いかけると しよう!\p{PLAYER} おまえとは また\nどこかで 会うことに なりそうだな……"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MtChimney_Text_MagmaOutnumbersUs:
	.string "くそう マグマだんが 多すぎる……\nこのままでは まずいぞ!"
	.string "$"

MtChimney_Text_LessHabitatForWaterPokemon:
	.string "大地を 増やしたら\nみずポケモンが 住む 場所が\l減ってしまう じゃねーか!"
	.string "$"

MtChimney_Text_MagmasNameSimilar:
	.string "オレたちは アクアだん!\p奴らは マグマだん!\p紛らわしい 名前を 付けやがって\n癪に障る 奴らだ!"
	.string ""
	.string ""
	.string "$"

MtChimney_Text_Bushaa:
	.string "ぷしゃー!!$"

MtChimney_Text_LavaCookiesJust200:
	.string "えんとつやま 名物\nフエンせんべい 一つ 200円!\l買って おいきよ"
	.string ""
	.string "$"

MtChimney_Text_ThankYouDear:
	.string "どうも ありがとね$"

MtChimney_Text_YouveNotGotTheMoney:
	.string "おやまあ お金が なくちゃ\nものは 買えないよ"
	.string "$"

MtChimney_Text_OhFineThen:
	.string "あら そうかい$"

MtChimney_Text_MeteoriteFittedOnMachine:
	.string "謎の 装置に\n隕石が はめられている……\p何かの エネルギーを\n溜めている 最中の ようだ"
	.string ""
	.string ""
	.string "$"

MtChimney_Text_RemoveTheMeteorite:
	.string "謎の 装置に\n隕石が はめられている……\p隕石を 取りますか?"
	.string ""
	.string "$"

MtChimney_Text_PlayerRemovedMeteorite:
	.string "{PLAYER}は 隕石を\n装置から 取り外した!"
	.string "$"

MtChimney_Text_PlayerLeftMeteorite:
	.string "{PLAYER}は 隕石を\nそのままに しておいた"
	.string "$"

MtChimney_Text_MachineMakesNoResponse:
	.string "謎の 装置……\nまったく 反応 しない……"
	.string "$"

MtChimney_Text_RouteSign:
	.string "{DOWN_ARROW} デコボコさんどう\n通り抜けると フエンタウン"
	.string "$"

MtChimney_Text_ShelbyIntro:
	.string "温泉に 浸かって\nリフレッシュ してきたからねえ\l今の あたしゃあ 強いよ!"
	.string ""
	.string "$"

MtChimney_Text_ShelbyDefeat:
	.string "おんや まぁ\n大した ものだよ"
	.string "$"

MtChimney_Text_ShelbyPostBattle:
	.string "負けて しもうたら\n達人 とは いえないねえ"
	.string "$"

MtChimney_Text_ShelbyRegister:
	.string "孫と 戦ってる ようで 楽しかった\nよかったら また 相手を しておくれ!"
	.string ""
	.string ""
	.string "$"

MtChimney_Text_ShelbyRematchIntro:
	.string "ポケモンと 心を 一つに できれば\n素晴らしいことが できそうじゃの"
	.string ""
	.string "$"

MtChimney_Text_ShelbyRematchDefeat:
	.string "おんや まぁ\n大した ものだよ"
	.string "$"

MtChimney_Text_ShelbyPostRematch:
	.string "おまえさんの 心と\nポケモンの 心は 一つ なのかもな"
	.string "$"

MtChimney_Text_MelissaIntro:
	.string "なんだか 燃え上がってきて\n戦いたくて たまらないのっ!"
	.string "$"

MtChimney_Text_MelissaDefeat:
	.string "熱い 戦い だったわ$"

MtChimney_Text_MelissaPostBattle:
	.string "えんとつやまの 熱さが\n女を 燃え上がらせるの"
	.string "$"

MtChimney_Text_SheilaIntro:
	.string "せっかく えんとつやまに 来たんだから\nここでも ポケモンを 戦わせたいの!"
	.string "$"

MtChimney_Text_SheilaDefeat:
	.string "その 戦い方\nまさに えんとつやま 大噴火!"
	.string "$"

MtChimney_Text_SheilaPostBattle:
	.string "せっかく えんとつやまに 来たんだから\n観光 だけじゃ もったいないわ\p勝負も 楽しみたいし\nお土産に せんべい 買わなきゃ!"
	.string ""
	.string ""
	.string ""
	.string "$"

MtChimney_Text_ShirleyIntro:
	.string "温泉に 入ったら\n調子 バッチリ なのよね!\l絶対 勝てるわ!"
	.string ""
	.string "$"

MtChimney_Text_ShirleyDefeat:
	.string "うーん 湯冷め しちゃう"
	.string "$"

MtChimney_Text_ShirleyPostBattle:
	.string "もう一度 温泉に 入らなきゃ!\nあなたも 一緒に 入る?\pなんてねっ!"
	.string ""
	.string "$"

MtChimney_Text_SawyerIntro:
	.string "ここは いい 山だ!\nあっつい お姉さんたちが いっぱいだあ!"
	.string "$"

MtChimney_Text_SawyerDefeat:
	.string "おおっ あんたも 熱いねぇ!$"

MtChimney_Text_SawyerPostBattle:
	.string "今から 熱い お姉さんたちを 連れて\nフエン温泉 でも 行こうかな"
	.string "$"

MtChimney_Text_SawyerRegister:
	.string "熱い トレーナーは 好きだなあ!\nポケナビに 登録しても いいかい"
	.string "$"

MtChimney_Text_SawyerRematchIntro:
	.string "あっつい お姉さん たちに\n囲まれて 幸せな おれは 負けんぜ!"
	.string "$"

MtChimney_Text_SawyerRematchDefeat:
	.string "おおっ やっぱり\nあんたの ほうが 熱いねぇ!"
	.string "$"

MtChimney_Text_SawyerPostRematch:
	.string "しかし 本当に 熱いや……\n服 いっぱい 着すぎちゃった かな"
	.string "$"
