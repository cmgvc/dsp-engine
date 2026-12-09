/*
    CHLOE GAVRILOVIC
    2026-12-08
*/
#include <string>

enum class LogLevel
{
    INFO,
    WARNING,
    ERROR
};

class Logger
{
public:
    void Log(LogLevel level, std::string message);
    void CreateLogger();

};
