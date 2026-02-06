#include "mainwindow.h"
#include <QMessageBox>
#include <sstream>
#include <stdexcept>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {
    setupUI();
    
    // Инициализация логгера
    #ifdef USE_STATIC_LOGGER
    Logger::init(true, true, "static_app.log");
    #elif defined(USE_DYNAMIC_LOGGER)
    Logger::init(true, true, "dynamic_app.log");
    #elif defined(USE_HEADER_ONLY_LOGGER)
    // Header-only инициализируется автоматически
    #endif
    
    LOG_INFO("Приложение запущено");
}

MainWindow::~MainWindow() {
    #ifdef USE_STATIC_LOGGER
    Logger::cleanup();
    #elif defined(USE_DYNAMIC_LOGGER)
    Logger::cleanup();
    #endif
    LOG_INFO("Приложение завершено");
}

void MainWindow::setupUI() {
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    
    // Выбор типа логгера
    loggerTypeCombo = new QComboBox(this);
    loggerTypeCombo->addItem("Header-Only Logger");
    loggerTypeCombo->addItem("Static Logger");
    loggerTypeCombo->addItem("Dynamic Logger");
    connect(loggerTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onLoggerTypeChanged);
    
    // Кнопки для логирования
    traceButton = new QPushButton("TRACE сообщение", this);
    debugButton = new QPushButton("DEBUG сообщение", this);
    infoButton = new QPushButton("INFO сообщение", this);
    warningButton = new QPushButton("WARNING сообщение", this);
    errorButton = new QPushButton("ERROR сообщение", this);
    criticalButton = new QPushButton("CRITICAL сообщение", this);
    brokenCodeButton = new QPushButton("Сломанный код (демо)", this);
    runtimeErrorButton = new QPushButton("Runtime Error (демо)", this);
    
    // Текстовое поле для отображения логов
    logDisplay = new QTextEdit(this);
    logDisplay->setReadOnly(true);
    
    // Статусная строка
    statusLabel = new QLabel("Готово", this);
    
    // Соединение сигналов
    connect(traceButton, &QPushButton::clicked, this, &MainWindow::onTraceButtonClicked);
    connect(debugButton, &QPushButton::clicked, this, &MainWindow::onDebugButtonClicked);
    connect(infoButton, &QPushButton::clicked, this, &MainWindow::onInfoButtonClicked);
    connect(warningButton, &QPushButton::clicked, this, &MainWindow::onWarningButtonClicked);
    connect(errorButton, &QPushButton::clicked, this, &MainWindow::onErrorButtonClicked);
    connect(criticalButton, &QPushButton::clicked, this, &MainWindow::onCriticalButtonClicked);
    connect(brokenCodeButton, &QPushButton::clicked, this, &MainWindow::onBrokenCodeButtonClicked);
    connect(runtimeErrorButton, &QPushButton::clicked, this, &MainWindow::demonstrateRuntimeError);
    
    // Добавление виджетов в layout
    mainLayout->addWidget(new QLabel("Выберите тип логгера:", this));
    mainLayout->addWidget(loggerTypeCombo);
    mainLayout->addWidget(traceButton);
    mainLayout->addWidget(debugButton);
    mainLayout->addWidget(infoButton);
    mainLayout->addWidget(warningButton);
    mainLayout->addWidget(errorButton);
    mainLayout->addWidget(criticalButton);
    mainLayout->addWidget(brokenCodeButton);
    mainLayout->addWidget(runtimeErrorButton);
    mainLayout->addWidget(new QLabel("Логи:", this));
    mainLayout->addWidget(logDisplay);
    mainLayout->addWidget(statusLabel);
    
    setCentralWidget(centralWidget);
    setWindowTitle("Демонстрация Logger Library");
    resize(600, 500);
}

void MainWindow::onTraceButtonClicked() {
    logWithCurrentLogger("Нажата кнопка TRACE", 0);
}

void MainWindow::onDebugButtonClicked() {
    logWithCurrentLogger("Нажата кнопка DEBUG", 1);
}

void MainWindow::onInfoButtonClicked() {
    logWithCurrentLogger("Нажата кнопка INFO", 2);
}

void MainWindow::onWarningButtonClicked() {
    logWithCurrentLogger("Нажата кнопка WARNING", 3);
}

void MainWindow::onErrorButtonClicked() {
    logWithCurrentLogger("Нажата кнопка ERROR", 4);
}

void MainWindow::onCriticalButtonClicked() {
    logWithCurrentLogger("Нажата кнопка CRITICAL", 5);
}

void MainWindow::onBrokenCodeButtonClicked() {
    // Демонстрация работы с "сломанным" логгером
    #ifdef USE_HEADER_ONLY_LOGGER
    LOG_INFO_H("Правильный логгер:");
    LOG_ERROR_H("Это ошибка с информацией о файле и строке");
    
    logDisplay->append("=== Сравнение с сломанным логгером ===");
    logDisplay->append("Правильный логгер показывает:");
    logDisplay->append("[2024-01-15 10:30:45.123] [ERROR] Сообщение [File: mainwindow.cpp:123]");
    
    logDisplay->append("\nСломанный логгер показывает:");
    logDisplay->append("ERROR: Сообщение");
    logDisplay->append("(нет временной метки, нет информации о файле/строке)");
    
    // Использование "сломанных" макросов
    BAD_LOG_TRACE("Трассировка");
    BAD_LOG_ERROR("Ошибка без контекста");
    #endif
}

void MainWindow::demonstrateRuntimeError() {
    try {
        // Создаем runtime error для демонстрации
        LOG_ERROR("Попытка вызвать runtime error...");
        throw std::runtime_error("Демонстрационная ошибка выполнения");
    } catch (const std::exception& e) {
        LOG_CRITICAL(std::string("Поймано исключение: ") + e.what());
        QMessageBox::critical(this, "Runtime Error", 
                             "Исключение перехвачено и записано в лог");
    }
}

void MainWindow::onLoggerTypeChanged(int index) {
    QString message;
    switch(index) {
        case 0: message = "Header-Only логгер выбран"; break;
        case 1: message = "Статический логгер выбран (с /MT - будет ошибка линковки с Qt)"; break;
        case 2: message = "Динамический логгер выбран (с /MD - совместимо с Qt)"; break;
    }
    
    statusLabel->setText(message);
    LOG_INFO(message.toStdString());
}

void MainWindow::logWithCurrentLogger(const std::string& message, int level) {
    #ifdef USE_STATIC_LOGGER
    switch(level) {
        case 0: Logger::trace(message); break;
        case 1: Logger::debug(message); break;
        case 2: Logger::info(message); break;
        case 3: Logger::warning(message); break;
        case 4: Logger::error(message); break;
        case 5: Logger::critical(message); break;
    }
    #elif defined(USE_DYNAMIC_LOGGER)
    switch(level) {
        case 0: Logger::trace(message); break;
        case 1: Logger::debug(message); break;
        case 2: Logger::info(message); break;
        case 3: Logger::warning(message); break;
        case 4: Logger::error(message); break;
        case 5: Logger::critical(message); break;
    }
    #elif defined(USE_HEADER_ONLY_LOGGER)
    switch(level) {
        case 0: LOG_TRACE_H(message); break;
        case 1: LOG_DEBUG_H(message); break;
        case 2: LOG_INFO_H(message); break;
        case 3: LOG_WARNING_H(message); break;
        case 4: LOG_ERROR_H(message); break;
        case 5: LOG_CRITICAL_H(message); break;
    }
    #endif
    
    // Отображение в UI
    QString levelStr;
    switch(level) {
        case 0: levelStr = "TRACE"; break;
        case 1: levelStr = "DEBUG"; break;
        case 2: levelStr = "INFO"; break;
        case 3: levelStr = "WARNING"; break;
        case 4: levelStr = "ERROR"; break;
        case 5: levelStr = "CRITICAL"; break;
    }
    
    logDisplay->append(QString("[%1] %2").arg(levelStr).arg(QString::fromStdString(message)));
}