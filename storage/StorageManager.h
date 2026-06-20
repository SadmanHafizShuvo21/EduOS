#ifndef STORAGE_MANAGER_H
#define STORAGE_MANAGER_H

#include <filesystem>
#include <string>
#include <vector>
#include <map>
#include "../process/process.h"
#include "../memory/memory.h"
#include "../filesystem/file_system.h"

struct Settings {
    int defaultTimeQuantum = 4;
    AllocationStrategy allocationStrategy = FIRST_FIT;
    std::string currentUser = "student";
};

class StorageManager {
public:
    static StorageManager& getInstance();

    void initialize();
    void loadAll();
    void saveAll();

    void saveProcesses();
    void loadProcesses();

    void saveMemory();
    void loadMemory();

    void saveFileSystem();
    void loadFileSystem();

    void saveSettings();
    void loadSettings();
    void saveLogs();

    const Settings& getSettings() const;
    void setDefaultTimeQuantum(int timeQuantum);
    void setAllocationStrategy(AllocationStrategy strat);
    void setCurrentUser(const std::string& user);

    const std::filesystem::path& getDataDirectory() const;

private:
    StorageManager();
    ~StorageManager();
    StorageManager(const StorageManager&) = delete;
    StorageManager& operator=(const StorageManager&) = delete;

    std::filesystem::path findOrCreateDataDirectory() const;
    std::string processStateToString(ProcessState state) const;
    ProcessState parseProcessState(const std::string& token) const;

    std::filesystem::path dataDirectory;
    std::filesystem::path processesFile;
    std::filesystem::path memoryFile;
    std::filesystem::path filesystemFile;
    std::filesystem::path settingsFile;
    std::filesystem::path logsFile;

    Settings settings;
};

#endif // STORAGE_MANAGER_H
