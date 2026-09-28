cmake_minimum_required(VERSION 3.20)

project(3DPhysicsRenderer)

set(CMAKE_CXX_STANDARD 17)

find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

add_executable(3DPhysicsRenderer 
    external/glad/src/gl.c
    src/Main.cpp
    src/Body.cpp
    src/Mesh.cpp
    src/Shaders.cpp
    src/Buffers.cpp
    src/Physics.cpp
    src/Camera.cpp
    src/Light.cpp
    src/Texture.cpp
    src/Image.cpp
    src/Arrow.cpp
)

target_include_directories(3DPhysicsRenderer PRIVATE
    external/glad/include/
    external/stb/
    include/
)

target_link_libraries(3DPhysicsRenderer PRIVATE
    SFML::Window
    SFML::System
    opengl32
)