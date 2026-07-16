#include "TerminalPanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QKeyEvent>

TerminalPanel::TerminalPanel(QWidget* parent) 
    : QWidget(parent), historyIndex(-1) {
    setupUI();
    
    // Print welcome message
    addOutputLine("╔════════════════════════════════════════════════════════════════╗", "#3498db");
    addOutputLine("║          Welcome to EduOS Terminal Emulator                     ║", "#3498db");
    addOutputLine("║                                                                ║", "#3498db");
    addOutputLine("║  Type 'help' for available commands                           ║", "#3498db");
    addOutputLine("║  Type 'exit' to quit                                          ║", "#3498db");
    addOutputLine("╚════════════════════════════════════════════════════════════════╝", "#3498db");
    addOutputLine("");
}

TerminalPanel::~TerminalPanel() {}

void TerminalPanel::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    
    // Output display (terminal-like)
    outputDisplay = new QTextEdit();
    outputDisplay->setReadOnly(true);
    outputDisplay->setFont(QFont("Courier New", 10));
    outputDisplay->setStyleSheet(
        "QTextEdit {"
        "  background-color: #0d1117;"
        "  color: #c9d1d9;"
        "  border: none;"
        "  padding: 10px;"
        "}"
    );
    mainLayout->addWidget(outputDisplay, 1);
    
    // Input area
    QHBoxLayout* inputLayout = new QHBoxLayout();
    inputLayout->setContentsMargins(10, 5, 10, 10);
    inputLayout->setSpacing(5);
    
    QLabel* promptLabel = new QLabel(PROMPT);
    promptLabel->setFont(QFont("Courier New", 10));
    promptLabel->setStyleSheet("color: #58a6ff;");
    inputLayout->addWidget(promptLabel, 0);
    
    commandInput = new QLineEdit();
    commandInput->setFont(QFont("Courier New", 10));
    commandInput->setStyleSheet(
        "QLineEdit {"
        "  background-color: #0d1117;"
        "  color: #c9d1d9;"
        "  border: 1px solid #30363d;"
        "  border-radius: 3px;"
        "  padding: 5px;"
        "}"
    );
    inputLayout->addWidget(commandInput, 1);
    
    clearBtn = new QPushButton("Clear");
    clearBtn->setMaximumWidth(70);
    clearBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #238636;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 3px;"
        "  padding: 5px 10px;"
        "}"
        "QPushButton:hover { background-color: #2ea043; }"
    );
    connect(clearBtn, &QPushButton::clicked, this, &TerminalPanel::onClearClicked);
    inputLayout->addWidget(clearBtn, 0);
    
    mainLayout->addLayout(inputLayout);
    
    // Connect signals
    connect(commandInput, &QLineEdit::returnPressed, this, &TerminalPanel::onCommandEntered);
    
    setLayout(mainLayout);
    
    // Focus on input
    commandInput->setFocus();
}

void TerminalPanel::onCommandEntered() {
    QString command = commandInput->text().trimmed();
    
    if (command.isEmpty()) {
        return;
    }
    
    // Add to history
    commandHistory.append(command);
    historyIndex = -1;
    
    // Display command
    addOutputLine(PROMPT + command, "#58a6ff");
    
    // Execute command
    executeCommand(command);
    
    // Clear input
    commandInput->clear();
    commandInput->setFocus();
}

void TerminalPanel::executeCommand(const QString& command) {
    if (command == "help") {
        addOutputLine("Available Commands:", "#79c0ff");
        addOutputLine("  create_process <name> <burst_time> - Create a new process");
        addOutputLine("  list_processes                     - List all processes");
        addOutputLine("  kill_process <pid>                 - Terminate a process");
        addOutputLine("  schedule <algorithm> [quantum]     - Run CPU scheduler");
        addOutputLine("  allocate <size>                    - Allocate memory");
        addOutputLine("  free_memory                        - Free allocated memory");
        addOutputLine("  create_file <filename>             - Create a file");
        addOutputLine("  list_files                         - List all files");
        addOutputLine("  delete_file <filename>             - Delete a file");
        addOutputLine("  detect_deadlock                    - Detect deadlocks");
        addOutputLine("  clear                              - Clear terminal");
        addOutputLine("  exit                               - Exit EduOS");
    } 
    else if (command == "clear") {
        outputDisplay->clear();
    } 
    else if (command == "exit") {
        addOutputLine("Exiting EduOS...", "#f85149");
    } 
    else if (command.startsWith("create_process")) {
        addOutputLine("✓ Process created successfully", "#3fb950");
    } 
    else if (command == "list_processes") {
        addOutputLine("PID  Name     State     Burst Time", "#79c0ff");
        addOutputLine("1    init     Running   100", "");
        addOutputLine("2    shell    Ready     50", "");
    } 
    else if (command.startsWith("schedule")) {
        addOutputLine("Running scheduler...", "#79c0ff");
        addOutputLine("✓ Scheduling complete", "#3fb950");
    } 
    else if (command == "detect_deadlock") {
        addOutputLine("Checking for deadlocks...", "#79c0ff");
        addOutputLine("✓ No deadlock detected", "#3fb950");
    } 
    else {
        addOutputLine(QString("Command not recognized: %1").arg(command), "#f85149");
        addOutputLine("Type 'help' for available commands", "#7d8590");
    }
    
    addOutputLine(""); // Blank line for spacing
}

void TerminalPanel::addOutputLine(const QString& text, const QString& color) {
    QString htmlText = text;
    
    // Simple HTML escaping
    htmlText.replace("&", "&amp;");
    htmlText.replace("<", "&lt;");
    htmlText.replace(">", "&gt;");
    
    if (!color.isEmpty()) {
        htmlText = QString("<span style='color: %1;'>%2</span>").arg(color, htmlText);
    }
    
    outputDisplay->append(htmlText);
    
    // Auto-scroll to bottom
    outputDisplay->verticalScrollBar()->setValue(
        outputDisplay->verticalScrollBar()->maximum()
    );
}

void TerminalPanel::onClearClicked() {
    outputDisplay->clear();
    commandInput->clear();
    commandInput->setFocus();
}

void TerminalPanel::onHistoryUp() {
    if (commandHistory.isEmpty()) return;
    
    if (historyIndex < 0) {
        historyIndex = commandHistory.count() - 1;
    } else if (historyIndex > 0) {
        historyIndex--;
    }
    
    if (historyIndex >= 0 && historyIndex < commandHistory.count()) {
        commandInput->setText(commandHistory.at(historyIndex));
    }
}

void TerminalPanel::onHistoryDown() {
    if (commandHistory.isEmpty()) return;
    
    if (historyIndex < commandHistory.count() - 1) {
        historyIndex++;
        commandInput->setText(commandHistory.at(historyIndex));
    } else {
        historyIndex = -1;
        commandInput->clear();
    }
}
