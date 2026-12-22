FallarborTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FallarborTown_OnTransition
	.byte 0

FallarborTown_OnTransition:
	setflag FLAG_VISITED_FALLARBOR_TOWN
	setvar VAR_CONTEST_HALL_STATE, 0
	clearflag FLAG_CONTEST_SKETCH_CREATED
	end

FallarborTown_EventScript_ExpertM::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, FallarborTown_EventScript_ExpertMNormal
	msgbox FallarborTown_Text_ShadyCharactersCozmosHome, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_ExpertMNormal::
	msgbox FallarborTown_Text_RegionKnownForMeteors, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_Girl::
	msgbox FallarborTown_Text_MyPreciousAzurill, MSGBOX_NPC
	end

FallarborTown_EventScript_Gentleman::
	msgbox FallarborTown_Text_HaveYouChallengedFlannery, MSGBOX_NPC
	end

FallarborTown_EventScript_Azurill::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_AZURILL, CRY_MODE_NORMAL
	msgbox FallarborTown_Text_Azurill, MSGBOX_DEFAULT
	waitmoncry
	release
	end

FallarborTown_EventScript_BattleTentSign::
	msgbox FallarborTown_Text_BattleTentSign, MSGBOX_SIGN
	end

FallarborTown_EventScript_ContestHallSign::
	msgbox FallarborTown_Text_ContestHallSign, MSGBOX_SIGN
	end

FallarborTown_EventScript_TownSign::
	msgbox FallarborTown_Text_TownSign, MSGBOX_SIGN
	end

FallarborTown_EventScript_MoveTutorSign::
	msgbox FallarborTown_Text_MoveTutorSign, MSGBOX_SIGN
	end

FallarborTown_Text_ShadyCharactersCozmosHome:
	.string "なんだ なんだ!?\pソライシ博士の 家に\n怪しげな 人物が\l出入り しておった ようだが……$"

FallarborTown_Text_RegionKnownForMeteors:
	.string "ここいら 一帯は\n昔から 隕石が 多くてな\pりゅうせいのたきも 隕石が 落ちて\nできたとか そう 言われておる$"

FallarborTown_Text_MyPreciousAzurill:
	.string "ほら! 見てちょうだい!\nわたしの 大切な ルリリ!\pツヤツヤの ナデナデの フカフカよ!$"

FallarborTown_Text_Azurill:
	.string "ルリリ『るーりーるー$"

FallarborTown_Text_HaveYouChallengedFlannery:
	.string "フエンタウンの ジムリーダー\nアスナとは 戦ったかね?\pあの子の おじいさんは すごかったよ\nなんでも ポケモンリーグの\l四天王 だった らしいからね\pきっと アスナも これから\n素晴らしい トレーナーに なるだろうね$"

FallarborTown_Text_BattleTentSign:
	.string "バトルテント ハジツゲタウン 会場\n集え! 最強 チーム$"

FallarborTown_Text_ContestHallSign:
	.string "ポケモンコンテスト ハジツゲタウン 会場\nノーマルランク 開催中!$"

FallarborTown_Text_TownSign:
	.string "ここは ハジツゲ タウン\n小さな 畑が ある 農村$"

FallarborTown_Text_MoveTutorSign:
	.string "「わざおしえマニアの 家」\nポケモンの 技 教えます!$"


FallarborTown_EventScript_VenipedeChild::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_PIDGEOTITE, FallarborTown_EventScript_VenipedeChildThanks
	goto_if_set FLAG_PIDGEOTITE_VENIPEDE_FOUND, FallarborTown_EventScript_VenipedeChildRemind
	msgbox FallarborTown_Text_VenipedeChildAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FallarborTown_EventScript_VenipedeChildDecline
	setflag FLAG_PIDGEOTITE_VENIPEDE_FOUND
	msgbox FallarborTown_Text_VenipedeChildAccepted, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_VenipedeChildDecline::
	msgbox FallarborTown_Text_VenipedeChildDecline, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_VenipedeChildRemind::
	msgbox FallarborTown_Text_VenipedeChildRemind, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_VenipedeChildThanks::
	msgbox FallarborTown_Text_VenipedeChildThanks, MSGBOX_DEFAULT
	release
	end

FallarborTown_Text_VenipedeChildAsk:
	.string "{JPN}ねえねえ まいごの フシデを\nひろったの\pデボンの ふだが ついてたよ\nカナズミの デボンに とどけて?$"

FallarborTown_Text_VenipedeChildAccepted:
	.string "{JPN}やった! ありがとう!\nフシデを おねがいね!$"

FallarborTown_Text_VenipedeChildDecline:
	.string "{JPN}えー…… こまったなあ$"

FallarborTown_Text_VenipedeChildRemind:
	.string "{JPN}フシデを カナズミの デボンに\nとどけてね!$"

FallarborTown_Text_VenipedeChildThanks:
	.string "{JPN}フシデ とどけて くれたんだね\nありがとう!$"
