#include "Logger.h"
#include <iostream>
#include <string>
#include <chrono>
#include <ctime>

std::vector<LogEntry> Logger::messages;
const std::string Logger::ESC = "\033[";
const std::string Logger::BAD = "31m";
const std::string Logger::OK = "32m";
const std::string Logger::RESET = "\033[m";

std::string CurrentDateTimeToString() {
	std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
	std::string output(30, '\0');
	std::tm timeInfo = {};
	localtime_s(&timeInfo, &now);
	std::strftime(&output[0], output.size(), "%d-%b-%Y %H:%M:%S", &timeInfo);
	return output;
}

void Logger::log(const std::string& output)
{
	std::string message = "LOG: " + CurrentDateTimeToString() + ": " + output;
	std::cout << ESC << OK << message << RESET;
	messages.push_back({
		LogType::LOG_INFO,
		message
	});
}

void Logger::log(const int& output, const bool newLine)
{
	std::string message = "LOG: " + CurrentDateTimeToString() + ": ";
	if (newLine)
	{
		std::cout << ESC << OK << message << output << RESET << '\n';
		return;
	}

	std::cout << ESC << OK << message << RESET ;
	messages.push_back({
		LogType::LOG_INFO,
		message
	});
}

void Logger::err(const std::string& output)
{
	std::string message = "ERR: " + CurrentDateTimeToString() + ": " + output;
	std::cout << ESC << BAD << message << RESET;
	messages.push_back({
		LogType::LOG_ERROR,
		message
	});
}

void Logger::err(const int& output, const bool newLine)
{
	std::string message = "ERR: " + CurrentDateTimeToString() + ": ";
	if (newLine)
	{
		std::cout << ESC << BAD << message << output << RESET << '\n';
		return;
	}

	std::cout << ESC << BAD << message << RESET;
	messages.push_back({
		LogType::LOG_ERROR,
		message
	});
}
