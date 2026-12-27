#pragma once

#include "Libraries.hpp"

namespace GameCore::Reflection { struct ReflectionEntry; }
namespace GameCore::Reflection { struct ReflectionFieldEntry; }

#include "fastdelegate/FastDelegate4.hpp"

namespace GameCore::Reflection {

using ReflectionFieldWriter = fastdelegate::FastDelegate4<GameCore::Reflection::ReflectionEntry *, GameCore::Reflection::ReflectionFieldEntry *, void *, void *, void>;

} // namespace GameCore::Reflection
