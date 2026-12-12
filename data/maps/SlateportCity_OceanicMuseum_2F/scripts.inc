SlateportCity_OceanicMuseum_2F_MapScripts::
	.byte 0

SlateportCity_OceanicMuseum_2F_EventScript_CaptStern::
	lock
	faceplayer
	msgbox SlateportCity_OceanicMuseum_2F_Text_ThankYouForTheParts, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_AQUA, TRUE
	addobject LOCALID_OCEANIC_MUSEUM_2F_GRUNT_1
	applymovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_1, SlateportCity_OceanicMuseum_2F_Movement_FirstGruntEnter
	waitmovement 0
	addobject LOCALID_OCEANIC_MUSEUM_2F_GRUNT_2
	applymovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_2, SlateportCity_OceanicMuseum_2F_Movement_SecondGruntEnter
	waitmovement 0
	applymovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_1, SlateportCity_OceanicMuseum_2F_Movement_FirstGruntApproach
	applymovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_2, SlateportCity_OceanicMuseum_2F_Movement_SecondGruntApproach
	waitmovement 0
	call_if_eq VAR_FACING, DIR_SOUTH, SlateportCity_OceanicMuseum_2F_EventScript_PlayerFaceGrunts
	call_if_eq VAR_FACING, DIR_EAST, SlateportCity_OceanicMuseum_2F_EventScript_PlayerFaceGrunts
	msgbox SlateportCity_OceanicMuseum_2F_Text_WellTakeThoseParts, MSGBOX_DEFAULT
	call_if_ne VAR_FACING, DIR_EAST, SlateportCity_OceanicMuseum_2F_EventScript_SternFaceGrunts
	msgbox SlateportCity_OceanicMuseum_2F_Text_SternWhoAreYou, MSGBOX_DEFAULT
	msgbox SlateportCity_OceanicMuseum_2F_Text_WereTeamAqua, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_2, SlateportCity_OceanicMuseum_2F_Movement_GruntApproachToBattle
	waitmovement 0
	call_if_eq VAR_FACING, DIR_SOUTH, SlateportCity_OceanicMuseum_2F_EventScript_PlayerApproachGruntSouth
	call_if_eq VAR_FACING, DIR_WEST, SlateportCity_OceanicMuseum_2F_EventScript_PlayerApproachGruntWest
	trainerbattle_no_intro TRAINER_GRUNT_MUSEUM_1, SlateportCity_OceanicMuseum_2F_Text_Grunt1Defeat
	msgbox SlateportCity_OceanicMuseum_2F_Text_BossGoingToBeFurious, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_2, SlateportCity_OceanicMuseum_2F_Movement_GruntDefeated
	waitmovement 0
	applymovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_1, SlateportCity_OceanicMuseum_2F_Movement_GruntApproachToBattle
	waitmovement 0
	msgbox SlateportCity_OceanicMuseum_2F_Text_LetMeTakeCareOfThis, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_MUSEUM_2, SlateportCity_OceanicMuseum_2F_Text_Grunt2Defeat
	applymovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_1, SlateportCity_OceanicMuseum_2F_Movement_GruntDefeated
	waitmovement 0
	applymovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_1, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_2, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox SlateportCity_OceanicMuseum_2F_Text_MeddlingKid, MSGBOX_DEFAULT
	closemessage
	delay 35
	addobject LOCALID_OCEANIC_MUSEUM_2F_ARCHIE
	applymovement LOCALID_OCEANIC_MUSEUM_2F_ARCHIE, SlateportCity_OceanicMuseum_2F_Movement_ArchieEnter
	applymovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_2, SlateportCity_OceanicMuseum_2F_Movement_GruntMoveForArchie
	waitmovement 0
	msgbox SlateportCity_OceanicMuseum_2F_Text_CameToSeeWhatsTakingSoLong, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_OCEANIC_MUSEUM_2F_ARCHIE, SlateportCity_OceanicMuseum_2F_Movement_ArchieApproachPlayer
	waitmovement 0
	msgbox SlateportCity_OceanicMuseum_2F_Text_ArchieWarning, MSGBOX_DEFAULT
	closemessage
	savebgm MUS_DUMMY
	fadedefaultbgm
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_OCEANIC_MUSEUM_2F_ARCHIE
	removeobject LOCALID_OCEANIC_MUSEUM_2F_GRUNT_1
	removeobject LOCALID_OCEANIC_MUSEUM_2F_GRUNT_2
	fadescreen FADE_FROM_BLACK
	delay 30
	setflag FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_AQUA_GRUNTS
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox SlateportCity_OceanicMuseum_2F_Text_SternThankYouForSavingUs, MSGBOX_DEFAULT
	setvar VAR_0x8004, ITEM_DEVON_PARTS
	call Common_EventScript_PlayerHandedOverTheItem
	msgbox SlateportCity_OceanicMuseum_2F_Text_SternIveGotToGo, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	callnative UpdateFollowingPokemon
	removeobject LOCALID_OCEANIC_MUSEUM_2F_CAPT_STERN
	setflag FLAG_HIDE_ROUTE_110_TEAM_AQUA
	call_if_eq VAR_REGISTER_BIRCH_STATE, 0, SlateportCity_OceanicMuseum_2F_EventScript_ReadyRegisterBirch
	setflag FLAG_DELIVERED_DEVON_GOODS
	clearflag FLAG_HIDE_ROUTE_116_DEVON_EMPLOYEE
	setflag FLAG_HIDE_RUSTBORO_CITY_DEVON_CORP_3F_EMPLOYEE
	setvar VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE, 1
	fadescreen FADE_FROM_BLACK
	release
	end

SlateportCity_OceanicMuseum_2F_EventScript_ReadyRegisterBirch::
	setvar VAR_REGISTER_BIRCH_STATE, 1
	return

SlateportCity_OceanicMuseum_2F_EventScript_PlayerFaceGrunts::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

SlateportCity_OceanicMuseum_2F_EventScript_SternFaceGrunts::
	applymovement LOCALID_OCEANIC_MUSEUM_2F_CAPT_STERN, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

SlateportCity_OceanicMuseum_2F_EventScript_PlayerApproachGruntSouth::
	applymovement LOCALID_PLAYER, SlateportCity_OceanicMuseum_2F_Movement_PlayerApproachGruntSouth
	waitmovement 0
	return

SlateportCity_OceanicMuseum_2F_EventScript_PlayerApproachGruntWest::
	applymovement LOCALID_PLAYER, SlateportCity_OceanicMuseum_2F_Movement_PlayerApproachGruntWest
	waitmovement 0
	return

SlateportCity_OceanicMuseum_2F_Movement_PlayerApproachGruntSouth:
	walk_left
	walk_down
	walk_in_place_faster_left
	step_end

SlateportCity_OceanicMuseum_2F_Movement_PlayerApproachGruntWest:
	walk_up
	walk_left
	walk_left
	walk_down
	walk_in_place_faster_left
	step_end

SlateportCity_OceanicMuseum_2F_Movement_Unused:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_left
	walk_left
	walk_up
	walk_up
	delay_8
	step_end

SlateportCity_OceanicMuseum_2F_Movement_ArchieApproachPlayer:
	walk_right
	step_end

SlateportCity_OceanicMuseum_2F_Movement_ArchieEnter:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

SlateportCity_OceanicMuseum_2F_Movement_GruntApproachToBattle:
	walk_right
	step_end

SlateportCity_OceanicMuseum_2F_Movement_FirstGruntEnter:
	walk_down
	walk_right
	walk_in_place_faster_down
	step_end

SlateportCity_OceanicMuseum_2F_Movement_FirstGruntApproach:
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	step_end

SlateportCity_OceanicMuseum_2F_Movement_GruntDefeated:
	lock_facing_direction
	walk_left
	unlock_facing_direction
	step_end

SlateportCity_OceanicMuseum_2F_Movement_SecondGruntEnter:
	walk_down
	step_end

SlateportCity_OceanicMuseum_2F_Movement_SecondGruntApproach:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

SlateportCity_OceanicMuseum_2F_Movement_GruntMoveForArchie:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_8
	walk_fast_down
	walk_in_place_faster_up
	step_end

SlateportCity_OceanicMuseum_2F_EventScript_WaterQualitySample1::
	msgbox SlateportCity_OceanicMuseum_2F_Text_WaterQualitySample1, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_WaterQualitySample2::
	msgbox SlateportCity_OceanicMuseum_2F_Text_WaterQualitySample2, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_PressureExperiment::
	msgbox SlateportCity_OceanicMuseum_2F_Text_PressureExperiment, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_HoennModel::
	msgbox SlateportCity_OceanicMuseum_2F_Text_HoennModel, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_DeepSeawaterDisplay::
	msgbox SlateportCity_OceanicMuseum_2F_Text_DeepSeawaterDisplay, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_SurfaceSeawaterDisplay::
	msgbox SlateportCity_OceanicMuseum_2F_Text_SurfaceSeawaterDisplay, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_SSTidalReplica::
	msgbox SlateportCity_OceanicMuseum_2F_Text_SSTidalReplica, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_SubmarineReplica::
	msgbox SlateportCity_OceanicMuseum_2F_Text_SubmarineReplica, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_SubmersibleReplica::
	msgbox SlateportCity_OceanicMuseum_2F_Text_SumbersibleReplica, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_SSAnneReplica::
	msgbox SlateportCity_OceanicMuseum_2F_Text_SSAnneReplica, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_MuseumPatron1::
	msgbox SlateportCity_OceanicMuseum_2F_Text_RemindsMeOfAbandonedShip, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_2F_EventScript_MuseumPatron2::
	msgbox SlateportCity_OceanicMuseum_2F_Text_DontRunInMuseum, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_2F_EventScript_MuseumPatron3::
	lock
	faceplayer
	msgbox SlateportCity_OceanicMuseum_2F_Text_WantToRideSubmarine, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SlateportCity_OceanicMuseum_2F_Text_ThankYouForTheParts:
	.string "はい? クスノキは わたし だが……?\pおお! それは デボンの ツワブキさんに\n頼んで おいた パーツだね!\pいやー どうも ご苦労さま!\nおかげで 出発 できそうだ……"
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_WellTakeThoseParts:
	.string "へへへ その パーツ\nおれたちが いただくぜ!"
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_SternWhoAreYou:
	.string "クスノキ『だ 誰だ 君たちは!$"

SlateportCity_OceanicMuseum_2F_Text_WereTeamAqua:
	.string "おれたち アクア団!\pリーダーが そのパーツを 欲しがってるんだ!\n何も 言わずに よこせ!"
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_Grunt1Defeat:
	.string "うわー!\n子供に やられちまった!"
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_BossGoingToBeFurious:
	.string "やばい……\nリーダーに 怒られちまうぞ……"
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_LetMeTakeCareOfThis:
	.string "ふん! だらしない やつめ!\nここは おれに 任せてもらうぜ!"
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_Grunt2Defeat:
	.string "何だと!\nおれも 負けてしまった!"
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_MeddlingKid:
	.string "ど どうしよう……\nパーツを 奪えないと まずくないか?\pうむ……\nまさか 子供に 邪魔 されるなんて\lこれっぽっちも 思ってなかったぜ"
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_CameToSeeWhatsTakingSoLong:
	.string "パーツを 奪うのに\nいつまで かかっているのかと 思えば\lこんな 子供に 邪魔 されていたのか?"
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_ArchieWarning:
	.string "我々は\n海を 愛する アクア団!\pそして おれは\nアクア団の リーダー アオギリだ\p我々の 邪魔をする おまえは……\nま まさか!\lマグマ団の 仲間 なのか!?\pいや それにしては\n身に付けている 服が 違うな\p…… …… ……\n…… …… ……\pポケモンも 人も 全ての 命は\n海から 生まれた……\pだから アクア団は\n海を 増やそうと しているのだよ\pどうだい?\nとても 素晴らしい ことだろう?\pまあ いい……\nまだ 若い おまえに\l我々の 理想など 分かるまい……\pだが この先も 我々の\n活動を 邪魔する つもりなら\lただでは 済まさない からな!\pそれだけは 覚えて おくのだ!$"

SlateportCity_OceanicMuseum_2F_Text_SternThankYouForSavingUs:
	.string "クスノキ『君は……\nそうか {PLAYER}{KUN} というのか……\pいやあ 危ない ところ だった!\n助けてくれて ありがとうよ!\pおっと そうだった!\nデボンに 頼んでおいた パーツを\l持ってきて くれたの 忘れていたよ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_SternIveGotToGo:
	.string "クスノキ『おっと!\nこうしちゃ いられない!\pそろそろ 海底 調査に\n出発 する 時間だ!\pわたしは これで 失礼 するけど\n君は ゆっくり 館内を\l見物 していって くれたまえ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_RemindsMeOfAbandonedShip:
	.string "船の 模型を 見ておると\nムロの 近くに ある\lすてられぶねを 思い出すのう……"
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_DontRunInMuseum:
	.string "博物館の 中を\n走り 回るんじゃ ありませんよッ!"
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_WantToRideSubmarine:
	.string "せんすいてい かっこいー!\nおれも 乗りてーよ!"
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_WaterQualitySample1:
	.string "「水質 サンプル 1」\nと 書かれた ラベルが 貼ってある!\p海は みんな 繋がって いるのに\n地域に よって 少し 違うらしい"
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_WaterQualitySample2:
	.string "「水質 サンプル 2」\nと 書かれた ラベルが 貼ってある!\p地域が 違えば 海の 水の\nしょっぱさも 違ったり するのかな?"
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_PressureExperiment:
	.string "ゴムで できた ボールが\n膨らんだり 萎んだり している!\p「海の 底には 水圧 といって\n 水自体の 重さが かかります」\p「浅い ところでは 水圧も 軽く\n 深い ところでは 何万トン もの\l 水圧が かかるのです」"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_HoennModel:
	.string "「ホウエン 地方の 模型」\pホウエン地方 全体の ミニチュアだ!\nミシロタウンは どの辺 だろう?"
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_DeepSeawaterDisplay:
	.string "海水の 流れに ついての 展示だ!\p「海の 底に 近い ところ では\n 水の 温度や 塩分の 違いで\l 海の 水が 流れて いきます」"
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_SurfaceSeawaterDisplay:
	.string "海水の 流れに ついての 展示だ!\p「海の 表面 あたり では\n 風の 力に よって\l 海の 水が 流れて いきます」"
	.string ""
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_SSTidalReplica:
	.string "「連絡船 タイドリップ号」\pこれは 現在 クスノキ 造船所で\n作られている 船の 模型 です!"
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_SubmarineReplica:
	.string "「潜水艇 かいえん 1号」\p海の 底を 調査 するための\n高性能 潜水艇の 模型 です!"
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_SumbersibleReplica:
	.string "「潜水 ポッド」\p海底で 作業を するための\n無人 小型ポッドの 模型 です!"
	.string ""
	.string "$"

SlateportCity_OceanicMuseum_2F_Text_SSAnneReplica:
	.string "「サント・アンヌ 号」\p世界を 一周 している\n豪華 客船の 模型 です!"
	.string ""
	.string "$"
