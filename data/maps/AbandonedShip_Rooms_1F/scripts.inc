AbandonedShip_Rooms_1F_MapScripts::
	.byte 0

AbandonedShip_Rooms_1F_EventScript_Gentleman::
	msgbox AbandonedShip_Rooms_1F_Text_TakingALookAround, MSGBOX_NPC
	end

AbandonedShip_Rooms_1F_EventScript_Demetrius::
	trainerbattle_single TRAINER_DEMETRIUS, AbandonedShip_Rooms_1F_Text_DemetriusIntro, AbandonedShip_Rooms_1F_Text_DemetriusDefeat
	msgbox AbandonedShip_Rooms_1F_Text_DemetriusPostBattle, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Rooms_1F_EventScript_Thalia::
	trainerbattle_single TRAINER_THALIA_1, AbandonedShip_Rooms_1F_Text_ThaliaIntro, AbandonedShip_Rooms_1F_Text_ThaliaDefeat, AbandonedShip_Rooms_1F_EventScript_RegisterThalia
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, AbandonedShip_Rooms_1F_EventScript_ThaliaRematch
	msgbox AbandonedShip_Rooms_1F_Text_ThaliaPostBattle, MSGBOX_DEFAULT
	release
	end

AbandonedShip_Rooms_1F_EventScript_RegisterThalia::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AbandonedShip_Rooms_1F_Text_ThaliaRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_THALIA_1
	release
	end

AbandonedShip_Rooms_1F_EventScript_ThaliaRematch::
	trainerbattle_rematch TRAINER_THALIA_1, AbandonedShip_Rooms_1F_Text_ThaliaRematchIntro, AbandonedShip_Rooms_1F_Text_ThaliaRematchDefeat
	msgbox AbandonedShip_Rooms_1F_Text_ThaliaPostRematch, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Rooms_1F_Text_TakingALookAround:
	.string "こういった 船は 珍しいので\n見学 しておるのですよ\pフムフム……\n他にも 部屋が ありそうですな$"

AbandonedShip_Rooms_1F_Text_ThaliaIntro:
	.string "あら こんな ところまで 来て\nキミも 物好きね!$"

AbandonedShip_Rooms_1F_Text_ThaliaDefeat:
	.string "物好き だけじゃ なくて\n強いのか……$"

AbandonedShip_Rooms_1F_Text_ThaliaPostBattle:
	.string "隣の部屋の おじさん\n見学 だなんて 怪しいわ\pわたしに 気が あるんじゃない かしら$"

AbandonedShip_Rooms_1F_Text_ThaliaRegister:
	.string "強い トレーナーの キミを\n記念に 登録 させて ちょうだいね!$"

AbandonedShip_Rooms_1F_Text_ThaliaRematchIntro:
	.string "こんな ところまで 何度も 来て\n本当に 物好きね キミって!$"

AbandonedShip_Rooms_1F_Text_ThaliaRematchDefeat:
	.string "ちょっと 強すぎない?$"

AbandonedShip_Rooms_1F_Text_ThaliaPostRematch:
	.string "あの おじさん 絶対\nわたしの ことを 見ているのよ!\lわざとらしすぎるわ!$"

AbandonedShip_Rooms_1F_Text_DemetriusIntro:
	.string "わーっ!\n見つかった…… って あれ?$"

AbandonedShip_Rooms_1F_Text_DemetriusDefeat:
	.string "何だ\nかあちゃん じゃ なかったのか$"

AbandonedShip_Rooms_1F_Text_DemetriusPostBattle:
	.string "かあちゃんに しかられて\nここまで 逃げて 来たんだ\lボクが ここに いるのは ないしょだぞ!$"

