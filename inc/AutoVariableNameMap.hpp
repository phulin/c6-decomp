#pragma once

#include "Libraries.hpp"

#include "AutoVariableString.hpp"

using AutoVariableNameMap = eastl::hash_map<std::uint64_t, AutoVariableString, eastl::hash<std::uint64_t>, eastl::equal_to<std::uint64_t>, eastl::allocator, false>;
