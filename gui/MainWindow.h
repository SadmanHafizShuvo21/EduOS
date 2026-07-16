#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include <QComboBox>
#include <memory>

// Forward declarations for GUI panels
class DashboardPanel;
class ProcessPanel;
class SchedulerPanel;
class MemoryPanel;
class FileSystemPanel;
class DeadlockPanel;
class TerminalPanel;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void showDashboard();
    void showProcessManager();
    void showCPUScheduler();
    void showMemoryManager();
    void showFileSystem();
    void showDeadlockDetector();
    void showTerminal();
    void toggleDarkMode();
    void updateStatusMessage(const QString& message);

private:
    void setupUI();
    void createSidebar();
    void createTopBar();
    void createContentArea();
    void createStatusBar();
    void applyDarkTheme();
    void applyLightTheme();
    void connectSignals();

    // UI Components
    QWidget* centralWidget;
    QHBoxLayout* mainLayout;
    
    // Sidebar
    QWidget* sidebarWidget;
    QVBoxLayout* sidebarLayout;
    QPushButton* dashboardBtn;
    QPushButton* processBtn;
    QPushButton* schedulerBtn;
    QPushButton* memoryBtn;
    QPushButton* filesystemBtn;
    QPushButton* deadlockBtn;
    QPushButton* terminalBtn;
    
    // Top bar
    QWidget* topBarWidget;
    QLabel* titleLabel;
    QPushButton* darkModeToggle;
    QLabel* userLabel;
    
    // Content area
    QStackedWidget* contentStack;
    
    // Panels (created on demand)
    std::unique_ptr<DashboardPanel> dashboardPanel;
    std::unique_ptr<ProcessPanel> processPanel;
    std::unique_ptr<SchedulerPanel> schedulerPanel;
    std::unique_ptr<MemoryPanel> memoryPanel;
    std::unique_ptr<FileSystemPanel> fileSystemPanel;
    std::unique_ptr<DeadlockPanel> deadlockPanel;
    std::unique_ptr<TerminalPanel> terminalPanel;
    
    // State
    bool darkModeEnabled;
    int currentPanelIndex;
    
    // Colors
    QString darkSidebarColor = "#1e2a3a";
    QString darkContentColor = "#f5f7fa";
    QString accentColor = "#3498db";
    QString textColor = "#2c3e50";
};

#endif // MAINWINDOW_H
