#pragma once

#include "world/platform.h"
#include "graphics/shader.h"

#include <vector>

class Level {
public:
    Level();

    void render(
        const Shader& shader,
        const Shader& wireframe,
        const glm::mat4& view,
        const glm::mat4& projection
    ) const;

    const std::vector<Platform>& getPlatforms() const;

private:
    std::vector<Platform> platforms;

    void generatePlatforms();
};
