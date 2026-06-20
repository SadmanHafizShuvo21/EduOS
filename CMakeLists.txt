cmake_minimum_required(VERSION 3.10)
project(EduOS)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# Source files
set(SOURCES
    main.cpp
    shell/shell.cpp
    process/process.cpp
    process/scheduler.cpp
    memory/memory.cpp
    filesystem/file_system.cpp
    storage/StorageManager.cpp
    deadlock/deadlock.cpp
    utils/logger.cpp
)

# Create executable
add_executable(eduos ${SOURCES})

# Set output directory
set_target_properties(eduos PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# Installation
install(TARGETS eduos DESTINATION bin)

# Print build info
message(STATUS "EduOS build configured successfully!")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Output: ${CMAKE_BINARY_DIR}/bin/eduos")
