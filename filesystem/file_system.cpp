#include "file_system.h"
#include "../storage/StorageManager.h"
#include <iostream>
#include <iomanip>
#include <fstream>

FileSystem::FileSystem() : currentDirectory("/root") {}

FileSystem::~FileSystem() {}

bool FileSystem::createFile(const std::string& filename) {
    if (fileExists(filename)) {
        std::cout << "\nError: File '" << filename << "' already exists.\n\n";
        return false;
    }
    
    files[filename] = File(filename, "");
    std::cout << "\n✓ File '" << filename << "' created successfully.\n\n";
    return true;
}

bool FileSystem::deleteFile(const std::string& filename) {
    if (!fileExists(filename)) {
        std::cout << "\nError: File '" << filename << "' not found.\n\n";
        return false;
    }
    
    files.erase(filename);
    std::cout << "\n✓ File '" << filename << "' deleted successfully.\n\n";
    return true;
}

bool FileSystem::writeToFile(const std::string& filename, const std::string& data) {
    if (!fileExists(filename)) {
        std::cout << "\nError: File '" << filename << "' not found.\n\n";
        return false;
    }
    
    files[filename].content += data;
    files[filename].size = files[filename].content.length();
    
    time_t now = time(0);
    char buf[26];
    ctime_s(buf, sizeof(buf), &now);
    files[filename].modifiedDate = std::string(buf);
    
    std::cout << "\n✓ Data written to file '" << filename << "'.\n";
    std::cout << "  Bytes written: " << data.length() << "\n\n";
    return true;
}

std::string FileSystem::readFile(const std::string& filename) {
    if (!fileExists(filename)) {
        std::cout << "\nError: File '" << filename << "' not found.\n\n";
        return "";
    }
    
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "FILE: " << filename << "\n";
    std::cout << std::string(60, '=') << "\n";
    
    if (files[filename].content.empty()) {
        std::cout << "(empty file)\n";
    } else {
        std::cout << files[filename].content;
    }
    
    std::cout << "\n" << std::string(60, '=') << "\n\n";
    
    return files[filename].content;
}

void FileSystem::listFiles() const {
    if (files.empty()) {
        std::cout << "\nNo files in current directory.\n\n";
        return;
    }
    
    std::cout << "\n" << std::string(100, '=') << "\n";
    std::cout << "FILE LISTING: " << currentDirectory << "\n";
    std::cout << std::string(100, '=') << "\n";
    
    std::cout << std::left << std::setw(30) << "Filename"
              << std::setw(15) << "Size (Bytes)"
              << std::setw(30) << "Created"
              << "Modified\n";
    std::cout << std::string(100, '-') << "\n";
    
    for (const auto& entry : files) {
        std::cout << std::left << std::setw(30) << entry.second.name
                  << std::setw(15) << entry.second.size
                  << std::setw(30) << entry.second.createdDate
                  << entry.second.modifiedDate;
    }
    
    std::cout << std::string(100, '=') << "\n";
    std::cout << "Total files: " << files.size() << "\n";
    std::cout << "Total size: " << getTotalSize() << " bytes\n\n";
}

bool FileSystem::fileExists(const std::string& filename) const {
    return files.find(filename) != files.end();
}

int FileSystem::getTotalSize() const {
    int total = 0;
    for (const auto& entry : files) {
        total += entry.second.size;
    }
    return total;
}

bool FileSystem::copyFile(const std::string& source, const std::string& destination) {
    if (!fileExists(source)) {
        std::cout << "\nError: Source file '" << source << "' not found.\n\n";
        return false;
    }
    
    if (fileExists(destination)) {
        std::cout << "\nError: Destination file '" << destination << "' already exists.\n\n";
        return false;
    }
    
    files[destination] = files[source];
    files[destination].name = destination;
    
    std::cout << "\n✓ File copied successfully.\n";
    std::cout << "  From: " << source << "\n";
    std::cout << "  To:   " << destination << "\n\n";
    return true;
}

bool FileSystem::renameFile(const std::string& oldName, const std::string& newName) {
    if (!fileExists(oldName)) {
        std::cout << "\nError: File '" << oldName << "' not found.\n\n";
        return false;
    }
    
    if (fileExists(newName)) {
        std::cout << "\nError: File '" << newName << "' already exists.\n\n";
        return false;
    }
    
    File temp = files[oldName];
    temp.name = newName;
    files[newName] = temp;
    files.erase(oldName);
    
    std::cout << "\n✓ File renamed successfully.\n";
    std::cout << "  From: " << oldName << "\n";
    std::cout << "  To:   " << newName << "\n\n";
    return true;
}

const std::map<std::string, File>& FileSystem::getFiles() const {
    return files;
}

void FileSystem::setFiles(const std::map<std::string, File>& filesMap) {
    files = filesMap;
}

// Global FileSystem instance
FileSystem globalFileSystem;

void fileSystemMenu() {
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "               FILE SYSTEM\n";
    std::cout << std::string(60, '=') << "\n";
    std::cout << "1. Create File\n";
    std::cout << "2. Write to File\n";
    std::cout << "3. Read File\n";
    std::cout << "4. List Files\n";
    std::cout << "5. Delete File\n";
    std::cout << "6. Copy File\n";
    std::cout << "7. Rename File\n";
    std::cout << "8. Back to Main Menu\n";
    std::cout << "Select option (1-8): ";
    
    int choice;
    std::cin >> choice;
    std::cin.ignore();
    
    std::string filename, newName, data;
    
    switch (choice) {
        case 1: {
            std::cout << "\nEnter filename: ";
            std::getline(std::cin, filename);
            if (globalFileSystem.createFile(filename)) {
                StorageManager::getInstance().saveFileSystem();
            }
            break;
        }
        case 2: {
            std::cout << "\nEnter filename: ";
            std::getline(std::cin, filename);
            
            std::cout << "Enter data to write: ";
            std::getline(std::cin, data);
            
            if (globalFileSystem.writeToFile(filename, data)) {
                StorageManager::getInstance().saveFileSystem();
            }
            break;
        }
        case 3: {
            std::cout << "\nEnter filename to read: ";
            std::getline(std::cin, filename);
            globalFileSystem.readFile(filename);
            break;
        }
        case 4: {
            globalFileSystem.listFiles();
            break;
        }
        case 5: {
            std::cout << "\nEnter filename to delete: ";
            std::getline(std::cin, filename);
            if (globalFileSystem.deleteFile(filename)) {
                StorageManager::getInstance().saveFileSystem();
            }
            break;
        }
        case 6: {
            std::cout << "\nEnter source filename: ";
            std::getline(std::cin, filename);
            
            std::cout << "Enter destination filename: ";
            std::getline(std::cin, newName);
            
            if (globalFileSystem.copyFile(filename, newName)) {
                StorageManager::getInstance().saveFileSystem();
            }
            break;
        }
        case 7: {
            std::cout << "\nEnter current filename: ";
            std::getline(std::cin, filename);
            
            std::cout << "Enter new filename: ";
            std::getline(std::cin, newName);
            
            if (globalFileSystem.renameFile(filename, newName)) {
                StorageManager::getInstance().saveFileSystem();
            }
            break;
        }
        case 8: {
            return;
        }
        default: {
            std::cout << "\nInvalid option!\n\n";
        }
    }
}
