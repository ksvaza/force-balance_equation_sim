set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
add_subdirectory(code/lib/glfw EXCLUDE_FROM_ALL)
target_compile_options(glfw PRIVATE -w)

add_library(glad STATIC code/lib/glad/src/glad.c)
target_include_directories(glad SYSTEM PUBLIC code/lib/glad/include)
target_compile_options(glad PRIVATE -w)
target_link_libraries(glad PRIVATE ${CMAKE_DL_LIBS})

add_library(glm INTERFACE)
target_include_directories(glm SYSTEM INTERFACE code/lib/glm)

add_library(stb STATIC code/lib/stb/stb_image.c)
target_include_directories(stb SYSTEM PUBLIC code/lib/stb)
target_compile_options(stb PRIVATE -w)
