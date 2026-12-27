#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::Planning { class Instance; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI::Planning {

using InstanceArray = ::Types::Vector<GameCore::AI::Planning::Instance, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI::Planning
