extern const u8 EventScript_FollowerIsShivering[];
extern const u8 EventScript_FollowerNostalgia[];
extern const u8 EventScript_FollowerHopping[];
extern const u8 EventScript_FollowerJumpOnPlayer[];
extern const u8 EventScript_FollowerCuddling[];
extern const u8 EventScript_FollowerShiverCuddling[];
extern const u8 EventScript_FollowerGetCloser[];
extern const u8 EventScript_FollowerPokingPlayer[];
extern const u8 EventScript_FollowerLookAround[];
extern const u8 EventScript_FollowerLookAway[];
extern const u8 EventScript_FollowerLookAwayBark[];
extern const u8 EventScript_FollowerLookAwayPoke[];
extern const u8 EventScript_FollowerPokeGround[];
extern const u8 EventScript_FollowerStartled[];
extern const u8 EventScript_FollowerFastHopping[];
extern const u8 EventScript_FollowerDizzy[];
extern const u8 EventScript_FollowerLookAroundScared[];
extern const u8 EventScript_FollowerDance[];
extern const u8 EventScript_FollowerLookUp[];

// 'Generic', unconditional happy messages
static const u8 sHappyMsg00[] = _("{JPN}{STR_VAR_1}は お腹を ツンツン してきた!");
static const u8 sHappyMsg01[] = _("{JPN}{STR_VAR_1}は 嬉しくて 照れちゃってる!");
static const u8 sHappyMsg02[] = _("{JPN}{STR_VAR_1}は 元気に ついて きてる!");
static const u8 sHappyMsg03[] = _("{JPN}{STR_VAR_1}は 余裕 たっぷりだ!");
static const u8 sHappyMsg04[] = _("{JPN}{STR_VAR_1}は 気持ちよさそうに ついてきてる!");
static const u8 sHappyMsg05[] = _("{JPN}{STR_VAR_1}は 元気 いっぱいだ!");
static const u8 sHappyMsg06[] = _("{JPN}{STR_VAR_1}は 嬉しそうな 顔を してる!");
static const u8 sHappyMsg07[] = _("{JPN}{STR_VAR_1}は ググッと 力を 入れた!");
static const u8 sHappyMsg08[] = _("{JPN}{STR_VAR_1}は 周りの 匂いを かいでる");
static const u8 sHappyMsg09[] = _("{JPN}{STR_VAR_1}は 嬉しくて 小躍り してる!");
static const u8 sHappyMsg10[] = _("{JPN}{STR_VAR_1}は まだまだ 元気 だ!");
static const u8 sHappyMsg11[] = _("{JPN}クンクン 煙の 匂いを かいでる");
static const u8 sHappyMsg12[] = _("{JPN}{STR_VAR_1}は お腹を ツンツン してきた!");
static const u8 sHappyMsg13[] = _("{JPN}体を 伸ばして リラックス してる");
static const u8 sHappyMsg14[] = _("{JPN}{STR_VAR_1}は 先に 行きたそうだ!");
static const u8 sHappyMsg15[] = _("{JPN}{STR_VAR_1}は 一生懸命 ついて きてる!");
static const u8 sHappyMsg16[] = _("{JPN}{STR_VAR_1}は 嬉しくて すり寄ってきた!");
static const u8 sHappyMsg17[] = _("{JPN}{STR_VAR_1}は 元気 いっぱいだ!");
static const u8 sHappyMsg18[] = _("{JPN}{STR_VAR_1}は とっても 嬉しそうだ!");
static const u8 sHappyMsg19[] = _("{JPN}{STR_VAR_1}は\nうしくて じっとして いられない!");
static const u8 sHappyMsg20[] = _("{JPN}{STR_VAR_1}は ゆっくりと うなずいた");
static const u8 sHappyMsg21[] = _("{JPN}{STR_VAR_1}は やる気 いっぱいだ!");
static const u8 sHappyMsg22[] = _("{JPN}{STR_VAR_1}は\nキョロキョロして 音を 聞いている");
static const u8 sHappyMsg23[] = _("{JPN}{STR_VAR_1}は 興味 津々だ!");
static const u8 sHappyMsg24[] = _("{JPN}{STR_VAR_1}は なんとか ついて きてる");
static const u8 sHappyMsg25[] = _("{JPN}{STR_VAR_1}は 元気に 挨拶した!");
static const u8 sHappyMsg26[] = _("{JPN}{STR_VAR_1}は ニコニコ 挨拶した!");
static const u8 sHappyMsg27[] = _("{JPN}クンクン 花の 匂いを かいでる");
static const u8 sHappyMsg28[] = _("{JPN}{STR_VAR_1}は\n嬉しそうに 挨拶 した!");
static const u8 sHappyMsg29[] = _("{JPN}{STR_VAR_1}は\nこっちを 見て ニヤッとした");
static const u8 sHappyMsg30[] = _("{JPN}{STR_VAR_1}は 嬉しくて すり寄ってきた!");
// Conditional messages begin here, index 31
static const u8 sHappyMsg31[] = _("{JPN}いい てきんで 嬉しい みたい!");
static const u8 sHappyMsg32[] = _("{JPN}{STR_VAR_1}は 余裕 たっぷりだ!");

const struct FollowerMsgInfo gFollowerHappyMessages[] = {
    {sHappyMsg00, EventScript_FollowerPokingPlayer},
    {sHappyMsg01}, {sHappyMsg02}, {sHappyMsg03}, {sHappyMsg04}, {sHappyMsg05}, {sHappyMsg06}, {sHappyMsg07},
    {sHappyMsg08, EventScript_FollowerLookAround},
    {sHappyMsg09, EventScript_FollowerHopping},
    {sHappyMsg10}, {sHappyMsg11},
    {sHappyMsg12, EventScript_FollowerPokingPlayer},
    {sHappyMsg13, EventScript_FollowerLookAround},
    {sHappyMsg14}, {sHappyMsg15},
    {sHappyMsg16, EventScript_FollowerCuddling},
    {sHappyMsg17}, {sHappyMsg18},
    {sHappyMsg19, EventScript_FollowerFastHopping},
    {sHappyMsg20}, {sHappyMsg21}, {sHappyMsg22}, {sHappyMsg23}, {sHappyMsg24}, {sHappyMsg25}, {sHappyMsg26}, {sHappyMsg27}, {sHappyMsg28}, {sHappyMsg29},
    {sHappyMsg30, EventScript_FollowerCuddling},
    {sHappyMsg31}, {sHappyMsg32},
};

// Unconditional neutral messages
static const u8 sNeutralMsg00[] = _("{JPN}{STR_VAR_1}は 地面を\nコツコツ つっついてる");
static const u8 sNeutralMsg01[] = _("{JPN}{STR_VAR_1}は 警戒を している!");
static const u8 sNeutralMsg02[] = _("{JPN}{STR_VAR_1}は\n何もない 方を じっと 見つめてる……");
static const u8 sNeutralMsg03[] = _("{JPN}{STR_VAR_1}は キョロキョロ してる");
static const u8 sNeutralMsg04[] = _("{JPN}ウワーっと あくびをした!");
static const u8 sNeutralMsg05[] = _("{JPN}周りを キョロキョロ 見回してる");
static const u8 sNeutralMsg06[] = _("{JPN}{STR_VAR_1}は ニコッと こっちを 見た");
static const u8 sNeutralMsg07[] = _("{JPN}{STR_VAR_1}は\nキョロキョロ 辺りを 見回してる");
static const u8 sNeutralMsg08[] = _("{JPN}{STR_VAR_1}は\n気合を 入れている!");
static const u8 sNeutralMsg09[] = _("{JPN}{STR_VAR_1}は\nすごい 踊りを 踊った!");
static const u8 sNeutralMsg10[] = _("{JPN}{STR_VAR_1}は やる気 いっぱいだ!");
static const u8 sNeutralMsg11[] = _("{JPN}{STR_VAR_1}は 遠くを\nじーっと 見つめてる");
static const u8 sNeutralMsg12[] = _("{JPN}{STR_VAR_1}は 辺りを\n警戒 している!");
static const u8 sNeutralMsg13[] = _("{JPN}{STR_VAR_1}は\n遠くに 向かって ほえ出した!");

const struct FollowerMsgInfo gFollowerNeutralMessages[] = {
    {sNeutralMsg00, EventScript_FollowerPokeGround},
    {sNeutralMsg01},
    {sNeutralMsg02, EventScript_FollowerLookAway},
    {sNeutralMsg03, EventScript_FollowerLookAround},
    {sNeutralMsg04},
    {sNeutralMsg05, EventScript_FollowerLookAround},
    {sNeutralMsg06}, {sNeutralMsg07}, {sNeutralMsg08},
    {sNeutralMsg09, EventScript_FollowerDance},
    {sNeutralMsg10},
    {sNeutralMsg11, EventScript_FollowerLookAway},
    {sNeutralMsg12},
    {sNeutralMsg13, EventScript_FollowerLookAwayBark},
};

// Unconditional sad messages
static const u8 sSadMsg00[] = _("{JPN}{STR_VAR_1}は\nふらふら してる!");
static const u8 sSadMsg01[] = _("{JPN}{STR_VAR_1}は\n足を 踏んできた!");
static const u8 sSadMsg02[] = _("{JPN}{STR_VAR_1}は 少し 疲れてる みたい");
// Conditional messages begin, index 3
static const u8 sSadMsg03[] = _("{JPN}{STR_VAR_1}は 嬉しく なさそう……");
static const u8 sSadMsg04[] = _("{JPN}{STR_VAR_1}は 転びそうに なった!");
static const u8 sSadMsg05[] = _("{JPN}{STR_VAR_1}は 今にも 倒れそうだ!");
static const u8 sSadMsg06[] = _("{JPN}{STR_VAR_1}は\n頑張って ついてきてる……");
static const u8 sSadMsg07[] = _("{JPN}{STR_VAR_1}は 緊張 してる!");

const struct FollowerMsgInfo gFollowerSadMessages[] = {
    {sSadMsg00, EventScript_FollowerDizzy},
    {sSadMsg01}, {sSadMsg02},
    {sSadMsg03}, {sSadMsg04}, {sSadMsg05}, {sSadMsg06}, {sSadMsg07},
};

// Unconditional upset messages
static const u8 sUpsetMsg00[] = _("{JPN}{STR_VAR_1}は\nちょっと 嫌そうな 顔をした……");
static const u8 sUpsetMsg01[] = _("{JPN}{STR_VAR_1}は\nちょっと 嫌そうな顔を してる……");
static const u8 sUpsetMsg02[] = _("{JPN}…… ちょっと 寒そうに してる");
// Conditional messages, index 3
static const u8 sUpsetMsg03[] = _("{JPN}{STR_VAR_1}は 草むらで\n雨宿り してる");

const struct FollowerMsgInfo gFollowerUpsetMessages[] = {
    {sUpsetMsg00}, {sUpsetMsg01},
    {sUpsetMsg02, EventScript_FollowerIsShivering},
    {sUpsetMsg03},
};

// Unconditional angry messages
static const u8 sAngryMsg00[] = _("{JPN}{STR_VAR_1}は うなり声を 上げた!");
static const u8 sAngryMsg01[] = _("{JPN}{STR_VAR_1}は\n怒った顔で うなってる!");
static const u8 sAngryMsg02[] = _("{JPN}{STR_VAR_1}は なんだか 怒ってる!");
static const u8 sAngryMsg03[] = _("{JPN}ブスッとした 顔で そっぽ向いてる……");
static const u8 sAngryMsg04[] = _("{JPN}{STR_VAR_1}は ほえ出した!");

const struct FollowerMsgInfo gFollowerAngryMessages[] = {
    {sAngryMsg00}, {sAngryMsg01}, {sAngryMsg02},
    {sAngryMsg03, EventScript_FollowerLookAway},
    {sAngryMsg04},
};

// Unconditional pensive messages
static const u8 sPensiveMsg00[] = _("{JPN}{STR_VAR_1}は\nじーっと 下を 向いてる");
static const u8 sPensiveMsg01[] = _("{JPN}{STR_VAR_1}は\n辺りを 見回している!");
static const u8 sPensiveMsg02[] = _("{JPN}{STR_VAR_1}は 下を\nじーっと のぞいている");
static const u8 sPensiveMsg03[] = _("{JPN}{STR_VAR_1}は 眠いのを\nなんとか こらえてる……");
static const u8 sPensiveMsg04[] = _("{JPN}{STR_VAR_1}は 何か\nキョロキョロ してる みたい");
static const u8 sPensiveMsg05[] = _("{JPN}{STR_VAR_1}は 周りを見て\nぽかーんと してる");
static const u8 sPensiveMsg06[] = _("{JPN}{STR_VAR_1}は\n大きな あくびを した!");
static const u8 sPensiveMsg07[] = _("{JPN}{STR_VAR_1}は\nゆったり リラックス してる");
static const u8 sPensiveMsg08[] = _("{JPN}{STR_VAR_1}は じーっと\n{PLAYER}の 顔を 見つめてる");
static const u8 sPensiveMsg09[] = _("{JPN}{STR_VAR_1}は\n{PLAYER}の 顔を じーっと見てる");
static const u8 sPensiveMsg10[] = _("{JPN}{STR_VAR_1}は こちらを じーっと 見てる ");
static const u8 sPensiveMsg11[] = _("{JPN}{STR_VAR_1}は 奥を\nじーっと 見てる……");
static const u8 sPensiveMsg12[] = _("{JPN}{STR_VAR_1}は 地面の 匂いを\nクンクン かいでる");
static const u8 sPensiveMsg13[] = _("{JPN}何も ないところを じーっと 見つめてる……");
static const u8 sPensiveMsg14[] = _("{JPN}{STR_VAR_1}は 目を キリッと させた!");
static const u8 sPensiveMsg15[] = _("{JPN}{STR_VAR_1}は 集中 している……");
static const u8 sPensiveMsg16[] = _("{JPN}{STR_VAR_1}は こっちを見て うなずいた");
static const u8 sPensiveMsg17[] = _("{JPN}{STR_VAR_1}は 少し 緊張 してる みたい");
static const u8 sPensiveMsg18[] = _("{JPN}{STR_VAR_1}は {PLAYER}の\n足跡を 見てる");
static const u8 sPensiveMsg19[] = _("{JPN}{STR_VAR_1}は {PLAYER}の 目を\nじーっと 見つめてる");

const struct FollowerMsgInfo gFollowerPensiveMessages[] = {
    {sPensiveMsg00},
    {sPensiveMsg01, EventScript_FollowerLookAround},
    {sPensiveMsg02}, {sPensiveMsg03}, {sPensiveMsg04},
    {sPensiveMsg05, EventScript_FollowerLookAround},
    {sPensiveMsg06}, {sPensiveMsg07}, {sPensiveMsg08}, {sPensiveMsg09}, {sPensiveMsg10},
    {sPensiveMsg11, EventScript_FollowerLookAway},
    {sPensiveMsg12, EventScript_FollowerPokeGround},
    {sPensiveMsg13, EventScript_FollowerLookAway},
    {sPensiveMsg14}, {sPensiveMsg15}, {sPensiveMsg16}, {sPensiveMsg17}, {sPensiveMsg18}, {sPensiveMsg19},
};

// All 'love' messages are unconditional
static const u8 sLoveMsg00[] = _("{JPN}{STR_VAR_1}は 突然\n足に すり寄ってきた!");
static const u8 sLoveMsg01[] = _("{JPN}{STR_VAR_1}の\nほっぺが 赤く なってる!");
static const u8 sLoveMsg02[] = _("{JPN}わ! {STR_VAR_1}が いきなり 抱きついてきた!");
static const u8 sLoveMsg03[] = _("{JPN}わ! {STR_VAR_1}が\n急に じゃれてきた!");
static const u8 sLoveMsg04[] = _("{JPN}{STR_VAR_1}は\n嬉しくて すり寄ってきた!");
static const u8 sLoveMsg05[] = _("{JPN}{STR_VAR_1}は ほっぺを 赤くした!");
static const u8 sLoveMsg06[] = _("{JPN}わ! {STR_VAR_1}が\n抱きついてきた!");
static const u8 sLoveMsg07[] = _("{JPN}{STR_VAR_1}は 甘えた目で\nこっちを 見ている!");
static const u8 sLoveMsg08[] = _("{JPN}{STR_VAR_1}は\n{PLAYER}に くっついてきた!");
static const u8 sLoveMsg09[] = _("{JPN}{STR_VAR_1}は 体に\nピトッと くっついた");

const struct FollowerMsgInfo gFollowerLoveMessages[] = {
    {sLoveMsg00, EventScript_FollowerGetCloser},
    {sLoveMsg01},
    {sLoveMsg02, EventScript_FollowerCuddling},
    {sLoveMsg03},
    {sLoveMsg04, EventScript_FollowerCuddling},
    {sLoveMsg05},
    {sLoveMsg06, EventScript_FollowerCuddling},
    {sLoveMsg07},
    {sLoveMsg08, EventScript_FollowerGetCloser},
    {sLoveMsg09},
};

// Unconditional surprised messages
static const u8 sSurpriseMsg00[] = _("{JPN}{STR_VAR_1}は\n危うく 転びそうに なった!");
static const u8 sSurpriseMsg01[] = _("{JPN}{STR_VAR_1}は 滑って ぶつかった!");
static const u8 sSurpriseMsg02[] = _("{JPN}{STR_VAR_1}は まだ\n自分の名前に 慣れてない みたい");
static const u8 sSurpriseMsg03[] = _("{JPN}{STR_VAR_1}は 下を\nじーっと のぞいている");
static const u8 sSurpriseMsg04[] = _("{JPN}つまずいて 転びそうに なった!");
static const u8 sSurpriseMsg05[] = _("{JPN}{STR_VAR_1}は 何かを\n感じて うなっている!");
static const u8 sSurpriseMsg06[] = _("{JPN}{STR_VAR_1}は 体を しゃきっと させた!");
static const u8 sSurpriseMsg07[] = _("{JPN}{STR_VAR_1}は いきなり\n後ろに 向かって ほえ出した!");
static const u8 sSurpriseMsg08[] = _("{JPN}{STR_VAR_1}は いきなり\nサッと 後ろを 向いた!");
static const u8 sSurpriseMsg09[] = _("{JPN}いきなり 話しかけられて\nびっくり したみたい!");
static const u8 sSurpriseMsg10[] = _("{JPN}クンクン! なんだか いい匂いが するみたい!");
static const u8 sSurpriseMsg11[] = _("{JPN}{STR_VAR_1}は\n体を しゃきっと させた!");
static const u8 sSurpriseMsg12[] = _("{JPN}{STR_VAR_1}は\nゆらゆら 揺れて 転びそう!");
static const u8 sSurpriseMsg13[] = _("{JPN}{STR_VAR_1}は\n危うく 転びそうに なった!");
static const u8 sSurpriseMsg14[] = _("{JPN}{STR_VAR_1}は\n慎重に ついてきている!");
static const u8 sSurpriseMsg15[] = _("{JPN}{STR_VAR_1}は\n緊張して 固くなってる");
static const u8 sSurpriseMsg16[] = _("{JPN}{STR_VAR_1}は 何かの 気配を\n感じて びっくりしている!");
static const u8 sSurpriseMsg17[] = _("{JPN}{STR_VAR_1}は\n怖くて すり寄ってきた!");
static const u8 sSurpriseMsg18[] = _("{JPN}{STR_VAR_1}は\nただならぬ 気配を 感じている……");
static const u8 sSurpriseMsg19[] = _("{JPN}{STR_VAR_1}は\n緊張して 固くなってる");
// Conditional messages, index 20
static const u8 sSurpriseMsg20[] = _("{JPN}{STR_VAR_1}は\n雨に びっくり したみたい!");

const struct FollowerMsgInfo gFollowerSurpriseMessages[] = {
    {sSurpriseMsg00},
    {sSurpriseMsg01, EventScript_FollowerPokingPlayer},
    {sSurpriseMsg02}, {sSurpriseMsg03}, {sSurpriseMsg04}, {sSurpriseMsg05}, {sSurpriseMsg06},
    {sSurpriseMsg07, EventScript_FollowerLookAwayBark},
    {sSurpriseMsg08, EventScript_FollowerLookAway},
    {sSurpriseMsg09},
    {sSurpriseMsg10, EventScript_FollowerLookAround},
    {sSurpriseMsg11}, {sSurpriseMsg12}, {sSurpriseMsg13}, {sSurpriseMsg14}, {sSurpriseMsg15}, {sSurpriseMsg16},
    {sSurpriseMsg17, EventScript_FollowerCuddling},
    {sSurpriseMsg18},
    {sSurpriseMsg19, EventScript_FollowerLookAround},
    {sSurpriseMsg20},
};

// Unconditional curious messages
static const u8 sCuriousMsg00[] = _("{JPN}キョロキョロ 何か 探してる みたい");
static const u8 sCuriousMsg01[] = _("{JPN}前が 見えなくて ぶつかった!");
static const u8 sCuriousMsg02[] = _("{JPN}クンクン! 何か 近くに あるのかな?");
static const u8 sCuriousMsg03[] = _("{JPN}{STR_VAR_1}は 石ころを\nコロコロ 転がして 遊んでる");
static const u8 sCuriousMsg04[] = _("{JPN}{STR_VAR_1}は\nキョロキョロ 何かを 探してる");
static const u8 sCuriousMsg05[] = _("{JPN}{STR_VAR_1}は {PLAYER}の\n匂いを クンクン かいでる");
static const u8 sCuriousMsg06[] = _("{JPN}{STR_VAR_1}は ちょっと\n迷ってる みたい……");

const struct FollowerMsgInfo gFollowerCuriousMessages[] = {
    {sCuriousMsg00, EventScript_FollowerLookAround},
    {sCuriousMsg01, EventScript_FollowerPokingPlayer},
    {sCuriousMsg02}, {sCuriousMsg03},
    {sCuriousMsg04, EventScript_FollowerLookAround},
    {sCuriousMsg05}, {sCuriousMsg06},
};

// Unconditional music messages
static const u8 sMusicMsg00[] = _("{JPN}{STR_VAR_1}は\nササッと 身軽に 動いた!");
static const u8 sMusicMsg01[] = _("{JPN}{STR_VAR_1}は フンフンっと\n元気に 動いた!");
static const u8 sMusicMsg02[] = _("{JPN}わ! {STR_VAR_1}は\n嬉しくて 踊っちゃってる!");
static const u8 sMusicMsg03[] = _("{JPN}{STR_VAR_1}は\n楽しそうに ついてきてる!");
static const u8 sMusicMsg04[] = _("{JPN}{STR_VAR_1}は\n{PLAYER}と 遊びたそうだ!");
static const u8 sMusicMsg05[] = _("{JPN}{STR_VAR_1}は\n嬉しくて スキップ なんて してる!");
static const u8 sMusicMsg06[] = _("{JPN}{STR_VAR_1}は\n鼻歌 なんて 歌ってる!");
static const u8 sMusicMsg07[] = _("{JPN}{STR_VAR_1}は\n足元を つついて きた");
static const u8 sMusicMsg08[] = _("{JPN}{STR_VAR_1}は {PLAYER}の\n顔を 見つめた");
static const u8 sMusicMsg09[] = _("{JPN}{STR_VAR_1}は\n力いっぱいに アピールした!");
static const u8 sMusicMsg10[] = _("{JPN}わ! {STR_VAR_1}は\n嬉しくて 踊っちゃった!");
static const u8 sMusicMsg11[] = _("{JPN}{STR_VAR_1}は ウキウキしてる!");
static const u8 sMusicMsg12[] = _("{JPN}{STR_VAR_1}は ピョンっと\n身軽に ジャンプした!");
static const u8 sMusicMsg13[] = _("{JPN}なんだか 懐かしい 香りがする みたい……");
// Conditional music messages, index 14
static const u8 sMusicMsg14[] = _("{JPN}{STR_VAR_1}は 雨で\nとっても 喜んでる!");

const struct FollowerMsgInfo gFollowerMusicMessages[] = {
    {sMusicMsg00, EventScript_FollowerLookAround},
    {sMusicMsg01},
    {sMusicMsg02, EventScript_FollowerDance},
    {sMusicMsg03},
    {sMusicMsg04, EventScript_FollowerHopping},
    {sMusicMsg05, EventScript_FollowerHopping},
    {sMusicMsg06}, {sMusicMsg07}, {sMusicMsg08}, {sMusicMsg09},
    {sMusicMsg10, EventScript_FollowerDance},
    {sMusicMsg11},
    {sMusicMsg12, EventScript_FollowerHopping},
    {sMusicMsg13, EventScript_FollowerNostalgia},
    {sMusicMsg14}
};


static const u8 sPoisonedMsg00[] = _("{JPN}{STR_VAR_1}は\n毒で ぶるぶる してる……");

const struct FollowerMsgInfo gFollowerPoisonedMessages[] = {
    {sPoisonedMsg00, EventScript_FollowerIsShivering},
};
