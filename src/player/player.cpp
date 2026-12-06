#include "player.h"

#include <algorithm>


Player::Player(glm::vec3 position) 
  : position(position),
    velocity(0.0f),
    width(0.8f),
    height(1.8f),
    depth(0.8f),
    movementSpeed(8.0f),
    jumpStrength(8.0f),
    gravity(20.0f),
    acceleration(20.0f),
    friction(8.0f),
    maxSpeed(12.0f),
    grounded(false) 
{
}

void Player::update(GLFWwindow* window, float deltaTime) {
    glm::vec3 movement(0.0f);

    // Horizontal movement
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) movement.z -= 1.0f;

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) movement.z += 1.0f; 

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) movement.x -= 1.0f;

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) movement.x += 1.0f;

    if (glm::length(movement)> 0.0f) {
        movement = glm::normalize(movement);
        
        // Accelerate in the direction of input
        velocity.x += movement.x * acceleration * deltaTime;
        velocity.z += movement.z * acceleration * deltaTime;
    } else {
        // Apply friction when no movement keys are pressed
        glm::vec2 horizontalVelocity(velocity.x, velocity.z);

        float speed = glm::length(horizontalVelocity);

        if (speed > 0) {
            float newSpeed = std::max(0.0f, speed - friction * deltaTime);

            horizontalVelocity = glm::normalize(horizontalVelocity) * newSpeed;

            velocity.x = horizontalVelocity.x;
            velocity.z = horizontalVelocity.y;
        }
    }

    // Limit horizonatl speed
    glm::vec2 horizontalVelocity(velocity.x, velocity.z);

    float speed = glm::length(horizontalVelocity);

    if (speed > maxSpeed) {
        horizontalVelocity = glm::normalize(horizontalVelocity);

        velocity.x = horizontalVelocity.x;
        velocity.z = horizontalVelocity.y;
    }

    // Apply horizontal movement
    position.x += velocity.x * deltaTime;
    position.z += velocity.z * deltaTime;
}

glm::vec3 Player::getPosition() const {
    return position;
}

float Player::getHeight() const {
    return height; 
}

float Player::getSpeed() const {
    return glm::length(glm::vec2(velocity.x, velocity.z));
}
