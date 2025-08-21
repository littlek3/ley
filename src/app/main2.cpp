#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "InfoSpace.h"
#include "coords.h"
#include "shader.h"
#include "renderer.h"

// ==== シェーダーソース ====
const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec2 aPos;
void main() {
    gl_Position = vec4(aPos, 0.0, 1.0);
    gl_PointSize = 10.0;
}
)";

const char* fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;
void main() {
    FragColor = vec4(1.0, 1.0, 1.0, 1.0);
}
)";

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

int main() {
    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "InfoSpace", nullptr, nullptr);
    if (!window) return -1;
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    // InfoSpace データ
    InfoSpace space;
    auto world = space.get_root();
    auto japan = space.add_region("Japan", world, GeoAABB{20.0, 46.0, 122.0, 154.0});
    auto tokyo = space.add_region("Tokyo", japan, GeoAABB{35.5, 35.9, 139.5, 139.9});
    InfoItem item;
    item.id = "item-001";
    item.location = {35.68, 139.76, 0};
    space.add_item(item);

    // 座標変換
    std::vector<float> points;
    points.push_back(lon_to_x(item.location.lon));
    points.push_back(lat_to_y(item.location.lat));

    // 描画オブジェクト
    Shader shader(vertexShaderSource, fragmentShaderSource);
    Renderer renderer;
    renderer.setPoints(points);

    // メインループ
    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shader.use();
        renderer.draw();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
}