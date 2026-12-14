#pragma once

#include "xp2/types.hpp"

namespace GameCore::Interfaces {

// Civ6 LoggingManager vtable 0x53a5fe0, address point 0x53a5ff0.
// Only the borrowed host operations used by the context are exposed.
struct ILoggingManager1 {
    virtual void SetLogFileName(unsigned int, const wchar_t*, unsigned int, const char*) = 0;
    virtual ILogFile1* GetLogFile(unsigned int) = 0;
};

class IEngineUtility1 {
public:
    virtual bool HasGameCoreLock() = 0;
    virtual void ReleaseGameCoreLock() = 0;
    virtual void GetGameCoreLock() = 0;
    // XP2 declaration 0x290bbc0
    static ::Types::GUID GetInterfaceId();
};
} // namespace GameCore::Interfaces
