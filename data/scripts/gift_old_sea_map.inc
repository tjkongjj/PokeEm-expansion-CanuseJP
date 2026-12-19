MysteryGiftScript_OldSeaMap::
	setvaddress MysteryGiftScript_OldSeaMap
	lock
	faceplayer
	vgoto_if_set FLAG_RECEIVED_OLD_SEA_MAP, OldSeaMap_Obtained
	vgoto_if_set FLAG_CAUGHT_MEW, OldSeaMap_Obtained
	setflag FLAG_ENABLE_SHIP_FARAWAY_ISLAND
	checkitem ITEM_SS_TICKET
	vgoto_if_eq VAR_RESULT, TRUE, OldSeaMap_Obtained
	vmessage sText_MysteryGiftOldSeaMapForYou
	waitmessage
	waitbuttonpress
	checkitemspace ITEM_SS_TICKET
	vgoto_if_eq VAR_RESULT, FALSE, OldSeaMap_NoBagSpace
	giveitem ITEM_SS_TICKET
	setflag FLAG_ENABLE_SHIP_FARAWAY_ISLAND
	setflag FLAG_RECEIVED_OLD_SEA_MAP
	vmessage sText_MysteryGiftOldSeaMapUseAtPort
	waitmessage
	waitbuttonpress
	release
	end

OldSeaMap_NoBagSpace:
	vmessage sText_MysteryGiftOldSeaMapBagFull
	waitmessage
	waitbuttonpress
	release
	end

OldSeaMap_Obtained:
	vmessage sText_MysteryGiftOldSeaMapThankYou
	waitmessage
	waitbuttonpress
	release
	end

sText_MysteryGiftOldSeaMapForYou:
	.string "{JPN}ふしぎなおくりもの を ご利用\nいただき ありがとう ございます!\l{PLAYER}さま ですね\pあなたさま 宛てに\nこの 海図が\l送られて きました$"

sText_MysteryGiftOldSeaMapUseAtPort:
	.string "{JPN}ミナモシティの 船着き場 で\n使える ようですね\pぜひ ご利用 してみては\nいかがでしょうか?$"

sText_MysteryGiftOldSeaMapThankYou:
	.string "{JPN}ふしぎなおくりもの を ご利用\nいただき ありがとう ございました$"

sText_MysteryGiftOldSeaMapBagFull:
	.string "{JPN}しかし {PLAYER}さま!\nたいせつなものが いっぱい です\pパソコンに 預けてから\nまた 来てください$"
