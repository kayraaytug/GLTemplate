cmake_minimum_required(VERSION 3.10)
project(GLTemplate)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Compiler flags
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_FLAGS "-Wall -Wextra -Wpedantic -Wno-unused-parameter")
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -DDEBUG")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -march=native")

find_package(glfw3 REQUIRED)
find_package(Freetype REQUIRED)

# 2. Define Third-Party Paths
set(GLAD_DIR "${CMAKE_SOURCE_DIR}/3rd_party/glad")
file(GLOB_RECURSE SOURCES "${CMAKE_SOURCE_DIR}/source/*.cc" "${CMAKE_SOURCE_DIR}/source/*.cpp")

add_executable(${PROJECT_NAME} 
    "${GLAD_DIR}/src/glad.c"
    ${SOURCES}
)

target_include_directories(${PROJECT_NAME} PRIVATE 
    "${GLAD_DIR}/include"
    "${CMAKE_SOURCE_DIR}/include"
    ${FREETYPE_INCLUDE_DIRS}
)

target_link_libraries(${PROJECT_NAME} PRIVATE 
    glfw
    ${FREETYPE_LIBRARIES}
)