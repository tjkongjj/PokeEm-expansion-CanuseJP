SootopolisCity_Gym_1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SootopolisCity_Gym_1F_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, SootopolisCity_Gym_1F_OnResume
	map_script MAP_SCRIPT_ON_LOAD, SootopolisCity_Gym_1F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, SootopolisCity_Gym_1F_OnTransition
	.byte 0

SootopolisCity_Gym_1F_OnTransition:
	setvar VAR_ICE_STEP_COUNT, 1
	end

SootopolisCity_Gym_1F_OnResume:
	setstepcallback STEP_CB_SOOTOPOLIS_ICE
	end

SootopolisCity_Gym_1F_OnLoad:
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special SetSootopolisGymCrackedIceMetatiles
	end

SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles::
	goto_if_lt VAR_ICE_STEP_COUNT, 8, SootopolisCity_Gym_1F_EventScript_StopCheckingStairs  @ All stairs ice
	goto_if_lt VAR_ICE_STEP_COUNT, 28, SootopolisCity_Gym_1F_EventScript_OpenFirstStairs
	goto_if_lt VAR_ICE_STEP_COUNT, 67, SootopolisCity_Gym_1F_EventScript_OpenFirstAndSecondStairs
	setmetatile 8, 4, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 5, METATILE_SootopolisGym_Stairs, FALSE
SootopolisCity_Gym_1F_EventScript_OpenFirstAndSecondStairs::
	setmetatile 8, 10, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 11, METATILE_SootopolisGym_Stairs, FALSE
SootopolisCity_Gym_1F_EventScript_OpenFirstStairs::
	setmetatile 8, 15, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 16, METATILE_SootopolisGym_Stairs, FALSE
SootopolisCity_Gym_1F_EventScript_StopCheckingStairs::
	return

SootopolisCity_Gym_1F_OnFrame:
	map_script_2 VAR_ICE_STEP_COUNT, 8, SootopolisCity_Gym_1F_EventScript_UnlockFirstStairs
	map_script_2 VAR_ICE_STEP_COUNT, 28, SootopolisCity_Gym_1F_EventScript_UnlockSecondStairs
	map_script_2 VAR_ICE_STEP_COUNT, 67, SootopolisCity_Gym_1F_EventScript_UnlockThirdStairs
	map_script_2 VAR_ICE_STEP_COUNT, 0, SootopolisCity_Gym_1F_EventScript_FallThroughIce
	.2byte 0

SootopolisCity_Gym_1F_EventScript_UnlockFirstStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_ICE_STAIRS
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

SootopolisCity_Gym_1F_EventScript_UnlockSecondStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_ICE_STAIRS
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

SootopolisCity_Gym_1F_EventScript_UnlockThirdStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_ICE_STAIRS
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

SootopolisCity_Gym_1F_EventScript_FallThroughIce::
	lockall
	delay 20
	applymovement LOCALID_PLAYER, SootopolisCity_Gym_1F_Movement_FallThroughIce
	waitmovement 0
	playse SE_FALL
	delay 60
	warphole MAP_SOOTOPOLIS_CITY_GYM_B1F
	waitstate
	end

SootopolisCity_Gym_1F_Movement_FallThroughIce:
	set_invisible
	step_end

SootopolisCity_Gym_1F_EventScript_Juan::
	trainerbattle_single TRAINER_JUAN_1, SootopolisCity_Gym_1F_Text_JuanIntro, SootopolisCity_Gym_1F_Text_JuanDefeat, SootopolisCity_Gym_1F_EventScript_JuanDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, SootopolisCity_Gym_1F_EventScript_JuanRematch
	goto_if_unset FLAG_RECEIVED_TM_WATER_PULSE, SootopolisCity_Gym_1F_EventScript_GiveWaterPulse2
	goto_if_unset FLAG_RECEIVED_TERA_ORB, SootopolisCity_Gym_1F_EventScript_GiveTeraOrb2
	goto_if_unset FLAG_BADGE06_GET, SootopolisCity_Gym_1F_EventScript_GoGetFortreeBadge
	msgbox SootopolisCity_Gym_1F_Text_JuanPostBattle, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Gym_1F_EventScript_JuanDefeated::
	message SootopolisCity_Gym_1F_Text_ReceivedRainBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox SootopolisCity_Gym_1F_Text_ExplainRainBadgeTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_SOOTOPOLIS_GYM
	setflag FLAG_BADGE08_GET
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_RESIDENTS
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_STEVEN
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_WALLACE
	setvar VAR_SOOTOPOLIS_CITY_STATE, 6
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_MAN_1
	setvar VAR_0x8008, 8
	call Common_EventScript_SetGymTrainers
	call SootopolisCity_Gym_1F_EventScript_GiveWaterPulse
	call SootopolisCity_Gym_1F_EventScript_GiveTeraOrb
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox SootopolisCity_Gym_1F_Text_RegisteredJuan, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_JUAN_MATCH_CALL
	release
	end

SootopolisCity_Gym_1F_EventScript_GiveWaterPulse::
	giveitem ITEM_TM_WATER_PULSE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox SootopolisCity_Gym_1F_Text_ExplainWaterPulse, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_WATER_PULSE
	return

SootopolisCity_Gym_1F_EventScript_GiveWaterPulse2::
	giveitem ITEM_TM_WATER_PULSE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox SootopolisCity_Gym_1F_Text_ExplainWaterPulse, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_WATER_PULSE
	release
	end

SootopolisCity_Gym_1F_EventScript_GiveTeraOrb::
	goto_if_set FLAG_RECEIVED_TERA_ORB, SootopolisCity_Gym_1F_EventScript_GiveTeraOrbReturn
	msgbox SootopolisCity_Gym_1F_Text_ExplainTeraOrb, MSGBOX_DEFAULT
	giveitem ITEM_TERA_ORB
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	setflag FLAG_RECEIVED_TERA_ORB
	setflag FLAG_EXPANSION_TERA_ORB_CHARGED
SootopolisCity_Gym_1F_EventScript_GiveTeraOrbReturn::
	return

SootopolisCity_Gym_1F_EventScript_GiveTeraOrb2::
	msgbox SootopolisCity_Gym_1F_Text_ExplainTeraOrb, MSGBOX_DEFAULT
	giveitem ITEM_TERA_ORB
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TERA_ORB
	setflag FLAG_EXPANSION_TERA_ORB_CHARGED
	release
	end

SootopolisCity_Gym_1F_EventScript_GoGetFortreeBadge::
	msgbox SootopolisCity_Gym_1F_Text_GoGetFortreeBadge, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Gym_1F_EventScript_JuanRematch::
	trainerbattle_rematch TRAINER_JUAN_1, SootopolisCity_Gym_1F_Text_JuanPreRematch, SootopolisCity_Gym_1F_Text_JuanRematchDefeat
	msgbox SootopolisCity_Gym_1F_Text_JuanPostRematch, MSGBOX_AUTOCLOSE
	end

SootopolisCity_Gym_1F_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_SOOTOPOLIS_GYM, SootopolisCity_Gym_1F_EventScript_GymGuidePostVictory
	msgbox SootopolisCity_Gym_1F_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Gym_1F_EventScript_GymGuidePostVictory::
	msgbox SootopolisCity_Gym_1F_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Gym_1F_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE08_GET, SootopolisCity_Gym_1F_EventScript_GymStatueCertified
	goto SootopolisCity_Gym_1F_EventScript_GymStatue
	end

SootopolisCity_Gym_1F_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE08_GET, SootopolisCity_Gym_1F_EventScript_GymStatueCertified
	goto SootopolisCity_Gym_1F_EventScript_GymStatue
	end

SootopolisCity_Gym_1F_EventScript_GymStatueCertified::
	msgbox SootopolisCity_Gym_1F_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_Gym_1F_EventScript_GymStatue::
	msgbox SootopolisCity_Gym_1F_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_Gym_1F_Text_GymGuideAdvice:
	.string "元気 しとぉや!!\nチャンピオンを 目指す {PLAYER}!!\pルネシティの ジムリーダー アダンは\nみずタイプ ポケモンを 使いこなす!\pそして アダンがいる ところ までは\n氷の 床が 行く手を 遮る……\pごめんな! 君に 教えて\nあげられるのは ここまで なんだ……!\pあとは 自分で 気張ってくれッ!$"

SootopolisCity_Gym_1F_Text_GymGuidePostVictory:
	.string "ホウエンで 一番 強いと 言われる\nアダンに 勝ったのかあ!!\pよし! 君の\nトレーナーカードを 見たまえ!\pすべての バッジが 揃っているなら\nいよいよ ポケモンリーグ 挑戦だ!$"

SootopolisCity_Gym_1F_Text_JuanIntro:
	.string "ユーは 知っていますか?\pミクリに ポケモンを 教えたのは\n何を隠そう このアダン……\lすなわち わたくし だということを\p一度は ジムリーダーから 身を引き\nこのジムも 彼に 任せて いましたが\lちょっとした リーズン……\lすなわち 理由が 出来ましてね\lもう一度 カムバック したのです\p……おっと\nおしゃべりは これくらいにして\lそろそろ 勝負を 始めましょう\pさあ 存分に ご覧なさい\nわたしと ポケモンが 織りなす\l水の イリュージョンを!$"

@ NOTE: This defeat text actually causes a buffer overflow. It's about 50 bytes too long for
@ the gDisplayedStringBattle buffer that it's put into, and it stomps all over the gBattleTextBuffs
@ after, as well as the otherwise unused array after that. One wonders if that's the reason for
@ the existence of that unused array of ints.
SootopolisCity_Gym_1F_Text_JuanDefeat:
	.string "たははは! ユー アー ウィナー!\nすなわち わたくしの 負けです\pユーには 誰にも 負けない\n才能の 煌めきが 感じられます!\pしかし わたくしや ミクリに 比べると\nちょっと 華やかさが 足りませんな!\pわたしの 服でも\n貸して あげましょうか?\p…… …… ……\n…… …… ……\pはっはっは ジョークですよ!\nユーには 服の 代わりに\lこの レインバッジを 差し上げましょう!$"

SootopolisCity_Gym_1F_Text_ReceivedRainBadge:
	.string "{PLAYER}は アダンから\nレインバッジを もらった!$"

SootopolisCity_Gym_1F_Text_ExplainRainBadgeTakeThis:
	.string "レインバッジを 持っていると\nすべての ポケモンが\lユーに 対して 素直に なるでしょう\p激しく 流れる 滝も\nひでんわざ たきのぼりを 使って\l上れる ように してくれます\pそれから わたくしとの 勝負を\n忘れないように これを……$"

SootopolisCity_Gym_1F_Text_ExplainWaterPulse:
	.string "ユーに 渡した その わざマシン\n中身は みずのはどう\p使うと 時折 超音波で\n相手を 混乱 させるのです!\p…… …… ……$"

SootopolisCity_Gym_1F_Text_ExplainTeraOrb:
	.string "わたくしが 使っていた テラスタルは\n"
	.string "この テラスタルオーブが あれば\l"
	.string "ユーにも 使えるのです!$"

SootopolisCity_Gym_1F_Text_RegisteredJuan:
	.string "ジムリーダー アダンを\nポケナビに 登録 した!$"

SootopolisCity_Gym_1F_Text_JuanPostBattle:
	.string "ホウエンで 集められる\nすべての ジムバッジを 手に入れた\lトレーナーが 行くべき 場所\pそれが ポケモンリーグ\pポケモンリーグに 行くならば\nホウエン地方の 最果て\lサイユウという 島に 向かうのです$"

SootopolisCity_Gym_1F_Text_GoGetFortreeBadge:
	.string "ホウエンで 集められる\nジムバッジは あと 一つ\pユーが ポケモンリーグに 挑む つもりなら\nヒワマキの ポケモンジムで\l残りの バッジを 手に入れるのです$"

SootopolisCity_Gym_1F_Text_GymStatue:
	.string "ルネシティ ポケモンジム$"

SootopolisCity_Gym_1F_Text_GymStatueCertified:
	.string "ルネシティ ポケモンジム\pアダン 認定 トレーナー!\n{PLAYER}$"

SootopolisCity_Gym_1F_Text_JuanPreRematch:
	.string "アダン『いつもの サイレンス……\n静けさを 取り戻した このジムに\pまたもや 若き タイフーンが\n腕試しに 現れましたね!\pいいですとも!\p何度でも ユーの 相手を\nして 差し上げましょう!$"

SootopolisCity_Gym_1F_Text_JuanRematchDefeat:
	.string "たははは! ユー アー ウィナー!\nまたしても わたくしの 負けです$"

SootopolisCity_Gym_1F_Text_JuanPostRematch:
	.string "アダン『わたしの 弟子に なれと 言っても\nきっと ユーは 断る でしょうね\pせめて わたしが 着ている コートを\nプレゼント したいの ですが……\l恐らく ユーは 受け取らない でしょう\pそれが ジェントルマン というものです\nほっほっほっほ!$"

SootopolisCity_Gym_1F_Text_JuanRematchNeedTwoMons:
	.string "アダン『いつもの サイレンス……\n静けさを 取り戻した このジムに\pまたもや 若き タイフーンが\n腕試しに 現れましたね!\pいいですとも!\n何度でも ユーの 相手を……\p……アハン?\nユーは 戦える ポケモンを\l1匹しか 持っていない ようですね\p願わくば 2匹 以上の\nポケモンを 持ってきて プリーズ$"
