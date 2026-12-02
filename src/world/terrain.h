#pragma once

#include "graphics/mesh.h"
#include "graphics/shader.h"

class Terrain {
public:
    Terrain();

    void render(
        const Shader &shader,
        const glm::mat4 &view,
        const glm::mat4 &projection
    );

private:
    Mesh *mesh;
    void generateTerrain();
};