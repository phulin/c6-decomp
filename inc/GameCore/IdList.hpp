#pragma once

#include "Libraries.hpp"

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore {

using IdList = ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore
