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
    grounded(false),
    isDashing(false),
    dashKeyWasPressed(false),
    dashTimer(0.0f),
    dashSpeed(30.0f),
    dashCooldown(0.0f)
{
}

void Player::update(
    GLFWwindow* window, 
    float deltaTime,
    glm::vec3 cameraForward,
    glm::vec3 cameraRight,
    glm::vec3 cameraLookDirection,
    const Terrain& terrain,
    const std::vector<Platform>& platforms
) {
    glm::vec3 movement(0.0f);

    // Update dash cooldown
    dashCooldown = std::max(0.0f, dashCooldown - deltaTime);

    // Detect new dash key press
    bool dashKeyDown = glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS;

    if (dashKeyDown && !dashKeyWasPressed) startDash(cameraLookDirection);

    dashKeyWasPressed = dashKeyDown;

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

    // Convert normalized input into camera-relative movement
    if (glm::length(movement) > 0.0f) {
        movement = glm::normalize(movement);

        glm::vec3 direction = cameraRight * movement.x - cameraForward * movement.z;

        velocity += direction * acceleration * deltaTime;
    } else {
        // Apply friction to gradually reduce horizontal velocity
        glm::vec2 horizontalVelocity(velocity.x, velocity.z);

        float speed = glm::length(horizontalVelocity);

        if (speed > 0) {
            float newSpeed = std::max(0.0f, speed - friction * deltaTime);

            horizontalVelocity = glm::normalize(horizontalVelocity) * newSpeed;

            velocity.x = horizontalVelocity.x;
            velocity.z = horizontalVelocity.y;
        }
    }

    // Limit horizontal speed if not dashing
    if (!isDashing) {
        glm::vec2 horizontalVelocity(velocity.x, velocity.z);

        float speed = glm::length(horizontalVelocity);

        if (speed > maxSpeed) {
            horizontalVelocity = glm::normalize(horizontalVelocity) * maxSpeed;

            velocity.x = horizontalVelocity.x;
            velocity.z = horizontalVelocity.y;
        }
    }

    // Apply horizontal movement
    position.x += velocity.x * deltaTime;
    position.z += velocity.z * deltaTime;

    // Store the previous vertical position for platform collision detection
    float previousY = position.y;

    // Apply gravity while airborne
    if (!grounded) {
        velocity.y -= gravity * deltaTime;
    }

    // Apply vertical movement
    position.y += velocity.y * deltaTime;

    // Assume player is airborne until a collision is detected
    grounded = false;

    // Check whether the player's feet have reached the terrain surface
    float groundHeight = terrain.getHeightAt(position.x, position.z);

    if (position.y <= groundHeight) {
        position.y = groundHeight;
        velocity.y = 0.0f;
        grounded = true;
    }

    /// Only check platform collisions while descending or stationary
    if (velocity.y <= 0.0f) {
        for (const Platform& platform : platforms) {
            glm::vec3 platformPosition = platform.getPosition();

            // Calculate the height of the platform's top surface
            float platformTop = platformPosition.y + platform.getHeight() / 2.0f;

            // Check whether the player's bounding box overlaps the platform horizontally
            bool overlapsX = position.x + width / 2.0f > platformPosition.x - platform.getWidth() / 2.0f
                          && position.x - width / 2.0f < platformPosition.x + platform.getWidth() / 2.0f;

            // Check whether the player crossed the platform's top surface this frame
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

    // Reset the dash cooldown when the player lands
    if (grounded) {
        dashCooldown = 0.0f;
    }

    // Update dash duration
    if (isDashing) {
        dashTimer -= deltaTime;

        if (dashTimer <= 0.0f) {
            isDashing = false;
        }
    }
}

void Player::startDash(glm::vec3 cameraDirection) {
    if (isDashing || dashCooldown > 0.0f) return;
    
    isDashing = true;
    dashTimer = 0.2f;
    dashCooldown = 1.0f;

    // Set dash direction based on where the camera is looking
    dashDirection = glm::normalize(cameraDirection);
    velocity = dashDirection * dashSpeed;

    // Clamp vertical velocity to prevent excessive upward or downward movement
    velocity.y = glm::clamp(velocity.y, -8.0f, 8.0f);

    grounded = false;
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

bool Player::getIsDashing() const {
    return isDashing;
}
