#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class ComponentID; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::District::Reflection {

using ComponentIDArray = ::Types::Vector<GameCore::Player::ComponentID, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::District::Reflection
