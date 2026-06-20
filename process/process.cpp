#include "process.h"
#include "../storage/StorageManager.h"
#include <iostream>
#include <iomanip>

ProcessManager::ProcessManager() : nextPID(1000) {}

ProcessManager::~ProcessManager() {}

void ProcessManager::createProcess(const std::string& name, int burstTime, int priority) {
    if (burstTime <= 0) {
        std::cout << "Error: Burst time must be positive.\n\n";
        return;
    }
    
    Process newProcess(nextPID++, name, burstTime, 0, priority);
    processes.push_back(newProcess);
    
    std::cout << "\n✓ Process created successfully!\n";
    std::cout << "  PID: " << newProcess.pid << "\n";
    std::cout << "  Name: " << name << "\n";
    std::cout << "  Burst Time: " << burstTime << " ms\n";
    std::cout << "  Priority: " << priority << "\n\n";
}

void ProcessManager::listProcesses() const {
    if (processes.empty()) {
        std::cout << "\nNo processes found.\n\n";
        return;
    }
    
    std::cout << "\n" << std::string(80, '=') << "\n";
    std::cout << std::left << std::setw(10) << "PID"
              << std::setw(20) << "Name"
              << std::setw(15) << "Burst Time"
              << std::setw(15) << "Priority"
              << std::setw(15) << "State" << "\n";
    std::cout << std::string(80, '=') << "\n";
    
    for (const auto& proc : processes) {
        std::string stateStr;
        switch (proc.state) {
            case READY: stateStr = "Ready"; break;
            case RUNNING: stateStr = "Running"; break;
            case WAITING: stateStr = "Waiting"; break;
            case TERMINATED: stateStr = "Terminated"; break;
        }
        
        std::cout << std::left << std::setw(10) << proc.pid
                  << std::setw(20) << proc.name
                  << std::setw(15) << proc.burstTime
                  << std::setw(15) << proc.priority
                  << std::setw(15) << stateStr << "\n";
    }
    std::cout << std::string(80, '=') << "\n\n";
}

void ProcessManager::killProcess(int pid) {
    for (auto& proc : processes) {
        if (proc.pid == pid) {
            proc.state = TERMINATED;
            std::cout << "\n✓ Process " << pid << " killed successfully.\n\n";
            return;
        }
    }
    std::cout << "\nError: Process with PID " << pid << " not found.\n\n";
}

bool ProcessManager::processExists(int pid) const {
    for (const auto& proc : processes) {
        if (proc.pid == pid) return true;
    }
    return false;
}

const std::vector<Process>& ProcessManager::getProcesses() const {
    return processes;
}

void ProcessManager::clearAllProcesses() {
    processes.clear();
    nextPID = 1000;
}

void ProcessManager::addProcess(const Process& process) {
    processes.push_back(process);
    if (process.pid >= nextPID) {
        nextPID = process.pid + 1;
    }
}

int ProcessManager::getNextPID() const {
    return nextPID;
}

void ProcessManager::setNextPID(int pid) {
    nextPID = pid;
}

// Global ProcessManager instance
ProcessManager globalProcessManager;

void processMenu() {
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "               PROCESS MANAGEMENT\n";
    std::cout << std::string(60, '=') << "\n";
    std::cout << "1. Create Process\n";
    std::cout << "2. List Processes\n";
    std::cout << "3. Kill Process\n";
    std::cout << "4. Back to Main Menu\n";
    std::cout << "Select option (1-4): ";
    
    int choice;
    std::cin >> choice;
    std::cin.ignore();
    
    switch (choice) {
        case 1: {
            std::string name;
            int burstTime, priority;
            
            std::cout << "\nEnter process name: ";
            std::getline(std::cin, name);
            
            std::cout << "Enter burst time (ms): ";
            std::cin >> burstTime;
            
            std::cout << "Enter priority (0-10): ";
            std::cin >> priority;
            std::cin.ignore();
            
            globalProcessManager.createProcess(name, burstTime, priority);
            StorageManager::getInstance().saveProcesses();
            break;
        }
        case 2: {
            globalProcessManager.listProcesses();
            break;
        }
        case 3: {
            int pid;
            std::cout << "\nEnter PID to kill: ";
            std::cin >> pid;
            std::cin.ignore();
            
            globalProcessManager.killProcess(pid);
            StorageManager::getInstance().saveProcesses();
            break;
        }
        case 4: {
            return;
        }
        default: {
            std::cout << "\nInvalid option!\n\n";
        }
    }
}
