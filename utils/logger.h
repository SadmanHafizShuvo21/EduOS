#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <iostream>
#include <ctime>

enum LogLevel {
    INFO,
    WARNING,
    ERROR_LEVEL,
    DEBUG
};

class Logger {
private:
    static std::ofstream logFile;
    static bool initialized;
    
public:
    static void initialize(const std::string& filename);
    static void log(LogLevel level, const std::string& message);
    static void info(const std::string& message);
    static void warning(const std::string& message);
    static void error(const std::string& message);
    static void debug(const std::string& message);
    static void close();
    
private:
    static std::string getLevelString(LogLevel level);
    static std::string getCurrentTime();
};

#endif // LOGGER_H
