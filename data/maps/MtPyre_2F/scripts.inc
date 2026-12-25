MtPyre_2F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CaveHole_CheckFallDownHole
	map_script MAP_SCRIPT_ON_TRANSITION, CaveHole_FixCrackedGround
	map_script MAP_SCRIPT_ON_RESUME, MtPyre_2F_SetHoleWarp
	.byte 0

MtPyre_2F_SetHoleWarp:
	setstepcallback STEP_CB_CRACKED_FLOOR
	setholewarp MAP_MT_PYRE_1F
	end

MtPyre_2F_EventScript_Woman::
	msgbox MtPyre_2F_Text_MemoriesOfSkitty, MSGBOX_NPC
	end

MtPyre_2F_EventScript_PokefanM::
	msgbox MtPyre_2F_Text_TumbledFromFloorAbove, MSGBOX_NPC
	end

MtPyre_2F_EventScript_Mark::
	trainerbattle_single TRAINER_MARK, MtPyre_2F_Text_MarkIntro, MtPyre_2F_Text_MarkDefeat
	msgbox MtPyre_2F_Text_MarkPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_2F_EventScript_Luke::
	trainerbattle_double TRAINER_DEZ_AND_LUKE, MtPyre_2F_Text_LukeIntro, MtPyre_2F_Text_LukeDefeat, MtPyre_2F_Text_LukeNotEnoughMons
	msgbox MtPyre_2F_Text_LukePostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_2F_EventScript_Dez::
	trainerbattle_double TRAINER_DEZ_AND_LUKE, MtPyre_2F_Text_DezIntro, MtPyre_2F_Text_DezDefeat, MtPyre_2F_Text_DezNotEnoughMons
	msgbox MtPyre_2F_Text_DezPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_2F_EventScript_Leah::
	trainerbattle_single TRAINER_LEAH, MtPyre_2F_Text_LeahIntro, MtPyre_2F_Text_LeahDefeat, MtPyre_2F_EventScript_LeahShopGuide
	msgbox MtPyre_2F_Text_LeahPostBattle, MSGBOX_AUTOCLOSE
	lock
	faceplayer
	msgbox MtPyre_2F_Text_LeahShop, MSGBOX_DEFAULT
	pokemart MtPyre_2F_Pokemart_Leah
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

@ Runs right after the first victory only: announce the shop, no mart yet.
@ The mart itself opens from the fall-through above when talked to again.
MtPyre_2F_EventScript_LeahShopGuide::
	msgbox MtPyre_2F_Text_LeahShopGuide, MSGBOX_DEFAULT
	release
	end

	.align 2
MtPyre_2F_Pokemart_Leah:
	.2byte ITEM_REAPER_CLOTH
	pokemartlistend

MtPyre_2F_Text_LeahShop:
	.string "{JPN}れいかいのぬのを\n売ってるよ 買っていく?$"

MtPyre_2F_Text_LeahShopGuide:
	.string "{JPN}れいかいのぬのも 売ってるよ\n買いたいときは 声を かけてね$"

MtPyre_2F_EventScript_Zander::
	trainerbattle_single TRAINER_ZANDER, MtPyre_2F_Text_ZanderIntro, MtPyre_2F_Text_ZanderDefeat
	msgbox MtPyre_2F_Text_ZanderPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_2F_Text_MemoriesOfSkitty:
	.string "かわいかった エネコとの 思い出……\n思い出すだけで 涙が 溢れる……"
	.string "$"

MtPyre_2F_Text_TumbledFromFloorAbove:
	.string "アイタタタ…… 床の そこかしこに\n穴が 開いているのに 気づかないで\lおじさん 上から 落ちてしまったよ"
	.string ""
	.string ""
	.string "$"

MtPyre_2F_Text_MarkIntro:
	.string "おまえも ポケモン 探しに 来たのか?\n後から 来た くせに 生意気だ!"
	.string "$"

MtPyre_2F_Text_MarkDefeat:
	.string "ふええええええっ!\n許して くださいーっ!"
	.string "$"

MtPyre_2F_Text_MarkPostBattle:
	.string "滅多に 人が 入らない 山 だから\n珍しい ポケモンが いると 思ってさ"
	.string "$"

MtPyre_2F_Text_LukeIntro:
	.string "テル『肝試し するんだ!\n僕の かっこいい ところ 見れば\l彼女 もっと 惚れるからね!\pそうだ! 君を 倒して\nかっこいい ところ 見せちゃおう!"
	.string ""
	.string ""
	.string ""
	.string "$"

MtPyre_2F_Text_LukeDefeat:
	.string "テル『あっちゃー$"

MtPyre_2F_Text_LukePostBattle:
	.string "テル『負けちゃったけど 大丈夫!\n僕が いるからさ\l肝試し なんて へっちゃら だよ!"
	.string ""
	.string "$"

MtPyre_2F_Text_LukeNotEnoughMons:
	.string "テル『僕と 勝負 するなら\nもっと ポケモン 連れてきなよ!\pそうでないと 彼女の 前で\nいいところ 見せられない じゃないか!"
	.string ""
	.string ""
	.string "$"

MtPyre_2F_Text_DezIntro:
	.string "マコ『彼氏と 肝試しに 来たの\nすっごく 怖いけど\l彼氏が いるから 大丈夫!\pそうだ! あなたを 倒す\n彼氏の かっこいい ところ 見せて!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MtPyre_2F_Text_DezDefeat:
	.string "マコ『あーん 怖ーい!$"

MtPyre_2F_Text_DezPostBattle:
	.string "マコ『あたしたち ラブラブだから\n負けても 平気 なんだもん!"
	.string "$"

MtPyre_2F_Text_DezNotEnoughMons:
	.string "マコ『あたしたちと 戦いたいなら\nせめて 2匹は ポケモン いないと\pあたしの 彼氏 強いんだから\n1匹じゃ 話に ならないわ"
	.string ""
	.string ""
	.string "$"

MtPyre_2F_Text_LeahIntro:
	.string "見かけぬ 顔ね……\n何も 起きない うちに 帰りなさい!"
	.string "$"

MtPyre_2F_Text_LeahDefeat:
	.string "むん…… 手強いのね"
	.string "$"

MtPyre_2F_Text_LeahPostBattle:
	.string "ひい おばあさまの 代 から\nここで トレーナーを やっているの……\lこの 山を 守っていくわ……"
	.string ""
	.string ""
	.string "$"

MtPyre_2F_Text_ZanderIntro:
	.string "ぎっ ぎゃああああっ!\nでたあああっ!"
	.string "$"

MtPyre_2F_Text_ZanderDefeat:
	.string "ま 負けたああああっ!"
	.string "$"

MtPyre_2F_Text_ZanderPostBattle:
	.string "な 何かが 動く 度に\nビクっと するよ\lここで 修行 するんじゃ なかったよ"
	.string ""
	.string "$"
