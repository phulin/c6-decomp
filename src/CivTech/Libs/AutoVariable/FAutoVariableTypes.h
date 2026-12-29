#pragma once

#include <cstdint>
#include <EASTL/hash_map.h>
#include "CivTech/SDKSources/EASTL/EASTL/functional.h"

class AutoVariableString;

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

using AutoVariableCallStack = ::Types::Vector<::Types::pair<AutoVariableString, AutoVariableString>, ::Types::LinearAlloc::Default<1, 0> >;

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

using AutoVariableNameMap = eastl::hash_map<std::uint64_t, AutoVariableString, eastl::hash<std::uint64_t>, eastl::equal_to<std::uint64_t>, eastl::allocator, false>;
