OldaleRuins_B1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OldaleRuins_B1_OnTransition
	.byte 0

OldaleRuins_B1_OnTransition:
	setflag FLAG_LANDMARK_ALTERING_CAVE
	end
