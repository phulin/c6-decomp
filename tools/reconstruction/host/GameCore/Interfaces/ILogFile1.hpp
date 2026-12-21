#pragma once

#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

// First logging slot in the Civ6 LogFile vtable at 0x53a5ed0.
// XP2 0x2c6993a calls Message at +0x10. Return type inferred.
class ILogFile1 : public ICvUnknown {
public:
    enum Flags { AddTimeStamp = 1, DontFlushOnWrite = 2, WriteToConsole = 4 };
    virtual void Message(const char* format, ...) = 0;
};

} // namespace GameCore::Interfaces
