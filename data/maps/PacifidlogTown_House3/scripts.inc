PacifidlogTown_House3_MapScripts::
	.byte 0

PacifidlogTown_House3_EventScript_Trader::
	lock
	faceplayer
	goto_if_set FLAG_PACIFIDLOG_NPC_TRADE_COMPLETED, PacifidlogTown_House3_EventScript_TradeCompleted
	ingame_trade INGAME_TRADE_HORSEA, PacifidlogTown_House3_Text_WillingToTradeIt, PacifidlogTown_House3_EventScript_DeclineTrade, PacifidlogTown_House3_EventScript_NotRequestedMon, PacifidlogTown_House3_Text_ItsSubtlyDifferentThankYou
	setflag FLAG_PACIFIDLOG_NPC_TRADE_COMPLETED
	release
	end

PacifidlogTown_House3_EventScript_DeclineTrade::
	msgbox PacifidlogTown_House3_Text_NotDesperateOrAnything, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House3_EventScript_NotRequestedMon::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox PacifidlogTown_House3_Text_WontAcceptAnyLessThanRealMon, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House3_EventScript_TradeCompleted::
	msgbox PacifidlogTown_House3_Text_ReallyWantedToGetBagon, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House3_EventScript_Girl::
	msgbox PacifidlogTown_House3_Text_IsThatAPokedex, MSGBOX_NPC
	end

PacifidlogTown_House3_Text_WillingToTradeIt:
	.string "{JPN}見てくれよ この {STR_VAR_2}!\n俺が 昨日 自分の 誕生日に\l記念に 捕まえた {STR_VAR_2}だ!\pお! 欲しい って 顔を したな?\nまっ 貴重な {STR_VAR_2}だからな!\pよし! {STR_VAR_1}と だったら\n交換 して やっても いいぞ!$"

PacifidlogTown_House3_Text_ItsSubtlyDifferentThankYou:
	.string "{JPN}おっ これが {STR_VAR_1} かあー!\nやっぱ {STR_VAR_2} とは\l色々 似ている ようで\l微妙に 違うなあ!\pサンキュ!$"

PacifidlogTown_House3_Text_WontAcceptAnyLessThanRealMon:
	.string "だめだめ! {STR_VAR_1} じゃないと \n引き受けられないね!$"

PacifidlogTown_House3_Text_NotDesperateOrAnything:
	.string "ふーん やめるのか……\pまっ 俺の方も\nどうしても って わけじゃ ないしね$"

PacifidlogTown_House3_Text_ReallyWantedToGetBagon:
	.string "自分で 探しても いいんだけど……\p他の トレーナーが 捕まえた\nタツベイ って いうのが\lどうしても 欲しかったんだよね$"

PacifidlogTown_House3_Text_IsThatAPokedex:
	.string "それって ポケモンずかん?\pそれって あなた たくさんの\nポケモンと 出会った ってこと?\pそれって すっごい うらやましい!$"

