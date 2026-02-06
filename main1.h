#pragma once

#include <QMainWindow>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QLabel>
#include <QTextEdit>
#include <QComboBox>

// Выберите одну из версий логгера
// #define USE_STATIC_LOGGER
// #define USE_DYNAMIC_LOGGER
#define USE_HEADER_ONLY_LOGGER

#ifdef USE_STATIC_LOGGER
    #include "../logger_static/logger.h"
#elif defined(USE_DYNAMIC_LOGGER)
    #include "../logger_dynamic/logger.h"
#elif defined(USE_HEADER_ONLY_LOGGER)
    #include "../logger_header_only/logger.h"
#endif

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onTraceButtonClicked();
    void onDebugButtonClicked();
    void onInfoButtonClicked();
    void onWarningButtonClicked();
    void onErrorButtonClicked();
    void onCriticalButtonClicked();
    void onBrokenCodeButtonClicked();
    void onLoggerTypeChanged(int index);
    void demonstrateRuntimeError();

private:
    void setupUI();
    void logWithCurrentLogger(const std::string& message, int level);
    
    QPushButton *traceButton;
    QPushButton *debugButton;
    QPushButton *infoButton;
    QPushButton *warningButton;
    QPushButton *errorButton;
    QPushButton *criticalButton;
    QPushButton *brokenCodeButton;
    QPushButton *runtimeErrorButton;
    QComboBox *loggerTypeCombo;
    QTextEdit *logDisplay;
    QLabel *statusLabel;
};