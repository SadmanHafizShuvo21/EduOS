#include "DashboardPanel.h"
#include <QGridLayout>
#include <QGroupBox>
#include <QProgressBar>
#include <QListWidget>
#include <QTimer>
#include <QFrame>

DashboardPanel::DashboardPanel(QWidget* parent) : QWidget(parent) {
    setupUI();
    
    // Auto-refresh every 3 seconds
    QTimer* refreshTimer = new QTimer(this);
    connect(refreshTimer, &QTimer::timeout, this, &DashboardPanel::updateDashboard);
    refreshTimer->start(3000);
    
    updateDashboard();
}

DashboardPanel::~DashboardPanel() {}

void DashboardPanel::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);
    
    // Title
    QLabel* titleLabel = new QLabel("Dashboard");
    QFont titleFont("Segoe UI", 16, QFont::Bold);
    titleLabel->setFont(titleFont);
    mainLayout->addWidget(titleLabel);
    
    // Summary cards grid
    QGridLayout* cardsLayout = new QGridLayout();
    cardsLayout->setSpacing(15);
    
    // Card 1: Total Processes
    QFrame* card1 = new QFrame();
    card1->setStyleSheet(
        "QFrame { background-color: white; border-radius: 8px; "
        "border: 1px solid #ecf0f1; }"
    );
    QVBoxLayout* card1Layout = new QVBoxLayout(card1);
    QLabel* label1 = new QLabel("📊 Total Processes");
    label1->setStyleSheet("font-size: 12px; color: #7f8c8d;");
    totalProcessesLabel = new QLabel("0");
    totalProcessesLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #3498db;");
    card1Layout->addWidget(label1);
    card1Layout->addWidget(totalProcessesLabel);
    cardsLayout->addWidget(card1, 0, 0);
    
    // Card 2: Free Memory
    QFrame* card2 = new QFrame();
    card2->setStyleSheet(
        "QFrame { background-color: white; border-radius: 8px; "
        "border: 1px solid #ecf0f1; }"
    );
    QVBoxLayout* card2Layout = new QVBoxLayout(card2);
    QLabel* label2 = new QLabel("🧠 Free Memory");
    label2->setStyleSheet("font-size: 12px; color: #7f8c8d;");
    freeMemoryLabel = new QLabel("0 MB");
    freeMemoryLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #27ae60;");
    card2Layout->addWidget(label2);
    card2Layout->addWidget(freeMemoryLabel);
    cardsLayout->addWidget(card2, 0, 1);
    
    // Card 3: Files Count
    QFrame* card3 = new QFrame();
    card3->setStyleSheet(
        "QFrame { background-color: white; border-radius: 8px; "
        "border: 1px solid #ecf0f1; }"
    );
    QVBoxLayout* card3Layout = new QVBoxLayout(card3);
    QLabel* label3 = new QLabel("📁 Files Count");
    label3->setStyleSheet("font-size: 12px; color: #7f8c8d;");
    filesCountLabel = new QLabel("0");
    filesCountLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #e67e22;");
    card3Layout->addWidget(label3);
    card3Layout->addWidget(filesCountLabel);
    cardsLayout->addWidget(card3, 0, 2);
    
    // Card 4: Deadlock Status
    QFrame* card4 = new QFrame();
    card4->setStyleSheet(
        "QFrame { background-color: white; border-radius: 8px; "
        "border: 1px solid #ecf0f1; }"
    );
    QVBoxLayout* card4Layout = new QVBoxLayout(card4);
    QLabel* label4 = new QLabel("🔗 Deadlock Status");
    label4->setStyleSheet("font-size: 12px; color: #7f8c8d;");
    deadlockStatusLabel = new QLabel("No Deadlock");
    deadlockStatusLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #27ae60;");
    card4Layout->addWidget(label4);
    card4Layout->addWidget(deadlockStatusLabel);
    cardsLayout->addWidget(card4, 0, 3);
    
    mainLayout->addLayout(cardsLayout);
    
    // CPU Usage section
    QGroupBox* cpuGroup = new QGroupBox("CPU Usage");
    cpuGroup->setStyleSheet("QGroupBox { border: 1px solid #bdc3c7; border-radius: 5px; }");
    QVBoxLayout* cpuLayout = new QVBoxLayout(cpuGroup);
    cpuUsageBar = new QProgressBar();
    cpuUsageBar->setValue(35);
    cpuUsageBar->setStyleSheet(
        "QProgressBar { border: 1px solid #bdc3c7; border-radius: 5px; height: 25px; }"
        "QProgressBar::chunk { background-color: #3498db; }"
    );
    cpuLayout->addWidget(cpuUsageBar);
    mainLayout->addWidget(cpuGroup);
    
    // Recent activity log
    QGroupBox* activityGroup = new QGroupBox("Recent Activity");
    activityGroup->setStyleSheet("QGroupBox { border: 1px solid #bdc3c7; border-radius: 5px; }");
    QVBoxLayout* activityLayout = new QVBoxLayout(activityGroup);
    activityLog = new QListWidget();
    activityLog->setMaximumHeight(150);
    activityLayout->addWidget(activityLog);
    mainLayout->addWidget(activityGroup, 1);
    
    setLayout(mainLayout);
}

void DashboardPanel::updateDashboard() {
    // Update summary cards with real data from backend
    // This will be connected when backend APIs are exposed
    
    totalProcessesLabel->setText("0");
    freeMemoryLabel->setText("512 MB");
    filesCountLabel->setText("0");
    deadlockStatusLabel->setText("No Deadlock");
    cpuUsageBar->setValue(35);
}

void DashboardPanel::createSummaryCard(QWidget* parent, const QString& title, 
                                      const QString& value, const QString& icon) {
    // Helper function for creating custom cards
    // Can be extended with more styling
}
