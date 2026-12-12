PetalburgCity_WallysHouse_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PetalburgCity_WallysHouse_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PetalburgCity_WallysHouse_OnWarp
	.byte 0

PetalburgCity_WallysHouse_OnWarp:
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_WallysHouse_EventScript_PlayerWallysDadFaceEachOther
	.2byte 0

PetalburgCity_WallysHouse_EventScript_PlayerWallysDadFaceEachOther::
	turnobject LOCALID_PLAYER, DIR_EAST
	turnobject LOCALID_WALLYS_HOUSE_WALLYS_DAD, DIR_WEST
	end

PetalburgCity_WallysHouse_OnFrame:
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_WallysHouse_EventScript_GiveHMSurf
	.2byte 0

PetalburgCity_WallysHouse_EventScript_GiveHMSurf::
	lockall
	msgbox PetalburgCity_WallysHouse_Text_PleaseExcuseUs, MSGBOX_DEFAULT
	giveitem ITEM_HM_SURF
	setflag FLAG_RECEIVED_HM_SURF
	msgbox PetalburgCity_WallysHouse_Text_SurfGoAllSortsOfPlaces, MSGBOX_DEFAULT
	setvar VAR_PETALBURG_CITY_STATE, 5
	releaseall
	end

PetalburgCity_WallysHouse_EventScript_WallysDad::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_WALLY_VICTORY_ROAD, PetalburgCity_WallysHouse_EventScript_DefeatedWallyInVictoryRoad
	goto_if_set FLAG_RECEIVED_HM_SURF, PetalburgCity_WallysHouse_EventScript_ReceievedHMSurf
	goto_if_set FLAG_THANKED_FOR_PLAYING_WITH_WALLY, PetalburgCity_WallysHouse_EventScript_PlayedWithWally
	msgbox PetalburgCity_WallysHouse_Text_ThanksForPlayingWithWally, MSGBOX_DEFAULT
	setflag FLAG_THANKED_FOR_PLAYING_WITH_WALLY
	release
	end

PetalburgCity_WallysHouse_EventScript_ReceievedHMSurf::
	msgbox PetalburgCity_WallysHouse_Text_WallyIsComingHomeSoon, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_DefeatedWallyInVictoryRoad::
	msgbox PetalburgCity_WallysHouse_Text_YouMetWallyInEverGrandeCity, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_PlayedWithWally::
	msgbox PetalburgCity_WallysHouse_Text_WonderHowWallyIsDoing, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_WallysMom::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_SURF, PetalburgCity_WallysHouse_EventScript_ReceivedHMSurf
	msgbox PetalburgCity_WallysHouse_Text_WallyWasReallyHappy, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_ReceivedHMSurf::
	msgbox PetalburgCity_WallysHouse_Text_WallyLeftWithoutTelling, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_Text_ThanksForPlayingWithWally:
	.string "君は……\nそうか {PLAYER}{KUN} だね?\pさっきは ミツルの 相手を してくれて\nありがとう……\pあの子は 生まれた 時から\n体が 丈夫では なくてね\pそれで 少しの 間 シダケタウンの\n私の 親戚の 家で\l預かってもらう ことに したんだよ\pあそこは ここよりも ずっと\n空気が きれいな ところ だからね!\p……で ミツルかい? ミツルなら\nもう 出発 していったよ\p今頃は どの 辺りかなあ……$"

PetalburgCity_WallysHouse_Text_WonderHowWallyIsDoing:
	.string "ミツルは どうしてるかなあ……$"

PetalburgCity_WallysHouse_Text_PleaseExcuseUs:
	.string "{PLAYER}{KUN}!\n無理に 呼び出して すまなかったね!\pミツルは シダケタウンに 行ってから\nすっかり 元気を 取り戻したよ!\pそれも みんな 君の おかげさ!\p何しろ この町を 出る時に\nミツルが ポケモンを 捕まえるのを\l手伝って くれただろう?\pあの時の ことが ミツルは とっても\nうれしかった らしいんだ!\pいや ミツル だけじゃない\n父親の 私も うれしいよ!\pあの子に 君の ような\n優しい 友達が できたことが ね!\pそのお礼 という わけでは ないけど\nこれを 受け取って くれないか!$"

PetalburgCity_WallysHouse_Text_SurfGoAllSortsOfPlaces:
	.string "なみのりを 使えるように なれば\n"
	.string "色んな 場所に 行けるように なるよ!$"

PetalburgCity_WallysHouse_Text_WallyIsComingHomeSoon:
	.string "もうすぐ ミツルが 帰ってくるぞ!\n楽しみだなあ……!$"

PetalburgCity_WallysHouse_Text_YouMetWallyInEverGrandeCity:
	.string "ええっ!? サイユウシティで\nミツルと 出会った だって……?\pんもう {PLAYER}{KUN}ってばー\pいくら あの子が 元気に なったからって\nそんな 遠くの 町 まで\l一人で 行けるわけ ないよねえ……$"

PetalburgCity_WallysHouse_Text_WallyWasReallyHappy:
	.string "ミツルが ポケモンを 捕まえた って\n"
	.string "すごく うれしそうに 話していたの\p"
	.string "あの子の あんな 笑顔 久しぶり$"

PetalburgCity_WallysHouse_Text_WallyLeftWithoutTelling:
	.string "うちの 主人には 内緒 だけど\p実は ミツルったら シダケタウンを\n勝手に 出て 行っちゃった らしいの……\pあの子 体は 弱かったけど\n案外 しっかりした 性格 だから\l必ず 無事で 帰ってくると\l私は 信じてるわ!$"
