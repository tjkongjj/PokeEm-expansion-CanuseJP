VerdanturfTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VerdanturfTown_OnTransition
	.byte 0

VerdanturfTown_OnTransition:
	setflag FLAG_VISITED_VERDANTURF_TOWN
	setvar VAR_CONTEST_HALL_STATE, 0
	end

VerdanturfTown_EventScript_Twin::
	lock
	faceplayer
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, VerdanturfTown_EventScript_TwinTunnelOpen
	msgbox VerdanturfTown_Text_ManTryingToDigTunnel, MSGBOX_DEFAULT
	applymovement LOCALID_VERDANTURF_TWIN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

VerdanturfTown_EventScript_TwinTunnelOpen::
	msgbox VerdanturfTown_Text_ManDugTunnelForLove, MSGBOX_DEFAULT
	applymovement LOCALID_VERDANTURF_TWIN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

VerdanturfTown_EventScript_Man::
	msgbox VerdanturfTown_Text_AirCleanHere, MSGBOX_NPC
	end

VerdanturfTown_EventScript_Camper::
	msgbox VerdanturfTown_Text_MakeBattleTentDebut, MSGBOX_NPC
	end

VerdanturfTown_EventScript_Boy::
	lock
	faceplayer
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, VerdanturfTown_EventScript_BoyTunnelOpen
	msgbox VerdanturfTown_Text_GuyTryingToBustThroughCave, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_BoyTunnelOpen::
	msgbox VerdanturfTown_Text_EasyToGetToRustboroNow, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_TownSign::
	msgbox VerdanturfTown_Text_TownSign, MSGBOX_SIGN
	end

VerdanturfTown_EventScript_WandasHouseSign::
	msgbox VerdanturfTown_Text_WandasHouse, MSGBOX_SIGN
	end

VerdanturfTown_EventScript_BattleTentSign::
	msgbox VerdanturfTown_Text_BattleTentSign, MSGBOX_SIGN
	end

VerdanturfTown_EventScript_ContestHallSign::
	msgbox VerdanturfTown_Text_ContestHallSign, MSGBOX_SIGN
	end

VerdanturfTown_EventScript_RusturfTunnelSign::
	msgbox VerdanturfTown_Text_RusturfTunnelSign, MSGBOX_SIGN
	end

VerdanturfTown_Text_ManTryingToDigTunnel:
	.string "わたしの パパが 言ってたの\pこの トンネルって おーきな 音に\n反応して さわぎだす おくびょうな\lポケモンが いっぱい なんだって!\pだから 開発 工事 やめたんだけど\n男の 人が 一人で\lトンネルを ほろうと してるんだって!$"

VerdanturfTown_Text_ManDugTunnelForLove:
	.string "愛する 人の ために\n洞窟を ほっていた 人が いるの!\pなんだか すごーい!$"

VerdanturfTown_Text_AirCleanHere:
	.string "風向きの 関係で この町 には\n火山灰が 飛んでくることは ない!\p空気の 美味しい この町で 暮らせば\n体が 丈夫でない 人でも\lきっと 元気に なれる はずさ!$"

VerdanturfTown_Text_MakeBattleTentDebut:
	.string "ぼくと ぼくの ポケモン\n最近 すごく 調子が よくてね\pバトルテント デビュー させたくて\nこの 町に 来たんだ!$"

VerdanturfTown_Text_GuyTryingToBustThroughCave:
	.string "フレンドリィ ショップの となりに\n洞窟が あるだろ?\p中を ふさいでいる 岩を こわし\n通れるように しようと 頑張っている\lやつが いるらしいんだ!\p通れるように なると いいのに……\nカナズミにも 行きやすく なるから!$"

VerdanturfTown_Text_EasyToGetToRustboroNow:
	.string "フレンドリィ ショップの となりの\n洞窟が 通れるように なっただろ!\pカナズミまで デボンの 新製品を\n買いに 行きやすくなって うれしいよ!$"

VerdanturfTown_Text_TownSign:
	.string "ここは シダケ タウン\n草の 匂いの 風吹く 高原$"

VerdanturfTown_Text_WandasHouse:
	.string "「ミチルの 家」$"

VerdanturfTown_Text_BattleTentSign:
	.string "バトルテント シダケタウン 会場\n見守れ! ポケモンバトル$"

VerdanturfTown_Text_ContestHallSign:
	.string "ポケモンコンテスト シダケタウン 会場\nビギナーランク 開催中!$"

VerdanturfTown_Text_RusturfTunnelSign:
	.string "カナズミと シダケを 結ぶ\n「カナシダ トンネル」\p開通 工事は 中止に なりました$"

