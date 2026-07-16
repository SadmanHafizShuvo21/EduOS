#include "MemoryPanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QGridLayout>
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QMessageBox>

MemoryPanel::MemoryPanel(QWidget* parent) : QWidget(parent) {
    setupUI();
    updateMemoryMap();
}

MemoryPanel::~MemoryPanel() {}

void MemoryPanel::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);
    
    // Title
    QLabel* titleLabel = new QLabel("Memory Manager");
    QFont titleFont("Segoe UI", 16, QFont::Bold);
    titleLabel->setFont(titleFont);
    mainLayout->addWidget(titleLabel);
    
    // Memory stats
    QGroupBox* statsGroup = new QGroupBox("Memory Statistics");
    QGridLayout* statsLayout = new QGridLayout(statsGroup);
    
    totalMemoryLabel = new QLabel("Total Memory: 1024 MB");
    totalMemoryLabel->setStyleSheet("font-weight: bold;");
    usedMemoryLabel = new QLabel("Used Memory: 0 MB");
    usedMemoryLabel->setStyleSheet("font-weight: bold; color: #e74c3c;");
    freeMemoryLabel = new QLabel("Free Memory: 1024 MB");
    freeMemoryLabel->setStyleSheet("font-weight: bold; color: #27ae60;");
    
    statsLayout->addWidget(totalMemoryLabel, 0, 0);
    statsLayout->addWidget(usedMemoryLabel, 0, 1);
    statsLayout->addWidget(freeMemoryLabel, 0, 2);
    
    mainLayout->addWidget(statsGroup);
    
    // Memory allocation strategy
    QGroupBox* allocGroup = new QGroupBox("Memory Allocation");
    QGridLayout* allocLayout = new QGridLayout(allocGroup);
    
    QLabel* strategyLabel = new QLabel("Strategy:");
    strategyCombo = new QComboBox();
    strategyCombo->addItems({"First Fit", "Best Fit", "Worst Fit"});
    allocLayout->addWidget(strategyLabel, 0, 0);
    allocLayout->addWidget(strategyCombo, 0, 1);
    
    QLabel* processLabel = new QLabel("Process Name:");
    processNameEdit = new QLineEdit();
    processNameEdit->setPlaceholderText("e.g., Task1");
    allocLayout->addWidget(processLabel, 1, 0);
    allocLayout->addWidget(processNameEdit, 1, 1);
    
    QLabel* sizeLabel = new QLabel("Memory Size (MB):");
    memorySizeSpinBox = new QSpinBox();
    memorySizeSpinBox->setMinimum(1);
    memorySizeSpinBox->setMaximum(1024);
    memorySizeSpinBox->setValue(64);
    allocLayout->addWidget(sizeLabel, 2, 0);
    allocLayout->addWidget(memorySizeSpinBox, 2, 1);
    
    allocateBtn = new QPushButton("✅ Allocate");
    allocateBtn->setMinimumHeight(35);
    allocateBtn->setStyleSheet(
        "QPushButton { background-color: #27ae60; color: white; "
        "border: none; border-radius: 5px; font-weight: bold; }"
        "QPushButton:hover { background-color: #229954; }"
    );
    allocLayout->addWidget(allocateBtn, 3, 0);
    
    freeBtn = new QPushButton("❌ Free");
    freeBtn->setMinimumHeight(35);
    freeBtn->setStyleSheet(
        "QPushButton { background-color: #e74c3c; color: white; "
        "border: none; border-radius: 5px; font-weight: bold; }"
        "QPushButton:hover { background-color: #c0392b; }"
    );
    allocLayout->addWidget(freeBtn, 3, 1);
    
    refreshBtn = new QPushButton("🔄 Refresh");
    refreshBtn->setMinimumHeight(35);
    allocLayout->addWidget(refreshBtn, 3, 2);
    
    mainLayout->addWidget(allocGroup);
    
    // Memory map visualization
    QGroupBox* mapGroup = new QGroupBox("Memory Map");
    QVBoxLayout* mapLayout = new QVBoxLayout(mapGroup);
    memoryMapView = new QGraphicsView();
    memoryMapView->setScene(new QGraphicsScene());
    memoryMapView->setMinimumHeight(150);
    mapLayout->addWidget(memoryMapView);
    mainLayout->addWidget(mapGroup, 1);
    
    // Connect signals
    connect(allocateBtn, &QPushButton::clicked, this, &MemoryPanel::onAllocateMemory);
    connect(freeBtn, &QPushButton::clicked, this, &MemoryPanel::onFreeMemory);
    connect(refreshBtn, &QPushButton::clicked, this, &MemoryPanel::onRefresh);
    
    setLayout(mainLayout);
}

void MemoryPanel::onAllocateMemory() {
    QString processName = processNameEdit->text();
    int size = memorySizeSpinBox->value();
    
    if (processName.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please enter a process name.");
        return;
    }
    
    QMessageBox::information(this, "Success", 
        QString("Allocated %1 MB to %2 using %3 strategy.")
        .arg(size).arg(processName).arg(strategyCombo->currentText()));
    
    updateMemoryMap();
}

void MemoryPanel::onFreeMemory() {
    QString processName = processNameEdit->text();
    if (processName.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please enter a process name.");
        return;
    }
    
    QMessageBox::information(this, "Success", 
        QString("Freed memory allocated to %1.").arg(processName));
    
    updateMemoryMap();
}

void MemoryPanel::onRefresh() {
    updateMemoryMap();
}

void MemoryPanel::updateMemoryMap() {
    // Update memory statistics
    // Will be connected to backend memory manager
    
    // Draw memory blocks
    drawMemoryMap();
}

void MemoryPanel::drawMemoryMap() {
    QGraphicsScene* scene = memoryMapView->scene();
    scene->clear();
    
    int blockHeight = 40;
    int startX = 10;
    int startY = 10;
    
    // Example: Draw memory blocks (will be updated with real data)
    // Green = allocated, Gray = free
    QGraphicsRectItem* block1 = scene->addRect(startX, startY, 200, blockHeight);
    block1->setBrush(QBrush(QColor(46, 204, 113)));  // Green
    
    QGraphicsRectItem* block2 = scene->addRect(startX + 200, startY, 300, blockHeight);
    block2->setBrush(QBrush(QColor(189, 195, 199)));  // Gray
    
    QGraphicsTextItem* text1 = scene->addText("512 MB (Used)");
    text1->setPos(startX + 50, startY + 10);
    
    QGraphicsTextItem* text2 = scene->addText("512 MB (Free)");
    text2->setPos(startX + 250, startY + 10);
}
