SSTidalLowerDeck_MapScripts::
	.byte 0

SSTidalLowerDeck_EventScript_Phillip::
	trainerbattle_single TRAINER_PHILLIP, SSTidalLowerDeck_Text_PhillipIntro, SSTidalLowerDeck_Text_PhillipDefeat
	msgbox SSTidalLowerDeck_Text_PhillipPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalLowerDeck_EventScript_Leonard::
	trainerbattle_single TRAINER_LEONARD, SSTidalLowerDeck_Text_LeonardIntro, SSTidalLowerDeck_Text_LeonardDefeat
	msgbox SSTidalLowerDeck_Text_LeonardPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalLowerDeck_Text_PhillipIntro:
	.string "こんなに でっかい ところ\n"
	.string "掃除 してるのも 飽きたぞ!\l"
	.string "ちょいと 勝負 しようや!$"

SSTidalLowerDeck_Text_PhillipDefeat:
	.string "弟 負けちまったよ!$"

SSTidalLowerDeck_Text_PhillipPostBattle:
	.string "おれたち お掃除 ブラザーズ!\p兄貴が 洗剤 ぶちまけてー\n弟 せっせと 磨くのさー$"

SSTidalLowerDeck_Text_LeonardIntro:
	.string "こんなに 広いから\n"
	.string "船底で ポケモン勝負 しても\l"
	.string "大丈夫 だろ?$"

SSTidalLowerDeck_Text_LeonardDefeat:
	.string "兄貴 負けちまったよ!$"

SSTidalLowerDeck_Text_LeonardPostBattle:
	.string "{JPN}おれたち お掃除 ブラザーズ!\p兄貴が 洗剤 ぶちまけてー\n弟 せっせと 磨くのさー$"

