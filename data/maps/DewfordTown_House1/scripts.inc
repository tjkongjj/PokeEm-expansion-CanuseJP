DewfordTown_House1_MapScripts::
	.byte 0

DewfordTown_House1_EventScript_Man::
	msgbox DewfordTown_House1_Text_LotToBeSaidForLivingOnIsland, MSGBOX_NPC
	end

DewfordTown_House1_EventScript_Woman::
	msgbox DewfordTown_House1_Text_LifeGoesSlowlyOnIsland, MSGBOX_NPC
	end

DewfordTown_House1_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox DewfordTown_House1_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

DewfordTown_House1_Text_LotToBeSaidForLivingOnIsland:
	.string "こういう 小さな 島で\nポケモンと 家族 仲良く 暮らすのも\lなかなか いい ものですよ$"

DewfordTown_House1_Text_LifeGoesSlowlyOnIsland:
	.string "わたしは カイナシティ という\n大きな 港町 から\lお嫁さんに 来たのよ\pのんびりとした 島 だけれど\n綺麗な 海に 囲まれて いれば\lそれだけで 幸せ なんだね$"

DewfordTown_House1_Text_Zigzagoon:
	.string "ジグザグマ『ぐぐう!$"

