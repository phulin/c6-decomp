#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

namespace GameCore::Cache {

using NameAllocator = ::String::PaletteAllocator<1024, ::Platform::StaticHeapAllocator<5, 0> >;

} // namespace GameCore::Cache
