#pragma once

#include <memory>
#include <glm/glm.hpp>

#include "graphics/shader.h"
#include "graphics/mesh.h"

class Platform {
public: 
    Platform(glm::vec3 position, float width, float depth, float height);

    void render(const Shader& shader, const Shader& wireframe, const glm::mat4& view, const glm::mat4& projection) const;

    glm::vec3 getPosition() const;
    float getWidth() const;
    float getHeight() const;
    float getDepth() const;
    
    bool containsHorizontal(float x, float z) const;

private:
    glm::vec3 position;
    float width;
    float depth;
    float height;

    std::unique_ptr<Mesh> mesh;
};
