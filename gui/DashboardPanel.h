#ifndef DASHBOARDPANEL_H
#define DASHBOARDPANEL_H

#include <QWidget>
#include <QLabel>
#include <QProgressBar>
#include <QListWidget>
#include <QVBoxLayout>

class DashboardPanel : public QWidget {
    Q_OBJECT

public:
    DashboardPanel(QWidget* parent = nullptr);
    ~DashboardPanel();

private slots:
    void updateDashboard();

private:
    void setupUI();
    void createSummaryCard(QWidget* parent, const QString& title, 
                          const QString& value, const QString& icon);
    
    QLabel* totalProcessesLabel;
    QLabel* freeMemoryLabel;
    QLabel* filesCountLabel;
    QLabel* deadlockStatusLabel;
    QProgressBar* cpuUsageBar;
    QListWidget* activityLog;
};

#endif // DASHBOARDPANEL_H
