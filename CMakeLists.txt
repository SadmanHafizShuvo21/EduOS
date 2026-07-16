cmake_minimum_required(VERSION 3.16)
project(EduOS)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt Configuration
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6, fallback to Qt5
find_package(Qt6 COMPONENTS 
    Core 
    Gui 
    Widgets 
    Network 
    Sql 
    PrintSupport
    QUIET
)

if(NOT Qt6_FOUND)
    message(STATUS "Qt6 not found, trying Qt5...")
    find_package(Qt5 COMPONENTS 
        Core 
        Gui 
        Widgets 
        Network 
        Sql 
        PrintSupport
        REQUIRED
    )
    set(QT_VERSION_MAJOR 5)
else()
    message(STATUS "Using Qt6")
    set(QT_VERSION_MAJOR 6)
endif()

# Add include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# Backend Source files (shared between CLI and GUI)
set(BACKEND_SOURCES
    shell/shell.cpp
    process/process.cpp
    process/scheduler.cpp
    memory/memory.cpp
    filesystem/file_system.cpp
    storage/StorageManager.cpp
    deadlock/deadlock.cpp
    utils/logger.cpp
)

# GUI Source files
set(GUI_SOURCES
    gui/MainWindow.cpp
    gui/DashboardPanel.cpp
    gui/ProcessPanel.cpp
    gui/SchedulerPanel.cpp
    gui/MemoryPanel.cpp
    gui/FileSystemPanel.cpp
    gui/DeadlockPanel.cpp
    gui/TerminalPanel.cpp
)

# GUI Header files (for MOC)
set(GUI_HEADERS
    gui/MainWindow.h
    gui/DashboardPanel.h
    gui/ProcessPanel.h
    gui/SchedulerPanel.h
    gui/MemoryPanel.h
    gui/FileSystemPanel.h
    gui/DeadlockPanel.h
    gui/TerminalPanel.h
)

# Create GUI executable
add_executable(eduos-gui
    main_gui.cpp
    ${BACKEND_SOURCES}
    ${GUI_SOURCES}
    ${GUI_HEADERS}
)

# Link Qt libraries
if(QT_VERSION_MAJOR EQUAL 6)
    target_link_libraries(eduos-gui
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Network
        Qt6::Sql
        Qt6::PrintSupport
    )
else()
    target_link_libraries(eduos-gui
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        Qt5::Network
        Qt5::Sql
        Qt5::PrintSupport
    )
endif()

# Create CLI executable (original, for backward compatibility)
add_executable(eduos
    main.cpp
    ${BACKEND_SOURCES}
)

# Set output directory
set_target_properties(eduos PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
set_target_properties(eduos-gui PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# Installation
install(TARGETS eduos eduos-gui DESTINATION bin)

# Print build info
message(STATUS "EduOS build configured successfully!")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Qt Version: ${QT_VERSION_MAJOR}")
message(STATUS "Output: ${CMAKE_BINARY_DIR}/bin/eduos (CLI)")
message(STATUS "Output: ${CMAKE_BINARY_DIR}/bin/eduos-gui (GUI)")
