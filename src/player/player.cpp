#include "player.h"

#include <algorithm>


Player::Player(glm::vec3 position) 
  : position(position),
    velocity(0.0f),
    width(0.8f),
    height(1.8f),
    depth(0.8f),
    jumpStrength(8.0f),
    gravity(20.0f),
    acceleration(20.0f),
    friction(40.0f),
    maxSpeed(12.0f),
    grounded(false) 
{
}

void Player::update(
    GLFWwindow* window, 
    float deltaTime,
    glm::vec3 cameraForward,
    glm::vec3 cameraRight,
    const Terrain& terrain,
    const std::vector<Platform>& platforms
) {
    glm::vec3 movement(0.0f);

    // Horizontal movement
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) movement.z -= 1.0f;

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) movement.z += 1.0f;

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) movement.x -= 1.0f;

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) movement.x += 1.0f;

    // Jump 
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && grounded) {
        velocity.y = jumpStrength;
        grounded = false;
    }


    // Convert input into camera-relative movement
    if (glm::length(movement) > 0.0f) {
        movement = glm::normalize(movement);

        glm::vec3 direction = cameraRight * movement.x - cameraForward * movement.z;

        velocity += direction * acceleration * deltaTime;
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

    // Limit horizontal speed
    glm::vec2 horizontalVelocity(velocity.x, velocity.z);

    float speed = glm::length(horizontalVelocity);

    if (speed > maxSpeed) {
        horizontalVelocity = glm::normalize(horizontalVelocity) * maxSpeed;

        velocity.x = horizontalVelocity.x;
        velocity.z = horizontalVelocity.y;
    }

    // Apply horizontal movement
    position.x += velocity.x * deltaTime;
    position.z += velocity.z * deltaTime;

    // Save previous vertical position
    float previousY = position.y;

    // Apply gravity
    if (!grounded) {
        velocity.y -= gravity * deltaTime;
    }

    // Apply vertical movement
    position.y += velocity.y * deltaTime;

    // Assume player is airborn until collision is found
    grounded = false;

    // Terrain collision
    float groundHeight = terrain.getHeightAt(position.x, position.z);

    if (position.y <= groundHeight) {
        position.y = groundHeight;
        velocity.y = 0.0f;
        grounded = true;
    }

    // Platform collision
    if (velocity.y <= 0.0f) {
        for (const Platform& platform : platforms) {
            glm::vec3 platformPosition = platform.getPosition();

            float platformTop = platformPosition.y + platform.getHeight() / 2.0f;

            bool overlapsX = position.x + width / 2.0f > platformPosition.x - platform.getWidth() / 2.0f
                          && position.x - width / 2.0f < platformPosition.x + platform.getWidth() / 2.0f;

            bool overlapsZ = position.z + depth / 2.0f > platformPosition.z - platform.getDepth() / 2.0f
                          && position.z - depth / 2.0f < platformPosition.z + platform.getDepth() / 2.0f;

            bool crossedTop = previousY >= platformTop && position.y <= platformTop;

            if (overlapsX && overlapsZ && crossedTop) {
                position.y = platformTop;
                velocity.y = 0.0f;
                grounded = true;
                break;
            }
        }
    }
}

// Getters
glm::vec3 Player::getPosition() const {
    return position;
}

float Player::getHeight() const {
    return height; 
}

float Player::getSpeed() const {
    return glm::length(glm::vec2(velocity.x, velocity.z));
}

float Player::getMaxSpeed() const {
    return maxSpeed;
}
