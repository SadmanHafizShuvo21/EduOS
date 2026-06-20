#ifndef DEADLOCK_H
#define DEADLOCK_H

#include <string>
#include <vector>
#include <map>

struct Resource {
    int resourceID;
    std::string resourceName;
    int available;
    int allocated;
    
    Resource(int id = 0, const std::string& name = "", int avail = 0)
        : resourceID(id), resourceName(name), available(avail), allocated(0) {}
};

struct ProcessRequest {
    int processID;
    int resourceID;
    int requestCount;
    
    ProcessRequest(int p_id = 0, int r_id = 0, int count = 0)
        : processID(p_id), resourceID(r_id), requestCount(count) {}
};

class DeadlockDetector {
private:
    std::vector<Resource> resources;
    std::vector<ProcessRequest> requests;
    std::vector<std::vector<int>> allocationMatrix;
    std::vector<std::vector<int>> requestMatrix;
    
public:
    DeadlockDetector();
    ~DeadlockDetector();
    
    void addResource(int resourceID, const std::string& name, int available);
    void addProcess(int processID, int resourceID, int requestCount);
    bool detectDeadlock();
    void displayResourceStatus() const;
    void displayDeadlockAnalysis();
    void clearSystem();
    
private:
    bool isSafeState();
    std::vector<int> findCycle();
};

void deadlockMenu();

#endif // DEADLOCK_H
