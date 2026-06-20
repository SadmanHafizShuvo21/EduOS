# 🚀 EduOS Quick Start Guide

## Getting Started

### Step 1: Navigate to Project Directory
```bash
cd C:\Users\Sadman\EduOS
```

### Step 2: Run the Executable
```bash
eduos.exe
```

Or from PowerShell:
```powershell
.\eduos.exe
```

---

## 📖 Interactive Tutorial

### 1. First Command - Help
After launching, type:
```
help
```
This shows all available commands.

### 2. Process Management
```
process
```
Choose option `1` to create a process:
- **Name**: P1
- **Burst Time**: 10
- **Priority**: 5

Then choose option `2` to list all processes.

### 3. CPU Scheduling
```
scheduler
```
Create 2-3 processes first, then:
- Try **Option 1** (FCFS)
- Try **Option 2** (SJF)
- Try **Option 3** (Round Robin with TQ=4)

You'll see a Gantt chart and statistics!

### 4. Memory Management
```
memory
```
- **Option 1**: Allocate 128 KB to a process
- **Option 3**: View memory layout
- **Option 5**: Change allocation strategy

### 5. File System
```
file
```
- **Option 1**: Create a file (e.g., "notes.txt")
- **Option 2**: Write data
- **Option 3**: Read the file

### 6. Deadlock Detection
```
deadlock
```
- **Option 1**: Add resources
- **Option 2**: Add process requests
- **Option 5**: Display analysis

### 7. Exit
```
exit
```

---

## 🎮 Example Session

```
╔════════════════════════════════════════════════════╗
║           EduOS - OS Simulator                     ║
║                                                    ║
║  Type 'help' for available commands               ║
╚════════════════════════════════════════════════════╝

eduos@student$ process

            PROCESS MANAGEMENT
==============================================
1. Create Process
2. List Processes
3. Kill Process
4. Back to Main Menu
Select option (1-4): 1

Enter process name: P1
Enter burst time (ms): 5
Enter priority (0-10): 1

✓ Process created successfully!
  PID: 1000
  Name: P1
  Burst Time: 5 ms
  Priority: 1

eduos@student$ scheduler

            CPU SCHEDULING
==============================================
1. FCFS (First Come First Serve)
2. SJF (Shortest Job First)
3. Round Robin
4. Back to Main Menu
Select algorithm (1-4): 1

Calculating FCFS Scheduling...

GANTT CHART:
┌──────────┬──────────┐
│   P1     │   P2     │
└──────────┴──────────┘
0         5          15

SCHEDULING STATISTICS:
─────────────────────────────────────────────
Average Waiting Time:     2.50 ms
Average Turnaround Time:  7.50 ms
Total Execution Time:     15 ms
```

---

## 💾 Key Concepts Demonstrated

### Process Management
- Processes have PID (Process ID), name, burst time, and priority
- States: Ready, Running, Waiting, Terminated

### CPU Scheduling
- **FCFS**: Processes execute in order of arrival
- **SJF**: Shorter jobs execute first
- **Round Robin**: Each process gets a time slice

### Memory Management
- **First Fit**: Allocate to first available block
- **Best Fit**: Use smallest suitable block
- **Worst Fit**: Use largest available block

### File System
- Files stored in memory with metadata
- Can create, read, write, delete, copy, rename

### Deadlock Detection
- Checks for circular wait conditions
- Analyzes resource allocation
- Suggests resolution strategies

---

## 📝 Tips & Tricks

1. **Use `clear` to clean the screen** when it gets cluttered
2. **Create multiple processes** before running scheduler
3. **Test different allocation strategies** in memory manager
4. **Try creating files and copying them** in file system
5. **Add multiple resources and requests** in deadlock detection

---

## 🆘 Troubleshooting

### Program won't start
- Ensure you're in the correct directory
- Check that `eduos.exe` exists
- Try running from PowerShell with `.\eduos.exe`

### Unicode characters display incorrectly
- This is a minor display issue - functionality is unaffected
- The program works normally despite character encoding

### Menu doesn't respond
- Make sure you enter a valid number
- Press Enter after your input

---

## 📊 Feature Overview

| Module | Features | Status |
|--------|----------|--------|
| Process | Create, List, Kill | ✅ |
| Scheduler | FCFS, SJF, RR | ✅ |
| Memory | Alloc, Free, Strategies | ✅ |
| FileSystem | Create, Read, Write, Delete | ✅ |
| Deadlock | Detect, Analyze | ✅ |
| Logging | Activity Tracking | ✅ |

---

## 🎯 Next Steps

1. ✅ Run through the tutorial
2. ✅ Experiment with all features
3. ✅ Study the source code
4. ✅ Modify and extend the project
5. ✅ Add new features or algorithms

---

## 📚 Learning Resources

Check these files for more information:
- **README.md** - Comprehensive project documentation
- **BUILD_REPORT.md** - Compilation and build information
- **Source code** - Well-commented and organized

---

**Enjoy exploring EduOS! 🎓🚀**
