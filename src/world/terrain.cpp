#include "terrain.h"

#include <vector>
#include <cmath>
#include <cstdint>

namespace {

    // Quintic interpolation curve used to smooth transitions between grid points
    float fade(float t) {
        return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
    }

    // Linearly interpolate between two values
    float lerp(float a, float b, float t) {
        return a + t * (b - a);
    }

    // Generate a deterministic pseudo-random gradient direction.
    glm::vec2 gradient(int x, int z) {
        static const glm::vec2 gradients[] = {
            { 1.0f,  0.0f},
            {-1.0f,  0.0f},
            { 0.0f,  1.0f},
            { 0.0f, -1.0f},
            { 0.707f,  0.707f},
            {-0.707f,  0.707f},
            { 0.707f, -0.707f},
            {-0.707f, -0.707f}
        };

        uint32_t hash =
            static_cast<uint32_t>(x) * 374761393u +
            static_cast<uint32_t>(z) * 668265263u;

        hash = (hash ^ (hash >> 13)) * 1274126177u;
        hash ^= hash >> 16;

        return gradients[hash % 8];
    }

    // 2D gradient noise
    float noise(float x, float z) {
        int x0 = static_cast<int>(std::floor(x));
        int z0 = static_cast<int>(std::floor(z));

        int x1 = x0 + 1;
        int z1 = z0 + 1;

        // Calculate the displacement from the lower-left grid corner
        float dx = x - x0;
        float dz = z - z0;

        float n00 = glm::dot(gradient(x0, z0), glm::vec2(dx, dz));
        float n10 = glm::dot(gradient(x1, z0), glm::vec2(dx - 1, dz));
        float n01 = glm::dot(gradient(x0, z1), glm::vec2(dx, dz - 1));
        float n11 = glm::dot(gradient(x1, z1), glm::vec2(dx - 1, dz - 1));

        // Smoothly interpolate between the four corner contributions
        float u = fade(dx);
        float v = fade(dz);

        return lerp(
            lerp(n00, n10, u),
            lerp(n01, n11, u),
            v
        );
    }

    // Fractal Brownian Motion
    float fbm(float x, float z) {
        float total = 0.0f;
        float amplitude = 1.0f;
        float frequency = 1.0f;
        float maxAmplitude = 0.0f;

        constexpr int octaves = 5;

        for (int i = 0; i < octaves; i++) {
            total += noise(x * frequency, z * frequency) * amplitude;

            maxAmplitude += amplitude;

            // Increase frequency and decrease amplitude for each octave
            amplitude *= 0.5f;
            frequency *= 2.0f;
        }

        // Normalize the accumulated noise by the total amplitude
        return total / maxAmplitude;
    }

    float terrainHeight(float x, float z) {
        constexpr float noiseScale = 0.04f;
        constexpr float heightScale = 5.0f;

        // Convert normalized noise into the terrain's vertical height
        return fbm(x * noiseScale, z * noiseScale) * heightScale;
    }

    // Estimate the terrain surface normal using neighbouring height samples
    glm::vec3 terrainNormal(float x, float z) {
        constexpr float epsilon = 0.01f;

        float left  = terrainHeight(x - epsilon, z);
        float right = terrainHeight(x + epsilon, z);
        float down  = terrainHeight(x, z - epsilon);
        float up    = terrainHeight(x, z + epsilon);

        glm::vec3 normal(
            left - right,
            2.0f * epsilon,
            down - up
        );

        return glm::normalize(normal);
    }
}

Terrain::Terrain() {
    generateTerrain();
}

void Terrain::generateTerrain() {
    constexpr int resolution = 100;
    constexpr float width = 100.0f;
    constexpr float depth = 100.0f;

    std::vector<glm::vec3> vertices;
    std::vector<glm::vec3> normals;

    // Each cell contains two triangles (or six vertices)
    const float cellWidth = width / resolution;
    const float cellDepth = depth / resolution;

    // Generate the grid one cell at a time
    for (int z = 0; z < resolution; z++) {
        for (int x = 0; x < resolution; x++) {
            float x0 = -width / 2.0f + x * cellWidth;
            float x1 = x0 + cellWidth;

            float z0 = -depth / 2.0f + z * cellDepth;
            float z1 = z0 + cellDepth;

            // Four corners of the current cell
            glm::vec3 p00(x0, terrainHeight(x0, z0), z0);
            glm::vec3 p10(x1, terrainHeight(x1, z0), z0);
            glm::vec3 p01(x0, terrainHeight(x0, z1), z1);
            glm::vec3 p11(x1, terrainHeight(x1, z1), z1);

            // Four normals of the current cell
            glm::vec3 n00 = terrainNormal(x0, z0);
            glm::vec3 n10 = terrainNormal(x1, z0);
            glm::vec3 n01 = terrainNormal(x0, z1);
            glm::vec3 n11 = terrainNormal(x1, z1);

            // First triangle
            vertices.push_back(p00);
            vertices.push_back(p10);
            vertices.push_back(p01);

            normals.push_back(n00);
            normals.push_back(n10);
            normals.push_back(n01);

            // Second triangle
            vertices.push_back(p10);
            vertices.push_back(p11);
            vertices.push_back(p01);
            
            normals.push_back(n10);
            normals.push_back(n11);
            normals.push_back(n01);
        }
    }

    // Create the mesh from the generated vertices and normals
    mesh = std::make_unique<Mesh>(vertices, normals);
}

void Terrain::render(const Shader& shader, const Shader& wireframe, const glm::mat4& view, const glm::mat4& projection) {
    // Render the filled terrain surface
    shader.use();

    glm::mat4 model(1.0f);

    shader.setMat4("model", model);
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);

    mesh->draw();

    // Overlay the terrain with a wireframe    
    wireframe.use();
    wireframe.setMat4("model", model);
    wireframe.setMat4("view", view);
    wireframe.setMat4("projection", projection);

    // Offset wireframe fragments to prevent z-fighting
    glEnable(GL_POLYGON_OFFSET_LINE);
    glPolygonOffset(-1.0f, -1.0f);

    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    mesh->draw();

    // Restore OpenGL rendering state
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDisable(GL_POLYGON_OFFSET_LINE);
}

// Getter
float Terrain::getHeightAt(float x, float z) const {
    return terrainHeight(x, z);
}
