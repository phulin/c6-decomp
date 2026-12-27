#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct AiMapChange; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

using AiMapChanges = ::Types::Vector<GameCore::AI::AiMapChange, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI
