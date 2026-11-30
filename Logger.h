#pragma once
#include <fstream>
#include <string>
#include <iostream>
#include "Utils.h"

class Logger {
private:
    static std::ofstream logFile;
    static std::string currentLogFileName;

public:
    static void init();
    static void shutdown();
    static void logAction(const std::string& action);
    static std::string getLogFileName();
};