#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "Types/pair.hpp"

using AutoVariableCallStack = ::Types::Vector<::Types::pair<AutoVariableString, AutoVariableString>, ::Types::LinearAlloc::Default<1, 0> >;
