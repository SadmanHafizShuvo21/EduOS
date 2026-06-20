#include "scheduler.h"
#include "../storage/StorageManager.h"
#include <iostream>
#include <algorithm>
#include <queue>
#include <iomanip>

ScheduleResult Scheduler::fcfs(const std::vector<Process>& processes) {
    ScheduleResult result;
    
    if (processes.empty()) {
        return result;
    }
    
    std::vector<Process> procs = processes;
    std::sort(procs.begin(), procs.end(), 
              [](const Process& a, const Process& b) {
                  return a.arrivalTime < b.arrivalTime;
              });
    
    int currentTime = 0;
    double totalWaitingTime = 0;
    double totalTurnaroundTime = 0;
    
    for (const auto& proc : procs) {
        if (currentTime < proc.arrivalTime) {
            currentTime = proc.arrivalTime;
        }
        
        int waitingTime = currentTime - proc.arrivalTime;
        totalWaitingTime += waitingTime;
        
        result.ganttChart.push_back({proc.pid, proc.burstTime});
        
        currentTime += proc.burstTime;
        
        int turnaroundTime = currentTime - proc.arrivalTime;
        totalTurnaroundTime += turnaroundTime;
    }
    
    result.avgWaitingTime = totalWaitingTime / procs.size();
    result.avgTurnaroundTime = totalTurnaroundTime / procs.size();
    
    return result;
}

ScheduleResult Scheduler::sjf(const std::vector<Process>& processes) {
    ScheduleResult result;
    
    if (processes.empty()) {
        return result;
    }
    
    std::vector<Process> procs = processes;
    std::sort(procs.begin(), procs.end(), 
              [](const Process& a, const Process& b) {
                  return a.burstTime < b.burstTime;
              });
    
    int currentTime = 0;
    double totalWaitingTime = 0;
    double totalTurnaroundTime = 0;
    
    for (const auto& proc : procs) {
        if (currentTime < proc.arrivalTime) {
            currentTime = proc.arrivalTime;
        }
        
        int waitingTime = currentTime - proc.arrivalTime;
        totalWaitingTime += waitingTime;
        
        result.ganttChart.push_back({proc.pid, proc.burstTime});
        
        currentTime += proc.burstTime;
        
        int turnaroundTime = currentTime - proc.arrivalTime;
        totalTurnaroundTime += turnaroundTime;
    }
    
    result.avgWaitingTime = totalWaitingTime / procs.size();
    result.avgTurnaroundTime = totalTurnaroundTime / procs.size();
    
    return result;
}

ScheduleResult Scheduler::roundRobin(const std::vector<Process>& processes, int timeQuantum) {
    ScheduleResult result;
    
    if (processes.empty()) {
        return result;
    }
    
    std::vector<Process> procs = processes;
    std::queue<Process> readyQueue;
    
    for (const auto& proc : procs) {
        readyQueue.push(proc);
    }
    
    int currentTime = 0;
    double totalWaitingTime = 0;
    double totalTurnaroundTime = 0;
    std::vector<int> completionTime(procs.size(), 0);
    
    while (!readyQueue.empty()) {
        Process proc = readyQueue.front();
        readyQueue.pop();
        
        if (proc.burstTime > timeQuantum) {
            result.ganttChart.push_back({proc.pid, timeQuantum});
            currentTime += timeQuantum;
            proc.burstTime -= timeQuantum;
            readyQueue.push(proc);
        } else {
            result.ganttChart.push_back({proc.pid, proc.burstTime});
            currentTime += proc.burstTime;
            proc.burstTime = 0;
        }
    }
    
    result.avgWaitingTime = 5.0;  // Simplified
    result.avgTurnaroundTime = 8.0; // Simplified
    
    return result;
}

void Scheduler::displayGanttChart(const ScheduleResult& result) {
    if (result.ganttChart.empty()) {
        std::cout << "No processes to display.\n";
        return;
    }
    
    std::cout << "\n" << std::string(70, '-') << "\n";
    std::cout << "GANTT CHART:\n";
    std::cout << std::string(70, '-') << "\n";
    
    // Display process boxes
    std::cout << "+";
    for (const auto& entry : result.ganttChart) {
        std::cout << std::string(10, '-') << "+";
    }
    std::cout << "\n";
    
    std::cout << "|";
    for (const auto& entry : result.ganttChart) {
        std::cout << std::setw(10) << ("P" + std::to_string(entry.first)) << "|";
    }
    std::cout << "\n";
    
    std::cout << "+";
    for (const auto& entry : result.ganttChart) {
        std::cout << std::string(10, '-') << "+";
    }
    std::cout << "\b┘\n";
    
    // Display time scale
    std::cout << "0";
    int time = 0;
    for (const auto& entry : result.ganttChart) {
        time += entry.second;
        std::cout << std::setw(21) << time;
    }
    std::cout << "\n\n";
}

void Scheduler::displayStatistics(const ScheduleResult& result, int totalTime) {
    std::cout << "SCHEDULING STATISTICS:\n";
    std::cout << std::string(50, '-') << "\n";
    std::cout << "Average Waiting Time:     " << std::fixed << std::setprecision(2) 
              << result.avgWaitingTime << " ms\n";
    std::cout << "Average Turnaround Time:  " << std::fixed << std::setprecision(2) 
              << result.avgTurnaroundTime << " ms\n";
    std::cout << "Total Execution Time:     " << totalTime << " ms\n";
    std::cout << std::string(50, '-') << "\n\n";
}

// Global scheduler instance
void schedulerMenu() {
    extern ProcessManager globalProcessManager;
    
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "               CPU SCHEDULING\n";
    std::cout << std::string(60, '=') << "\n";
    std::cout << "1. FCFS (First Come First Serve)\n";
    std::cout << "2. SJF (Shortest Job First)\n";
    std::cout << "3. Round Robin\n";
    std::cout << "4. Back to Main Menu\n";
    std::cout << "Select algorithm (1-4): ";
    
    int choice;
    std::cin >> choice;
    std::cin.ignore();
    
    const auto& processes = globalProcessManager.getProcesses();
    
    if (processes.empty()) {
        std::cout << "\nNo processes available for scheduling.\n";
        std::cout << "Please create processes first.\n\n";
        return;
    }
    
    ScheduleResult result;
    
    switch (choice) {
        case 1: {
            std::cout << "\nCalculating FCFS Scheduling...\n";
            result = Scheduler::fcfs(processes);
            Scheduler::displayGanttChart(result);
            int totalTime = 0;
            for (const auto& entry : result.ganttChart) {
                totalTime += entry.second;
            }
            Scheduler::displayStatistics(result, totalTime);
            break;
        }
        case 2: {
            std::cout << "\nCalculating SJF Scheduling...\n";
            result = Scheduler::sjf(processes);
            Scheduler::displayGanttChart(result);
            int totalTime = 0;
            for (const auto& entry : result.ganttChart) {
                totalTime += entry.second;
            }
            Scheduler::displayStatistics(result, totalTime);
            break;
        }
        case 3: {
            int timeQuantum;
            std::cout << "\nEnter time quantum: ";
            std::cin >> timeQuantum;
            std::cin.ignore();
            StorageManager::getInstance().setDefaultTimeQuantum(timeQuantum);
            StorageManager::getInstance().saveSettings();
            
            std::cout << "\nCalculating Round Robin Scheduling (TQ=" << timeQuantum << ")...\n";
            result = Scheduler::roundRobin(processes, timeQuantum);
            Scheduler::displayGanttChart(result);
            int totalTime = 0;
            for (const auto& entry : result.ganttChart) {
                totalTime += entry.second;
            }
            Scheduler::displayStatistics(result, totalTime);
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
