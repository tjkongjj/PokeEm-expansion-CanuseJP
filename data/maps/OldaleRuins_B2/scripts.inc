OldaleRuins_B2_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OldaleRuins_B2_OnTransition
	.byte 0

OldaleRuins_B2_OnTransition:
	setflag FLAG_LANDMARK_ALTERING_CAVE
	end
