#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    // Демонстрация проблемы runtime mixing
    #ifdef USE_STATIC_LOGGER
    // Qt использует /MD (Multi-threaded DLL)
    // Статическая библиотека собрана с /MT (Multi-threaded)
    // Это вызовет ошибку линковки:
    // LNK2038: mismatch detected for 'RuntimeLibrary'
    #endif
    
    MainWindow window;
    window.show();
    
    return app.exec();
}