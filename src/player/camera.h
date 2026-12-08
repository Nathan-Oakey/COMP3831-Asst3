#pragma once

#include <glad/glad.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
    Camera(glm::vec3 position);

    // Calculate the view matrix
    glm::mat4 getViewMatrix() const;

    // Process keyboard input
    void processKeyboard(GLFWwindow* window, float deltaTime);

    // Process mouse movement
    void processMouseMovement(double xpos, double ypos);

    void setPosition(glm::vec3 position);

    glm::vec3 getForward() const;
    glm::vec3 getRight() const;
    glm::vec3 getLookDirection() const;

private:
    // Camera position and orientation
    glm::vec3 position;
    glm::vec3 front;
    glm::vec3 up;
    glm::vec3 right;
    glm::vec3 worldUp;

    // Camera rotation
    float yaw;
    float pitch;

    // Camera settings
    float movementSpeed;
    float mouseSensitivity;

    // Mouse tracking
    bool firstMouse;
    double lastX;
    double lastY;

    // Recalculate camera direction vectors
    void updateCameraVectors();
};
