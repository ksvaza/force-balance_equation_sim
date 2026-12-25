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
    code/src/shader.cpp
    code/src/window.cpp
    code/src/mesh.cpp
    code/src/vertex.cpp
    code/src/texture.cpp
    code/src/submesh.cpp
    code/src/boundingbox.cpp
    code/src/pointmass.cpp
    code/src/trimesh.cpp
    code/src/linemesh.cpp
    code/src/inputs.cpp
    code/src/spring.cpp
    code/src/ray.cpp
    code/src/xpbd.cpp
    code/src/object.cpp
    code/src/distance_constraint.cpp
    code/src/constraint.cpp
    code/src/meshes.cpp
)

target_include_directories(sim PRIVATE
    code/include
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
