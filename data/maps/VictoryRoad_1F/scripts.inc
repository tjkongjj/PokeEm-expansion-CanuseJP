VictoryRoad_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VictoryRoad_1F_OnTransition
	.byte 0

VictoryRoad_1F_OnTransition:
	call_if_eq VAR_VICTORY_ROAD_1F_STATE, 1, VictoryRoad_1F_EventScript_SetEntranceWallyPos1
	call_if_eq VAR_VICTORY_ROAD_1F_STATE, 2, VictoryRoad_1F_EventScript_SetEntranceWallyPos2
	end

VictoryRoad_1F_EventScript_SetEntranceWallyPos1::
	setobjectxyperm LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, 2, 24
	setobjectmovementtype LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, MOVEMENT_TYPE_FACE_DOWN
	return

VictoryRoad_1F_EventScript_SetEntranceWallyPos2::
	setobjectxyperm LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, 3, 24
	setobjectmovementtype LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, MOVEMENT_TYPE_FACE_DOWN
	return

VictoryRoad_1F_EventScript_WallyBattleTrigger1::
	lockall
	setvar VAR_0x8008, 1
	addobject LOCALID_VICTORY_ROAD_ENTRANCE_WALLY
	applymovement LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, VictoryRoad_1F_Movement_WallyApproachPlayer1
	waitmovement 0
	goto VictoryRoad_1F_EventScript_WallyEntranceBattle
	end

VictoryRoad_1F_EventScript_WallyBattleTrigger2::
	lockall
	setvar VAR_0x8008, 2
	addobject LOCALID_VICTORY_ROAD_ENTRANCE_WALLY
	applymovement LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, VictoryRoad_1F_Movement_WallyApproachPlayer2
	waitmovement 0
	goto VictoryRoad_1F_EventScript_WallyEntranceBattle
	end

VictoryRoad_1F_EventScript_WallyEntranceBattle::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox VictoryRoad_1F_Text_WallyNotGoingToLoseAnymore, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLY_VR_1, VictoryRoad_1F_Text_WallyEntranceDefeat
	msgbox VictoryRoad_1F_Text_WallyPostEntranceBattle, MSGBOX_DEFAULT
	clearflag FLAG_HIDE_VICTORY_ROAD_ENTRANCE_WALLY
	copyobjectxytoperm LOCALID_VICTORY_ROAD_ENTRANCE_WALLY
	setflag FLAG_DEFEATED_WALLY_VICTORY_ROAD
	copyvar VAR_VICTORY_ROAD_1F_STATE, VAR_0x8008
	releaseall
	end

VictoryRoad_1F_Movement_WallyApproachPlayer1:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

VictoryRoad_1F_Movement_WallyApproachPlayer2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

@ This Wally appears near the entrance once his battle is triggered and remains there until the Hall of Fame is entered
VictoryRoad_1F_EventScript_EntranceWally::
	msgbox VictoryRoad_1F_Text_WallyPostEntranceBattle, MSGBOX_NPC
	end

@ This Wally appears and remains at the exit after the Hall of Fame is entered
VictoryRoad_1F_EventScript_ExitWally::
	trainerbattle_single TRAINER_WALLY_VR_2, VictoryRoad_1F_Text_WallyIntro, VictoryRoad_1F_Text_WallyDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, VictoryRoad_1F_EventScript_RematchWally
	msgbox VictoryRoad_1F_Text_WallyPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_RematchWally::
	trainerbattle_rematch TRAINER_WALLY_VR_2, VictoryRoad_1F_Text_WallyIntro, VictoryRoad_1F_Text_WallyDefeat
	msgbox VictoryRoad_1F_Text_WallyPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Edgar::
	trainerbattle_single TRAINER_EDGAR, VictoryRoad_1F_Text_EdgarIntro, VictoryRoad_1F_Text_EdgarDefeat
	msgbox VictoryRoad_1F_Text_EdgarPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Albert::
	trainerbattle_single TRAINER_ALBERT, VictoryRoad_1F_Text_AlbertIntro, VictoryRoad_1F_Text_AlbertDefeat
	msgbox VictoryRoad_1F_Text_AlbertPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Hope::
	trainerbattle_single TRAINER_HOPE, VictoryRoad_1F_Text_HopeIntro, VictoryRoad_1F_Text_HopeDefeat
	msgbox VictoryRoad_1F_Text_HopePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Quincy::
	trainerbattle_single TRAINER_QUINCY, VictoryRoad_1F_Text_QuincyIntro, VictoryRoad_1F_Text_QuincyDefeat
	msgbox VictoryRoad_1F_Text_QuincyPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Katelynn::
	trainerbattle_single TRAINER_KATELYNN, VictoryRoad_1F_Text_KatelynnIntro, VictoryRoad_1F_Text_KatelynnDefeat
	msgbox VictoryRoad_1F_Text_KatelynnPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_Text_WallyNotGoingToLoseAnymore:
	.string "ミツル『あっ! {PLAYER}さん!\pぼくが こんな ところに いるなんて\n驚いた でしょ!\pぼくが ここまで 来れたのは\n{PLAYER}さんの おかげだよ!\pあのとき {PLAYER}さんに 負けたから\nぼくは 強く なれたんだ!\p……だけど!\nぼくは もう 負けない\pぼくに 勇気と 元気を くれた\nポケモンの ためにも 勝つんだ!\pそれでは…… 行きますよ!$"

VictoryRoad_1F_Text_WallyEntranceDefeat:
	.string "うわぁ!\nやっぱり {PLAYER}さんは 強いよ!$"

VictoryRoad_1F_Text_WallyPostEntranceBattle:
	.string "ミツル『…… 今回は\n{PLAYER}さんに 勝てなかった けど\lいつか きっと 追いついて 見せるからね!$"

VictoryRoad_1F_Text_WallyIntro:
	.string "ミツル『あっ! {PLAYER}さん!\pぼく あれから 強くなった はずだよ!\nそれを {PLAYER}さんに\l見てもらいたいんだ!\pそれでは…… 行きますよ!$"

VictoryRoad_1F_Text_WallyDefeat:
	.string "うわぁ!\nやっぱり {PLAYER}さんは 強いよ!$"

VictoryRoad_1F_Text_WallyPostBattle:
	.string "ミツル『…… 今回も\n{PLAYER}さんに 勝てなかった けど\lいつか きっと 追いついて……\pポケモンリーグに 挑戦 するんだ!$"

VictoryRoad_1F_Text_EdgarIntro:
	.string "ここまでは 何とか 来れたが\n後 少しが とても 遠いよ……$"

VictoryRoad_1F_Text_EdgarDefeat:
	.string "ここで 終わったか……$"

VictoryRoad_1F_Text_EdgarPostBattle:
	.string "ここまで 来たなら\n勢いで チャンピオンに なれよ!\l君なら できるさ!$"

VictoryRoad_1F_Text_AlbertIntro:
	.string "せっかく ここまで 来たんだ\n今さら 負けるなんて あり得ないよ!$"

VictoryRoad_1F_Text_AlbertDefeat:
	.string "まさか……\n負けたのか……?$"

VictoryRoad_1F_Text_AlbertPostBattle:
	.string "ここで 負けた……\pと言うことは まだ チャンピオンに なる\n資格が なかったと 言うことか……$"

VictoryRoad_1F_Text_HopeIntro:
	.string "この 果てしなく 険しい 道 こそ\nまさに チャンピオンへの 道 なのよ!$"

VictoryRoad_1F_Text_HopeDefeat:
	.string "素晴らしい 戦い方 ね……$"

VictoryRoad_1F_Text_HopePostBattle:
	.string "あなたには チャンピオンに なれる\n可能性が あるみたいね$"

VictoryRoad_1F_Text_QuincyIntro:
	.string "チャンピオンロード とは 何か?\n勝てたら 教えてやろう!$"

VictoryRoad_1F_Text_QuincyDefeat:
	.string "うん いいだろう!$"

VictoryRoad_1F_Text_QuincyPostBattle:
	.string "ここを 無事に 抜け切るって ことが\nポケモンチャンピオンを 目指す やつの\l最後の 試練 なんだ!\pだから チャンピオンロードと\n呼ばれて いるのさ$"

VictoryRoad_1F_Text_KatelynnIntro:
	.string "ここまで 来た 人に\n何も 言うことは ない…… 行くわよ!$"

VictoryRoad_1F_Text_KatelynnDefeat:
	.string "悔しいわ……!$"

VictoryRoad_1F_Text_KatelynnPostBattle:
	.string "ふん…… いいわよ\nあなた から 先に 行きなさいよ$"
