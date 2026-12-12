ProfileMan_EventScript_Man::
	lock
	faceplayer
	goto_if_set FLAG_SYS_CHAT_USED, ProfileMan_EventScript_GivenProfileBefore
	msgbox ProfileMan_Text_CollectTrainerProfiles, MSGBOX_DEFAULT
	goto ProfileMan_EventScript_AskToSeeProfile
	end

ProfileMan_EventScript_AskToSeeProfile::
	msgbox ProfileMan_Text_MayISeeYourProfile, MSGBOX_DEFAULT
	multichoice 17, 6, MULTI_YESNOINFO_2, FALSE
	switch VAR_RESULT
	case 0, ProfileMan_EventScript_CreateProfile
	case 1, ProfileMan_EventScript_DeclineShowProfile
	case 2, ProfileMan_EventScript_Info
	case MULTI_B_PRESSED, ProfileMan_EventScript_DeclineShowProfile
	end

ProfileMan_EventScript_Info::
	msgbox ProfileMan_Text_EasyChatExplanation, MSGBOX_DEFAULT
	goto ProfileMan_EventScript_AskToSeeProfile
	end

ProfileMan_EventScript_CreateProfile::
	msgbox ProfileMan_Text_LetsSeeItThen, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, EASY_CHAT_TYPE_PROFILE
	call Common_ShowEasyChatScreen
	lock
	faceplayer
	goto_if_eq VAR_RESULT, 0, ProfileMan_EventScript_CancelShowProfile
	goto_if_eq VAR_RESULT, 1, ProfileMan_EventScript_ShowProfile
	end

ProfileMan_EventScript_CancelShowProfile::
	msgbox ProfileMan_Text_NotIntoItRightNow, MSGBOX_DEFAULT
	release
	end

ProfileMan_EventScript_ShowProfile::
	setvar VAR_0x8004, 0
	special ShowEasyChatProfile
	waitmessage
	delay 80
	msgbox ProfileMan_Text_FantasticProfile, MSGBOX_DEFAULT
	release
	end

ProfileMan_EventScript_DeclineShowProfile::
	msgbox ProfileMan_Text_ImagineYouWouldHaveWonderfulProfile, MSGBOX_DEFAULT
	release
	end

ProfileMan_EventScript_GivenProfileBefore::
	msgbox ProfileMan_Text_YouHaveWonderfulSmile, MSGBOX_DEFAULT
	goto ProfileMan_EventScript_AskToSeeNewProfile
	end

ProfileMan_EventScript_AskToSeeNewProfile::
	msgbox ProfileMan_Text_MayISeeYourNewProfile, MSGBOX_DEFAULT
	multichoice 17, 6, MULTI_YESNOINFO_2, FALSE
	switch VAR_RESULT
	case 0, ProfileMan_EventScript_CreateNewProfile
	case 1, ProfileMan_EventScript_DeclineNewProfile
	case 2, ProfileMan_EventScript_InfoNewProfile
	case MULTI_B_PRESSED, ProfileMan_EventScript_DeclineNewProfile
	end

ProfileMan_EventScript_InfoNewProfile::
	msgbox ProfileMan_Text_EasyChatExplanation, MSGBOX_DEFAULT
	goto ProfileMan_EventScript_AskToSeeNewProfile
	end

ProfileMan_EventScript_CreateNewProfile::
	msgbox ProfileMan_Text_EvenBetterThanLastProfile, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, EASY_CHAT_TYPE_PROFILE
	call Common_ShowEasyChatScreen
	lock
	faceplayer
	goto_if_eq VAR_RESULT, 0, ProfileMan_EventScript_CancelShowProfile
	goto_if_eq VAR_RESULT, 1, ProfileMan_EventScript_ShowProfile
	end

ProfileMan_EventScript_DeclineNewProfile::
	msgbox ProfileMan_Text_LikeProfileWayItIs, MSGBOX_DEFAULT
	release
	end

@ Unused
ProfileMan_EventScript_Ret::
	return

ProfileMan_Text_CollectTrainerProfiles:
	.string "こんにちは\n笑顔の 素敵な トレーナーさん!\p僕は ポケモントレーナーさん たちの\nプロフィールを 集めるのが\l趣味 なんだけど……$"

ProfileMan_Text_MayISeeYourProfile:
	.string "どうかな? 君の プロフィール\n僕に 教えて もらえないかな?$"

ProfileMan_Text_EasyChatExplanation:
	.string "プロフィールは 好きな 言葉を\n4つ 組み合わせて 作るんだよ!\pこれから 僕が\n適当な 4つの 言葉で 作った\lプロフィールを 見せるから\p君は その 言葉を\n好きなものに 入れ替えて\l君だけの プロフィールに してね!\p選べる 言葉は\nすごく たくさん あるから\lグループに 分かれて いるんだ\lポケモン とか 生活 とか 趣味…\lという 具合にね!\pだから まずは\nグループを 選んで……\lその後に 選んだ グループの\l言葉が いくつも 出てくるから\lそこから 好きな 言葉を\l見つけてね!$"

ProfileMan_Text_LetsSeeItThen:
	.string "やった! ありがとう!\nじゃ 早速 聞かせてよ!$"

ProfileMan_Text_ImagineYouWouldHaveWonderfulProfile:
	.string "そんなあ……\p君の プロフィールは さぞかし\n素敵だと 思うんだけど なぁ……$"

ProfileMan_Text_NotIntoItRightNow:
	.string "あれ? 今は 気が 乗らないんだね?\pだったら いつでも いいよ!$"

ProfileMan_Text_YouHaveWonderfulSmile:
	.string "こんにちは\n笑顔の 素敵な トレーナーさん!$"

ProfileMan_Text_MayISeeYourNewProfile:
	.string "君の 新しい プロフィールを\n教えて くれるのかな?$"

ProfileMan_Text_EvenBetterThanLastProfile:
	.string "やった! ありがとう!\pじゃあ 前にも 増して\n素敵な やつを 期待 してるよ!$"

ProfileMan_Text_LikeProfileWayItIs:
	.string "今の ままが いいんだね?\pそうだよね とても 素敵な\nプロフィール だもの!$"

ProfileMan_Text_FantasticProfile:
	.string "すっ 素晴らしい!\pまさに 君 そのもの って 感じの\n素敵な プロフィール!\pこれを 聞いた 人は\n誰もが 君の 虜に なるだろうね!\pどうも ありがとう!$"

@ Unused
ProfileMan_Text_YouKnowSecretSaying:
	.string "{JPN}ややっ!\nその 言葉を 知っている とは……\pという ことは 君も\n不思議な 出来事 クラブの 仲間 だね!$"
