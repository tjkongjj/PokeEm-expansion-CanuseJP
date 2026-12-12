MossdeepCity_House3_MapScripts::
	.byte 0

MossdeepCity_House3_EventScript_SuperRodFisherman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_SUPER_ROD, MossdeepCity_House3_EventScript_ReceivedSuperRod
	msgbox MossdeepCity_House3_Text_YouWantSuperRod, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_House3_EventScript_DeclineSuperRod
	msgbox MossdeepCity_House3_Text_SuperRodIsSuper, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_ROD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_SUPER_ROD
	msgbox MossdeepCity_House3_Text_TryDroppingRodInWater, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House3_EventScript_ReceivedSuperRod::
	msgbox MossdeepCity_House3_Text_GoAfterSeafloorPokemon, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House3_EventScript_DeclineSuperRod::
	msgbox MossdeepCity_House3_Text_DontYouLikeToFish, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House3_Text_YouWantSuperRod:
	.string "おーい! トレーナーよお!\nすごいつりざおは 本当に すごいぞお\pなんたって 海底に いる\nポケモンも 釣り上げられる からのお!\pどお? 欲しく なった?$"

MossdeepCity_House3_Text_SuperRodIsSuper:
	.string "そうだろ そうだろ! すごいつりざおは\n本当に すごい からのお!$"

MossdeepCity_House3_Text_TryDroppingRodInWater:
	.string "水の ある ところなら\nどこでも つりざお 使うと いいぞお!$"

MossdeepCity_House3_Text_DontYouLikeToFish:
	.string "あら?\n釣りは 嫌い なのかね?$"

MossdeepCity_House3_Text_GoAfterSeafloorPokemon:
	.string "すごいつりざおで\n海底の ポケモンも 釣り上げろお!$"
