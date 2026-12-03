#include <glad/glad.h> 
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "graphics/shader.h"
#include "world/terrain.h"

#include <iostream>

using namespace std;

int main() {
    if (!glfwInit()) {
        cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

    GLFWwindow *window = glfwCreateWindow(1280, 720, "OpenGL Test Program", nullptr, nullptr);

    if (!window) {
        cerr << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        cerr << "Failed to initialize GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    int width, height; 
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    cout << "OpenGL Version: " << glGetString(GL_VERSION) << "\n";

    // Create shader program
    Shader shader(
        "shaders/basic.vert",
        "shaders/basic.frag"
    );

    Shader wireframe(
        "shaders/basic.vert",
        "shaders/wireframe.frag"
    );

    Terrain terrain;

    // Camera View Matrix
    glm::mat4 view = glm::lookAt(
        glm::vec3(0.0f, 8.0f, 15.0f),
        glm::vec3(0.0f, -2.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );

    while (!glfwWindowShouldClose(window)) {
        // Clear screen
        glClearColor(0.025f, 0.025f, 0.06f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Perspective Projection
        glfwGetFramebufferSize(window, &width, &height);

        if (height == 0) {
            glfwPollEvents();
            continue;
        }

        glm::mat4 projection = glm::perspective(
            glm::radians(45.0f),
            static_cast<float>(width) / height,
            0.1f,
            100.0f
        );

        terrain.render(shader, wireframe, view, projection);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Cleanup
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
