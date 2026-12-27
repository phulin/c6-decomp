#pragma once

#include "Libraries.hpp"

namespace GameCore::Reflection { struct ReflectionGroup; }

namespace GameCore::Reflection {

using ReflectionGroupList = eastl::list<GameCore::Reflection::ReflectionGroup, eastl::allocator>;

} // namespace GameCore::Reflection
