MysteryGiftScript_AuroraTicket::
	setvaddress MysteryGiftScript_AuroraTicket
	lock
	faceplayer
	vgoto_if_set FLAG_RECEIVED_AURORA_TICKET, AuroraTicket_Obtained
	vgoto_if_set FLAG_BATTLED_DEOXYS, AuroraTicket_Obtained
	setflag FLAG_ENABLE_SHIP_BIRTH_ISLAND
	checkitem ITEM_SS_TICKET
	vgoto_if_eq VAR_RESULT, TRUE, AuroraTicket_Obtained
	vmessage sText_AuroraTicketForYou
	waitmessage
	waitbuttonpress
	checkitemspace ITEM_SS_TICKET
	vgoto_if_eq VAR_RESULT, FALSE, AuroraTicket_NoBagSpace
	giveitem ITEM_SS_TICKET
	setflag FLAG_ENABLE_SHIP_BIRTH_ISLAND
	setflag FLAG_RECEIVED_AURORA_TICKET
	vmessage sText_AuroraTicketUseAtPort
	waitmessage
	waitbuttonpress
	release
	end

AuroraTicket_NoBagSpace:
	vmessage sText_AuroraTicketBagFull
	waitmessage
	waitbuttonpress
	release
	end

AuroraTicket_Obtained:
	vmessage sText_AuroraTicketThankYou
	waitmessage
	waitbuttonpress
	release
	end

sText_AuroraTicketForYou:
	.string "{JPN}ふしぎなおくりもの を ご利用\nいただき ありがとう ございます!\l{PLAYER}さま ですね\pあなたさま 宛てに\nこの チケットが\l送られて きました$"

sText_AuroraTicketUseAtPort:
	.string "{JPN}ミナモシティの 船着き場 で\n使える ようですね\pぜひ ご利用 してみては\nいかがでしょうか?$"

sText_AuroraTicketThankYou:
	.string "{JPN}ふしぎなおくりもの を ご利用\nいただき ありがとう ございました$"

sText_AuroraTicketBagFull:
	.string "{JPN}しかし {PLAYER}さま!\nたいせつなものが いっぱい です\pパソコンに 預けてから\nまた 来てください$"
