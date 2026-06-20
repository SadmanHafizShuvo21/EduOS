# EduOS Makefile for Windows (MinGW)

CXX = g++
CXXFLAGS = -Wall -std=c++11 -I.
LDFLAGS = 

# Directories
SRC_DIR = .
OBJ_DIR = obj
BIN_DIR = bin
OUTPUT = $(BIN_DIR)/eduos.exe

# Source files
SOURCES = main.cpp \
          shell/shell.cpp \
          process/process.cpp \
          process/scheduler.cpp \
          memory/memory.cpp \
          filesystem/file_system.cpp \
          deadlock/deadlock.cpp \
          utils/logger.cpp

# Object files
OBJECTS = $(SOURCES:%.cpp=$(OBJ_DIR)/%.o)

# Default target
all: $(OUTPUT)

# Create directories
$(OBJ_DIR):
	@if not exist $(OBJ_DIR) mkdir $(OBJ_DIR)
	@if not exist $(OBJ_DIR)\shell mkdir $(OBJ_DIR)\shell
	@if not exist $(OBJ_DIR)\process mkdir $(OBJ_DIR)\process
	@if not exist $(OBJ_DIR)\memory mkdir $(OBJ_DIR)\memory
	@if not exist $(OBJ_DIR)\filesystem mkdir $(OBJ_DIR)\filesystem
	@if not exist $(OBJ_DIR)\deadlock mkdir $(OBJ_DIR)\deadlock
	@if not exist $(OBJ_DIR)\utils mkdir $(OBJ_DIR)\utils

$(BIN_DIR):
	@if not exist $(BIN_DIR) mkdir $(BIN_DIR)

# Linking
$(OUTPUT): $(OBJ_DIR) $(BIN_DIR) $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(OUTPUT) $(LDFLAGS)
	@echo.
	@echo ========================================
	@echo EduOS compiled successfully!
	@echo Output: $(OUTPUT)
	@echo ========================================

# Compilation rules
$(OBJ_DIR)/%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run target
run: all
	$(OUTPUT)

# Clean
clean:
	@echo Cleaning...
	@if exist $(OBJ_DIR) rmdir /s /q $(OBJ_DIR)
	@if exist $(BIN_DIR) rmdir /s /q $(BIN_DIR)
	@echo Clean complete!

# Help
help:
	@echo EduOS - Operating System Simulator
	@echo.
	@echo Available targets:
	@echo   make all      - Build the project (default)
	@echo   make run      - Build and run
	@echo   make clean    - Remove build artifacts
	@echo   make help     - Display this help message

.PHONY: all run clean help
