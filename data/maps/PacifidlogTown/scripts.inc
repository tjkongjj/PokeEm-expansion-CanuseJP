PacifidlogTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PacifidlogTown_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, PacifidlogTown_OnResume
	.byte 0

PacifidlogTown_OnTransition:
	setflag FLAG_VISITED_PACIFIDLOG_TOWN
	end

PacifidlogTown_OnResume:
	setstepcallback STEP_CB_PACIFIDLOG_BRIDGE
	end

PacifidlogTown_EventScript_NinjaBoy::
	msgbox PacifidlogTown_Text_NeatHousesOnWater, MSGBOX_NPC
	end

PacifidlogTown_EventScript_Girl::
	msgbox PacifidlogTown_Text_FastRunningCurrent, MSGBOX_NPC
	end

PacifidlogTown_EventScript_Fisherman::
	msgbox PacifidlogTown_Text_SkyPillarTooScary, MSGBOX_NPC
	end

PacifidlogTown_EventScript_TownSign::
	msgbox PacifidlogTown_Text_TownSign, MSGBOX_SIGN
	end

PacifidlogTown_Text_FastRunningCurrent:
	.string "キナギから カイナへは\n潮の 流れが とても はげしいの\pうかつに なみのり すると\n思わぬ 方向に 流されちゃう$"

PacifidlogTown_Text_NeatHousesOnWater:
	.string "ね! ね! すごいでしょ!\n水の 上に おうちが 建ってるの!\pぼく ここで 生まれたんだよ!$"

PacifidlogTown_Text_SkyPillarTooScary:
	.string "そらのはしら?\p……ああ この先に 立っている\n高ーーい 塔の ことだね\pあんな 高い ところ\nおっかなくて 登れないなー\p僕は やっぱり キナギでの\n水面 スレスレな 生活が\l肌に 合うんだよねえー$"

PacifidlogTown_Text_TownSign:
	.string "ここは キナギ タウン\n朝日が 水辺を 照らす 町$"

