#include "../math/math.h"
#include "./objects.h"
void circle::collide() {
  vec2 pos = getPosition();
  vec2 scale =  getScale();
  scale = 0.5f * scale;
  if (pos.x + scale.x > 1.0f || pos.x - scale.x < -1.0f) {
    velocity.x *= -1;
  }
  if (pos.y + scale.y > 1.0f || pos.y - scale.y < -1.0f) {
    velocity.y *= -1;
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
