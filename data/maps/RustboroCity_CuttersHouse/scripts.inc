RustboroCity_CuttersHouse_MapScripts::
	.byte 0

RustboroCity_CuttersHouse_EventScript_Cutter::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_CUT, RustboroCity_CuttersHouse_EventScript_ExplainCut
	msgbox RustboroCity_CuttersHouse_Text_YouCanPutThisHMToGoodUse, MSGBOX_DEFAULT
	giveitem ITEM_HM_CUT
	setflag FLAG_RECEIVED_HM_CUT
	msgbox RustboroCity_CuttersHouse_Text_ExplainCut, MSGBOX_DEFAULT
	release
	end

RustboroCity_CuttersHouse_EventScript_ExplainCut::
	msgbox RustboroCity_CuttersHouse_Text_ExplainCut, MSGBOX_DEFAULT
	release
	end

RustboroCity_CuttersHouse_EventScript_Lass::
	msgbox RustboroCity_CuttersHouse_Text_DadHelpedClearLandOfTrees, MSGBOX_NPC
	end

RustboroCity_CuttersHouse_Text_YouCanPutThisHMToGoodUse:
	.string "その 目つき\nしなやかな 身の こなし……\lそして 鍛えられた ポケモン……\p君は できる トレーナーだな!\p何も 言わなくて いい\n私には 分かる 分かるのだよ!\p君ならば この ひでんマシン\nうまく 使えるだろう\lさあ 遠慮 せずに 持っていきたまえ!$"

RustboroCity_CuttersHouse_Text_ExplainCut:
	.string "その ひでんマシンは いあいぎり!\pひでんは 戦っていない ときでも\nポケモンが 使える 技!\pいあいぎりを 覚えた ポケモンは\nストーンバッジを 持っていれば\l細い 木を 切れるように なるのだよ!\pしかも ひでんマシンは わざマシンと 違い\n使っても 無くならないぞ!$"

RustboroCity_CuttersHouse_Text_DadHelpedClearLandOfTrees:
	.string "この カナズミが 大きくなるとき\nお父さん みんなの ために\lいあいぎりを 使って\lあたりを きりひらいたんだって!$"

