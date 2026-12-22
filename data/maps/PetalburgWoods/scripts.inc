PetalburgWoods_MapScripts::
	.byte 0

PetalburgWoods_EventScript_DevonResearcherLeft::
	lockall
	call PetalburgWoods_EventScript_DevonResearcherIntro
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherApproachPlayerLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_HaveYouSeenShroomish, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaEntrance
	waitmovement 0
	msgbox PetalburgWoods_Text_IWasGoingToAmbushYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaApproachResearcherLeft
	waitmovement 0
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PetalburgWoods_Text_HandOverThosePapers, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherFleeToPlayerLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_YouHaveToHelpMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaApproachPlayer
	waitmovement 0
	msgbox PetalburgWoods_Text_NoOneCrossesTeamAqua, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_PETALBURG_WOODS, PetalburgWoods_Text_YoureKiddingMe
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaBackOff
	waitmovement 0
	call PetalburgWoods_EventScript_DevonResearcherPostBattle
	applymovement LOCALID_PLAYER, PetalburgWoods_Movement_WatchResearcherLeave
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherExitLeft
	waitmovement 0
	goto PetalburgWoods_EventScript_RemoveDevonResearcher
	end

PetalburgWoods_EventScript_DevonResearcherRight::
	lockall
	call PetalburgWoods_EventScript_DevonResearcherIntro
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherApproachPlayerRight
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_HaveYouSeenShroomish, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaEntrance
	waitmovement 0
	msgbox PetalburgWoods_Text_IWasGoingToAmbushYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaApproachResearcherRight
	waitmovement 0
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PetalburgWoods_Text_HandOverThosePapers, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherFleeToPlayerRight
	waitmovement 0
	msgbox PetalburgWoods_Text_YouHaveToHelpMe, MSGBOX_DEFAULT
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PetalburgWoods_Text_NoOneCrossesTeamAqua, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_PETALBURG_WOODS, PetalburgWoods_Text_YoureKiddingMe
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaBackOff
	waitmovement 0
	call PetalburgWoods_EventScript_DevonResearcherPostBattle
	applymovement LOCALID_PLAYER, PetalburgWoods_Movement_WatchResearcherLeave
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherExitRight
	waitmovement 0
	goto PetalburgWoods_EventScript_RemoveDevonResearcher
	end

PetalburgWoods_EventScript_DevonResearcherIntro::
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherLookAround
	waitmovement 0
	msgbox PetalburgWoods_Text_NotAOneToBeFound, MSGBOX_DEFAULT
	closemessage
	return

PetalburgWoods_EventScript_DevonResearcherPostBattle::
	msgbox PetalburgWoods_Text_YouveGotSomeNerve, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaRunAway
	waitmovement 0
	removeobject LOCALID_PETALBURG_WOODS_GRUNT
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox PetalburgWoods_Text_ThatWasAwfullyClose, MSGBOX_DEFAULT
	giveitem ITEM_GREAT_BALL
	goto_if_eq VAR_RESULT, FALSE, PetalburgWoods_EventScript_BagFull
	goto PetalburgWoods_EventScript_DevonResearcherFinish
	end

PetalburgWoods_EventScript_BagFull::
	msgbox PetalburgWoods_Text_YoureLoadedWithItems, MSGBOX_DEFAULT
	goto PetalburgWoods_EventScript_DevonResearcherFinish
	end

PetalburgWoods_EventScript_DevonResearcherFinish::
	msgbox PetalburgWoods_Text_TeamAquaAfterSomethingInRustboro, MSGBOX_DEFAULT
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherStartExit
	waitmovement 0
	msgbox PetalburgWoods_Text_ICantBeWastingTime, MSGBOX_DEFAULT
	closemessage
	return

PetalburgWoods_EventScript_RemoveDevonResearcher::
	removeobject LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE
	setvar VAR_PETALBURG_WOODS_STATE, 1
	releaseall
	end

PetalburgWoods_Movement_DevonResearcherLookAround:
	face_up
	delay_16
	delay_4
	face_right
	delay_16
	delay_8
	face_left
	delay_16
	delay_8
	face_down
	delay_16
	face_right
	delay_16
	delay_8
	face_up
	delay_16
	step_end

PetalburgWoods_Movement_DevonResearcherExitLeft:
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

PetalburgWoods_Movement_DevonResearcherApproachPlayerLeft:
	delay_16
	face_player
	walk_down
	walk_down
	step_end

PetalburgWoods_Movement_DevonResearcherApproachPlayerRight:
	delay_16
	face_player
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_right
	step_end

PetalburgWoods_Movement_DevonResearcherExitRight:
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

PetalburgWoods_Movement_WatchResearcherLeave:
	delay_16
	delay_16
	walk_in_place_faster_up
	step_end

PetalburgWoods_Movement_DevonResearcherFleeToPlayerLeft:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_in_place_faster_up
	step_end

PetalburgWoods_Movement_DevonResearcherFleeToPlayerRight:
	walk_fast_down
	walk_fast_right
	walk_in_place_faster_up
	step_end

PetalburgWoods_Movement_DevonResearcherStartExit:
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	face_up
	step_end

PetalburgWoods_Movement_AquaApproachResearcherLeft:
	walk_fast_down
	walk_fast_down
	step_end

PetalburgWoods_Movement_AquaBackOff:
	lock_facing_direction
	walk_up
	unlock_facing_direction
	step_end

PetalburgWoods_Movement_AquaRunAway:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	delay_16
	delay_16
	step_end

PetalburgWoods_Movement_AquaApproachResearcherRight:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

PetalburgWoods_Movement_AquaEntrance:
	walk_down
	walk_down
	delay_16
	delay_16
	step_end

PetalburgWoods_Movement_AquaApproachPlayer:
	walk_down
	step_end

PetalburgWoods_EventScript_Boy1::
	msgbox PetalburgWoods_Text_StayOutOfTallGrass, MSGBOX_NPC
	end

PetalburgWoods_EventScript_Boy2::
	msgbox PetalburgWoods_Text_HiddenItemsExplanation, MSGBOX_NPC
	end

PetalburgWoods_EventScript_Girl::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_MIRACLE_SEED, PetalburgWoods_EventScript_ExplainMiracleSeed
	msgbox PetalburgWoods_Text_TryUsingThisItem, MSGBOX_DEFAULT
	giveitem ITEM_MIRACLE_SEED
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_MIRACLE_SEED
	release
	end

PetalburgWoods_EventScript_ExplainMiracleSeed::
	msgbox PetalburgWoods_Text_MiracleSeedExplanation, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_Sign1::
	msgbox PetalburgWoods_Text_TrainerTipsExperience, MSGBOX_SIGN
	end

PetalburgWoods_EventScript_Sign2::
	msgbox PetalburgWoods_Text_TrainerTipsPP, MSGBOX_SIGN
	end

PetalburgWoods_EventScript_Lyle::
	goto_if_unset FLAG_BADGE02_GET, PetalburgWoods_EventScript_LyleOriginal
	goto_if_not_defeated TRAINER_LYLE, PetalburgWoods_EventScript_LyleOriginal
	goto_if_set FLAG_RECEIVED_BUGINIUM_Z, PetalburgWoods_EventScript_LylePostBattle
	trainerbattle_single TRAINER_Z_BUGINIUM_LYLE, PetalburgWoods_Text_LyleBuginiumZIntro, PetalburgWoods_Text_LyleBuginiumZDefeat, PetalburgWoods_EventScript_LyleBuginiumZGive
	goto_if_unset FLAG_RECEIVED_BUGINIUM_Z, PetalburgWoods_EventScript_LyleBuginiumZGiveTalk
	msgbox PetalburgWoods_Text_LyleBuginiumZPostBattle, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_EventScript_LyleOriginal::
	trainerbattle_single TRAINER_LYLE, PetalburgWoods_Text_GoBugPokemonTeam, PetalburgWoods_Text_ICouldntWin
	msgbox PetalburgWoods_Text_ImOutOfPokeBalls, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_EventScript_LylePostBattle::
	msgbox PetalburgWoods_Text_LyleBuginiumZPostBattle, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_EventScript_LyleBuginiumZGiveTalk::
	lock
	faceplayer
	goto PetalburgWoods_EventScript_LyleBuginiumZGive

PetalburgWoods_EventScript_LyleBuginiumZGive::
	msgbox PetalburgWoods_Text_LyleBuginiumZGive, MSGBOX_DEFAULT
	giveitem ITEM_BUGINIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_BUGINIUM_Z
	release
	end

PetalburgWoods_Text_LyleBuginiumZIntro:
	.string "{JPN}バッジを 2つも 集めたんだね\nぼくも 強く なったんだ\pぼくの むしに 勝てたら\nムシZを あげるよ!$"

PetalburgWoods_Text_LyleBuginiumZDefeat:
	.string "{JPN}やっぱり 強いね……$"

PetalburgWoods_Text_LyleBuginiumZGive:
	.string "{JPN}約束の ムシZだよ\n受け取ってね$"

PetalburgWoods_Text_LyleBuginiumZPostBattle:
	.string "{JPN}むしポケモンは\nぼくの 自慢 なんだ$"


PetalburgWoods_EventScript_James::
	trainerbattle_single TRAINER_JAMES_1, PetalburgWoods_Text_InstantlyPopularWithBugPokemon, PetalburgWoods_Text_CantBePopularIfILose, PetalburgWoods_EventScript_TryRegisterJames
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, PetalburgWoods_EventScript_JamesRematch
	setvar VAR_0x8004, TRAINER_JAMES_1
	specialvar VAR_RESULT, IsTrainerRegistered
	goto_if_eq VAR_RESULT, FALSE, PetalburgWoods_EventScript_TryRegisterJames2
	msgbox PetalburgWoods_Text_PeopleRespectYou, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_TryRegisterJames::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	goto_if_set FLAG_HAS_MATCH_CALL, PetalburgWoods_EventScript_RegisterJames
	release
	end

PetalburgWoods_EventScript_RegisterJames::
	msgbox PetalburgWoods_Text_IWantRematch1, MSGBOX_DEFAULT
	register_matchcall TRAINER_JAMES_1
	release
	end

PetalburgWoods_EventScript_TryRegisterJames2::
	goto_if_set FLAG_HAS_MATCH_CALL, PetalburgWoods_EventScript_RegisterJames2
	msgbox PetalburgWoods_Text_PeopleRespectYou, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_RegisterJames2::
	msgbox PetalburgWoods_Text_IWantRematch2, MSGBOX_DEFAULT
	register_matchcall TRAINER_JAMES_1
	release
	end

PetalburgWoods_EventScript_JamesRematch::
	trainerbattle_rematch TRAINER_JAMES_1, PetalburgWoods_Text_MyPokemonHaveGrown, PetalburgWoods_Text_CantBePopularIfLose
	msgbox PetalburgWoods_Text_IveBeenTrainingHard, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_Text_NotAOneToBeFound:
	.string "うーん\nいないなあ……$"

PetalburgWoods_Text_HaveYouSeenShroomish:
	.string "ねえ きみきみ この辺りで\nキノココって ポケモン 見なかった?\pおじさん あの ポケモン 好き なのよね"
	.string ""
	.string "$"

PetalburgWoods_Text_IWasGoingToAmbushYou:
	.string "待ち伏せ していたのに\nいつまでも トウカの森で うろうろと……\p待ちくたびれたから 来てやったぞ!"
	.string ""
	.string "$"

PetalburgWoods_Text_HandOverThosePapers:
	.string "やい! デボンの 研究員!\pその 書類を こっちに 寄こしやがれ!"
	.string "$"

PetalburgWoods_Text_YouHaveToHelpMe:
	.string "ひやー!\p君 ポケモントレーナー だよね\nおじさんを 助けてよぉ"
	.string ""
	.string "$"

PetalburgWoods_Text_NoOneCrossesTeamAqua:
	.string "……ん? 何だ お前?\nそいつを かばおう ってのか?\pアクア団の 邪魔を する 奴は\n子供でも 容赦 しねえ!\l勝負 しやがれ!"
	.string ""
	.string ""
	.string ""
	.string "$"

PetalburgWoods_Text_YoureKiddingMe:
	.string "……つ 強い じゃねーか!$"

PetalburgWoods_Text_YouveGotSomeNerve:
	.string "むむむ…… アクア団の\n邪魔を するとは なんて 奴!\lもう 一回 勝負 しろ!\p……と 言いたい 所 だが\nもう 手持ちの ポケモンは いない\pそれに カナズミ シティにも アクア団が\n狙っている 物が あるからな!\p今日は これぐらいに しといてやらぁ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

PetalburgWoods_Text_ThatWasAwfullyClose:
	.string "……ふぅ\n危ない 所 だった!\p君の おかげで 大事な 書類を\n奪われないで 済んだよ!\p……そうだ! お礼に\nスーパーボールを あげちゃおう!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

PetalburgWoods_Text_TeamAquaAfterSomethingInRustboro:
	.string "……そういえば さっき アクア団は\n「カナズミにも 狙っている 物がある」\lとか 言ってたよね……?"
	.string ""
	.string "$"

PetalburgWoods_Text_ICantBeWastingTime:
	.string "大変だ!!\nこうしちゃ いられない!"
	.string "$"

PetalburgWoods_Text_YoureLoadedWithItems:
	.string "道具 いっぱいで\nスーパーボール あげられないね"
	.string "$"

PetalburgWoods_Text_GoBugPokemonTeam:
	.string "ポケモン いっぱい つかまえた!\pそら 行け!\nぼくの 虫ポケモン チーム!"
	.string ""
	.string "$"

PetalburgWoods_Text_ICouldntWin:
	.string "こんなに ポケモン いるのに\n勝てなかったのか……"
	.string "$"

PetalburgWoods_Text_ImOutOfPokeBalls:
	.string "たくさん ポケモン つかまえたら\nモンスターボール なくなっちゃったよ"
	.string "$"

PetalburgWoods_Text_InstantlyPopularWithBugPokemon:
	.string "虫ポケモンを 学校に もっていくと\nそれだけで にんきもの だろ!?"
	.string "$"

PetalburgWoods_Text_CantBePopularIfILose:
	.string "負けると 人気者に なれないや$"

PetalburgWoods_Text_PeopleRespectYou:
	.string "でかい 虫ポケモン もってると\nそれだけで そんけー されるだろ!?"
	.string "$"

PetalburgWoods_Text_IWantRematch1:
	.string "虫ポケモン そだったら また しょうぶだ!\nポケナビに とうろく するぞ"
	.string "$"

PetalburgWoods_Text_IWantRematch2:
	.string "虫ポケモン そだったら また しょうぶだ!\nポケナビに とうろく するぞ"
	.string "$"

PetalburgWoods_Text_MyPokemonHaveGrown:
	.string "ぼくの 虫ポケモン そだったぞ!\nこれで また にんきもの だぜ!"
	.string "$"

PetalburgWoods_Text_CantBePopularIfLose:
	.string "負けると 人気者に なれないや$"

PetalburgWoods_Text_IveBeenTrainingHard:
	.string "強い ポケモン もってると\nにんきものに なれるだろ?\lだから がんばって そだててるのさ!"
	.string ""
	.string "$"

PetalburgWoods_Text_StayOutOfTallGrass:
	.string "よお! おまえの ポケモン 元気?\pてもちの ポケモンが 弱っていて\nたたかわせたく ないときは なるべく\l草むらを よけて 歩くと いいよ!"
	.string ""
	.string ""
	.string "$"

PetalburgWoods_Text_HiddenItemsExplanation:
	.string "見えて いなくても\nどうぐが おちてることが あるから\lあしもとを しらべて いるんだ!"
	.string ""
	.string "$"

PetalburgWoods_Text_TryUsingThisItem:
	.string "それって カナズミの ジムバッジ!\pあなた トレーナーなのね\nこの 道具 使ってみたら どうかしら?"
	.string ""
	.string "$"

PetalburgWoods_Text_MiracleSeedExplanation:
	.string "きせきのタネを\nポケモンに もたせてあげると 草タイプの\lわざの いりょくが 上がるのよ\pきせきのタネの ほかにも\nポケモンに もたせると べんりな\lどうぐが あるらしいわね"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

PetalburgWoods_Text_TrainerTipsExperience:
	.string "お得な 掲示板!!\p勝負の 時\n一度 でも 顔を出した ポケモンは\l経験値が もらえます!\p弱い ポケモンを リストの 左上にして\n勝負の時 すぐに 交代!\lこれで 弱い ポケモンも 育ちます!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

PetalburgWoods_Text_TrainerTipsPP:
	.string "お得な 掲示板!!\pポケモンには ヒットポイントの 他に\n技を 繰り出す 力の 元\lパワーポイント という物が あります\p技の パワーポイントが 無くなった時も\nポケモンセンターに 行きましょう!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

PetalburgWoods_EventScript_RaidDen::
	setvar VAR_0x8004, 3
	goto Common_EventScript_RaidDen
