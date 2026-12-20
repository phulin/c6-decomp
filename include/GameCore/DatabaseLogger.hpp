#pragma once

#include "XP2/Types.hpp"

#include <cstdint>
#include <functional>

namespace Database {

class IDatabaseLogger {
public:
    IDatabaseLogger();
    virtual ~IDatabaseLogger();
    virtual void Log(const char* message, LogTypes type) = 0;
};

} // namespace Database

namespace GameCore {

struct DatabaseLogger : Database::IDatabaseLogger {
    struct Logging {
        std::function<void(std::uint32_t, const wchar_t*, int, bool)> register_file;
        std::function<void(std::uint32_t, bool)> enable;
    };
    DatabaseLogger(Logging& logging, const char* name);
    const char* context;

public:
    // XP2 declaration 0x2d32960
    // XP2 declaration 0x2d32970
    ~DatabaseLogger() override;
    // XP2 declaration 0x2d32990
    void Log(const char * szMessage, Database::LogTypes eType) override;
};

} // namespace GameCore
