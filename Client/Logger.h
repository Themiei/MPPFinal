#pragma once
#include <atomic>

#define LOG_DEBUG(...) Logger::Get().Log(LogLevel::Debug, __VA_ARGS__)
#define LOG_INFO(...)  Logger::Get().Log(LogLevel::Info, __VA_ARGS__)
#define LOG_WARN(...)  Logger::Get().Log(LogLevel::Warning, __VA_ARGS__)
#define LOG_ERROR(...) Logger::Get().Log(LogLevel::Error, __VA_ARGS__)


enum class LogLevel
{
	Debug,
	Info,
	Warning,
	Error
};

class Logger
{

	public :
		static Logger& Get();
		void SetLevel(LogLevel level) { m_MinLevel = level; }
		void Log(LogLevel level, const char* fmt, ...);
	
	private:
		Logger() = default;
		Logger(const Logger&) = delete;
		Logger& operator = (const Logger&) = delete;

		std::atomic<LogLevel> m_MinLevel{ LogLevel::Debug };
};

//Logger allows logs info and warning to be sent to the screen in an organised manner

