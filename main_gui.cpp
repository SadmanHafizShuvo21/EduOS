#include <QApplication>
#include <iostream>
#include <string>

#include "gui/MainWindow.h"
#include "storage/StorageManager.h"
#include "utils/logger.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    
    // Initialize storage and logger
    StorageManager& storage = StorageManager::getInstance();
    Logger::initialize((storage.getDataDirectory() / "system.log").string());
    Logger::info("=== EduOS GUI System Started ===");
    
    try {
        storage.loadAll();
        
        // Create and show main window
        MainWindow window;
        window.show();
        
        int result = app.exec();
        
        storage.saveAll();
        Logger::info("=== EduOS GUI System Shutdown ===");
        Logger::close();
        
        return result;
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal Error: " << e.what() << "\n";
        Logger::error(std::string("Fatal error: ") + e.what());
        storage.saveAll();
        Logger::close();
        return 1;
    }
}
