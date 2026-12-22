RustboroCity_DevonCorp_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_DevonCorp_2F_OnTransition
	.byte 0

RustboroCity_DevonCorp_2F_OnTransition:
	call_if_eq VAR_FOSSIL_RESURRECTION_STATE, 1, RustboroCity_DevonCorp_2F_EventScript_SetFossilReady
	end

RustboroCity_DevonCorp_2F_EventScript_SetFossilReady::
	setvar VAR_FOSSIL_RESURRECTION_STATE, 2
	return

RustboroCity_DevonCorp_2F_EventScript_TalkToPokemonScientist::
	lock
	faceplayer
	call_if_eq VAR_FOSSIL_RESURRECTION_STATE, 1, RustboroCity_DevonCorp_2F_EventScript_SetFossilReady
	goto_if_unset FLAG_PIDGEOTITE_VENIPEDE_FOUND, RustboroCity_DevonCorp_2F_EventScript_TalkToPokemonScientistNormal
	goto_if_set FLAG_RECEIVED_PIDGEOTITE, RustboroCity_DevonCorp_2F_EventScript_TalkToPokemonScientistNormal
	msgbox RustboroCity_DevonCorp_2F_Text_ReceiveVenipede, MSGBOX_DEFAULT
	giveitem ITEM_PIDGEOTITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_PIDGEOTITE
	msgbox RustboroCity_DevonCorp_2F_Text_GavePidgeotite, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_TalkToPokemonScientistNormal::
	msgbox RustboroCity_DevonCorp_2F_Text_DeviceForTalkingToPokemon, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_BallScientist::
	lock
	faceplayer
	call_if_eq VAR_FOSSIL_RESURRECTION_STATE, 1, RustboroCity_DevonCorp_2F_EventScript_SetFossilReady
	goto_if_set FLAG_MET_DEVON_EMPLOYEE, RustboroCity_DevonCorp_2F_EventScript_DevelopedBalls
	msgbox RustboroCity_DevonCorp_2F_Text_DevelopingNewBalls, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_DevelopedBalls::
	msgbox RustboroCity_DevonCorp_2F_Text_WeFinallyMadeNewBalls, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_PokenavScientist::
	lock
	faceplayer
	call_if_eq VAR_FOSSIL_RESURRECTION_STATE, 1, RustboroCity_DevonCorp_2F_EventScript_SetFossilReady
	goto_if_set FLAG_RECEIVED_POKENAV, RustboroCity_DevonCorp_2F_EventScript_HasPokenav
	msgbox RustboroCity_DevonCorp_2F_Text_IMadePokenav, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_HasPokenav::
	msgbox RustboroCity_DevonCorp_2F_Text_WowThatsAPokenav, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_PokemonDreamsScientist::
	lock
	faceplayer
	call_if_eq VAR_FOSSIL_RESURRECTION_STATE, 1, RustboroCity_DevonCorp_2F_EventScript_SetFossilReady
	msgbox RustboroCity_DevonCorp_2F_Text_DeviceToVisualizePokemonDreams, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_FossilScientist::
	lock
	faceplayer
	goto_if_eq VAR_FOSSIL_RESURRECTION_STATE, 2, RustboroCity_DevonCorp_2F_EventScript_FossilMonReady
	goto_if_eq VAR_FOSSIL_RESURRECTION_STATE, 1, RustboroCity_DevonCorp_2F_EventScript_StillRegenerating
	msgbox RustboroCity_DevonCorp_2F_Text_DevelopDeviceToResurrectFossils, MSGBOX_DEFAULT
	setvar VAR_TEMP_2, 0
	goto RustboroCity_DevonCorp_2F_EventScript_ScanHelixFossil
	end

RustboroCity_DevonCorp_2F_EventScript_NoticeFossilOnce::
	call_if_eq VAR_TEMP_2, 0, RustboroCity_DevonCorp_2F_EventScript_DoNoticeFossil
	return

RustboroCity_DevonCorp_2F_EventScript_DoNoticeFossil::
	setvar VAR_TEMP_2, 1
	closemessage
	playse SE_PIN
	applymovement LOCALID_FOSSIL_SCIENTIST, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_FOSSIL_SCIENTIST, Common_Movement_Delay48
	waitmovement 0
	return

@ Candidates are offered one at a time, in National Dex order of the revived species

RustboroCity_DevonCorp_2F_EventScript_ScanHelixFossil::
	checkitem ITEM_HELIX_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanDomeFossil
	call RustboroCity_DevonCorp_2F_EventScript_NoticeFossilOnce
	bufferitemname STR_VAR_1, ITEM_HELIX_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_WantToBringThisFossilBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_DevonCorp_2F_EventScript_GiveHelixFossil
	goto RustboroCity_DevonCorp_2F_EventScript_ScanDomeFossil
	end

RustboroCity_DevonCorp_2F_EventScript_ScanDomeFossil::
	checkitem ITEM_DOME_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanOldAmberFossil
	call RustboroCity_DevonCorp_2F_EventScript_NoticeFossilOnce
	bufferitemname STR_VAR_1, ITEM_DOME_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_WantToBringThisFossilBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_DevonCorp_2F_EventScript_GiveDomeFossil
	goto RustboroCity_DevonCorp_2F_EventScript_ScanOldAmberFossil
	end

RustboroCity_DevonCorp_2F_EventScript_ScanOldAmberFossil::
	checkitem ITEM_OLD_AMBER
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanRootFossil
	call RustboroCity_DevonCorp_2F_EventScript_NoticeFossilOnce
	bufferitemname STR_VAR_1, ITEM_OLD_AMBER
	msgbox RustboroCity_DevonCorp_2F_Text_WantToBringThisFossilBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_DevonCorp_2F_EventScript_GiveOldAmberFossil
	goto RustboroCity_DevonCorp_2F_EventScript_ScanRootFossil
	end

RustboroCity_DevonCorp_2F_EventScript_ScanRootFossil::
	checkitem ITEM_ROOT_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanClawFossil
	call RustboroCity_DevonCorp_2F_EventScript_NoticeFossilOnce
	bufferitemname STR_VAR_1, ITEM_ROOT_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_WantToBringThisFossilBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_DevonCorp_2F_EventScript_GiveRootFossil
	goto RustboroCity_DevonCorp_2F_EventScript_ScanClawFossil
	end

RustboroCity_DevonCorp_2F_EventScript_ScanClawFossil::
	checkitem ITEM_CLAW_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanSkullFossil
	call RustboroCity_DevonCorp_2F_EventScript_NoticeFossilOnce
	bufferitemname STR_VAR_1, ITEM_CLAW_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_WantToBringThisFossilBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_DevonCorp_2F_EventScript_GiveClawFossil
	goto RustboroCity_DevonCorp_2F_EventScript_ScanSkullFossil
	end

RustboroCity_DevonCorp_2F_EventScript_ScanSkullFossil::
	checkitem ITEM_SKULL_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanArmorFossil
	call RustboroCity_DevonCorp_2F_EventScript_NoticeFossilOnce
	bufferitemname STR_VAR_1, ITEM_SKULL_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_WantToBringThisFossilBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_DevonCorp_2F_EventScript_GiveSkullFossil
	goto RustboroCity_DevonCorp_2F_EventScript_ScanArmorFossil
	end

RustboroCity_DevonCorp_2F_EventScript_ScanArmorFossil::
	checkitem ITEM_ARMOR_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanCoverFossil
	call RustboroCity_DevonCorp_2F_EventScript_NoticeFossilOnce
	bufferitemname STR_VAR_1, ITEM_ARMOR_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_WantToBringThisFossilBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_DevonCorp_2F_EventScript_GiveArmorFossil
	goto RustboroCity_DevonCorp_2F_EventScript_ScanCoverFossil
	end

RustboroCity_DevonCorp_2F_EventScript_ScanCoverFossil::
	checkitem ITEM_COVER_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanPlumeFossil
	call RustboroCity_DevonCorp_2F_EventScript_NoticeFossilOnce
	bufferitemname STR_VAR_1, ITEM_COVER_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_WantToBringThisFossilBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_DevonCorp_2F_EventScript_GiveCoverFossil
	goto RustboroCity_DevonCorp_2F_EventScript_ScanPlumeFossil
	end

RustboroCity_DevonCorp_2F_EventScript_ScanPlumeFossil::
	checkitem ITEM_PLUME_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanJawFossil
	call RustboroCity_DevonCorp_2F_EventScript_NoticeFossilOnce
	bufferitemname STR_VAR_1, ITEM_PLUME_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_WantToBringThisFossilBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_DevonCorp_2F_EventScript_GivePlumeFossil
	goto RustboroCity_DevonCorp_2F_EventScript_ScanJawFossil
	end

RustboroCity_DevonCorp_2F_EventScript_ScanJawFossil::
	checkitem ITEM_JAW_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanSailFossil
	call RustboroCity_DevonCorp_2F_EventScript_NoticeFossilOnce
	bufferitemname STR_VAR_1, ITEM_JAW_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_WantToBringThisFossilBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_DevonCorp_2F_EventScript_GiveJawFossil
	goto RustboroCity_DevonCorp_2F_EventScript_ScanSailFossil
	end

RustboroCity_DevonCorp_2F_EventScript_ScanSailFossil::
	checkitem ITEM_SAIL_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanDracozoltPair
	call RustboroCity_DevonCorp_2F_EventScript_NoticeFossilOnce
	bufferitemname STR_VAR_1, ITEM_SAIL_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_WantToBringThisFossilBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_DevonCorp_2F_EventScript_GiveSailFossil
	goto RustboroCity_DevonCorp_2F_EventScript_ScanDracozoltPair
	end

RustboroCity_DevonCorp_2F_EventScript_ScanDracozoltPair::
	checkitem ITEM_FOSSILIZED_BIRD
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanArctozoltPair
	checkitem ITEM_FOSSILIZED_DRAKE
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanArctozoltPair
	call RustboroCity_DevonCorp_2F_EventScript_NoticeFossilOnce
	bufferitemname STR_VAR_1, ITEM_FOSSILIZED_BIRD
	bufferitemname STR_VAR_2, ITEM_FOSSILIZED_DRAKE
	bufferspeciesname STR_VAR_3, SPECIES_DRACOZOLT
	msgbox RustboroCity_DevonCorp_2F_Text_WantToCombineFossils, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_DevonCorp_2F_EventScript_GiveDracozolt
	goto RustboroCity_DevonCorp_2F_EventScript_ScanArctozoltPair
	end

RustboroCity_DevonCorp_2F_EventScript_ScanArctozoltPair::
	checkitem ITEM_FOSSILIZED_BIRD
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanDracovishPair
	checkitem ITEM_FOSSILIZED_DINO
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanDracovishPair
	call RustboroCity_DevonCorp_2F_EventScript_NoticeFossilOnce
	bufferitemname STR_VAR_1, ITEM_FOSSILIZED_BIRD
	bufferitemname STR_VAR_2, ITEM_FOSSILIZED_DINO
	bufferspeciesname STR_VAR_3, SPECIES_ARCTOZOLT
	msgbox RustboroCity_DevonCorp_2F_Text_WantToCombineFossils, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_DevonCorp_2F_EventScript_GiveArctozolt
	goto RustboroCity_DevonCorp_2F_EventScript_ScanDracovishPair
	end

RustboroCity_DevonCorp_2F_EventScript_ScanDracovishPair::
	checkitem ITEM_FOSSILIZED_FISH
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanArctovishPair
	checkitem ITEM_FOSSILIZED_DRAKE
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanArctovishPair
	call RustboroCity_DevonCorp_2F_EventScript_NoticeFossilOnce
	bufferitemname STR_VAR_1, ITEM_FOSSILIZED_FISH
	bufferitemname STR_VAR_2, ITEM_FOSSILIZED_DRAKE
	bufferspeciesname STR_VAR_3, SPECIES_DRACOVISH
	msgbox RustboroCity_DevonCorp_2F_Text_WantToCombineFossils, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_DevonCorp_2F_EventScript_GiveDracovish
	goto RustboroCity_DevonCorp_2F_EventScript_ScanArctovishPair
	end

RustboroCity_DevonCorp_2F_EventScript_ScanArctovishPair::
	checkitem ITEM_FOSSILIZED_FISH
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanFossilEnd
	checkitem ITEM_FOSSILIZED_DINO
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_ScanFossilEnd
	call RustboroCity_DevonCorp_2F_EventScript_NoticeFossilOnce
	bufferitemname STR_VAR_1, ITEM_FOSSILIZED_FISH
	bufferitemname STR_VAR_2, ITEM_FOSSILIZED_DINO
	bufferspeciesname STR_VAR_3, SPECIES_ARCTOVISH
	msgbox RustboroCity_DevonCorp_2F_Text_WantToCombineFossils, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_DevonCorp_2F_EventScript_GiveArctovish
	goto RustboroCity_DevonCorp_2F_EventScript_ScanFossilEnd
	end

RustboroCity_DevonCorp_2F_EventScript_ScanFossilEnd::
	goto_if_eq VAR_TEMP_2, 1, RustboroCity_DevonCorp_2F_EventScript_DeclineGiveFossil
	release
	end

RustboroCity_DevonCorp_2F_EventScript_GiveHelixFossil::
	bufferitemname STR_VAR_1, ITEM_HELIX_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilToResearcher, MSGBOX_DEFAULT
	removeitem ITEM_HELIX_FOSSIL
	setvar VAR_FOSSIL_RESURRECTION_STATE, 1
	setvar VAR_WHICH_FOSSIL_REVIVED, 7
	release
	end

RustboroCity_DevonCorp_2F_EventScript_GiveDomeFossil::
	bufferitemname STR_VAR_1, ITEM_DOME_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilToResearcher, MSGBOX_DEFAULT
	removeitem ITEM_DOME_FOSSIL
	setvar VAR_FOSSIL_RESURRECTION_STATE, 1
	setvar VAR_WHICH_FOSSIL_REVIVED, 8
	release
	end

RustboroCity_DevonCorp_2F_EventScript_GiveOldAmberFossil::
	bufferitemname STR_VAR_1, ITEM_OLD_AMBER
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilToResearcher, MSGBOX_DEFAULT
	removeitem ITEM_OLD_AMBER
	setvar VAR_FOSSIL_RESURRECTION_STATE, 1
	setvar VAR_WHICH_FOSSIL_REVIVED, 9
	release
	end

RustboroCity_DevonCorp_2F_EventScript_GiveRootFossil::
	bufferitemname STR_VAR_1, ITEM_ROOT_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilToResearcher, MSGBOX_DEFAULT
	removeitem ITEM_ROOT_FOSSIL
	setvar VAR_FOSSIL_RESURRECTION_STATE, 1
	setvar VAR_WHICH_FOSSIL_REVIVED, 1
	release
	end

RustboroCity_DevonCorp_2F_EventScript_GiveClawFossil::
	bufferitemname STR_VAR_1, ITEM_CLAW_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilToResearcher, MSGBOX_DEFAULT
	removeitem ITEM_CLAW_FOSSIL
	setvar VAR_FOSSIL_RESURRECTION_STATE, 1
	setvar VAR_WHICH_FOSSIL_REVIVED, 2
	release
	end

RustboroCity_DevonCorp_2F_EventScript_GiveSkullFossil::
	bufferitemname STR_VAR_1, ITEM_SKULL_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilToResearcher, MSGBOX_DEFAULT
	removeitem ITEM_SKULL_FOSSIL
	setvar VAR_FOSSIL_RESURRECTION_STATE, 1
	setvar VAR_WHICH_FOSSIL_REVIVED, 11
	release
	end

RustboroCity_DevonCorp_2F_EventScript_GiveArmorFossil::
	bufferitemname STR_VAR_1, ITEM_ARMOR_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilToResearcher, MSGBOX_DEFAULT
	removeitem ITEM_ARMOR_FOSSIL
	setvar VAR_FOSSIL_RESURRECTION_STATE, 1
	setvar VAR_WHICH_FOSSIL_REVIVED, 10
	release
	end

RustboroCity_DevonCorp_2F_EventScript_GiveCoverFossil::
	bufferitemname STR_VAR_1, ITEM_COVER_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilToResearcher, MSGBOX_DEFAULT
	removeitem ITEM_COVER_FOSSIL
	setvar VAR_FOSSIL_RESURRECTION_STATE, 1
	setvar VAR_WHICH_FOSSIL_REVIVED, 12
	release
	end

RustboroCity_DevonCorp_2F_EventScript_GivePlumeFossil::
	bufferitemname STR_VAR_1, ITEM_PLUME_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilToResearcher, MSGBOX_DEFAULT
	removeitem ITEM_PLUME_FOSSIL
	setvar VAR_FOSSIL_RESURRECTION_STATE, 1
	setvar VAR_WHICH_FOSSIL_REVIVED, 13
	release
	end

RustboroCity_DevonCorp_2F_EventScript_GiveJawFossil::
	bufferitemname STR_VAR_1, ITEM_JAW_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilToResearcher, MSGBOX_DEFAULT
	removeitem ITEM_JAW_FOSSIL
	setvar VAR_FOSSIL_RESURRECTION_STATE, 1
	setvar VAR_WHICH_FOSSIL_REVIVED, 14
	release
	end

RustboroCity_DevonCorp_2F_EventScript_GiveSailFossil::
	bufferitemname STR_VAR_1, ITEM_SAIL_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilToResearcher, MSGBOX_DEFAULT
	removeitem ITEM_SAIL_FOSSIL
	setvar VAR_FOSSIL_RESURRECTION_STATE, 1
	setvar VAR_WHICH_FOSSIL_REVIVED, 15
	release
	end

RustboroCity_DevonCorp_2F_EventScript_GiveDracozolt::
	bufferitemname STR_VAR_1, ITEM_FOSSILIZED_BIRD
	bufferitemname STR_VAR_2, ITEM_FOSSILIZED_DRAKE
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilsToResearcher, MSGBOX_DEFAULT
	removeitem ITEM_FOSSILIZED_BIRD
	removeitem ITEM_FOSSILIZED_DRAKE
	setvar VAR_FOSSIL_RESURRECTION_STATE, 1
	setvar VAR_WHICH_FOSSIL_REVIVED, 3
	release
	end

RustboroCity_DevonCorp_2F_EventScript_GiveArctozolt::
	bufferitemname STR_VAR_1, ITEM_FOSSILIZED_BIRD
	bufferitemname STR_VAR_2, ITEM_FOSSILIZED_DINO
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilsToResearcher, MSGBOX_DEFAULT
	removeitem ITEM_FOSSILIZED_BIRD
	removeitem ITEM_FOSSILIZED_DINO
	setvar VAR_FOSSIL_RESURRECTION_STATE, 1
	setvar VAR_WHICH_FOSSIL_REVIVED, 4
	release
	end

RustboroCity_DevonCorp_2F_EventScript_GiveDracovish::
	bufferitemname STR_VAR_1, ITEM_FOSSILIZED_FISH
	bufferitemname STR_VAR_2, ITEM_FOSSILIZED_DRAKE
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilsToResearcher, MSGBOX_DEFAULT
	removeitem ITEM_FOSSILIZED_FISH
	removeitem ITEM_FOSSILIZED_DRAKE
	setvar VAR_FOSSIL_RESURRECTION_STATE, 1
	setvar VAR_WHICH_FOSSIL_REVIVED, 5
	release
	end

RustboroCity_DevonCorp_2F_EventScript_GiveArctovish::
	bufferitemname STR_VAR_1, ITEM_FOSSILIZED_FISH
	bufferitemname STR_VAR_2, ITEM_FOSSILIZED_DINO
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilsToResearcher, MSGBOX_DEFAULT
	removeitem ITEM_FOSSILIZED_FISH
	removeitem ITEM_FOSSILIZED_DINO
	setvar VAR_FOSSIL_RESURRECTION_STATE, 1
	setvar VAR_WHICH_FOSSIL_REVIVED, 6
	release
	end

RustboroCity_DevonCorp_2F_EventScript_DeclineGiveFossil::
	msgbox RustboroCity_DevonCorp_2F_Text_OhIsThatSo, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_StillRegenerating::
	msgbox RustboroCity_DevonCorp_2F_Text_FossilRegeneratorTakesTime, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_FossilMonReady::
	goto_if_eq VAR_WHICH_FOSSIL_REVIVED, 1, RustboroCity_DevonCorp_2F_EventScript_LileepReady
	goto_if_eq VAR_WHICH_FOSSIL_REVIVED, 2, RustboroCity_DevonCorp_2F_EventScript_AnorithReady
	goto_if_eq VAR_WHICH_FOSSIL_REVIVED, 3, RustboroCity_DevonCorp_2F_EventScript_DracozoltReady
	goto_if_eq VAR_WHICH_FOSSIL_REVIVED, 4, RustboroCity_DevonCorp_2F_EventScript_ArctozoltReady
	goto_if_eq VAR_WHICH_FOSSIL_REVIVED, 5, RustboroCity_DevonCorp_2F_EventScript_DracovishReady
	goto_if_eq VAR_WHICH_FOSSIL_REVIVED, 6, RustboroCity_DevonCorp_2F_EventScript_ArctovishReady
	goto_if_eq VAR_WHICH_FOSSIL_REVIVED, 7, RustboroCity_DevonCorp_2F_EventScript_OmanyteReady
	goto_if_eq VAR_WHICH_FOSSIL_REVIVED, 8, RustboroCity_DevonCorp_2F_EventScript_KabutoReady
	goto_if_eq VAR_WHICH_FOSSIL_REVIVED, 9, RustboroCity_DevonCorp_2F_EventScript_AerodactylReady
	goto_if_eq VAR_WHICH_FOSSIL_REVIVED, 11, RustboroCity_DevonCorp_2F_EventScript_CranidosReady
	goto_if_eq VAR_WHICH_FOSSIL_REVIVED, 10, RustboroCity_DevonCorp_2F_EventScript_ShieldonReady
	goto_if_eq VAR_WHICH_FOSSIL_REVIVED, 12, RustboroCity_DevonCorp_2F_EventScript_TirtougaReady
	goto_if_eq VAR_WHICH_FOSSIL_REVIVED, 13, RustboroCity_DevonCorp_2F_EventScript_ArchenReady
	goto_if_eq VAR_WHICH_FOSSIL_REVIVED, 14, RustboroCity_DevonCorp_2F_EventScript_TyruntReady
	goto_if_eq VAR_WHICH_FOSSIL_REVIVED, 15, RustboroCity_DevonCorp_2F_EventScript_AmauraReady
	end

RustboroCity_DevonCorp_2F_EventScript_LileepReady::
	bufferspeciesname STR_VAR_2, SPECIES_LILEEP
	msgbox RustboroCity_DevonCorp_2F_Text_FossilizedMonBroughtBackToLife, MSGBOX_DEFAULT
	goto RustboroCity_DevonCorp_2F_EventScript_ReceiveLileep
	end

RustboroCity_DevonCorp_2F_EventScript_AnorithReady::
	bufferspeciesname STR_VAR_2, SPECIES_ANORITH
	msgbox RustboroCity_DevonCorp_2F_Text_FossilizedMonBroughtBackToLife, MSGBOX_DEFAULT
	goto RustboroCity_DevonCorp_2F_EventScript_ReceiveAnorith
	end

RustboroCity_DevonCorp_2F_EventScript_ReceiveLileep::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_LILEEP
	givemon SPECIES_LILEEP, 20
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, RustboroCity_DevonCorp_2F_EventScript_ReceiveLileepParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, RustboroCity_DevonCorp_2F_EventScript_ReceiveLileepPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

RustboroCity_DevonCorp_2F_EventScript_ReceiveLileepParty::
	call RustboroCity_DevonCorp_2F_EventScript_ReceivedLileepFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_DevonCorp_2F_EventScript_FinishReceivingLileep
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto RustboroCity_DevonCorp_2F_EventScript_FinishReceivingLileep
	end

RustboroCity_DevonCorp_2F_EventScript_ReceiveLileepPC::
	call RustboroCity_DevonCorp_2F_EventScript_ReceivedLileepFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_DevonCorp_2F_EventScript_TransferLileepToPC
	call Common_EventScript_NameReceivedBoxMon
	goto RustboroCity_DevonCorp_2F_EventScript_TransferLileepToPC
	end

RustboroCity_DevonCorp_2F_EventScript_TransferLileepToPC::
	call Common_EventScript_TransferredToPC
	goto RustboroCity_DevonCorp_2F_EventScript_FinishReceivingLileep
	end

RustboroCity_DevonCorp_2F_EventScript_ReceivedLileepFanfare::
	bufferspeciesname STR_VAR_2, SPECIES_LILEEP
	playfanfare MUS_OBTAIN_ITEM
	message RustboroCity_DevonCorp_2F_Text_ReceivedMonFromResearcher
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_LILEEP
	return

RustboroCity_DevonCorp_2F_EventScript_FinishReceivingLileep::
	setvar VAR_FOSSIL_RESURRECTION_STATE, 0
	setflag FLAG_RECEIVED_REVIVED_FOSSIL_MON
	release
	end

RustboroCity_DevonCorp_2F_EventScript_ReceiveAnorith::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_ANORITH
	givemon SPECIES_ANORITH, 20
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, RustboroCity_DevonCorp_2F_EventScript_ReceiveAnorithParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, RustboroCity_DevonCorp_2F_EventScript_ReceiveAnorithPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

RustboroCity_DevonCorp_2F_EventScript_ReceiveAnorithParty::
	call RustboroCity_DevonCorp_2F_EventScript_ReceivedAnorithFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_DevonCorp_2F_EventScript_FinishReceivingAnorith
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto RustboroCity_DevonCorp_2F_EventScript_FinishReceivingAnorith
	end

RustboroCity_DevonCorp_2F_EventScript_ReceiveAnorithPC::
	call RustboroCity_DevonCorp_2F_EventScript_ReceivedAnorithFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_DevonCorp_2F_EventScript_TransferAnorithToPC
	call Common_EventScript_NameReceivedBoxMon
	goto RustboroCity_DevonCorp_2F_EventScript_TransferAnorithToPC
	end

RustboroCity_DevonCorp_2F_EventScript_TransferAnorithToPC::
	call Common_EventScript_TransferredToPC
	goto RustboroCity_DevonCorp_2F_EventScript_FinishReceivingAnorith
	end

RustboroCity_DevonCorp_2F_EventScript_ReceivedAnorithFanfare::
	bufferspeciesname STR_VAR_2, SPECIES_ANORITH
	playfanfare MUS_OBTAIN_ITEM
	message RustboroCity_DevonCorp_2F_Text_ReceivedMonFromResearcher
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_ANORITH
	return

RustboroCity_DevonCorp_2F_EventScript_FinishReceivingAnorith::
	setvar VAR_FOSSIL_RESURRECTION_STATE, 0
	setflag FLAG_RECEIVED_REVIVED_FOSSIL_MON
	release
	end

RustboroCity_DevonCorp_2F_EventScript_DracozoltReady::
	setvar VAR_TEMP_1, SPECIES_DRACOZOLT
	goto RustboroCity_DevonCorp_2F_EventScript_SharedFossilReady
	end

RustboroCity_DevonCorp_2F_EventScript_ArctozoltReady::
	setvar VAR_TEMP_1, SPECIES_ARCTOZOLT
	goto RustboroCity_DevonCorp_2F_EventScript_SharedFossilReady
	end

RustboroCity_DevonCorp_2F_EventScript_DracovishReady::
	setvar VAR_TEMP_1, SPECIES_DRACOVISH
	goto RustboroCity_DevonCorp_2F_EventScript_SharedFossilReady
	end

RustboroCity_DevonCorp_2F_EventScript_ArctovishReady::
	setvar VAR_TEMP_1, SPECIES_ARCTOVISH
	goto RustboroCity_DevonCorp_2F_EventScript_SharedFossilReady
	end

RustboroCity_DevonCorp_2F_EventScript_OmanyteReady::
	setvar VAR_TEMP_1, SPECIES_OMANYTE
	goto RustboroCity_DevonCorp_2F_EventScript_SharedFossilReady
	end

RustboroCity_DevonCorp_2F_EventScript_KabutoReady::
	setvar VAR_TEMP_1, SPECIES_KABUTO
	goto RustboroCity_DevonCorp_2F_EventScript_SharedFossilReady
	end

RustboroCity_DevonCorp_2F_EventScript_AerodactylReady::
	setvar VAR_TEMP_1, SPECIES_AERODACTYL
	goto RustboroCity_DevonCorp_2F_EventScript_SharedFossilReady
	end

RustboroCity_DevonCorp_2F_EventScript_CranidosReady::
	setvar VAR_TEMP_1, SPECIES_CRANIDOS
	goto RustboroCity_DevonCorp_2F_EventScript_SharedFossilReady
	end

RustboroCity_DevonCorp_2F_EventScript_ShieldonReady::
	setvar VAR_TEMP_1, SPECIES_SHIELDON
	goto RustboroCity_DevonCorp_2F_EventScript_SharedFossilReady
	end

RustboroCity_DevonCorp_2F_EventScript_TirtougaReady::
	setvar VAR_TEMP_1, SPECIES_TIRTOUGA
	goto RustboroCity_DevonCorp_2F_EventScript_SharedFossilReady
	end

RustboroCity_DevonCorp_2F_EventScript_ArchenReady::
	setvar VAR_TEMP_1, SPECIES_ARCHEN
	goto RustboroCity_DevonCorp_2F_EventScript_SharedFossilReady
	end

RustboroCity_DevonCorp_2F_EventScript_TyruntReady::
	setvar VAR_TEMP_1, SPECIES_TYRUNT
	goto RustboroCity_DevonCorp_2F_EventScript_SharedFossilReady
	end

RustboroCity_DevonCorp_2F_EventScript_AmauraReady::
	setvar VAR_TEMP_1, SPECIES_AMAURA
	goto RustboroCity_DevonCorp_2F_EventScript_SharedFossilReady
	end

RustboroCity_DevonCorp_2F_EventScript_SharedFossilReady::
	bufferspeciesname STR_VAR_2, VAR_TEMP_1
	msgbox RustboroCity_DevonCorp_2F_Text_FossilizedMonBroughtBackToLife, MSGBOX_DEFAULT
	goto RustboroCity_DevonCorp_2F_EventScript_ReceiveSharedFossil
	end

RustboroCity_DevonCorp_2F_EventScript_ReceiveSharedFossil::
	copyvar VAR_TEMP_TRANSFERRED_SPECIES, VAR_TEMP_1
	givemon VAR_TEMP_1, 20
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, RustboroCity_DevonCorp_2F_EventScript_ReceiveSharedFossilParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, RustboroCity_DevonCorp_2F_EventScript_ReceiveSharedFossilPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

RustboroCity_DevonCorp_2F_EventScript_ReceiveSharedFossilParty::
	call RustboroCity_DevonCorp_2F_EventScript_ReceivedSharedFossilFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_DevonCorp_2F_EventScript_FinishReceivingSharedFossil
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto RustboroCity_DevonCorp_2F_EventScript_FinishReceivingSharedFossil
	end

RustboroCity_DevonCorp_2F_EventScript_ReceiveSharedFossilPC::
	call RustboroCity_DevonCorp_2F_EventScript_ReceivedSharedFossilFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_DevonCorp_2F_EventScript_TransferSharedFossilToPC
	call Common_EventScript_NameReceivedBoxMon
	goto RustboroCity_DevonCorp_2F_EventScript_TransferSharedFossilToPC
	end

RustboroCity_DevonCorp_2F_EventScript_TransferSharedFossilToPC::
	call Common_EventScript_TransferredToPC
	goto RustboroCity_DevonCorp_2F_EventScript_FinishReceivingSharedFossil
	end

RustboroCity_DevonCorp_2F_EventScript_ReceivedSharedFossilFanfare::
	bufferspeciesname STR_VAR_2, VAR_TEMP_1
	playfanfare MUS_OBTAIN_ITEM
	message RustboroCity_DevonCorp_2F_Text_ReceivedMonFromResearcher
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, VAR_TEMP_1
	return

RustboroCity_DevonCorp_2F_EventScript_FinishReceivingSharedFossil::
	setvar VAR_FOSSIL_RESURRECTION_STATE, 0
	setflag FLAG_RECEIVED_REVIVED_FOSSIL_MON
	release
	end

RustboroCity_DevonCorp_2F_EventScript_MatchCallScientist::
	lock
	faceplayer
	call_if_eq VAR_FOSSIL_RESURRECTION_STATE, 1, RustboroCity_DevonCorp_2F_EventScript_SetFossilReady
	goto_if_ge VAR_RUSTBORO_CITY_STATE, 6, RustboroCity_DevonCorp_2F_EventScript_WorkOnNext
	msgbox RustboroCity_DevonCorp_2F_Text_DevelopNewPokenavFeature, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_WorkOnNext::
	msgbox RustboroCity_DevonCorp_2F_Text_WhatToWorkOnNext, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_Text_DeviceForTalkingToPokemon:
	.string "今 ポケモンと 話せる 道具を\n開発 しているのですが……\pなかなか うまく いかないね"
	.string ""
	.string "$"

RustboroCity_DevonCorp_2F_Text_DevelopingNewBalls:
	.string "今 新型の モンスターボールを\n開発 しているのですが……\pなかなか うまく いかないね"
	.string ""
	.string "$"

RustboroCity_DevonCorp_2F_Text_WeFinallyMadeNewBalls:
	.string "新型の モンスターボールが\nついに 完成 したのです!\pリピートボールを 使うと\n一度 捕まえた ポケモンが\l捕まえやすく なります!\pタイマーボールは ポケモンとの\n戦いが 長引けば 長引くほど\l捕まえやすく なります!\pどちらも 我が社の 自信作\nぜひ 使って ください!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

RustboroCity_DevonCorp_2F_Text_IMadePokenav:
	.string "ポケナビを 作ったのは 私!\pいやー あんな すごいモノを 作れると\n開発者 冥利に 尽きますね!"
	.string ""
	.string "$"

RustboroCity_DevonCorp_2F_Text_WowThatsAPokenav:
	.string "おお! それは ポケナビ!\pポケモンの 気持ちを 知りたい\nという 社長の アイデアを\l実現 したのです!\p詳しい 説明を しましょうか?\p…… いやいや\nそのうちに わかるでしょう!\lどんどん ポケナビを 使ってくださいね!"
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string ""
	.string "$"

RustboroCity_DevonCorp_2F_Text_DeviceToVisualizePokemonDreams:
	.string "今 ポケモンが 見ている\n夢を 映し出す 道具を\l開発 しているのですが……\pなかなか うまく いかないね"
	.string ""
	.string ""
	.string "$"

RustboroCity_DevonCorp_2F_Text_DevelopDeviceToResurrectFossils:
	.string "今 ポケモンの 化石を\n再生 する 装置を\l開発 していたのですが……\pなかなか うまく いきましたよ!"
	.string ""
	.string ""
	.string "$"

RustboroCity_DevonCorp_2F_Text_WantToBringFossilBackToLife:
	.string "君の 持っている それは\nポケモンの 化石!?\pよければ 私が 作った\nカセキ 再生 マシンで\l生き返らせて みましょうか?"
	.string ""
	.string ""
	.string ""
	.string "$"

RustboroCity_DevonCorp_2F_Text_OhIsThatSo:
	.string "あー そうですか\pデボンの 技術は すごいのにな……"
	.string "$"

RustboroCity_DevonCorp_2F_Text_HandedFossilToResearcher:
	.string "わかりました!\nでは さっそく……\p{PLAYER}は デボンの 研究員に\n{STR_VAR_1}を 預けた!"
	.string ""
	.string ""
	.string "$"

RustboroCity_DevonCorp_2F_Text_WantToBringThisFossilBack:
	.string "{STR_VAR_1}を 持っているね!\p私の カセキ 再生 マシンで\n生き返らせて みましょうか?"
	.string "$"

RustboroCity_DevonCorp_2F_Text_WantToCombineFossils:
	.string "{STR_VAR_1}と\n{STR_VAR_2}を 組み合わせると\p{STR_VAR_3}に 生き返らせるよ!\n試して みましょうか?"
	.string "$"

RustboroCity_DevonCorp_2F_Text_HandedFossilsToResearcher:
	.string "わかりました!\nでは さっそく……\p{PLAYER}は デボンの 研究員に\n{STR_VAR_1}と {STR_VAR_2}を 預けた!"
	.string "$"

RustboroCity_DevonCorp_2F_Text_FossilRegeneratorTakesTime:
	.string "私が 作った\nカセキ 再生 マシンは すごいのですが\l時間が かかるのが 欠点……\p少し そこらへんを\n見学 なされては いかがですか?"
	.string ""
	.string ""
	.string ""
	.string "$"

RustboroCity_DevonCorp_2F_Text_FossilizedMonBroughtBackToLife:
	.string "お待たせ しました!\nカセキが 生き返り ましたよ!\pカセキは 大昔の ポケモン\n{STR_VAR_2} でしたよ!"
	.string ""
	.string ""
	.string "$"

RustboroCity_DevonCorp_2F_Text_ReceivedMonFromResearcher:
	.string "{PLAYER}は デボンの 研究員から\n{STR_VAR_2}を 受け取った!"
	.string "$"

@ Unused
RustboroCity_DevonCorp_2F_Text_TooManyPokemon:
	.string "{JPN}あー ポケモン いっぱいで\n持てないですね"
	.string "$"

RustboroCity_DevonCorp_2F_Text_DevelopNewPokenavFeature:
	.string "今 ポケナビに 追加する 機能を\n開発 しているのですが……\pなかなか うまく いかないね"
	.string ""
	.string "$"

RustboroCity_DevonCorp_2F_Text_WhatToWorkOnNext:
	.string "さーて 次は どんな 装置を\n開発 しようかな……\pうちの 会社は ひらめいた アイデアを\nどんどん 実現 させて くれるから\l研究者 冥利に 尽きますよ!"
	.string ""
	.string ""
	.string ""
	.string "$"



RustboroCity_DevonCorp_2F_Text_ReceiveVenipede:
	.string "{JPN}その フシデは 社長の\nまいごの ポケモンです!\p届けて くださり\nありがとう ございます\p社長からの お礼です\nピジョットナイトを どうぞ$"

RustboroCity_DevonCorp_2F_Text_GavePidgeotite:
	.string "{JPN}フシデは 社長に\n届けて おきますね$"
