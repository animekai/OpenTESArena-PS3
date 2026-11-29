#ifndef DEBUG_H
#define DEBUG_H
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>
#include <cstdlib>
#ifdef _MSC_VER
#define DEBUG_BREAK() __debugbreak()
#else
#include <signal.h>
#if defined(SIGTRAP)
#define DEBUG_BREAK() raise(SIGTRAP)
#else
#define DEBUG_BREAK() raise(SIGABRT)
#endif
#endif

#if !defined(NDEBUG)
#define DebugAssert(condition) do { if (!(condition)) { Debug::logError(__FILE__, __LINE__, std::string("Assertion failed: " #condition)); DEBUG_BREAK(); } } while (0)
#define DebugAssertMsg(condition, msg) do { if (!(condition)) { Debug::logError(__FILE__, __LINE__, std::string("Assertion failed: " #condition " - ") + std::string(msg)); DEBUG_BREAK(); } } while (0)
#else
#define DebugAssert(condition) ((void)0)
#define DebugAssertMsg(condition, msg) ((void)0)
#endif

#define DebugNotImplemented() Debug::logError(__FILE__, __LINE__, std::string(__func__) + " not implemented.")
#define DebugNotImplementedMsg(msg) Debug::logError(__FILE__, __LINE__, std::string(__func__) + " not implemented: " + std::string(msg))
#define DebugLog(message) Debug::log(__FILE__, __LINE__, std::string(message))
#define DebugLogWarning(message) Debug::logWarning(__FILE__, __LINE__, std::string(message))
#define DebugLogError(message) Debug::logError(__FILE__, __LINE__, std::string(message))
#define DebugLogFormat(...) Debug::logFormat(__FILE__, __LINE__, __VA_ARGS__)
#define DebugLogWarningFormat(...) Debug::logWarningFormat(__FILE__, __LINE__, __VA_ARGS__)
#define DebugLogErrorFormat(...) Debug::logErrorFormat(__FILE__, __LINE__, __VA_ARGS__)
#define DebugCrash(msg) Debug::crash(__FILE__, __LINE__, std::string(msg))
#define DebugCrashFormat(...) Debug::crashFormat(__FILE__, __LINE__, __VA_ARGS__)
#define DebugAssertIndex(container, index) DebugAssert((index) >= 0 && static_cast<size_t>(index) < (container).size())
#define DebugAssertIndexMsg(container, index, msg) DebugAssertMsg((index) >= 0 && static_cast<size_t>(index) < (container).size(), msg)
#define DebugUnhandledReturn(returnType) do { DebugLogError("Unhandled return"); return returnType(); } while (0)
#define DebugUnhandledReturnMsg(returnType, msg) do { DebugLogError(std::string("Unhandled return: ") + std::string(msg)); return returnType(); } while (0)
#define DebugAssertFormat(condition, ...) do { if (!(condition)) { Debug::logError(__FILE__, __LINE__, Debug::stringFormat(__VA_ARGS__)); DEBUG_BREAK(); } } while (0)
#define DebugAssertMsgFormat(condition, ...) do { if (!(condition)) { Debug::logError(__FILE__, __LINE__, Debug::stringFormat(__VA_ARGS__)); DEBUG_BREAK(); } } while (0)

namespace Debug
{
	static constexpr char MessagePrefixLog[] = "LOG: ";
	static constexpr char MessagePrefixWarning[] = "WARNING: ";
	static constexpr char MessagePrefixError[] = "ERROR: ";
	std::string makeOutputString(const char *file, int lineNumber, const char *messagePrefix, const std::string &message);
	void write(const char *message);
	[[noreturn]] void exitApplication();
	void showErrorMessageBox(const char *message);
	bool init(const char *logDirectory);
	void shutdown();
	std::string getShorterPath(const char *file);

	template<typename... Args>
	static std::string stringFormat(const char *format, Args... args)
	{
		const int charCount = ::snprintf(nullptr, 0, format, args...);
		std::string buffer(static_cast<size_t>(charCount) + 1, '\0');
		::snprintf(buffer.data(), buffer.size(), format, args...);
		buffer.pop_back();
		return buffer;
	}
	static inline void log(const char *file, int lineNumber, const std::string &message) { Debug::write(Debug::makeOutputString(file, lineNumber, MessagePrefixLog, message).c_str()); }
	static inline void log(const std::string &message) { Debug::write((std::string(MessagePrefixLog) + message + "\n").c_str()); }
	template<typename... Args> static void logFormat(const char *file, int lineNumber, const char *message, Args... args) { Debug::log(file, lineNumber, Debug::stringFormat(message, args...)); }
	static inline void logWarning(const char *file, int lineNumber, const std::string &message) { Debug::write(Debug::makeOutputString(file, lineNumber, MessagePrefixWarning, message).c_str()); }
	static inline void logWarning(const std::string &message) { Debug::write((std::string(MessagePrefixWarning) + message + "\n").c_str()); }
	template<typename... Args> static void logWarningFormat(const char *file, int lineNumber, const char *message, Args... args) { Debug::logWarning(file, lineNumber, Debug::stringFormat(message, args...)); }
	static inline void logError(const char *file, int lineNumber, const std::string &message) { Debug::write(Debug::makeOutputString(file, lineNumber, MessagePrefixError, message).c_str()); }
	static inline void logError(const std::string &message) { Debug::write((std::string(MessagePrefixError) + message + "\n").c_str()); }
	template<typename... Args> static void logErrorFormat(const char *file, int lineNumber, const char *message, Args... args) { Debug::logError(file, lineNumber, Debug::stringFormat(message, args...)); }
	[[noreturn]] static inline void crash(const char *file, int lineNumber, const std::string &message) { const std::string s = Debug::makeOutputString(file, lineNumber, MessagePrefixError, message); Debug::write(s.c_str()); Debug::showErrorMessageBox(s.c_str()); Debug::exitApplication(); }
	template<typename... Args> [[noreturn]] static void crashFormat(const char *file, int lineNumber, const char *message, Args... args) { Debug::crash(file, lineNumber, Debug::stringFormat(message, args...)); }
}
#endif
