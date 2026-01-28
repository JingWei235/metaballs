#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>

#include <vector>

#include "marchSquare.h"
#include "glm\gtc\matrix_transform.hpp"

// Vertex shader source code
const char* vertexShaderSource = R"(
#version 330 core
layout(location = 0) in vec3 aPos;

void main() {
    gl_Position = vec4(aPos, 1.0);
}
)";

// Fragment shader source code
const char* fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;

void main() {
    FragColor = vec4(1.0, 0.5, 0.2, 1.0);  // Orange
}
)";
void AddGrid(std::vector<glm::vec3>& squareMarchBuffer, unsigned width, unsigned height, unsigned grid_width, unsigned grid_height, unsigned grid_step);

int main() {
  // Initialize GLFW
  if (!glfwInit()) {
    std::cerr << "Failed to initialize GLFW\n";
    return -1;
  }

  // Set OpenGL version to 3.3 and use the core profile
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  unsigned width = 800;
  unsigned height = 600;
  // Create a windowed mode window and OpenGL context
  GLFWwindow* window = glfwCreateWindow(width, height, "Metaball 2D", NULL, NULL);
  if (!window) {
    std::cerr << "Failed to create GLFW window\n";
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);

  // Initialize GLEW
  glewExperimental = GL_TRUE; // Needed for core profile
  if (glewInit() != GLEW_OK) {
    std::cerr << "Failed to initialize GLEW\n";
    return -1;
  }

  // Create and bind Vertex Array Object
  GLuint VAO;
  glGenVertexArrays(1, &VAO);
  glBindVertexArray(VAO);

  // Create and bind Vertex Buffer Object
  GLuint VBO;
  glGenBuffers(1, &VBO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  //glBufferData(GL_ARRAY_BUFFER, squareMarchBuffer.size() * sizeof(glm::vec3), squareMarchBuffer.data(), GL_STATIC_DRAW);

  // Vertex attribute
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
  glEnableVertexAttribArray(0);

  // Create Vertex Shader
  GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
  glCompileShader(vertexShader);

  // Create Fragment Shader
  GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
  glCompileShader(fragmentShader);

  // Link shaders into a program
  GLuint shaderProgram = glCreateProgram();
  glAttachShader(shaderProgram, vertexShader);
  glAttachShader(shaderProgram, fragmentShader);
  glLinkProgram(shaderProgram);

  // Delete shaders (no longer needed once linked)
  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);


  // Define triangle vertices
  float vertices[] = {
       0.0f,  0.5f, 0.0f, // Top
      -0.5f, -0.5f, 0.0f, // Bottom-left
       0.5f, -0.5f, 0.0f  // Bottom-right
  };

  // Circle equation
  // Distance from center - radius of circle
  // if > 0, outside of circle.
  // if < 0, inside of circle

  // Sphere equation - same as circle

  unsigned grid_width = 40;
  unsigned grid_step = width / grid_width;
  unsigned grid_height = height / grid_step;

  std::vector<std::vector<MarchSquare>> squareMarchData{};
  squareMarchData.resize(grid_height);
  for (auto& vec : squareMarchData) {
    vec.resize(grid_width);
  }
  for (int row = 0; row < grid_height; ++row) {
    for (int col = 0; col < grid_width; ++col) {
      squareMarchData[row][col].corners[0] = glm::vec3(col * grid_step, (row + 1) * grid_step, 0); // top left
      squareMarchData[row][col].corners[1] = glm::vec3((col + 1) * grid_step, (row + 1) * grid_step, 0); // top right
      squareMarchData[row][col].corners[2] = glm::vec3(col * grid_step, row * grid_step, 0); // bottom left
      squareMarchData[row][col].corners[3] = glm::vec3((col + 1) * grid_step, row * grid_step, 0); // bottom right
    }
  }

  std::vector<glm::vec3> squareMarchBuffer;
  glm::mat4 projectionMatrix = glm::ortho(0.f, static_cast<float>(width), 0.f, static_cast<float>(height));

  // Main loop
  while (!glfwWindowShouldClose(window)) {
    // Clear the screen
    glClear(GL_COLOR_BUFFER_BIT);

    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);
    ypos = -ypos + height;
    std::cout << "xpos: " << xpos << ", ypos: " << ypos << "\n";

    squareMarchBuffer.clear();

    MarchSquare::Equation = [&window, &xpos, &ypos](glm::vec3 corner) -> float {
      const glm::vec3 CIRCLE1_POS{ xpos, ypos, 0 };
      const glm::vec3 CIRCLE2_POS{ 600, 300, 0 };
      const float CIRCLE1_RADIUS{ 100 };
      const float CIRCLE2_RADIUS{ 150 };

      return (CIRCLE1_RADIUS * CIRCLE1_RADIUS) / ((corner.x - CIRCLE1_POS.x) * (corner.x - CIRCLE1_POS.x) + (corner.y - CIRCLE1_POS.y) * (corner.y - CIRCLE1_POS.y)) +
        (CIRCLE2_RADIUS * CIRCLE2_RADIUS) / ((corner.x - CIRCLE2_POS.x) * (corner.x - CIRCLE2_POS.x) + (corner.y - CIRCLE2_POS.y) * (corner.y - CIRCLE2_POS.y)) +
        -1;
      };

    #pragma omp parallel for
    for (int row = 0; row < grid_height; ++row) {
      for (int col = 0; col < grid_width; ++col) {
        squareMarchData[row][col].GenerateLinePoints(squareMarchBuffer);
      }
    }

    for (auto& pos : squareMarchBuffer) {
      pos = projectionMatrix * glm::vec4(pos, 1);
    }

    //AddGrid(squareMarchBuffer, width, height, grid_width, grid_height, grid_step);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, squareMarchBuffer.size() * sizeof(glm::vec3), squareMarchBuffer.data(), GL_DYNAMIC_DRAW);

    // Use the shader program and draw the triangle
    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);
    glDrawArrays(GL_LINES, 0, static_cast<GLsizei>(squareMarchBuffer.size() * 3));

    // Swap front and back buffers and poll for events
    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  // Cleanup
  glDeleteVertexArrays(1, &VAO);
  glDeleteBuffers(1, &VBO);
  glDeleteProgram(shaderProgram);
  glfwDestroyWindow(window);
  glfwTerminate();

  return 0;
}

void AddGrid(std::vector<glm::vec3>& squareMarchBuffer, unsigned width, unsigned height, unsigned grid_width, unsigned grid_height, unsigned grid_step) {
  // just adds vertices for the grid
  for (unsigned w = 0; w < grid_width; w++) {
    for (unsigned h = 0; h < grid_height; h++) {
      squareMarchBuffer.push_back(
        glm::vec3{
          static_cast<float>(w * grid_step) / width * 2 - 1,
          static_cast<float>(h * grid_step) / height * 2 - 1,
          0
        });

      squareMarchBuffer.push_back(
        glm::vec3{
          static_cast<float>((w + 1) * grid_step) / width * 2 - 1,
          static_cast<float>((h)*grid_step) / height * 2 - 1,
          0
        });

      squareMarchBuffer.push_back(
        glm::vec3{
          static_cast<float>(w * grid_step) / width * 2 - 1,
          static_cast<float>(h * grid_step) / height * 2 - 1,
          0
        });

      squareMarchBuffer.push_back(
        glm::vec3{
          static_cast<float>((w)*grid_step) / width * 2 - 1,
          static_cast<float>((h + 1) * grid_step) / height * 2 - 1,
          0
        });
    }
  }
}
