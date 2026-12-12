VerdanturfTown_WandasHouse_MapScripts::
	.byte 0

VerdanturfTown_WandasHouse_EventScript_Wally::
	lock
	faceplayer
	goto_if_set FLAG_WALLY_SPEECH, VerdanturfTown_WandasHouse_EventScript_WallyShortSpeech
	msgbox VerdanturfTown_WandasHouse_Text_StrongerSpeech, MSGBOX_DEFAULT
	setflag FLAG_WALLY_SPEECH
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallyShortSpeech::
	msgbox VerdanturfTown_WandasHouse_Text_StrongerSpeechShort, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysUncle::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_WALLY_VICTORY_ROAD, VerdanturfTown_WandasHouse_EventScript_WallysUncleEverGrande
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, VerdanturfTown_WandasHouse_EventScript_WallysUncleSlippedOff
	msgbox VerdanturfTown_WandasHouse_Text_WallysNextDoor, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysUncleSlippedOff::
	msgbox VerdanturfTown_WandasHouse_Text_WallySlippedOff, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysUncleEverGrande::
	msgbox VerdanturfTown_WandasHouse_Text_WallyGoneThatFar, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WandasBoyfriend::
	msgbox VerdanturfTown_WandasHouse_Text_CanSeeGirlfriendEveryDay, MSGBOX_NPC
	end

VerdanturfTown_WandasHouse_EventScript_Wanda::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, VerdanturfTown_WandasHouse_EventScript_WandaDontWorry
	goto_if_set FLAG_DEFEATED_WALLY_MAUVILLE, VerdanturfTown_WandasHouse_EventScript_MeetWanda
	msgbox VerdanturfTown_WandasHouse_Text_DontWorryAboutWally, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_MeetWanda::
	msgbox VerdanturfTown_WandasHouse_Text_MeetWanda, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WandaDontWorry::
	msgbox VerdanturfTown_WandasHouse_Text_DontWorryAboutWally, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysAunt::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_WALLY_VICTORY_ROAD, VerdanturfTown_WandasHouse_EventScript_WallysAuntEverGrande
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, VerdanturfTown_WandasHouse_EventScript_WallysAuntAnythingHappened
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, VerdanturfTown_WandasHouse_EventScript_WallysAuntTunnelOpen
	msgbox VerdanturfTown_WandasHouse_Text_DaughtersBoyfriendDriven, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysAuntTunnelOpen::
	msgbox VerdanturfTown_WandasHouse_Text_DaughtersBoyfriendWasDigging, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysAuntAnythingHappened::
	msgbox VerdanturfTown_WandasHouse_Text_IfAnythingHappenedToWally, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysAuntEverGrande::
	msgbox VerdanturfTown_WandasHouse_Text_WallyWasInEverGrande, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_Text_StrongerSpeech:
	.string "ミツル『{PLAYER}さんに 負けたけど\nもう 落ち込んでないよ\pだって ラルトスと 一緒に\nあちこちの ジムで 腕試し して\l凄い トレーナーに なるって\l目標が できたから!\pいつか {PLAYER}さん よりも\n強くなって もう一度\lポケモン勝負を お願い するからね!$"

VerdanturfTown_WandasHouse_Text_StrongerSpeechShort:
	.string "ミツル『いつか {PLAYER}さん よりも\n強くなって もう一度\lポケモン勝負を お願い するからね!$"

VerdanturfTown_WandasHouse_Text_WallysNextDoor:
	.string "おじさん『おお! {PLAYER}{KUN}\nミツルくんは 隣に いるよ!\pしかし 大した もんだね!\p自然に 囲まれた 環境が\nミツルくんを 元気に させている!\p……いや もしかすると\nあの子に 希望を 与えて いるのは\pポケモンなのかも しれないな……$"

VerdanturfTown_WandasHouse_Text_WallySlippedOff:
	.string "ミツルくん……\nいつの間にか 居なくなっちゃった……$"

VerdanturfTown_WandasHouse_Text_WallyGoneThatFar:
	.string "おじさん『そうですか……\nあの ミツルくんが\l一人で そんな 遠くまで……\pさすがは わたしの 弟の 息子だ!$"

VerdanturfTown_WandasHouse_Text_MeetWanda:
	.string "ミチル『あなたは……?\n……あ そうか!\pミツルくんが 言ってた\n{PLAYER}さんって あなたの ことね!\pわたしは ミツルくんの いとこ なの!\pどう? あの子 こっちに 来てから\n随分 元気に なったでしょう?$"

VerdanturfTown_WandasHouse_Text_DontWorryAboutWally:
	.string "ミチル『ミツルくんの ことなら\n大丈夫! 心配 ないわよ!\pだって わたしの いとこ だし\n何より ポケモンが 一緒 ですもの!$"

VerdanturfTown_WandasHouse_Text_CanSeeGirlfriendEveryDay:
	.string "君の お陰で\n毎日 彼女に 会えて\l俺は ハッピーだよ!$"

VerdanturfTown_WandasHouse_Text_DaughtersBoyfriendDriven:
	.string "うちの 娘の 恋人は\n随分 情熱的な 人でね\p娘に 会うため だけに\nひたすら トンネルを 掘ってるってよ!\p娘も 心配 なのか\nいつも トンネルに 足を 運んでるよ$"

VerdanturfTown_WandasHouse_Text_DaughtersBoyfriendWasDigging:
	.string "何と! 娘の 恋人 ときたら\n素手で トンネルを 掘っていたって!\pそりゃあ たまげた もんだ!$"

VerdanturfTown_WandasHouse_Text_IfAnythingHappenedToWally:
	.string "ミツルくんに もしものことが あったら\nあたしゃ トウカにいる ご両親に\l合わせる 顔が ないよ……$"

VerdanturfTown_WandasHouse_Text_WallyWasInEverGrande:
	.string "ミツルくんが サイユウに いたって!?\pそりゃ トウカの ご両親も\nびっくり するだろうねぇ$"

