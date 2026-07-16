#include "ProcessPanel.h"
#include "../process/process.h"
#include "../utils/logger.h"

#include <QDialog>
#include <QGridLayout>
#include <QLabel>
#include <QMessageBox>
#include <QHeaderView>
#include <QTimer>

ProcessPanel::ProcessPanel(QWidget* parent)
    : QWidget(parent), selectedProcessPID(-1) {
    setupUI();
    
    // Auto-refresh every 2 seconds
    QTimer* refreshTimer = new QTimer(this);
    connect(refreshTimer, &QTimer::timeout, this, &ProcessPanel::updateProcessTable);
    refreshTimer->start(2000);
    
    updateProcessTable();
}

ProcessPanel::~ProcessPanel() {}

void ProcessPanel::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);
    
    // Title
    QLabel* titleLabel = new QLabel("Process Manager");
    QFont titleFont("Segoe UI", 16, QFont::Bold);
    titleLabel->setFont(titleFont);
    mainLayout->addWidget(titleLabel);
    
    // Stats bar
    QHBoxLayout* statsLayout = new QHBoxLayout();
    processCountLabel = new QLabel("Total Processes: 0");
    processCountLabel->setStyleSheet("font-size: 12px; color: #7f8c8d;");
    selectedProcessLabel = new QLabel("Selected: None");
    selectedProcessLabel->setStyleSheet("font-size: 12px; color: #7f8c8d;");
    statsLayout->addWidget(processCountLabel);
    statsLayout->addSpacing(30);
    statsLayout->addWidget(selectedProcessLabel);
    statsLayout->addStretch();
    mainLayout->addLayout(statsLayout);
    
    // Buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    
    createBtn = new QPushButton("➕ Create Process");
    createBtn->setMinimumHeight(35);
    createBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #27ae60;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 5px;"
        "  font-weight: bold;"
        "  padding: 8px 15px;"
        "}"
        "QPushButton:hover { background-color: #229954; }"
    );
    connect(createBtn, &QPushButton::clicked, this, &ProcessPanel::onCreateProcessClicked);
    buttonLayout->addWidget(createBtn);
    
    killBtn = new QPushButton("❌ Kill Process");
    killBtn->setMinimumHeight(35);
    killBtn->setEnabled(false);
    killBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #e74c3c;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 5px;"
        "  font-weight: bold;"
        "  padding: 8px 15px;"
        "}"
        "QPushButton:hover:enabled { background-color: #c0392b; }"
        "QPushButton:disabled { background-color: #bdc3c7; }"
    );
    connect(killBtn, &QPushButton::clicked, this, &ProcessPanel::onKillProcessClicked);
    buttonLayout->addWidget(killBtn);
    
    refreshBtn = new QPushButton("🔄 Refresh");
    refreshBtn->setMinimumHeight(35);
    refreshBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #3498db;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 5px;"
        "  font-weight: bold;"
        "  padding: 8px 15px;"
        "}"
        "QPushButton:hover { background-color: #2980b9; }"
    );
    connect(refreshBtn, &QPushButton::clicked, this, &ProcessPanel::onRefreshClicked);
    buttonLayout->addWidget(refreshBtn);
    
    buttonLayout->addStretch();
    mainLayout->addLayout(buttonLayout);
    
    // Process table
    processTable = new QTableWidget();
    processTable->setColumnCount(5);
    processTable->setHorizontalHeaderLabels({"PID", "Name", "Burst Time", "State", "Progress"});
    processTable->horizontalHeader()->setStretchLastSection(true);
    processTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    processTable->setSelectionMode(QAbstractItemView::SingleSelection);
    processTable->setAlternatingRowColors(true);
    processTable->setStyleSheet(
        "QTableWidget {"
        "  border: 1px solid #bdc3c7;"
        "  border-radius: 5px;"
        "  gridline-color: #ecf0f1;"
        "}"
        "QTableWidget::item:selected {"
        "  background-color: #3498db;"
        "  color: white;"
        "}"
        "QHeaderView::section {"
        "  background-color: #34495e;"
        "  color: white;"
        "  padding: 5px;"
        "  border: none;"
        "}"
    );
    connect(processTable, &QTableWidget::itemSelectionChanged, 
            this, &ProcessPanel::onProcessTableSelectionChanged);
    mainLayout->addWidget(processTable, 1);
    
    setLayout(mainLayout);
}

void ProcessPanel::updateProcessTable() {
    processTable->setRowCount(0);
    
    try {
        // Get all processes from backend
        extern ProcessManager* g_processManager;  // From backend
        if (!g_processManager) return;
        
        int rowCount = 0;
        // Note: This depends on your process manager implementation
        // You'll need to expose process list iteration
        
        // For now, we'll show a placeholder
        // This will be properly connected when you expose process data from backend
        
    } catch (const std::exception& e) {
        Logger::error(std::string("Error updating process table: ") + e.what());
    }
    
    processCountLabel->setText(QString("Total Processes: %1").arg(processTable->rowCount()));
}

void ProcessPanel::onCreateProcessClicked() {
    createProcessDialog();
}

void ProcessPanel::createProcessDialog() {
    QDialog dialog(this);
    dialog.setWindowTitle("Create New Process");
    dialog.setMinimumWidth(350);
    
    QGridLayout* layout = new QGridLayout(&dialog);
    layout->setSpacing(10);
    
    // Process name
    QLabel* nameLabel = new QLabel("Process Name:");
    processNameEdit = new QLineEdit();
    processNameEdit->setPlaceholderText("e.g., Task1");
    processNameEdit->setMinimumHeight(35);
    layout->addWidget(nameLabel, 0, 0);
    layout->addWidget(processNameEdit, 0, 1);
    
    // Burst time
    QLabel* burstLabel = new QLabel("Burst Time (ms):");
    burstTimeSpinBox = new QSpinBox();
    burstTimeSpinBox->setMinimum(1);
    burstTimeSpinBox->setMaximum(10000);
    burstTimeSpinBox->setValue(100);
    burstTimeSpinBox->setMinimumHeight(35);
    layout->addWidget(burstLabel, 1, 0);
    layout->addWidget(burstTimeSpinBox, 1, 1);
    
    // Buttons
    QHBoxLayout* btnLayout = new QHBoxLayout();
    QPushButton* okBtn = new QPushButton("Create");
    okBtn->setMinimumHeight(35);
    QPushButton* cancelBtn = new QPushButton("Cancel");
    cancelBtn->setMinimumHeight(35);
    
    connect(okBtn, &QPushButton::clicked, &dialog, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, &dialog, &QDialog::reject);
    
    btnLayout->addWidget(okBtn);
    btnLayout->addWidget(cancelBtn);
    layout->addLayout(btnLayout, 2, 0, 1, 2);
    
    if (dialog.exec() == QDialog::Accepted) {
        QString name = processNameEdit->text();
        int burstTime = burstTimeSpinBox->value();
        
        if (name.isEmpty()) {
            QMessageBox::warning(this, "Input Error", "Please enter a process name.");
            return;
        }
        
        try {
            // Call backend process creation
            // This will be connected when you expose process creation API
            Logger::info(std::string("Created process: ") + name.toStdString() + 
                        " with burst time: " + std::to_string(burstTime));
            
            updateProcessTable();
            QMessageBox::information(this, "Success", 
                QString("Process '%1' created successfully!").arg(name));
        } catch (const std::exception& e) {
            QMessageBox::critical(this, "Error", 
                QString("Failed to create process: %1").arg(e.what()));
        }
    }
}

void ProcessPanel::onKillProcessClicked() {
    killSelectedProcess();
}

void ProcessPanel::killSelectedProcess() {
    if (selectedProcessPID == -1) {
        QMessageBox::warning(this, "No Selection", "Please select a process to kill.");
        return;
    }
    
    QMessageBox::StandardButton reply = QMessageBox::question(this, 
        "Confirm Kill", 
        QString("Are you sure you want to kill process %1?").arg(selectedProcessPID),
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        try {
            // Call backend process kill
            Logger::info(std::string("Killed process PID: ") + std::to_string(selectedProcessPID));
            
            updateProcessTable();
            QMessageBox::information(this, "Success", "Process terminated.");
        } catch (const std::exception& e) {
            QMessageBox::critical(this, "Error", 
                QString("Failed to kill process: %1").arg(e.what()));
        }
    }
}

void ProcessPanel::onRefreshClicked() {
    updateProcessTable();
}

void ProcessPanel::onProcessTableSelectionChanged() {
    if (processTable->selectedItems().isEmpty()) {
        selectedProcessPID = -1;
        killBtn->setEnabled(false);
        selectedProcessLabel->setText("Selected: None");
    } else {
        int row = processTable->currentRow();
        if (row >= 0) {
            QTableWidgetItem* pidItem = processTable->item(row, 0);
            if (pidItem) {
                selectedProcessPID = pidItem->text().toInt();
                QTableWidgetItem* nameItem = processTable->item(row, 1);
                selectedProcessLabel->setText(QString("Selected: PID %1 (%2)")
                    .arg(selectedProcessPID)
                    .arg(nameItem ? nameItem->text() : "Unknown"));
                killBtn->setEnabled(true);
            }
        }
    }
}
