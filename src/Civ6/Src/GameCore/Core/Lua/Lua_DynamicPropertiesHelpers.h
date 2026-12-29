#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Lua::Utility {

enum class PropertyResult : int { Success = 0, MissingKey = 1, InvalidKey = 2, Updated = 3, Removed = 4, };

} // namespace GameCore::Lua::Utility

namespace Data { class TypedVariantKeyedContainer; }

namespace GameCore::Lua::Utility {

using PropertyMap = ::Data::TypedVariantKeyedContainer;

} // namespace GameCore::Lua::Utility
