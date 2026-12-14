cmake_minimum_required(VERSION 3.22)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

project(triangle C CXX)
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

add_executable(triangle)

target_sources(triangle PRIVATE
    code/src/main.cpp
)

set_target_properties(triangle PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

target_compile_options(triangle PRIVATE -Wall -Wextra -pedantic)

target_link_libraries(triangle PRIVATE
    glfw
    glad
)

add_custom_command(TARGET triangle POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/code/res"
        "$<TARGET_FILE_DIR:triangle>/res"
    COMMENT "Copying code/res next to triangle"
)
