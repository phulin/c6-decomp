#pragma once

#include "Libraries.hpp"

#include "Platform/StaticHeapAllocator.hpp"
#include "String/PaletteAllocator.hpp"

namespace GameCore::Cache {

using NameAllocator = ::String::PaletteAllocator<1024, ::Platform::StaticHeapAllocator<5, 0> >;

} // namespace GameCore::Cache
