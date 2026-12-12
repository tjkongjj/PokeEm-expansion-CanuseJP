EventScript_StartDexNavBattle::
	lock
	playse SE_PIN
	applymovement OBJ_EVENT_ID_PLAYER Common_Movement_ExclamationMark
	waitmovement 0
	waitse
	dowildbattle	
	release
	end

EventScript_NotFoundNearby::
	msgbox sText_NotFoundNearby, MSGBOX_SIGN
	end

EventScript_MovedTooFast::
	msgbox sText_TryMovingSlower, MSGBOX_SIGN
	end

EventScript_PokemonGotAway::
	msgbox sText_PokemonGotAway, MSGBOX_SIGN
	end

EventScript_LostSignal::
	msgbox sText_LostSignal, MSGBOX_SIGN
	end

EventScript_TooDark::
	msgbox sText_TooDark, MSGBOX_SIGN
	end

sText_NotFoundNearby:
	.string "近くには いないようだ\n"
	.string "別の 場所を 探してみよう!$"

sText_TryMovingSlower:
	.string "ポケモンに 逃げられた!\n"
	.string "もっと ゆっくり 動いてみよう$"

sText_PokemonGotAway:
	.string "ポケモンに 逃げられた!$"

sText_LostSignal:
	.string "反応が なくなった!\n"
	.string "見失って しまったようだ$"

sText_TooDark:
	.string "暗すぎて ポケモンを\n探すことが できない!$"
