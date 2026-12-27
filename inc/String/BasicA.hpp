#pragma once

#include "Libraries.hpp"

#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"

namespace String {

using BasicA = ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>;

} // namespace String
