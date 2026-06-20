#include "deadlock.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

DeadlockDetector::DeadlockDetector() {}

DeadlockDetector::~DeadlockDetector() {}

void DeadlockDetector::addResource(int resourceID, const std::string& name, int available) {
    resources.push_back(Resource(resourceID, name, available));
    std::cout << "✓ Resource added: " << name << " (Available: " << available << ")\n";
}

void DeadlockDetector::addProcess(int processID, int resourceID, int requestCount) {
    requests.push_back(ProcessRequest(processID, resourceID, requestCount));
    std::cout << "✓ Request added: Process " << processID << " requesting Resource " << resourceID << "\n";
}

bool DeadlockDetector::detectDeadlock() {
    if (resources.empty() || requests.empty()) {
        std::cout << "\nNo resources or processes defined.\n";
        return false;
    }
    
    // Simulate a simple circular wait detection
    std::map<int, int> processToResource;
    std::map<int, int> resourceToProcess;
    
    for (const auto& req : requests) {
        processToResource[req.processID] = req.resourceID;
        resourceToProcess[req.resourceID] = req.processID;
    }
    
    // Check for circular wait patterns
    for (const auto& req : requests) {
        int currentProcess = req.processID;
        int currentResource = req.resourceID;
        
        // Check if this leads to a cycle
        for (int i = 0; i < requests.size(); ++i) {
            if (requests[i].processID == currentProcess && 
                processToResource.count(requests[i].resourceID)) {
                return true;
            }
        }
    }
    
    return false;
}

void DeadlockDetector::displayResourceStatus() const {
    if (resources.empty()) {
        std::cout << "\nNo resources defined.\n\n";
        return;
    }
    
    std::cout << "\n" << std::string(70, '=') << "\n";
    std::cout << "RESOURCE STATUS\n";
    std::cout << std::string(70, '=') << "\n";
    
    std::cout << std::left << std::setw(15) << "Resource ID"
              << std::setw(25) << "Name"
              << std::setw(15) << "Available"
              << "Allocated\n";
    std::cout << std::string(70, '-') << "\n";
    
    for (const auto& res : resources) {
        std::cout << std::left << std::setw(15) << res.resourceID
                  << std::setw(25) << res.resourceName
                  << std::setw(15) << res.available
                  << res.allocated << "\n";
    }
    
    std::cout << std::string(70, '=') << "\n\n";
}

void DeadlockDetector::displayDeadlockAnalysis() {
    std::cout << "\n" << std::string(70, '=') << "\n";
    std::cout << "DEADLOCK ANALYSIS\n";
    std::cout << std::string(70, '=') << "\n";
    
    std::cout << "\nWait-For Graph Analysis:\n";
    std::cout << std::string(70, '-') << "\n";
    
    if (requests.empty()) {
        std::cout << "No process requests defined.\n";
    } else {
        for (const auto& req : requests) {
            std::cout << "Process " << req.processID 
                      << " → Resource " << req.resourceID 
                      << " (Requested: " << req.requestCount << ")\n";
        }
    }
    
    std::cout << std::string(70, '-') << "\n";
    
    bool deadlockDetected = detectDeadlock();
    
    std::cout << "\nDeadlock Status: ";
    if (deadlockDetected) {
        std::cout << "⚠ DEADLOCK DETECTED!\n\n";
        std::cout << "Actions to resolve:\n";
        std::cout << "  1. Terminate one or more processes\n";
        std::cout << "  2. Preempt resources from processes\n";
        std::cout << "  3. Restart the system\n";
    } else {
        std::cout << "✓ NO DEADLOCK\n";
    }
    
    std::cout << "\nDeadlock Conditions:\n";
    std::cout << "  1. Mutual Exclusion: " << (requests.size() > 0 ? "YES" : "NO") << "\n";
    std::cout << "  2. Hold and Wait: " << (requests.size() > 1 ? "YES" : "NO") << "\n";
    std::cout << "  3. No Preemption: YES\n";
    std::cout << "  4. Circular Wait: " << (deadlockDetected ? "YES" : "NO") << "\n";
    
    std::cout << std::string(70, '=') << "\n\n";
}

void DeadlockDetector::clearSystem() {
    resources.clear();
    requests.clear();
    allocationMatrix.clear();
    requestMatrix.clear();
    std::cout << "✓ System cleared.\n\n";
}

bool DeadlockDetector::isSafeState() {
    // Banker's Algorithm (simplified)
    return !detectDeadlock();
}

// Global DeadlockDetector instance
DeadlockDetector globalDeadlockDetector;

void deadlockMenu() {
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "               DEADLOCK DETECTION\n";
    std::cout << std::string(60, '=') << "\n";
    std::cout << "1. Add Resource\n";
    std::cout << "2. Add Process Request\n";
    std::cout << "3. Check for Deadlock\n";
    std::cout << "4. Display Resource Status\n";
    std::cout << "5. Display Analysis\n";
    std::cout << "6. Clear System\n";
    std::cout << "7. Back to Main Menu\n";
    std::cout << "Select option (1-7): ";
    
    int choice;
    std::cin >> choice;
    std::cin.ignore();
    
    switch (choice) {
        case 1: {
            int resourceID, available;
            std::string resourceName;
            
            std::cout << "\nEnter resource ID: ";
            std::cin >> resourceID;
            std::cin.ignore();
            
            std::cout << "Enter resource name: ";
            std::getline(std::cin, resourceName);
            
            std::cout << "Enter available count: ";
            std::cin >> available;
            std::cin.ignore();
            
            globalDeadlockDetector.addResource(resourceID, resourceName, available);
            std::cout << "\n";
            break;
        }
        case 2: {
            int processID, resourceID, requestCount;
            
            std::cout << "\nEnter process ID: ";
            std::cin >> processID;
            
            std::cout << "Enter resource ID: ";
            std::cin >> resourceID;
            
            std::cout << "Enter request count: ";
            std::cin >> requestCount;
            std::cin.ignore();
            
            globalDeadlockDetector.addProcess(processID, resourceID, requestCount);
            std::cout << "\n";
            break;
        }
        case 3: {
            std::cout << "\nAnalyzing for deadlock...\n";
            globalDeadlockDetector.displayDeadlockAnalysis();
            break;
        }
        case 4: {
            globalDeadlockDetector.displayResourceStatus();
            break;
        }
        case 5: {
            globalDeadlockDetector.displayDeadlockAnalysis();
            break;
        }
        case 6: {
            globalDeadlockDetector.clearSystem();
            break;
        }
        case 7: {
            return;
        }
        default: {
            std::cout << "\nInvalid option!\n\n";
        }
    }
}
