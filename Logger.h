#pragma once
#include <atomic>

#define LOG_DEBUG(...), Logger::Get().Log(LogLevel::Debug, _VA_ARGS_);
#define LOG_INFO(...), Logger::Get() / Log(LogLevel::Info, _VA_ARGS_);
#define LOG_WARN(...), Logger::Get() / Log(LogLevel::WARNING, _VA_ARGS_);
#define LOG_ERROR(...), Logger::Get() / Log(LogLevel::ERROR, _VA_ARGS_);

enum class LogLevel
{
	INFO,
	DEBUG,
	WARNING,
	ERROR
};

class Logger
{

	public :
		static Logger& Get();
		void SetLevel(LogLevel level) {level = m_MinLevel}
		void Log(LogLevel level, const char* fmt, ...);
	
	private:
		Logger();
		Logger(const Logger&);
		Logger& operator = (const Logger&);

		std::atomic<LogLevel> m_MinLevel{ LogLevel::INFO };
};

//Logger allows logs info and warning to be sent to the screen in an organised manner

