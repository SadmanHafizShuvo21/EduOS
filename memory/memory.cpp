#include "memory.h"
#include "../storage/StorageManager.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <climits>

// ═══════════════════════════════════════════════════════════════════
//  Constructor / Destructor
// ═══════════════════════════════════════════════════════════════════

MemoryManager::MemoryManager(int totalSize)
    : totalMemory(totalSize), strategy(FIRST_FIT)
{
    memory.push_back(MemoryBlock(0, totalSize, true));
}

MemoryManager::~MemoryManager() {}

const std::vector<MemoryBlock>& MemoryManager::getBlocks() const {
    return memory;
}

void MemoryManager::setBlocks(const std::vector<MemoryBlock>& blocks) {
    memory = blocks;
    // Keep strategy unchanged, totalMemory remains constant.
}

// ═══════════════════════════════════════════════════════════════════
//  Allocate
// ═══════════════════════════════════════════════════════════════════

bool MemoryManager::allocateMemory(int processID,
                                   const std::string& processName,
                                   int requiredSize)
{
    // ── Validate size ──────────────────────────────────────────────
    if (requiredSize <= 0 || requiredSize > totalMemory) {
        std::cout << "\nError: Invalid memory size.\n\n";
        return false;
    }

    // ── FIX: Reject duplicate Process IDs ─────────────────────────
    //    Without this, freeMemory() always hits the first block with
    //    that PID, leaving ghost allocations behind.
    for (const auto& block : memory) {
        if (!block.isFree && block.processID == processID) {
            std::cout << "\nError: Process ID " << processID
                      << " is already loaded in memory.\n"
                      << "  Free it first before re-allocating.\n\n";
            return false;
        }
    }

    // ── Choose a free block ────────────────────────────────────────
    int blockIndex = -1;
    switch (strategy) {
        case FIRST_FIT: blockIndex = findFirstFit(requiredSize); break;
        case BEST_FIT:  blockIndex = findBestFit (requiredSize); break;
        case WORST_FIT: blockIndex = findWorstFit(requiredSize); break;
    }

    if (blockIndex == -1) {
        std::cout << "\nError: Not enough contiguous memory available.\n"
                  << "  Required : " << requiredSize  << " KB\n"
                  << "  Available: " << getFreeMemory() << " KB\n\n";
        return false;
    }

    // ── Save block metadata before we modify the vector ───────────
    //    (vector::insert can reallocate, invalidating references)
    int startAddr = memory[blockIndex].startAddress;
    int blockSize = memory[blockIndex].size;

    // ── Mark the chosen block as allocated ────────────────────────
    memory[blockIndex].size        = requiredSize;
    memory[blockIndex].isFree      = false;
    memory[blockIndex].processID   = processID;
    memory[blockIndex].processName = processName;

    // ── Split off the leftover free space ─────────────────────────
    if (blockSize > requiredSize) {
        MemoryBlock leftover(startAddr + requiredSize,
                             blockSize  - requiredSize,
                             true);
        memory.insert(memory.begin() + blockIndex + 1, leftover);
    }

    std::cout << "\n✓ Memory allocated successfully!\n"
              << "  Process : " << processName
              << " (PID: "      << processID << ")\n"
              << "  Size    : " << requiredSize << " KB\n"
              << "  Address : " << startAddr
              << " - "          << (startAddr + requiredSize - 1) << "\n\n";
    return true;
}

// ═══════════════════════════════════════════════════════════════════
//  Free
// ═══════════════════════════════════════════════════════════════════

bool MemoryManager::freeMemory(int processID)
{
    for (auto it = memory.begin(); it != memory.end(); ++it) {
        if (!it->isFree && it->processID == processID) {

            std::cout << "\n✓ Memory freed for process \"" << it->processName
                      << "\" (PID: " << processID << ")\n"
                      << "  Released: " << it->size << " KB\n\n";

            // Mark as free, clear metadata
            it->isFree      = true;
            it->processID   = -1;
            it->processName = "";

            // ── Coalesce with previous block if also free ──────────
            if (it != memory.begin()) {
                auto prev = std::prev(it);
                if (prev->isFree) {
                    prev->size += it->size;
                    it = memory.erase(it);
                    it = prev;          // step back so next-check works
                }
            }

            // ── Coalesce with next block if also free ──────────────
            if (std::next(it) != memory.end()) {
                auto next = std::next(it);
                if (next->isFree) {
                    it->size += next->size;
                    memory.erase(next);
                }
            }

            return true;
        }
    }

    std::cout << "\nError: No process with PID " << processID
              << " found in memory.\n\n";
    return false;
}

// ═══════════════════════════════════════════════════════════════════
//  Display
// ═══════════════════════════════════════════════════════════════════

void MemoryManager::displayMemory() const
{
    // Strategy label
    std::string stratName;
    switch (strategy) {
        case FIRST_FIT: stratName = "First Fit"; break;
        case BEST_FIT:  stratName = "Best Fit";  break;
        case WORST_FIT: stratName = "Worst Fit"; break;
    }

    std::cout << "\n" << std::string(80, '=') << "\n";
    std::cout << "  MEMORY STATUS  |  Total: " << totalMemory
              << " KB  |  Strategy: " << stratName << "\n";
    std::cout << std::string(80, '=') << "\n";

    // ── FIX: added setw(8) to the PID header column ───────────────
    std::cout << std::left
              << std::setw(12) << "Address"
              << std::setw(12) << "Size (KB)"
              << std::setw(12) << "Status"
              << std::setw(22) << "Process Name"
              << std::setw(8)  << "PID"
              << "\n";
    std::cout << std::string(80, '-') << "\n";

    for (const auto& block : memory) {
        std::string status = block.isFree ? "FREE" : "ALLOCATED";

        // ── FIX: truncate long names so PID column stays visible ───
        std::string nameField = block.isFree ? "-" : block.processName;
        if (nameField.length() > 21) {
            nameField = nameField.substr(0, 18) + "...";
        }

        std::string pidField = block.isFree ? "-"
                                            : std::to_string(block.processID);

        // ── FIX: setw applied to every column including PID ────────
        std::cout << std::left
                  << std::setw(12) << block.startAddress
                  << std::setw(12) << block.size
                  << std::setw(12) << status
                  << std::setw(22) << nameField
                  << std::setw(8)  << pidField
                  << "\n";
    }

    std::cout << std::string(80, '=') << "\n";
    std::cout << "  Used: "          << getUsedMemory()    << " KB"
              << "  |  Free: "       << getFreeMemory()     << " KB"
              << "  |  Fragmentation: " << getFragmentation() << "%\n\n";
}

// ═══════════════════════════════════════════════════════════════════
//  Defragment
// ═══════════════════════════════════════════════════════════════════

void MemoryManager::defragment()
{
    std::cout << "\nDefragmenting memory...\n";

    // Step 1 – compact all allocated blocks to the front
    int currentAddress = 0;
    std::vector<MemoryBlock> compacted;

    for (auto& block : memory) {
        if (!block.isFree) {
            block.startAddress = currentAddress;
            compacted.push_back(block);
            currentAddress += block.size;
        }
    }

    // Step 2 – one big free block for everything that remains
    if (currentAddress < totalMemory) {
        compacted.push_back(
            MemoryBlock(currentAddress, totalMemory - currentAddress, true));
    }

    memory = compacted;

    std::cout << "✓ Defragmentation complete!\n\n";
}

// ═══════════════════════════════════════════════════════════════════
//  Fit-finding helpers
// ═══════════════════════════════════════════════════════════════════

int MemoryManager::findFirstFit(int size) const
{
    for (int i = 0; i < (int)memory.size(); ++i) {
        if (memory[i].isFree && memory[i].size >= size)
            return i;
    }
    return -1;
}

int MemoryManager::findBestFit(int size) const
{
    int bestIdx = -1;
    int minSize = INT_MAX;

    for (int i = 0; i < (int)memory.size(); ++i) {
        if (memory[i].isFree && memory[i].size >= size
                              && memory[i].size <  minSize) {
            bestIdx = i;
            minSize = memory[i].size;
        }
    }
    return bestIdx;
}

int MemoryManager::findWorstFit(int size) const
{
    int worstIdx = -1;
    int maxSize  = -1;

    for (int i = 0; i < (int)memory.size(); ++i) {
        if (memory[i].isFree && memory[i].size >= size
                              && memory[i].size >  maxSize) {
            worstIdx = i;
            maxSize  = memory[i].size;
        }
    }
    return worstIdx;
}

// ═══════════════════════════════════════════════════════════════════
//  Stats
// ═══════════════════════════════════════════════════════════════════

int MemoryManager::getUsedMemory() const
{
    int used = 0;
    for (const auto& block : memory)
        if (!block.isFree) used += block.size;
    return used;
}

int MemoryManager::getFreeMemory() const
{
    int free = 0;
    for (const auto& block : memory)
        if (block.isFree) free += block.size;
    return free;
}

int MemoryManager::getFragmentation() const
{
    if (getFreeMemory() == 0) return 0;

    int freeBlocks = 0;
    for (const auto& block : memory)
        if (block.isFree) ++freeBlocks;

    return (freeBlocks > 1) ? ((freeBlocks - 1) * 100) / freeBlocks : 0;
}

void MemoryManager::setStrategy(AllocationStrategy strat)
{
    strategy = strat;
}

// ═══════════════════════════════════════════════════════════════════
//  Global instance
// ═══════════════════════════════════════════════════════════════════

MemoryManager globalMemoryManager(1024);

// ═══════════════════════════════════════════════════════════════════
//  Interactive menu
// ═══════════════════════════════════════════════════════════════════

// ── Safe integer read: returns false and clears cin on bad input ───
static bool readInt(int& out)
{
    if (std::cin >> out) {
        std::cin.ignore();
        return true;
    }
    std::cin.clear();
    std::cin.ignore(10000, '\n');
    std::cout << "\nError: Please enter a valid integer.\n";
    return false;
}

void memoryMenu()
{
    while (true) {
        std::cout << "\n" << std::string(60, '=') << "\n";
        std::cout << "               MEMORY MANAGEMENT\n";
        std::cout << std::string(60, '=') << "\n";
        std::cout << "  1. Allocate Memory\n";
        std::cout << "  2. Free Memory\n";
        std::cout << "  3. Display Memory Status\n";
        std::cout << "  4. Defragment Memory\n";
        std::cout << "  5. Set Allocation Strategy\n";
        std::cout << "  6. Back to Main Menu\n";
        std::cout << std::string(60, '-') << "\n";
        std::cout << "  Select option (1-6): ";

        int choice;
        if (!readInt(choice)) continue;

        switch (choice) {

            // ── Allocate ────────────────────────────────────────────
            case 1: {
                int pid, size;
                std::string name;

                std::cout << "\n  Enter Process ID   : ";
                if (!readInt(pid)) break;

                std::cout << "  Enter Process Name : ";
                std::getline(std::cin, name);
                if (name.empty()) {
                    std::cout << "\nError: Process name cannot be empty.\n";
                    break;
                }

                std::cout << "  Required memory (KB): ";
                if (!readInt(size)) break;

                globalMemoryManager.allocateMemory(pid, name, size);
                break;
            }

            // ── Free ────────────────────────────────────────────────
            case 2: {
                int pid;
                std::cout << "\n  Enter Process ID to free: ";
                if (!readInt(pid)) break;

                if (globalMemoryManager.freeMemory(pid)) {
                    StorageManager::getInstance().saveMemory();
                }
                break;
            }

            // ── Display ─────────────────────────────────────────────
            case 3: {
                globalMemoryManager.displayMemory();
                break;
            }

            // ── Defragment ──────────────────────────────────────────
            case 4: {
                globalMemoryManager.defragment();
                globalMemoryManager.displayMemory();
                break;
            }

            // ── Strategy ────────────────────────────────────────────
            case 5: {
                std::cout << "\n  1. First Fit\n"
                             "  2. Best Fit\n"
                             "  3. Worst Fit\n"
                             "  Select strategy (1-3): ";

                int strat;
                if (!readInt(strat)) break;

                switch (strat) {
                    case 1:
                        globalMemoryManager.setStrategy(FIRST_FIT);
                        StorageManager::getInstance().setAllocationStrategy(FIRST_FIT);
                        StorageManager::getInstance().saveSettings();
                        std::cout << "\n✓ Strategy set to First Fit.\n\n";
                        break;
                    case 2:
                        globalMemoryManager.setStrategy(BEST_FIT);
                        StorageManager::getInstance().setAllocationStrategy(BEST_FIT);
                        StorageManager::getInstance().saveSettings();
                        std::cout << "\n✓ Strategy set to Best Fit.\n\n";
                        break;
                    case 3:
                        globalMemoryManager.setStrategy(WORST_FIT);
                        StorageManager::getInstance().setAllocationStrategy(WORST_FIT);
                        StorageManager::getInstance().saveSettings();
                        std::cout << "\n✓ Strategy set to Worst Fit.\n\n";
                        break;
                    default:
                        std::cout << "\nError: Invalid strategy choice.\n\n";
                }
                break;
            }

            // ── Back ────────────────────────────────────────────────
            case 6: {
                return;
            }

            default: {
                std::cout << "\nError: Invalid option. Choose 1-6.\n\n";
            }
        }
    }
}