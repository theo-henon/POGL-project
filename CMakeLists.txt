cmake_minimum_required(VERSION 3.20)
project(pogl-project VERSION 1.0.0 LANGUAGES CXX)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)
find_package(GLEW REQUIRED)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(src)

add_executable(${PROJECT_NAME})
add_subdirectory(src)

# Set shaders directory path and output shaders directory path
set(SHADERS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/shaders)
set(SHADERS_OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR}/shaders)

# Copy shader from SHADERS_DIR to SHADERS_OUTPUT_DIR
add_custom_target(copy_shaders ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${SHADERS_DIR}
        ${SHADERS_OUTPUT_DIR}
        COMMENT "Copying shaders..."
)
add_dependencies(${PROJECT_NAME} copy_shaders)
