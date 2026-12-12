MossdeepCity_House1_MapScripts::
	.byte 0

MossdeepCity_House1_EventScript_BlackBelt::
	lock
	faceplayer
	bufferleadmonspeciesname STR_VAR_1
	msgbox MossdeepCity_House1_Text_HmmYourPokemon, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GetPokeblockNameByMonNature
	goto_if_eq VAR_RESULT, 0, MossdeepCity_House1_EventScript_NeutralNature
	msgbox MossdeepCity_House1_Text_ItLikesXPokeblocks, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House1_EventScript_NeutralNature::
	msgbox MossdeepCity_House1_Text_DoesntLikeOrDislikePokeblocks, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House1_EventScript_Woman::
	msgbox MossdeepCity_House1_Text_HusbandCanTellPokeblockMonLikes, MSGBOX_NPC
	end

MossdeepCity_House1_Text_HmmYourPokemon:
	.string "ムムムッ!\n君の {STR_VAR_1}……$"

MossdeepCity_House1_Text_ItLikesXPokeblocks:
	.string "{STR_VAR_1} が 好きだろう!\pいや 間違いなく\n{STR_VAR_1} が 好きだ!$"

MossdeepCity_House1_Text_DoesntLikeOrDislikePokeblocks:
	.string "ポロックの 好き嫌いは ないみたいだな$"

MossdeepCity_House1_Text_HusbandCanTellPokeblockMonLikes:
	.string "旦那ったら 見ただけで\nポケモンが 好きな ポロック 分かるのよ$"
