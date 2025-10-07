// Nama: Helmi Putra Noor Pratama
// NIM: 2304130043
// Tugas Shuriken Berputar dengan Interpolasi dan Tekstur

#include <iostream>
#include <cmath>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

void framebuffer_size_callback(GLFWwindow *window, int width, int height);

const char *vertexShaderSource = R"glsl(
    #version 330 core
    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec3 aColor;
    layout (location = 2) in vec2 aTexCoord;

    out vec3 ourColor;
    out vec2 TexCoord;

    uniform mat4 model;

    void main()
    {
       gl_Position = model * vec4(aPos, 1.0);
       ourColor = aColor;
       TexCoord = aTexCoord;
    }
)glsl";

const char *fragmentShaderSource = R"glsl(
    #version 330 core
    out vec4 FragColor;

    in vec3 ourColor;
    in vec2 TexCoord;

    uniform sampler2D myTexture;

    void main()
    {
       // Mengalikan warna tekstur dengan warna gradasi dari vertex
       FragColor = texture(myTexture, TexCoord) * vec4(ourColor, 1.0);
    }
)glsl";

int main()
{
  if (!glfwInit())
  {
    std::cout << "Failed to initialize GLFW" << std::endl;
    return -1;
  }

  glfwWindowHint(GLFW_SAMPLES, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_TRANSPARENT_FRAMEBUFFER, GLFW_TRUE);

  GLFWwindow *window = glfwCreateWindow(800, 600, "Shuriken Berputar - Helmi (2304130043)", NULL, NULL);
  if (window == NULL)
  {
    std::cout << "Failed to open GLFW window" << std::endl;
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
  {
    std::cout << "Failed to initialize GLAD" << std::endl;
    return -1;
  }

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
  glCompileShader(vertexShader);

  unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
  glCompileShader(fragmentShader);

  unsigned int shaderProgram = glCreateProgram();
  glAttachShader(shaderProgram, vertexShader);
  glAttachShader(shaderProgram, fragmentShader);
  glLinkProgram(shaderProgram);
  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);

  // --- Data Vertex (Geometri & Gradasi dari Anda, ditambah Koordinat Tekstur) ---
  const float biru_tua[] = {0.0f, 0.1f, 0.4f};
  const float biru_muda[] = {0.6f, 0.8f, 1.0f};

  // Format: Posisi (x, y, z), Warna (r, g, b), Tekstur (u, v)
  // Total 8 float per vertex
  float vertices[] = {
      // Posisi           // Warna                      // Koordinat Tekstur
      // Titik Pusat (Biru Muda / Terang)
      0.0f, 0.0f, 0.0f, biru_muda[0], biru_muda[1], biru_muda[2], 0.5f, 0.5f,

      // Titik-titik di sekeliling (Biru Tua / Gelap)
      0.0f, 0.6f, 0.0f, biru_tua[0], biru_tua[1], biru_tua[2], 0.5f, 1.0f,   // Atas
      0.2f, 0.2f, 0.0f, biru_tua[0], biru_tua[1], biru_tua[2], 0.6f, 0.6f,   // Lekukan kanan atas
      0.6f, 0.0f, 0.0f, biru_tua[0], biru_tua[1], biru_tua[2], 1.0f, 0.5f,   // Kanan
      0.2f, -0.2f, 0.0f, biru_tua[0], biru_tua[1], biru_tua[2], 0.6f, 0.4f,  // Lekukan kanan bawah
      0.0f, -0.6f, 0.0f, biru_tua[0], biru_tua[1], biru_tua[2], 0.5f, 0.0f,  // Bawah
      -0.2f, -0.2f, 0.0f, biru_tua[0], biru_tua[1], biru_tua[2], 0.4f, 0.4f, // Lekukan kiri bawah
      -0.6f, 0.0f, 0.0f, biru_tua[0], biru_tua[1], biru_tua[2], 0.0f, 0.5f,  // Kiri
      -0.2f, 0.2f, 0.0f, biru_tua[0], biru_tua[1], biru_tua[2], 0.4f, 0.6f,  // Lekukan kiri atas
      0.0f, 0.6f, 0.0f, biru_tua[0], biru_tua[1], biru_tua[2], 0.5f, 1.0f    // Kembali ke titik atas untuk menutup
  };

  unsigned int VBO, VAO;
  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &VBO);

  glBindVertexArray(VAO);

  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  // --- Atribut Vertex (Stride dan Pointer disesuaikan) ---
  // Stride sekarang 8 * sizeof(float)
  // Posisi (location = 0)
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  // Warna (location = 1)
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  // Koordinat Tekstur (location = 2) - INI BARU
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(6 * sizeof(float)));
  glEnableVertexAttribArray(2);

  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);

  // --- Pemuatan Tekstur  ---
  unsigned int texture;
  glGenTextures(1, &texture);
  glBindTexture(GL_TEXTURE_2D, texture);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  int width, height, nrChannels;
  stbi_set_flip_vertically_on_load(true);
  const char *texturePath = "D:/OpenGLShurikenTexture/resources/texturekayu.png";
  unsigned char *data = stbi_load(texturePath, &width, &height, &nrChannels, 0);
  if (data)
  {
    GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
  }
  else
  {
    std::cout << "Failed to load texture at path: " << texturePath << std::endl;
  }
  stbi_image_free(data);

  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

  // --- Render Loop (Ditambah logika rotasi) ---
  while (!glfwWindowShouldClose(window))
  {
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(shaderProgram);

    // --- Logika Rotasi  ---
    glm::mat4 model = glm::mat4(1.0f);
    float angle = (float)glfwGetTime() * 150.0f;                                  // Kecepatan rotasi
    model = glm::rotate(model, glm::radians(angle), glm::vec3(0.0f, 0.0f, 1.0f)); // Sumbu Z

    unsigned int modelLoc = glGetUniformLocation(shaderProgram, "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

    // Aktifkan dan bind tekstur
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);

    // Gambar shuriken
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 10); // Menggunakan metode gambar

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glDeleteVertexArrays(1, &VAO);
  glDeleteBuffers(1, &VBO);
  glDeleteProgram(shaderProgram);

  glfwTerminate();
  return 0;
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
  glViewport(0, 0, width, height);
}