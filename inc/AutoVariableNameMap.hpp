#pragma once

#include "Libraries.hpp"

#include "AutoVariableString.hpp"

using AutoVariableNameMap = eastl::hash_map<unsigned long long, AutoVariableString, eastl::hash<unsigned long long>, eastl::equal_to<unsigned long long>, eastl::allocator, false>;
