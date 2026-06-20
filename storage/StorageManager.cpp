#include "StorageManager.h"
#include <charconv>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <sstream>
#include <vector>

using namespace std;
namespace fs = std::filesystem;

namespace {
    string trimWhitespace(string value) {
        size_t start = 0;
        while (start < value.size() && isspace(static_cast<unsigned char>(value[start]))) {
            start++;
        }
        size_t end = value.size();
        while (end > start && isspace(static_cast<unsigned char>(value[end - 1]))) {
            end--;
        }
        return value.substr(start, end - start);
    }

    bool parseInteger(const string& token, int& result) {
        string trimmed = trimWhitespace(token);
        if (trimmed.empty()) {
            return false;
        }

        const char* begin = trimmed.data();
        const char* end = begin + trimmed.size();
        auto parseResult = std::from_chars(begin, end, result);
        return parseResult.ec == std::errc() && parseResult.ptr == end;
    }
}

StorageManager& StorageManager::getInstance() {
    static StorageManager instance;
    return instance;
}

StorageManager::StorageManager() {
    dataDirectory = findOrCreateDataDirectory();
    processesFile   = dataDirectory / "processes.dat";
    memoryFile      = dataDirectory / "memory.dat";
    filesystemFile  = dataDirectory / "filesystem.dat";
    settingsFile    = dataDirectory / "settings.dat";
    logsFile        = dataDirectory / "logs.dat";
}

StorageManager::~StorageManager() {}

filesystem::path StorageManager::findOrCreateDataDirectory() const {
    fs::path path = fs::current_path() / "data";
    if (!fs::exists(path)) {
        fs::create_directories(path);
    }
    return path;
}

void StorageManager::initialize() {
    loadAll();
}

void StorageManager::loadAll() {
    cout << "[BOOT] Loading EduOS...\n";
    loadProcesses();
    loadMemory();
    loadFileSystem();
    loadSettings();
    globalMemoryManager.setStrategy(settings.allocationStrategy);
    cout << "[BOOT] System restored successfully.\n";
}

void StorageManager::saveAll() {
    cout << "[SHUTDOWN] Saving processes...\n";
    saveProcesses();
    cout << "[SHUTDOWN] Saving memory...\n";
    saveMemory();
    cout << "[SHUTDOWN] Saving file system...\n";
    saveFileSystem();
    cout << "[SHUTDOWN] Saving settings...\n";
    saveSettings();
    cout << "[SHUTDOWN] Saving logs...\n";
    saveLogs();
    cout << "[SHUTDOWN] Shutdown completed successfully.\n";
}

const Settings& StorageManager::getSettings() const {
    return settings;
}

void StorageManager::setDefaultTimeQuantum(int timeQuantum) {
    settings.defaultTimeQuantum = timeQuantum;
}

void StorageManager::setAllocationStrategy(AllocationStrategy strat) {
    settings.allocationStrategy = strat;
}

void StorageManager::setCurrentUser(const std::string& user) {
    settings.currentUser = user;
}

const filesystem::path& StorageManager::getDataDirectory() const {
    return dataDirectory;
}

void StorageManager::saveProcesses() {
    ofstream out(processesFile, ios::trunc);
    if (!out.is_open()) {
        cerr << "Error: Unable to write processes file.\n";
        return;
    }

    const auto& processes = globalProcessManager.getProcesses();
    for (const auto& proc : processes) {
        out << proc.pid << '\t'
            << proc.name << '\t'
            << proc.burstTime << '\t'
            << proc.arrivalTime << '\t'
            << proc.priority << '\t'
            << processStateToString(proc.state) << '\n';
    }
}

void StorageManager::loadProcesses() {
    cout << "[BOOT] Loading processes from " << processesFile << "...\n";
    ifstream in(processesFile);
    if (!in.is_open()) {
        return;
    }

    globalProcessManager.clearAllProcesses();
    string line;
    int lineNumber = 0;

    while (getline(in, line)) {
        lineNumber++;
        if (line.empty()) {
            continue;
        }

        string trimmedLine = trimWhitespace(line);
        if (trimmedLine.empty()) {
            continue;
        }

        cout << "[DEBUG] Parsing processes line " << lineNumber << ": '" << trimmedLine << "'\n";

        stringstream ss(trimmedLine);
        int pid = 0;
        string name;
        int burst = 0;
        int arrival = 0;
        int priority = 0;
        string stateToken;

        if (!(ss >> pid >> name >> burst >> arrival >> priority >> stateToken)) {
            cerr << "Warning: Invalid process entry at line " << lineNumber << ": '" << trimmedLine << "'\n";
            continue;
        }

        Process proc(pid, name, burst, arrival, priority);
        proc.state = parseProcessState(stateToken);
        globalProcessManager.addProcess(proc);
    }
}

void StorageManager::saveMemory() {
    ofstream out(memoryFile, ios::trunc);
    if (!out.is_open()) {
        cerr << "Error: Unable to write memory file.\n";
        return;
    }

    const auto& blocks = globalMemoryManager.getBlocks();
    for (const auto& block : blocks) {
        out << block.startAddress << '\t'
            << block.size << '\t'
            << block.isFree << '\t'
            << block.processID << '\t'
            << block.processName << '\n';
    }
}

void StorageManager::loadMemory() {
    cout << "[BOOT] Loading memory from " << memoryFile << "...\n";
    ifstream in(memoryFile);
    if (!in.is_open()) {
        return;
    }

    vector<MemoryBlock> blocks;
    string line;
    int lineNumber = 0;

    while (getline(in, line)) {
        lineNumber++;
        if (line.empty()) {
            continue;
        }

        string trimmedLine = trimWhitespace(line);
        if (trimmedLine.empty()) {
            continue;
        }

        cout << "[DEBUG] Parsing memory line " << lineNumber << ": '" << trimmedLine << "'\n";

        vector<string> parts;
        size_t startPos = 0;
        while (parts.size() < 4) {
            size_t tabPos = trimmedLine.find('\t', startPos);
            if (tabPos == string::npos) {
                break;
            }
            parts.push_back(trimWhitespace(trimmedLine.substr(startPos, tabPos - startPos)));
            startPos = tabPos + 1;
        }
        parts.push_back(trimWhitespace(trimmedLine.substr(startPos)));

        if (parts.size() != 5) {
            cerr << "Warning: Invalid memory entry format at line " << lineNumber << ": '" << trimmedLine << "'\n";
            continue;
        }

        int startAddress = 0;
        int size = 0;
        int isFreeInt = 0;
        int pid = 0;
        const string& processName = parts[4];

        if (!parseInteger(parts[0], startAddress) || !parseInteger(parts[1], size) || !parseInteger(parts[2], isFreeInt) || !parseInteger(parts[3], pid)) {
            cerr << "Warning: Invalid numeric memory data at line " << lineNumber << ": '" << trimmedLine << "'\n";
            continue;
        }

        blocks.emplace_back(startAddress, size, isFreeInt != 0, pid, processName);
    }

    if (!blocks.empty()) {
        globalMemoryManager.setBlocks(blocks);
    }
}

void StorageManager::saveFileSystem() {
    ofstream out(filesystemFile, ios::trunc);
    if (!out.is_open()) {
        cerr << "Error: Unable to write filesystem file.\n";
        return;
    }

    const auto& files = globalFileSystem.getFiles();
    for (const auto& entry : files) {
        out << entry.second.name << '\n'
            << entry.second.size << '\n'
            << entry.second.createdDate << '\n'
            << entry.second.modifiedDate << '\n'
            << entry.second.content << "\n---END_FILE---\n";
    }
}

void StorageManager::loadFileSystem() {
    cout << "[BOOT] Loading file system from " << filesystemFile << "...\n";
    ifstream in(filesystemFile);
    if (!in.is_open()) {
        return;
    }

    map<string, File> loadedFiles;
    string name;
    int fileNumber = 0;

    while (getline(in, name)) {
        if (name.empty()) {
            continue;
        }
        fileNumber++;
        File file;
        file.name = trimWhitespace(name);

        if (file.name.empty()) {
            cerr << "Warning: Skipping unnamed file entry at file system line " << fileNumber << "\n";
            continue;
        }

        string sizeLine;
        while (getline(in, sizeLine) && sizeLine.empty()) {
            // skip empty lines caused by legacy newline handling
        }
        if (sizeLine.empty()) {
            cerr << "Warning: Missing size for file '" << file.name << "'\n";
            break;
        }

        cout << "[DEBUG] Parsing file size for '" << file.name << "': '" << sizeLine << "'\n";
        if (!parseInteger(sizeLine, file.size) || file.size < 0) {
            cerr << "Warning: Invalid size for file '" << file.name << "': '" << sizeLine << "'\n";
            continue;
        }

        if (!getline(in, file.createdDate) || !getline(in, file.modifiedDate)) {
            cerr << "Warning: Incomplete metadata for file '" << file.name << "'\n";
            continue;
        }

        string content;
        string contentLine;
        while (getline(in, contentLine) && contentLine != "---END_FILE---") {
            content += contentLine;
            if (!in.eof()) {
                content += '\n';
            }
        }

        if (!content.empty() && content.back() == '\n') {
            content.pop_back();
        }

        file.content = content;
        loadedFiles[file.name] = file;
    }

    if (!loadedFiles.empty()) {
        globalFileSystem.setFiles(loadedFiles);
    }
}

void StorageManager::saveSettings() {
    ofstream out(settingsFile, ios::trunc);
    if (!out.is_open()) {
        cerr << "Error: Unable to write settings file.\n";
        return;
    }

    out << "defaultTimeQuantum=" << settings.defaultTimeQuantum << '\n';
    out << "allocationStrategy=" << static_cast<int>(settings.allocationStrategy) << '\n';
    out << "currentUser=" << settings.currentUser << '\n';
}

void StorageManager::loadSettings() {
    cout << "[BOOT] Loading settings from " << settingsFile << "...\n";
    ifstream in(settingsFile);
    if (!in.is_open()) {
        return;
    }

    string line;
    int lineNumber = 0;
    while (getline(in, line)) {
        lineNumber++;
        if (line.empty()) {
            continue;
        }

        cout << "[DEBUG] Parsing settings line " << lineNumber << ": '" << line << "'\n";

        if (line.rfind("defaultTimeQuantum=", 0) == 0) {
            string value = trimWhitespace(line.substr(18));
            if (!value.empty()) {
                int parsed = 0;
                if (parseInteger(value, parsed)) {
                    settings.defaultTimeQuantum = parsed;
                } else {
                    cerr << "Warning: Invalid defaultTimeQuantum value in settings.dat at line " << lineNumber << ": '" << value << "'\n";
                }
            }
        } else if (line.rfind("allocationStrategy=", 0) == 0) {
            string value = trimWhitespace(line.substr(18));
            if (!value.empty()) {
                int parsed = 0;
                if (parseInteger(value, parsed)) {
                    settings.allocationStrategy = static_cast<AllocationStrategy>(parsed);
                } else {
                    cerr << "Warning: Invalid allocationStrategy value in settings.dat at line " << lineNumber << ": '" << value << "'\n";
                }
            }
        } else if (line.rfind("currentUser=", 0) == 0) {
            settings.currentUser = line.substr(12);
        }
    }
}

void StorageManager::saveLogs() {
    try {
        fs::path source = dataDirectory / "system.log";
        if (fs::exists(source)) {
            fs::copy_file(source, logsFile, fs::copy_options::overwrite_existing);
        }
    } catch (const fs::filesystem_error& e) {
        cerr << "Error saving logs: " << e.what() << "\n";
    }
}

string StorageManager::processStateToString(ProcessState state) const {
    switch (state) {
        case READY: return "READY";
        case RUNNING: return "RUNNING";
        case WAITING: return "WAITING";
        case TERMINATED: return "TERMINATED";
        default: return "READY";
    }
}

ProcessState StorageManager::parseProcessState(const string& token) const {
    if (token == "RUNNING") return RUNNING;
    if (token == "WAITING") return WAITING;
    if (token == "TERMINATED") return TERMINATED;
    return READY;
}
