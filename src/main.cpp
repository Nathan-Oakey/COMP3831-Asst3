#include <glad/glad.h> 
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "graphics/shader.h"
#include "world/terrain.h"
#include "world/platform.h"
#include "world/levelmanager/level.h"
#include "player/camera.h"
#include "player/player.h"

#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

void mouseCallback(GLFWwindow* window, double xpos, double ypos) {
    Camera* camera = static_cast<Camera*>(glfwGetWindowUserPointer(window));

    if (camera) {
        camera->processMouseMovement(xpos, ypos);
    }
}

int main() {
    // Create the application window and make its OpenGL context current
    if (!glfwInit()) {
        cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

    // Load OpenGL function pointers using GLAD
    GLFWwindow *window = glfwCreateWindow(1280, 720, "OpenGLParkour", nullptr, nullptr);

    if (!window) {
        cerr << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // Enable depth testing and alpha blending
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        cerr << "Failed to initialize GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    glEnable(GL_DEPTH_TEST);
    
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    int width, height; 
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    // Set up a fullscreen quad for the screen-space speed effect
    float quadVertices[] = {
        -1.0f, -1.0f,
        1.0f, -1.0f,
        1.0f,  1.0f,
        -1.0f, -1.0f,
        1.0f,  1.0f,
        -1.0f,  1.0f
    };

    unsigned int quadVAO, quadVBO;

    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);

    glBindVertexArray(quadVAO);

    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(quadVertices),
        quadVertices,
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0, 
        2, 
        GL_FLOAT, 
        GL_FALSE,
        2 * sizeof(float),
        (void*)0
    );
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    // Create shader programs
    Shader shader(
        "shaders/basic.vert",
        "shaders/basic.frag"
    );

    Shader wireframe(
        "shaders/basic.vert",
        "shaders/wireframe.frag"
    );

    Shader speedShader(
        "shaders/speed.vert",
        "shaders/speed.frag"
    );

    // Initialize the terrain, camera, player, and level
    Terrain terrain;

    Camera camera(glm::vec3(0.0f, 8.0f, 15.0f));

    Player player(glm::vec3(0.0f, 0.0f, 15.0f));

    Level level;

    glfwSetWindowUserPointer(window, &camera);

    // Connect mouse movement to the camera and capture the cursor
    glfwSetCursorPosCallback(window, mouseCallback);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    float deltaTime = 0.0f;
    float lastFrame = 0.0f;

    float currentFOV = 45.0f;

    while (!glfwWindowShouldClose(window)) {
        // Clear screen
        glClearColor(0.025f, 0.025f, 0.06f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Update the viewport dimensions and calculate frame time
        glfwGetFramebufferSize(window, &width, &height);

        if (height == 0) {
            glfwPollEvents();
            continue;
        }

        float currentFrame = static_cast<float>(glfwGetTime());

        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // Update player movement, physics, and collision detection
        player.update(window, deltaTime, camera.getForward(), camera.getRight(), camera.getLookDirection(), terrain, level.getPlatforms());

        // Adjust the camera's field of view based on player speed
        float speedRatio = glm::clamp(player.getSpeed() / player.getMaxSpeed(), 0.0f, 1.0f);

        float targetFOV = glm::mix(45.0f, 65.0f, speedRatio);
        float FOVSmoothing = 5.0f;

        // Smoothly interpolate toward the target field of view
        currentFOV += (targetFOV - currentFOV) * (1.0f - exp(-FOVSmoothing * deltaTime));

        // Position the camera near the player's head
        glm::vec3 cameraPosition = player.getPosition() + glm::vec3(0.0f, player.getHeight() * 0.9f, 0.0f);

        // Configure the directional lighting and material properties
        shader.use();

        shader.setVec3("lightDirection", glm::vec3(-0.3f, -1.0f, -0.2f));
        shader.setVec3("lightColor", glm::vec3(0.8f, 0.9f, 1.0f));
        shader.setVec3("objectColor", glm::vec3(0.275f, 0.318f, 0.420f));
        shader.setVec3("viewPos", cameraPosition);

        shader.setFloat("ambientStrength", 0.5f);
        shader.setFloat("specularStrength", 0.5f);
        shader.setFloat("shininess", 32.0f);

        camera.setPosition(cameraPosition);

        // Calculate the camera view and perspective projection matrices
        glm::mat4 view = camera.getViewMatrix();

        glm::mat4 projection = glm::perspective(
            glm::radians(currentFOV),
            static_cast<float>(width) / height,
            0.1f,
            100.0f
        );

        static float speedTimer = 0.0f;

        speedTimer += deltaTime;

        // Render the procedural terrain
        terrain.render(shader, wireframe, view, projection);

        // Render the level's platforms
        level.render(shader, wireframe, view, projection);

        // Render the screen-space speed effect
        glDisable(GL_DEPTH_TEST);

        speedShader.use();

        // Pass movement information to the speed effect shader
        speedShader.setFloat("speed", speedRatio);
        speedShader.setFloat("time", currentFrame);
        speedShader.setFloat("isDashing", player.getIsDashing() ? 1.0f : 0.0f);

        glBindVertexArray(quadVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);

        // Restore depth testing for subsequent rendering
        glEnable(GL_DEPTH_TEST);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Cleanup
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
