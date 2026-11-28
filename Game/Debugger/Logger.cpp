#define _CRT_SECURE_NO_WARNINGS 

#include "Logger.h"
#include <memory>
#include <stdexcept>
#ifdef _WIN32
	#include <windows.h>// i hate this guy man
#endif


Logger* Logger::sInstance = nullptr;

Logger::Logger()
	: m_logFileName("Log/log.txt"), m_logFile(nullptr)
{
	Init();
}

void Logger::Init()
{
	ClearLogFolder();
	m_logFile = fopen(m_logFileName, "w");
	if (!m_logFile)
		throw std::runtime_error("[Logger] Error opening log file.");
}

void Logger::DeInit()
{
	LOGA(WARNING, "[Logger] Final Clean Up...");
	fclose(m_logFile);
	free(m_logFile);
	delete sInstance;
}

Logger* Logger::Get()
{
	if (!sInstance)
		sInstance = new Logger();
	return sInstance;
}


void Logger::LogToFileAlways(const LogType& type, const char* log, ...)// logs to console and file - forced new line
{
	va_list args;
	va_start(args, log);

	char* out = FormatForFile(log, args);
	LogToConsole(type, log, args);

	if (m_logFile)
	{
		vfprintf(m_logFile, out, args);
		fprintf(m_logFile, "\n");
		fflush(m_logFile);
	}
	free(out);
}

void Logger::LogToFile(const LogType& type, const char* log, ...)
{
	va_list args;
	va_start(args, log);

	char* out = FormatForFile(log, args);
#if defined TEST
	LogToConsole(type, log, args);
#endif

	if (m_logFile)
	{
		vfprintf(m_logFile, out, args);
		fprintf(m_logFile, "\n");
		fflush(m_logFile);
	}
	free(out);
}

void Logger::ImmediateLogToFileAlways(const char* fileName, const LogType& type,  const char* log, ...)// Logs to specified file on call. File passed is opened and closed per call.
{
	// i miss std::string
	const char* folder = "Log/";
	size_t buffer = strlen(folder) + strlen(fileName) + 1;
	char* path = static_cast<char*>(malloc(buffer));
	snprintf(path, buffer, "%s%s", folder, fileName);

	printf("path: %s\n", path);

	if (path == NULL)
	{
		LOGA(ERR, "[Logger] Immediate Log to file: %s failed.", fileName);
		free(path);
		return;
	}


	//bool exists = (_access(path, 00) == 0);// returns 0 if exists
	FILE* file = fopen(path, "ab");

	if (!file)
	{
		LOGA(ERR, "[Logger] Immediate Log to file: %s failed.", fileName);
		free(path);
		return;
	}

	va_list args;
	va_start(args, log);

	char* out = FormatForFile(log, args);
	printf("[%s] ", fileName);
	LogToConsole(type, log, args);

	if (file)
	{
		vfprintf(file, out, args);
		fprintf(file, "\n");
		fflush(file);
		fclose(file);
	}
	free(out);
}

void Logger::LogToConsole(const LogType& type, const char* log, ...)// forced new line
{
	va_list args;
	va_start(args, log);
	char* out = AppendColourToString(type, log);
	vprintf(out, args);
	printf("\033[0m");
	va_end(args);
}


void Logger::LogToConsole(const LogType& type, const char* log, va_list& args)// internal only - forced new line
{
	char* out = AppendColourToString(type, log);
	vprintf(out, args);
	va_end(args);
	printf("\033[0m\n");
}

char* Logger::AppendColourToString(const LogType& type, const char* log)
{
	const char* colour;
	switch (type)
	{
	case LogType::ERR:
		colour = "\033[31m";// RED
		break;
	case LogType::SUCCESS:
		colour = "\033[32m";// GREEN
		break;
	case LogType::WARNING:
		colour = "\033[33m";//YELLOW
		break;
	case LogType::SYSTEM:
		colour = "\033[36m";// BLUE
		break;
	default:
		colour = "\033[1m";// BOLD WHITE
		break;
	}
	size_t len = strlen(colour) + strlen(log) + 1;
	char* out = static_cast<char*>(malloc(len));

	if (out != NULL)
		snprintf(out, len, "%s%s", colour, log);// might be using this wrong - no va_list

	return out;
}

void Logger::ClearLogFolder()
{
#ifdef _WIN32
	// this took too long idc if theres a better way.
	printf("[Logger] Clearing log folder...\n");
	const char* folder = "Log";

	size_t buffer = strlen(folder) + strlen("/*") + 1;
	char* path = static_cast<char*>(malloc(buffer));
	snprintf(path, buffer, "%s/*", folder);

	WIN32_FIND_DATAA fileData;
	HANDLE hFind = FindFirstFileA(path, &fileData);

	if (hFind == INVALID_HANDLE_VALUE) 
	{
		printf("[Logger] FindFirstFile in ClearLogFolder failed.\n");
		return;
	}

	do
	{
		if (fileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
			continue;

		size_t buffer = strlen(folder) + strlen("/") + strlen(fileData.cFileName) + 1;
		char* fullPath = static_cast<char*>(malloc(buffer));
		snprintf(fullPath, buffer, "%s/%s", folder, fileData.cFileName);

		printf("[Logger] deleting file %s\n", fullPath);
		DeleteFileA(fullPath);
	} while (FindNextFileA(hFind, &fileData));

	FindClose(hFind);

#else
	throw std::runtime_error("[Logger] ClearLogFolder not implemented on this platform.");
	// sorry matt :(
#endif
}

char* Logger::FormatForFile(const char* log, const va_list& args)// does not consume va_list arg
{
	va_list copy;
	va_copy(copy, args);// va_list consumed so copy
	int buffer = vsnprintf(nullptr, 0, log, args);// just size
	va_end(copy);
	if (buffer < 0) return {};

	// empty string lit - size of bufffer
	char* out = static_cast<char*>(malloc(buffer));
	vsnprintf(out, (size_t)buffer, log, args);
	return out;
}

void* Logger::operator new(size_t size)
{
	return static_cast<Logger*>(malloc(size));
}

void* Logger::operator new[](size_t size)
{
	return Logger::operator new(size);
}

void Logger::operator delete(void* ptrToDelete)
{
	free(ptrToDelete);
}

void Logger::operator delete[](void* ptrToDelete)
{
	Logger::operator delete(ptrToDelete);
}