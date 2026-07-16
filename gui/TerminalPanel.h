#ifndef TERMINALPANEL_H
#define TERMINALPANEL_H

#include <QWidget>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QStringList>

class TerminalPanel : public QWidget {
    Q_OBJECT

public:
    TerminalPanel(QWidget* parent = nullptr);
    ~TerminalPanel();

private slots:
    void onCommandEntered();
    void onClearClicked();
    void onHistoryUp();
    void onHistoryDown();

private:
    void setupUI();
    void executeCommand(const QString& command);
    void addOutputLine(const QString& text, const QString& color = "black");
    
    QTextEdit* outputDisplay;
    QLineEdit* commandInput;
    QPushButton* clearBtn;
    
    QStringList commandHistory;
    int historyIndex;
    
    const QString PROMPT = "eduos> ";
};

#endif // TERMINALPANEL_H
