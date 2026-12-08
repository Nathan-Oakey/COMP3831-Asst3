#pragma once

#include <glad/glad.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <world/platform.h>
#include <world/terrain.h>

class Player {
public: 
    Player(glm::vec3 position);

    void update(
        GLFWwindow* window, 
        float deltaTime,
        glm::vec3 cameraForward,
        glm::vec3 cameraRight,
        glm::vec3 cameraLookDirection,
        const Terrain& terrain,
        const std::vector<Platform>& platforms
    );

    void startDash(glm::vec3 cameraForward);

    glm::vec3 getPosition() const;
    float getHeight() const;
    float getSpeed() const;
    float getMaxSpeed() const;
    bool getIsDashing() const;

private:
    glm::vec3 position;
    glm::vec3 velocity;

    float width;
    float height;
    float depth;

    float jumpStrength; 
    float gravity;

    float acceleration;
    float friction;
    float maxSpeed;

    bool grounded;

    bool isDashing;
    bool dashKeyWasPressed;
    float dashTimer;
    float dashCooldown;
    float dashSpeed;
    glm::vec3 dashDirection;

};
