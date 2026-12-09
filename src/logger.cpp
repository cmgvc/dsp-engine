/*
    CHLOE GAVRILOVIC
    2026-12-08
*/
#include <iostream>
#include <ctime>
#include <fstream>
#include "logger.hpp"

namespace
{
std::string filename;
}

void Logger::Log(LogLevel level, std::string message)
{
    std::ofstream file(filename, std::ios::app);
    if (!file)
    {
        std::cerr << "Error logging message: File not open.\n";
        return;
    }

    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);

    char buffer[80];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localTime);

    const char* levelName = "ERROR";
    switch (level)
    {
        case LogLevel::INFO:
            levelName = "INFO";
            break;
        case LogLevel::WARNING:
            levelName = "WARNING";
            break;
        case LogLevel::ERROR:
            break;
    }

    file << buffer << " [" << levelName << "] " << message << '\n';
}

void Logger::CreateLogger()
{
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);

    char buffer[80];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d_%H-%M-%S", localTime);
    std::string name(buffer);
    filename = name;

    std::ofstream file(filename);
    if (!file)
    {
        std::cerr << "Error creating file.\n";
        return;
    }
}