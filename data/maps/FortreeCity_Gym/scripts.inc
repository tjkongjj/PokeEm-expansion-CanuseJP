FortreeCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeCity_Gym_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, FortreeCity_Gym_OnWarp
	.byte 0

FortreeCity_Gym_OnTransition:
	special RotatingGate_InitPuzzle
	setflag FLAG_TEMP_HIDE_FOLLOWER @ Hide follower bc of rotating gates
	end

FortreeCity_Gym_OnWarp:
	map_script_2 VAR_TEMP_0, VAR_TEMP_0, FortreeCity_Gym_EventScript_InitRotatingGates
	.2byte 0

@ NOTE: This rotating gate puzzle makes use of VAR_TEMP_0 - VAR_TEMP_3
FortreeCity_Gym_EventScript_InitRotatingGates::
	special RotatingGate_InitPuzzleAndGraphics
	end

FortreeCity_Gym_EventScript_Winona::
	trainerbattle_single TRAINER_WINONA_1, FortreeCity_Gym_Text_WinonaIntro, FortreeCity_Gym_Text_WinonaDefeat, FortreeCity_Gym_EventScript_WinonaDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, FortreeCity_Gym_EventScript_WinonaRematch
	goto_if_unset FLAG_RECEIVED_TM_AERIAL_ACE, FortreeCity_Gym_EventScript_GiveAerialAce2
	msgbox FortreeCity_Gym_Text_WinonaPostBattle, MSGBOX_DEFAULT
	release
	end

FortreeCity_Gym_EventScript_WinonaDefeated::
	message FortreeCity_Gym_Text_ReceivedFeatherBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox FortreeCity_Gym_Text_ExplainFeatherBadgeTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_FORTREE_GYM
	setflag FLAG_BADGE06_GET
	setvar VAR_0x8008, 6
	call Common_EventScript_SetGymTrainers
	call FortreeCity_Gym_EventScript_GiveAerialAce
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox FortreeCity_Gym_Text_RegisteredWinona, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_WINONA_MATCH_CALL
	setvar VAR_SCOTT_FORTREE_CALL_STEP_COUNTER, 0
	setflag FLAG_SCOTT_CALL_FORTREE_GYM
	release
	end

FortreeCity_Gym_EventScript_GiveAerialAce2::
	giveitem ITEM_TM_AERIAL_ACE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox FortreeCity_Gym_Text_ExplainAerialAce, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_AERIAL_ACE
	release
	end

FortreeCity_Gym_EventScript_GiveAerialAce::
	giveitem ITEM_TM_AERIAL_ACE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox FortreeCity_Gym_Text_ExplainAerialAce, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_AERIAL_ACE
	return

FortreeCity_Gym_EventScript_WinonaRematch::
	trainerbattle_rematch_double TRAINER_WINONA_1, FortreeCity_Gym_Text_WinonaPreRematch, FortreeCity_Gym_Text_WinonaRematchDefeat, FortreeCity_Gym_Text_WinonaRematchNeedTwoMons
	msgbox FortreeCity_Gym_Text_WinonaPostRematch, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Jared::
	trainerbattle_single TRAINER_JARED, FortreeCity_Gym_Text_JaredIntro, FortreeCity_Gym_Text_JaredDefeat
	msgbox FortreeCity_Gym_Text_JaredPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Edwardo::
	trainerbattle_single TRAINER_EDWARDO, FortreeCity_Gym_Text_EdwardoIntro, FortreeCity_Gym_Text_EdwardoDefeat
	msgbox FortreeCity_Gym_Text_EdwardoPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Flint::
	trainerbattle_single TRAINER_FLINT, FortreeCity_Gym_Text_FlintIntro, FortreeCity_Gym_Text_FlintDefeat
	msgbox FortreeCity_Gym_Text_FlintPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Ashley::
	trainerbattle_single TRAINER_ASHLEY, FortreeCity_Gym_Text_AshleyIntro, FortreeCity_Gym_Text_AshleyDefeat
	msgbox FortreeCity_Gym_Text_AshleyPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Humberto::
	trainerbattle_single TRAINER_HUMBERTO, FortreeCity_Gym_Text_HumbertoIntro, FortreeCity_Gym_Text_HumbertoDefeat
	msgbox FortreeCity_Gym_Text_HumbertoPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Darius::
	trainerbattle_single TRAINER_DARIUS, FortreeCity_Gym_Text_DariusIntro, FortreeCity_Gym_Text_DariusDefeat
	msgbox FortreeCity_Gym_Text_DariusPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_FORTREE_GYM, FortreeCity_Gym_EventScript_GymGuidePostVictory
	msgbox FortreeCity_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

FortreeCity_Gym_EventScript_GymGuidePostVictory::
	msgbox FortreeCity_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

FortreeCity_Gym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE06_GET, FortreeCity_Gym_EventScript_GymStatueCertified
	goto FortreeCity_Gym_EventScript_GymStatue
	end

FortreeCity_Gym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE06_GET, FortreeCity_Gym_EventScript_GymStatueCertified
	goto FortreeCity_Gym_EventScript_GymStatue
	end

FortreeCity_Gym_EventScript_GymStatueCertified::
	msgbox FortreeCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

FortreeCity_Gym_EventScript_GymStatue::
	msgbox FortreeCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

FortreeCity_Gym_Text_GymGuideAdvice:
	.string "元気 しとぉや!!\nチャンピオンを 目指す {PLAYER}!!\pヒワマキシティ ジムの リーダー ナギは\nひこうタイプ ポケモンの 使い手だ!\pこの 回転扉 だらけの\nジムの 奥で\p彼女は 新たな チャレンジャーが\n羽ばたこうと するのを 待っている!\pじゃ 気張ってこォー!!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

FortreeCity_Gym_Text_GymGuidePostVictory:
	.string "えんやっと 君は 羽ばたいたッ!"
	.string "$"

FortreeCity_Gym_Text_JaredIntro:
	.string "華麗な 鳥ポケモンの 戦いを\n見せて やるぜっ!"
	.string "$"

FortreeCity_Gym_Text_JaredDefeat:
	.string "君…… 強いんだな……"
	.string "$"

FortreeCity_Gym_Text_JaredPostBattle:
	.string "トレーナーは 頭の 回転も\n速く なければ 務まらないぜ!\p君は リーダーの ところまで\nちゃんと たどり着く ことが できるかい?"
	.string ""
	.string ""
	.string "$"

FortreeCity_Gym_Text_EdwardoIntro:
	.string "鳥ポケモンを 愛する ものは\nこの ジムを 目標と している!\pヒワマキ ジムの 一員 として\n負ける わけには いかないんだ!"
	.string ""
	.string ""
	.string "$"

FortreeCity_Gym_Text_EdwardoDefeat:
	.string "オレには 荷が 重すぎたか……!"
	.string "$"

FortreeCity_Gym_Text_EdwardoPostBattle:
	.string "世界は 広い\n強い トレーナーは たくさん いる\pオレも ここで 修行を 続けて\n強くなって みせるよ!"
	.string ""
	.string ""
	.string "$"

FortreeCity_Gym_Text_FlintIntro:
	.string "ジムリーダーの ナギさんの\n手を わずらわせるまでも ない!\pきみの 相手は オレで 十分!"
	.string ""
	.string "$"

FortreeCity_Gym_Text_FlintDefeat:
	.string "ナギさん…… 負けました……!"
	.string "$"

FortreeCity_Gym_Text_FlintPostBattle:
	.string "ナギさんは かわいくて 強い……\nほんと 最高の リーダーだよ!\p……ポッ"
	.string ""
	.string "$"

FortreeCity_Gym_Text_AshleyIntro:
	.string "ナギさんの 教えを 受けた あたし!\nそう 簡単に 倒されないわ!"
	.string "$"

FortreeCity_Gym_Text_AshleyDefeat:
	.string "倒され ちゃった……$"

FortreeCity_Gym_Text_AshleyPostBattle:
	.string "ナギさんが いてくれるから\nヒワマキの 人は 安心して 暮らせるの"
	.string "$"

FortreeCity_Gym_Text_HumbertoIntro:
	.string "ナギさまが 戦われる ときの\nあの 凛々しい お顔……\pおまえ なんかにゃ 見せられないぜ!"
	.string ""
	.string ""
	.string "$"

FortreeCity_Gym_Text_HumbertoDefeat:
	.string "うう!\nおれでは 止められ なかった"
	.string "$"

FortreeCity_Gym_Text_HumbertoPostBattle:
	.string "ナギさまに 見とれて\nボロ負け しないように\l注意するんだな!"
	.string ""
	.string "$"

FortreeCity_Gym_Text_DariusIntro:
	.string "ひこうタイプ って 言っても\nいろんな ポケモンが いるんだぜ!\lおまえ それ 分かってる?"
	.string ""
	.string "$"

FortreeCity_Gym_Text_DariusDefeat:
	.string "なかなか 分かってるな!$"

FortreeCity_Gym_Text_DariusPostBattle:
	.string "僕は 負けたけど\nナギ リーダーの ポケモンは\lほんと 手強いぞ!"
	.string ""
	.string "$"

FortreeCity_Gym_Text_WinonaIntro:
	.string "わたしは この ヒワマキ ジムで\nリーダーを している ナギ……\p鳥ポケモンと 心を 通わし\n一緒に 大空を 舞い……\pどんな 苦しい 勝負も\n優雅に 勝ってみせる……\pさあ わたしと ポケモンが 織りなす\n華麗な 舞いを 見せましょう!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

FortreeCity_Gym_Text_WinonaDefeat:
	.string "わたしより 華麗に\nポケモンを 戦わせる 人……\l初めて 会いました……\pその 実力を 認め\nこの ジムバッジを お渡しします!"
	.string ""
	.string ""
	.string ""
	.string "$"

FortreeCity_Gym_Text_ReceivedFeatherBadge:
	.string "{PLAYER}は ナギから\nフェザーバッジを もらった!"
	.string "$"

FortreeCity_Gym_Text_ExplainFeatherBadgeTakeThis:
	.string "フェザーバッジを 付けてると\n人から もらった ポケモンでも\lレベル70までの ポケモンなら\l言うことを 素直に 聞いてくれます!\p秘伝技の そらをとぶ を\n使える ようにも なります!\pそして これを\nあなたに プレゼント します"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

FortreeCity_Gym_Text_ExplainAerialAce:
	.string "技マシン40の 中身は\nつばめがえし!\pその 素早さ……\nどんな ポケモンでも\l避けることは できないでしょう!\p…… …… ……"
	.string ""
	.string ""
	.string "$"

FortreeCity_Gym_Text_RegisteredWinona:
	.string "ジムリーダー ナギを\nポケナビに 登録 した!"
	.string "$"

FortreeCity_Gym_Text_WinonaPostBattle:
	.string "あなたには 負けました けど\pわたしは これからも\n鳥ポケモンに こだわって いきます"
	.string "$"

FortreeCity_Gym_Text_GymStatue:
	.string "ヒワマキシティ ポケモンジム$"

FortreeCity_Gym_Text_GymStatueCertified:
	.string "ヒワマキシティ ポケモンジム\pナギ 認定 トレーナー!\n{PLAYER}"
	.string ""
	.string "$"

FortreeCity_Gym_Text_WinonaPreRematch:
	.string "ナギ『人は 地上に いる 限り\n引力から 逃れることは できない\pでも 全力で 羽ばたけば\n空を 飛ぶことは できるのです\pチャンピオンにまで 上り詰めた\nあなたの 実力\lもう一度 見せて いただきますわ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

FortreeCity_Gym_Text_WinonaRematchDefeat:
	.string "やはり 届かなかった……$"

FortreeCity_Gym_Text_WinonaPostRematch:
	.string "ナギ『たとえ 勝負に 負けても\n心の 翼が 折れて いなければ\l何度でも 浮かび 上がれる……\pわたしは そう 信じて いますよ!"
	.string ""
	.string ""
	.string ""
	.string "$"

FortreeCity_Gym_Text_WinonaRematchNeedTwoMons:
	.string "ナギ『人は 地上に いる 限り\n引力から 逃れることは できない\pでも 全力で 羽ばたけば\n空を 飛ぶことは できるのです\pチャンピオンにまで 上り詰めた\nあなたの 実力\lもう一度 見せて いただきますわ!\n……あら? 戦える ポケモンを\n1匹しか 持っていませんね\pせめて 2匹 以上の\nポケモンを 持って また 来てください"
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
