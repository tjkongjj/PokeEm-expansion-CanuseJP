AquaHideout_B2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AquaHideout_B2F_OnTransition
	.byte 0

AquaHideout_B2F_OnTransition:
	call_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, AquaHideout_B2F_EventScript_PreventMattNoticing
	call_if_unset FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, AquaHideout_B2F_EventScript_HideDarkiniumGrunt
	call_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, AquaHideout_B2F_EventScript_ShowDarkiniumGrunt
	end

AquaHideout_B2F_EventScript_HideDarkiniumGrunt::
	removeobject LOCALID_AQUA_HIDEOUT_B2F_DARKINIUM_GRUNT
	return

AquaHideout_B2F_EventScript_ShowDarkiniumGrunt::
	addobject LOCALID_AQUA_HIDEOUT_B2F_DARKINIUM_GRUNT
	return

AquaHideout_B2F_EventScript_PreventMattNoticing::
	setvar VAR_TEMP_1, 1
	return

AquaHideout_B2F_EventScript_MattNoticePlayer::
	lockall
	setvar VAR_0x8008, LOCALID_AQUA_HIDEOUT_MATT
	playse SE_PIN
	applymovement VAR_0x8008, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement VAR_0x8008, Common_Movement_FacePlayer
	waitmovement 0
	setvar VAR_TEMP_1, 1
	releaseall
	end

AquaHideout_B2F_EventScript_Matt::
	trainerbattle_single TRAINER_IZUMI_AQUA_HIDEOUT, AquaHideout_B2F_Text_MattIntro, AquaHideout_B2F_Text_MattDefeat, AquaHideout_B2F_EventScript_SubmarineEscape
	msgbox AquaHideout_B2F_Text_MattPostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_B2F_EventScript_SubmarineEscape::
	setvar VAR_0x8008, LOCALID_AQUA_HIDEOUT_MATT
	setvar VAR_0x8009, LOCALID_AQUA_HIDEOUT_SUBMARINE
	applymovement VAR_0x8008, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 20
	applymovement VAR_0x8008, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AquaHideout_B2F_Text_OurBossGotThroughHisPreparations, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_0x8008, Common_Movement_WalkInPlaceFasterLeft
	applymovement VAR_0x8009, AquaHideout_B2F_Movement_SumbarineDepartLeft
	waitmovement 0
	removeobject VAR_0x8009
	delay 20
	applymovement VAR_0x8008, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AquaHideout_B2F_Text_MattPostBattle, MSGBOX_DEFAULT
	setflag FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE
	setflag FLAG_HIDE_LILYCOVE_CITY_AQUA_GRUNTS
	release
	end

AquaHideout_B2F_Movement_SumbarineDepartLeft:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

@ Unused
AquaHideout_B2F_Movement_SumbarineDepartRight:
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

AquaHideout_B2F_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_4, AquaHideout_B2F_Text_Grunt4Intro, AquaHideout_B2F_Text_Grunt4Defeat, AquaHideout_B2F_EventScript_Grunt4Defeated
	msgbox AquaHideout_B2F_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_EventScript_Grunt4Defeated::
	msgbox AquaHideout_B2F_Text_Grunt4PostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_B2F_EventScript_Grunt6::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_6, AquaHideout_B2F_Text_Grunt6Intro, AquaHideout_B2F_Text_Grunt6Defeat
	msgbox AquaHideout_B2F_Text_Grunt6PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_EventScript_Grunt8::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_8, AquaHideout_B2F_Text_Grunt8Intro, AquaHideout_B2F_Text_Grunt8Defeat
	msgbox AquaHideout_B2F_Text_Grunt8PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_Text_MattIntro:
	.string "オーッホッホ!\pもう ここまで 来たのね!\n思って いたより やるじゃない!\pでも ここまでよ!\nあたしは これまでの 下っ端ども とは\l一味 違うの!\p時間稼ぎ なんか しないで\nやっつけて あげるわね!$"

AquaHideout_B2F_Text_MattDefeat:
	.string "オーッホッホ……\n負けちゃったわ……$"

AquaHideout_B2F_Text_OurBossGotThroughHisPreparations:
	.string "オーッホッホ!\pあたしが あなたと\n遊んで あげている 間に\lリーダーの 準備が 整ったわ!$"

AquaHideout_B2F_Text_MattPostBattle:
	.string "オーッホッホ!\pリーダーは どこかの 海底にある\n洞窟へ 出発 したわ!\p追いかける つもりなら ミナモの 先に\n広がる でっかい 海を\l探し回って みるが いいわ!\pそれで 見つかれば いいけどね……\nオーッホッホ!$"

AquaHideout_B2F_Text_Grunt4Intro:
	.string "わっはっは 待ちくたびれたぞ!\nおいらとも 勝負 してもらおうか!$"

AquaHideout_B2F_Text_Grunt4Defeat:
	.string "待ちくたびれて\n負けて 破れて……$"

AquaHideout_B2F_Text_Grunt4PostBattle:
	.string "リーダーぁ……\nこんなもんで どうでしょー!$"

AquaHideout_B2F_Text_Grunt6Intro:
	.string "アジト 自慢の ワープパネル!\p今 自分が どこに いるのか\n分かって ないでしょ!\pそうやって 疲れ果てた 相手を\n倒すのが 作戦 なのよ!$"

AquaHideout_B2F_Text_Grunt6Defeat:
	.string "何よっ!\nちっとも 疲れてない じゃない!$"

AquaHideout_B2F_Text_Grunt6PostBattle:
	.string "そういえば…… マスターボールを\nどこに 置いたのか 忘れちゃったわ\pあれを 守っていないと\nリーダーに 怒られるのよ……$"

AquaHideout_B2F_Text_Grunt8Intro:
	.string "オレが アクアだんに 入って\n真っ先に 覚え させられたのが\lこの ワープパネルの 配列だ!$"

AquaHideout_B2F_Text_Grunt8Defeat:
	.string "ワープパネルの ことで\n頭が 一杯 だったから……$"

AquaHideout_B2F_Text_Grunt8PostBattle:
	.string "これからは ポケモン勝負の\nコツも 覚えて おかないと なあ……$"

AquaHideout_B2F_EventScript_DarkiniumZ::
	goto_if_unset FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, AquaHideout_B2F_EventScript_DarkiniumZHidden
	trainerbattle_single TRAINER_Z_DARKINIUM_GRUNT, AquaHideout_B2F_Text_DarkiniumZIntro, AquaHideout_B2F_Text_DarkiniumZDefeat, AquaHideout_B2F_EventScript_DarkiniumZGive
	goto_if_unset FLAG_RECEIVED_DARKINIUM_Z, AquaHideout_B2F_EventScript_DarkiniumZGiveTalk
	msgbox AquaHideout_B2F_Text_DarkiniumZPostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_EventScript_DarkiniumZHidden::
	end

AquaHideout_B2F_EventScript_DarkiniumZGiveTalk::
	lock
	faceplayer
	goto AquaHideout_B2F_EventScript_DarkiniumZGive

AquaHideout_B2F_EventScript_DarkiniumZGive::
	msgbox AquaHideout_B2F_Text_DarkiniumZGive, MSGBOX_DEFAULT
	giveitem ITEM_DARKINIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_DARKINIUM_Z
	release
	end

AquaHideout_B2F_Text_DarkiniumZIntro:
	.string "{JPN}リーダーたちは 行って しまった\nオレだけ 置いてけぼりだ\pせめて 勝負で 勝てたら\nアクZを ゆずってやる!$"

AquaHideout_B2F_Text_DarkiniumZDefeat:
	.string "{JPN}置いてけぼりの 上に\n負けまで した……$"

AquaHideout_B2F_Text_DarkiniumZGive:
	.string "{JPN}約束の アクZだ\n受け取ってくれ$"

AquaHideout_B2F_Text_DarkiniumZPostBattle:
	.string "{JPN}オレも いつか 海の 彼方へ\n出て いきたいなあ$"
