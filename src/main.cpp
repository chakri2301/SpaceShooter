#include "../include/glad/glad.h"
#include "./lib/shader.h"
#include "lib/math.h"
#include <GLFW/glfw3.h>
#include <iostream>
#define W_WIDTH 800
#define W_HEIGHT 800
void framebufferSizeCallback(GLFWwindow *window, int width, int height);
void movePlayer(GLFWwindow *window, matrix3 &m, matrix3 &rotation, double dt,
                float speed);
void rotatePlayer(GLFWwindow *window, matrix3 &m, double dt, float speed);
double timeElapsed = 0;
void processInput(GLFWwindow *window);
int main() {
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  GLFWwindow *window =
      glfwCreateWindow(W_WIDTH, W_HEIGHT, "CarGame", NULL, NULL);
  if (window == NULL) {
    std::cout << "GLFW window Was not created" << "\n";
    glfwTerminate();
    return -1;
  }

  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "Failed to initialize GLAD" << std::endl;
    return -1;
  }
  glViewport(0, 0, 800, 800);
  float vertices[] = {
      0.25,  0.5,  /**/ 1.0, 0.0, 0.0, //
      0.0,   0.5,  /**/ 1.0, 0.0, 0.0, //
      0.25,  -0.5, /**/ 1.0, 0.0, 0.0, //

      -0.25, 0.5,  /**/ 1.0, 0.0, 0.0, //
      0.0,   0.5,  /**/ 1.0, 0.0, 0.0, //
      -0.25, -0.5, /**/ 1.0, 0.0, 0.0, //

      -0.25, -0.5, /**/ 0.0, 1.0, 0.0, //
      0.0,   0.5,  /**/ 0.0, 1.0, 0.0, //
      0.25,  -0.5, /**/ 0.0, 1.0, 0.0, //
  };

  unsigned int VBO;
  glGenBuffers(1, &VBO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  unsigned int VAO;
  glGenVertexArrays(1, &VAO);
  glBindVertexArray(VAO);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float),
                        (void *)(2 * sizeof(float)));
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);

  matrix3 transform(1);
  matrix3 rotate(1); // always unit vectprs
  transform.scale(0.1, 0.1);
  transform.print();
  shader shaderProgram("src/shader/vertex1.vs", "src/shader/fragment1.glsl");
  unsigned int transUniLoc =
      glGetUniformLocation(shaderProgram.getID(), "transform");
  shaderProgram.use();
  glClearColor(0.2, 0.2, 0.2, 1.0);
  while (!glfwWindowShouldClose(window)) {
    system("clear");
    processInput(window);
    glClear(GL_COLOR_BUFFER_BIT);
    double deltaTime = glfwGetTime() - timeElapsed;
    timeElapsed = glfwGetTime();
    rotatePlayer(window, rotate, deltaTime, 5.0f);
    movePlayer(window, transform, rotate, deltaTime, 1.0f);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    matrix3 finalTransform = transform * rotate;
    std::cout << "Final\n";
    finalTransform.print();
    std::cout << "Transform\n";
    transform.print();
    std::cout << "Rotation\n";
    rotate.print();
    glUniformMatrix3fv(transUniLoc, 1, GL_TRUE, finalTransform.getPtr());
    glDrawArrays(GL_TRIANGLES, 0, 9);
    std::cout<<"\nFrameRate:" << 1/deltaTime << "\n";
    glfwSwapBuffers(window);
    glfwPollEvents();
  }
  glfwTerminate();
  std::cout << "Hello World2\n";
}
void processInput(GLFWwindow *window) {
  if (glfwGetKey(window, GLFW_KEY_Q)) {
    glfwSetWindowShouldClose(window, GL_TRUE);
  }
}
void movePlayer(GLFWwindow *window, matrix3 &m, matrix3 &rotation, double dt,
                float speed) {
  vec2 dir(0, 1);
  rotation.operateOn(dir);
  if (glfwGetKey(window, GLFW_KEY_UP)) {
    m.translate(dir.x * speed * dt, dir.y * speed * dt);
  } else if (glfwGetKey(window, GLFW_KEY_DOWN)) {
    m.translate(-dir.x * speed * dt, -dir.y * speed * dt);
  }
}
void rotatePlayer(GLFWwindow *window, matrix3 &m, double dt, float speed) {
  if (glfwGetKey(window, GLFW_KEY_RIGHT)) {
    m.rotate(-speed * dt);
  } else if (glfwGetKey(window, GLFW_KEY_LEFT)) {
    m.rotate(speed * dt);
  }
}
void framebufferSizeCallback(GLFWwindow *window, int width, int height) {
  int x = (width - W_WIDTH) / 2;
  int y = (height - W_HEIGHT) / 2;
  if (x >= 0 && y >= 0) {
    glViewport(x, y, W_WIDTH, W_HEIGHT);
  }
}