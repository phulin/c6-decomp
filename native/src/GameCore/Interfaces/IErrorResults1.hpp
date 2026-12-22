#pragma once

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Error/Cause.hpp"
#include "GameCore/Error/EntryHandle.hpp"
#include "GameCore/Error/Level.hpp"

namespace GameCore::Interfaces {

// Host ErrorResults address point 0x53a5cd0. XP2 calls the formatted
// overload at +0x18 when map or player initialization fails.
class IErrorResults1 : public ICvUnknown {
public:
    virtual Error::EntryHandle Add(Error::Level level, Error::Cause cause) = 0;
    virtual Error::EntryHandle Add(Error::Level level, Error::Cause cause, const char* format, ...) = 0;
};

} // namespace GameCore::Interfaces
