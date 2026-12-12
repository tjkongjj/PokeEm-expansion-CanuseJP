MossdeepCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MossdeepCity_Gym_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, MossdeepCity_Gym_OnLoad
	.byte 0

@ NOTE: Mossdeep Gym was redesigned between R/S and E. Leftover (and now functionally unused) scripts are commented below

MossdeepCity_Gym_OnTransition:
	setflag FLAG_TEMP_HIDE_FOLLOWER @ Hide follower since it can collide with moving statues
	end

@ All the below checks are leftover from RS. FLAG_MOSSDEEP_GYM_SWITCH_X is never set
MossdeepCity_Gym_OnLoad:
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_1, MossdeepCity_Gym_EventScript_SetSwitch1Metatiles
	goto MossdeepCity_Gym_EventScript_CheckSwitch2
	end

MossdeepCity_Gym_EventScript_CheckSwitch2::
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_2, MossdeepCity_Gym_EventScript_SetSwitch2Metatiles
	goto MossdeepCity_Gym_EventScript_CheckSwitch3
	end

MossdeepCity_Gym_EventScript_CheckSwitch3::
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_3, MossdeepCity_Gym_EventScript_SetSwitch3Metatiles
	goto MossdeepCity_Gym_EventScript_CheckSwitch4
	end

MossdeepCity_Gym_EventScript_CheckSwitch4::
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_4, MossdeepCity_Gym_EventScript_SetSwitch4Metatiles
	end

@ All the below set metatile scripts are leftover from RS and are functionally unused
MossdeepCity_Gym_EventScript_SetSwitch1Metatiles::
	setmetatile 5, 5, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 2, 7, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_CheckSwitch2
	end

MossdeepCity_Gym_EventScript_SetSwitch2Metatiles::
	setmetatile 8, 14, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 8, 10, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_CheckSwitch3
	end

MossdeepCity_Gym_EventScript_SetSwitch3Metatiles::
	setmetatile 15, 17, METATILE_RSMossdeepGym_RedArrow_Left, FALSE
	setmetatile 17, 15, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_CheckSwitch4
	end

MossdeepCity_Gym_EventScript_SetSwitch4Metatiles::
	setmetatile 1, 23, METATILE_RSMossdeepGym_RedArrow_Up, FALSE
	setmetatile 5, 24, METATILE_RSMossdeepGym_Switch_Down, TRUE
	end

MossdeepCity_Gym_EventScript_TateAndLiza::
	trainerbattle_double TRAINER_TATE_AND_LIZA_1, MossdeepCity_Gym_Text_TateAndLizaIntro, MossdeepCity_Gym_Text_TateAndLizaDefeat, MossdeepCity_Gym_Text_TateAndLizaNeedTwoMons, MossdeepCity_Gym_EventScript_TateAndLizaDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MossdeepCity_Gym_EventScript_TateAndLizaRematch
	goto_if_unset FLAG_RECEIVED_TM_CALM_MIND, MossdeepCity_Gym_EventScript_GiveCalmMind2
	msgbox MossdeepCity_Gym_Text_TateAndLizaPostBattle, MSGBOX_DEFAULT
	release
	end

MossdeepCity_Gym_EventScript_TateAndLizaDefeated::
	message MossdeepCity_Gym_Text_ReceivedMindBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox MossdeepCity_Gym_Text_ExplainMindBadgeTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_MOSSDEEP_GYM
	setflag FLAG_BADGE07_GET
	setflag FLAG_HIDE_AQUA_HIDEOUT_GRUNTS
	clearflag FLAG_HIDE_SLATEPORT_CITY_STERNS_SHIPYARD_MR_BRINEY
	clearflag FLAG_UNKNOWN_0x393
	setvar VAR_0x8008, 7
	call Common_EventScript_SetGymTrainers
	clearflag FLAG_HIDE_SLATEPORT_CITY_HARBOR_PATRONS
	clearflag FLAG_HIDE_MOSSDEEP_CITY_TEAM_MAGMA
	clearflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_1F_TEAM_MAGMA
	clearflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_2F_TEAM_MAGMA
	clearflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_2F_STEVEN
	setvar VAR_MOSSDEEP_CITY_STATE, 1
	setflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_1F_STEVEN
	setvar VAR_MOSSDEEP_SPACE_CENTER_STATE, 1
	call MossdeepCity_Gym_EventScript_GiveCalmMind
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox MossdeepCity_Gym_Text_RegisteredTateAndLiza, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_TATE_AND_LIZA_MATCH_CALL
	release
	end

MossdeepCity_Gym_EventScript_GiveCalmMind2::
	giveitem ITEM_TM_CALM_MIND
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox MossdeepCity_Gym_Text_ExplainCalmMind, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_CALM_MIND
	release
	end

MossdeepCity_Gym_EventScript_GiveCalmMind::
	giveitem ITEM_TM_CALM_MIND
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox MossdeepCity_Gym_Text_ExplainCalmMind, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_CALM_MIND
	return

MossdeepCity_Gym_EventScript_TateAndLizaRematch::
	trainerbattle_rematch_double TRAINER_TATE_AND_LIZA_1, MossdeepCity_Gym_Text_TateAndLizaPreRematch, MossdeepCity_Gym_Text_TateAndLizaRematchDefeat, MossdeepCity_Gym_Text_TateAndLizaRematchNeedTwoMons
	msgbox MossdeepCity_Gym_Text_TateAndLizaPostRematch, MSGBOX_AUTOCLOSE
	end

@ All the below switch scripts are leftover from RS and are functionally unused
MossdeepCity_Gym_EventScript_Switch1::
	lockall
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_1, MossdeepCity_Gym_EventScript_ClearSwitch1
	setflag FLAG_MOSSDEEP_GYM_SWITCH_1
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 5, 5, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 2, 7, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed::
	special DrawWholeMapView
	playse SE_CLICK
	releaseall
	end

MossdeepCity_Gym_EventScript_ClearSwitch1::
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_1
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 5, 5, METATILE_RSMossdeepGym_RedArrow_Left, FALSE
	setmetatile 2, 7, METATILE_RSMossdeepGym_Switch_Up, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_Switch2::
	lockall
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_2, MossdeepCity_Gym_EventScript_ClearSwitch2
	setflag FLAG_MOSSDEEP_GYM_SWITCH_2
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 8, 14, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 8, 10, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_ClearSwitch2::
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_2
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 8, 14, METATILE_RSMossdeepGym_RedArrow_Down, FALSE
	setmetatile 8, 10, METATILE_RSMossdeepGym_Switch_Up, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_Switch3::
	lockall
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_3, MossdeepCity_Gym_EventScript_ClearSwitch3
	setflag FLAG_MOSSDEEP_GYM_SWITCH_3
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 15, 17, METATILE_RSMossdeepGym_RedArrow_Left, FALSE
	setmetatile 17, 15, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_ClearSwitch3::
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_3
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 15, 17, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 17, 15, METATILE_RSMossdeepGym_Switch_Up, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_Switch4::
	lockall
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_4, MossdeepCity_Gym_EventScript_ClearSwitch4
	setflag FLAG_MOSSDEEP_GYM_SWITCH_4
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 1, 23, METATILE_RSMossdeepGym_RedArrow_Up, FALSE
	setmetatile 5, 24, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_ClearSwitch4::
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_4
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 1, 23, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 5, 24, METATILE_RSMossdeepGym_Switch_Up, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_WarpToEntrance::
	lockall
	warpmossdeepgym MAP_MOSSDEEP_CITY_GYM, 7, 30
	waitstate
	releaseall
	end

MossdeepCity_Gym_EventScript_Preston::
	trainerbattle_single TRAINER_PRESTON, MossdeepCity_Gym_Text_PrestonIntro, MossdeepCity_Gym_Text_PrestonDefeat
	msgbox MossdeepCity_Gym_Text_PrestonPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Virgil::
	trainerbattle_single TRAINER_VIRGIL, MossdeepCity_Gym_Text_VirgilIntro, MossdeepCity_Gym_Text_VirgilDefeat
	msgbox MossdeepCity_Gym_Text_VirgilPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Blake::
	trainerbattle_single TRAINER_BLAKE, MossdeepCity_Gym_Text_BlakeIntro, MossdeepCity_Gym_Text_BlakeDefeat
	msgbox MossdeepCity_Gym_Text_BlakePostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Hannah::
	trainerbattle_single TRAINER_HANNAH, MossdeepCity_Gym_Text_HannahIntro, MossdeepCity_Gym_Text_HannahDefeat
	msgbox MossdeepCity_Gym_Text_HannahPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Samantha::
	trainerbattle_single TRAINER_SAMANTHA, MossdeepCity_Gym_Text_SamanthaIntro, MossdeepCity_Gym_Text_SamanthaDefeat
	msgbox MossdeepCity_Gym_Text_SamanthaPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Maura::
	trainerbattle_single TRAINER_MAURA, MossdeepCity_Gym_Text_MauraIntro, MossdeepCity_Gym_Text_MauraDefeat
	msgbox MossdeepCity_Gym_Text_MauraPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Sylvia::
	trainerbattle_single TRAINER_SYLVIA, MossdeepCity_Gym_Text_SylviaIntro, MossdeepCity_Gym_Text_SylviaDefeat
	msgbox MossdeepCity_Gym_Text_SylviaPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Nate::
	trainerbattle_single TRAINER_NATE, MossdeepCity_Gym_Text_NateIntro, MossdeepCity_Gym_Text_NateDefeat
	msgbox MossdeepCity_Gym_Text_NatePostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Macey::
	trainerbattle_single TRAINER_MACEY, MossdeepCity_Gym_Text_MaceyIntro, MossdeepCity_Gym_Text_MaceyDefeat
	msgbox MossdeepCity_Gym_Text_MaceyPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Clifford::
	trainerbattle_single TRAINER_CLIFFORD, MossdeepCity_Gym_Text_CliffordIntro, MossdeepCity_Gym_Text_CliffordDefeat
	msgbox MossdeepCity_Gym_Text_CliffordPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Nicholas::
	trainerbattle_single TRAINER_NICHOLAS, MossdeepCity_Gym_Text_NicholasIntro, MossdeepCity_Gym_Text_NicholasDefeat
	msgbox MossdeepCity_Gym_Text_NicholasPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Kathleen::
	trainerbattle_single TRAINER_KATHLEEN, MossdeepCity_Gym_Text_KathleenIntro, MossdeepCity_Gym_Text_KathleenDefeat
	msgbox MossdeepCity_Gym_Text_KathleenPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_MOSSDEEP_GYM, MossdeepCity_Gym_EventScript_GymGuidePostVictory
	msgbox MossdeepCity_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

MossdeepCity_Gym_EventScript_GymGuidePostVictory::
	msgbox MossdeepCity_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

@ Leftover from RS, functionally unused
MossdeepCity_Gym_Movement_WaitAfterSwitchUse:
	delay_16
	delay_16
	step_end

MossdeepCity_Gym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_Gym_EventScript_GymStatueCertified
	goto MossdeepCity_Gym_EventScript_GymStatue
	end

MossdeepCity_Gym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_Gym_EventScript_GymStatueCertified
	goto MossdeepCity_Gym_EventScript_GymStatue
	end

MossdeepCity_Gym_EventScript_GymStatueCertified::
	msgbox MossdeepCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_Gym_EventScript_GymStatue::
	msgbox MossdeepCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_Gym_EventScript_YellowFloorSwitch::
	playse SE_SWITCH
	waitse
	playse SE_REPEL
	initrotatingtilepuzzle FALSE
	moverotatingtileobjects 0
	waitmovement 0
	turnrotatingtileobjects
	waitmovement 0
	freerotatingtilepuzzle
	end

MossdeepCity_Gym_EventScript_BlueFloorSwitch::
	playse SE_SWITCH
	waitse
	playse SE_REPEL
	initrotatingtilepuzzle FALSE
	moverotatingtileobjects 1
	waitmovement 0
	turnrotatingtileobjects
	waitmovement 0
	freerotatingtilepuzzle
	end

MossdeepCity_Gym_EventScript_GreenFloorSwitch::
	playse SE_SWITCH
	waitse
	playse SE_REPEL
	initrotatingtilepuzzle FALSE
	moverotatingtileobjects 2
	waitmovement 0
	turnrotatingtileobjects
	waitmovement 0
	freerotatingtilepuzzle
	end

MossdeepCity_Gym_EventScript_PurpleFloorSwitch::
	playse SE_SWITCH
	waitse
	playse SE_REPEL
	initrotatingtilepuzzle FALSE
	moverotatingtileobjects 3
	waitmovement 0
	turnrotatingtileobjects
	waitmovement 0
	freerotatingtilepuzzle
	end

MossdeepCity_Gym_EventScript_RedFloorSwitch::
	playse SE_SWITCH
	waitse
	playse SE_REPEL
	initrotatingtilepuzzle FALSE
	moverotatingtileobjects 4
	waitmovement 0
	turnrotatingtileobjects
	waitmovement 0
	freerotatingtilepuzzle
	end

MossdeepCity_Gym_Text_GymGuideAdvice:
	.string "元気 しとぉや!!\nチャンピオンを 目指す {PLAYER}!!\pこのジムの ジムリーダーは\nエスパータイプの ポケモン使い!\pかくとうタイプや どくタイプの\nポケモンで 挑むと\lものすごい ダメージを くらうぞ!\pしかも 抜群の\nコンビネーションで 攻めてくる!\pだから 君も 勝つために ポケモンとの\n絆を 気張って みせて やれ!$"

MossdeepCity_Gym_Text_GymGuidePostVictory:
	.string "こりゃあ たまげた!!\n君は すごか トレーナーだ!$"

MossdeepCity_Gym_Text_PrestonIntro:
	.string "勝負は 心の 強さで 決まる\n心 弱き ものは 勝てない!$"

MossdeepCity_Gym_Text_PrestonDefeat:
	.string "負けたか!\nオレも 鍛え 直さねばっ!$"

MossdeepCity_Gym_Text_PrestonPostBattle:
	.string "迷った ほうが 負ける\nオレからの 忠告だ!$"

MossdeepCity_Gym_Text_VirgilIntro:
	.string "キミの 才能を 見せて もらおうか!$"

MossdeepCity_Gym_Text_VirgilDefeat:
	.string "素晴らしい 才能の 持ち主だ!$"

MossdeepCity_Gym_Text_VirgilPostBattle:
	.string "世の中に 天才が いるならば\nここの ジムリーダーが そうだ……\pだが もしかすると キミの ほうが\n才能は 上かも しれない……$"

MossdeepCity_Gym_Text_BlakeIntro:
	.string "ふふふ……\n念力で モンスターボールを\l空中に 浮かせて みせよう……\pうおおぉぉぉぉぉ……!\p…… …… ……\n…… …… ……\p調子の 悪い ときも ある……$"

MossdeepCity_Gym_Text_BlakeDefeat:
	.string "ポケモン 勝負も\n調子 わりーっ!$"

MossdeepCity_Gym_Text_BlakePostBattle:
	.string "モンスターボールは 大きすぎた\nこの 綿ぼこり なら 絶対に……\pふううううううっ……!\p…… …… ……\n…… …… ……\p違うぞ!\n鼻息で 飛ばして なんか いないぞ!$"

MossdeepCity_Gym_Text_HannahIntro:
	.string "あなたが アタシに 負けた としても\n落ち込まない ことね!\pあなたが 弱い わけじゃ なくて\nアタシが 強すぎる からよ!$"

MossdeepCity_Gym_Text_HannahDefeat:
	.string "あなたは さらに 強すぎた!$"

MossdeepCity_Gym_Text_HannahPostBattle:
	.string "負けたから って クヨクヨ しないわ\nもっと 修行 すれば いいんだもの!\p前向きな ところが アタシの 取り柄!$"

MossdeepCity_Gym_Text_SamanthaIntro:
	.string "見える……\nあなたの 未来が 見える……\pわたくしに 勝てたら\nあなたの 未来を 教えて あげる!$"

MossdeepCity_Gym_Text_SamanthaDefeat:
	.string "参りました……!$"

MossdeepCity_Gym_Text_SamanthaPostBattle:
	.string "あなたと ジムリーダーさまの 勝負……\nものすごく 激しい 展開……\p結果は……\nわたくしの 口からは 言えない……!$"

MossdeepCity_Gym_Text_MauraIntro:
	.string "あなたが これまで 歩んできた 道のり\nあなたが 経験 してきた 事柄\pすべてを ぶつけて きなさい!$"

MossdeepCity_Gym_Text_MauraDefeat:
	.string "素晴らしい 道のり だわ……!$"

MossdeepCity_Gym_Text_MauraPostBattle:
	.string "頑張った ものには 明るい 未来が\n怠けた ものには 絶望の 明日が\p因果応報……\nすべては 自分に 跳ね返る ものよ……$"

MossdeepCity_Gym_Text_SylviaIntro:
	.string "命を 削って でも\nこの 勝負 勝ってみせるわ……!$"

MossdeepCity_Gym_Text_SylviaDefeat:
	.string "あなたは\n恐ろしい ことを……$"

MossdeepCity_Gym_Text_SylviaPostBattle:
	.string "あたしに 勝ったわね……\n何が 起きても 知らないわよ……!$"

MossdeepCity_Gym_Text_NateIntro:
	.string "ほっほっほ\pエスパータイプの 手強さを\nあなたに 教えて さしあげましょう$"

MossdeepCity_Gym_Text_NateDefeat:
	.string "こ これは これは!\n素晴らしい 戦い方 ですな$"

MossdeepCity_Gym_Text_NatePostBattle:
	.string "わ わたくしは どんなに 負けても\n取り乱しは しませんから$"

MossdeepCity_Gym_Text_KathleenIntro:
	.string "恐ろしい目に 遭わせて やろうかーっ!$"

MossdeepCity_Gym_Text_KathleenDefeat:
	.string "いやあああーっ!$"

MossdeepCity_Gym_Text_KathleenPostBattle:
	.string "あなたの 元気が 移るわ\n早く 行っちゃいなさいよ!$"

MossdeepCity_Gym_Text_CliffordIntro:
	.string "年寄り だからと 言って\n甘く 見て もらっては 困りますよ$"

MossdeepCity_Gym_Text_CliffordDefeat:
	.string "溢れる 若さを 感じる!$"

MossdeepCity_Gym_Text_CliffordPostBattle:
	.string "この ジムの リーダーも そりゃもう!\n若くて 元気 はつらつ ですぞ$"

MossdeepCity_Gym_Text_MaceyIntro:
	.string "まだよ\nまだ ジムリーダーには 会わせないわよ!$"

MossdeepCity_Gym_Text_MaceyDefeat:
	.string "ちょっと! 何なの その 強さ!$"

MossdeepCity_Gym_Text_MaceyPostBattle:
	.string "フン あんたは 強いけど\nエスパー向き では ないわ!\l何だか 戦い方が がさつ だもん!$"

MossdeepCity_Gym_Text_NicholasIntro:
	.string "うぉーっし! おれの\nスーパーポケモン勝負強いパワー を\l受けて みろーっ!$"

MossdeepCity_Gym_Text_NicholasDefeat:
	.string "やられたあああ!$"

MossdeepCity_Gym_Text_NicholasPostBattle:
	.string "よし! 次は\nスペシャルポケモン負けないパワー でも\l開発 するかな?$"

MossdeepCity_Gym_Text_TateAndLizaIntro:
	.string "フウ『へへへ…… ジムリーダーが\pラン『ふふふ…… ジムリーダーが\pフウ『二人も いるんで おどろいた?\nラン『二人も いるんで おどろいた?\pフウ『ぼくたち ふたご!\nラン『あたしたち ふたご!\pフウ『何も 言葉に しなくても\nラン『おたがいの 考えて いることが\pフウ『頭の 中に うかぶから\nラン『通じ合うことが できるのヨ!\pフウ『そんな ぼくたちの コンビネーション\nラン『きみに やぶることが できる?$"

MossdeepCity_Gym_Text_TateAndLizaDefeat:
	.string "フウ『ぼっ ぼくたちの\nラン『コンビネーションが……!\pフウ『やぶれた からには しかたない\nラン『負けを みとめて これを あげるヨ!$"

MossdeepCity_Gym_Text_ReceivedMindBadge:
	.string "{PLAYER}は フウと ランから\nマインドバッジを もらった!$"

MossdeepCity_Gym_Text_ExplainMindBadgeTakeThis:
	.string "フウ『マインドバッジには ポケモンの\nとくこうと とくぼうを 高める\lこうかが ひめられている!\pラン『それから ダイビング という\nひでんわざも 使えるように なるヨ!\pフウ『あと これも 持っていきなよ!$"

MossdeepCity_Gym_Text_ExplainCalmMind:
	.string "フウ『その わざマシン04には\nラン『めいそうが 入ってるヨ!\pフウ『ポケモンの とくこうと\nラン『ポケモンの とくぼうを\pフウ『高めてくれる わざ なんだ!\nラン『エスパーポケモンに ぴったりだヨ!\p…… …… ……$"

MossdeepCity_Gym_Text_RegisteredTateAndLiza:
	.string "ジムリーダー フウとランを\nポケナビに 登録 した!$"

MossdeepCity_Gym_Text_TateAndLizaPostBattle:
	.string "フウ『兄弟の きずな より\nきみと ポケモンとの きずなの ほうが\lはるかに 強かった みたいだね……\pラン『あなたなら もっと 強くなれる!\n戦った あたしたちには 分かるわ!$"

MossdeepCity_Gym_Text_TateAndLizaNeedTwoMons:
	.string "フウ『へへへ…… ジムリーダーが\pラン『二人も いるんで おどろいた?\pフウ『あら? 戦える ポケモンが\nラン『いっぴき しか いないヨ!\pフウ『それでは 戦えないね!\nラン『しょうぶを 楽しみたいから\lもっと ポケモン 連れてきてヨ!$"

MossdeepCity_Gym_Text_GymStatue:
	.string "トクサネシティ ポケモンジム$"

MossdeepCity_Gym_Text_GymStatueCertified:
	.string "トクサネシティ ポケモンジム\pフウ ラン 認定 トレーナー!\n{PLAYER}$"

MossdeepCity_Gym_Text_TateAndLizaPreRematch:
	.string "フウ『ポケモンは……\nラン『ポケモンは……\pフウ『組み合わせを 変えると\nラン『戦い方も 変わるよね\pフウ『でも ぼくは……\nラン『でも あたしは……\pフウ『いつでも ランと いっしょ!\nラン『いつでも フウと いっしょ!\pフウ『ぼくたちの コンビネーション\nラン『なんどでも 見せて あげるわ!$"

MossdeepCity_Gym_Text_TateAndLizaRematchDefeat:
	.string "フウ『きみと ポケモンって\nラン『まるで 兄弟 みたい!$"

MossdeepCity_Gym_Text_TateAndLizaPostRematch:
	.string "フウ『なんど たおされたって\nまた 立ち直って みせるからね!\pラン『だって あたしたち 二人\n力を 合わせて がんばれるもの!$"

MossdeepCity_Gym_Text_TateAndLizaRematchNeedTwoMons:
	.string "フウ『また ぼくたちと……\nラン『また あたしたちと……\pフウ『しょうぶを しに 来てくれたんだね\nラン『しょうぶを しに 来てくれたんだね\pフウ『でも……\nラン『あなた 戦える ポケモンを\pフウ『1ひきしか 持って いないよ!\nラン『1ひきしか 持って いないわ!\pフウ『できれば 2ひき 以上の\nラン『ポケモンを 持って また 来てね!$"
