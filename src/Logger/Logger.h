#pragma once
#include<string>
#include <vector>



enum LogType {
	LOG_ERROR,
	LOG_WARNING,
	LOG_INFO,
};

struct LogEntry {
	LogType type;
	std::string log;
};

class Logger {
public:
	static void log(const std::string& output);
	static void log(const int& output, const bool newLine = true);

	static void err(const std::string& output);
	static void err(const int& output, const bool newLine = true);

public:
	static std::vector<LogEntry> messages;
	static std::string smth;
	static const std::string ESC;
	static const std::string BAD;
	static const std::string OK;
	static const std::string RESET;
};