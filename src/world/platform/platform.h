#pragma once

#include <memory>
#include <glm/glm.hpp>

#include "graphics/shader.h"
#include "graphics/mesh.h"

class Platform {
public: 
    Platform(glm::vec3 position, float width, float depth, float height);

    void render(const Shader& shader, const Shader& wireframe, const glm::mat4& view, const glm::mat4& projection);

private:
    glm::vec3 position;
    float width;
    float depth;
    float height;

    std::unique_ptr<Mesh> mesh;
};
