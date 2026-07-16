#ifndef DEADLOCKPANEL_H
#define DEADLOCKPANEL_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QGraphicsView>
#include <QLabel>

class DeadlockPanel : public QWidget {
    Q_OBJECT

public:
    DeadlockPanel(QWidget* parent = nullptr);
    ~DeadlockPanel();

private slots:
    void onDetectDeadlock();
    void onAddProcess();
    void onAddResource();
    void onClear();

private:
    void setupUI();
    void drawWaitForGraph();
    
    QTableWidget* allocationTable;
    QTableWidget* requestTable;
    QPushButton* detectBtn;
    QPushButton* addProcessBtn;
    QPushButton* addResourceBtn;
    QPushButton* clearBtn;
    QGraphicsView* waitForGraphView;
    QLabel* statusLabel;
    QLabel* cycleLabel;
};

#endif // DEADLOCKPANEL_H
