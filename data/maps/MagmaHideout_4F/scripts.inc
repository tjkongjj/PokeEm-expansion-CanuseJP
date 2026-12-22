MagmaHideout_4F_MapScripts::
	.byte 0

MagmaHideout_4F_EventScript_Maxie::
	lockall
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox MagmaHideout_4F_Text_MaxieAwakenGroudon, MSGBOX_DEFAULT
	closemessage
	delay 20
	setvar VAR_RESULT, 1
	playse SE_M_DETECT
	dofieldeffectsparkle 18, 42, 0
	waitfieldeffect FLDEFF_SPARKLE
	setvar VAR_RESULT, 1
	playfanfare MUS_AWAKEN_LEGEND
	playse SE_ORB
	special DoOrbEffect
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 150
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON_SLEEPING
	addobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	waitstate
	delay 60
	applymovement LOCALID_MAGMA_HIDEOUT_4F_GROUDON, MagmaHideout_4F_Movement_GroudonApproach
	waitmovement 0
	special FadeOutOrbEffect
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	applymovement LOCALID_MAGMA_HIDEOUT_4F_GROUDON, MagmaHideout_4F_Movement_GroudonExit
	waitmovement 0
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	delay 4
	setvar VAR_0x8004, 2  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	delay 30
	applymovement LOCALID_MAGMA_HIDEOUT_4F_MAXIE, MagmaHideout_4F_Movement_MaxieLookAround
	waitmovement 0
	msgbox MagmaHideout_4F_Text_MaxieGroudonWhatsWrong, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement LOCALID_MAGMA_HIDEOUT_4F_MAXIE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MagmaHideout_4F_Text_MaxieOhItWasYou, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_MAXIE_MAGMA_HIDEOUT, MagmaHideout_4F_Text_MaxieDefeat
	msgbox MagmaHideout_4F_Text_MaxieImGoingAfterGroudon, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_SLATEPORT_CITY_CAPTAIN_STERN
	clearflag FLAG_HIDE_SLATEPORT_CITY_GABBY_AND_TY
	setvar VAR_SLATEPORT_CITY_STATE, 1
	setflag FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT
	setvar VAR_SLATEPORT_HARBOR_STATE, 1
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MAGMA_HIDEOUT_4F_MAXIE
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_1
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_2
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_3
	removeobject LOCALID_MAGMA_HIDEOUT_4F_TABITHA
	setflag FLAG_HIDE_MAGMA_HIDEOUT_GRUNTS
	fadescreen FADE_FROM_BLACK
	releaseall
	end

MagmaHideout_4F_Movement_GroudonApproach:
	delay_16
	delay_16
	walk_slow_down
	delay_16
	delay_16
	delay_16
	walk_slow_down
	delay_16
	delay_16
	delay_16
	step_end

MagmaHideout_4F_Movement_GroudonExit:
	slide_up
	slide_up
	step_end

MagmaHideout_4F_Movement_MaxieLookAround:
	face_left
	delay_16
	face_right
	delay_16
	face_left
	delay_16
	face_right
	delay_16
	face_up
	delay_16
	delay_16
	step_end

MagmaHideout_4F_EventScript_Grunt11::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_11, MagmaHideout_4F_Text_Grunt11Intro, MagmaHideout_4F_Text_Grunt11Defeat
	msgbox MagmaHideout_4F_Text_Grunt11PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_EventScript_Grunt12::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_12, MagmaHideout_4F_Text_Grunt12Intro, MagmaHideout_4F_Text_Grunt12Defeat
	msgbox MagmaHideout_4F_Text_Grunt12PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_EventScript_Grunt13::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_13, MagmaHideout_4F_Text_Grunt13Intro, MagmaHideout_4F_Text_Grunt13Defeat
	msgbox MagmaHideout_4F_Text_Grunt13PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_EventScript_Tabitha::
	checktrainerflag TRAINER_TABITHA_MAGMA_HIDEOUT
	goto_if TRUE, MagmaHideout_4F_EventScript_TabithaPostBattleTalk
	trainerbattle_single TRAINER_TABITHA_MAGMA_HIDEOUT, MagmaHideout_4F_Text_TabithaIntro, MagmaHideout_4F_Text_TabithaDefeat, MagmaHideout_4F_EventScript_TabithaDefeated
	msgbox MagmaHideout_4F_Text_TabithaPostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_EventScript_TabithaDefeated::
	msgbox MagmaHideout_4F_Text_TabithaPostBattle, MSGBOX_DEFAULT
	call MagmaHideout_4F_EventScript_TryGiveCameruptite
	release
	end

MagmaHideout_4F_EventScript_TabithaPostBattleTalk::
	lock
	faceplayer
	msgbox MagmaHideout_4F_Text_TabithaPostBattle, MSGBOX_DEFAULT
	call MagmaHideout_4F_EventScript_TryGiveCameruptite
	release
	end

MagmaHideout_4F_EventScript_TryGiveCameruptite::
	goto_if_set FLAG_RECEIVED_CAMERUPTITE, MagmaHideout_4F_EventScript_TryGiveCameruptiteReturn
	msgbox MagmaHideout_4F_Text_GiveCameruptite, MSGBOX_DEFAULT
	giveitem ITEM_CAMERUPTITE
	goto_if_eq VAR_RESULT, FALSE, MagmaHideout_4F_EventScript_TryGiveCameruptiteReturn
	setflag FLAG_RECEIVED_CAMERUPTITE

MagmaHideout_4F_EventScript_TryGiveCameruptiteReturn::
	return

MagmaHideout_4F_Text_Grunt11Intro:
	.string "オレも グラードンを 見たいのに\nまだ シッポすら 見せて もらえなくて\pイライラ してるんだ……\pあっ!\nグラードンのこと 言っちゃった!"
	.string ""
	.string ""
	.string ""
	.string "$"

MagmaHideout_4F_Text_Grunt11Defeat:
	.string "やっぱり 冷静な 気持ちを\n失って いたら 勝てないな……"
	.string "$"

MagmaHideout_4F_Text_Grunt11PostBattle:
	.string "そういえば グラードンには\nシッポなんて あるんだろうか……?$"

MagmaHideout_4F_Text_Grunt12Intro:
	.string "ふはは もうすぐ! もうすぐだ!\nオレたちの 目的が 実現 する!"
	.string ""
	.string "$"

MagmaHideout_4F_Text_Grunt12Defeat:
	.string "ぐうう ここまで 来ていながら!"
	.string "$"

MagmaHideout_4F_Text_Grunt12PostBattle:
	.string "マツブサさまー!\n侵入者が そっちにー!"
	.string "$"

MagmaHideout_4F_Text_Grunt13Intro:
	.string "まだまだー!\n簡単には 奥へ 行かせない!"
	.string "$"

MagmaHideout_4F_Text_Grunt13Defeat:
	.string "オレって 倒すの 簡単 だった?$"

MagmaHideout_4F_Text_Grunt13PostBattle:
	.string "も もう 一勝負…… がくっ$"

MagmaHideout_4F_Text_TabithaIntro:
	.string "ウヒョ!\nここまで 来たんだから 教えて やろう\pそうさ この先には\nグラードンが 眠って いるのさ!\pマツブサさまは たった今\nグラードンの ところへ 行った!\pもうすぐ 眠りから 目を覚ますぞ!\nウヒョ! ウヒョヒョ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MagmaHideout_4F_Text_TabithaDefeat:
	.string "やられちまったい…… ウヒョ"
	.string "$"

MagmaHideout_4F_Text_TabithaPostBattle:
	.string "……と こんな 具合に おまえと\n遊んで やっている 間に\lマツブサさまが グラードンを…… ウヒョ"
	.string "$"

MagmaHideout_4F_Text_MaxieAwakenGroudon:
	.string "マツブサ『マグマに 眠る グラードンよ\n何をしても 目覚めなかった おまえが\l求めて いたのは あいいろのたま……\pそうなんだろう?\pさあ ここに 持ってきて やったぞ\nこの 輝きで 目を 覚ませ!\pそして 本当の 力を\nわたしに 見せて おくれ!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

MagmaHideout_4F_Text_MaxieGroudonWhatsWrong:
	.string "マツブサ『……グラードン!\n一体 どうしたと 言うんだ!?\pあいいろのたまでは だめだと 言うのか?\pグラードンよ!\nどこへ 消えて しまったんだ……"
	.string ""
	.string ""
	.string ""
	.string "$"

MagmaHideout_4F_Text_MaxieOhItWasYou:
	.string "マツブサ『おまえか!\pあっちでも こっちでも ちょこちょこと\nうろつき 回って いたようだが\pなるほど おまえが 何か\n小細工を していたんだな……!"
	.string ""
	.string ""
	.string ""
	.string "$"

MagmaHideout_4F_Text_MaxieDefeat:
	.string "おまえは なぜ そんなに\nポケモンを うまく 扱えるのだ……"
	.string "$"

MagmaHideout_4F_Text_MaxieImGoingAfterGroudon:
	.string "マツブサ『グラードンが 逃げ出したの には\n何か わけがある……\lそう 言いたいの だろう?\p…… …… ……\n…… …… ……\pふん……\nそれぐらい わたしも 分かっていたさ\pグラードンが いなくなって しまえば\nもう こんな 山に 用はない\pわたしは グラードンを 追いかけるから\nおまえとも ここで お別れだな!"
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

MagmaHideout_4F_Text_GiveCameruptite:
	.string "{JPN}ウヒョ! 強さに 免じて\nバクーダナイトを やろう!$"
