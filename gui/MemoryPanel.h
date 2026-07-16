#ifndef MEMORYPANEL_H
#define MEMORYPANEL_H

#include <QWidget>
#include <QComboBox>
#include <QPushButton>
#include <QSpinBox>
#include <QLineEdit>
#include <QLabel>
#include <QGraphicsView>

class MemoryPanel : public QWidget {
    Q_OBJECT

public:
    MemoryPanel(QWidget* parent = nullptr);
    ~MemoryPanel();

private slots:
    void onAllocateMemory();
    void onFreeMemory();
    void onRefresh();
    void updateMemoryMap();

private:
    void setupUI();
    void drawMemoryMap();
    
    QComboBox* strategyCombo;
    QLineEdit* processNameEdit;
    QSpinBox* memorySizeSpinBox;
    QPushButton* allocateBtn;
    QPushButton* freeBtn;
    QPushButton* refreshBtn;
    QLabel* totalMemoryLabel;
    QLabel* usedMemoryLabel;
    QLabel* freeMemoryLabel;
    QGraphicsView* memoryMapView;
};

#endif // MEMORYPANEL_H
