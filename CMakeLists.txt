cmake_minimum_required(VERSION 4.5)

project(OpenGLParkour LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(glad
    dependencies/glad/src/glad.c
)

target_include_directories(glad PUBLIC
    dependencies/glad/include
)

find_package(glfw3 REQUIRED)
find_package(glm CONFIG REQUIRED)

add_executable(OpenGLParkour
    src/main.cpp
    src/graphics/shader.cpp
    src/graphics/mesh.cpp
    src/world/terrain.cpp
    src/world/platform.cpp
    src/player/camera.cpp
    src/player/player.cpp
    src/world/levelmanager/level.cpp
)

target_include_directories(OpenGLParkour PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(OpenGLParkour PRIVATE
    glad
    glfw
    glm::glm
)
