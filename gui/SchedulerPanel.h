#ifndef SCHEDULERPANEL_H
#define SCHEDULERPANEL_H

#include <QWidget>
#include <QComboBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QGraphicsView>
#include <QLabel>

class SchedulerPanel : public QWidget {
    Q_OBJECT

public:
    SchedulerPanel(QWidget* parent = nullptr);
    ~SchedulerPanel();

private slots:
    void onAlgorithmChanged(int index);
    void onRunScheduler();
    void drawGanttChart();

private:
    void setupUI();
    
    QComboBox* algorithmCombo;
    QSpinBox* timeQuantumSpinBox;
    QPushButton* runBtn;
    QGraphicsView* ganttChartView;
    QTableWidget* resultTable;
    QLabel* avgWaitingTimeLabel;
    QLabel* avgTurnaroundTimeLabel;
};

#endif // SCHEDULERPANEL_H
