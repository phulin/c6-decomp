#pragma once

namespace GameCore::Interfaces {

enum LoggingType { AI_LOGGING = -75043649, DATABASE_LOGGING = 219963701, GAMECORE_LOGGING = 707888450, GAMEEFFECTS_LOGGING = -916583484, UNIT_OPERATIONS_LOGGING = 2110759914, };

} // namespace GameCore::Interfaces

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_IOPath.h"

namespace GameCore::Interfaces {

// Civ6 LogFile vtable 0x53a5ed0. XP2 calls Message at +0x10 (0x2c6993a)
// and IsEnabled at +0x38 (0x2a544a7). Message and setter results inferred.
class ILogFile1 : public ICvUnknown {
public:
    enum Flags { AddTimeStamp = 1, DontFlushOnWrite = 2, WriteToConsole = 4 };
    virtual void Message(const char* format, ...) = 0;
    virtual void MessageP(const char* text) = 0;
    virtual void MessageV(const char* format, ...) = 0;
    virtual void SetOptions(unsigned int options) = 0;
    virtual unsigned int GetOptions() const = 0;
    virtual bool IsEnabled() const = 0;
    // Civ6 LogFile::SetEnabled returns the old flag (0x323d1d0).
    // XP2 compares GetLevel as unsigned at 0x205f498 and 0x205f4a4.
    virtual bool SetEnabled(bool enabled) = 0;
    virtual unsigned int GetLevel() const = 0;
};

class ILogFile1;

// Civ6 LoggingManager vtable at 0x53a5fe0. XP2 0x2a0f300 uses +0x40
// and +0x28 and 0x29a9cc0 uses +0x48. Setter results are inferred.
class ILoggingManager1 : public ICvUnknown {
public:
    virtual bool IsEnabled() const = 0;
    virtual void SetEnabled(bool) = 0;
    virtual bool IsEnabled(unsigned int) const = 0;
    virtual void SetTypeEnabled(unsigned int, bool) = 0;
    virtual void SetTypeLevel(unsigned int, unsigned int) = 0;
    virtual unsigned int GetTypeLevel(unsigned int) const = 0;
    virtual void SetLogFileName(unsigned int, const wchar_t*, unsigned int, const char*) = 0;
    virtual ILogFile1* GetLogFile(unsigned int) = 0;
    virtual ILogFile1* GetLogFile(const ::Types::IOPath*, unsigned int, const char*) = 0;
};

} // namespace GameCore::Interfaces
