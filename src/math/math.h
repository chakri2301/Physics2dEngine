#ifndef MATH_H
#define MATH_H
#include <cmath>
#include <iostream>
class vec2 {
public:
  float x;
  float y;

  vec2(float x, float y) : x{x}, y{y} {};
  float magSq() const { return x * x + y * y; }
  float mag() const { return std::sqrt(magSq()); }
  vec2 unitVec() {
    float m = mag();
    if (mag() <= 0) {
      return vec2(0, 0);
    }
    return vec2(x / m, y / m);
  }
};
const float PI = 3.14159265359;
class matrix3 {
public:
  float M[9];
  matrix3(int n) {
    if (n == 1) {
      for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
          if (i == j) {
            M[i * 3 + j] = 1.0f;
          } else {
            M[i * 3 + j] = 0.0f;
          }
        }
      }
    } else if (n == 0) {
      for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
          M[i * 3 + j] = 0.0f;
        }
      }
    }
  }
  void operateOn(vec2 &vec) {
    float newX = M[0] * vec.x + M[1] * vec.y + M[2];
    vec.y = M[3] * vec.x + M[4] * vec.y + M[5];
    vec.x = newX;
  }
  float *getPtr() { return M; }
  void print() const {
    std::cout << "\n[\n";
    std::cout << M[0] << "   " << M[1] << "   " << M[2] << "\n";
    std::cout << M[3] << "   " << M[4] << "   " << M[5] << "\n";
    std::cout << M[6] << "   " << M[7] << "   " << M[8] << "\n";
    std::cout << "]\n";
  }
  matrix3 &operator*=(matrix3 &mat2) {
    float tmp[9];
    for (int i = 0; i < 9; i++) {
      tmp[i] = 0.0f;
    }
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        for (int k = 0; k < 3; k++) {
          tmp[i * 3 + k] += M[i * 3 + j] * mat2.M[i * 3 + k];
        }
      }
    }
    for (int i = 0; i < 9; i++) {
      M[i] = tmp[i];
    }
    return *this;
  }
  matrix3 operator*(matrix3 &mat2) {
    matrix3 tmp(0);
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        for (int k = 0; k < 3; k++) {
          tmp.M[i * 3 + k] += M[i * 3 + j] * mat2.M[j * 3 + k];
        }
      }
    }
    return tmp;
  }
};
inline float degToRad(float val) { return val * PI / 180; }
inline float randomFloat() { return (float)std::rand() / (RAND_MAX + 1.0); }
inline float randomFloat(float min, float max) {
  return min + (max - min) * (float)std::rand() / (RAND_MAX + 1.0);
}
inline vec2 operator*(float mul, vec2 &v1) {
  return vec2(v1.x * mul, v1.y * mul);
}
inline vec2 &operator+=(vec2 &v, const vec2 &inc) {
  v.x += inc.x;
  v.y += inc.y;
  return v;
}
inline vec2 operator+(const vec2 &inc, const vec2 &v) {
  return vec2(v.x + inc.x, v.y + inc.y);
}
inline vec2 operator-(const vec2 &v, const vec2 &inc) {
  return vec2(v.x - inc.x, v.y - inc.y);
}
inline float dot(vec2 &v1, vec2 &v2) {
  return v1.x * v2.x + v1.y * v2.y;
}
#endif
