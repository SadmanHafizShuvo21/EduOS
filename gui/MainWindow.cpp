#include "MainWindow.h"
#include "DashboardPanel.h"
#include "ProcessPanel.h"
#include "SchedulerPanel.h"
#include "MemoryPanel.h"
#include "FileSystemPanel.h"
#include "DeadlockPanel.h"
#include "TerminalPanel.h"

#include <QApplication>
#include <QScreen>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSplitter>
#include <QStatusBar>
#include <QStyle>
#include <QStyleFactory>
#include <QPalette>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      darkModeEnabled(true),
      currentPanelIndex(0) {
    
    setupUI();
    applyDarkTheme();
    connectSignals();
    
    // Set window properties
    setWindowTitle("EduOS - Operating System Simulator");
    setMinimumSize(1100, 700);
    setGeometry(100, 100, 1400, 800);
    
    // Show dashboard by default
    showDashboard();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    // Create central widget
    centralWidget = new QWidget(this);
    mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    
    // Create top bar (above everything)
    createTopBar();
    
    // Create sidebar
    createSidebar();
    
    // Create content area
    createContentArea();
    
    // Create main splitter
    QSplitter* splitter = new QSplitter(Qt::Horizontal);
    splitter->addWidget(sidebarWidget);
    splitter->addWidget(contentStack);
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);
    splitter->setSizes({250, 1150});
    
    // Create main layout with top bar
    QVBoxLayout* vLayout = new QVBoxLayout(centralWidget);
    vLayout->setContentsMargins(0, 0, 0, 0);
    vLayout->setSpacing(0);
    vLayout->addWidget(topBarWidget);
    vLayout->addWidget(splitter, 1);
    
    setCentralWidget(centralWidget);
    
    // Create status bar
    createStatusBar();
}

void MainWindow::createTopBar() {
    topBarWidget = new QWidget();
    topBarWidget->setMinimumHeight(60);
    topBarWidget->setMaximumHeight(60);
    
    QHBoxLayout* topLayout = new QHBoxLayout(topBarWidget);
    topLayout->setContentsMargins(15, 10, 15, 10);
    topLayout->setSpacing(10);
    
    // EduOS Logo/Title
    titleLabel = new QLabel("📊 EduOS");
    QFont titleFont("Segoe UI", 16, QFont::Bold);
    titleLabel->setFont(titleFont);
    topLayout->addWidget(titleLabel);
    
    // Spacer
    topLayout->addStretch();
    
    // User label
    userLabel = new QLabel("Current User: admin");
    userLabel->setStyleSheet("color: #7f8c8d; font-size: 11px;");
    topLayout->addWidget(userLabel);
    
    // Dark mode toggle
    darkModeToggle = new QPushButton("🌙 Dark");
    darkModeToggle->setMaximumWidth(100);
    darkModeToggle->setCursor(Qt::PointingHandCursor);
    topLayout->addWidget(darkModeToggle);
    
    topBarWidget->setLayout(topLayout);
}

void MainWindow::createSidebar() {
    sidebarWidget = new QWidget();
    sidebarWidget->setMinimumWidth(250);
    sidebarWidget->setMaximumWidth(250);
    
    sidebarLayout = new QVBoxLayout(sidebarWidget);
    sidebarLayout->setContentsMargins(0, 0, 0, 0);
    sidebarLayout->setSpacing(0);
    
    // Create navigation buttons
    dashboardBtn = new QPushButton("📈 Dashboard");
    processBtn = new QPushButton("⚙️  Process Manager");
    schedulerBtn = new QPushButton("⏱️  CPU Scheduler");
    memoryBtn = new QPushButton("🧠 Memory Manager");
    filesystemBtn = new QPushButton("📁 File System");
    deadlockBtn = new QPushButton("🔗 Deadlock Detector");
    terminalBtn = new QPushButton("💻 Terminal");
    
    QPushButton* buttons[] = {dashboardBtn, processBtn, schedulerBtn, 
                              memoryBtn, filesystemBtn, deadlockBtn, terminalBtn};
    
    for (auto btn : buttons) {
        btn->setMinimumHeight(50);
        btn->setFlat(true);
        btn->setStyleSheet(
            "QPushButton {"
            "  border: none;"
            "  text-align: left;"
            "  padding-left: 15px;"
            "  font-size: 12px;"
            "  color: #ecf0f1;"
            "  background-color: transparent;"
            "}"
            "QPushButton:hover {"
            "  background-color: rgba(52, 152, 219, 0.3);"
            "}"
            "QPushButton:pressed, QPushButton:checked {"
            "  background-color: #3498db;"
            "}"
        );
        btn->setCursor(Qt::PointingHandCursor);
        sidebarLayout->addWidget(btn);
    }
    
    // Add stretch at bottom
    sidebarLayout->addStretch();
    
    sidebarWidget->setLayout(sidebarLayout);
}

void MainWindow::createContentArea() {
    contentStack = new QStackedWidget();
    contentStack->setStyleSheet(
        "QStackedWidget { background-color: #f5f7fa; }"
    );
    
    // Note: Panels are created on demand in show*() functions
}

void MainWindow::createStatusBar() {
    QLabel* statusLabel = new QLabel("Ready");
    statusLabel->setStyleSheet("padding: 5px; color: #7f8c8d; font-size: 11px;");
    statusBar()->addWidget(statusLabel);
}

void MainWindow::applyDarkTheme() {
    // Sidebar dark background
    sidebarWidget->setStyleSheet(
        QString("QWidget { background-color: %1; }").arg(darkSidebarColor)
    );
    
    // Top bar
    topBarWidget->setStyleSheet(
        "QWidget { background-color: #2c3e50; }"
        "QLabel { color: white; }"
    );
    
    // Content area
    contentStack->setStyleSheet(
        QString("QStackedWidget { background-color: %1; }").arg(darkContentColor)
    );
    
    darkModeToggle->setText("☀️  Light");
    darkModeEnabled = true;
}

void MainWindow::applyLightTheme() {
    // Sidebar light background
    sidebarWidget->setStyleSheet(
        "QWidget { background-color: #ecf0f1; }"
    );
    
    // Sidebar buttons
    dashboardBtn->setStyleSheet(
        "QPushButton {"
        "  border: none;"
        "  text-align: left;"
        "  padding-left: 15px;"
        "  font-size: 12px;"
        "  color: #2c3e50;"
        "  background-color: transparent;"
        "}"
        "QPushButton:hover {"
        "  background-color: rgba(52, 152, 219, 0.2);"
        "}"
        "QPushButton:pressed, QPushButton:checked {"
        "  background-color: #3498db;"
        "  color: white;"
        "}"
    );
    
    // Top bar light
    topBarWidget->setStyleSheet(
        "QWidget { background-color: #ecf0f1; }"
        "QLabel { color: #2c3e50; }"
    );
    
    // Content area light
    contentStack->setStyleSheet(
        "QStackedWidget { background-color: white; }"
    );
    
    darkModeToggle->setText("🌙 Dark");
    darkModeEnabled = false;
}

void MainWindow::connectSignals() {
    connect(dashboardBtn, &QPushButton::clicked, this, &MainWindow::showDashboard);
    connect(processBtn, &QPushButton::clicked, this, &MainWindow::showProcessManager);
    connect(schedulerBtn, &QPushButton::clicked, this, &MainWindow::showCPUScheduler);
    connect(memoryBtn, &QPushButton::clicked, this, &MainWindow::showMemoryManager);
    connect(filesystemBtn, &QPushButton::clicked, this, &MainWindow::showFileSystem);
    connect(deadlockBtn, &QPushButton::clicked, this, &MainWindow::showDeadlockDetector);
    connect(terminalBtn, &QPushButton::clicked, this, &MainWindow::showTerminal);
    connect(darkModeToggle, &QPushButton::clicked, this, &MainWindow::toggleDarkMode);
}

void MainWindow::showDashboard() {
    if (!dashboardPanel) {
        dashboardPanel = std::make_unique<DashboardPanel>();
        contentStack->addWidget(dashboardPanel.get());
    }
    contentStack->setCurrentWidget(dashboardPanel.get());
    dashboardBtn->setChecked(true);
}

void MainWindow::showProcessManager() {
    if (!processPanel) {
        processPanel = std::make_unique<ProcessPanel>();
        contentStack->addWidget(processPanel.get());
    }
    contentStack->setCurrentWidget(processPanel.get());
    processBtn->setChecked(true);
}

void MainWindow::showCPUScheduler() {
    if (!schedulerPanel) {
        schedulerPanel = std::make_unique<SchedulerPanel>();
        contentStack->addWidget(schedulerPanel.get());
    }
    contentStack->setCurrentWidget(schedulerPanel.get());
    schedulerBtn->setChecked(true);
}

void MainWindow::showMemoryManager() {
    if (!memoryPanel) {
        memoryPanel = std::make_unique<MemoryPanel>();
        contentStack->addWidget(memoryPanel.get());
    }
    contentStack->setCurrentWidget(memoryPanel.get());
    memoryBtn->setChecked(true);
}

void MainWindow::showFileSystem() {
    if (!fileSystemPanel) {
        fileSystemPanel = std::make_unique<FileSystemPanel>();
        contentStack->addWidget(fileSystemPanel.get());
    }
    contentStack->setCurrentWidget(fileSystemPanel.get());
    filesystemBtn->setChecked(true);
}

void MainWindow::showDeadlockDetector() {
    if (!deadlockPanel) {
        deadlockPanel = std::make_unique<DeadlockPanel>();
        contentStack->addWidget(deadlockPanel.get());
    }
    contentStack->setCurrentWidget(deadlockPanel.get());
    deadlockBtn->setChecked(true);
}

void MainWindow::showTerminal() {
    if (!terminalPanel) {
        terminalPanel = std::make_unique<TerminalPanel>();
        contentStack->addWidget(terminalPanel.get());
    }
    contentStack->setCurrentWidget(terminalPanel.get());
    terminalBtn->setChecked(true);
}

void MainWindow::toggleDarkMode() {
    if (darkModeEnabled) {
        applyLightTheme();
    } else {
        applyDarkTheme();
    }
}

void MainWindow::updateStatusMessage(const QString& message) {
    statusBar()->showMessage(message, 5000);
}
