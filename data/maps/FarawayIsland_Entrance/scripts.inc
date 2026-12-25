FarawayIsland_Entrance_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FarawayIsland_Entrance_OnTransition
	.byte 0

FarawayIsland_Entrance_OnTransition:
	setflag FLAG_ARRIVED_ON_FARAWAY_ISLAND
	end

FarawayIsland_Entrance_EventScript_SetCloudsWeather::
	setweather WEATHER_SUNNY_CLOUDS
	doweather
	end

FarawayIsland_Entrance_EventScript_ClearWeather::
	setweather WEATHER_NONE
	doweather
	end

FarawayIsland_Entrance_EventScript_Sailor::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_MEWNIUM_Z, FarawayIsland_Entrance_EventScript_SailorNormal
	setvar VAR_0x8004, SPECIES_MEW
	specialvar VAR_RESULT, DoesPlayerPartyContainSpecies
	goto_if_eq VAR_RESULT, TRUE, FarawayIsland_Entrance_EventScript_GiveMewniumZ

FarawayIsland_Entrance_EventScript_SailorNormal::
	msgbox FarawayIsland_Entrance_Text_SailorReturn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FarawayIsland_Entrance_EventScript_AsYouLike
	msgbox EventTicket_Text_SailHome, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 30
	hideobjectat LOCALID_FARAWAY_ISLAND_SAILOR, MAP_FARAWAY_ISLAND_ENTRANCE
	setvar VAR_0x8004, LOCALID_FARAWAY_ISLAND_SS_TIDAL
	call Common_EventScript_FerryDepartIsland
	warp MAP_LILYCOVE_CITY_HARBOR, 8, 11
	waitstate
	release
	end

FarawayIsland_Entrance_EventScript_AsYouLike::
	msgbox EventTicket_Text_AsYouLike, MSGBOX_DEFAULT
	goto_if_set FLAG_RECEIVED_MEWNIUM_Z, FarawayIsland_Entrance_EventScript_AsYouLikeEnd
	msgbox FarawayIsland_Entrance_Text_MewHint, MSGBOX_DEFAULT
FarawayIsland_Entrance_EventScript_AsYouLikeEnd::
	release
	end

FarawayIsland_Entrance_EventScript_Sign::
	msgbox FarawayIsland_Entrance_Text_Sign, MSGBOX_SIGN
	end


FarawayIsland_Entrance_EventScript_GiveMewniumZ::
	msgbox FarawayIsland_Entrance_Text_GiveMewniumZ, MSGBOX_DEFAULT
	giveitem ITEM_MEWNIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_MEWNIUM_Z
	release
	end

FarawayIsland_Entrance_Text_GiveMewniumZ:
	.string "{JPN}まさか ミュウを\n連れて いるのか!?\pキミに これを 授けよう\nミュウZ だ$"

FarawayIsland_Entrance_Text_MewHint:
	.string "{JPN}ミュウを 見せて くれたら\n特別な 持ち物を あげるぜ$"
