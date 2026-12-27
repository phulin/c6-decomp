#pragma once

#include "Libraries.hpp"

namespace GameCore::Lua::Utility {

enum class PropertyResult : int { Success = 0, MissingKey = 1, InvalidKey = 2, Updated = 3, Removed = 4, };

} // namespace GameCore::Lua::Utility
