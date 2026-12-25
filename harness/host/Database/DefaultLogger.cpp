#include <sqlite3.h>

#include "Database/Database.hpp"

std::unique_ptr<Database::IDatabaseLogger> ms_DefaultLogger;

namespace Database {

// Linux Civ6 VA 0x395cd00
void SetDefaultLogger(IDatabaseLogger* logger) { ms_DefaultLogger.reset(logger); }

// Linux Civ6 VA 0x395cd1c
void DefaultLogger::Log(const char* message, LogTypes type) {
    if (ms_DefaultLogger) ms_DefaultLogger->Log(message, type);
}

// Linux Civ6 VA 0x395cd36
void DefaultLogger::operator delete(void* data) { sqlite3_free(data); }

// Linux Civ6 VA 0x395cd46
void* DefaultLogger::operator new(std::size_t bytes) { return sqlite3_malloc(bytes); }

} // namespace Database
