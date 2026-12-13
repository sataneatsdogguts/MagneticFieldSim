cmake_minimum_required(VERSION 3.14)

project(main LANGUAGES CXX C)

find_package(glfw3 3.3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(glm REQUIRED)

# set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/physics.cpp
    src/window.cpp
    src/shaders.cpp    
    src/camera.cpp
    src/shapes.cpp
    src/renderer.cpp
    src/ui.cpp
    glad/src/glad.c
    imgui/imgui.cpp
    imgui/imgui_demo.cpp
    imgui/imgui_draw.cpp
    imgui/imgui_tables.cpp
    imgui/imgui_widgets.cpp
    imgui/backends/imgui_impl_glfw.cpp
    imgui/backends/imgui_impl_opengl3.cpp
)
target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall
    -fsanitize=address
    -g
)
target_link_options(${PROJECT_NAME} PRIVATE
    -Wall
    -fsanitize=address
    -g
)
target_include_directories(${PROJECT_NAME} PRIVATE
    glad/include
    imgui/backends
    imgui
    include
)

target_link_libraries(${PROJECT_NAME} PRIVATE 
    glfw
    OpenGL::GL
    glm::glm
)
