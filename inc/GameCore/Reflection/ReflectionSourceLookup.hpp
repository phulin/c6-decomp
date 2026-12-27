#pragma once

#include "Libraries.hpp"

namespace GameCore::Reflection { struct ReflectionEntry; }

#include "fastdelegate/FastDelegate3.hpp"

namespace GameCore::Reflection {

using ReflectionSourceLookup = fastdelegate::FastDelegate3<GameCore::Reflection::ReflectionEntry *, int, int, void *>;

} // namespace GameCore::Reflection
