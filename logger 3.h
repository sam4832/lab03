#pragma once

#include <iostream>
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <mutex>
#include <memory>

namespace HeaderOnlyLogger {

enum class LogLevel {
    TRACE,
    DEBUG,
    INFO,
    WARNING,
    ERROR,
    CRITICAL
};

class Logger {
private:
    std::ofstream logFile;
    std::mutex logMutex;
    bool toConsole;
    bool toFile;
    
    std::string getCurrentTime() {
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()) % 1000;
        
        std::stringstream ss;
        ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
        ss << '.' << std::setfill('0') << std::setw(3) << ms.count();
        return ss.str();
    }
    
    std::string levelToString(LogLevel level) {
        switch(level) {
            case LogLevel::TRACE: return "TRACE";
            case LogLevel::DEBUG: return "DEBUG";
            case LogLevel::INFO: return "INFO";
            case LogLevel::WARNING: return "WARNING";
            case LogLevel::ERROR: return "ERROR";
            case LogLevel::CRITICAL: return "CRITICAL";
            default: return "UNKNOWN";
        }
    }
    
    void log(LogLevel level, const std::string& message, 
                   const char* file = "", int line = 0) {
        std::lock_guard<std::mutex> lock(logMutex);
        
        std::stringstream ss;
        ss << "[" << getCurrentTime() << "] ";
        ss << "[" << levelToString(level) << "] ";
        ss << message;
        
        if (level >= LogLevel::ERROR && file && strlen(file) > 0) {
            ss << " [File: " << file << ":" << line << "]";
        }
        
        std::string logEntry = ss.str();
        
        if (toConsole) {
            std::cout << logEntry << std::endl;
        }
        
        if (toFile && logFile.is_open()) {
            logFile << logEntry << std::endl;
            logFile.flush();
        }
    }
    
public:
    Logger(bool console = true, bool file = true, 
                    const std::string& filename = "application.log") 
        : toConsole(console), toFile(file) {
        if (file) {
            logFile.open(filename, std::ios::app);
        }
    }
    
    ~Logger() {
        if (logFile.is_open()) {
            logFile.close();
        }
    }
    
    void trace(const std::string& message) {
        log(LogLevel::TRACE, message);
    }
    
    void debug(const std::string& message) {
        log(LogLevel::DEBUG, message);
    }
    
    void info(const std::string& message) {
        log(LogLevel::INFO, message);
    }
    
    void warning(const std::string& message) {
        log(LogLevel::WARNING, message);
    }
    
    void error(const std::string& message, 
                     const char* file = __FILE__, int line = __LINE__) {
        log(LogLevel::ERROR, message, file, line);
    }
    
    void critical(const std::string& message,
                        const char* file = __FILE__, int line = __LINE__) {
        log(LogLevel::CRITICAL, message, file, line);
    }
};

// Глобальный экземпляр (синглтон)
inline Logger& getLogger() {
    static Logger logger;
    return logger;
}

} // namespace HeaderOnlyLogger

// Макросы для удобного использования
#define LOG_TRACE_H(msg) HeaderOnlyLogger::getLogger().trace(msg)
#define LOG_DEBUG_H(msg) HeaderOnlyLogger::getLogger().debug(msg)
#define LOG_INFO_H(msg) HeaderOnlyLogger::getLogger().info(msg)
#define LOG_WARNING_H(msg) HeaderOnlyLogger::getLogger().warning(msg)
#define LOG_ERROR_H(msg) HeaderOnlyLogger::getLogger().error(msg, __FILE__, __LINE__)
#define LOG_CRITICAL_H(msg) HeaderOnlyLogger::getLogger().critical(msg, __FILE__, __LINE__)

// "Сломанные" версии макросов для демонстрации
#define BAD_LOG_TRACE(msg) std::cout << "TRACE: " << msg << std::endl  // Нет временной метки
#define BAD_LOG_ERROR(msg) std::cerr << "ERROR: " << msg << std::endl  // Нет информации о файле и строке