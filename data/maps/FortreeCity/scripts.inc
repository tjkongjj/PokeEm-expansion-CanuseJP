FortreeCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeCity_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, FortreeCity_OnResume
	.byte 0

FortreeCity_OnTransition:
	setflag FLAG_VISITED_FORTREE_CITY
	end

FortreeCity_OnResume:
	setstepcallback STEP_CB_FORTREE_BRIDGE
	end

FortreeCity_EventScript_Man::
	msgbox FortreeCity_Text_SawGiganticPokemonInSky, MSGBOX_NPC
	end

FortreeCity_EventScript_Woman::
	lock
	faceplayer
	goto_if_set FLAG_KECLEON_FLED_FORTREE, FortreeCity_EventScript_WomanGymAccessible
	msgbox FortreeCity_Text_SomethingBlockingGym, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_WomanGymAccessible::
	msgbox FortreeCity_Text_ThisTimeIllBeatWinona, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_Girl::
	msgbox FortreeCity_Text_TreesGrowByDrinkingRainwater, MSGBOX_NPC
	end

FortreeCity_EventScript_OldMan::
	msgbox FortreeCity_Text_EveryoneHealthyAndLively, MSGBOX_NPC
	end

FortreeCity_EventScript_Boy::
	msgbox FortreeCity_Text_BugPokemonComeThroughWindow, MSGBOX_NPC
	end

FortreeCity_EventScript_GameboyKid::
	msgbox FortreeCity_Text_PokemonThatEvolveWhenTraded, MSGBOX_NPC
	end

FortreeCity_EventScript_CitySign::
	msgbox FortreeCity_Text_CitySign, MSGBOX_SIGN
	end

FortreeCity_EventScript_GymSign::
	msgbox FortreeCity_Text_GymSign, MSGBOX_SIGN
	end

FortreeCity_EventScript_Kecleon::
	lock
	faceplayer
	checkitem ITEM_DEVON_SCOPE
	goto_if_eq VAR_RESULT, TRUE, FortreeCity_EventScript_AskUseDevonScope
	msgbox FortreeCity_Text_SomethingUnseeable, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_AskUseDevonScope::
	msgbox FortreeCity_Text_UnseeableUseDevonScope, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FortreeCity_EventScript_UseDevonScope
	release
	end

FortreeCity_EventScript_UseDevonScope::
	msgbox FortreeCity_Text_UsedDevonScopePokemonFled, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Movement_KecleonAppears
	waitmovement 0
	waitse
	playmoncry SPECIES_KECLEON, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	applymovement VAR_LAST_TALKED, FortreeCity_Movement_KecleonFlee
	waitmovement 0
	removeobject VAR_LAST_TALKED
	setflag FLAG_KECLEON_FLED_FORTREE
	release
	end

FortreeCity_Movement_KecleonFlee:
	walk_right
	step_end

FortreeCity_Text_SawGiganticPokemonInSky:
	.string "誰も 信じて くれないけど\n大きな ポケモンが 体を くねらせ\l空を 飛んでいるのを 見たんだ……\pそいつは 131番 水道の 方へ\n飛んでいったよ……\p……ところで\nなんか 君 コゲくさいね\p火山に でも 行ってきた?"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

FortreeCity_Text_SomethingBlockingGym:
	.string "ポケモンジムに 行きたいのに\n何かが 道を 塞いでいるのよ!\pせっかく 120番 道路で\nポケモン 育てて 来たのに!"
	.string ""
	.string ""
	.string "$"

FortreeCity_Text_ThisTimeIllBeatWinona:
	.string "あたしの 自慢の ポケモンで\n今度こそ ナギさんに 勝ってみせるわ!"
	.string "$"

FortreeCity_Text_TreesGrowByDrinkingRainwater:
	.string "雨が 地面に 吸い込まれて\nその 水を 吸って 木が育つ……\p水と 土が 両方 あるから\nこの ヒワマキシティも あるのよね"
	.string ""
	.string ""
	.string "$"

FortreeCity_Text_EveryoneHealthyAndLively:
	.string "この町は 木の上に\n家を 建てて 暮らしている……\pそのせいか みんな 元気で\nイキイキと している のですよ\pわしも この町に 来てから\n30年ほど 若返った 気分です"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

FortreeCity_Text_BugPokemonComeThroughWindow:
	.string "木の上で 暮らすのは いいんだけど\pときどき 窓の 外から\n虫ポケモンが 入って きたりして\lびっくり しちゃうんだよね"
	.string ""
	.string ""
	.string "$"

FortreeCity_Text_PokemonThatEvolveWhenTraded:
	.string "友だちと 交換を すると\n進化 する ポケモンが いるんだって!"
	.string "$"

FortreeCity_Text_SomethingUnseeable:
	.string "見えない 何かが いるようだ$"

FortreeCity_Text_UnseeableUseDevonScope:
	.string "見えない 何かが いるようだ\pデボンスコープを 使いますか?"
	.string "$"

FortreeCity_Text_UsedDevonScopePokemonFled:
	.string "{PLAYER}は\nデボンスコープを 使った!\p透明に なっていた\nポケモンの 姿が 丸分かりだ!\pポケモンは\n驚いて 逃げ出した!"
	.string ""
	.string ""
	.string "$"

FortreeCity_Text_CitySign:
	.string "ここは ヒワマキ シティ\n木の 上で 自然と たわむれる 町"
	.string ""
	.string "$"

FortreeCity_Text_GymSign:
	.string "ヒワマキ シティ ポケモンジム\nリーダー ナギ\l世界に 羽ばたく 鳥使い!"
	.string ""
	.string ""
	.string "$"
