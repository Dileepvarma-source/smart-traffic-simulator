cmake_minimum_required(VERSION 3.10)
project(SmartTrafficSimulator CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# TODO: Add -Wall -Wextra (and -Werror once the codebase is stable)
# to catch bugs early as you extend the project.
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

include_directories(${PROJECT_SOURCE_DIR}/include)

file(GLOB SOURCES "${PROJECT_SOURCE_DIR}/src/*.cpp")

add_executable(SmartTrafficSimulator ${SOURCES})

# TODO: When you add a tests/ directory (see README roadmap),
# enable_testing() and add a subdirectory here for GoogleTest/Catch2.
