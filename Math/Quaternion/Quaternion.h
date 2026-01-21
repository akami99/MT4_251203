#pragma once

#include "../MathTypes.h"

class Quaternion {
public:
  float x;
  float y;
  float z;
  float w;

public: // コンストラクタ
  // デフォルトコンストラクタ（単位Quaternionを生成）
  Quaternion() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {}
  // 引数付きコンストラクタ
  Quaternion(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

public: // メンバ関数
  /// --- 生成・変換 ---
  // 共役Quaternionの生成
  Quaternion Conjugate() const;
  // Quaternionのノルム（大きさ）を計算
  float Norm() const;
  // Quaternionの正規化
  Quaternion Normalize() const;
  // 逆Quaternionの生成
  Quaternion Inverse() const;

  /// --- 回転関連 ---
  // 回転行列への変換
  Matrix4x4 ToRotateMatrix4x4() const;
  // ベクトルの回転
  Vector3 RotateVector(const Vector3 &v) const;

public: // 静的メンバ関数
  // 名前付きの積の関数（static）
  static Quaternion Multiply(const Quaternion &lhs, const Quaternion &rhs);
  // 単位Quaternionの生成
  static Quaternion Identity();
  // 任意軸回転Quaternionの生成
  static Quaternion MakeRotateAxisAngle(const Vector3 &axis, float angle);
  // 球場線形補間
  static Quaternion Slerp(const Quaternion &q1, const Quaternion &q2, float t);

public: // 演算子オーバーロード
        // Quaternionの積 (Hamilton Product)
  Quaternion operator*(const Quaternion &q) const {
    return Quaternion{w * q.x + x * q.w + y * q.z - z * q.y,  // x成分
                      w * q.y - x * q.z + y * q.w + z * q.x,  // y成分
                      w * q.z + x * q.y - y * q.x + z * q.w,  // z成分
                      w * q.w - x * q.x - y * q.y - z * q.z}; // w成分
  }
  Quaternion &operator*=(const Quaternion &q) {
    *this = *this * q;
    return *this;
  }
  // Quaternionの和
  Quaternion operator+(const Quaternion &q) const {
    return Quaternion{x + q.x, y + q.y, z + q.z, w + q.w};
  }
  Quaternion &operator+=(const Quaternion &q) {
    *this = *this + q;
    return *this;
  }
  // Quaternionのスカラー倍
  Quaternion operator*(float scalar) const {
    return Quaternion{x * scalar, y * scalar, z * scalar, w * scalar};
  }
  Quaternion &operator*=(float scalar) {
    *this = *this * scalar;
    return *this;
  }
  // Quaternionのスカラー除算
  Quaternion operator/(float scalar) const {
    return Quaternion{x / scalar, y / scalar, z / scalar, w / scalar};
  }
  Quaternion &operator/=(float scalar) {
    *this = *this / scalar;
    return *this;
  }
  // Quaternionの等価比較
  bool operator==(const Quaternion &q) const {
    return (x == q.x && y == q.y && z == q.z && w == q.w);
  }
  // Quaternionの非等価比較
  bool operator!=(const Quaternion &q) const {
    return !(*this == q); }
  // Quaternionの負値
  Quaternion operator-() const {
    return Quaternion{-x, -y, -z, -w}; }
  // Quaternionの差
  Quaternion operator-(const Quaternion &q) const {
    return Quaternion{x - q.x, y - q.y, z - q.z, w - q.w};
  }
  Quaternion &operator-=(const Quaternion &q) {
    *this = *this - q;
    return *this;
  }
  // Quaternionのスカラー加算
  Quaternion operator+(float scalar) const {
    return Quaternion{x + scalar, y + scalar, z + scalar, w + scalar};
  }
  Quaternion &operator+=(float scalar) {
    *this = *this + scalar;
    return *this;
  }
  // Quaternionのスカラー減算
  Quaternion operator-(float scalar) const {
    return Quaternion{x - scalar, y - scalar, z - scalar, w - scalar};
  }
  Quaternion &operator-=(float scalar) {
    *this = *this - scalar;
    return *this;
  }
};
