#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Error {

enum class Cause : uint { GENERIC = 1458937910, SCRIPT_FUNCTION_MISSING = static_cast<uint>(-1469390790), SCRIPT_PROCESSING = 1544755159, FILE_OPENING = static_cast<uint>(-957826751), FILE_READING = 164073923, FILE_WRITING = 625315865, MISSING_PARAMETER = static_cast<uint>(-1843796520), INVALID_PARAMETER = 1491484853, MOD_CONTENT = static_cast<uint>(-1249778566), MOD_CONFIG = static_cast<uint>(-1679766689), MOD_OWNERSHIP = static_cast<uint>(-603442860), UNKNOWN_VERSION = 85849462, };

} // namespace GameCore::Error

namespace GameCore::Error {

enum class Level : int { ERROR = 0, WARNING = 1, };

} // namespace GameCore::Error

namespace GameCore::Error {

enum class Param : uint { UNDEFINED = 1172427103, FILE = 1173693531, LINE = 410953405, FUNCTION = static_cast<uint>(-211651186), CALLSTACK = static_cast<uint>(-1875800771), NAME = static_cast<uint>(-1756795827), };

} // namespace GameCore::Error

namespace GameCore::Error {

enum class EntryHandle : uint { INVALID_ENTRY = static_cast<uint>(-1), };

} // namespace GameCore::Error
