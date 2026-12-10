#include "./objects.h"
box::box(vec2 pos, vec2 dimen) : placebleObject(pos, 0, 0.5f * dimen) {
  if (sp == nullptr) {
    sp = new shader("src/vertex.vert", "src/boxFrag.frag");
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
void box::Draw(float dT) {
  sp->use();
  glBindVertexArray(VAO);
  glUniformMatrix3fv(transformUni, 1, GL_TRUE, finalTransform().getPtr());
  glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
}
