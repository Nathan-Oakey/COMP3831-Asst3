#include "level.h"

Level::Level() {
    generatePlatforms();
}

void Level::generatePlatforms() {
    // Define the positions and dimensions of the level's platforms
    platforms.emplace_back(glm::vec3(0.0f, 1.0f, -5.0f), 5.0f, 5.0f, 0.5f);
    platforms.emplace_back(glm::vec3(3.0f, 2.0f, -12.0f), 4.0f, 4.0f, 0.5f);
    platforms.emplace_back(glm::vec3(-2.0f, 3.0f, -19.0f), 3.0f, 3.0f, 0.5f);
    platforms.emplace_back(glm::vec3(-9.0f, 2.0f, -8.0f), 4.0f, 3.0f, 0.5f);
    platforms.emplace_back(glm::vec3(10.0f, 3.0f, -12.0f), 5.0f, 4.0f, 0.5f);
    platforms.emplace_back(glm::vec3(12.0f, 4.0f, -24.0f), 3.0f, 3.0f, 0.5f);
    platforms.emplace_back(glm::vec3(4.0f, 5.0f, -28.0f), 4.0f, 4.0f, 0.5f);
    platforms.emplace_back(glm::vec3(-8.0f, 4.0f, -30.0f), 3.0f, 5.0f, 0.5f);
    platforms.emplace_back(glm::vec3(-18.0f, 3.0f, -22.0f), 5.0f, 4.0f, 0.5f);
    platforms.emplace_back(glm::vec3(-22.0f, 5.0f, -35.0f), 3.0f, 3.0f, 0.5f);
    platforms.emplace_back(glm::vec3(-12.0f, 7.0f, -43.0f), 4.0f, 4.0f, 0.5f);
    platforms.emplace_back(glm::vec3(-18.0f, 6.0f, -55.0f), 4.0f, 4.0f, 0.5f);
    platforms.emplace_back(glm::vec3(-28.0f, 4.0f, -45.0f), 3.0f, 3.0f, 0.5f);
    platforms.emplace_back(glm::vec3(13.0f, 5.0f, -40.0f), 3.0f, 4.0f, 0.5f);
    platforms.emplace_back(glm::vec3(22.0f, 3.0f, -30.0f), 4.0f, 3.0f, 0.5f);
    platforms.emplace_back(glm::vec3(25.0f, 6.0f, -45.0f), 5.0f, 4.0f, 0.5f);
    platforms.emplace_back(glm::vec3(15.0f, 8.0f, -55.0f), 3.0f, 3.0f, 0.5f);
    platforms.emplace_back(glm::vec3(0.0f, 6.0f, -42.0f), 5.0f, 5.0f, 0.5f);
    platforms.emplace_back(glm::vec3(0.0f, 4.0f, -58.0f), 6.0f, 5.0f, 0.5f);
}

// Render each platform using the solid and wireframe shaders
void Level::render(const Shader& shader, const Shader& wireframe, const glm::mat4& view,const glm::mat4& projection) const {
    for (const Platform& platform : platforms) {
        platform.render(shader, wireframe, view, projection);
    }
}

// Getter
const std::vector<Platform>& Level::getPlatforms() const {
    return platforms;
}
