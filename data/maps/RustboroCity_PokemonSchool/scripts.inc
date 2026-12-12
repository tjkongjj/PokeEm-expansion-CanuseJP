RustboroCity_PokemonSchool_MapScripts::
	.byte 0

RustboroCity_PokemonSchool_EventScript_Blackboard::
	lockall
	msgbox RustboroCity_PokemonSchool_Text_BlackboardListsStatusChanges, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic::
	message RustboroCity_PokemonSchool_Text_ReadWhichTopic
	waitmessage
	multichoicegrid 8, 1, MULTI_STATUS_INFO, 3, FALSE
	switch VAR_RESULT
	case 0, RustboroCity_PokemonSchool_EventScript_Poison
	case 1, RustboroCity_PokemonSchool_EventScript_Paralysis
	case 2, RustboroCity_PokemonSchool_EventScript_Sleep
	case 3, RustboroCity_PokemonSchool_EventScript_Burn
	case 4, RustboroCity_PokemonSchool_EventScript_Freeze
	case 5, RustboroCity_PokemonSchool_EventScript_ExitTopicSelect
	case MULTI_B_PRESSED, RustboroCity_PokemonSchool_EventScript_ExitTopicSelect
	end

RustboroCity_PokemonSchool_EventScript_Poison::
	msgbox RustboroCity_PokemonSchool_Text_ExplainPoison, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_Paralysis::
	msgbox RustboroCity_PokemonSchool_Text_ExplainParalysis, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_Sleep::
	msgbox RustboroCity_PokemonSchool_Text_ExplainSleep, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_Burn::
	msgbox RustboroCity_PokemonSchool_Text_ExplainBurn, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_Freeze::
	msgbox RustboroCity_PokemonSchool_Text_ExplainFreeze, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_ChooseBlackboardTopic
	end

RustboroCity_PokemonSchool_EventScript_ExitTopicSelect::
	releaseall
	end

RustboroCity_PokemonSchool_EventScript_GameboyKid1::
	msgbox RustboroCity_PokemonSchool_Text_TradingRightNow, MSGBOX_NPC
	end

RustboroCity_PokemonSchool_EventScript_GameboyKid2::
	msgbox RustboroCity_PokemonSchool_Text_AlwaysWantedSeedot, MSGBOX_NPC
	end

RustboroCity_PokemonSchool_EventScript_RichBoy::
	msgbox RustboroCity_PokemonSchool_Text_PokemontCantUseManMadeItems, MSGBOX_NPC
	end

RustboroCity_PokemonSchool_EventScript_Lass::
	msgbox RustboroCity_PokemonSchool_Text_ConfusedPokemonAttacksItself, MSGBOX_NPC
	end

RustboroCity_PokemonSchool_EventScript_SchoolKidM::
	msgbox RustboroCity_PokemonSchool_Text_PokemonHealItselfWithBerry, MSGBOX_NPC
	end

RustboroCity_PokemonSchool_EventScript_StudentNotebook::
	msgbox RustboroCity_PokemonSchool_Text_StudentsNotes, MSGBOX_SIGN
	end

RustboroCity_PokemonSchool_EventScript_Teacher::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_QUICK_CLAW, RustboroCity_PokemonSchool_EventScript_GaveQuickClaw
	call_if_eq VAR_FACING, DIR_EAST, RustboroCity_PokemonSchool_EventScript_TeacherCheckOnStudentsEast
	call_if_eq VAR_FACING, DIR_WEST, RustboroCity_PokemonSchool_EventScript_TeacherCheckOnStudentsWest
	msgbox RustboroCity_PokemonSchool_Text_StudentsWhoDontStudyGetQuickClaw, MSGBOX_DEFAULT
	giveitem ITEM_QUICK_CLAW
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	setflag FLAG_RECEIVED_QUICK_CLAW
	release
	end

RustboroCity_PokemonSchool_EventScript_TeacherCheckOnStudentsEast::
	applymovement VAR_LAST_TALKED, RustboroCity_PokemonSchool_Movement_TeacherCheckOnStudentsEast
	waitmovement 0
	return

RustboroCity_PokemonSchool_EventScript_TeacherCheckOnStudentsWest::
	applymovement VAR_LAST_TALKED, RustboroCity_PokemonSchool_Movement_TeacherCheckOnStudentsWest
	waitmovement 0
	return

RustboroCity_PokemonSchool_EventScript_GaveQuickClaw::
	msgbox RustboroCity_PokemonSchool_Text_ExplainQuickClaw, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	release
	end

RustboroCity_PokemonSchool_Movement_TeacherCheckOnStudentsWest:
	walk_left
	walk_down
	walk_down
	walk_right
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_16
	walk_down
	walk_in_place_faster_left
	delay_16
	delay_16
	walk_right
	delay_16
	delay_16
	delay_8
	walk_up
	walk_left
	walk_left
	walk_up
	walk_up
	walk_right
	step_end

RustboroCity_PokemonSchool_Movement_TeacherCheckOnStudentsEast:
	walk_right
	walk_right
	walk_down
	walk_down
	walk_left
	walk_left
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_16
	walk_down
	walk_in_place_faster_left
	delay_16
	delay_16
	walk_right
	delay_16
	delay_16
	delay_8
	walk_up
	walk_right
	walk_up
	walk_up
	walk_left
	walk_left
	step_end

RustboroCity_PokemonSchool_EventScript_Scott::
	lock
	faceplayer
	goto_if_set FLAG_MET_SCOTT_AFTER_OBTAINING_STONE_BADGE, RustboroCity_PokemonSchool_EventScript_ScottWatchStudents
	goto_if_set FLAG_MET_SCOTT_RUSTBORO, RustboroCity_PokemonSchool_EventScript_ScottSpokeAlready
	goto_if_set FLAG_BADGE01_GET, RustboroCity_PokemonSchool_EventScript_ScottGreetHasBadge
	msgbox RustboroCity_PokemonSchool_Text_ScottMetAlreadyCut, MSGBOX_DEFAULT
	addvar VAR_SCOTT_STATE, 1
	setflag FLAG_MET_SCOTT_RUSTBORO
	release
	end

RustboroCity_PokemonSchool_EventScript_ScottSpokeAlready::
	goto_if_set FLAG_BADGE01_GET, RustboroCity_PokemonSchool_EventScript_ScottNoticeBadge
	msgbox RustboroCity_PokemonSchool_Text_StudentTalentLevelUnknown, MSGBOX_DEFAULT
	release
	end

RustboroCity_PokemonSchool_EventScript_ScottGreetHasBadge::
	msgbox RustboroCity_PokemonSchool_Text_ScottMetAlreadyStoneBadge, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_MetScottAfterBadge
	end

RustboroCity_PokemonSchool_EventScript_ScottNoticeBadge::
	msgbox RustboroCity_PokemonSchool_Text_ScottStoneBadge, MSGBOX_DEFAULT
	goto RustboroCity_PokemonSchool_EventScript_MetScottAfterBadge
	end

RustboroCity_PokemonSchool_EventScript_MetScottAfterBadge::
	addvar VAR_SCOTT_STATE, 1
	setflag FLAG_MET_SCOTT_AFTER_OBTAINING_STONE_BADGE
	release
	end

RustboroCity_PokemonSchool_EventScript_ScottWatchStudents::
	msgbox RustboroCity_PokemonSchool_Text_StudentTalentLevelUnknown, MSGBOX_DEFAULT
	release
	end

RustboroCity_PokemonSchool_Text_BlackboardListsStatusChanges:
	.string "黒板に\nポケモンが 戦ってるときに 起こる\l体調の 変化に ついて 書かれてる$"

RustboroCity_PokemonSchool_Text_ReadWhichTopic:
	.string "どの 項目を 見ますか?$"

RustboroCity_PokemonSchool_Text_ExplainPoison:
	.string "毒を 受けると\n体力が 減っていきます\p戦闘のあとも 毒は 残るので\n歩くたびに 体力が 減ります\lどくけしで 治しましょう$"

RustboroCity_PokemonSchool_Text_ExplainParalysis:
	.string "麻痺すると 素早さが 下がり\nときどき 技が 出せなくなります\p戦い 終わっても 麻痺した ままです\nまひなおしで 治しましょう$"

RustboroCity_PokemonSchool_Text_ExplainSleep:
	.string "眠って しまうと\nその あいだ 攻撃 できません\p自分で 目覚めることも ありますが\n眠ったまま 戦闘が 終わると\lずっと 眠っています\pねむけざましで 起こして あげましょう$"

RustboroCity_PokemonSchool_Text_ExplainBurn:
	.string "火傷は 攻撃力が 下がるだけでなく\n体力も どんどん 減っていきます\p戦闘が 終わっても 火傷の ままです\nやけどなおしで 治しましょう$"

RustboroCity_PokemonSchool_Text_ExplainFreeze:
	.string "凍って しまうと 何も できなくなります\p戦い 終わっても 凍りついた ままです\nこおりなおしで 溶かしましょう$"

RustboroCity_PokemonSchool_Text_StudentsWhoDontStudyGetQuickClaw:
	.string "勉強を しない 生徒は\nわたくしの ツメの あかを\l煎じて 飲ませるのです!\p君が 勉強 する しないは\nこの 道具を 使いこなせるか どうかで\l分かること でしょう!$"

RustboroCity_PokemonSchool_Text_ExplainQuickClaw:
	.string "ポケモンに せんせいのツメを 持たせると\nときどき ですが 素早くなって\l先制 攻撃を するのです!\pこのように ポケモンに 持たせる\n道具の こと だけでも\l勉強 することは いっぱい なのです!$"

RustboroCity_PokemonSchool_Text_TradingRightNow:
	.string "今 友達と\nポケモンを こうかん してるんだ!$"

RustboroCity_PokemonSchool_Text_AlwaysWantedSeedot:
	.string "ほしかった タネボーちゃん が\nやっと 手に 入るよ!$"

RustboroCity_PokemonSchool_Text_PokemontCantUseManMadeItems:
	.string "ポケモンも どうぐ 持てるけど\nキズぐすりとか どくけしとか\l人が 作った どうぐは\l使い方が 分からない みたい$"

RustboroCity_PokemonSchool_Text_ConfusedPokemonAttacksItself:
	.string "ポケモンの わざで\nこんらん することが あるでしょ?\pこんらん すると たまに まちがえて\n自分を こうげき しちゃうの……\pでも 一度でも せんとうから はなれると\n元に 戻るわよ!$"

RustboroCity_PokemonSchool_Text_PokemonHealItselfWithBerry:
	.string "……ポケモンに きのみを 持たせると\n自分で 体力を かいふくする\pポケモンが 持てる どうぐは\nほかにも たくさん……\pノートを ちゃんと 取るのは\n大変だなあ……$"

RustboroCity_PokemonSchool_Text_StudentsNotes:
	.string "このこの ノートだ……\pポケモンは モンスターボールで つかまえて\nどうじに 6ぴき もちあるける\pそうして つかまえた ポケモンを\nそだてて たたかわせる 人を\lポケモントレーナーと いう\pトレーナーの もくひょうは\nかくちの ポケモンジムに いる\l強い トレーナーに 勝つこと!$"

RustboroCity_PokemonSchool_Text_ScottMetAlreadyCut:
	.string "おや? 君とは 確か\nトウカシティで 会った 気がするね\p私の 名前は エニシダ\pポケモン勝負の 才能を 持った\n優秀な 人材を 求めて\l各地を 旅して いるのさ\pスクールを 覗きにきた ということは\n君も トレーナー?\pならば まずは いあいぎりを\nポケモンに 覚えさせると いいね!\pいあいぎりは 確か この町の\n誰かが 持っていた はずだよ$"

RustboroCity_PokemonSchool_Text_StudentTalentLevelUnknown:
	.string "エニシダ『うーん ここに いる\n生徒さん たちの 才能は\lまだまだ 未知数! これから だな!$"

RustboroCity_PokemonSchool_Text_ScottStoneBadge:
	.string "エニシダ『ん それは……\nストーンバッジ だね\lなかなか やるじゃ ないか!\pだけど できれば\n戦っている ところを 見たかったな\lリーグバッジ だけでは 君が\lどんな トレーナー なのかは\lよく 分からない からね$"

RustboroCity_PokemonSchool_Text_ScottMetAlreadyStoneBadge:
	.string "おや? 君とは 確か\nトウカシティで 会った 気がするね\p私の 名前は エニシダ\pポケモン勝負の 才能を 持った\n優秀な 人材を 求めて\l各地を 旅して いるのさ\p君の それは……\nストーンバッジ だね\lトレーナーに なりたてに しては やるね\pだけど できれば\n戦っている ところを 見たかったな\lリーグバッジ だけでは 君が\lどんな トレーナー なのかは\lよく 分からない からね$"

