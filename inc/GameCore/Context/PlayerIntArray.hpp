#pragma once

#include "Libraries.hpp"

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Context {

using PlayerIntArray = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Context
