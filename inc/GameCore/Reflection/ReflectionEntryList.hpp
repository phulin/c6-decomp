#pragma once

#include "Libraries.hpp"

namespace GameCore::Reflection { struct ReflectionEntry; }

namespace GameCore::Reflection {

using ReflectionEntryList = eastl::vector<GameCore::Reflection::ReflectionEntry, eastl::allocator>;

} // namespace GameCore::Reflection
