#pragma once

#include <string>

enum ELogLevel
{
	INFO,
	WARNING,
	ERROR
};

// CLASSE DE LOG, À UTILISER AVEC SES MACRO !
class Logger
{
public:
	static void PrintLog(const std::string& log, ELogLevel logLevel);
};

#define LOG_INFO(log)  Logger::PrintLog(log, ELogLevel::INFO)
#define LOG_WARNING(log) Logger::PrintLog(log, ELogLevel::WARNING)
#define LOG_ERROR(log) Logger::PrintLog(log, ELogLevel::ERROR)