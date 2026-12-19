JaggedPass_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, JaggedPass_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, JaggedPass_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, JaggedPass_OnLoad
	.byte 0

JaggedPass_OnResume:
	setstepcallback STEP_CB_ASH
	call_if_eq VAR_JAGGED_PASS_STATE, 0, JaggedPass_EventScript_CheckHasMagmaEmblem
	call_if_ge VAR_JAGGED_PASS_STATE, 2, JaggedPass_EventScript_RemoveMagmaEmblem
	end

JaggedPass_EventScript_RemoveMagmaEmblem::
	removeitem ITEM_MAGMA_EMBLEM
	return

JaggedPass_EventScript_CheckHasMagmaEmblem::
	checkitem ITEM_MAGMA_EMBLEM
	goto_if_eq VAR_RESULT, TRUE, JaggedPass_EventScript_SetReadyToOpenHideout
	return

JaggedPass_EventScript_SetReadyToOpenHideout::
	setvar VAR_JAGGED_PASS_STATE, 1
	return

JaggedPass_OnTransition:
	call_if_eq VAR_JAGGED_PASS_ASH_WEATHER, 1, JaggedPass_EventScript_SetWeatherAsh
	end

JaggedPass_EventScript_SetWeatherAsh::
	setweather WEATHER_VOLCANIC_ASH
	doweather
	return

JaggedPass_OnLoad:
	goto_if_le VAR_JAGGED_PASS_STATE, 1, JaggedPass_EventScript_ConcealHideoutEntrance
	end

JaggedPass_EventScript_ConcealHideoutEntrance::
	setmetatile 16, 17, METATILE_Lavaridge_RockWall, TRUE
	setmetatile 16, 18, METATILE_Lavaridge_RockWall, TRUE
	end

JaggedPass_EventScript_OpenMagmaHideout::
	lockall
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	msgbox JaggedPass_Text_BoulderShakingInResponseToEmblem, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, 1   @ vertical pan
	setvar VAR_0x8005, 1   @ horizontal pan
	setvar VAR_0x8006, 16  @ num shakes
	setvar VAR_0x8007, 3   @ shake delay
	special ShakeCamera
	waitstate
	playse SE_EFFECTIVE
	setmetatile 16, 17, METATILE_Lavaridge_CaveEntrance_Top, TRUE
	setmetatile 16, 18, METATILE_Lavaridge_CaveEntrance_Bottom, FALSE
	special DrawWholeMapView
	delay 30
	setvar VAR_JAGGED_PASS_STATE, 2
	removeitem ITEM_MAGMA_EMBLEM
	waitse
	releaseall
	end

JaggedPass_EventScript_MagmaHideoutGuard::
	lockall
	goto_if_set FLAG_BEAT_MAGMA_GRUNT_JAGGED_PASS, JaggedPass_EventScript_GuardDefeated
	waitse
	playse SE_PIN
	applymovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_FacePlayer
	waitmovement 0
	msgbox JaggedPass_Text_GruntIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_GRUNT_JAGGED_PASS, JaggedPass_Text_GruntDefeat
	setflag FLAG_BEAT_MAGMA_GRUNT_JAGGED_PASS
	applymovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

JaggedPass_EventScript_GuardDefeated::
	applymovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_FacePlayer
	waitmovement 0
	msgbox JaggedPass_Text_GoWhereverYouWant, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

JaggedPass_EventScript_Eric::
	trainerbattle_single TRAINER_ERIC, JaggedPass_Text_EricIntro, JaggedPass_Text_EricDefeat
	msgbox JaggedPass_Text_EricPostBattle, MSGBOX_AUTOCLOSE
	end

JaggedPass_EventScript_Diana::
	trainerbattle_single TRAINER_DIANA_1, JaggedPass_Text_DianaIntro, JaggedPass_Text_DianaDefeat, JaggedPass_EventScript_RegisterDiana
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, JaggedPass_EventScript_DianaRematch
	msgbox JaggedPass_Text_DianaPostBattle, MSGBOX_DEFAULT
	release
	end

JaggedPass_EventScript_RegisterDiana::
	special PlayerFaceTrainerAfterBattle
	msgbox JaggedPass_Text_DianaRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_DIANA_1
	release
	end

JaggedPass_EventScript_DianaRematch::
	trainerbattle_rematch TRAINER_DIANA_1, JaggedPass_Text_DianaRematchIntro, JaggedPass_Text_DianaRematchDefeat
	msgbox JaggedPass_Text_DianaPostRematch, MSGBOX_AUTOCLOSE
	end

JaggedPass_EventScript_Ethan::
	trainerbattle_single TRAINER_ETHAN_1, JaggedPass_Text_EthanIntro, JaggedPass_Text_EthanDefeat, JaggedPass_EventScript_RegisterEthan
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, JaggedPass_EventScript_EthanRematch
	msgbox JaggedPass_Text_EthanPostBattle, MSGBOX_DEFAULT
	release
	end

JaggedPass_EventScript_RegisterEthan::
	special PlayerFaceTrainerAfterBattle
	msgbox JaggedPass_Text_EthanRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_ETHAN_1
	release
	end

JaggedPass_EventScript_EthanRematch::
	trainerbattle_rematch TRAINER_ETHAN_1, JaggedPass_Text_EthanRematchIntro, JaggedPass_Text_EthanRematchDefeat
	msgbox JaggedPass_Text_EthanPostRematch, MSGBOX_AUTOCLOSE
	end

JaggedPass_EventScript_Julio::
	trainerbattle_single TRAINER_JULIO, JaggedPass_Text_JulioIntro, JaggedPass_Text_JulioDefeat
	msgbox JaggedPass_Text_JulioPostBattle, MSGBOX_AUTOCLOSE
	end

JaggedPass_EventScript_Autumn::
	trainerbattle_single TRAINER_AUTUMN, JaggedPass_Text_AutumnIntro, JaggedPass_Text_AutumnDefeat
	msgbox JaggedPass_Text_AutumnPostBattle, MSGBOX_AUTOCLOSE
	end

JaggedPass_Text_EricIntro:
	.string "えんとつやまの デコボコさんどう\nまさに わたしが 求めていた 山!\lこの デコボコした ところが たまらん!"
	.string ""
	.string ""
	.string ""
	.string "$"

JaggedPass_Text_EricDefeat:
	.string "負けて 悔しいぞ!$"

JaggedPass_Text_EricPostBattle:
	.string "確かに ポケモンでは 負けた……\pだが 山を 愛する 気持ちなら\nわたしの ほうが 勝っているだろ!"
	.string ""
	.string "$"

JaggedPass_Text_DianaIntro:
	.string "ここは 気軽に 登って いけないもの\nちょっと ピクニック向き じゃないわ"
	.string "$"

JaggedPass_Text_DianaDefeat:
	.string "あーん もう!\n下が デコボコだから……"
	.string "$"

JaggedPass_Text_DianaPostBattle:
	.string "こんな デコボコしたところ\n自転車で 上手に 登っていく\l人も いるのよ!"
	.string ""
	.string "$"

JaggedPass_Text_DianaRegister:
	.string "また ここに 来ることって あるかな?\nそしたら わたしと 勝負してね!"
	.string "$"

JaggedPass_Text_DianaRematchIntro:
	.string "どんな 道も ピクニックは 楽しい!\nポケモンも 一緒 だしね!"
	.string "$"

JaggedPass_Text_DianaRematchDefeat:
	.string "負けたのは\n下が デコボコだからよ!"
	.string "$"

JaggedPass_Text_DianaPostRematch:
	.string "負けたことは さっさと 忘れて\nこの デコボコ道を 楽しんじゃお!"
	.string "$"

JaggedPass_Text_EthanIntro:
	.string "この デコボコさんどうは 歩きにくい!\nポケモンを きたえるのに 向いてるよ!"
	.string "$"

JaggedPass_Text_EthanDefeat:
	.string "あしばを 気にしてる うちに\n終わっちゃった かんじだ……"
	.string "$"

JaggedPass_Text_EthanPostBattle:
	.string "ぼくも ダート自転車 持っていれば\nだんさを 飛びこえて 行けるのにな"
	.string "$"

JaggedPass_Text_EthanRegister:
	.string "もうちょっと デコボコに なれたら\n今度こそ 勝つぞ!\lぼくを ポケナビに とうろく しといてよ"
	.string ""
	.string "$"

JaggedPass_Text_EthanRematchIntro:
	.string "デコボコに なれちゃったから\nちかごろだと 歌いながら 登るのさ!"
	.string "$"

JaggedPass_Text_EthanRematchDefeat:
	.string "やっぱり デコボコだと\n戦いにくいよ……"
	.string "$"

JaggedPass_Text_EthanPostRematch:
	.string "ぼくも キンセツで カゼノさんから\nダート自転車 もらおうかな"
	.string "$"

JaggedPass_Text_GruntIntro:
	.string "うわっ!? ……なんだ おまえ!\pオレが\n  こんな\l    ところで\l何を\l  してるか\l    なんて\lおまえにゃ カンケー\lな い だ ろ が!"
	.string ""
	.string ""
	.string "$"

JaggedPass_Text_GruntDefeat:
	.string "うぐぐ……\p早く\n  アジトに\l    逃げ込めば\l      よかった……"
	.string ""
	.string "$"

JaggedPass_Text_GoWhereverYouWant:
	.string "分かった 分かった!\nキミが 強いのは 認めて やるよ!\pオレのことは 気にせず\n好きな ところへ 行きな!"
	.string ""
	.string ""
	.string "$"

JaggedPass_Text_BoulderShakingInResponseToEmblem:
	.string "あ! マグマのしるしに 反応して……\n大きな 岩が……\lブルブルと 振動 している!"
	.string "$"

JaggedPass_Text_JulioIntro:
	.string "自転車で 一気に\n降りて 来ると 怖いぃぃ!"
	.string "$"

JaggedPass_Text_JulioDefeat:
	.string "ガッタガタ$"

JaggedPass_Text_JulioPostBattle:
	.string "自転車が 思いっきり\nバウンド して お尻が イタイ……"
	.string "$"

JaggedPass_Text_AutumnIntro:
	.string "毎日 ここを 登っているわ\nパワーには 自信 あるんだから!"
	.string "$"

JaggedPass_Text_AutumnDefeat:
	.string "んー おっかしいな……"
	.string "$"

JaggedPass_Text_AutumnPostBattle:
	.string "少し 登った ところにある\nおかしな 出っ張りは 何かしら……?"
	.string "$"

JaggedPass_EventScript_RaidDen::
	setvar VAR_0x8004, 12
	goto Common_EventScript_RaidDen
