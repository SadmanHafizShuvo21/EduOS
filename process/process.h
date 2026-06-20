#ifndef PROCESS_H
#define PROCESS_H

#include <string>
#include <vector>
#include <iostream>

enum ProcessState {
    READY,
    RUNNING,
    WAITING,
    TERMINATED
};

struct Process {
    int pid;
    std::string name;
    int burstTime;
    int arrivalTime;
    int priority;
    ProcessState state;
    
    Process(int p_id, const std::string& p_name, int burst, int arrival = 0, int p = 0)
        : pid(p_id), name(p_name), burstTime(burst), arrivalTime(arrival), priority(p), state(READY) {}
};

class ProcessManager {
private:
    std::vector<Process> processes;
    int nextPID;
    
public:
    ProcessManager();
    ~ProcessManager();
    
    void createProcess(const std::string& name, int burstTime, int priority = 0);
    void addProcess(const Process& process);
    void listProcesses() const;
    void killProcess(int pid);
    bool processExists(int pid) const;
    const std::vector<Process>& getProcesses() const;
    void clearAllProcesses();
    int getNextPID() const;
    void setNextPID(int pid);
    int getTotalWaitingTime() const;
    int getTotalTurnaroundTime() const;
};

extern ProcessManager globalProcessManager;

extern ProcessManager globalProcessManager;

void processMenu();

#endif // PROCESS_H
