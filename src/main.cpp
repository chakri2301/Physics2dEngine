#include "../include/glad/glad.h"
#include "math/math.h"
#include "objects/objects.h"
#include <GLFW/glfw3.h>
#include <cstddef>
#include <iostream>

void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void processInput(GLFWwindow *window, float dT, circle &s1);
float prevTime = 0;
float fpsCounter = 0;
int main() {
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  // glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
  GLFWwindow *window = glfwCreateWindow(800, 800, "PhysicsEngine", NULL, NULL);
  if (window == NULL) {
    std::cout << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "Failed to initialize GLAD" << std::endl;
    return -1;
  }
  glViewport(0, 0, 800, 800);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

  glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
  circle s1(vec2(0, 0), 0.5);
  circle s2(vec2(0.5, 0), 0.5);
  circle s3(vec2(-0.5, 0), 0.5);
  // box b1(vec2(0, 0), vec2(2, 0.5));
  std::cout << "\'Q\' To Quit\n";

  prevTime = glfwGetTime();
  while (!glfwWindowShouldClose(window)) {
    float delta = glfwGetTime() - prevTime;
    prevTime += delta;
    processInput(window, delta, s1);
    glClear(GL_COLOR_BUFFER_BIT);
    s1.edgeCollide();
    s2.edgeCollide();
    s3.edgeCollide();
    s1.collide(s2);
    s1.collide(s3);
    s3.collide(s2);
    s1.Draw(delta);
    s2.Draw(delta);
    s3.Draw(delta);
    fpsCounter += delta;
    if (fpsCounter > 2) {
      fpsCounter = 0;
      std::cout << 1 / delta << "\n";
    }
    // b1.Draw(delta);
    glfwSwapBuffers(window);
    glfwPollEvents();
  }
  glfwTerminate();
  return 0;
}
void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
  glViewport(0, 0, width, height);
}
void processInput(GLFWwindow *window, float dT, circle &s1) {
  if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, GLFW_TRUE);
  } else if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
    s1.velocity = vec2(s1.velocity.x, 1.0f);
  } else if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
    s1.velocity = vec2(s1.velocity.x, -1.0f);
  } else if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
    s1.velocity = vec2(-1.0f, s1.velocity.y);
  } else if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
    s1.velocity = vec2(1.0f, s1.velocity.y);
  }
}
