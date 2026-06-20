# 📘 EduOS - Operating System Simulator

A command-line based Operating System simulator developed in **C++** that demonstrates core OS concepts including process management, CPU scheduling, memory management, file system handling, and deadlock detection.

---

## 🎯 Features

✅ **User Login System** - Secure shell interface
✅ **Process Management** - Create, list, and manage processes
✅ **CPU Scheduling** - FCFS, SJF, and Round Robin algorithms
✅ **Memory Management** - First Fit, Best Fit, and Worst Fit allocation
✅ **Virtual File System** - Create, read, write, and delete files
✅ **Deadlock Detection** - Detect circular wait conditions
✅ **Comprehensive Logging** - System activity tracking

---

## 🏗️ Project Structure

```
EduOS/
├── main.cpp                    # Entry point
├── shell/
│   ├── shell.h
│   └── shell.cpp              # Command-line interface
├── process/
│   ├── process.h
│   ├── process.cpp            # Process management
│   ├── scheduler.h
│   └── scheduler.cpp          # CPU scheduling algorithms
├── memory/
│   ├── memory.h
│   └── memory.cpp             # Memory management
├── filesystem/
│   ├── file_system.h
│   └── file_system.cpp        # Virtual file system
├── deadlock/
│   ├── deadlock.h
│   └── deadlock.cpp           # Deadlock detection
├── utils/
│   ├── logger.h
│   └── logger.cpp             # Logging utility
├── data/
│   └── system.log             # System logs
├── Makefile                   # Build configuration (MinGW)
├── CMakeLists.txt            # Build configuration (CMake)
└── README.md                 # This file
```

---

## 🔧 Build Instructions

### Prerequisites
- **C++ Compiler**: GCC/G++ (MinGW on Windows) or Clang
- **Build Tool**: Make or CMake
- **OS**: Windows, Linux, or macOS

### Method 1: Using Make (Recommended for Windows)

```bash
# Navigate to project directory
cd EduOS

# Build the project
make

# Run the application
make run

# Clean build artifacts
make clean
```

### Method 2: Using CMake

```bash
# Create build directory
mkdir build
cd build

# Configure
cmake ..

# Build
cmake --build .

# Run
./bin/eduos  # Linux/macOS
bin\eduos.exe  # Windows
```

### Method 3: Manual Compilation

```bash
g++ -std=c++11 -Wall -o eduos.exe \
    main.cpp \
    shell/shell.cpp \
    process/process.cpp \
    process/scheduler.cpp \
    memory/memory.cpp \
    filesystem/file_system.cpp \
    deadlock/deadlock.cpp \
    utils/logger.cpp
```

---

## 🚀 Usage

Run the compiled executable:

```bash
./eduos.exe        # Windows
./bin/eduos        # Linux/macOS
```

### Available Commands

After starting EduOS, you can use the following commands:

| Command | Description |
|---------|-------------|
| `help` | Display all available commands |
| `process` | Process management menu |
| `memory` | Memory management menu |
| `scheduler` | CPU scheduling algorithms |
| `file` | File system operations |
| `deadlock` | Deadlock detection system |
| `clear` | Clear screen |
| `exit` | Exit the system |

---

## 📋 Module Details

### 1. Shell Module
- Provides command-line interface
- Parses and executes commands
- Displays formatted output

### 2. Process Management
**Options:**
- Create new process (specify name, burst time, priority)
- List all processes with details
- Kill/terminate a process

**Data:** PID, process name, burst time, priority, state

### 3. CPU Scheduling
**Algorithms:**
- **FCFS** (First Come First Serve) - Non-preemptive
- **SJF** (Shortest Job First) - Non-preemptive
- **Round Robin** - Preemptive with time quantum

**Output:**
- Gantt Chart visualization
- Average waiting time
- Average turnaround time
- Total execution time

### 4. Memory Management
**Allocation Strategies:**
- **First Fit** - Allocate to first available block
- **Best Fit** - Allocate to smallest suitable block
- **Worst Fit** - Allocate to largest available block

**Features:**
- Allocate memory to processes
- Free memory
- Display memory status
- Defragmentation
- Fragmentation analysis

### 5. File System
**Operations:**
- Create files
- Write to files
- Read file contents
- List files with metadata
- Delete files
- Copy files
- Rename files

**Metadata Tracked:**
- File name, size, creation date, modification date

### 6. Deadlock Detection
**Analysis:**
- Add resources
- Track process requests
- Detect circular wait conditions
- Display wait-for graph
- Analyze deadlock conditions

**Deadlock Conditions Checked:**
1. Mutual Exclusion
2. Hold and Wait
3. No Preemption
4. Circular Wait

---

## 📊 Example Session

```
eduos@student$ help

═══════════════════════════════════════════════════════
                    AVAILABLE COMMANDS
═══════════════════════════════════════════════════════

  help                - Display all available commands
  process             - Process management (create, list, kill)
  memory              - Memory management (allocate, free, show)
  scheduler           - CPU scheduling (fcfs, sjf, rr)
  file                - File system operations
  deadlock            - Deadlock detection
  clear               - Clear screen
  exit                - Exit the system

Examples:
  process create
  memory show
  scheduler fcfs
  file create test.txt
  deadlock check

═══════════════════════════════════════════════════════

eduos@student$ process create
Create Process
================================================================================

Enter process name: P1
Enter burst time (ms): 10
Enter priority (0-10): 5

✓ Process created successfully!
  PID: 1000
  Name: P1
  Burst Time: 10 ms
  Priority: 5
```

---

## 🔍 System Architecture

```
┌────────────────────────────────────────┐
│       User Interface (Shell)           │
├────────────────────────────────────────┤
│       Command Parser                   │
├────────────────────────────────────────┤
│    OS Simulation Modules:              │
│  • Process Manager                     │
│  • CPU Scheduler                       │
│  • Memory Manager                      │
│  • File System                         │
│  • Deadlock Detector                   │
├────────────────────────────────────────┤
│    Data Storage Layer                  │
│  (In-memory structures)                │
└────────────────────────────────────────┘
```

---

## 📈 Future Enhancements

- [ ] GUI-based interface (Qt/SFML)
- [ ] Advanced Gantt chart visualization
- [ ] Multi-user system simulation
- [ ] Virtual networking module
- [ ] Disk scheduling algorithms (SCAN, C-SCAN)
- [ ] Virtual memory with paging
- [ ] Inter-process communication (IPC)
- [ ] Pipe and socket simulation

---

## 📝 Code Standards

- **Language**: C++11
- **Paradigm**: Object-Oriented Programming (OOP)
- **Style**: Google C++ Style Guide
- **Compilation**: Supports GCC, Clang, MSVC

---

## 🐛 Known Limitations

- Single-threaded simulation
- No actual process execution
- Limited resource allocation
- Simplified deadlock detection

---

## 📄 License

This project is free for educational purposes.

---

## 👨‍💻 Author

Created as an educational Operating System Simulator project.

---

## 📞 Support & Contribution

For issues, questions, or contributions, please feel free to reach out.

---

## 🎓 Learning Outcomes

By studying this project, you'll understand:

✅ Operating System fundamentals
✅ Process scheduling algorithms
✅ Memory management techniques
✅ File system basics
✅ Deadlock theory and detection
✅ C++ application architecture
✅ User interface design
✅ System logging and monitoring

---

**Happy Learning! 🚀**
