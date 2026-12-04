#include "Logger.h"

#include <iostream>
#include <string>

void Logger::PrintLog(const std::string& log, ELogLevel logLevel) noexcept
{
	std::string logLevelString = "";
	switch (logLevel)
	{
	case ELogLevel::INFO:
		logLevelString = "[INFO] ";
		break;
	case ELogLevel::WARNING:
		logLevelString = "[WARNING] ";
		break;
	case ELogLevel::ERROR:
		logLevelString = "[ERROR] ";
		break;
	default:
		logLevelString = "[INFO] ";
		break;
	}
	std::cerr << logLevelString << log << std::endl;
}
