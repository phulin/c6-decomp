#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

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

} // namespace GameCore::Interfaces
