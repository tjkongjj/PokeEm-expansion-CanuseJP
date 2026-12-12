Route111_Text_MakingRoomUseTMToMakeYourOwn:
	.string "えっ 何を してるかって?\pポケモンの わざを 使って\nここに 僕だけの 部屋を\l作ろうと 思ってね!\pそうだっ この わざマシンを あげるから\n君も 作って みるかい?$"

Route111_Text_ExplainSecretPower:
	.string "ツルが 落ちそうな 木に向かって\nひみつのちからを 使ってごらん!\lツルが 落ちてきて 木の上に 登れるよ!\pそれでね 上には 広い部屋が あるから\n僕は そこに 好きなものを 置くんだ!\l自分だけの 秘密の部屋…\lそう ひみつきちさ!\l君も 作ると いいよー\pそうそう ひみつきちを 作れる 場所は\n木の上 だけじゃ ないよ!\p小さな くぼみがある 壁なんかにも\nひみつのちからを 使って みるといいよ!\p僕も ほかの 場所を 探して みるね\nそれじゃ!$"

Route111_Text_DontWantThis:
	.string "そう いらないんだ…\n欲しくなったら また 声かけてね!$"

Route111_Text_DontHaveAnyRoom:
	.string "あれ?\nそれ以上は 持てない みたいだよ\pまた 今度 取りに 来てね!$"

Route111_EventScript_SecretPowerMan::
	lock
	faceplayer
	msgbox Route111_Text_MakingRoomUseTMToMakeYourOwn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route111_EventScript_GiveSecretPower
	msgbox Route111_Text_DontWantThis, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_GiveSecretPower::
	giveitem ITEM_TM_SECRET_POWER
	goto_if_eq VAR_RESULT, FALSE, Route111_EventScript_NoRoomForSecretPower
	msgbox Route111_Text_ExplainSecretPower, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_RECEIVED_SECRET_POWER
	clearflag FLAG_HIDE_SLATEPORT_CITY_TM_SALESMAN
	call_if_eq VAR_FACING, DIR_WEST, Route111_EventScript_SecretPowerManExit
	call_if_eq VAR_FACING, DIR_EAST, Route111_EventScript_SecretPowerManExit
	call_if_eq VAR_FACING, DIR_NORTH, Route111_EventScript_SecretPowerManExitNorth
	removeobject VAR_LAST_TALKED
	release
	end

Route111_EventScript_SecretPowerManExit::
	applymovement VAR_LAST_TALKED, Route111_Movement_SecretPowerManExit
	waitmovement 0
	return

Route111_EventScript_SecretPowerManExitNorth::
	applymovement VAR_LAST_TALKED, Route111_Movement_SecretPowerManExitNorth
	waitmovement 0
	return

Route111_EventScript_NoRoomForSecretPower::
	msgbox Route111_Text_DontHaveAnyRoom, MSGBOX_DEFAULT
	release
	end

Route111_Movement_SecretPowerManExit:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

Route111_Movement_SecretPowerManExitNorth:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end
