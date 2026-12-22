Route123_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route123_OnTransition
	.byte 0

Route123_OnTransition:
	special SetRoute123Weather
	call StoneSeller_EventScript_UpdateLocation
	end

Route123_EventScript_GigaDrainGirl::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_GIGA_DRAIN, Route123_EventScript_ReceivedGigaDrain
	msgbox Route123_Text_LoveGrassMonsHaveAny, MSGBOX_DEFAULT
	special IsGrassTypeInParty
	goto_if_eq VAR_RESULT, FALSE, Route123_EventScript_NoGrassMons
	msgbox Route123_Text_YouLikeGrassMonsTooHaveThis, MSGBOX_DEFAULT
	giveitem ITEM_TM_GIGA_DRAIN
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_GIGA_DRAIN
	msgbox Route123_Text_CheckTreesWithMyGrassMon, MSGBOX_DEFAULT
	release
	end

Route123_EventScript_NoGrassMons::
	release
	end

Route123_EventScript_ReceivedGigaDrain::
	msgbox Route123_Text_CheckTreesWithMyGrassMon, MSGBOX_DEFAULT
	release
	end

Route123_EventScript_RouteSign::
	msgbox Route123_Text_RouteSign, MSGBOX_SIGN
	end

Route123_EventScript_RouteSignMtPyre::
	msgbox Route123_Text_RouteSignMtPyre, MSGBOX_SIGN
	end

Route123_EventScript_BerryMastersHouseSign::
	msgbox Route123_Text_BerryMastersHouse, MSGBOX_SIGN
	end

Route123_EventScript_Wendy::
	trainerbattle_single TRAINER_WENDY, Route123_Text_WendyIntro, Route123_Text_WendyDefeat
	msgbox Route123_Text_WendyPostBattle, MSGBOX_AUTOCLOSE
	end

Route123_EventScript_Braxton::
	trainerbattle_single TRAINER_BRAXTON, Route123_Text_BraxtonIntro, Route123_Text_BraxtonDefeat
	msgbox Route123_Text_BraxtonPostBattle, MSGBOX_AUTOCLOSE
	end

Route123_EventScript_Violet::
	trainerbattle_single TRAINER_VIOLET, Route123_Text_VioletIntro, Route123_Text_VioletDefeat
	msgbox Route123_Text_VioletPostBattle, MSGBOX_AUTOCLOSE
	end

Route123_EventScript_Cameron::
	trainerbattle_single TRAINER_CAMERON_1, Route123_Text_CameronIntro, Route123_Text_CameronDefeat, Route123_EventScript_RegisterCameron
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route123_EventScript_RematchCameron
	msgbox Route123_Text_CameronPostBattle, MSGBOX_DEFAULT
	release
	end

Route123_EventScript_RegisterCameron::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route123_Text_CameronRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_CAMERON_1
	release
	end

Route123_EventScript_RematchCameron::
	trainerbattle_rematch TRAINER_CAMERON_1, Route123_Text_CameronRematchIntro, Route123_Text_CameronRematchDefeat
	msgbox Route123_Text_CameronPostRematch, MSGBOX_AUTOCLOSE
	end

Route123_EventScript_Jacki::
	trainerbattle_single TRAINER_JACKI_1, Route123_Text_JackiIntro, Route123_Text_JackiDefeat, Route123_EventScript_RegisterJacki
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route123_EventScript_RematchJacki
	msgbox Route123_Text_JackiPostBattle, MSGBOX_DEFAULT
	release
	end

Route123_EventScript_RegisterJacki::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route123_Text_JackiRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_JACKI_1
	release
	end

Route123_EventScript_RematchJacki::
	trainerbattle_rematch TRAINER_JACKI_1, Route123_Text_JackiRematchIntro, Route123_Text_JackiRematchDefeat
	msgbox Route123_Text_JackiPostRematch, MSGBOX_AUTOCLOSE
	end

Route123_EventScript_Miu::
	trainerbattle_double TRAINER_MIU_AND_YUKI, Route123_Text_MiuIntro, Route123_Text_MiuDefeat, Route123_Text_MiuNotEnoughMons
	msgbox Route123_Text_MiuPostBattle, MSGBOX_AUTOCLOSE
	end

Route123_EventScript_Yuki::
	trainerbattle_double TRAINER_MIU_AND_YUKI, Route123_Text_YukiIntro, Route123_Text_YukiDefeat, Route123_Text_YukiNotEnoughMons
	msgbox Route123_Text_YukiPostBattle, MSGBOX_AUTOCLOSE
	end

Route123_EventScript_Kindra::
	trainerbattle_single TRAINER_KINDRA, Route123_Text_KindraIntro, Route123_Text_KindraDefeat
	msgbox Route123_Text_KindraPostBattle, MSGBOX_AUTOCLOSE
	end

Route123_EventScript_Frederick::
	trainerbattle_single TRAINER_FREDRICK, Route123_Text_FrederickIntro, Route123_Text_FrederickDefeat
	msgbox Route123_Text_FrederickPostBattle, MSGBOX_AUTOCLOSE
	end

Route123_EventScript_Alberto::
	trainerbattle_single TRAINER_ALBERTO, Route123_Text_AlbertoIntro, Route123_Text_AlbertoDefeat
	msgbox Route123_Text_AlbertoPostBattle, MSGBOX_AUTOCLOSE
	end

Route123_EventScript_Ed::
	trainerbattle_single TRAINER_ED, Route123_Text_EdIntro, Route123_Text_EdDefeat
	msgbox Route123_Text_EdPostBattle, MSGBOX_AUTOCLOSE
	end

Route123_EventScript_Kayley::
	trainerbattle_single TRAINER_KAYLEY, Route123_Text_KayleyIntro, Route123_Text_KayleyDefeat
	msgbox Route123_Text_KayleyPostBattle, MSGBOX_AUTOCLOSE
	end

Route123_EventScript_Jonas::
	trainerbattle_single TRAINER_JONAS, Route123_Text_JonasIntro, Route123_Text_JonasDefeat
	msgbox Route123_Text_JonasPostBattle, MSGBOX_AUTOCLOSE
	end

Route123_EventScript_Jazmyn::
	trainerbattle_single TRAINER_JAZMYN, Route123_Text_JazmynIntro, Route123_Text_JazmynDefeat
	msgbox Route123_Text_JazmynPostBattle, MSGBOX_AUTOCLOSE
	end

Route123_EventScript_Davis::
	trainerbattle_single TRAINER_DAVIS, Route123_Text_DavisIntro, Route123_Text_DavisDefeat
	msgbox Route123_Text_DavisPostBattle, MSGBOX_AUTOCLOSE
	end

Route123_EventScript_Fernando::
	trainerbattle_single TRAINER_FERNANDO_1, Route123_Text_FernandoIntro, Route123_Text_FernandoDefeat, Route123_EventScript_RegisterFernando
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route123_EventScript_RematchFernando
	msgbox Route123_Text_FernandoPostBattle, MSGBOX_DEFAULT
	release
	end

Route123_EventScript_RegisterFernando::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route123_Text_FernandoRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_FERNANDO_1
	release
	end

Route123_EventScript_RematchFernando::
	trainerbattle_rematch TRAINER_FERNANDO_1, Route123_Text_FernandoRematchIntro, Route123_Text_FernandoRematchDefeat
	msgbox Route123_Text_FernandoPostRematch, MSGBOX_AUTOCLOSE
	end

Route123_Text_LoveGrassMonsHaveAny:
	.string "あたし くさタイプの ポケモン\n大好き なの!\pあなたは くさタイプの ポケモン\n持って いないの……?"
	.string "$"

Route123_Text_YouLikeGrassMonsTooHaveThis:
	.string "あら!?\pあなたも くさタイプの ポケモンが\n大好き なのね!\pうれしいから これ あげちゃう!\n友達の しるし よ!"
	.string ""
	.string ""
	.string ""
	.string "$"

Route123_Text_CheckTreesWithMyGrassMon:
	.string "くさポケモンと 一緒に\n木の 様子を 見てまわってるの\lいってみれば 木の お医者さんね"
	.string "$"

Route123_Text_RouteSign:
	.string "{RIGHT_ARROW} 123番 道路\n{LEFT_ARROW} 118番 道路"
	.string "$"

Route123_Text_RouteSignMtPyre:
	.string "{UP_ARROW}…… おくりびやま\n心 弱きもの 近寄る べからず"
	.string "$"

Route123_Text_BerryMastersHouse:
	.string "「きのみ 名人の 家」$"

Route123_EventScript_DodrioBerryOldMan::
	lock
	faceplayer
	msgbox Route123_Text_DodrioBerryInvite, MSGBOX_DEFAULT
Route123_EventScript_DodrioBerryMenu::
	multichoice 19, 4, MULTI_MINIGAME_MENU, FALSE
	switch VAR_RESULT
	case 0, Route123_EventScript_DodrioBerryJoin
	case 1, Route123_EventScript_DodrioBerryExplain
	case 2, Route123_EventScript_DodrioBerryPrize
	case 3, Route123_EventScript_DodrioBerryDecline
	case MULTI_B_PRESSED, Route123_EventScript_DodrioBerryDecline

Route123_EventScript_DodrioBerryExplain::
	msgbox Route123_Text_DodrioBerryExplain, MSGBOX_DEFAULT
	goto Route123_EventScript_DodrioBerryMenu

Route123_EventScript_DodrioBerryPrize::
	msgbox Route123_Text_DodrioBerryPrize, MSGBOX_DEFAULT
	goto Route123_EventScript_DodrioBerryMenu

Route123_EventScript_DodrioBerryJoin::
	setvar VAR_0x8005, 1
	special IsDodrioInParty
	goto_if_eq VAR_RESULT, FALSE, Route123_EventScript_DodrioBerryNoMon
	msgbox Route123_Text_DodrioBerryEnterWhich, MSGBOX_DEFAULT
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8005, 1
	special ChooseMonForWirelessMinigame
	goto_if_ge VAR_0x8004, PARTY_SIZE, Route123_EventScript_DodrioBerryAbort
	special Special_StartSoloDodrioBerryPicking
	release
	end

Route123_EventScript_DodrioBerryDecline::
	msgbox Route123_Text_DodrioBerryDecline, MSGBOX_DEFAULT
	release
	end

Route123_EventScript_DodrioBerryNoMon::
	msgbox Route123_Text_DodrioBerryNoMon, MSGBOX_DEFAULT
	release
	end

Route123_EventScript_DodrioBerryAbort::
	closemessage
	release
	end

Route123_Text_DodrioBerryInvite:
	.string "{JPN}おお ドードリオの\n"
	.string "{JPN}きのみとりを やって みんかね？\p"
	.string "{JPN}上手に とれたら きのみを\n"
	.string "{JPN}分けて あげよう$"

Route123_Text_DodrioBerryDecline:
	.string "{JPN}そうか\n"
	.string "{JPN}また いつでも 来なさい$"

Route123_Text_DodrioBerryEnterWhich:
	.string "{JPN}どの ポケモンを\n"
	.string "{JPN}参加 させる？$"

Route123_Text_DodrioBerryExplain:
	.string "{JPN}左 上 右キーで 3つの 頭を\n"
	.string "{JPN}動かして きのみを とるんじゃ\p"
	.string "{JPN}ドードリオを 手持ちに\n"
	.string "{JPN}連れてくるんじゃよ$"

Route123_Text_DodrioBerryPrize:
	.string "{JPN}1000点以上 とれたら\n"
	.string "{JPN}きのみを 3種 分けよう\p"
	.string "{JPN}珍しい きのみも\n"
	.string "{JPN}混ざって おるぞ$"

Route123_Text_DodrioBerryNoMon:
	.string "{JPN}手持ちに ドードリオが\n"
	.string "{JPN}いないようじゃな\p"
	.string "{JPN}ドードリオを 連れてきなさい$"
