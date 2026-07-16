#ifndef FILESYSTEMPANEL_H
#define FILESYSTEMPANEL_H

#include <QWidget>
#include <QTreeWidget>
#include <QTextEdit>
#include <QPushButton>
#include <QLineEdit>
#include <QSplitter>

class FileSystemPanel : public QWidget {
    Q_OBJECT

public:
    FileSystemPanel(QWidget* parent = nullptr);
    ~FileSystemPanel();

private slots:
    void onNewFile();
    void onDeleteFile();
    void onSaveFile();
    void onRefresh();
    void onFileSelected(QTreeWidgetItem* item, int column);

private:
    void setupUI();
    void loadFileTree();
    
    QTreeWidget* fileTree;
    QTextEdit* fileContent;
    QPushButton* newBtn;
    QPushButton* deleteBtn;
    QPushButton* saveBtn;
    QPushButton* refreshBtn;
    QLineEdit* searchEdit;
    
    QString currentSelectedFile;
};

#endif // FILESYSTEMPANEL_H
