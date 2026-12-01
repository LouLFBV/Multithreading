#include "Logger.h"

#include <iostream>
#include <string>

void Logger::PrintLog(const std::string& log, ELogLevel logLevel)
{
	std::string logLevelString = "";
	switch (logLevel)
	{
	case INFO:
		logLevelString = "[INFO] ";
		break;
	case WARNING:
		logLevelString = "[WARNING] ";
		break;
	case ERROR:
		logLevelString = "[ERROR] ";
		break;
	default:
		logLevelString = "[INFO] ";
		break;
	}
	std::cerr << logLevelString << log << std::endl;
}
