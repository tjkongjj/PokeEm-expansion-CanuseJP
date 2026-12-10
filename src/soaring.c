#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "field_player_avatar.h"
#include "metatile_behavior.h"
#include "pokemon.h"
#include "sound.h"
#include "soaring.h"
#include "constants/event_objects.h"
#include "constants/songs.h"

// ゆうらん（そらをとぶ自由飛行）。
//
// 仕組みは既存のデバッグ用トグル3点の流用:
//   OW_FLAG_NO_COLLISION   (FLAG_EXPANSION_NO_COLLISION)
//   OW_FLAG_NO_TRAINER_SEE (FLAG_EXPANSION_NO_TRAINER_SEE)
//   WE_FLAG_NO_ENCOUNTER   (FLAG_EXPANSION_NO_ENCOUNTER)
// 離陸時に3点の元の値を保存してからオンにし、着地時に保存値へ戻す。
// 飛行中は ProcessPlayerFieldInput が丸ごと遮断されるため、ワープ・座標
// イベント・Aボタン調べ・スタートメニュー・歩数効果（孵化／毒）は発火しない。
//
// 飛行中の見た目は乗りものの大きさで切り替える:
//   大型（64×64）: 主人公は なみのり状態の絵（乗るポーズ）に差し替え、
//     選んだポケモンは連れ歩き用のオブジェクト枠を借りて種族グラフィックを
//     主人公と同位置に表示し「乗りもの」にする。乗りものの移動はプレイヤーの
//     移動アクションをそのまま複写して同期させる（自律移動は止める）。
//   小型（32×32）: 種族グラフィックが小さく隠れてしまうため、専用の
//     飛行グラフィック（主人公＋鳥の一枚絵、遊覧テスト8までの方式）を使う。
//     連れ歩きポケモンは飛行中しまっておく。
// 着地時は主人公を徒歩状態の絵に戻し、連れ歩き枠を通常の連れ歩きに戻す。

// 小型用の専用飛行グラフィック（性別で切り替える）。
#define SOARING_GFX_MALE   PLAYER_AVATAR_GFX_MALE_FLYING
#define SOARING_GFX_FEMALE PLAYER_AVATAR_GFX_FEMALE_FLYING

// この幅以上のフィールドグラフィックを持つ種族を「大型」とする。
#define SOARING_LARGE_MOUNT_WIDTH 64

// 離陸前の状態保存。セーブには残さない（ロード時ガードと整合させるため、
// 復元はこの値ではなく Soaring_NormalizeStateOnLoad 側の決め打ちで行う）。
// ※このフォークのリンカ制約により、静的変数に非ゼロ初期化子は付けない。
static bool32 sSavedNoCollision;
static bool32 sSavedNoTrainerSee;
static bool32 sSavedNoEncounter;
static bool8 sLandingRequested;
static bool8 sHasMount;

static void Soaring_EndFlight(void);
static bool8 Soaring_IsLargeMount(u8 monIndex);
static void Soaring_SetupMount(u8 monIndex);
static void Soaring_RestoreFollower(void);
static void Soaring_MirrorMountMovement(u16 movementAction);
static struct ObjectEvent *Soaring_GetMountObject(void);
static bool8 Soaring_TryLand(void);
static bool8 Soaring_IsMapEdgeBlocked(s16 x, s16 y);
static bool8 Soaring_IsWarpOrCoordEventTile(s16 mapX, s16 mapY);

bool8 Soaring_IsFlying(void)
{
    return FlagGet(FLAG_EXPANSION_SOARING);
}

void Soaring_StartFlight(u8 monIndex)
{
    struct ObjectEvent *playerObjEvent = &gObjectEvents[gPlayerAvatar.objectEventId];

    if (Soaring_IsFlying() == TRUE)
        return;

    sSavedNoCollision = FlagGet(OW_FLAG_NO_COLLISION);
    sSavedNoTrainerSee = FlagGet(OW_FLAG_NO_TRAINER_SEE);
    sSavedNoEncounter = FlagGet(WE_FLAG_NO_ENCOUNTER);
    sLandingRequested = FALSE;

    FlagSet(OW_FLAG_NO_COLLISION);
    FlagSet(OW_FLAG_NO_TRAINER_SEE);
    FlagSet(WE_FLAG_NO_ENCOUNTER);
    FlagSet(FLAG_EXPANSION_SOARING);

    // 復帰先は徒歩状態の絵で決め打ちする（離陸アニメーションのポーズが
    // graphicsId を技ポーズ用に差し替えた後でここが呼ばれるため、生の値を
    // 保存すると着地時にポーズ用の絵へ戻ってアニメ番号が合わずプレイヤーが
    // 透明になってしまう。着地時は EndFlight が徒歩状態の絵へ戻す）。
    if (Soaring_IsLargeMount(monIndex) == TRUE)
    {
        // 大型: 主人公は なみのり状態の絵（乗るポーズ）に差し替え、選んだ
        // ポケモンを乗りものとして表示する。
        ObjectEventSetGraphicsId(playerObjEvent,
            GetPlayerAvatarGraphicsIdByStateId(PLAYER_AVATAR_STATE_SURFING));
        Soaring_SetupMount(monIndex);
    }
    else
    {
        // 小型: 専用の飛行グラフィック（一枚絵）に差し替える。連れ歩き
        // ポケモンは飛行中はしまっておく（着地時に出し直す）。
        ObjectEventSetGraphicsId(playerObjEvent,
            gSaveBlock2Ptr->playerGender == MALE ? SOARING_GFX_MALE : SOARING_GFX_FEMALE);
        RemoveFollowingPokemon();
    }
}

static bool8 Soaring_IsLargeMount(u8 monIndex)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][monIndex];
    const struct ObjectEventGraphicsInfo *graphicsInfo = SpeciesToGraphicsInfo(
        GetMonData(mon, MON_DATA_SPECIES),
        GetMonData(mon, MON_DATA_IS_SHINY),
        GetMonGender(mon) == MON_FEMALE);

    return graphicsInfo != NULL && graphicsInfo->width >= SOARING_LARGE_MOUNT_WIDTH;
}

static void Soaring_EndFlight(void)
{
    struct ObjectEvent *playerObjEvent = &gObjectEvents[gPlayerAvatar.objectEventId];

    if (sSavedNoCollision == TRUE)
        FlagSet(OW_FLAG_NO_COLLISION);
    else
        FlagClear(OW_FLAG_NO_COLLISION);

    if (sSavedNoTrainerSee == TRUE)
        FlagSet(OW_FLAG_NO_TRAINER_SEE);
    else
        FlagClear(OW_FLAG_NO_TRAINER_SEE);

    if (sSavedNoEncounter == TRUE)
        FlagSet(WE_FLAG_NO_ENCOUNTER);
    else
        FlagClear(WE_FLAG_NO_ENCOUNTER);

    FlagClear(FLAG_EXPANSION_SOARING);
    sLandingRequested = FALSE;

    // 飛行中の絵のずらしを戻す
    gSprites[playerObjEvent->spriteId].y2 = 0;

    ObjectEventSetGraphicsId(playerObjEvent,
        GetPlayerAvatarGraphicsIdByStateId(PLAYER_AVATAR_STATE_NORMAL));

    // 乗りものに借りていた連れ歩き枠を通常の連れ歩きに戻す。
    Soaring_RestoreFollower();
}

// 乗りもの（連れ歩き枠のオブジェクト）を返す。乗りもの表示中でない場合は NULL。
static struct ObjectEvent *Soaring_GetMountObject(void)
{
    if (sHasMount == FALSE)
        return NULL;
    return GetFollowerObject();
}

// 選んだポケモンを乗りものとして連れ歩き枠に表示する。
// フィールドグラフィックのない種族では乗りものを出さず、連れ歩きも隠す。
static void Soaring_SetupMount(u8 monIndex)
{
    struct ObjectEvent *playerObjEvent = &gObjectEvents[gPlayerAvatar.objectEventId];
    struct ObjectEvent *mountObjEvent;
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][monIndex];
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    bool32 shiny = IsMonShiny(mon) ? OBJ_EVENT_MON_SHINY : 0;
    bool32 female = GetMonGender(mon) == MON_FEMALE ? OBJ_EVENT_MON_FEMALE : 0;

    sHasMount = FALSE;
    if (SpeciesToGraphicsInfo(species, shiny, female) == NULL)
    {
        RemoveFollowingPokemon();
        return;
    }

    // 既存の連れ歩きオブジェクトの絵だけ差し替えると、動的パレットの
    // 読み込みが連れ歩き専用経路でしか行われず正しく表示されないことがある。
    // そのため一度取り除き、乗りものとしてスポーンし直して、
    // 絵とパレットの読み込みを通常のスポーン経路に任せる。
    mountObjEvent = GetFollowerObject();
    if (mountObjEvent != NULL)
        RemoveObjectEvent(mountObjEvent);

    {
        struct ObjectEventTemplate template =
        {
            .localId = OBJ_EVENT_ID_FOLLOWER,
            .graphicsId = GetGraphicsIdForMon(species, shiny, female),
            .flagId = 0,
            .x = gSaveBlock1Ptr->pos.x,
            .y = gSaveBlock1Ptr->pos.y,
            .elevation = playerObjEvent->currentElevation,
            .movementType = MOVEMENT_TYPE_NONE,
        };
        if (SpawnSpecialObjectEvent(&template) >= OBJECT_EVENTS_COUNT)
        {
            RemoveFollowingPokemon();
            return;
        }
    }
    mountObjEvent = GetFollowerObject();
    if (mountObjEvent == NULL)
        return;

    // プレイヤーと同位置・同方向に固定する（自律移動はせず、移動は入力側で同期）
    MoveObjectEventToMapCoords(mountObjEvent, playerObjEvent->currentCoords.x, playerObjEvent->currentCoords.y);
    mountObjEvent->facingDirection = playerObjEvent->facingDirection;
    mountObjEvent->invisible = FALSE;
    StartSpriteAnim(&gSprites[mountObjEvent->spriteId], GetFaceDirectionAnimNum(mountObjEvent->facingDirection));
    // 描画順は Soaring_ApplySpriteOffsets で毎フレーム管理するため、
    // 通常の標高ベースの自動計算を止める（着地時にオブジェクトごと消える）
    mountObjEvent->fixedPriority = TRUE;
    sHasMount = TRUE;
}

// 乗りものに借りていた連れ歩き枠を通常の連れ歩きに戻す。
// 乗りものオブジェクトは取り除き、連れ歩きの出し直しは
// UpdateFollowingPokemon の通常経路に任せる。
static void Soaring_RestoreFollower(void)
{
    struct ObjectEvent *mountObjEvent = GetFollowerObject();

    if (mountObjEvent != NULL)
        RemoveObjectEvent(mountObjEvent);
    sHasMount = FALSE;

    UpdateFollowingPokemon();
}

// プレイヤーの移動アクションを乗りものにも複写する（同位置から同時に歩かせる）。
static void Soaring_MirrorMountMovement(u16 movementAction)
{
    struct ObjectEvent *mountObjEvent = Soaring_GetMountObject();

    if (mountObjEvent != NULL)
        // MOVEMENT_TYPE_NONE には終了した保持移動を片付ける者がいないため、
        // 通常の SetHeldMovement だと1歩ぶんで詰まって以降の移動が捨てられる。
        // ForceSet で前回の移動を破棄してから積む。
        ObjectEventForceSetHeldMovement(mountObjEvent, movementAction);
}

// 大型（64×64）の乗りものは、プレイヤーの絵を少し上へ・乗りものの絵を
// 少し下へずらすと「背に乗っている」ように見える。小型（32×32）では
// ずらすと離れて浮いて見えるので、ずらさず重ねる（従来の見え方）。
#define SOARING_PLAYER_Y_OFFSET (-8)
#define SOARING_MOUNT_Y_OFFSET  (8)

static void Soaring_ApplySpriteOffsets(void)
{
    struct ObjectEvent *playerObjEvent = &gObjectEvents[gPlayerAvatar.objectEventId];
    struct ObjectEvent *mountObjEvent = Soaring_GetMountObject();
    s16 playerOffset = 0;
    s16 mountOffset = 0;

    if (mountObjEvent != NULL
        && GetObjectEventGraphicsInfo(mountObjEvent->graphicsId)->width >= SOARING_LARGE_MOUNT_WIDTH)
    {
        playerOffset = SOARING_PLAYER_Y_OFFSET;
        mountOffset = SOARING_MOUNT_Y_OFFSET;
    }

    gSprites[playerObjEvent->spriteId].y2 = playerOffset;
    if (mountObjEvent != NULL)
        gSprites[mountObjEvent->spriteId].y2 = mountOffset;

    // 描画順（subpriority は小さいほど手前）: 通常はプレイヤーと同値にして、
    // スプライト番号の小さいプレイヤーを手前に出す（従来どおり）。
    // 正面（南向き）のときだけ乗りものを 1 つ手前に出す
    if (mountObjEvent != NULL)
    {
        u8 playerSubpriority = gSprites[playerObjEvent->spriteId].subpriority;

        if (playerObjEvent->facingDirection == DIR_SOUTH && playerSubpriority > 0)
            gSprites[mountObjEvent->spriteId].subpriority = playerSubpriority - 1;
        else
            gSprites[mountObjEvent->spriteId].subpriority = playerSubpriority;
    }
}

void Soaring_HandleFlightInput(enum Direction direction, u16 newKeys, u16 heldKeys)
{
    struct ObjectEvent *playerObjEvent = &gObjectEvents[gPlayerAvatar.objectEventId];
    s16 x, y;

    // ずらしは毎フレーム維持する（歩行アニメ側は y2 を触らないため）
    Soaring_ApplySpriteOffsets();

    if (newKeys & B_BUTTON)
        sLandingRequested = TRUE;

    // 1マスの移動が終わるまでは次の入力を受け付けない（着地予約だけ処理する）
    if (ObjectEventIsMovementOverridden(playerObjEvent) == TRUE)
    {
        gPlayerAvatar.runningState = MOVING;
        return;
    }

    if (sLandingRequested == TRUE)
    {
        sLandingRequested = FALSE;
        if (Soaring_TryLand() == TRUE)
            return;
        // 着地できなかった場合はバンプ音だけ鳴らし、飛行を続ける
        PlaySE(SE_WALL_HIT);
    }

    if (direction == DIR_NONE)
    {
        struct ObjectEvent *mountObjEvent = Soaring_GetMountObject();

        gPlayerAvatar.runningState = NOT_MOVING;
        // 終了した保持移動が残っていると上書き状態が解けないので先に片付ける
        if (mountObjEvent != NULL)
            ObjectEventClearHeldMovementIfFinished(mountObjEvent);
        // 停止中は乗りものも向き方向の静止アニメに合わせる
        if (mountObjEvent != NULL && ObjectEventIsMovementOverridden(mountObjEvent) == FALSE)
            StartSpriteAnim(&gSprites[mountObjEvent->spriteId], GetFaceDirectionAnimNum(mountObjEvent->facingDirection));
        return;
    }

    // 接続のないマップ端では停止する（当たり判定オフのままだと範囲外へ出てしまう）
    x = playerObjEvent->currentCoords.x;
    y = playerObjEvent->currentCoords.y;
    MoveCoords(direction, &x, &y);
    if (Soaring_IsMapEdgeBlocked(x, y) == TRUE)
    {
        PlayerSetAnimId(GetFaceDirectionMovementAction(direction), COPY_MOVE_FACE);
        Soaring_MirrorMountMovement(GetFaceDirectionMovementAction(direction));
        gPlayerAvatar.runningState = NOT_MOVING;
        return;
    }

    // 通常はダッシュ相当、A長押しでマッハ自転車相当まで加速する
    if (heldKeys & A_BUTTON)
    {
        PlayerSetAnimId(GetWalkFasterMovementAction(direction), COPY_MOVE_WALK);
        Soaring_MirrorMountMovement(GetWalkFasterMovementAction(direction));
    }
    else
    {
        PlayerSetAnimId(GetWalkFastMovementAction(direction), COPY_MOVE_WALK);
        Soaring_MirrorMountMovement(GetWalkFastMovementAction(direction));
    }
    gPlayerAvatar.runningState = MOVING;
}

static bool8 Soaring_TryLand(void)
{
    struct ObjectEvent *playerObjEvent = &gObjectEvents[gPlayerAvatar.objectEventId];
    s16 x = playerObjEvent->currentCoords.x;
    s16 y = playerObjEvent->currentCoords.y;
    u8 objectEventId;

    // ゲーム自身の立つ判定（飛行バイパスを経ない生の判定）。
    // 通行不可・範囲外・段差不一致・オブジェクト占有のいずれかがあれば不可。
    // ただし乗りものはプレイヤーと同マスに重なっているのが正常なので、
    // 判定の間だけ連れ歩き扱いにして、ゲーム自身の「連れ歩きはプレイヤーと
    // ぶつからない」特例で数えないようにする。
    {
        struct ObjectEvent *mountObjEvent = Soaring_GetMountObject();
        u8 savedMovementType = MOVEMENT_TYPE_NONE;
        u8 collisionFlags;

        if (mountObjEvent != NULL)
        {
            savedMovementType = mountObjEvent->movementType;
            mountObjEvent->movementType = MOVEMENT_TYPE_FOLLOW_PLAYER;
        }
        collisionFlags = GetCollisionFlagsAtCoords(playerObjEvent, x, y, playerObjEvent->facingDirection);
        if (mountObjEvent != NULL)
            mountObjEvent->movementType = savedMovementType;
        if (collisionFlags != 0)
            return FALSE;
    }

    // 水の上には着地できない（なみのり専用マスは衝突判定を通ってしまうため、
    // メタタイルの性質で別途はじく。滝も同様）
    if (MetatileBehavior_IsSurfableWaterOrUnderwater(MapGridGetMetatileBehaviorAt(x, y)) == TRUE
     || MetatileBehavior_IsWaterfall(MapGridGetMetatileBehaviorAt(x, y)) == TRUE)
        return FALSE;

    // 橋の真上には着地できない
    if (MapGridGetElevationAt(x, y) == ELEVATION_MULTI_LEVEL
     || MetatileBehavior_IsBridgeOverWater(MapGridGetMetatileBehaviorAt(x, y)) == TRUE)
        return FALSE;

    // NPC・置物のいるマスには着地できない
    // （乗りものはプレイヤーと同マスにいるのが正常なので数えない）
    objectEventId = GetObjectEventIdByPosition(x, y, playerObjEvent->currentElevation);
    if (objectEventId != OBJECT_EVENTS_COUNT && objectEventId != gPlayerAvatar.objectEventId
     && &gObjectEvents[objectEventId] != Soaring_GetMountObject())
        return FALSE;

    // ワープ・座標イベントのマスには着地できない（降りた瞬間の発火防止）
    if (Soaring_IsWarpOrCoordEventTile(x - MAP_OFFSET, y - MAP_OFFSET) == TRUE)
        return FALSE;

    Soaring_EndFlight();
    return TRUE;
}

static bool8 Soaring_IsMapEdgeBlocked(s16 x, s16 y)
{
    // 実マップ範囲内なら問題なし
    if (x >= MAP_OFFSET && x < MAP_OFFSET + gMapHeader.mapLayout->width
     && y >= MAP_OFFSET && y < MAP_OFFSET + gMapHeader.mapLayout->height)
        return FALSE;

    // 範囲外（接続の余白）は、接続がある方向だけ通れる
    return GetMapBorderIdAt(x, y) == CONNECTION_INVALID;
}

static bool8 Soaring_IsWarpOrCoordEventTile(s16 mapX, s16 mapY)
{
    const struct MapEvents *events = gMapHeader.events;
    u32 i;

    if (events == NULL)
        return FALSE;

    for (i = 0; i < events->warpCount; i++)
    {
        if (events->warps[i].x == mapX && events->warps[i].y == mapY)
            return TRUE;
    }
    for (i = 0; i < events->coordEventCount; i++)
    {
        if (events->coordEvents[i].x == mapX && events->coordEvents[i].y == mapY)
            return TRUE;
    }
    return FALSE;
}

void Soaring_NormalizeStateOnLoad(void)
{
    if (Soaring_IsFlying() != TRUE)
        return;

    // 飛行中はセーブできない設計だが、万一飛行フラグが立ったままのセーブを
    // 読み込んだ場合はここで通常状態に戻す。離陸前のトグル値はセーブに
    // 残らないため、飛行で強制オンにした3点はオフに戻す決め打ちにする。
    // 姿はロード時に通常アバターで再生成されるので触らない。
    FlagClear(OW_FLAG_NO_COLLISION);
    FlagClear(OW_FLAG_NO_TRAINER_SEE);
    FlagClear(WE_FLAG_NO_ENCOUNTER);
    FlagClear(FLAG_EXPANSION_SOARING);
}
