#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

using UnitVector = ::Types::Vector<const GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI
