#include "Logger.h"
#include <chrono>
#include <format>

std::ofstream Logger::logFile;
std::string Logger::currentLogFileName = "";
static redirect_output_wrapper wrapper(std::cerr);

void Logger::init() {
    auto now = std::chrono::system_clock::now();
    currentLogFileName = std::format("{:%d_%m_%Y_%H_%M_%S}_log.txt", now);

    logFile.open(currentLogFileName, std::ios::out);
    if (!logFile.is_open()) {
        std::cerr << "Íå óäàëîñü ñîçäàòü ëîã-ôàéë!" << std::endl;
        return;
    }

    wrapper.redirect(logFile);

    std::time_t t = std::chrono::system_clock::to_time_t(now);
    char timeBuffer[26];
    ctime_s(timeBuffer, sizeof(timeBuffer), &t);
    logFile << "=== ËÎÃ ÇÀÏÓÙÅÍ: " << timeBuffer << "===" << std::endl;
}

void Logger::shutdown() {
    if (logFile.is_open()) {
        logFile << "=== ËÎÃ ÇÀÂÅÐØÅÍ ===" << std::endl;
        logFile.close();
    }
}

void Logger::logAction(const std::string& action) {
    if (logFile.is_open()) {
        auto now = std::chrono::system_clock::now();
        logFile << std::format("[{:%H:%M:%S}] {}\n", now, action);
        logFile.flush();
    }
}

std::string Logger::getLogFileName() {
    return currentLogFileName;
}