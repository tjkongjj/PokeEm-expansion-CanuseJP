MysteryGiftScript_AlteringCave::
	setvaddress MysteryGiftScript_AlteringCave
	addvar VAR_ALTERING_CAVE_WILD_SET, 1
	vgoto_if_ne VAR_ALTERING_CAVE_WILD_SET, (NUM_ALTERING_CAVE_TABLES + 1), MysteryGiftScript_AlteringCave_
	setvar VAR_ALTERING_CAVE_WILD_SET, 0
MysteryGiftScript_AlteringCave_:
	lock
	faceplayer
	vmessage sText_MysteryGiftAlteringCave
	waitmessage
	waitbuttonpress
	release
	end

sText_MysteryGiftAlteringCave:
	.string "{JPN}ふしぎなおくりもの を ご利用\nいただき ありがとう ございます!\p最近 103番道路 にある\nへんげのどうくつ で\p珍しい ポケモンが 出る という\n噂が 流れてる ようです\pぜひ 行って 確かめて みては\nいかがで しょうか?$"
