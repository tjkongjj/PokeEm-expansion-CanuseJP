SootopolisCity_House2_MapScripts::
	.byte 0

SootopolisCity_House2_EventScript_ExpertF::
	lock
	faceplayer
	msgbox SootopolisCity_House2_Text_DidYouKnowAboutMtPyreOrbs, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, SootopolisCity_House2_EventScript_KnowAboutOrbs
	call_if_eq VAR_RESULT, NO, SootopolisCity_House2_EventScript_DontKnowAboutOrbs
	release
	end

SootopolisCity_House2_EventScript_KnowAboutOrbs::
	msgbox SootopolisCity_House2_Text_YesTwoOrbsSideBySide, MSGBOX_DEFAULT
	return

SootopolisCity_House2_EventScript_DontKnowAboutOrbs::
	msgbox SootopolisCity_House2_Text_OughtToVisitAndSee, MSGBOX_DEFAULT
	return

SootopolisCity_House2_Text_DidYouKnowAboutMtPyreOrbs:
	.string "おくりびやま……\p頂上に 二つのたまが\n置かれて いるのは ご存じ ですか……?$"

SootopolisCity_House2_Text_YesTwoOrbsSideBySide:
	.string "そう…… 二つのたまが\n隣り合わせに 置かれている 様子は\l何か 心が 安らぎますよ……$"

SootopolisCity_House2_Text_OughtToVisitAndSee:
	.string "そうですか……\n一度 行かれては どうでしょう……$"
