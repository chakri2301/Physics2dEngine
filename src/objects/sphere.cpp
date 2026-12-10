#include "../math/math.h"
#include "./objects.h"
#include <cmath>
void circle::edgeCollide() {
  vec2 pos = getPosition();
  vec2 scale = getScale();
  scale = 0.5f * scale;
  if (pos.x + scale.x > 1.0f) {
    velocity.x = -std::fabs(velocity.x);
  }
  if (pos.x - scale.x < -1.0f) {
    velocity.x = std::fabs(velocity.x);
  }
  if (pos.y + scale.y > 1.0f) {
      velocity.y = -std::fabs(velocity.y);
  }
  if (pos.y - scale.y < -1.0f) {
    velocity.y = std::fabs(velocity.y);
  }
}
void circle::collide(circle &c2) {
  vec2 pos1 = getPosition();
  vec2 pos2 = c2.getPosition();
  float d = scaleX();
  if ((pos1 - pos2).mag() <= d) {
    vec2 collP = (0.5f * pos1 + 0.5f * pos2);
    vec2 normal = (pos1 - pos2).unitVec();
    vec2 p1 = collP + (d / 2) * normal;
    setPosition(p1.x, p1.y);
    vec2 p2 = collP - (d / 2) * normal;
    c2.setPosition(p2.x, p2.y);
    vec2 v1Normal = dot(velocity, normal) * normal;
    vec2 v2Normal = dot(c2.velocity, normal) * normal;
    velocity = (velocity - v1Normal) + v2Normal;
    c2.velocity = (c2.velocity - v2Normal) + v1Normal;
  }
}
void circle::update(float dT) {
  translate(dT * velocity);
  velocity += vec2(0, G_ACC * dT);
}
circle::circle(vec2 pos, float radius) : placebleObject(pos, 0, radius / 2) {
  if (sp == nullptr) {
    sp = new shader("src/vertex.vert", "src/fragment.frag");
    transformUni = glGetUniformLocation(sp->getID(), "transform");
    // std::cout << "transformUni " << transformUni << "\n";
    // std::cout << "spID " << sp->getID() << "\n";
  }
  glGenBuffers(1, &VBO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);                                        // Bind buffer
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); // Copydata

  glGenVertexArrays(1, &VAO);
  glBindVertexArray(VAO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO); // Bind buffer
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(2 * sizeof(float)));
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
}
void circle::Draw(float dT) {
  update(dT);
  sp->use();
  glBindVertexArray(VAO);
  glUniformMatrix3fv(transformUni, 1, GL_TRUE, finalTransform().getPtr());
  glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
}
