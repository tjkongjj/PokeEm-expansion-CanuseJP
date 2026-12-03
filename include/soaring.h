#ifndef GUARD_SOARING_H
#define GUARD_SOARING_H

#include "global.h"

// ゆうらん（そらをとぶ自由飛行）の状態管理。
// 飛行中は FLAG_EXPANSION_SOARING が立ち、当たり判定オフ／トレーナー視線オフ／
// エンカウントオフの3トグルが離陸前の値を保存した上で強制的にオンになる。
bool8 Soaring_IsFlying(void);
// 離陸処理。離陸アニメーション（FLDEFF_USE_SOARING）の「乗る」ステップから呼ばれる。
// monIndex は呼び出したポケモンの手持ち番号で、着地アニメーションで再表示するために保持する。
void Soaring_StartFlight(u8 monIndex);
// 着地処理。着地アニメーション（FLDEFF_LAND_SOARING）の「降りる」ステップから呼ばれる。
void Soaring_EndFlight(void);
// 飛行中の入力処理。MovePlayerAvatarUsingKeypadInput から毎フレーム呼ばれる。
void Soaring_HandleFlightInput(enum Direction direction, u16 newKeys, u16 heldKeys);
// ロード時ガード。飛行フラグが立ったままのセーブを読み込んだ場合に飛行状態を解除する。
void Soaring_NormalizeStateOnLoad(void);

#endif // GUARD_SOARING_H
