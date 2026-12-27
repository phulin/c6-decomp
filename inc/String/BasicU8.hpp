#pragma once

#include "Libraries.hpp"

#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"

namespace String {

using BasicU8 = ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::UTF8>;

} // namespace String
