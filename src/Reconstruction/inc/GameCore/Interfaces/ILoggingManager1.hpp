#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

namespace GameCore::Interfaces {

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
    virtual ILogFile1* GetLogFile(const wchar_t*, unsigned int, const char*) = 0;
};

} // namespace GameCore::Interfaces
