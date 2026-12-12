LilycoveCity_House3_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LilycoveCity_House3_OnTransition
	.byte 0

LilycoveCity_House3_OnTransition:
	random 4
	copyvar VAR_TEMP_1, VAR_RESULT
	end

LilycoveCity_House3_EventScript_PokefanF::
	lock
	faceplayer
	msgbox LilycoveCity_House3_Text_LearnFromMasterOfPokeblocks, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LilycoveCity_House3_EventScript_DeclinePokeblockLearn
	msgbox LilycoveCity_House3_Text_ExplainPokeblocks, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_House3_EventScript_DeclinePokeblockLearn::
	msgbox LilycoveCity_House3_Text_OhAreYouSure, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_House3_EventScript_Man::
	lock
	faceplayer
	msgbox LilycoveCity_House3_Text_HappyToHaveQuadruplets, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_House3_EventScript_GameBoyKid1::
	lock
	faceplayer
	switch VAR_TEMP_1
	case 0, LilycoveCity_House3_EventScript_WereDoingMultiBattle
	case 1, LilycoveCity_House3_EventScript_WereMixingRecords
	case 2, LilycoveCity_House3_EventScript_WereBlendingBerries
	case 3, LilycoveCity_House3_EventScript_WereDoingContest
	end

LilycoveCity_House3_EventScript_GameBoyKid2::
	lock
	faceplayer
	switch VAR_TEMP_1
	case 0, LilycoveCity_House3_EventScript_WereDoingMultiBattle
	case 1, LilycoveCity_House3_EventScript_WereMixingRecords
	case 2, LilycoveCity_House3_EventScript_WereBlendingBerries
	case 3, LilycoveCity_House3_EventScript_WereDoingContest
	end

LilycoveCity_House3_EventScript_GameBoyKid3::
	lock
	faceplayer
	switch VAR_TEMP_1
	case 0, LilycoveCity_House3_EventScript_WereDoingMultiBattle
	case 1, LilycoveCity_House3_EventScript_WereMixingRecords
	case 2, LilycoveCity_House3_EventScript_WereBlendingBerries
	case 3, LilycoveCity_House3_EventScript_WereDoingContest
	end

LilycoveCity_House3_EventScript_GameBoyKid4::
	lock
	faceplayer
	switch VAR_TEMP_1
	case 0, LilycoveCity_House3_EventScript_WereDoingMultiBattle
	case 1, LilycoveCity_House3_EventScript_WereMixingRecords
	case 2, LilycoveCity_House3_EventScript_WereBlendingBerries
	case 3, LilycoveCity_House3_EventScript_WereDoingContest
	end

LilycoveCity_House3_EventScript_WereDoingMultiBattle::
	msgbox LilycoveCity_House3_Text_GoingToWinMultiBattles, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House3_EventScript_WereMixingRecords::
	msgbox LilycoveCity_House3_Text_LikeMixingAtRecordCorner, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House3_EventScript_WereBlendingBerries::
	msgbox LilycoveCity_House3_Text_MakePokeblocksWithBerryBlender, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House3_EventScript_WereDoingContest::
	msgbox LilycoveCity_House3_Text_GoingToEnterContest, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House3_Text_LearnFromMasterOfPokeblocks:
	.string "あら あら あら! あなた 若いのに\n一人旅? 偉いわねえー!\lうちの子 たちにも 見習わせたいわあ\pおばさんは ポロック名人!\nちょいと 本気を 出せば\lすごく いい ポロックを 作れるのよー!\pポロック名人の おばさんが\nいろいろと 教えてあげようか?$"

LilycoveCity_House3_Text_OhAreYouSure:
	.string "あらあ そう?\n何でも 自分 一人だけで\l頑張ろうと しちゃ ダメよー!$"

LilycoveCity_House3_Text_ExplainPokeblocks:
	.string "あらあ 素直な いい子ねえー!\nじゃ ちょっと長いけど 聞きなさいよ\pいい?\pポロックには なめらかさって もんが あるの\nポロックを 見れば わかるでしょ?\lこの 数字が 低いほど なめらかなの!\lここ 間違っちゃ ダメよ!\pなめらかさの 数字が 低くて\nレベルが 高いのが いい ポロック!\lいい ポロックは たくさん\lポケモンが 食べて くれるんだから!\pそれと いい?\pなめらかな ポロックが 作りたかったら\nけちらないで いろんな 種類の\lきのみで 作ってみるのよ!\l混ぜた きのみによって なめらかさが\l違って くるんだから!\pそれと いい?\pなるべく 大勢で 作ったほうが\nなめらかな ポロックが できるのよ!\l誰でも いいから お願いして\l一緒に 作って もらいなさいよ!\pさてと このくらい 覚えて おけば\nあなたも 一人前に なれるわよ!\p大好きな ポケモンと なめらか ポロック\nそして 仲良し 家族が いれば\lこの世は 幸せ!\lあなたも 頑張りなさいな!$"

LilycoveCity_House3_Text_HappyToHaveQuadruplets:
	.string "四つ子が 生まれた ときは\nすごく ビックリ したが\lみんなで 仲良く 遊んでいる 姿を\l見ていると 幸せ 気分に なるよ!$"

LilycoveCity_House3_Text_GoingToWinMultiBattles:
	.string "マルチバトル してるけど\nぼくが 勝つに 決まってるぜ!$"

LilycoveCity_House3_Text_LikeMixingAtRecordCorner:
	.string "レコードコーナーで 混ぜまくる!\nって 何が 混ざってるんだ?$"

LilycoveCity_House3_Text_MakePokeblocksWithBerryBlender:
	.string "きのみブレンダーで\nとびっきりの ポロック 作っちゃうぜ!$"

LilycoveCity_House3_Text_GoingToEnterContest:
	.string "ポケモンの たくましさ じまん したいから\nみんなで コンテスト してるんだ！$"

