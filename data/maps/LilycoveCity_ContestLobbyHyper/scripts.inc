LilycoveCity_ContestLobbyHyper_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LilycoveCity_ContestLobbyHyper_OnTransition
	.byte 0

@ Hyper-rank venue copied from the Frontier lobby. The Frontier story
@ NPCs (Yoriko and company) and the contest artist stay hidden here:
@ the artist event only fires at the Frontier (Master) venue.
LilycoveCity_ContestLobbyHyper_OnTransition:
	setflag FLAG_TEMP_1D
	setflag FLAG_TEMP_1E
	setflag FLAG_TEMP_1F
	call LilycoveCity_ContestLobby_EventScript_TryShowContestReporter
	call LilycoveCity_ContestLobby_EventScript_TryShowBlendMaster
	end

@ Hyper-rank receptionist. The shared reception script gives the
@ Pokeblock Case if needed; the hyper-rank flag fixes the rank and
@ routes the post-contest warp back to this lobby.
LilycoveCity_ContestLobbyHyper_EventScript_ContestReceptionist::
	special ClearLinkContestFlags
	clearflag FLAG_CONTEST_BEGINNER_ACTIVE
	clearflag FLAG_CONTEST_SMALL_STAGE_ACTIVE
	clearflag FLAG_CONTEST_SUPER_RANK_ACTIVE
	clearflag FLAG_CONTEST_MASTER_ACTIVE
	setflag FLAG_CONTEST_HYPER_RANK_ACTIVE
	call LilycoveCity_ContestLobby_EventScript_SpeakToContestReceptionist
	call LilycoveCity_ContestLobby_EventScript_LeadToContestHall
	special SetContestTrainerGfxIds
	call LilycoveCity_ContestLobby_EventScript_SetPlayerGfx
	call LilycoveCity_ContestLobby_EventScript_SetContestType
	call LilycoveCity_ContestLobby_EventScript_WarpToContestHall
	waitstate
	end

@ Link contest reception is available here as well as at the Frontier.
@ The hyper-rank flag marks this venue as the return destination.
LilycoveCity_ContestLobbyHyper_EventScript_LinkContestReceptionist::
	clearflag FLAG_CONTEST_BEGINNER_ACTIVE
	clearflag FLAG_CONTEST_SMALL_STAGE_ACTIVE
	clearflag FLAG_CONTEST_SUPER_RANK_ACTIVE
	clearflag FLAG_CONTEST_MASTER_ACTIVE
	setflag FLAG_CONTEST_HYPER_RANK_ACTIVE
	goto LilycoveCity_ContestLobby_EventScript_LinkContestReceptionist
	end

@ The wandering girl is Lilycove-only: her lines mention the museum
@ and the department store, so she has her own script/text here
@ instead of the shared Frontier lobby one.
LilycoveCity_ContestLobbyHyper_EventScript_Girl::
	msgbox LilycoveCity_ContestLobbyHyper_Text_GirlWalkCourse, MSGBOX_NPC
	end

LilycoveCity_ContestLobbyHyper_EventScript_BlackBelt::
	msgbox LilycoveCity_ContestLobbyHyper_Text_HyperRankHereICome, MSGBOX_NPC
	end

LilycoveCity_ContestLobbyHyper_Text_GirlWalkCourse:
	.string "{JPN}コンテストを 見て びじゅつかんへ。\nそれから デパートで おかいもの。\p毎日の おさんぽコースなの！$"

LilycoveCity_ContestLobbyHyper_Text_HyperRankHereICome:
	.string "{JPN}いよいよ ハイパーランクだ……！\nおれの ポケモンちゃんの かわいさを\lみんなに 見てもらうんだ！\pわくわくも ドキドキも\nみんなに つたわると いいな！$"
