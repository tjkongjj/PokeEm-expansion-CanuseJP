MeteorFalls_1F_2R_MapScripts::
	.byte 0

MeteorFalls_1F_2R_EventScript_Nicolas::
	trainerbattle_single TRAINER_NICOLAS_1, MeteorFalls_1F_2R_Text_NicolasIntro, MeteorFalls_1F_2R_Text_NicolasDefeat, MeteorFalls_1F_2R_EventScript_RegisterNicolas
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MeteorFalls_1F_2R_EventScript_RematchNicolas
	msgbox MeteorFalls_1F_2R_Text_NicolasPostBattle, MSGBOX_DEFAULT
	release
	end

MeteorFalls_1F_2R_EventScript_RegisterNicolas::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MeteorFalls_1F_2R_Text_NicolasRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_NICOLAS_1
	release
	end

MeteorFalls_1F_2R_EventScript_RematchNicolas::
	trainerbattle_rematch TRAINER_NICOLAS_1, MeteorFalls_1F_2R_Text_NicolasRematchIntro, MeteorFalls_1F_2R_Text_NicolasRematchDefeat
	msgbox MeteorFalls_1F_2R_Text_NicolasPostRematch, MSGBOX_AUTOCLOSE
	end

MeteorFalls_1F_2R_EventScript_John::
	trainerbattle_double TRAINER_JOHN_AND_JAY_1, MeteorFalls_1F_2R_Text_JohnIntro, MeteorFalls_1F_2R_Text_JohnDefeat, MeteorFalls_1F_2R_Text_JohnNotEnoughMons, MeteorFalls_1F_2R_EventScript_RegisterJohn
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MeteorFalls_1F_2R_EventScript_RematchJohn
	msgbox MeteorFalls_1F_2R_Text_JohnPostBattle, MSGBOX_DEFAULT
	release
	end

MeteorFalls_1F_2R_EventScript_RegisterJohn::
	msgbox MeteorFalls_1F_2R_Text_JohnRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_JOHN_AND_JAY_1
	release
	end

MeteorFalls_1F_2R_EventScript_RematchJohn::
	trainerbattle_rematch_double TRAINER_JOHN_AND_JAY_1, MeteorFalls_1F_2R_Text_JohnRematchIntro, MeteorFalls_1F_2R_Text_JohnRematchDefeat, MeteorFalls_1F_2R_Text_JohnRematchNotEnoughMons
	msgbox MeteorFalls_1F_2R_Text_JohnPostRematch, MSGBOX_AUTOCLOSE
	end

MeteorFalls_1F_2R_EventScript_Jay::
	trainerbattle_double TRAINER_JOHN_AND_JAY_1, MeteorFalls_1F_2R_Text_JayIntro, MeteorFalls_1F_2R_Text_JayDefeat, MeteorFalls_1F_2R_Text_JayNotEnoughMons, MeteorFalls_1F_2R_EventScript_RegisterJay
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MeteorFalls_1F_2R_EventScript_RematchJay
	msgbox MeteorFalls_1F_2R_Text_JayPostBattle, MSGBOX_DEFAULT
	release
	end

MeteorFalls_1F_2R_EventScript_RegisterJay::
	msgbox MeteorFalls_1F_2R_Text_JohnRegister, MSGBOX_DEFAULT  @ John speaks for both during register
	register_matchcall TRAINER_JOHN_AND_JAY_1
	release
	end

MeteorFalls_1F_2R_EventScript_RematchJay::
	trainerbattle_rematch_double TRAINER_JOHN_AND_JAY_1, MeteorFalls_1F_2R_Text_JayRematchIntro, MeteorFalls_1F_2R_Text_JayRematchDefeat, MeteorFalls_1F_2R_Text_JayRematchNotEnoughMons
	msgbox MeteorFalls_1F_2R_Text_JayPostRematch, MSGBOX_AUTOCLOSE
	end

MeteorFalls_1F_2R_Text_NicolasIntro:
	.string "ここは オレたち\nドラゴン使いの 修行の 場所!\pチャンピオンも 来る 場所 といったら\nその 凄さ 分かるだろうか!?"
	.string ""
	.string ""
	.string "$"

MeteorFalls_1F_2R_Text_NicolasDefeat:
	.string "くっ!\nこれほど 強いとは……!"
	.string "$"

MeteorFalls_1F_2R_Text_NicolasPostBattle:
	.string "まだまだ 道は 長く 険しい\pオレと オレの ポケモンが\n一番に なれるのは いつだろう……"
	.string ""
	.string "$"

MeteorFalls_1F_2R_Text_NicolasRegister:
	.string "君の 強さを もっと 知りたい\nポケナビに 登録 させてくれ!"
	.string "$"

MeteorFalls_1F_2R_Text_NicolasRematchIntro:
	.string "あれから 一番 目指して\nかなり 自分たちを 鍛えた……\pどれほど 強くなったか\n君で 確かめさせて もらおうッ!"
	.string ""
	.string ""
	.string "$"

MeteorFalls_1F_2R_Text_NicolasRematchDefeat:
	.string "くっ!\nこれほど 強いとは……!"
	.string "$"

MeteorFalls_1F_2R_Text_NicolasPostRematch:
	.string "相変わらず ポケモンを 鍛えてるな\p君が その 強さで ある限り\nオレも 強くなれるよ!"
	.string ""
	.string ""
	.string "$"

MeteorFalls_1F_2R_Text_JohnIntro:
	.string "ゲン『わしらは いつも 夫婦で\nポケモンを しておるからのう\l勝負にも 自信が あるんじゃよ"
	.string ""
	.string "$"

MeteorFalls_1F_2R_Text_JohnDefeat:
	.string "ゲン『おやおや\n負けたよ ばあさん"
	.string "$"

MeteorFalls_1F_2R_Text_JohnPostBattle:
	.string "ゲン『結婚して 50年……\nそういや 一度も ばあさんに\lポケモン勝負で 勝ってないのう"
	.string ""
	.string ""
	.string "$"

MeteorFalls_1F_2R_Text_JohnNotEnoughMons:
	.string "ゲン『おやおや\n若い トレーナー じゃな!\pわしらと 勝負 してくれるのなら\nポケモンを もっと 連れてきなされ"
	.string ""
	.string "$"

MeteorFalls_1F_2R_Text_JohnRegister:
	.string "ゲン『若い トレーナーさん……\nまた 機会が あれば\lわしらと 戦って くれんかのう"
	.string "$"

MeteorFalls_1F_2R_Text_JayIntro:
	.string "ハツ『結婚して 50年……\nわたしら 夫婦の 絆は\lどんな ものも 切れませんよ"
	.string ""
	.string ""
	.string "$"

MeteorFalls_1F_2R_Text_JayDefeat:
	.string "ハツ『おやおや\n負けましたよ じいさん"
	.string "$"

MeteorFalls_1F_2R_Text_JayPostBattle:
	.string "ハツ『結婚して 50年……\n夫婦喧嘩に なるたび\lポケモン勝負を していましたねえ"
	.string ""
	.string "$"

MeteorFalls_1F_2R_Text_JayNotEnoughMons:
	.string "ハツ『おやおや\n若い トレーナーさん ですねえ\pわしらと 勝負 してくれるのなら\nポケモンを もっと 連れておいで"
	.string ""
	.string ""
	.string "$"

MeteorFalls_1F_2R_Text_JohnRematchIntro:
	.string "ゲン『わしらは いつも 夫婦で\nポケモンを 楽しんでおる からのう\l勝負にも 自信が あるんじゃよ"
	.string ""
	.string "$"

MeteorFalls_1F_2R_Text_JohnRematchDefeat:
	.string "ゲン『おやおや\n負けたよ ばあさん"
	.string "$"

MeteorFalls_1F_2R_Text_JohnPostRematch:
	.string "ゲン『結婚して 50年……\nそういや 毎日 毎日\lばあさんと 勝負 していたのう"
	.string ""
	.string "$"

MeteorFalls_1F_2R_Text_JohnRematchNotEnoughMons:
	.string "ゲン『おやおや\n若い トレーナー じゃな!\pわしらと 勝負 してくれるのなら\nポケモンを もっと 連れてきなされ"
	.string ""
	.string "$"

MeteorFalls_1F_2R_Text_JayRematchIntro:
	.string "ハツ『結婚して 50年……\nお互いを 支え合ってきた\lわたしら 夫婦は 強いですよ"
	.string ""
	.string ""
	.string "$"

MeteorFalls_1F_2R_Text_JayRematchDefeat:
	.string "ハツ『おやおや\n負けましたよ じいさん"
	.string "$"

MeteorFalls_1F_2R_Text_JayPostRematch:
	.string "ハツ『結婚して 50年……\nいろんなことが ありましたねえ\pこれからも じいさんと 一緒に\n楽しいことが 続くと いいですわねえ"
	.string ""
	.string ""
	.string "$"

MeteorFalls_1F_2R_Text_JayRematchNotEnoughMons:
	.string "ハツ『おやおや\n若い トレーナーさん ですねえ\pわしらと 勝負 してくれるのなら\nポケモンを もっと 連れておいで"
	.string ""
	.string ""
	.string "$"
