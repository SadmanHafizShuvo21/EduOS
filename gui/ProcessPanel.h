#ifndef PROCESSPANEL_H
#define PROCESSPANEL_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSpinBox>
#include <QLineEdit>
#include <memory>

class ProcessPanel : public QWidget {
    Q_OBJECT

public:
    ProcessPanel(QWidget* parent = nullptr);
    ~ProcessPanel();

private slots:
    void onCreateProcessClicked();
    void onKillProcessClicked();
    void onRefreshClicked();
    void updateProcessTable();
    void onProcessTableSelectionChanged();

private:
    void setupUI();
    void populateProcessTable();
    void createProcessDialog();
    void killSelectedProcess();
    
    // UI Components
    QTableWidget* processTable;
    QPushButton* createBtn;
    QPushButton* killBtn;
    QPushButton* refreshBtn;
    QLabel* processCountLabel;
    QLabel* selectedProcessLabel;
    
    // For create dialog
    QLineEdit* processNameEdit;
    QSpinBox* burstTimeSpinBox;
    
    // State
    int selectedProcessPID;
};

#endif // PROCESSPANEL_H
