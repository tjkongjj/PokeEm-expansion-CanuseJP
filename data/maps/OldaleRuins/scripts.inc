OldaleRuins_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OldaleRuins_OnTransition
	.byte 0

OldaleRuins_OnTransition:
	setflag FLAG_LANDMARK_ALTERING_CAVE
	end
