#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Diplomacy::Deal {

enum class ValidationResult : uint { INVALID = 0, VALID = 1, MISSING_DEPENDENCY = 2, };

} // namespace GameCore::Diplomacy::Deal
