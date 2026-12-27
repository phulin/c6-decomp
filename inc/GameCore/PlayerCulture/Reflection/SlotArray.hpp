#pragma once

#include "Libraries.hpp"

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::PlayerCulture::Reflection {

using SlotArray = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::PlayerCulture::Reflection
