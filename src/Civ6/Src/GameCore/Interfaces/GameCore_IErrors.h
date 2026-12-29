#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Error {

enum class Cause : uint { GENERIC = 1458937910, SCRIPT_FUNCTION_MISSING = static_cast<uint>(-1469390790), SCRIPT_PROCESSING = 1544755159, FILE_OPENING = static_cast<uint>(-957826751), FILE_READING = 164073923, FILE_WRITING = 625315865, MISSING_PARAMETER = static_cast<uint>(-1843796520), INVALID_PARAMETER = 1491484853, MOD_CONTENT = static_cast<uint>(-1249778566), MOD_CONFIG = static_cast<uint>(-1679766689), MOD_OWNERSHIP = static_cast<uint>(-603442860), UNKNOWN_VERSION = 85849462, };

enum class Level : int { ERROR = 0, WARNING = 1, };

enum class Param : uint { UNDEFINED = 1172427103, FILE = 1173693531, LINE = 410953405, FUNCTION = static_cast<uint>(-211651186), CALLSTACK = static_cast<uint>(-1875800771), NAME = static_cast<uint>(-1756795827), };

enum class EntryHandle : uint { INVALID_ENTRY = static_cast<uint>(-1), };

} // namespace GameCore::Error

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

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
