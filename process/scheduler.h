#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>
#include <string>
#include "../process/process.h"

struct ScheduleResult {
    std::vector<std::pair<int, int>> ganttChart; // (PID, time)
    double avgWaitingTime;
    double avgTurnaroundTime;
};

class Scheduler {
public:
    static ScheduleResult fcfs(const std::vector<Process>& processes);
    static ScheduleResult sjf(const std::vector<Process>& processes);
    static ScheduleResult roundRobin(const std::vector<Process>& processes, int timeQuantum = 4);
    static void displayGanttChart(const ScheduleResult& result);
    static void displayStatistics(const ScheduleResult& result, int totalTime);
};

void schedulerMenu();

#endif // SCHEDULER_H
