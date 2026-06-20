#ifndef FILE_SYSTEM_H
#define FILE_SYSTEM_H

#include <string>
#include <map>
#include <vector>
#include <ctime>

struct File {
    std::string name;
    std::string content;
    int size;
    std::string createdDate;
    std::string modifiedDate;
    
    File(const std::string& n = "", const std::string& c = "")
        : name(n), content(c), size(c.length()) {
        time_t now = time(0);
        char buf[26];
        ctime_s(buf, sizeof(buf), &now);
        createdDate = std::string(buf);
        if (!createdDate.empty() && createdDate.back() == '\n') {
            createdDate.pop_back();
        }
        modifiedDate = createdDate;
    }
};

class FileSystem {
private:
    std::map<std::string, File> files;
    std::string currentDirectory;
    
public:
    FileSystem();
    ~FileSystem();
    
    bool createFile(const std::string& filename);
    bool deleteFile(const std::string& filename);
    bool writeToFile(const std::string& filename, const std::string& data);
    std::string readFile(const std::string& filename);
    void listFiles() const;
    bool fileExists(const std::string& filename) const;
    int getTotalSize() const;
    bool copyFile(const std::string& source, const std::string& destination);
    bool renameFile(const std::string& oldName, const std::string& newName);
    const std::map<std::string, File>& getFiles() const;
    void setFiles(const std::map<std::string, File>& filesMap);
};

extern FileSystem globalFileSystem;

void fileSystemMenu();

#endif // FILE_SYSTEM_H
