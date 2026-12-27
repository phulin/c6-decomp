#pragma once

#include "Libraries.hpp"

namespace GameCore::PlayerCulture::Reflection { struct SlotValuePair; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::PlayerCulture::Reflection {

using SlotValueArray = ::Types::Vector<GameCore::PlayerCulture::Reflection::SlotValuePair, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::PlayerCulture::Reflection
