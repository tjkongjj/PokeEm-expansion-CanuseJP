SootopolisCity_House3_MapScripts::
	.byte 0

SootopolisCity_House3_EventScript_Woman::
	lock
	faceplayer
	msgbox SootopolisCity_House3_Text_JuanHasManyFansDoYou, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SootopolisCity_House3_EventScript_HaveFans
	msgbox SootopolisCity_House3_Text_LonesomeTryWorkingHarder, MSGBOX_DEFAULT
	release
	end

SootopolisCity_House3_EventScript_HaveFans::
	msgbox SootopolisCity_House3_Text_YouMustBePrettyStrong, MSGBOX_DEFAULT
	release
	end

SootopolisCity_House3_EventScript_Girl::
	msgbox SootopolisCity_House3_Text_TrainerFanClubWasWild, MSGBOX_NPC
	end

SootopolisCity_House3_Text_JuanHasManyFansDoYou:
	.string "あなた ポケモン トレーナーね?\pルネシティの アダンさまは\nお弟子さんの ミクリさま より\lさらに たくさんの ファンが いるのよ!\pあなたに ファンは いるのかしら?$"

SootopolisCity_House3_Text_YouMustBePrettyStrong:
	.string "へえー\nじゃあ 結構 強いのね!$"

SootopolisCity_House3_Text_LonesomeTryWorkingHarder:
	.string "あららん……\nそれは ちょっと 寂しいわね\pファンが できるよう 頑張りなさいよ!$"

SootopolisCity_House3_Text_TrainerFanClubWasWild:
	.string "熱心な ファンは ホウエン いがいの\nちいきからも やってくるの!\pあたしが ミナモの\nトレーナー ファンクラブに 行ったときも\lとっても すごかったもの!$"
