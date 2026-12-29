#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IErrors.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IErrors.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IErrors.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IErrors.h"

namespace Localization { class String; }

namespace GameCore::Interfaces {

// Host ErrorResults address point 0x53a5cd0. XP2 calls the formatted
// overload at +0x18 and attaches a file parameter through +0x38.
class IErrorResults1 : public ICvUnknown {
public:
    virtual Error::EntryHandle Add(Error::Level level, Error::Cause cause) = 0;
    virtual Error::EntryHandle Add(Error::Level level, Error::Cause cause, const char* format, ...) = 0;
    virtual Error::EntryHandle Add(Error::Level level, Error::Cause cause, const Localization::String& text) = 0;
    virtual void AddTo(Error::EntryHandle entry, const char* format, ...) = 0;
    virtual void AddTo(Error::EntryHandle entry, const Localization::String& text) = 0;
    virtual void AddTo(Error::EntryHandle entry, Error::Param param, const char* format, ...) = 0;
};

} // namespace GameCore::Interfaces
