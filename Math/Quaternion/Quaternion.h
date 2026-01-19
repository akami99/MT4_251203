#pragma once

#include "../MathTypes.h"

class Quaternion {
public:
  float x;
  float y;
  float z;
  float w;

public:
  // Quaternionの積
  Quaternion operator*(const Quaternion &q) const;
  // 名前付きの積の関数（static）
  static Quaternion Multiply(const Quaternion &lhs, const Quaternion &rhs);
  // 単位Quaternionの生成
  static Quaternion Identity();
  // 共役Quaternionの生成
  Quaternion Conjugate() const;
  // Quaternionのノルム（大きさ）を計算
  float Norm() const;
  // Quaternionの正規化
  Quaternion Normalize() const;
  // 逆Quaternionの生成
  Quaternion Inverse() const;
  // 任意軸回転Quaternionの生成
  static Quaternion MakeRotateAxisAngle(const Vector3 &axis, float angle);
  // ベクトルをQuaternionで回転させた場合のベクトルを求める
  Vector3 RotateVector(const Vector3 &v) const;
  // Quaternionから回転行列への変換
  Matrix4x4 ToRotateMatrix4x4() const;
};
