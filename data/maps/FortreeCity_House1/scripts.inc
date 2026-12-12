FortreeCity_House1_MapScripts::
	.byte 0

FortreeCity_House1_EventScript_Trader::
	lock
	faceplayer
	goto_if_set FLAG_FORTREE_NPC_TRADE_COMPLETED, FortreeCity_House1_EventScript_TradeCompleted
	ingame_trade INGAME_TRADE_PLUSLE, FortreeCity_House1_Text_YouWillTradeWontYou, FortreeCity_House1_EventScript_DeclineTrade, FortreeCity_House1_EventScript_NotRequestedMon, FortreeCity_House1_Text_MonYouTakeCare
	setflag FLAG_FORTREE_NPC_TRADE_COMPLETED
	release
	end

FortreeCity_House1_EventScript_DeclineTrade::
	msgbox FortreeCity_House1_Text_YouWontTradeMe, MSGBOX_DEFAULT
	release
	end

FortreeCity_House1_EventScript_NotRequestedMon::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox FortreeCity_House1_Text_ThisIsntAMon, MSGBOX_DEFAULT
	release
	end

FortreeCity_House1_EventScript_TradeCompleted::
	msgbox FortreeCity_House1_Text_GoingToMakeVolbeatStrong, MSGBOX_DEFAULT
	release
	end

FortreeCity_House1_EventScript_ExpertF::
	msgbox FortreeCity_House1_Text_TradingMemoriesWithOthers, MSGBOX_NPC
	end

FortreeCity_House1_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox FortreeCity_House1_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

FortreeCity_House1_Text_YouWillTradeWontYou:
	.string "{JPN}うぉー!\nどうしても {STR_VAR_1}が ほしーっ!\l……と\l心の 叫びを 聞かれて しまった!\p聞いた からには\nきみの {STR_VAR_1}と ボクの {STR_VAR_2}を\lもちろん 交換 するでしょ!$"

FortreeCity_House1_Text_MonYouTakeCare:
	.string "{JPN}おー やったー!\p{STR_VAR_1} よく来たなー!\n{STR_VAR_2} 元気で やれよー!$"

FortreeCity_House1_Text_ThisIsntAMon:
	.string "いやソレ\n{STR_VAR_1}じゃないでしょ$"

FortreeCity_House1_Text_YouWontTradeMe:
	.string "え 交換 しないの?\n心の 叫びを 聞いたくせに……$"

FortreeCity_House1_Text_GoingToMakeVolbeatStrong:
	.string "よし 今から\nバルビートを 強く するぞー!\lプラスルも 強く してやってよ!$"

FortreeCity_House1_Text_TradingMemoriesWithOthers:
	.string "人と ポケモンを 交換 する……\pつまりは それぞれの\n思い出を 交換 しているのじゃな$"

FortreeCity_House1_Text_Zigzagoon:
	.string "ジグザグマ『グモモォ?$"

