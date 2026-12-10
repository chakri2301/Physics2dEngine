#ifndef OBJECT_H
#define OBJECT_H
#include "../math/math.h"
class object {};
class placebleObject : object {
  matrix3 posAndScale{1};
  matrix3 rotation{1}; // det(rotation) = 1
public:
  placebleObject(vec2 position, float angle) {
    setPosition(position.x, position.y);
    setRotation(angle);
  }
  placebleObject(vec2 position, float angle, vec2 scale) {
    setPosition(position.x, position.y);
    setRotation(angle);
    setScale(scale.x, scale.y);
  }
  placebleObject(vec2 position, float angle, float scale) {
    setPosition(position.x, position.y);
    setRotation(angle);
    setScale(scale, scale);
  }
  inline vec2 forward() { return vec2(rotation.M[0], -rotation.M[1]); }
  inline float scaleX() { return posAndScale.M[0]; }
  inline float scaleY() { return posAndScale.M[4]; }
  inline vec2 getScale(){
      return vec2(posAndScale.M[0], posAndScale.M[4]);
  }
  inline vec2 getPosition(){
    return vec2(posAndScale.M[2], posAndScale.M[5]);
  }
  virtual void setRotation(float angle) {
    rotation.M[0] = std::cos(angle);
    rotation.M[4] = rotation.M[0];

    rotation.M[3] = std::sin(angle);
    rotation.M[1] = -rotation.M[3];
  }
  virtual void rotate(float angle) {
    matrix3 rotMat(1);
    rotMat.M[0] = std::cos(angle);
    rotMat.M[4] = rotMat.M[0];

    rotMat.M[3] = std::sin(angle);
    rotMat.M[1] = -rotMat.M[3];

    rotation = rotMat * rotation;
  }
  inline virtual void translate(float xVal, float yVal) {
    posAndScale.M[2] += xVal;
    posAndScale.M[5] += yVal;
  }
  inline virtual void translate(vec2 dS) {
    posAndScale.M[2] += dS.x;
    posAndScale.M[5] += dS.y;
  }
  inline virtual void setPosition(float xVal, float yVal) {
    posAndScale.M[2] = xVal;
    posAndScale.M[5] = yVal;
  }
  inline virtual void setPosition(vec2& pos) {
    posAndScale.M[2] = pos.x;
    posAndScale.M[5] = pos.y;
  }
  inline matrix3 finalTransform() { return posAndScale * rotation; }
  inline virtual void setScale(float xScale, float yScale) {
    posAndScale.M[0] = xScale;
    posAndScale.M[4] = yScale;
  }
  inline virtual void scaleBy(float xScale, float yScale) {
    posAndScale.M[0] *= xScale;
    posAndScale.M[4] *= yScale;
  }
};
#endif
