#ifndef SHELL_H
#define SHELL_H

#include <string>
#include <vector>
#include <map>

class Shell {
private:
    bool isRunning;
    std::string currentUser;
    std::map<std::string, std::string> commands;
    
public:
    Shell();
    ~Shell();
    
    void start();
    void printWelcome();
    void printPrompt();
    std::string getInput();
    void executeCommand(const std::string& command);
    std::vector<std::string> parseCommand(const std::string& command);
    void registerCommands();
    void displayHelp();
    void logout();
};

#endif // SHELL_H
