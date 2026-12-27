#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Notifications::Severity {

enum class Types : uint { NO_SEVERITY = static_cast<uint>(-1), LOW = 0, MEDIUM = 1, HIGH = 2, VERY_HIGH = 3, CRITICAL = 4, };

} // namespace GameCore::Notifications::Severity
