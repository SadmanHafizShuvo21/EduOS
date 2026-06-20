#pragma once

#include <string>
#include <vector>
#include <climits>

// ─────────────────────────────────────────────
//  Allocation strategies
// ─────────────────────────────────────────────
enum AllocationStrategy {
    FIRST_FIT,
    BEST_FIT,
    WORST_FIT
};

// ─────────────────────────────────────────────
//  A single contiguous block of memory
// ─────────────────────────────────────────────
struct MemoryBlock {
    int         startAddress;
    int         size;
    bool        isFree;
    int         processID;
    std::string processName;

    MemoryBlock(int start, int sz, bool free = true,
                int pid = -1, const std::string& name = "")
        : startAddress(start), size(sz), isFree(free),
          processID(pid), processName(name) {}
};

// ─────────────────────────────────────────────
//  Memory manager
// ─────────────────────────────────────────────
class MemoryManager {
public:
    explicit MemoryManager(int totalSize);
    ~MemoryManager();

    bool allocateMemory(int processID, const std::string& processName, int requiredSize);
    bool freeMemory(int processID);
    void displayMemory() const;
    void defragment();
    void setStrategy(AllocationStrategy strat);
    const std::vector<MemoryBlock>& getBlocks() const;
    void setBlocks(const std::vector<MemoryBlock>& blocks);

    int getUsedMemory()    const;
    int getFreeMemory()    const;
    int getFragmentation() const;

private:
    int                      totalMemory;
    AllocationStrategy       strategy;
    std::vector<MemoryBlock> memory;

    int findFirstFit(int size) const;
    int findBestFit (int size) const;
    int findWorstFit(int size) const;
};

// ─────────────────────────────────────────────
//  Global instance + menu
// ─────────────────────────────────────────────
extern MemoryManager globalMemoryManager;
void memoryMenu();