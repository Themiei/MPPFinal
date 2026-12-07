#include "Logger.h"
#include <cstdio>
#include <cstdarg>
#include <ctime>
#include <windows.h>

Logger& Logger::Get()
{
    static Logger instance;
    return instance;
}

void Logger::Log(LogLevel level, const char* fmt, ...)
{
    if (level < m_MinLevel) 
        return;

    static const char* const names[] = { "DEBUG", "INFO", "WARN", "ERROR" };

    char msg[1024];
    va_list args;
    va_start(args, fmt);
    vsnprintf(msg, sizeof(msg), fmt, args);
    va_end(args);

    time_t now = time(nullptr);
    tm local;
    localtime_s(&local, &now);

    char line[1200];
    snprintf(line, sizeof(line), "[%02d:%02d:%02d] [%-5s] [T%lu] %s\n", local.tm_hour, local.tm_min, local.tm_sec, names[(int)level], GetCurrentThreadId(), msg);

    fputs(line, stdout);
}