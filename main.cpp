#include <iostream>
#include <string>

#include "shell/shell.h"
#include "storage/StorageManager.h"
#include "utils/logger.h"

int main() {
    StorageManager& storage = StorageManager::getInstance();
    Logger::initialize((storage.getDataDirectory() / "system.log").string());
    Logger::info("=== EduOS System Started ===");
    storage.loadAll();
    
    try {
        Shell shell;
        shell.start();
        storage.saveAll();
    }
    catch (const std::exception& e) {
        std::cerr << "\nFatal Error: " << e.what() << "\n";
        Logger::error(std::string("Fatal error: ") + e.what());
        storage.saveAll();
        return 1;
    }
    
    Logger::info("=== EduOS System Shutdown ===");
    Logger::close();
    
    return 0;
}
