cmake_minimum_required(VERSION 3.22)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

project(sim C CXX)
message("Build type: " ${CMAKE_BUILD_TYPE})

add_compile_options(
    "$<$<CONFIG:Debug>:-O0;-g3>"
    "$<$<CONFIG:Release>:-O2>"
)
add_link_options("$<$<CONFIG:Release>:-s>")
if(WIN32)
    add_link_options(-static)
endif()

include(cmake/libs.cmake)

add_executable(sim)

target_sources(sim PRIVATE
    code/src/main.cpp
    code/src/world.cpp
    code/src/graphics/shader.cpp
    code/src/platform/window.cpp
    code/src/mesh/mesh.cpp
    code/src/mesh/vertex.cpp
    code/src/graphics/texture.cpp
    code/src/mesh/submesh.cpp
    code/src/geometry/boundingbox.cpp
    code/src/physics/pointmass.cpp
    code/src/mesh/trimesh.cpp
    code/src/mesh/linemesh.cpp
    code/src/platform/inputs.cpp
    code/src/geometry/ray.cpp
    code/src/physics/object.cpp
    code/src/constraints/distance_constraint.cpp
    code/src/constraints/constraint.cpp
    code/src/mesh/meshes.cpp
    code/src/constraints/mouse_constraint.cpp
    code/src/graphics/camera.cpp
)

target_include_directories(sim PRIVATE
    code/src
)

set_target_properties(sim PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

target_compile_options(sim PRIVATE -Wall -Wextra -pedantic)

target_link_libraries(sim PRIVATE
    glfw
    glad
    glm
    stb
)

add_custom_command(TARGET sim POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/code/res"
        "$<TARGET_FILE_DIR:sim>/res"
    COMMENT "Copying code/res next to sim"
)
