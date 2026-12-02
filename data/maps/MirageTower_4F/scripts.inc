MirageTower_4F_MapScripts::
	.byte 0

MirageTower_4F_EventScript_GimmighoulLeft::
	lock
	call MirageTower_4F_EventScript_GimmighoulGiveCoins
	goto_if_eq VAR_0x8001, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_MIRAGE_TOWER_COINS_1
	removeobject LOCALID_MIRAGE_GIMMIGHOUL_LEFT
	delay 30
	goto_if_set FLAG_MIRAGE_TOWER_COINS_2, MirageTower_4F_EventScript_CollapseMirageTower
	release
	end

MirageTower_4F_EventScript_GimmighoulRight::
	lock
	call MirageTower_4F_EventScript_GimmighoulGiveCoins
	goto_if_eq VAR_0x8001, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_MIRAGE_TOWER_COINS_2
	removeobject LOCALID_MIRAGE_GIMMIGHOUL_RIGHT
	delay 30
	goto_if_set FLAG_MIRAGE_TOWER_COINS_1, MirageTower_4F_EventScript_CollapseMirageTower
	release
	end

@ Gives 100-300 Gimmighoul Coins. Sets VAR_0x8001 to 1 on success, 0 if the bag has no space.
MirageTower_4F_EventScript_GimmighoulGiveCoins::
	setvar VAR_0x8001, 0
	random 201
	copyvar VAR_0x8000, VAR_RESULT
	addvar VAR_0x8000, 100
	checkitemspace ITEM_GIMMIGHOUL_COIN, VAR_0x8000
	goto_if_eq VAR_RESULT, FALSE, MirageTower_4F_EventScript_GimmighoulNoSpace
	additem ITEM_GIMMIGHOUL_COIN, VAR_0x8000
	buffernumberstring STR_VAR_1, VAR_0x8000
	msgbox MirageTower_4F_Text_GimmighoulFled, MSGBOX_DEFAULT
	setvar VAR_0x8001, 1
	return

MirageTower_4F_EventScript_GimmighoulNoSpace::
	return

MirageTower_4F_EventScript_CollapseMirageTower::
	setvar VAR_0x8004, 1   @ vertical pan
	setvar VAR_0x8005, 1   @ horizontal pan
	setvar VAR_0x8006, 32  @ num shakes
	setvar VAR_0x8007, 2   @ shake delay
	special ShakeCamera
	waitstate
	special DoMirageTowerCeilingCrumble
	setvar VAR_MIRAGE_TOWER_STATE, 1
	clearflag FLAG_LANDMARK_MIRAGE_TOWER
	warp MAP_ROUTE111, 19, 59
	waitstate
	release
	end

MirageTower_4F_Text_GimmighoulFled:
	.string "コレクレーは コインを\nおとして あわてて にげた\pコレクレーのコインを {STR_VAR_1}まい\nてにいれた！$"
