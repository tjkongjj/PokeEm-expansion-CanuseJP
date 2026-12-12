SeafloorCavern_Room3_MapScripts::
	.byte 0

SeafloorCavern_Room3_EventScript_Shelly::
	trainerbattle_single TRAINER_SHELLY_SEAFLOOR_CAVERN, SeafloorCavern_Room3_Text_ShellyIntro, SeafloorCavern_Room3_Text_ShellyDefeat
	msgbox SeafloorCavern_Room3_Text_ShellyPostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room3_EventScript_Grunt5::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_5, SeafloorCavern_Room3_Text_Grunt5Intro, SeafloorCavern_Room3_Text_Grunt5Defeat
	msgbox SeafloorCavern_Room3_Text_Grunt5PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room3_Text_ShellyIntro:
	.string "オーッホッホ!\p潜水艇も ないのに\nよく ここまで 追いかけて 来たわね!\l大した お子さま だわ!\pでもね……\nジャマされると 面倒 なのよね\p天気 研究所 での\n借りも 返したいし……\pちょっと 痛い 思い させちゃうから\n覚悟 しなさーい!!$"

SeafloorCavern_Room3_Text_ShellyDefeat:
	.string "オーッホッホ!\p痛ったーい!$"

SeafloorCavern_Room3_Text_ShellyPostBattle:
	.string "オーッホッホ!\pあなた そんなに 強いんだもの\nアクアだんの 仲間 じゃなくて\lとっても 残念だわ\pリーダーが 実現 してくれる\n素晴らしい 世界を\l一緒に 楽しむことが できたのに$"

SeafloorCavern_Room3_Text_Grunt5Intro:
	.string "オレたちの 野望の ために\nポケモンは 必要な ものだが\pポケモンの 力を 借りて\nおまえの ような 奴が\lこんな ところまで ジャマしに 来る!\p世の中 上手く 行かない もんだ!$"

SeafloorCavern_Room3_Text_Grunt5Defeat:
	.string "ぐはっ!$"

SeafloorCavern_Room3_Text_Grunt5PostBattle:
	.string "オレたちが 頭の 上がらない\nあの リーダーに\pよくも まあ おまえの ような\n子供が 逆らえる もんだよな!\pもしかして おまえって\nとんでもない奴…… なのか?$"
