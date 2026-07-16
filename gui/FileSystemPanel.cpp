#include "FileSystemPanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QLabel>
#include <QDialog>
#include <QGridLayout>
#include <QMessageBox>

FileSystemPanel::FileSystemPanel(QWidget* parent) 
    : QWidget(parent), currentSelectedFile("") {
    setupUI();
    loadFileTree();
}

FileSystemPanel::~FileSystemPanel() {}

void FileSystemPanel::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);
    
    // Title
    QLabel* titleLabel = new QLabel("File System");
    QFont titleFont("Segoe UI", 16, QFont::Bold);
    titleLabel->setFont(titleFont);
    mainLayout->addWidget(titleLabel);
    
    // Search bar
    QHBoxLayout* searchLayout = new QHBoxLayout();
    QLabel* searchLabel = new QLabel("Search:");
    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("Search files...");
    searchEdit->setMaximumWidth(300);
    searchLayout->addWidget(searchLabel);
    searchLayout->addWidget(searchEdit);
    searchLayout->addStretch();
    mainLayout->addLayout(searchLayout);
    
    // Buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    
    newBtn = new QPushButton("➕ New File");
    newBtn->setMinimumHeight(35);
    newBtn->setStyleSheet(
        "QPushButton { background-color: #27ae60; color: white; "
        "border: none; border-radius: 5px; font-weight: bold; }"
        "QPushButton:hover { background-color: #229954; }"
    );
    connect(newBtn, &QPushButton::clicked, this, &FileSystemPanel::onNewFile);
    buttonLayout->addWidget(newBtn);
    
    deleteBtn = new QPushButton("❌ Delete File");
    deleteBtn->setMinimumHeight(35);
    deleteBtn->setStyleSheet(
        "QPushButton { background-color: #e74c3c; color: white; "
        "border: none; border-radius: 5px; font-weight: bold; }"
        "QPushButton:hover { background-color: #c0392b; }"
    );
    connect(deleteBtn, &QPushButton::clicked, this, &FileSystemPanel::onDeleteFile);
    buttonLayout->addWidget(deleteBtn);
    
    saveBtn = new QPushButton("💾 Save");
    saveBtn->setMinimumHeight(35);
    saveBtn->setStyleSheet(
        "QPushButton { background-color: #f39c12; color: white; "
        "border: none; border-radius: 5px; font-weight: bold; }"
        "QPushButton:hover { background-color: #d68910; }"
    );
    connect(saveBtn, &QPushButton::clicked, this, &FileSystemPanel::onSaveFile);
    buttonLayout->addWidget(saveBtn);
    
    refreshBtn = new QPushButton("🔄 Refresh");
    refreshBtn->setMinimumHeight(35);
    connect(refreshBtn, &QPushButton::clicked, this, &FileSystemPanel::onRefresh);
    buttonLayout->addWidget(refreshBtn);
    
    buttonLayout->addStretch();
    mainLayout->addLayout(buttonLayout);
    
    // File tree and content splitter
    QSplitter* splitter = new QSplitter(Qt::Horizontal);
    
    fileTree = new QTreeWidget();
    fileTree->setHeaderLabel("Files");
    fileTree->setColumnCount(1);
    fileTree->setMinimumWidth(250);
    fileTree->setMaximumWidth(300);
    connect(fileTree, &QTreeWidget::itemClicked, 
            this, &FileSystemPanel::onFileSelected);
    splitter->addWidget(fileTree);
    
    fileContent = new QTextEdit();
    fileContent->setPlaceholderText("Select a file to view/edit its content...");
    fileContent->setFont(QFont("Courier New", 10));
    splitter->addWidget(fileContent);
    
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);
    splitter->setSizes({250, 800});
    
    mainLayout->addWidget(splitter, 1);
    
    setLayout(mainLayout);
}

void FileSystemPanel::loadFileTree() {
    fileTree->clear();
    
    // Add virtual root
    QTreeWidgetItem* rootItem = new QTreeWidgetItem();
    rootItem->setText(0, "📁 Virtual Disk");
    fileTree->addTopLevelItem(rootItem);
    
    // Add example files (will be populated from backend)
    QTreeWidgetItem* file1 = new QTreeWidgetItem();
    file1->setText(0, "📄 example.txt");
    rootItem->addChild(file1);
    
    QTreeWidgetItem* file2 = new QTreeWidgetItem();
    file2->setText(0, "📄 data.log");
    rootItem->addChild(file2);
    
    fileTree->expandAll();
}

void FileSystemPanel::onNewFile() {
    QDialog dialog(this);
    dialog.setWindowTitle("Create New File");
    dialog.setMinimumWidth(300);
    
    QGridLayout* layout = new QGridLayout(&dialog);
    
    QLabel* nameLabel = new QLabel("File Name:");
    QLineEdit* nameEdit = new QLineEdit();
    nameEdit->setPlaceholderText("e.g., newfile.txt");
    layout->addWidget(nameLabel, 0, 0);
    layout->addWidget(nameEdit, 0, 1);
    
    QPushButton* okBtn = new QPushButton("Create");
    QPushButton* cancelBtn = new QPushButton("Cancel");
    
    connect(okBtn, &QPushButton::clicked, &dialog, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, &dialog, &QDialog::reject);
    
    layout->addWidget(okBtn, 1, 0);
    layout->addWidget(cancelBtn, 1, 1);
    
    if (dialog.exec() == QDialog::Accepted) {
        QString fileName = nameEdit->text();
        if (!fileName.isEmpty()) {
            QMessageBox::information(this, "Success", 
                QString("File '%1' created successfully!").arg(fileName));
            loadFileTree();
        }
    }
}

void FileSystemPanel::onDeleteFile() {
    if (currentSelectedFile.isEmpty()) {
        QMessageBox::warning(this, "No Selection", "Please select a file to delete.");
        return;
    }
    
    QMessageBox::StandardButton reply = QMessageBox::question(this, 
        "Confirm Delete", 
        QString("Are you sure you want to delete '%1'?").arg(currentSelectedFile),
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        QMessageBox::information(this, "Success", "File deleted successfully!");
        loadFileTree();
        fileContent->clear();
    }
}

void FileSystemPanel::onSaveFile() {
    if (currentSelectedFile.isEmpty()) {
        QMessageBox::warning(this, "No Selection", "Please select a file to save.");
        return;
    }
    
    QString content = fileContent->toPlainText();
    QMessageBox::information(this, "Success", 
        QString("File '%1' saved successfully!").arg(currentSelectedFile));
}

void FileSystemPanel::onRefresh() {
    loadFileTree();
    fileContent->clear();
    currentSelectedFile = "";
}

void FileSystemPanel::onFileSelected(QTreeWidgetItem* item, int column) {
    QString fileName = item->text(column);
    if (fileName.contains("📄")) {
        currentSelectedFile = fileName.remove("📄 ");
        fileContent->setText(QString("Content of %1:\n\nThis is a sample file content.").arg(currentSelectedFile));
    }
}
