#include "DeadlockPanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsTextItem>
#include <QMessageBox>

DeadlockPanel::DeadlockPanel(QWidget* parent) : QWidget(parent) {
    setupUI();
}

DeadlockPanel::~DeadlockPanel() {}

void DeadlockPanel::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);
    
    // Title
    QLabel* titleLabel = new QLabel("Deadlock Detector");
    QFont titleFont("Segoe UI", 16, QFont::Bold);
    titleLabel->setFont(titleFont);
    mainLayout->addWidget(titleLabel);
    
    // Input section
    QGroupBox* inputGroup = new QGroupBox("Resource Allocation State");
    QVBoxLayout* inputLayout = new QVBoxLayout(inputGroup);
    
    // Allocation table
    QLabel* allocLabel = new QLabel("Resource Allocation:");
    allocLabel->setStyleSheet("font-weight: bold;");
    allocationTable = new QTableWidget();
    allocationTable->setColumnCount(3);
    allocationTable->setHorizontalHeaderLabels({"Process", "Resource", "Quantity"});
    allocationTable->horizontalHeader()->setStretchLastSection(true);
    allocationTable->setMaximumHeight(100);
    inputLayout->addWidget(allocLabel);
    inputLayout->addWidget(allocationTable);
    
    // Request table
    QLabel* reqLabel = new QLabel("Resource Requests:");
    reqLabel->setStyleSheet("font-weight: bold;");
    requestTable = new QTableWidget();
    requestTable->setColumnCount(3);
    requestTable->setHorizontalHeaderLabels({"Process", "Resource", "Quantity"});
    requestTable->horizontalHeader()->setStretchLastSection(true);
    requestTable->setMaximumHeight(100);
    inputLayout->addWidget(reqLabel);
    inputLayout->addWidget(requestTable);
    
    // Buttons
    QHBoxLayout* btnLayout = new QHBoxLayout();
    
    addProcessBtn = new QPushButton("➕ Add Process");
    addProcessBtn->setMinimumHeight(35);
    addProcessBtn->setStyleSheet(
        "QPushButton { background-color: #3498db; color: white; "
        "border: none; border-radius: 5px; font-weight: bold; }"
        "QPushButton:hover { background-color: #2980b9; }"
    );
    connect(addProcessBtn, &QPushButton::clicked, this, &DeadlockPanel::onAddProcess);
    btnLayout->addWidget(addProcessBtn);
    
    addResourceBtn = new QPushButton("➕ Add Resource");
    addResourceBtn->setMinimumHeight(35);
    connect(addResourceBtn, &QPushButton::clicked, this, &DeadlockPanel::onAddResource);
    btnLayout->addWidget(addResourceBtn);
    
    detectBtn = new QPushButton("🔍 Detect Deadlock");
    detectBtn->setMinimumHeight(35);
    detectBtn->setStyleSheet(
        "QPushButton { background-color: #e74c3c; color: white; "
        "border: none; border-radius: 5px; font-weight: bold; }"
        "QPushButton:hover { background-color: #c0392b; }"
    );
    connect(detectBtn, &QPushButton::clicked, this, &DeadlockPanel::onDetectDeadlock);
    btnLayout->addWidget(detectBtn);
    
    clearBtn = new QPushButton("🗑️ Clear");
    clearBtn->setMinimumHeight(35);
    connect(clearBtn, &QPushButton::clicked, this, &DeadlockPanel::onClear);
    btnLayout->addWidget(clearBtn);
    
    btnLayout->addStretch();
    inputLayout->addLayout(btnLayout);
    
    mainLayout->addWidget(inputGroup);
    
    // Status section
    QGroupBox* statusGroup = new QGroupBox("Detection Result");
    QVBoxLayout* statusLayout = new QVBoxLayout(statusGroup);
    
    statusLabel = new QLabel("Status: Ready");
    statusLabel->setStyleSheet("font-size: 14px; font-weight: bold; color: #3498db;");
    statusLayout->addWidget(statusLabel);
    
    cycleLabel = new QLabel("Cycle: None detected");
    cycleLabel->setStyleSheet("font-size: 12px; color: #7f8c8d;");
    statusLayout->addWidget(cycleLabel);
    
    mainLayout->addWidget(statusGroup);
    
    // Wait-for graph
    QGroupBox* graphGroup = new QGroupBox("Wait-for Graph");
    QVBoxLayout* graphLayout = new QVBoxLayout(graphGroup);
    
    waitForGraphView = new QGraphicsView();
    waitForGraphView->setScene(new QGraphicsScene());
    waitForGraphView->setMinimumHeight(200);
    graphLayout->addWidget(waitForGraphView);
    
    mainLayout->addWidget(graphGroup, 1);
    
    setLayout(mainLayout);
}

void DeadlockPanel::onDetectDeadlock() {
    // Will call backend deadlock detector
    // For now, show example
    
    QMessageBox::information(this, "Deadlock Detection", 
        "No deadlock detected in the current resource allocation state.");
    
    statusLabel->setText("Status: No Deadlock");
    statusLabel->setStyleSheet("font-size: 14px; font-weight: bold; color: #27ae60;");
    cycleLabel->setText("Cycle: None detected");
}

void DeadlockPanel::onAddProcess() {
    int row = allocationTable->rowCount();
    allocationTable->insertRow(row);
    
    QTableWidgetItem* item1 = new QTableWidgetItem("P0");
    allocationTable->setItem(row, 0, item1);
    
    QTableWidgetItem* item2 = new QTableWidgetItem("R0");
    allocationTable->setItem(row, 1, item2);
    
    QTableWidgetItem* item3 = new QTableWidgetItem("1");
    allocationTable->setItem(row, 2, item3);
}

void DeadlockPanel::onAddResource() {
    int row = requestTable->rowCount();
    requestTable->insertRow(row);
    
    QTableWidgetItem* item1 = new QTableWidgetItem("P1");
    requestTable->setItem(row, 0, item1);
    
    QTableWidgetItem* item2 = new QTableWidgetItem("R0");
    requestTable->setItem(row, 1, item2);
    
    QTableWidgetItem* item3 = new QTableWidgetItem("1");
    requestTable->setItem(row, 2, item3);
}

void DeadlockPanel::onClear() {
    allocationTable->setRowCount(0);
    requestTable->setRowCount(0);
    waitForGraphView->scene()->clear();
    statusLabel->setText("Status: Ready");
    statusLabel->setStyleSheet("font-size: 14px; font-weight: bold; color: #3498db;");
    cycleLabel->setText("Cycle: None detected");
}

void DeadlockPanel::drawWaitForGraph() {
    // Will draw the wait-for graph based on resource allocation
}
