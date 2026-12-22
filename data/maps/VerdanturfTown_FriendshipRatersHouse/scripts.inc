VerdanturfTown_FriendshipRatersHouse_MapScripts::
	.byte 0

VerdanturfTown_FriendshipRatersHouse_EventScript_FriendshipRater::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_EEVIUM_Z, VerdanturfTown_FriendshipRatersHouse_EventScript_FriendshipNormal
	setvar VAR_0x8004, SPECIES_EEVEE
	specialvar VAR_RESULT, DoesPlayerPartyContainSpecies
	goto_if_eq VAR_RESULT, TRUE, VerdanturfTown_FriendshipRatersHouse_EventScript_GiveEeviumZ

VerdanturfTown_FriendshipRatersHouse_EventScript_FriendshipNormal::
	msgbox VerdanturfTown_FriendshipRatersHouse_Text_SeeHowMuchPokemonLikesYou, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GetLeadMonFriendshipScore
	switch VAR_RESULT
	case FRIENDSHIP_NONE, VerdanturfTown_FriendshipRatersHouse_EventScript_DetestsYou
	case FRIENDSHIP_1_TO_49, VerdanturfTown_FriendshipRatersHouse_EventScript_VeryWary
	case FRIENDSHIP_50_TO_99, VerdanturfTown_FriendshipRatersHouse_EventScript_NotUsedToYou
	case FRIENDSHIP_100_TO_149, VerdanturfTown_FriendshipRatersHouse_EventScript_GettingUsedToYou
	case FRIENDSHIP_150_TO_199, VerdanturfTown_FriendshipRatersHouse_EventScript_LikesYouQuiteALot
	case FRIENDSHIP_200_TO_254, VerdanturfTown_FriendshipRatersHouse_EventScript_VeryHappy
	case FRIENDSHIP_MAX, VerdanturfTown_FriendshipRatersHouse_EventScript_AdoresYou
	release
	end

VerdanturfTown_FriendshipRatersHouse_EventScript_DetestsYou::
	msgbox VerdanturfTown_FriendshipRatersHouse_Text_DetestsYou, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_FriendshipRatersHouse_EventScript_VeryWary::
	msgbox VerdanturfTown_FriendshipRatersHouse_Text_VeryWary, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_FriendshipRatersHouse_EventScript_NotUsedToYou::
	msgbox VerdanturfTown_FriendshipRatersHouse_Text_NotUsedToYou, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_FriendshipRatersHouse_EventScript_GettingUsedToYou::
	msgbox VerdanturfTown_FriendshipRatersHouse_Text_GettingUsedToYou, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_FriendshipRatersHouse_EventScript_LikesYouQuiteALot::
	msgbox VerdanturfTown_FriendshipRatersHouse_Text_LikesYouQuiteALot, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_FriendshipRatersHouse_EventScript_VeryHappy::
	msgbox VerdanturfTown_FriendshipRatersHouse_Text_VeryHappy, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_FriendshipRatersHouse_EventScript_AdoresYou::
	msgbox VerdanturfTown_FriendshipRatersHouse_Text_AdoresYou, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_FriendshipRatersHouse_EventScript_Pikachu::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	msgbox VerdanturfTown_FriendshipRatersHouse_Text_Pikachu, MSGBOX_DEFAULT
	waitmoncry
	release
	end

VerdanturfTown_FriendshipRatersHouse_Text_SeeHowMuchPokemonLikesYou:
	.string "あなたの ポケモンが\nどれくらい 懐いているか 見てあげる\pあら……\nあなたの ポケモン$"

VerdanturfTown_FriendshipRatersHouse_Text_AdoresYou:
	.string "これ以上は ない ってぐらい\nあなたに 懐いているわね\l見ている こっちも 幸せに なるわ!$"

VerdanturfTown_FriendshipRatersHouse_Text_VeryHappy:
	.string "なんだか 幸せそう\nすごく あなたに 懐いているわね$"

VerdanturfTown_FriendshipRatersHouse_Text_LikesYouQuiteALot:
	.string "かなり 懐いているわね\nあなたに 甘えたそうに しているわよ$"

VerdanturfTown_FriendshipRatersHouse_Text_GettingUsedToYou:
	.string "ちょっと 懐いてきた って 感じ かな\nあなたのこと 信じている みたい$"

VerdanturfTown_FriendshipRatersHouse_Text_NotUsedToYou:
	.string "まだ あなたに 慣れていない ようね\n普通の 関係 って 感じが するわ$"

VerdanturfTown_FriendshipRatersHouse_Text_VeryWary:
	.string "…… なんだか 警戒 しているみたい\n目つきも ちょっと 怖いし\l全然 あなたに 懐いていないわ$"

VerdanturfTown_FriendshipRatersHouse_Text_DetestsYou:
	.string "…… ちょっと 言いづらいんだけど\pあなた 自分の ポケモンに\nそんなに 嫌われていて 大丈夫?$"

VerdanturfTown_FriendshipRatersHouse_Text_Pikachu:
	.string "ピカチュウ『ピカピカッ!$"


VerdanturfTown_FriendshipRatersHouse_EventScript_GiveEeviumZ::
	msgbox VerdanturfTown_FriendshipRatersHouse_Text_GiveEeviumZ, MSGBOX_DEFAULT
	giveitem ITEM_EEVIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_EEVIUM_Z
	release
	end

VerdanturfTown_FriendshipRatersHouse_Text_GiveEeviumZ:
	.string "{JPN}あら! イーブイを\n連れて いるのね\pキミに これを 授けよう\nイーブイZ よ$"
