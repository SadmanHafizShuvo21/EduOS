#include "logger.h"

std::ofstream Logger::logFile;
bool Logger::initialized = false;

void Logger::initialize(const std::string& filename) {
    logFile.open(filename, std::ios::app);
    initialized = true;
}

void Logger::log(LogLevel level, const std::string& message) {
    if (!initialized) return;
    
    std::string levelStr = getLevelString(level);
    std::string timestamp = getCurrentTime();
    
    logFile << "[" << timestamp << "] [" << levelStr << "] " << message << "\n";
    logFile.flush();
}

void Logger::info(const std::string& message) {
    log(INFO, message);
}

void Logger::warning(const std::string& message) {
    log(WARNING, message);
}

void Logger::error(const std::string& message) {
    log(ERROR_LEVEL, message);
}

void Logger::debug(const std::string& message) {
    log(DEBUG, message);
}

void Logger::close() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

std::string Logger::getLevelString(LogLevel level) {
    switch (level) {
        case INFO: return "INFO";
        case WARNING: return "WARNING";
        case ERROR_LEVEL: return "ERROR";
        case DEBUG: return "DEBUG";
        default: return "UNKNOWN";
    }
}

std::string Logger::getCurrentTime() {
    time_t now = time(0);
    char buf[26];
    ctime_s(buf, sizeof(buf), &now);
    return std::string(buf);
}
