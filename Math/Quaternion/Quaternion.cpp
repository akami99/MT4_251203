#include "Quaternion.h"

#include <cmath>

// Quaternionの積 (Hamilton Product)
Quaternion Quaternion::operator*(const Quaternion &q) const {
  return Quaternion{w * q.x + x * q.w + y * q.z - z * q.y,  // x成分
                    w * q.y - x * q.z + y * q.w + z * q.x,  // y成分
                    w * q.z + x * q.y - y * q.x + z * q.w,  // z成分
                    w * q.w - x * q.x - y * q.y - z * q.z}; // w成分
}

// 名前付きの積の関数（static）
Quaternion Quaternion::Multiply(const Quaternion &lhs, const Quaternion &rhs) {
  return lhs * rhs;
}

// 単位Quaternionの生成(e = 1 + 0i + 0j + 0k)
Quaternion Quaternion::Identity() { return Quaternion{0.0f, 0.0f, 0.0f, 1.0f}; }

// 共役Quaternionの生成(虚部を反転させる)
Quaternion Quaternion::Conjugate() const { return Quaternion{-x, -y, -z, w}; }

// Quaternionのノルム（大きさ）を計算(各要素の2乗の和の平方根)
float Quaternion::Norm() const {
  return std::sqrtf(x * x + y * y + z * z + w * w);
}

// Quaternionの正規化(自分自身をノルムで割る)
Quaternion Quaternion::Normalize() const {
  float n = Norm();
  if (n > 0.0f) {
    float invN = 1.0f / n;
    return Quaternion{x * invN, y * invN, z * invN, w * invN};
  }
  return Identity(); // ノルムが0の場合は単位Quaternionを返す
}

// 逆Quaternionの生成(共役 / ノルムの2乗)
Quaternion Quaternion::Inverse() const {
  float n = Norm();
  float nSquared = n * n;

  if (nSquared > 0.0f) {
    Quaternion conj = Conjugate();
    float invNSq = 1.0f / nSquared;
    return Quaternion{conj.x * invNSq, conj.y * invNSq, conj.z * invNSq,
                      conj.w * invNSq};
  }
  return Identity(); // ノルムが0の場合は単位Quaternionを返す
}

// 任意軸回転Quaternionの生成
Quaternion Quaternion::MakeRotateAxisAngle(const Vector3 &axis, float angle) {
    float halfAngle = angle * 0.5f;
  float sinHalfAngle = std::sinf(halfAngle);
  float cosHalfAngle = std::cosf(halfAngle);
  return Quaternion{axis.x * sinHalfAngle, axis.y * sinHalfAngle,
                    axis.z * sinHalfAngle, cosHalfAngle};
}

// ベクトルをQuaternionで回転させた場合のベクトルを求める
Vector3 Quaternion::RotateVector(const Vector3 &v) const { 
    Quaternion vecQuat{v.x, v.y, v.z, 0.0f};
  Quaternion resultQuat = (*this) * vecQuat * this->Inverse();
    return Vector3{resultQuat.x, resultQuat.y, resultQuat.z};

}

// Quaternionから回転行列への変換
Matrix4x4 Quaternion::ToRotateMatrix4x4() const { 
    Matrix4x4 mat{};
    mat.m[0][0] = 1.0f - 2.0f * (y * y + z * z);
    mat.m[0][1] = 2.0f * (x * y + w * z);
    mat.m[0][2] = 2.0f * (x * z - w * y);
    mat.m[0][3] = 0.0f;
    mat.m[1][0] = 2.0f * (x * y - w * z);
    mat.m[1][1] = 1.0f - 2.0f * (x * x + z * z);
    mat.m[1][2] = 2.0f * (y * z + w * x);
    mat.m[1][3] = 0.0f;
    mat.m[2][0] = 2.0f * (x * z + w * y);
    mat.m[2][1] = 2.0f * (y * z - w * x);
    mat.m[2][2] = 1.0f - 2.0f * (x * x + y * y);
    mat.m[2][3] = 0.0f;
    mat.m[3][0] = 0.0f;
    mat.m[3][1] = 0.0f;
    mat.m[3][2] = 0.0f;
    mat.m[3][3] = 1.0f;
    return mat;
}
