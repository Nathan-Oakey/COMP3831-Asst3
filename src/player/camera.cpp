#include "camera.h"

Camera::Camera(glm::vec3 position)
  : position(position),
    worldUp(0.0f, 1.0f, 0.0f),
    yaw(-90.0f),
    pitch(0.0f),
    movementSpeed(8.0f),
    mouseSensitivity(0.1f),
    firstMouse(true),
    lastX(0.0),
    lastY(0.0)
{
    updateCameraVectors();
}

glm::mat4 Camera::getViewMatrix() const {
    return glm::lookAt(position, position + front, up);
}

void Camera::processKeyboard(GLFWwindow* window, float deltaTime) {
    float velocity = movementSpeed * deltaTime;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        position += front * velocity;
    }

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        position -= front * velocity;
    }

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        position -= right * velocity;
    } 

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        position += right * velocity;
    }
}

void Camera::processMouseMovement(double xpos, double ypos) {
    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
        return;
    }

    double xOffset = xpos - lastX;
    double yOffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    xOffset *= mouseSensitivity;
    yOffset *= mouseSensitivity;

    yaw += static_cast<float>(xOffset);
    pitch += static_cast<float>(yOffset);

    // Prevent the camera from flipping over
    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch <-89.0f) pitch = -89.0f;

    updateCameraVectors();
}

void Camera::updateCameraVectors() {
    glm::vec3 direction;

    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    direction.y = sin(glm::radians(pitch));
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

    front = glm::normalize(direction);

    right = glm::normalize(glm::cross(front, worldUp));
    up = glm::normalize(glm::cross(right, front));
}

void Camera::setPosition(glm::vec3 position) {
    this->position = position; 
}

glm::vec3 Camera::getForward() const {
    glm::vec3 direction(front.x, 0.0f, front.z);
    return glm::normalize(direction);
}

glm::vec3 Camera::getRight() const {
    return glm::normalize(glm::cross(getForward(), worldUp));
}

glm::vec3 Camera::getLookDirection() const {
    return front;
}
