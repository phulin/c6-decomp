#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct AiTarget; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

using AiTargetList = ::Types::Vector<GameCore::AI::AiTarget, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI
