#include "shell.h"
#include "../storage/StorageManager.h"
#include <iostream>
#include <sstream>
#include <algorithm>

// Forward declarations for external modules
void processMenu();
void memoryMenu();
void schedulerMenu();
void fileSystemMenu();
void deadlockMenu();

Shell::Shell() : isRunning(true), currentUser("student") {}

Shell::~Shell() {}

void Shell::start() {
    printWelcome();
    registerCommands();
    
    while (isRunning) {
        printPrompt();
        std::string input = getInput();
        
        if (!input.empty()) {
            executeCommand(input);
        }
    }
}

void Shell::printWelcome() {
    std::cout << "\n";
    std::cout << "+========================================================+\n";
    std::cout << "|                    EduOS - OS Simulator               |\n";
    std::cout << "|              Command Line Operating System            |\n";
    std::cout << "|                                                       |\n";
    std::cout << "|  Type 'help' for available commands                  |\n";
    std::cout << "+========================================================+\n\n";
}

void Shell::printPrompt() {
    std::cout << "eduos@" << currentUser << "$ ";
}

std::string Shell::getInput() {
    std::string input;
    std::getline(std::cin, input);
    return input;
}

std::vector<std::string> Shell::parseCommand(const std::string& command) {
    std::vector<std::string> tokens;
    std::stringstream ss(command);
    std::string token;
    
    while (ss >> token) {
        tokens.push_back(token);
    }
    
    return tokens;
}

void Shell::registerCommands() {
    commands["help"] = "Display all available commands";
    commands["process"] = "Process management (create, list, kill)";
    commands["memory"] = "Memory management (allocate, free, show)";
    commands["scheduler"] = "CPU scheduling (fcfs, sjf, rr)";
    commands["file"] = "File system operations";
    commands["deadlock"] = "Deadlock detection";
    commands["clear"] = "Clear screen";
    commands["exit"] = "Exit the system";
}

void Shell::displayHelp() {
    std::cout << "\n===================================================\n";
    std::cout << "                    AVAILABLE COMMANDS\n";
    std::cout << "===================================================\n\n";
    
    for (const auto& cmd : commands) {
        std::cout << "  " << cmd.first << std::string(15 - cmd.first.length(), ' ') 
                  << "- " << cmd.second << "\n";
    }
    
    std::cout << "\nExamples:\n";
    std::cout << "  process create\n";
    std::cout << "  memory show\n";
    std::cout << "  scheduler fcfs\n";
    std::cout << "  file create test.txt\n";
    std::cout << "  deadlock check\n";
    std::cout << "===================================================\n\n";
}

void Shell::executeCommand(const std::string& command) {
    std::vector<std::string> tokens = parseCommand(command);
    
    if (tokens.empty()) return;
    
    std::string cmd = tokens[0];
    std::transform(cmd.begin(), cmd.end(), cmd.begin(), ::tolower);
    
    if (cmd == "help") {
        displayHelp();
    }
    else if (cmd == "process") {
        processMenu();
    }
    else if (cmd == "memory") {
        memoryMenu();
    }
    else if (cmd == "scheduler") {
        schedulerMenu();
    }
    else if (cmd == "file") {
        fileSystemMenu();
    }
    else if (cmd == "deadlock") {
        deadlockMenu();
    }
    else if (cmd == "clear") {
        system("cls");
    }
    else if (cmd == "exit" || cmd == "logout") {
        std::cout << "\nShutdown successful. Goodbye!\n\n";
        StorageManager::getInstance().saveAll();
        isRunning = false;
    }
    else {
        std::cout << "Command not found: " << cmd << ". Type 'help' for available commands.\n\n";
    }
}

void Shell::logout() {
    isRunning = false;
}
