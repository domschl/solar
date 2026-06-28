cmake_minimum_required(VERSION 3.20)
project(solar VERSION 1.0 LANGUAGES CXX)

# Require C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default to Release build for speed
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Choose build type: Debug Release MinSizeRel RelWithDebInfo" FORCE)
endif()

# Find dependencies
find_package(SDL3 REQUIRED)
find_package(nlohmann_json REQUIRED)

# Executable
add_executable(solar
    src/main.cpp
    src/physics.cpp
    src/renderer.cpp
)

# Header include paths
target_include_directories(solar PRIVATE src)

# Link Libraries
target_link_libraries(solar PRIVATE
    SDL3::SDL3
    nlohmann_json::nlohmann_json
)
