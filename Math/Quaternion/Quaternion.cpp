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
  float nSqared = n * n;

  if (nSqared > 0.0f) {
    Quaternion conj = Conjugate();
    float invNSq = 1.0f / nSqared;
    return Quaternion{conj.x * invNSq, conj.y * invNSq, conj.z * invNSq,
                      conj.w * invNSq};
  }
  return Identity(); // ノルムが0の場合は単位Quaternionを返す
}
