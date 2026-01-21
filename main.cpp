#include <Novice.h>
#include <cmath>

#include "DebugRenderer.h"
#include "Math/Functions/MathUtils.h"
#include "Math/MathTypes.h"
#include "Math/Matrix/MatrixGenerators.h"
#include "Math/Quaternion/Quaternion.h"

using namespace MathUtils;
using namespace MathGenerators;

const char kWindowTitle[] = "LE2B_01_アカミネ_レン";

// 任意軸回転行列の作成関数
Matrix4x4 MakeRotateAxisAngle(const Vector3 &axis, float angle);

// ある方向をある方向へ向ける回転行列の作成関数
Matrix4x4 DirectionToDirection(const Vector3 &from, const Vector3 &to);

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

  // ライブラリの初期化
  Novice::Initialize(kWindowTitle, 1280, 720);

  // キー入力結果を受け取る箱
  char keys[256] = {0};
  char preKeys[256] = {0};

  Quaternion rotation0 = Quaternion::MakeRotateAxisAngle(
      Normalize(Vector3{0.71f, 0.71f, 0.0f}), 0.3f);
  Quaternion rotation1 = Quaternion::MakeRotateAxisAngle(
      Normalize(Vector3{0.71f, 0.0f, 0.71f}), 3.141592f);

  Quaternion interpolate0 = Quaternion::Slerp(rotation0, rotation1, 0.0f);
  Quaternion interpolate1 = Quaternion::Slerp(rotation0, rotation1, 0.3f);
  Quaternion interpolate2 = Quaternion::Slerp(rotation0, rotation1, 0.5f);
  Quaternion interpolate3 = Quaternion::Slerp(rotation0, rotation1, 0.7f);
  Quaternion interpolate4 = Quaternion::Slerp(rotation0, rotation1, 1.0f);

  // ウィンドウの×ボタンが押されるまでループ
  while (Novice::ProcessMessage() == 0) {
    // フレームの開始
    Novice::BeginFrame();

    // キー入力を受け取る
    memcpy(preKeys, keys, 256);
    Novice::GetHitKeyStateAll(keys);

    ///
    /// ↓更新処理ここから
    ///

    interpolate0.Normalize();
    interpolate1.Normalize();
    interpolate2.Normalize();
    interpolate3.Normalize();
    interpolate4.Normalize();

    ///
    /// ↑更新処理ここまで
    ///

    ///
    /// ↓描画処理ここから
    ///

    QuaternionScreenPrintf(0, 0, interpolate0,
                           "   : interpolate0, Slerp(q0, q1, 0.0f)");
    QuaternionScreenPrintf(0, kRowHeight * 1, interpolate1,
                           "   : interpolate1, Slerp(q0, q1, 0.3f)");
    QuaternionScreenPrintf(0, kRowHeight * 2, interpolate2,
                           "   : interpolate2, Slerp(q0, q1, 0.5f)");
    QuaternionScreenPrintf(0, kRowHeight * 3, interpolate3,
                           "   : interpolate3, Slerp(q0, q1, 0.7f)");
    QuaternionScreenPrintf(0, kRowHeight * 4, interpolate4,
                           "   : interpolate4, Slerp(q0, q1, 1.0f)");

    ///
    /// ↑描画処理ここまで
    ///

    // フレームの終了
    Novice::EndFrame();

    // ESCキーが押されたらループを抜ける
    if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
      break;
    }
  }

  // ライブラリの終了
  Novice::Finalize();
  return 0;
}

// 任意軸回転行列の作成関数
Matrix4x4 MakeRotateAxisAngle(const Vector3 &axis, float angle) {
  float cosAngle = std::cosf(angle);
  float sinAngle = std::sinf(angle);
  float oneMinusCos = 1.0f - cosAngle; // 1 - cos(angle)

  // 投影行列の計算
  Matrix4x4 projection{};
  // 第3列目までを設定
  projection.m[0][0] = axis.x * axis.x;
  projection.m[0][1] = axis.x * axis.y;
  projection.m[0][2] = axis.x * axis.z;

  projection.m[1][0] = axis.y * axis.x;
  projection.m[1][1] = axis.y * axis.y;
  projection.m[1][2] = axis.y * axis.z;

  projection.m[2][0] = axis.z * axis.x;
  projection.m[2][1] = axis.z * axis.y;
  projection.m[2][2] = axis.z * axis.z;

  // 4行4列目は単位行列のまま
  projection.m[3][3] = 1.0f;

  // 外積行列の計算
  Matrix4x4 crossProduct{};
  // 第3列目までを設定
  crossProduct.m[0][1] = -axis.z;
  crossProduct.m[0][2] = axis.y;
  crossProduct.m[1][0] = axis.z;
  crossProduct.m[1][2] = -axis.x;
  crossProduct.m[2][0] = -axis.y;
  crossProduct.m[2][1] = axis.x;
  // 4行4列目は0のまま

  // 各項をスカラー倍して合成

  // cos(angle) * I の計算
  Matrix4x4 scaleI = MakeIdentity4x4();
  scaleI = Multiply(cosAngle, scaleI); // I を cos(angle) 倍する

  // (1 - cos(angle)) * (a a^T) の計算
  Matrix4x4 scaledProjection = Multiply(oneMinusCos, projection);

  // sin(angle) * (a x) の計算
  Matrix4x4 scaledCrossProduct = Multiply(sinAngle, crossProduct);

  // 最終的な回転行列 R = (cos * I) + ((1 - cos) * a a^T) + (sin * a x)
  Matrix4x4 result = Add(scaleI, scaledProjection);
  result = Add(result, scaledCrossProduct);
  Matrix4x4 finalMatrix = MakeTransposeMatrix4x4(result);

  return finalMatrix;
}

Matrix4x4 DirectionToDirection(const Vector3 &from, const Vector3 &to) {
  // 2つのベクトルが同じ場合、単位行列を返す
  if (from.x == to.x && from.y == to.y && from.z == to.z) {
    return MakeIdentity4x4();
  }

  // 内積で角度を計算
  float dotProduct = Dot(from, to);
  float fromLength =
      std::sqrtf(from.x * from.x + from.y * from.y + from.z * from.z);
  float toLength = std::sqrtf(to.x * to.x + to.y * to.y + to.z * to.z);
  float cosAngle = dotProduct / (fromLength * toLength);

  // 正反対のベクトルの場合（内積が-1に近い）
  if (cosAngle < -0.9999f) {
    // fromに垂直なベクトルを回転軸として選ぶ
    Vector3 axis;

    // u_x ≠ 0 || u_y ≠ 0 の場合: n = [u_y, -u_x, 0]
    if (from.x != 0.0f || from.y != 0.0f) {
      axis = Vector3{from.y, -from.x, 0.0f};
    }
    // それ以外 (u_x == 0 && u_y == 0): n = [u_z, 0, -u_x] = [u_z, 0, 0]
    else {
      axis = Vector3{from.z, 0.0f, -from.x};
    }

    axis = Normalize(axis);
    return MakeRotateAxisAngle(axis, 3.14159265359f); // π
  }

  // 通常の場合：回転軸を外積で計算
  Vector3 axis = Cross(from, to);
  float axisLength =
      std::sqrtf(axis.x * axis.x + axis.y * axis.y + axis.z * axis.z);

  // 外積の長さがほぼ0の場合（平行なベクトル）
  if (axisLength < 0.0001f) {
    return MakeIdentity4x4();
  }

  axis = Normalize(axis);
  float angle = std::acosf(cosAngle);

  return MakeRotateAxisAngle(axis, angle);
}
