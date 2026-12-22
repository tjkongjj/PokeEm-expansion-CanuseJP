MtPyre_6F_MapScripts::
	.byte 0

MtPyre_6F_EventScript_Valerie::
	trainerbattle_single TRAINER_VALERIE_1, MtPyre_6F_Text_ValerieIntro, MtPyre_6F_Text_ValerieDefeat, MtPyre_6F_EventScript_RegisterValerie
	goto_if_unset FLAG_RECEIVED_GHOSTIUM_Z, MtPyre_6F_EventScript_ValerieGiveGhostiumZTalk
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtPyre_6F_EventScript_RematchValerie
	msgbox MtPyre_6F_Text_ValeriePostBattle, MSGBOX_DEFAULT
	release
	end

MtPyre_6F_EventScript_RegisterValerie::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MtPyre_6F_Text_ValerieRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_VALERIE_1
	goto_if_unset FLAG_RECEIVED_GHOSTIUM_Z, MtPyre_6F_EventScript_ValerieGiveGhostiumZ
	release
	end

MtPyre_6F_EventScript_ValerieGiveGhostiumZTalk::
	lock
	faceplayer
	goto MtPyre_6F_EventScript_ValerieGiveGhostiumZ

MtPyre_6F_EventScript_ValerieGiveGhostiumZ::
	msgbox MtPyre_6F_Text_ValerieGiveGhostiumZ, MSGBOX_DEFAULT
	giveitem ITEM_GHOSTIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_GHOSTIUM_Z
	release
	end

MtPyre_6F_Text_ValerieGiveGhostiumZ:
	.string "{JPN}ホノカ『ここで 拾った\nゴーストZ……\pあなたに あげる……$"


MtPyre_6F_EventScript_RematchValerie::
	trainerbattle_rematch TRAINER_VALERIE_1, MtPyre_6F_Text_ValerieRematchIntro, MtPyre_6F_Text_ValerieRematchDefeat
	msgbox MtPyre_6F_Text_ValeriePostRematch, MSGBOX_AUTOCLOSE
	end

MtPyre_6F_EventScript_Cedric::
	trainerbattle_single TRAINER_CEDRIC, MtPyre_6F_Text_CedricIntro, MtPyre_6F_Text_CedricDefeat
	msgbox MtPyre_6F_Text_CedricPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_6F_Text_ValerieIntro:
	.string "ここに いると……\n何かの 力が 入ってくるの……"
	.string "$"

MtPyre_6F_Text_ValerieDefeat:
	.string "力が 抜けていく……$"

MtPyre_6F_Text_ValeriePostBattle:
	.string "ここに 眠っている ポケモンたちの\n力が 入って くるのかもよ……?"
	.string "$"

MtPyre_6F_Text_ValerieRegister:
	.string "ふふふふ 勝負には 負けたけど\nわたし…… こんな ことが できるの……\pあなたの ポケナビに 一切 手を\n触れなくても…… きえーいっ……!"
	.string ""
	.string ""
	.string "$"

MtPyre_6F_Text_ValerieRematchIntro:
	.string "あなたの 後ろ……\n何が いるの……?"
	.string "$"

MtPyre_6F_Text_ValerieRematchDefeat:
	.string "何かが 消えたわ……$"

MtPyre_6F_Text_ValeriePostRematch:
	.string "ここに 眠っている ポケモンたち……\n時々 遊んでいる みたいなの……"
	.string "$"

MtPyre_6F_Text_CedricIntro:
	.string "君 迷子なのか?\nおれが 来た からには 安心だ!"
	.string "$"

MtPyre_6F_Text_CedricDefeat:
	.string "迷子 じゃ なかったか?$"

MtPyre_6F_Text_CedricPostBattle:
	.string "迷子の トレーナーは 慌てて いるから\n勝てる 気が するんだよな\p狡いから もう やめとくよ……"
	.string ""
	.string "$"
