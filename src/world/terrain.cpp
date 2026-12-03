#include "terrain.h"

#include <vector>
#include <cmath>
#include <cstdint>


Terrain::Terrain() {
    generateTerrain();
}

void Terrain::generateTerrain() {
    constexpr int resolution = 50;
    constexpr float width = 50.0f;
    constexpr float depth = 50.0f;
    constexpr float height = -2.0f;

    std::vector<glm::vec3> vertices;

    // Each cell contains two trianges (or six vertices)
    const float cellWidth = width / resolution;
    const float cellDepth = depth / resolution;

    // Generate the grid one cell at a time
    for (int z = 0; z < resolution; z++) {
        for (int x = 0; x < resolution; x++) {
            float x0 = -width / 2.0f + x * cellWidth;
            float x1 = x0 + cellWidth;

            float z0 = -depth / 2.0f + z * cellDepth;
            float z1 = z0 + cellDepth;

            // Four corners of the current cell.
            glm::vec3 p00(x0, height, z0);
            glm::vec3 p10(x1, height, z0);
            glm::vec3 p01(x0, height, z1);
            glm::vec3 p11(x1, height, z1);

            // First triangle
            vertices.push_back(p00);
            vertices.push_back(p10);
            vertices.push_back(p01);

            // Second triangle
            vertices.push_back(p10);
            vertices.push_back(p11);
            vertices.push_back(p01);
        }
    }

    mesh = std::make_unique<Mesh>(vertices);
}

void Terrain::render(const Shader& shader, const Shader& wireframe, const glm::mat4& view, const glm::mat4& projection) {
    shader.use();

    glm::mat4 model(1.0f);

    shader.setMat4("model", model);
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);

    mesh->draw();

    wireframe.use();
    wireframe.setMat4("model", model);
    wireframe.setMat4("view", view);
    wireframe.setMat4("projection", projection);

    glEnable(GL_POLYGON_OFFSET_LINE);
    glPolygonOffset(-1.0f, -1.0f);

    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    mesh->draw();

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDisable(GL_POLYGON_OFFSET_LINE);
}