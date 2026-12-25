VerdanturfTown_ContestStage_MapScripts::
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, VerdanturfTown_ContestStage_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, VerdanturfTown_ContestStage_OnFrame
	map_script MAP_SCRIPT_ON_TRANSITION, VerdanturfTown_ContestStage_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, ContestHall_OnResume
	map_script MAP_SCRIPT_ON_RETURN_TO_FIELD, ContestHall_OnReturn
	.byte 0

VerdanturfTown_ContestStage_OnTransition:
	call ContestHall_EventScript_ReadyContestMusic
	setvar VAR_TEMP_0, 1
	call ContestHall_EventScript_AddRandomAudienceMembers
	end

VerdanturfTown_ContestStage_OnFrame:
	map_script_2 VAR_CONTEST_HALL_STATE, 1, VerdanturfTown_ContestStage_EventScript_Contest
	.2byte 0

VerdanturfTown_ContestStage_OnWarp:
	map_script_2 VAR_CONTEST_HALL_STATE, 1, VerdanturfTown_ContestStage_EventScript_SetContestObjects
	.2byte 0

VerdanturfTown_ContestStage_EventScript_Contest::
	call ContestHall_EventScript_DoContest
	@ Record the participation (and a win) for the Cosplay Pikachu claims that
	@ the lobby stylist hands out: first entry = one claim, each win = one more.
	incrementgamestat GAME_STAT_COSPLAY_PARTICIPATED
	special GetContestWinnerId
	goto_if_ne VAR_0x8005, 3, VerdanturfTown_ContestStage_EventScript_NoCosplayWinRecord
	incrementgamestat GAME_STAT_COSPLAY_BEGINNER_WINS
VerdanturfTown_ContestStage_EventScript_NoCosplayWinRecord::
	@ If the first Cosplay Pikachu claim just became available, arm the
	@ one-time lobby event where the stylist walks up to the player.
	specialvar VAR_RESULT, Special_CosplayFirstClaimPending
	goto_if_ne VAR_RESULT, TRUE, VerdanturfTown_ContestStage_EventScript_NoCosplayIntro
	setflag FLAG_COSPLAY_INTRO_PENDING
	setvar VAR_COSPLAY_INTRO_STATE, 1
VerdanturfTown_ContestStage_EventScript_NoCosplayIntro::
	special ClearLinkContestFlags
	clearflag FLAG_CONTEST_BEGINNER_ACTIVE
	clearflag FLAG_CONTEST_SMALL_STAGE_ACTIVE
	warp MAP_VERDANTURF_TOWN_CONTEST_LOBBY, 5, 4
	waitstate
	end

VerdanturfTown_ContestStage_EventScript_SetContestObjects::
	special LoadLinkContestPlayerPalettes
	hideobjectat LOCALID_PLAYER, MAP_VERDANTURF_TOWN_CONTEST_STAGE
	call ContestHall_EventScript_CreateAudience
	end
