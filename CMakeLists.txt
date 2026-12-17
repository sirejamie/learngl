cmake_minimum_required(VERSION 3.35)
project(learngl
    VERSION 1.0.0
    DESCRIPTION "A project created to learn the intricacies about OpenGL."
    LANGUAGES CXX C
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
add_subdirectory(vendor/glfw-3.5.1)

add_library(learngl_dependencies STATIC vendor/glad/src/gl.c)
target_include_directories(learngl_dependencies SYSTEM PUBLIC vendor/glad/include)
target_link_libraries(learngl_dependencies PUBLIC glfw OpenGL::GL)

set(sources
    include/core/Common.h
    include/core/Logger.h
    include/core/Shader.h

    src/core/Shader.cpp
)

add_library(learngl_library STATIC ${sources})
target_compile_options(learngl_library PUBLIC -Wall -Wpedantic -Werror)
target_include_directories(learngl_library PUBLIC include)
target_compile_features(learngl_library PUBLIC cxx_std_17)
target_link_libraries(learngl_library PUBLIC learngl_dependencies)

add_executable(learngl_executable src/cli/Main.cpp)
target_link_libraries(learngl_executable PRIVATE learngl_library)

add_custom_command(
    TARGET learngl_executable POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
        "$<TARGET_FILE_DIR:learngl_executable>/shaders"
    COMMENT "Copying shaders to build directory..."
)