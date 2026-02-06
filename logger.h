#pragma once

#include <iostream>
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <mutex>

#ifdef _WIN32
    #ifdef LOGGER_STATIC_EXPORT
        #define LOGGER_API __declspec(dllexport)
    #else
        #define LOGGER_API __declspec(dllimport)
    #endif
#else
    #define LOGGER_API
#endif

enum class LogLevel {
    TRACE,
    DEBUG,
    INFO,
    WARNING,
    ERROR,
    CRITICAL
};

class LOGGER_API Logger {
private:
    static std::ofstream logFile;
    static std::mutex logMutex;
    static bool toConsole;
    static bool toFile;
    
    static std::string getCurrentTime() {
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()) % 1000;
        
        std::stringstream ss;
        ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
        ss << '.' << std::setfill('0') << std::setw(3) << ms.count();
        return ss.str();
    }
    
    static std::string levelToString(LogLevel level) {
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
    
    static void log(LogLevel level, const std::string& message, 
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
    static void init(bool console = true, bool file = true, 
                    const std::string& filename = "application.log") {
        toConsole = console;
        toFile = file;
        
        if (file) {
            logFile.open(filename, std::ios::app);
        }
    }
    
    static void cleanup() {
        if (logFile.is_open()) {
            logFile.close();
        }
    }
    
    static void trace(const std::string& message) {
        log(LogLevel::TRACE, message);
    }
    
    static void debug(const std::string& message) {
        log(LogLevel::DEBUG, message);
    }
    
    static void info(const std::string& message) {
        log(LogLevel::INFO, message);
    }
    
    static void warning(const std::string& message) {
        log(LogLevel::WARNING, message);
    }
    
    static void error(const std::string& message, 
                     const char* file = __FILE__, int line = __LINE__) {
        log(LogLevel::ERROR, message, file, line);
    }
    
    static void critical(const std::string& message,
                        const char* file = __FILE__, int line = __LINE__) {
        log(LogLevel::CRITICAL, message, file, line);
    }
};

// Инициализация статических членов
std::ofstream Logger::logFile;
std::mutex Logger::logMutex;
bool Logger::toConsole = true;
bool Logger::toFile = true;

// Макросы для удобного использования
#define LOG_TRACE(msg) Logger::trace(msg)
#define LOG_DEBUG(msg) Logger::debug(msg)
#define LOG_INFO(msg) Logger::info(msg)
#define LOG_WARNING(msg) Logger::warning(msg)
#define LOG_ERROR(msg) Logger::error(msg, __FILE__, __LINE__)
#define LOG_CRITICAL(msg) Logger::critical(msg, __FILE__, __LINE__)