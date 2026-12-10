#ifndef OBJECTS_H
#define OBJECTS_H
#include "../math/math.h"
#include "../physics/object.h"
#include "../shader.h"
constexpr float G_ACC{-2.00};
class box;
class circle : public placebleObject {
  inline static shader *sp{nullptr};
  inline static const float vertices[20] = {
      0.5, -0.5, 1.0, 1.0, 0.0, //
      0.5, 0.5, 1.0, 1.0, 0.0,  //
      -0.5, 0.5, 1.0, 1.0, 0.0, //
      -0.5, -0.5, 1.0, 1.0, 1.0 //
  };
  inline static unsigned int transformUni{0};
  inline static unsigned int VAO{0};
  inline static unsigned int VBO{0};
  void update(float dT);

public:
  vec2 velocity{0, 0};
  circle(vec2 pos, float radius);
  void Draw(float dT);
  void collide(circle& c2);
  void edgeCollide();
};

class box : public placebleObject {
  inline static shader *sp{nullptr};
  inline static const float vertices[20] = {
      0.5, -0.5, 1.0, 0.0, 0.0, //
      0.5, 0.5, 0.0, 1.0, 0.0,  //
      -0.5, 0.5, 0.0, 1.0, 0.0, //
      -0.5, -0.5, 0.0, 0.0, 1.0 //
  };
  inline static unsigned int transformUni{0};
  inline static unsigned int VAO{0};
  inline static unsigned int VBO{0};

public:
  box(vec2 pos, vec2 dimen);
  void Draw(float dT);
};
#endif
