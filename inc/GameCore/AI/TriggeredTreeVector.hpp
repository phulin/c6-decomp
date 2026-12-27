#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct TriggeredTreeInfo; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

using TriggeredTreeVector = ::Types::Vector<GameCore::AI::TriggeredTreeInfo, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI
