#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "fieldmap.h"
#include "field_player_avatar.h"
#include "metatile_behavior.h"
#include "sound.h"
#include "soaring.h"
#include "constants/event_objects.h"
#include "constants/field_effects.h"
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
// 飛行中グラフィックは専用のライダー絵（男女×4方向、64x64）。
// 素材は pm-start/fly-reload の鳥部分＋なみのり主人公の合成（クレジットは
// graphics/object_events/pics/people/brendan/flying.png 等の登録箇所参照）。
#define SOARING_GFX_MALE   PLAYER_AVATAR_GFX_MALE_FLYING
#define SOARING_GFX_FEMALE PLAYER_AVATAR_GFX_FEMALE_FLYING

// 離陸前の状態保存。セーブには残さない（ロード時ガードと整合させるため、
// 復元はこの値ではなく Soaring_NormalizeStateOnLoad 側の決め打ちで行う）。
// ※このフォークのリンカ制約により、静的変数に非ゼロ初期化子は付けない。
static bool32 sSavedNoCollision;
static bool32 sSavedNoTrainerSee;
static bool32 sSavedNoEncounter;
static u16 sSavedGraphicsId;
static bool8 sLandingRequested;
static u8 sFlightMonIndex;
static bool8 sLandingStarted;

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

    sFlightMonIndex = monIndex;
    sLandingStarted = FALSE;
    sSavedNoCollision = FlagGet(OW_FLAG_NO_COLLISION);
    sSavedNoTrainerSee = FlagGet(OW_FLAG_NO_TRAINER_SEE);
    sSavedNoEncounter = FlagGet(WE_FLAG_NO_ENCOUNTER);
    sSavedGraphicsId = playerObjEvent->graphicsId;
    sLandingRequested = FALSE;

    FlagSet(OW_FLAG_NO_COLLISION);
    FlagSet(OW_FLAG_NO_TRAINER_SEE);
    FlagSet(WE_FLAG_NO_ENCOUNTER);
    FlagSet(FLAG_EXPANSION_SOARING);

    ObjectEventSetGraphicsId(playerObjEvent,
        gSaveBlock2Ptr->playerGender == MALE ? SOARING_GFX_MALE : SOARING_GFX_FEMALE);

    // 連れ歩きポケモンは飛行中はしまっておく（着地時に出し直す）。
    RemoveFollowingPokemon();
}

void Soaring_EndFlight(void)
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
    sLandingStarted = FALSE;

    ObjectEventSetGraphicsId(playerObjEvent, sSavedGraphicsId);

    // 着地したら連れ歩きポケモンを出し直す。
    UpdateFollowingPokemon();
}

void Soaring_HandleFlightInput(enum Direction direction, u16 newKeys, u16 heldKeys)
{
    struct ObjectEvent *playerObjEvent = &gObjectEvents[gPlayerAvatar.objectEventId];
    s16 x, y;

    // 着地アニメーション中は入力を受け付けない（エフェクト側が操作をロックするまでの保険）
    if (sLandingStarted == TRUE)
    {
        gPlayerAvatar.runningState = NOT_MOVING;
        return;
    }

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
        gPlayerAvatar.runningState = NOT_MOVING;
        return;
    }

    // 接続のないマップ端では停止する（当たり判定オフのままだと範囲外へ出てしまう）
    x = playerObjEvent->currentCoords.x;
    y = playerObjEvent->currentCoords.y;
    MoveCoords(direction, &x, &y);
    if (Soaring_IsMapEdgeBlocked(x, y) == TRUE)
    {
        PlayerSetAnimId(GetFaceDirectionMovementAction(direction), COPY_MOVE_FACE);
        gPlayerAvatar.runningState = NOT_MOVING;
        return;
    }

    // 通常はダッシュ相当、A長押しでマッハ自転車相当まで加速する
    if (heldKeys & A_BUTTON)
        PlayerSetAnimId(GetWalkFasterMovementAction(direction), COPY_MOVE_WALK);
    else
        PlayerSetAnimId(GetWalkFastMovementAction(direction), COPY_MOVE_WALK);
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
    if (GetCollisionFlagsAtCoords(playerObjEvent, x, y, playerObjEvent->facingDirection) != 0)
        return FALSE;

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
    objectEventId = GetObjectEventIdByPosition(x, y, playerObjEvent->currentElevation);
    if (objectEventId != OBJECT_EVENTS_COUNT && objectEventId != gPlayerAvatar.objectEventId)
        return FALSE;

    // ワープ・座標イベントのマスには着地できない（降りた瞬間の発火防止）
    if (Soaring_IsWarpOrCoordEventTile(x - MAP_OFFSET, y - MAP_OFFSET) == TRUE)
        return FALSE;

    // 着地アニメーション（フィールドエフェクト）に引き継ぐ。
    // 飛行状態の解除はエフェクト側の「降りる」ステップで行う。
    gFieldEffectArguments[0] = sFlightMonIndex;
    FieldEffectStart(FLDEFF_LAND_SOARING);
    sLandingStarted = TRUE;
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
