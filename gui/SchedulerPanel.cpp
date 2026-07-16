#include "SchedulerPanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QGraphicsScene>

SchedulerPanel::SchedulerPanel(QWidget* parent) : QWidget(parent) {
    setupUI();
}

SchedulerPanel::~SchedulerPanel() {}

void SchedulerPanel::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);
    
    // Title
    QLabel* titleLabel = new QLabel("CPU Scheduler");
    QFont titleFont("Segoe UI", 16, QFont::Bold);
    titleLabel->setFont(titleFont);
    mainLayout->addWidget(titleLabel);
    
    // Algorithm selection
    QGroupBox* configGroup = new QGroupBox("Scheduler Configuration");
    QHBoxLayout* configLayout = new QHBoxLayout(configGroup);
    
    QLabel* algoLabel = new QLabel("Algorithm:");
    algorithmCombo = new QComboBox();
    algorithmCombo->addItems({"FCFS (First Come First Served)", 
                              "SJF (Shortest Job First)", 
                              "Round Robin"});
    configLayout->addWidget(algoLabel);
    configLayout->addWidget(algorithmCombo);
    
    // Time quantum (hidden by default)
    QLabel* tqLabel = new QLabel("Time Quantum:");
    timeQuantumSpinBox = new QSpinBox();
    timeQuantumSpinBox->setMinimum(1);
    timeQuantumSpinBox->setMaximum(100);
    timeQuantumSpinBox->setValue(10);
    timeQuantumSpinBox->setVisible(false);
    tqLabel->setVisible(false);
    configLayout->addWidget(tqLabel);
    configLayout->addWidget(timeQuantumSpinBox);
    
    runBtn = new QPushButton("▶️ Run Scheduler");
    runBtn->setMinimumHeight(35);
    runBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #27ae60;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 5px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: #229954; }"
    );
    configLayout->addWidget(runBtn);
    configLayout->addStretch();
    
    mainLayout->addWidget(configGroup);
    
    // Gantt chart
    QGroupBox* ganttGroup = new QGroupBox("Gantt Chart");
    QVBoxLayout* ganttLayout = new QVBoxLayout(ganttGroup);
    ganttChartView = new QGraphicsView();
    ganttChartView->setScene(new QGraphicsScene());
    ganttChartView->setMinimumHeight(100);
    ganttLayout->addWidget(ganttChartView);
    mainLayout->addWidget(ganttGroup);
    
    // Results table
    QGroupBox* resultsGroup = new QGroupBox("Scheduling Results");
    QVBoxLayout* resultsLayout = new QVBoxLayout(resultsGroup);
    resultTable = new QTableWidget();
    resultTable->setColumnCount(4);
    resultTable->setHorizontalHeaderLabels({"Process", "Waiting Time", "Turnaround Time", "Completion Time"});
    resultTable->horizontalHeader()->setStretchLastSection(true);
    resultTable->setMaximumHeight(150);
    resultsLayout->addWidget(resultTable);
    
    // Averages
    QHBoxLayout* avgLayout = new QHBoxLayout();
    avgWaitingTimeLabel = new QLabel("Avg Waiting Time: 0 ms");
    avgWaitingTimeLabel->setStyleSheet("font-weight: bold;");
    avgTurnaroundTimeLabel = new QLabel("Avg Turnaround Time: 0 ms");
    avgTurnaroundTimeLabel->setStyleSheet("font-weight: bold;");
    avgLayout->addWidget(avgWaitingTimeLabel);
    avgLayout->addSpacing(30);
    avgLayout->addWidget(avgTurnaroundTimeLabel);
    avgLayout->addStretch();
    resultsLayout->addLayout(avgLayout);
    
    mainLayout->addWidget(resultsGroup);
    
    // Connect signals
    connect(algorithmCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &SchedulerPanel::onAlgorithmChanged);
    connect(runBtn, &QPushButton::clicked, this, &SchedulerPanel::onRunScheduler);
    
    setLayout(mainLayout);
}

void SchedulerPanel::onAlgorithmChanged(int index) {
    bool isRoundRobin = (index == 2);
    timeQuantumSpinBox->setVisible(isRoundRobin);
}

void SchedulerPanel::onRunScheduler() {
    // Will be connected to backend scheduler
    drawGanttChart();
}

void SchedulerPanel::drawGanttChart() {
    // Will draw Gantt chart based on scheduling results
}
